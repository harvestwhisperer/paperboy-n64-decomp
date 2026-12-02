#!/usr/bin/env python3
"""Map functions between two versions from splat's asm, and optionally write the mapping to the atlas.

    tools/version_map.py [--ref us] <other>              report (research/version_map/<ref>_<other>.tsv)
    tools/version_map.py [--ref us] <other> --apply      also fill <other>'s column in atlas/symbols.csv

Run `make split` for both versions first. Functions are read from `glabel`/`endlabel` blocks in
asm/<ver>/**/*.s; relocated fields (%hi/%lo operands, j/jal targets) are masked. Each code
segment is matched on its own: main with main, seg2 with seg2, seg3 with seg3 (the segment comes
from the asm file name, `seg2_*`/`seg3_*`; the atlas `seg` column stays blank because the
segments' vram ranges are disjoint).

Matching, in order:
  1. functions whose masked bytes are identical and unique in both versions, kept only if they
     form an increasing sequence in both (LIS over the reference order) -> anchors;
  2. between consecutive anchors, remaining functions are paired in order when their mnemonic
     sequences are similar (difflib ratio >= --min-ratio);
  3. each pair is classified:
       same      masked bytes identical
       imm       same instructions, only immediates differ (e.g. resource IDs)
       changed   instruction sequence differs (similarity given)
       moved     identical masked bytes but out of order relative to neighbours (link-order change)
     unpaired functions are reported as only-in-<ref> / only-in-<other>, or as `pad` when they are
     unreferenced, shorter than 0x10 and end on a 0x10 boundary (junk shaped like a function:
     the other version has junk there too).

Junk padding: the linker fills alignment gaps between objects with junk bytes (often stale
copies of epilogues), which splat disassembles as code. Objects are 0x10-aligned, so pads are
found within 0x10 bytes before a 0x10 boundary:
  tail     code after a function's last unconditional jump (j, jr, b) and its delay slot that
           holds no branch target of the function;
  head     unreferenced code before the next 0x10 boundary, when nothing branches into it, it holds
           no prologue of its own, and it cannot
           be work the scheduler moved in front of the prologue (`junk_head`: it reads a register
           other than $a0-$a3/$sp, accesses memory through $zero as a stale pointer word does,
           writes a callee-saved register, or, when a frame prologue is at the boundary, writes
           a register that is overwritten unread);
  fragment a run of unreferenced "functions" in which at least one is malformed (no jump, a jump
           without its delay slot, an epilogue (`lw $ra`, `addiu $sp, $sp, +N`) as the first
           instruction, a stack restore without an allocation) or stray (a jump to another
           function's local label, a read of a register that is dead on entry). Well-formed
           unreferenced functions alone (e.g. `jr $ra; nop`) are kept. A lone `addiu $sp, $sp, -N`
           before a function with its own prologue is junk, not part of it.
A branch in a head is junk only when it or the words before it read a dead register.
A function that matches the other version's but for up to three leading words gets those cut as a
head too. Pads are trimmed or dropped before matching and listed in research/version_map/pads_<ver>.tsv
(TU-boundary evidence; empty once tools/tu_split.py has cut them as `pad/` pieces). spimdisasm emits a block holding an invalid instruction as data (`dlabel`,
`.word`); such blocks in code files are decoded here. A `func_` block is treated as a function
(its junk tail is trimmed), any other block is a pad or, if larger, listed as data in .text.
Code that takes the address `label + offset` marks a function start there (the label is a junk
head). Pieces where one branches to a label inside another are first joined (a function split at an early
return is one function); branches in junk heads, junk tails and junk-shaped pieces do not count.
Splat starts functions only where code or a symbolized word refers to them; vtable entries it
leaves as raw `.word`s inside an unsplit function. So functions are first split at every word in
.rodata/.data that points inside one where a function can start, jump tables excluded (`jtbl_` blocks, and blocks whose
address a function with a `jr` through a register loads: splat misses some tables): both versions are then cut at the
same starts. Then every function is split after each `jr $ra` and its delay slot (before the delay
slot if that is a prologue, `addiu $sp, $sp, -N`: junk running into a function) unless a branch
or a jump table (with a `jr` through a register before it) reaches past that point: splat leaves
runs of small unreferenced methods unsplit in one version and not the other. --apply gives each new
start its row (listed as `split` in the pads file).
A junk `jal` can make splat start a function in the middle of another one: a function that the
previous one falls into (no jump and delay slot at its end, and not a call either) is merged into it
(listed as `merged` in the pads file).

--apply adds a row (status auto, placeholder `func_<us vram>`, or `func_pal_<pal vram>` for a
function only in pal; atlas/README.md) for every function not yet in the atlas, and fills addresses for paired functions. Existing names and other columns are kept;
an existing, different address in <other>'s column is reported and left alone.
--prune (with --apply) deletes placeholder rows (status auto) whose address is no function start
in any version (a piece of a function or junk an earlier run took for a start).
--paired-only (with --apply) records only pairs classified same/imm and adds no rows for unpaired
functions. Use it for a first pass on a newly added version: regenerate symbols, re-split, re-run,
so both versions are split at the same function starts before unpaired functions are believed.
"""
from __future__ import annotations

import argparse
import rabbitizer
import bisect
import csv
import difflib
import hashlib
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/atlas"))
import atlas  # noqa: E402

