#!/usr/bin/env python3
# Remove free declarations from src/**/tu_*.h for functions the compiler reports as
# "X::f(...) redeclared as non-member function" (they became methods).
import re,sys,glob
names=set(re.findall(r"`\w+::(func_[0-9A-F]{8})\(", sys.stdin.read()))
for h in glob.glob('src/*/tu_*.h'):
    s=open(h).read(); o=s
    for n in names:
        s=re.sub(r'^[^\n;#]*\b'+n+r'\s*\([^;]*\);[^\n]*\n','',s,flags=re.M)
    if s!=o: open(h,'w').write(s); print('edited',h)
print(sorted(names))
