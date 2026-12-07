# Pass 4 merge notes: what each worker reported and what each merge reconciled
(The "after renames" items were applied in 5de0ef9/e4577e7; what is still open is in docs/roadmap.md, "Open from pass 4".)
## G (c113724; includes sub-worker a2293bd)
- after tail renames: #pragma interface in unk_800EF238.h, #pragma implementation in tu_B4920
- class Unk_800EB46C should be Unk_800EB3C8 (ctor-named) — class rename
- stand-ins to reconcile: unk_800B8BC8.h (R1), unk_800CFC7C.h (L), unk_800F097C.h (R1), unk_80113180.h (E), unk_800F7A64.h (R2), unk_800F1B78.h (R1), unk_801113AC.h/unk_80111504.h (E)
- new headers tu_9C470.h (P's TU), tu_98F50.h (P), tu_D1840.h (E), tu_D6330.h (E) -> conflicts with owners
- GolBoundedEntity::func_8011F070 void->s32 (in L's tu_E5AB0.cpp)
- blocked tu_BA380 (26 asm): Unk_800CEAC0 0x4 Unk_800C79C0*, 0x8 u8; Unk_801274A0 0x4 game mode, 0x18 flag; Unk_800F7678 0xB05 count; Unk_800C6CA0 size 0x14; Unk_800CB950 ctor(Unk_800B4700*); D_801286E0 & Unk_800B4860/4960::unk48 -> Unk_800B8730*; Unk_800F3CE8==Unk_800C6CA0; Unk_800F252C==Unk_800B8BC8; func_800F252C 3rd s32; Unk_800B6950_Base==Unk_800B85A8 (vfunc4 s32); player derives from Unk_800B8BC8
- patterns not yet in compiler.md: u8 len addu order; float local before loop; s8 return sll/sra; i++ search loop
## U2 (74b68a1)
- after renames: tu_A1D70 delete .set aliases; tu_9FDA0 game states func_800D9898(unk18,3) -> delete unk18; tu_B00E0 NON_MATCHING branch becomes the TU (drop ifdefs, cheat-name stubs, asm), rows D_800B77E8..D_800B784C scope literal
- possible names cheat<Name> from D_801284B0 table (MAXSUBS, NOFPS, ... SUNDAY)
- game.h: Unk_800DA834, Unk_800E84B4 moved to own headers; Unk_80128620 removed (== Unk_800E84B4); D_80127950 typed in tu_9FDA0.h (overlaps L)
- fields needed: Unk_800B6950 (U1) unk3C/4C/54/5C; Unk_800E69AC::unkC10; D_801274A0 class (L) +4,+18,+20[],+90 block; Unk_800B7570 (U1) +6C text block, func_800E7650/7990; tu_AEDE0 header (U3) func_800E716C/6FF8/7214
- tu_9F5C0/9F7C0 (42 asm) blocked on Unk_800B7570 (U1) and Unk_800B8DA0 (R1)
- gen_c --check reads only the .cpp (inline bodies in a header flagged missing)
## R3 (1f6a59b)
- tu_9E530 = player controls (Unk_800B5918), not round view. Player chain: Unk_80128FD8 : Unk_800B9300 (R2 tu_C2F00) : Unk_800B8BC8 (R1 tu_BFF50) : Unk_800B4700. _Base gone. player class own header unk_80128FD8.h
- stand-ins: unk_800B9300.h (R2), unk_800B8BC8.h (R1), Unk_800B55D8 (P tu_9CA70), Unk_800B4F90 (P camera tu_98F50), Unk_800EFEBC (G tu_B78F0)
- new TU headers: tu_98F50.h tu_9C470.h tu_B3770.h tu_B38C0.h tu_B4920.h tu_BE2F0.h tu_D9920.h
- FIELD() cast macro used for missing fields: Unk_80128620 0x238..0x280 (U2 removed Unk_80128620 -> Unk_800E84B4!), Unk_801274A0 0x4/0x18, D_801274D0 0x34, Unk_800E3F40 0x60, GameSubContext::unk5DC +0x24, camera 0x2B4/0x448..454, D_80127700 +8 Unk_800B55D8*
- signature conflict: Unk_800BC6D0_Owner vfunc33(Vec3f*, Vec3f*) vs player (Vec3f*, f32*) with vfunc34(Vec3f*, f32)
- unk_800CB950.h comment stale
- tu_CA860 .rodata should start 0x800B9CC0 (needs D_800B9CC0 row + sect_split)
- obj_fit skips junk >= 0x10; m2c fails on label in delay slot
- player class name by rule is Unk_800BA688 (vtable) — rename class before player renames if done
## R1 (336ff45)
- (G's list already has func_800F1B78/func_800F1B54 Unk_800F1B78 ctor/dtor)
- tu_BFF50 accessors -> func_800FAxxx__12Unk_800B8BC8, virtuals vfunc25/36/37/41/42__12Unk_800B8BC8 (in-class; names appear once compiled). TU is #pragma implementation of an interface header; committed in ROM order; switch back once func_800F9BF8/func_800F9EEC match (research/decomp/seg2_tu_BFF50.md)
- .set aliases to delete after renames: tu_BFF50/tu_B8300: _._12Unk_80113180=func_801130E8 (E), _._12Unk_801113AC=func_80111368 (E), _._12Unk_800F097C=func_800F0958, _vt.12Unk_800B8BC8=D_800B8BC8, vfuncNN__12Unk_800B8BC8 globals; tu_C2E50: _vt.12Unk_800B8DA0=D_800B8DA0
- Unk_800BC580::vfunc7 now 4 args (tu_DE960 updated); Unk_8004D5DC::func_8004D380/3EC/4A4/4C8 u16 id -> s32 (sfx.h, tu_4DF80)
- func_800F252C 3rd arg (draft of func_800F8064 passes 2)
- same type as Unk_800B8BC8: Unk_80128FD8_Base (gone), Unk_800BC6D0_Owner, Unk_8004C158_Owner, Unk_80113994_Parent, Unk_800F252C. Unk_800CEAC0 probably Unk_800F1B78
- Unk_800C79C0 fields: 0x10 char[8] sound bank, 0x64 kind, 0x70, 0x84, 0x95 u8 count, 0x9C u16 score, 0xA8 first instance, 0xB4 db index (conflicts with existing name[8] at 0? check)
- Unk_8011AFC4 0x14 name
## U1 (7611822)
- after renames delete .set aliases in tu_AC370/tu_AFA30/tu_A2C70; un-park destructors once func_80101DDC=_._12Unk_800B9300 and func_800EB664=_._12Unk_800B85A8. AC440 local copies D_800B7090/D_800B7128, func_800E69BC/func_800E69D8 -> static local-copy rows once users match
- D_801282C0 tu blank -> src/seg2/tu_AC370, then sect_split
- skeleton headers: unk_800B8BC8.h (R1), unk_800B9300.h (R2), unk_800B85A8.h (G; vfunc4 now s32)
- Unk_801158A8 (E) fields split: 0x8 f32 scale, 0xC/0x14 colour + 3 text methods
- Unk_800051A0::vfunc3 / Unk_800048D0::vfunc3 void->s32
- Unk_800B6950 derives from Unk_800B85A8 now; free->method conversions (callers in tu_8EB0, tu_88A80, 89500, 89A50, 89D80, 8A2A0, 8A720, 98090)
- fields needed: Unk_801274A0 0x4/0xA4/0xA8; Unk_800E3F40 0x64; Unk_800CEAC0 0x84 name
- pal action tables end 112 vs 110 (UI_ACTIONS_END)
- patterns not added (slti lower bound var; pointer inc in delay slot; || adds register; do-nothing derived class)
- m2c can't type calls through vtables at nonzero vptr offsets
- MERGED (U1): master's unk_800B8BC8.h (R1), unk_800B9300.h (R2), unk_800B85A8.h (G; vfunc4 already s32) kept; U1's skeleton types dropped: `Unk_800B8BC8_Record` -> `Unk_800B7570_Props` in unk_800B7570.h (read via `props`), `_Def` -> Unk_800C79C0 (`def->kind` = `desc->unk64`; R2's `kind` is 0x5C), `_Model`/`_ModelData` -> `obj->obj->{animEntity,anims}`, `Unk_800EB424` == G's `Unk_800EB46C` (via `((Unk_800BC418*)obj)->data` like tu_C2F00); `objects` -> `items`. Unk_800B7570::vfunc26 u32 -> s32 (base's; u32 added a vtable slot and shifted vfunc60+ calls). game.h: Unk_800E69AC/Unk_800E3F40 method unions. Free decls of methods dropped (tu_A2C70.h taken from U1; tu_BCAA0.h func_800F47CC/4880 -> Unk_800C79C0 methods); master callers switched to methods: tu_CA860 func_80107500 (`hud->func_800DE4F4(lbl)`: ROM passes lbl through $a1; still matches), tu_BD9A0, tu_94AA0 (func_800DBFD0, func_800DE6AC). tu_89500/89A50/8A720 conflicts: both sides' method calls. tu_AC440 D_801274A0 raw offsets -> Unk_800CE964::unkA4/unkA8, func_800CE410 method. D_801282C0 tu -> src/seg2/tu_AC370 (merge_resolve audit shows that one row as changed: intended).
- casts to unify (U1): `(Unk_800B7570_Props*)props` (tu_AFA30 x3, tu_A2C70 x7: R1 types props as u8*); `FIELD(type, this, off)` in tu_AFA30 for 0x4B..0x4E colour bytes, 0x50 s32, 0x54/0x55 u8 counter/limit (R1/E: inside `link`, Unk_801113AC) and 0x7C Vec3f (R1: blobs/values/children) — the UI element reuses those words; `(Unk_800EB46C*)((Unk_800BC418*)obj)->data` (tu_AFA30 playAnim). Nothing parked.
## L (a9a73d6)
- not started (36): tu_85BC0 2, 86D20 2, 88A80 5 (seg3 classes), 8AF90 1, 8BA90 14, 8D9F0 2, 8E850 1, E1CC0 1, E27E0 2, E50C0 2; still asm 967F0 2, 90C10 2
- tu_E7450 new TU (GolBoundedEntity); Unk_801274A0 merged into Unk_800CE964 (unk_800CE964.h); D_801274D0 is Unk_800CFBA0* (not 800B49A4)
- Unk_80128620 got fields (game.h) — but U2 removed Unk_80128620 (== Unk_800E84B4)! reconcile at merge
- Unk_800CAFA0 unk4 is round score s32 (cast in func_800CD03C); func_800CB040/CB080 not its methods
- Unk_800F7678 (R2) fields to 0xB28 + methods; same as Unk_800F79A8
- tu_A2470.h changed: func_800DA3E8/DA770/DA588/DA5A4 take Unk_800DA834* (U2 made them methods!)
- tools/sect_split.py changed (TU run doesn't start below previous TU's atlas label)
- pad/seg2_801294E4 0x8C zero bytes unknown owner
- tu_86D20 .rodata 8-aligned at vtable 0x800B1938
- MERGED (L): game.h keeps master's includes + unk_800CE964.h; Unk_80128620 dropped for U2's Unk_800E84B4 (L's unk268..27C uses -> sides/fronts/backward/random/magoo; U2 already had 0x22C/0x230/0x234, header unchanged); stand-ins unk_800B49A4.h and unk_800CFC7C.h deleted (users include unk_800CFBA0.h; unk34 -> running, frame -> clock); R2's Unk_800F7678 header kept, L's uses renamed (unkB05 -> subscribers, unkB06 delivered, unkB07 deliveredSubs, unkB10 mode, unkB14 subPct); Unk_800CFBA0::func_800CFB3C made non-static (R2/R3 callers pass the clock in $a0; the callee ignores it); func_800CFA4C called with L's one argument in tu_BD9A0 (still matches); free decls of methods dropped (tu_967F0.h/tu_97030.h are L's; tu_A2470.h, tu_BA380.h, tu_C2F00.h, tu_CA860.h); callers switched to methods (tu_CA860, tu_9E530, tu_9FDA0, tu_94AA0, tu_97030); tu_CA860 FIELD reads of D_801274A0 (difficulty, unk18) and D_80128620 (sunday, little, noBundle) named; tu_E7450 func_8011F070 returns s32 (G's change on master).
- casts to unify (L): tu_C2F00 `timers[i].func_800CFC24((Unk_800CFC7C*)src)` and `timers[i].arg = (s32)this` (Unk_800CFC7C::arg is the owning Unk_800B9300*: R2 called it `owner`); tu_97030 `((Unk_800B9300*)e->arg)->func_800FB8D0(e->kind)`; tu_94AA0 `(Unk_800B8730*)unk48` (Unk_800B4860::unk48 is D_801286E0) and `(s32*)&...slots` for func_800F71BC/727C (R2 types the save as s32*, L as Unk_8004A6AC*); tu_97030 `(Unk_800B8730*)D_801286E0` (D_801286E0 is still `void*` in tu_CA860.h).
- open (L): R2's Unk_800F7678::thresholds is s8[4] but tu_8F7D0 sets index 4 (func_800F6EC4(4, ...)): likely s8[5] with unkB0C = thresholds[4]; tu_94AA0's func_800CC924 draft (NON_MATCHING) now calls func_800F6D74() without L's 0 (callee ignores $a1).
## U3 (01a56d4)
- after renames: drop #pragma interface in those classes' headers; tu_89500 func_800EADA4(unk24,3) -> delete unk24; drop free decl in tu_B2220.h; absorb D_800B731C into D_800B72C0 (0x268) first
- tu_AEDE0: func_800E716C/7214/72A8 share MCB* literals with draft func_800E6FF8; func_800E7548 shares EMPTY with func_800E6E74
- tu_A80B0 32 asm blocked: GameSubContext 0x188 f32, 0x18C/0x1A4 Vec3f (not GameSubContext_Sub!), Unk_800CAFA0 0xBC, Unk_800F7678 records/0xB05/0xB07, func_800F4E70 obj, D_801286E0 list, render device unk78 (vtable 0x12C), camera D_80127670
- cherry-picked R3 a6f2f58; copied unk_80128FD8.h, unk_800EFEBC.h (R3), unk_800CFBA0.h (L) -> watch for resurrecting unk_800EFEBC.h
- stand-ins unk_800B7570.h (U1), unk_800B5BF0.h (U2 tu_9F7C0)
- Unk_800B8BC8: unk5C Unk_800BBAA0* (vptr at 4), unk6C void* item desc
- after L merge: tu_B2220 (Unk_800CFBA0*)D_801274D0 casts -> D_801274D0->func_800CFAE4(x)
- tu_B2220 .rodata cut wrong: move to 0x800B8040 (step texts)
- MERGED: master's headers for Unk_800B7570/B8BC8/B9300/CFBA0/80128FD8/B6950 taken whole; unk_800EFEBC.h not resurrected; U3's Unk_801274A0/Unk_80128620/Unk_800DA834 stand-ins in game.h dropped; Unk_800EADD0 0x14 = U3's `hidden` (tu_94AA0, tu_C2F00 updated); Unk_801158A8 = master + U3's unk10/func_801152C4/func_8011549C; Unk_800E3F40 = U3's fields + both method sets
- casts to unify: func_800E7990/func_800E7A18 are called on the props block (a0 = props) by tu_B1CC0/tu_B13E0 -> `((Unk_800B7570*)desc)->f()`; U1 defines them as Unk_800B7570 methods with FIELD(0x50/0x54/0x55) -- they are Unk_800B7570_Props methods (props 0x50 hidden, 0x54 count, 0x55 index). `(const char*)func_800E79BC()` for Unk_800D991C::func_800D8A64's name (U3 reads props as its first link name). `((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(k)` in tu_B1680; `(Unk_800B7570*)names->func_800CC3B8(..)` for Unk_800B6950::func_800DE81C in tu_AEDE0's drafts; U3's unk5C (Unk_800BBAA0*) is R1's `obj` (Unk_800BC580, a subclass), unk6C is `props`
- U3's 0x4 of D_801274A0 ("game mode") renamed to L's `difficulty` (tu_B2220 comments follow)
- signature: Unk_800B6950::func_800DE778 now `u32 (const char* level)` (tu_A80B0 passes &D_8006AB10->unk17C in a1 and uses v0 unmasked; the body is unchanged)
- parked: nothing
## P (4f475de)
- D_800B55D8 is static local copy _vt.12Unk_800B55D8 (scope static already) — tu_9CA70 rename? listed as static copy, not renamed
- tu_984C0 aliases _._12Unk_800B9300 = func_80101DDC (R2)
- delete .set aliases at end of each file after renames
- 98F50 7 asm: physics func_800D11D0/1F6C/268C (big); D0F74/30E8/3224/32F0 need others' classes
- Unk_80004458_Entry: unk0 InputDevice*, unk4 two halfwords button at 6; InputDevice::Callback is Unk_80004458_Base
- D_80127680 button map in tu_9C470 piece but only tu_9D0B0 data points to it
- m2c drops this on methods
- MERGE (delegate): casts added for the coordinator: tu_CA860 func_8010691C `D_80127670->func_800D4450((f32*)&p, (f32*)&s)` (P's Unk_800D4674::func_800D4450 takes f32*; callers have Vec3f); tu_9E530 Unk_800B5918::vfunc1 clears `((s32*)maps)[i]` i=5..0 (master's `unk1C[6]` is P's `maps[3]`); tu_9D0B0 func_800D5A9C `((Unk_800B5918*)handlers[1])->func_800D7030(1)` (R3's method, P had a free call).
- MERGE: P's func_800D33CC takes TriData* (master's decl, Unk_800EFF10::func_800EFC40's type) instead of void*; P's free calls to func_800EFC40/func_800CEA74/func_800CEA3C/func_800DD8D8 now call the owners' methods (Unk_800EFF10, Unk_800CE964, Unk_800B6950).
- MERGE: dropped P's include/types/unk_800EFEBC.h (G's unk_800EFF10.h has the class; unk_800B4F90.h includes that); kept master's unk_800B8BC8.h/unk_800B9300.h whole (P's extra vfuncs 25/36/37/41/42 are inline there). Master's Unk_800B4F90::unk2C8 is P's springVel; Unk_800B55D8::stick is P's axes. Nothing parked.
## R2 (99aadff)
- func_800FBA94 interpreter 0x3568 asm
- R2 copies of others: Unk_800B8BC8 (R1), Unk_800F0B74 (R1), Unk_800B49A4/Unk_800CFC7C (L; L says D_801274D0 is Unk_800CFBA0 not 800B49A4!), Unk_800EC440 (G), Unk_80112BE0/Unk_8010CF90 (E)
- Unk_800F252C == Unk_800B9300; Unk_800F3CE8 == Unk_800C6CA0. D_80128710 Unk_800F537C*, D_801286E0 Unk_800B8730*
- Unk_800E3F40 u8 0x2C, word 0x63C; player object at 0x520
- many new TU headers for others: tu_8E850 98F50 B31D0 B4920 B8300 D5370 D6330 D0250
- merged (reconciliation): Unk_800B8BC8_Group == R1's Unk_800F0CF8 (descs/objects/numDescs/numObjects; func_800F09E0 is its method); R2's base names -> R1's (childCount->numChildren, points->items, unk7C->blobs, unk80->values, startPos/Dir/Up->offset/dir/up, via Unk_800B8BC8:: where Unk_800B9300::dir shadows); Unk_800B9300_Cmd removed == G's Unk_800EAEE4 (key/group/variant = unk0/unk4/unk5; func_800EADF0/func_800EAE40 are its methods); Unk_800EC440 R2 names -> G's (cmdCount countA, effectCount unk50, effects unk54, timerCount count28, timers unk28, varCount count1C, vars unk1C, stateCount count8)
- Unk_80112BE0 (R2 stand-in) == Unk_80113180 (E, by ctor): unk_80112BE0.h deleted, count at 0xF and func_80112BE0 added to master's unk_80113180.h stand-in. Unk_800F7A64: G's stand-in unk_800F7A64.h deleted, R2's (unk_800F7678.h) kept with func_800F7AAC/7AE8 taking s32 (tu_B38C0's callers pass their s32 on untruncated). R2's Unk_800CFC7C (in unk_800B49A4.h) folded into the unk_800CFC7C.h stand-in (L owns both, not merged)
- signatures: Unk_800B9300 and subclasses vfunc26(u32)->s32 (R1's; the NON_MATCHING func_800FB360 copies it to a u32 local); vfunc35 2nd param Vec3f* (R1's); func_8010185C gained `u8 st` (ROM: tu_CA860's callers set $a2 = state; callee ignores it); func_800FA530() keeps R1's no-arg form (tu_BD9A0 draft passed `other`)
- tu_CA860 (R3) moved to R2's names: unkD4..D6 state/action/anim, props->script, unkDC->Unk_800B9300::actions (player's own `actions` at 0x254 shadows), unk104 varCount, values(0x108)->vars, unk13C->speed, Unk_800B9300_Link->Unk_800F7678_Entry (subscriber/delivered/bonus); free calls -> methods (func_800EC374, func_800F5120/func_800F4854, func_800F6144)
- free decls dropped, callers now call methods: tu_C2F00.h func_800FB8D0/func_80100EB8/func_80100F78 (callers tu_B8300, tu_BA380, tu_BFF50, tu_B4920); tu_BA380.h func_800F3DFC; tu_B4920.h func_800EE6E8 (-> D_80129040->grid); tu_B38C0.h func_800EC374; tu_B8300/tu_BFF50/tu_CA860 BCFA0 free calls -> Unk_800F537C methods
- casts for the coordinator to unify: (u8) on Unk_800EC440::func_800EC374 results (tu_C2F00 x3, tu_CA860 x1: ROM callers mask, callee returns s32); (s8) on Unk_800B9300::func_80100FF0 results (tu_BA380 func_800F33E4, tu_CA860 x13: ROM callers sign-extend, callee returns the lw); (Unk_800BC8F8*) on func_800F97B8/func_80100F78 results (tu_C2F00, tu_CA860, tu_B4920); (Unk_800B9300*) on func_800FF434 (tu_CA860) and on Unk_800B8BC8* objects passed to Unk_800B9300 methods (tu_B8300, tu_BA380, tu_BFF50); (Unk_800BC418*)obj for ->data (tu_C2F00 x2; R1's obj is Unk_800BC580*); (Unk_800F537C*)D_80128710 (void* in tu_CA860.h; tu_B8300, tu_BFF50, tu_CA860); (Unk_800B8730*)D_801286E0; *(Vec3f*)D_8012765C (camera, tu_CA340); (char(*)[8])script->unk54 (G's u8*); (s32*) on Unk_800B9300::actions[action] in tu_CA860 func_80106140; (f32*)/(Vec3f*) on func_800F7DC0's u8 buffers (tu_C2F00 draft); (Unk_800CEAC0*) on func_800F1C40 result
- still open: free func_800F3C08/func_800F3CE8 in tu_BA380.h coexist with Unk_800B8730 methods (master's state); Unk_800F3CE8 == Unk_800C6CA0 not unified; nothing parked
## E (6c33dab)
- 15 asm left: D1840 80109460/801096A4/80109894(0x3270)/8010CB68; D7A70 8010F880; D85A0 801101C0/80110968; D9020 80110C40; DBE20 80113A40/80113FE0/801142A0/8011450C/801148F4/80114BB0/801155A8
- tu_D9920 = path class (Unk_80113180), not world-object base
- after Unk_801158A8 rename: tu_88A80/89D80/8A2A0 use delete instead of func_8011587C(p,3); drop .set aliases
- D_80129040 moved tu_D6330 -> tu_D9810 (defined there); D_80129020 defined in tu_D5370
- player needs 0x254 u32 flags (func_80107A40 parked), six Unk_800EFEBC at 0x260 (R3 has), 0x234; player derives from Unk_800B9300 (R3 has)
- Unk_80128620 word at 0x254 (now Unk_800E84B4)
- Unk_800CB950 inline ctor (Unk_800B4700*, Unk_800B4700*)
- MERGED (delegate): E's Unk_801113AC/Unk_8011141C (tu_D9670), Unk_80111504, Unk_80113180, Unk_801158A8 headers win. Folded in master's: Unk_8011141C fields `prev`/`next` (Unk_800B8BC8*, E had unk0/unk4) and Unk_801113AC `nodes`/`last`/`lastTime` (E's unk0/unk1C/unk20; E's `cur`/`next` kept, master had lo/hi unused); Unk_801158A8 `unkC`, the colour note on unk14, methods func_801142A0/func_80114BB0 (now `void* dev` like E's other text methods; U1/U3 `->unk8` -> `->scale` in tu_AEDE0/tu_B2220). Unk_80111504 is E's (members `unk0` Unk_800EFF10, `table` Unk_800EF238, not a base): master's `D_80129040->grid.` -> `->table.`, `D_80129040->func_800EFCE4` -> `->unk0.func_800EFCE4` (tu_B4920, tu_BFF50, tu_C2F00, tu_CA860); its comment keeps G's "collision manager" description. D_80129040 extern moved to src/seg2/tu_D9810.h, tu_D6330.h deleted.
- Unk_8010CF90 (R2's stand-in for the behaviour base) == E's Unk_800BB200 (vtable-named): unk_8010CF90.h deleted, Unk_800B9300::actions is Unk_800BB200**; tu_C2F00 calls D_80129020->func_8010CF90/func_8010D23C as Unk_8010D22C methods (tu_D5370.h: D_80129020 typed Unk_8010D22C*, free decls dropped); vfunc2 in the NON_MATCHING func_800FEFFC now passes an Unk_800BB200_Arg union.
- Master's headers kept: unk_800B8BC8.h, unk_800B9300.h, unk_800EF238.h, unk_800EFF10.h, unk_800F0B74.h, game.h; unk_800EFEBC.h not resurrected (includes -> unk_800EFF10.h). E's uses renamed: world->obj, unk70->desc (name -> names[0][0], unk98 -> flags), paths->items, leader->parent, sound->sounds, homePos/Dir/Up -> offset/Unk_800B8BC8::dir/up, list->groups, pathIndex->unk10D, unk144->animSpeed, unkD4->state; player 0x254 -> `actions`, probes -> unk260..unk47C, D_80128620 0x254 -> `moon` (accessors dropped).
- Subclass vfunc26(u32) -> s32 (E's five Unk_800B9300 subclasses; u32 added a vtable slot).
- Unk_800F0B74 ctor/dtor: R1 had them in-class (inlined everywhere) but tu_CFE20/tu_C2F00 call func_800F0B74/func_800F0B50 out of line in the ROM: header now declares them (ctor asm("func_800F0B74")), tu_B8300 defines them `inline` before its first user. R1 size 0x1C kept (E had 0x20; still matches).
- func_8010CE7C takes TriData* (G's header); E's s32.
- Un-parked func_80107A40 (tu_CFE20 vfunc59; its vtable is compiled now) with player->actions.
- casts to unify (E): `(Unk_800B9300*)obj->target` (tu_D6680; R2 types target GolWorldEntity*); `(Unk_800B9300*)obj->parent` and `(s8)` on `state` (tu_D0A00 draft); `*(u16*)&obj->flags & 1` (tu_D6FC0; E read 0x94's high half through a union); `(u8)items[i].count` in tu_C2F00 (E's Unk_80113180::count is u32 at 0xC; the ROM reads its low byte, lbu 0xF).
- NON_MATCHING drafts (check-nm): U3's `text->unk10` -> `font`, `->unk8` -> `scale` (tu_B1680/B13E0/B1CC0); tu_D9920.h free func_80112260 dropped, tu_CA860 draft calls `items->func_80112260(...)`; tu_B4920 draft `Unk_800CB950 msg((Unk_800B4700*)NULL, NULL, 0x27)` (the new two-pointer ctor made NULL ambiguous); tu_D0BF0 draft `target` is GolWorldEntity*, `near` Unk_800B8BC8*, compared through `(Unk_800B8BC8*)target`.
- more casts to unify (E drafts): `(TriData*)info` for func_800EFAE0 (tu_D5660; E passed a u8[0x38] buffer); `(Unk_800BC8F8*)` on func_80100F78 results (tu_D5660 x2, tu_D69F0; same as R2's) whose parameter is R2's s8 (E: s32).
- parked: nothing new; func_80108620 (tu_D0A00) and func_8010CD58 (tu_D1840) stay NON_MATCHING tier 1 (E's).