INSN = re.compile(r"/\* ([0-9A-F]+) ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)$")
GLABEL = re.compile(r"^(glabel|dlabel) ([\w.$]+)")
ENDLABEL = re.compile(r"^(?:endlabel|enddlabel) ([\w.$]+)")
SEG = re.compile(r"^(seg\d)_")
LABEL = re.compile(r"^\s*(?:jlabel\s+)?(\.L\w+):?\s*$")
BRANCH_TARGET = re.compile(r"(\.L\w+)\s*$")
FUNC_TARGET = re.compile(r"\b(func_\w+)\s*$")  # a branch to a function name: a false start inside it
CALL_BRANCHES = {"bal", "bgezal", "bltzal", "bgezall", "bltzall"}
JUMPS = {"j", "jr", "b"}
FUNCREF = re.compile(r"\bfunc_\w+\b(?!\s*\+)")  # `func_X + 0x8` refers to another start
FUNCOFF = re.compile(r"%(?:hi|lo)\(([\w.$]+) \+ (0x[0-9A-Fa-f]+)\)")


PAD_MAX = 0x10  # objects are 0x10-aligned in .text, so a pad is shorter than that


class Func:
    __slots__ = ("name", "ver", "seg", "vram", "rom", "words", "masked", "mnems", "imm_masked", "file",
                 "labels", "targets", "first_ops", "exits", "ops", "branches", "ref")

    def __init__(self, name, ver, seg, file):
        self.name, self.ver, self.seg, self.file = name, ver, seg, file
        self.vram = self.rom = None
        self.words, self.masked, self.mnems, self.imm_masked = [], [], [], []
        self.labels: dict[str, int] = {}   # local label -> instruction index
        self.targets: list[str] = []       # local labels branched to
        self.first_ops = ""
        self.exits: list[bool] = []        # per instruction: control never continues past it (+ delay)
        self.ops: list[str] = []
        self.branches: list[tuple[int, str]] = []  # (instruction index, local label branched to)
        self.ref = False                           # named by code or data

    def end(self) -> int:
        return self.vram + 4 * len(self.words)

    def tail_pad(self) -> int | None:
        """Index where trailing junk after the last jump and its delay slot starts, or None."""
        last = max((i for i, m in enumerate(self.mnems) if m in JUMPS), default=None)
        if last is None:
            return None
        start = last + 2
        n = len(self.words) - start
        if n <= 0 or 4 * n >= PAD_MAX or self.end() % 0x10:
            return None
        if any(self.labels.get(t, -1) >= start for t in self.targets):
            return None
        return start

    def malformed(self) -> bool:
        last = max((i for i, m in enumerate(self.mnems) if m in JUMPS), default=None)
        epilogue = (self.mnems[0] == "lw" and self.first_ops.startswith("$ra,")) or \
                   (self.mnems[0] == "addiu" and re.fullmatch(r"\$sp, \$sp, (0x)?[0-9A-F]+", self.first_ops))
        # a stack restore (`addiu $sp, $sp, +N`) without the matching allocation: a stale epilogue
        frees = any(m == "addiu" and re.fullmatch(r"\$sp, \$sp, (0x)?[0-9A-F]+", o)
                    for m, o in zip(self.mnems, self.ops))
        allocs = any(m == "addiu" and o.startswith("$sp, $sp, -") for m, o in zip(self.mnems, self.ops))
        return last is None or last == len(self.mnems) - 1 or bool(epilogue) or "INVALID" in self.mnems \
            or (frees and not allocs)

    def dead_tail(self) -> int | None:
        """Index where junk after the last `jr $ra` and its delay slot starts: under PAD_MAX bytes up
        to a 0x10 boundary, not branched to, and stray or ending in a jump without its delay slot.
        None if there is no such tail."""
        last = max((i for i, (m, o) in enumerate(zip(self.mnems, self.ops)) if m == "jr" and o == "$ra"), default=None)
        if last is None or self.end() % 0x10:
            return None
        k = last + 2
        if not 0 < len(self.words) - k < PAD_MAX // 4 or any(self.labels.get(t, -1) >= k for t in self.targets):
            return None
        tail = self.split_copy(k)
        cut = rabbitizer.Instruction(self.words[-1]).hasDelaySlot()  # a jump without its delay slot
        return k if tail.stray() or cut else None

    def split_copy(self, k: int) -> "Func":
        g = Func(self.name, self.ver, self.seg, self.file)
        g.vram, g.rom = self.vram + 4 * k, self.rom + 4 * k
        g.words, g.mnems, g.ops = self.words[k:], self.mnems[k:], self.ops[k:]
        g.labels = {n: i - k for n, i in self.labels.items() if i >= k}
        return g

    def stray(self) -> bool:
        """Code no compiled function starts with: a jump to another function's local label, or a
        read of a register that holds nothing on entry."""
        return any(m in JUMPS and o.startswith(".L") and o not in self.labels for m, o in zip(self.mnems, self.ops)) \
            or reads_dead_register(self.words, allow_ra=True)

    def falls_through(self) -> bool:
        """True if execution runs off the end (no jump + delay slot, and no call as the last act)."""
        m, x = self.mnems, self.exits
        if len(m) == 1:  # a piece cut off before the prologue a junk `jr $ra` took as delay slot
            return not x[-1] and m[-1] not in ("jal", "jalr")
        return len(m) >= 2 and not x[-2] and not x[-1] and m[-2] not in ("jal", "jalr")

    def absorb(self, f: "Func") -> None:
        n = len(self.words)
        for a in ("words", "masked", "mnems", "imm_masked", "targets", "exits", "ops"):
            getattr(self, a).extend(getattr(f, a))
        self.labels.update({k: v + n for k, v in f.labels.items()})
        self.labels[f.name] = n  # branches to the absorbed piece's name now land inside
        self.branches.extend((i + n, t) for i, t in f.branches)

    def trim(self, k: int) -> None:
        for a in (self.words, self.masked, self.mnems, self.imm_masked, self.exits, self.ops):
            del a[k:]

    def head_pad(self, refs: Counter) -> int | None:
        """Number of junk words before a prologue at the next 0x10 boundary, or None."""
        k = (-self.vram % 0x10) // 4
        if not k or refs[self.name] or k >= len(self.words) - 1 or not self.name.startswith("func_"):
            return None
        prologue = self.mnems[k] == "addiu" and self.ops[k].startswith("$sp, $sp, -")
        if any(m == "addiu" and o.startswith("$sp, $sp, ") for m, o in zip(self.mnems[:k], self.ops[:k])):
            return None
        if "INVALID" in self.mnems[:k]:
            return k
        if any(self.labels.get(t, k) < k for _, t in self.branches):
            return None
        # a branch in the head is junk only if it, or what precedes it, reads a dead register
        if any(i < k and not reads_dead_register(self.words[:i + 1]) for i, _ in self.branches):
            return None
        return k if junk_head(self.words[:k], self.words[k:], strong_only=not prologue) else None

    def cut_head(self, k: int) -> None:
        for a in ("words", "masked", "mnems", "imm_masked", "exits", "ops"):
            setattr(self, a, getattr(self, a)[k:])
        self.vram, self.rom, self.first_ops = self.vram + 4 * k, self.rom + 4 * k, self.ops[0]
        self.labels = {n: i - k for n, i in self.labels.items() if i >= k}
        self.branches = [(i - k, t) for i, t in self.branches]
        if self.name.startswith("func_"):
            self.name = placeholder_name(self.ver, self.vram)

    def split_off(self, k: int) -> "Func":
        """Cut the function before instruction k; return the second part as a new function."""
        vram = self.vram + 4 * k
        g = Func(placeholder_name(self.ver, vram), self.ver, self.seg, self.file)
        g.vram, g.rom = vram, self.rom + 4 * k
        for a in ("words", "masked", "mnems", "imm_masked", "exits", "ops"):
            setattr(g, a, getattr(self, a)[k:])
        g.first_ops = g.ops[0]
        g.labels = {n: i - k for n, i in self.labels.items() if i >= k}
        self.labels = {n: i for n, i in self.labels.items() if i < k}
        g.targets = [t for t in self.targets if t in g.labels]
        self.targets = [t for t in self.targets if t in self.labels]
        g.branches = [(i - k, t) for i, t in self.branches if i >= k]
        self.branches = [(i, t) for i, t in self.branches if i < k]
        self.trim(k)
        return g

    def key(self) -> str:
        return hashlib.sha1(b"".join(w.to_bytes(4, "big") for w in self.masked)).hexdigest()

    def imm_key(self) -> str:
        return hashlib.sha1(b"".join(w.to_bytes(4, "big") for w in self.imm_masked)).hexdigest()


