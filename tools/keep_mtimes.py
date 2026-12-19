#!/usr/bin/env python3
"""Give regenerated files that did not change their old times, so make does not rebuild from them.

    tools/keep_mtimes.py OLD NEW [OLD NEW ...]     trees: before and after the regeneration
"""
import filecmp
import os
import sys
from pathlib import Path

for old, new in zip(sys.argv[1::2], sys.argv[2::2]):
    for f in Path(new).rglob("*"):
        was = Path(old) / f.relative_to(new)
        if f.is_file() and was.is_file() and filecmp.cmp(was, f, shallow=False):
            t = was.stat()
            os.utime(f, ns=(t.st_atime_ns, t.st_mtime_ns))
