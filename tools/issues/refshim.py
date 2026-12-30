#!/usr/bin/python3 -I
# refshim.py: stands in for `ftlc` when the example is built with a reference compiler. driver.py writes it into
# the cell as .ref/ftlc. gcc/g++, or clang/clang++ when REF_CC=clang (with whatever C++ library clang uses on the
# machine; in the published runs that is libstdc++, the same as g++).
# g++ for C++ sources, gcc for C only; -std=gnu++23 / -std=gnu23 when the command names no standard
# (the defaults that `ftlc --help` documents); options that only ftlc has are dropped or mapped.
import sys, os, re
a = sys.argv[1:]
if a and a[0] == 'run':  # ftlc run <file> [args]: compile and run
    exe = './.ref-run-exe'
    r = os.spawnv(os.P_WAIT, sys.argv[0], [sys.argv[0], a[1], '-o', exe])
    if r: sys.exit(r)
    os.execv(exe, [a[1]] + a[2:])
out = []; srcs = []; has_std = False; i = 0
while i < len(a):
    x = a[i]
    if x in ('--cache', '--no-cache') or x.startswith('--cache='): pass
    elif x == '-j': i += 1
    elif re.match(r'^-j\d+$', x): pass
    elif x == '-fstrict-std': out.append('-pedantic-errors')
    elif x.startswith('--color='): pass
    else:
        out.append(x)
        if x.startswith('-std='): has_std = True
        if not x.startswith('-') and re.search(r'\.(c|cpp|cc|cxx|C|c\+\+)$', x) and (i == 0 or a[i - 1] != '-o'): srcs.append(x)
    i += 1
cxx = any(not s.endswith('.c') for s in srcs); c = any(s.endswith('.c') for s in srcs)
link = not any(x in ('-c', '-fsyntax-only', '-E', '-S') for x in out)
CC, CXX = ('clang', 'clang++') if os.environ.get('REF_CC') == 'clang' else ('gcc', 'g++')
extra0 = ['-fdiagnostics-color=never'] + (['-pedantic-errors'] if os.environ.get('REF_PEDANTIC') else [])
if c and cxx:
    # C and C++ files in one command: each language gets its own compile, as ftlc does it, then one link
    rest = [x for x in out if x not in srcs]
    if '-o' in rest and link: k = rest.index('-o'); target = rest[k:k + 2]; rest = rest[:k] + rest[k + 2:]
    else: target = []
    flags = [x for x in rest if x.startswith('-') and not x.startswith(('-l', '-L'))]
    objs = []
    for sfile in srcs:
        isc = sfile.endswith('.c'); drv = CC if isc else CXX
        f2 = [x for x in flags if not x.startswith('-std=') or (('++' in x) != isc)]
        if not any(x.startswith('-std=') for x in f2): f2 = ['-std=gnu23' if isc else '-std=gnu++23'] + f2
        if link:
            o = '.ref-' + sfile.replace('/', '_') + '.o'; objs.append(o)
            r = os.spawnv(os.P_WAIT, '/usr/bin/' + drv, [drv] + extra0 + f2 + ['-c', sfile, '-o', o])
        else:
            r = os.spawnv(os.P_WAIT, '/usr/bin/' + drv, [drv] + extra0 + f2 + [sfile])
        if r: sys.exit(1)
    if not link: sys.exit(0)
    nonflag = [x for x in rest if not x.startswith('-') or x.startswith(('-l', '-L'))]
    os.execv('/usr/bin/' + CXX, [CXX] + [x for x in flags if not x.startswith('-std=')] + objs + nonflag + target + ['-lm'])
if c and not cxx: drv = CC; std = ['-std=gnu23']; tail = ['-lm'] if link else []
elif c and cxx: drv = CC; std = ['-std=gnu23', '-std=gnu++23']; tail = ['-lstdc++', '-lm'] if link else []
else: drv = CXX; std = ['-std=gnu++23'] if srcs else []; tail = []
if has_std: std = []
extra = ['-fdiagnostics-color=never']
if os.environ.get('REF_PEDANTIC'): extra.append('-pedantic-errors')
os.execv('/usr/bin/' + drv, [drv] + std + extra + out + tail)