DATAWORD = re.compile(r"/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/ \.word ")


# registers code before a prologue never reads: $at, $v0, $v1, $t0-$t9 hold nothing on entry, and
# $s0-$s7, $fp, $ra are only read to be saved, which happens after the frame is allocated
DEAD_ON_ENTRY = {1, 2, 3, *range(8, 26), 30, 31}


def regs(ins, *fields) -> set[int]:
    return {getattr(ins, f).value for f, test in fields if test()}


def gpr_use(w: int) -> tuple[set[int], set[int]]:
    ins = rabbitizer.Instruction(w)
    return (regs(ins, ("rs", ins.readsRs), ("rt", ins.readsRt), ("rd", ins.readsRd)),
            regs(ins, ("rs", ins.modifiesRs), ("rt", ins.modifiesRt), ("rd", ins.modifiesRd)))


SAVED = {*range(16, 24), 30, 31}  # $s0-$s7, $fp, $ra


def junk_head(head: list[int], body: list[int], strong_only: bool = False) -> bool:
    """True if `head` cannot be code the scheduler moved in front of the prologue: it reads a
    register other than $a0-$a3/$sp (FPU: $f12-$f15) before writing it, accesses memory through
    $zero, writes a callee-saved register, or writes a register that straight-line code after it
    overwrites before reading it (or a call clobbers). With strong_only (no prologue follows),
    only the first three count."""
    if reads_dead_register(head):
        return True
    code = head + body
    for i, w in enumerate(head):
        written = gpr_use(w)[1] - {0}
        if written & SAVED:
            return True
        if strong_only:
            continue
        for r in written:  # overwritten (or clobbered by a call) before any read, in straight-line code
            for j, w2 in enumerate(code[i + 1:], i + 1):
                ins = rabbitizer.Instruction(w2)
                rd, wr = gpr_use(w2)
                if r in rd:
                    break
                if ins.hasDelaySlot():
                    slot = code[j + 1] if j + 1 < len(code) else 0
                    if ins.isJumpWithAddress() and ins.doesLink() and r not in (4, 5, 6, 7) \
                            and r not in gpr_use(slot)[0]:
                        return True  # a call clobbers it
                    break
                if r in wr:
                    return True
    return False


def reads_dead_register(words: list[int], allow_ra: bool = False) -> bool:
    """True if the code reads a register other than $a0-$a3/$sp (FPU: $f12-$f15) before writing it,
    or accesses memory through $zero."""

    written: set[int] = set()
    fwritten: set[int] = set()
    for w in words:
        ins = rabbitizer.Instruction(w)
        if (ins.doesLoad() or ins.doesStore()) and ins.rs.value == 0:
            return True
        reads = regs(ins, ("rs", ins.readsRs), ("rt", ins.readsRt), ("rd", ins.readsRd))
        if any(r in DEAD_ON_ENTRY and r not in written and not (allow_ra and r == 31) for r in reads):
            return True
        freads = regs(ins, ("fs", ins.readsFs), ("ft", ins.readsFt), ("fd", ins.readsFd))
        if any(not 12 <= r <= 15 and r not in fwritten for r in freads):
            return True
        written |= regs(ins, ("rs", ins.modifiesRs), ("rt", ins.modifiesRt), ("rd", ins.modifiesRd))
        fwritten |= regs(ins, ("fs", ins.modifiesFs), ("ft", ins.modifiesFt), ("fd", ins.modifiesFd))
    return False


HILO = re.compile(r"%(?:hi|lo)\((\w+)")
JR_REG = re.compile(r"\bjr\s+\$(?!ra\b)")


def switch_blocks(texts: list[str]) -> set[str]:
    """Data labels loaded by functions that jump through a register (jump tables). The `jr` may
    sit in the next function when splat split the switch."""
    out: set[str] = set()
    for t in texts:
        funcs: list[tuple[set[str], bool]] = []
        for ln in t.splitlines():
            if ln.startswith("glabel "):
                funcs.append((set(), False))
            elif funcs:
                names, jr = funcs[-1]
                names.update(HILO.findall(ln))
                funcs[-1] = (names, jr or bool(JR_REG.search(ln)))
        for k, (names, jr) in enumerate(funcs):
            if jr or (k + 1 < len(funcs) and funcs[k + 1][1]):
                out |= names
    return out


def data_pointers(ver: str, switches: set[str]) -> tuple[set[int], set[int]]:
    """Values of the .word entries in .rodata/.data outside jump tables, and jump table entries."""
    out: set[int] = set()
    jtbl: set[int] = set()
    for s in sorted((ROOT / "asm" / ver / "data").rglob("*.s")):
        block = ""
        for ln in s.read_text(errors="replace").splitlines():
            if ln.startswith("dlabel "):
                block = ln.split()[1]
            elif m := DATAWORD.search(ln):
                (jtbl if block.startswith("jtbl_") or block in switches else out).add(int(m[1], 16))
    return out, jtbl


def rejoin_delay_slots(ff: list[Func], ptrs: set[int], refs: Counter) -> list[Func]:
    """A function that ends in a jump without its delay slot continues into the next one unless
    that one is a known start (named, or a data pointer). Rejoin them; split_at_returns cuts them
    again in the right place."""
    out: list[Func] = []
    for f in ff:
        prev = out[-1] if out else None
        if prev and prev.end() == f.vram and rabbitizer.Instruction(prev.words[-1]).hasDelaySlot() \
                and f.vram not in ptrs and not refs[f.name]:
            prev.absorb(f)
        else:
            out.append(f)
    return out


def split_at_returns(ff: list[Func], jtbl: set[int], pads: list | None) -> list[Func]:
    out: list[Func] = []
    for f in ff:
        cur, i = f, 0
        while i < len(cur.words) - 1:
            # a `jr $ra` whose "delay slot" allocates a frame is junk running into the next
            # function's prologue: the delay slot word starts that function
            prologue = cur.mnems[i + 1] == "addiu" and cur.ops[i + 1].startswith("$sp, $sp, -")
            k = i + 1 if prologue else i + 2
            if cur.mnems[i] == "jr" and cur.ops[i] == "$ra" and k < len(cur.words) \
                    and not returns_inside(cur, k, jtbl):
                g = cur.split_off(k)
                if pads is not None:
                    pads.append((f.seg, g.vram, g.rom, 0, f"split {f.name} after a return"))
                out.append(cur)
                cur, i = g, 0
            else:
                i += 1
        out.append(cur)
    return out


def returns_inside(f: Func, k: int, jtbl: set[int]) -> bool:
    """True if control can reach instruction k or later from before it (so k is no function start)."""
    if any(i < k and f.labels.get(t, -1) >= k for i, t in f.branches):
        return True
    if any(i >= k and 0 <= f.labels.get(t, k) < k for i, t in f.branches):
        return True  # a jump back from after k
    if any(m == "jr" and o != "$ra" for m, o in zip(f.mnems[:k], f.ops[:k])):
        return any(f.vram + 4 * k <= t < f.end() for t in jtbl)
    return False


def can_start(f: Func, k: int) -> bool:
    """Instruction k can begin a function: it follows a jump and its delay slot, or sits on a 0x10
    boundary (if it is also the "delay slot" of a junk jump before it, only when it reads nothing
    that is dead on entry); and it is no epilogue. (Stale
    words in data padding can point anywhere, e.g. at a return address.)"""
    m, o = f.mnems[k], f.ops[k]
    if (m == "lw" and o.startswith("$ra,")) or (m == "addiu" and re.fullmatch(r"\$sp, \$sp, (0x)?[0-9A-F]+", o)):
        return False  # an epilogue: a stale return address
    aligned = not (f.vram + 4 * k) % 0x10
    if rabbitizer.Instruction(f.words[k - 1]).hasDelaySlot():  # k is a delay slot: of junk only
        return aligned and not reads_dead_register(f.words[k:k + 1], allow_ra=True)
    return (k >= 2 and f.mnems[k - 2] in JUMPS) or aligned


def join_branches(ff: list[Func], refs: Counter, pads: list | None) -> list[Func]:
    """Join adjacent pieces when one branches to a label inside another: a function split at an
    early return (by splat, or at a row an earlier mapping added) is one function. Branches in
    junk do not count: in a junk-shaped piece, a junk head or a junk tail."""
    where = {lab: i for i, f in enumerate(ff) for lab in f.labels}
    where.update({f.name: i for i, f in enumerate(ff)})
    reach = list(range(len(ff)))  # reach[i]: last piece that piece i must be joined with
    for i, f in enumerate(ff):
        if 4 * len(f.words) < PAD_MAX and not f.end() % 0x10 and not refs[f.name] and (f.malformed() or f.stray()):
            continue
        first = f.head_pad(refs) or 0
        end = min(x for x in (f.tail_pad(), f.dead_tail(), len(f.words)) if x is not None)
        for at, t in f.branches:
            j = where.get(t)
            if first <= at < end and j is not None and j != i:
                lo, hi = min(i, j), max(i, j)
                # only placeholder starts are absorbed: a start named from source is real (hand-written
                # asm, e.g. libultra's exceptasm, branches between its routines)
                if all(g.name.startswith("func_") for g in ff[lo + 1:hi + 1]):
                    reach[lo] = max(reach[lo], hi)
    out: list[Func] = []
    i = 0
    while i < len(ff):
        cur, hi = ff[i], reach[i]
        k = i + 1
        while k <= hi and k < len(ff) and ff[k].vram == cur.end():
            hi = max(hi, reach[k])
            if pads is not None:
                pads.append((cur.seg, ff[k].vram, ff[k].rom, 0, f"joined {ff[k].name} to {cur.name} (a branch crosses)"))
            cur.absorb(ff[k])
            k += 1
        out.append(cur)
        i = k
    return out


def split_at_pointers(ff: list[Func], ptrs: set[int], refs: Counter, pads: list | None,
                      jtbl: set[int]) -> list[Func]:
    out: list[Func] = []
    for f in ff:
        cuts = sorted(p for p in ptrs if f.vram < p < f.end() and not p % 4 and can_start(f, (p - f.vram) // 4)
                      and not returns_inside(f, (p - f.vram) // 4, jtbl))
        pieces = [f]
        for p in reversed(cuts):
            g = f.split_off((p - f.vram) // 4)
            refs[g.name] += 1
            pieces.insert(1, g)
            if pads is not None:
                pads.append((f.seg, g.vram, g.rom, 0, f"split {f.name} at a data pointer"))
        out += pieces
    return out


def parse_asm(ver: str, pads: list | None = None) -> list[Func]:
    """Functions of one version, split at data pointers and with junk padding trimmed; pads are
    appended to `pads` as (seg, vram, rom, size, where)."""
    funcs: list[Func] = []
    base = ROOT / "asm" / ver
    if not base.exists():
        sys.exit(f"{base} missing; run `make split VERSION={ver}`")
    refs: Counter = Counter()
    code = []
    starts: dict[str, int] = {}  # label -> address of its first instruction
    offrefs: list[tuple[str, int]] = []
    for s in sorted(base.rglob("*.s")):
        text = s.read_text(errors="replace")
        if s.relative_to(base).parts[0] != "data":
            code.append(text)
        pending = None
        for ln in text.splitlines():
            if m := GLABEL.match(ln):
                pending = m[2]
            elif pending and (m := INSN.search(ln)):
                starts[pending], pending = int(m[2], 16), None
            if not ln.startswith(("glabel ", "endlabel ", "nonmatching ")):
                refs.update(FUNCREF.findall(ln))
                offrefs += [(n, int(o, 16)) for n, o in FUNCOFF.findall(ln)]
    ptrs, jtbl = data_pointers(ver, switch_blocks(code))
    # code that takes the address of `label + offset`: a function starts there
    ptrs |= {starts[n] + o for n, o in offrefs if n in starts and not o % 4}
    for s in sorted(base.rglob("*.s")):
        if s.relative_to(base).parts[0] == "data":
            continue
        rel = s.relative_to(base)
        seg = next((m[1] for part in (*rel.parts[:-1], rel.name) if (m := SEG.match(part + "_"))), "main")
        file_funcs: list[Func] = []
        cur = None
        data = False
        last = None  # the function just closed: spimdisasm leaves trailing nops outside it
        in_text = True
        for ln in s.read_text(errors="replace").splitlines():
            if ln.startswith(".section"):  # a C TU's function file carries its migrated .rodata
                in_text = ln.split()[1].startswith(".text")
                continue
            if not in_text:
                continue
            m = GLABEL.match(ln)
            if m and data and cur is not None and m[1] == "dlabel":
                continue  # a label inside a data block
            if m:
                cur = Func(m[2], ver, seg, s.relative_to(ROOT))
                data, last = m[1] == "dlabel", None
                continue
            if cur is None:
                if last is None or not (m := INSN.search(ln)) or int(m[2], 16) != last.end():
                    continue
                cur = last
            if ENDLABEL.match(ln) and cur is last:
                cur = None
                continue
            if ENDLABEL.match(ln):
                if not cur.words:
                    pass
                elif not data or cur.name.startswith("func_"):
                    file_funcs.append(cur)
                    last = cur
                elif pads is not None:
                    n = 4 * len(cur.words)
                    junk = n < PAD_MAX and not cur.end() % 0x10
                    pads.append((seg, cur.vram, cur.rom, n, "" if junk else f"data in .text ({cur.name})"))
                cur = None
                continue
            m = LABEL.match(ln)
            if m:
                cur.labels[m[1]] = len(cur.words)
                continue
            m = INSN.search(ln)
            if not m:
                continue
            rom, vram, word, mnem, ops = int(m[1], 16), int(m[2], 16), int(m[3], 16), m[4], m[5]
            if mnem == ".word":  # code that spimdisasm emitted as data: decode it
                ins = rabbitizer.Instruction(word, vram=vram)
                mnem, _, ops = ins.disassemble().partition(" ") if ins.isValid() else ("INVALID", "", "")
                ops = ops.strip()
                cur.labels[f"@{vram:X}"] = len(cur.words)
                if ins.isValid() and ins.isBranch():
                    cur.targets.append(f"@{ins.getBranchVramGeneric():X}")
                    cur.branches.append((len(cur.words), cur.targets[-1]))
            elif t := BRANCH_TARGET.search(ops):
                cur.targets.append(t[1])
                cur.branches.append((len(cur.words), t[1]))
            elif mnem.startswith("b") and mnem not in CALL_BRANCHES and mnem != "break" and (t := FUNC_TARGET.search(ops)):
                cur.branches.append((len(cur.words), t[1]))
            if cur.vram is None:
                cur.vram, cur.rom, cur.first_ops = vram, rom, ops.strip()
            mask = 0xFFFFFFFF
            if mnem in ("jal", "j"):
                mask = 0xFC000000
            elif "%hi(" in ops or "%lo(" in ops:
                mask = 0xFFFF0000
            op = word >> 26
            # immediate-insensitive form: drop imm16 of I-type ALU/load/store ops too
            imm_mask = mask
            if op not in (0, 0x10, 0x11, 0x12, 0x13) and op not in (2, 3) and not (4 <= op <= 7 or 0x14 <= op <= 0x17):
                imm_mask = mask & 0xFFFF0000
            cur.words.append(word)
            cur.ops.append(ops.strip())
            cur.masked.append(word & mask)
            cur.imm_masked.append(word & imm_mask)
            cur.mnems.append(mnem)
            cur.exits.append(mnem in JUMPS or mnem == "eret" or
                             (mnem in ("bgez", "beq") and ops.strip().startswith("$zero, ")
                              and (mnem == "bgez" or ops.strip().startswith("$zero, $zero"))))
        file_funcs = split_at_pointers(join_branches(file_funcs, refs, pads), ptrs, refs, pads, jtbl)
        file_funcs = split_at_returns(rejoin_delay_slots(file_funcs, ptrs, refs), jtbl, pads)
        funcs += strip_pads(file_funcs, refs, pads)
    for f in funcs:
        f.ref = refs[f.name] > 0
    funcs.sort(key=lambda f: (f.seg, f.vram))
    return funcs


def pad_shaped(f: Func) -> bool:
    """Unreferenced, shorter than a pad and ending on a 0x10 boundary: junk if the other version
    has no counterpart (stale memory often holds small getters/setters)."""
    return not f.ref and 4 * len(f.words) < PAD_MAX and not f.end() % 0x10


def strip_pads(ff: list[Func], refs: Counter, pads: list | None) -> list[Func]:
    out: list[Func] = []
    # a one-word piece cut off at a data pointer or before a prologue runs into the next function
    merged: list[Func] = []
    for f in ff:
        prev = merged[-1] if merged else None
        alloc = lambda g: g.mnems[0] == "addiu" and g.ops[0].startswith("$sp, $sp, -")
        # (a lone prologue word before a function with its own prologue is junk)
        if prev and len(prev.words) == 1 and prev.end() == f.vram and prev.falls_through() \
                and (refs[prev.name] or alloc(prev) and not alloc(f)):
            if pads is not None:
                pads.append((f.seg, f.vram, f.rom, 0, f"merged {f.name} into {prev.name}"))
            prev.absorb(f)
        else:
            merged.append(f)
    ff = merged
    i = 0
    while i < len(ff):
        f = ff[i]
        k = f.head_pad(refs)
        if k is not None:
            # an unreferenced malformed piece right before the head (a stray word after a return)
            # belongs to the same pad
            prev = out[-1] if out else None
            lead = prev if prev and prev.end() == f.vram and not refs[prev.name] and prev.malformed() \
                and 4 * (len(prev.words) + k) < PAD_MAX else None
            if lead:
                out.pop()
            if pads is not None:
                p = lead or f
                pads.append((f.seg, p.vram, p.rom, f.vram + 4 * k - p.vram, f"head of {f.name}"))
            f.cut_head(k)
        k = f.tail_pad()
        if k is None:
            k = f.dead_tail()
        tail = 0
        if k is not None:
            tail = 4 * (len(f.words) - k)
            if pads is not None:
                pads.append((f.seg, f.vram + 4 * k, f.rom + 4 * k, tail, f"tail of {f.name}"))
            f.trim(k)
        # a run of unreferenced fragments up to a 0x10 boundary, under PAD_MAX bytes, with a malformed
        # or stray one (judged without junk tails)
        j, size, bad = i, tail, False
        end = lambda j: ff[j].end() + (tail if j == i else 0)
        while j < len(ff) and not refs[ff[j].name] and (j == i or ff[j].vram == end(j - 1)):
            size += 4 * len(ff[j].words)
            bad = bad or ff[j].malformed() or ff[j].stray()
            if size >= PAD_MAX or not end(j) % 0x10:
                break
            j += 1
        if j < len(ff) and j >= i and not refs[ff[j].name] and size < PAD_MAX and not end(j) % 0x10 and bad:
            if pads is not None:
                if tail:
                    pads.pop()  # the tail is part of this pad
                pads.append((f.seg, f.vram, f.rom, size, ""))
            i = j + 1
            continue
        prev = out[-1] if out else None
        if prev and prev.vram + 4 * len(prev.words) == f.vram and prev.falls_through():
            if pads is not None:
                pads.append((f.seg, f.vram, f.rom, 0, f"merged {f.name} into {prev.name}"))
            prev.absorb(f)
        else:
            out.append(f)
        i += 1
    return out


def lis_pairs(pairs: list[tuple[int, int]]) -> list[tuple[int, int]]:
    """Longest subsequence of (i, j) pairs (sorted by i) with strictly increasing j."""
    pairs.sort()
    tails, tails_idx, prev = [], [], [-1] * len(pairs)
    for k, (_, j) in enumerate(pairs):
        p = bisect.bisect_left(tails, j)
        if p == len(tails):
            tails.append(j)
            tails_idx.append(k)
        else:
            tails[p] = j
            tails_idx[p] = k
        prev[k] = tails_idx[p - 1] if p > 0 else -1
    out, k = [], tails_idx[-1] if tails_idx else -1
    while k >= 0:
        out.append(pairs[k])
        k = prev[k]
    return out[::-1]


def ratio(a: Func, b: Func) -> float:
    return difflib.SequenceMatcher(None, a.mnems, b.mnems, autojunk=False).ratio()


def match(ref: list[Func], oth: list[Func], min_ratio: float) -> list[tuple[Func | None, Func | None, str, float]]:
    """Match segment by segment."""
    out = []
    for seg in sorted({f.seg for f in ref} | {f.seg for f in oth}):
        out += match_seg([f for f in ref if f.seg == seg], [f for f in oth if f.seg == seg], min_ratio)
    return out


def match_seg(ref: list[Func], oth: list[Func], min_ratio: float) -> list[tuple[Func | None, Func | None, str, float]]:
    rk, ok = Counter(f.key() for f in ref), Counter(f.key() for f in oth)
    oidx = {f.key(): j for j, f in enumerate(oth) if ok[f.key()] == 1}
    cand = [(i, oidx[f.key()]) for i, f in enumerate(ref) if rk[f.key()] == 1 and f.key() in oidx]
    anchors = lis_pairs(cand)

    result = []
    bounds = [(-1, -1), *anchors, (len(ref), len(oth))]
    for (i0, j0), (i1, j1) in zip(bounds, bounds[1:]):
        ra, ob = ref[i0 + 1:i1], oth[j0 + 1:j1]
        # in-order greedy pairing inside the gap (DP alignment on similarity)
        n, m = len(ra), len(ob)
        if n and m:
            sim = [[ratio(a, b) for b in ob] for a in ra]
            dp = [[0.0] * (m + 1) for _ in range(n + 1)]
            for x in range(n - 1, -1, -1):
                for y in range(m - 1, -1, -1):
                    take = sim[x][y] + dp[x + 1][y + 1] if sim[x][y] >= min_ratio else -1
                    dp[x][y] = max(dp[x + 1][y], dp[x][y + 1], take)
            x = y = 0
            while x < n and y < m:
                s = sim[x][y]
                if s >= min_ratio and dp[x][y] == s + dp[x + 1][y + 1]:
                    result.append((ra[x], ob[y], classify(ra[x], ob[y]), s))
                    x += 1
                    y += 1
                elif dp[x][y] == dp[x + 1][y]:
                    result.append((ra[x], None, "only-ref", 0.0))
                    x += 1
                else:
                    result.append((None, ob[y], "only-other", 0.0))
                    y += 1
            result += [(a, None, "only-ref", 0.0) for a in ra[x:]]
            result += [(None, b, "only-other", 0.0) for b in ob[y:]]
        else:
            result += [(a, None, "only-ref", 0.0) for a in ra]
            result += [(None, b, "only-other", 0.0) for b in ob]
        if i1 < len(ref):
            result.append((ref[i1], oth[j1], "same", 1.0))
    # out-of-order pass: leftovers with identical masked bytes moved relative to their neighbours
    # (only functions of 4+ instructions whose bytes are unique among the leftovers)
    lo_ref = {i: r for i, r in enumerate(result) if r[2] == "only-ref" and len(r[0].words) >= 4}
    kc = Counter(r[1].key() for r in result if r[2] == "only-other")
    kc.update(r[0].key() for r in lo_ref.values())
    lo_oth = {r[1].key(): i for i, r in enumerate(result) if r[2] == "only-other" and kc[r[1].key()] == 2}
    drop = set()
    for i, (a, _, _, _) in lo_ref.items():
        j = lo_oth.pop(a.key(), None) if kc[a.key()] == 2 else None
        if j is not None:
            result[i] = (a, result[j][1], "moved", 1.0)
            drop.add(j)
    return [r for k, r in enumerate(result) if k not in drop]


def same_but_head(a: Func, b: Func) -> tuple[Func, int] | None:
    """(the longer function, d) if it is the other one with d < 4 extra leading words: a junk head
    that the other version's pad check found (its own head words differ, or it would have found
    this one too)."""
    longer, shorter = (a, b) if len(a.words) > len(b.words) else (b, a)
    d = len(longer.words) - len(shorter.words)
    if not 0 < d < 4 or longer.masked[d:] != shorter.masked or longer.ref or (longer.vram + 4 * d) % 0x10 \
            and not shorter.vram % 0x10:
        return None
    return longer, d


def classify(a: Func, b: Func) -> str:
    if a.key() == b.key():
        return "same"
    if len(a.words) == len(b.words) and a.imm_key() == b.imm_key():
        return "imm"
    return "changed"


def placeholder_name(ver: str, vram: int) -> str:
    """func_[<ver>_]<vram>; only the reference version (us) has no version tag."""
    return f"func_{ver}_{vram:08X}" if ver != "us" else f"func_{vram:08X}"


def placeholder(f: Func) -> str:
    return placeholder_name(f.ver, f.vram)


def prune(rows: list[dict], starts: dict[str, set[int]]) -> list[dict]:
    """Drop placeholder function rows (status auto) whose address is no function start in any
    version: pieces of a function, or junk, that an earlier mapping took for a start."""
    keep, gone = [], []
    for r in rows:
        if r["kind"] == "func" and r["status"] == "auto" and re.fullmatch(r"func_(pal_)?[0-9A-F]{8}", r["name"]) \
                and not any(r[v] and int(r[v], 16) in starts[v] for v in starts):
            gone.append(r["name"])
        else:
            keep.append(r)
    if gone:
        print(f"atlas: pruned {len(gone)} row(s): {' '.join(gone[:20])}{' ...' if len(gone) > 20 else ''}")
    return keep


def apply(rows_map, ref: str, other: str, paired_only: bool = False, prune_rows: bool = False) -> None:
    rows = atlas.read_csv(atlas.SYMBOLS, atlas.SYM_FIELDS)
    if prune_rows:
        starts = {ref: set(), other: set()}
        for a, b, kind, _ in rows_map:
            for f in (a, b):
                if f is not None and kind != "pad":
                    starts[f.ver].add(f.vram)
        rows = prune(rows, starts)
    by_addr = {(v, int(r[v], 16)): r for r in rows for v in atlas.VERSIONS if r[v]}
    added = filled = conflicts = 0
    for a, b, kind, _ in rows_map:
        if kind == "pad" or (paired_only and kind not in ("same", "imm", "moved")):
            continue
        ra = by_addr.get((ref, a.vram)) if a else None
        rb = by_addr.get((other, b.vram)) if b else None
        if a and b:
            if ra and rb and ra is not rb:
                print(f"conflict: {ra['name']} ({ref}) and {rb['name']} ({other}) are separate rows but matched")
                conflicts += 1
                continue
            row = ra or rb
            if row is None:
                row = {k: "" for k in atlas.SYM_FIELDS}
                row.update(name=placeholder(a), kind="func", status="auto")
                rows.append(row)
                added += 1
            for v, f in ((ref, a), (other, b)):
                if row[v] and int(row[v], 16) != f.vram:
                    print(f"conflict: {row['name']} has {v}={row[v]}, matcher says {f.vram:08X}")
                    conflicts += 1
                elif not row[v]:
                    row[v] = f"{f.vram:08X}"
                    filled += 1
            by_addr[(ref, a.vram)] = by_addr[(other, b.vram)] = row
        else:
            f = a or b
            v = ref if a else other
            if by_addr.get((v, f.vram)):
                continue
            row = {k: "" for k in atlas.SYM_FIELDS}
            row.update(name=placeholder(f), kind="func", status="auto")
            row[v] = f"{f.vram:08X}"
            rows.append(row)
            by_addr[(v, f.vram)] = row
            added += 1
    atlas.write_csv(atlas.SYMBOLS, atlas.SYM_FIELDS, sorted(rows, key=atlas.sort_key))
    print(f"atlas: {added} row(s) added, {filled} address(es) filled, {conflicts} conflict(s)")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("other", choices=atlas.VERSIONS)
    ap.add_argument("--ref", default="us", choices=atlas.VERSIONS)
    ap.add_argument("--min-ratio", type=float, default=0.6)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--paired-only", action="store_true")
    ap.add_argument("--prune", action="store_true", help="with --apply: drop placeholder rows that are no start")
    a = ap.parse_args()

    pads: dict[str, list] = {a.ref: [], a.other: []}
    ref, oth = parse_asm(a.ref, pads[a.ref]), parse_asm(a.other, pads[a.other])
    res = match(ref, oth, a.min_ratio)
    for k, (x, y, kind, s) in enumerate(res):
        if kind == "changed" and (cut := same_but_head(x, y)):
            longer, d = cut
            pads[longer.ver].append((longer.seg, longer.vram, longer.rom, 4 * d,
                                     f"head of {longer.name} (the other version starts later)"))
            longer.cut_head(d)
            res[k] = (x, y, classify(x, y), 1.0)
    # a pad ends at an object start, so the function after it starts 0x10-aligned in both versions
    partner = {(f.ver, f.vram): g for x, y, _, _ in res if x and y for f, g in ((x, y), (y, x))}
    for k, (x, y, kind, s) in enumerate(res):
        f = x or y
        nxt = partner.get((f.ver, f.end()))
        if kind.startswith("only-") and pad_shaped(f) and not (nxt and nxt.vram % 0x10):
            res[k] = (x, y, "pad", s)
            pads[f.ver].append((f.seg, f.vram, f.rom, 4 * len(f.words), f"unpaired {f.name}"))
    for ver, ps in pads.items():
        out = ROOT / "research/version_map" / f"pads_{ver}.tsv"
        out.parent.mkdir(parents=True, exist_ok=True)
        with out.open("w", newline="") as fh:
            w = csv.writer(fh, delimiter="\t", lineterminator="\n")
            w.writerow(["seg", "vram", "rom", "size", "end", "after"])
            for seg, v, r, n, where in sorted(ps):
                w.writerow([seg, f"{v:08X}", f"{r:X}", f"{n:#x}", f"{v + n:08X}",
                            where])
        print(f"{ver}: {sum(1 for p in ps if p[3])} junk pad(s), {sum(1 for p in ps if not p[3])} split(s)/merge(s)"
              f" -> {out.relative_to(ROOT)}")

    out = ROOT / "research/version_map" / f"{a.ref}_{a.other}.tsv"
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(["seg", f"{a.ref}_vram", f"{a.ref}_name", f"{a.other}_vram", f"{a.other}_name", "kind",
                    "similarity", f"{a.ref}_insns", f"{a.other}_insns", f"{a.ref}_file"])
        for x, y, kind, s in res:
            w.writerow([(x or y).seg, f"{x.vram:08X}" if x else "", x.name if x else "", f"{y.vram:08X}" if y else "",
                        y.name if y else "", kind, f"{s:.3f}" if x and y else "",
                        len(x.words) if x else "", len(y.words) if y else "", x.file if x else y.file])

    c = Counter(k for _, _, k, _ in res)
    print(f"{a.ref}: {len(ref)} funcs, {a.other}: {len(oth)} funcs -> {dict(c)}")
    deltas = defaultdict(Counter)
    for x, y, k, _ in res:
        if x and y:
            deltas[x.seg][y.vram - x.vram] += 1
    for seg, d in sorted(deltas.items()):
        print(f"  {seg:6} deltas:", ", ".join(f"{k:+#x}:{n}" for k, n in sorted(d.items())))
    print(f"wrote {out.relative_to(ROOT)}")
    if a.apply:
        apply(res, a.ref, a.other, a.paired_only, a.prune)
    return 0


if __name__ == "__main__":
    sys.exit(main())
