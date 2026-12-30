#!/usr/bin/env python3
"""run.py: runs the extracted example of every issue on every release and with the reference compilers.

  run.py <issues.jsonl> <cells.jsonl> [--only-ftlc] [--cases FILE] [issue numbers...]
  run.py --versions <versions.json>

One cell = one case of one issue on one target = one call of the sandbox (box.sh), with driver.py inside it running
the steps. Cells run one at a time. Results are appended to <cells.jsonl>, one JSON line per cell; cells already in
the file are skipped, so an interrupted run can be started again. The cells file holds program output and stays in
the work folder; analyze.py turns it into the repository's data.

Environment:
  FTLC_WORK  work folder; cell folders are made (and removed again) under $FTLC_WORK/run/
  FTLC_BIN   folder with one sub-folder per release holding its `ftlc` (FTLC_BIN/0.5.7/ftlc); default $FTLC_WORK/bin
  FTLC_BOX   the sandbox script; default box.sh next to this file
--cases FILE: a JSON list of [issue, case] pairs to run (used for the second run of selected cases).
"""
import json, sys, os, subprocess, time, shutil, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract as X

MAX_CASES = 12
REFS = ['gcc', 'gcc-pedantic', 'clang', 'clang-pedantic']
TARGETS = X.VERSIONS + REFS
NOT_RUN = ('skip', 'refline', 'refline-run')      # the reporter's own gcc/clang lines are not run: the references are run the same way for all


def plan_sha(case):
    """names the example as it was run: a cell made from another reading of the issue is not used"""
    return hashlib.sha256(json.dumps([case['files'], [[s['kind'], s['join'], s['raw']] for s in case['steps']]], sort_keys=True).encode()).hexdigest()[:16]


def plan_for(case, target, bindir):
    steps = []
    for i, s in enumerate(case['steps']):
        k = s['kind']
        if k in NOT_RUN: continue
        st = {'i': i, 'kind': k, 'join': s['join']}
        if s['complex']: st['sh'] = s['raw']
        else:
            env = {}; a = X.strip_prefix(list(s['argv']), env)
            if k in ('compile', 'compile-run'): a[0] = 'ftlc'
            st['argv'] = a
            if env: st['env'] = env
        steps.append(st)
    p = {'files': case['files'], 'steps': steps, 'budget': 80, 'step_seconds': 60, 'env': {}}
    if target in REFS:
        p['shim'] = open(os.path.join(HERE, 'refshim.py')).read(); p['path'] = '@ref'
        if target.endswith('-pedantic'): p['env']['REF_PEDANTIC'] = '1'
        if target.startswith('clang'): p['env']['REF_CC'] = 'clang'
    else: p['path'] = os.path.join(bindir, target)
    return p


def run_cell(box, cell, plan, driver):
    shutil.rmtree(cell, ignore_errors=True); os.makedirs(cell)
    t0 = time.time()
    p = subprocess.run([box, cell, '/usr/bin/python3', '-I', '-c', driver], input=json.dumps(plan).encode(), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    wall = round(time.time() - t0, 3)
    steps = []; done = False
    for l in p.stdout.decode('utf-8', 'replace').split('\n'):
        try: j = json.loads(l)
        except ValueError: continue
        if isinstance(j, dict) and j.get('done'): done = True
        elif isinstance(j, dict) and 'i' in j: steps.append(j)
    shutil.rmtree(cell, ignore_errors=True)
    out = {'steps': steps, 'box_rc': p.returncode, 'complete': done, 'wall': wall}
    if p.returncode == 97: sys.exit('run.py: the sandbox refused the cell folder: ' + p.stderr.decode('utf-8', 'replace')[:300])
    if not done: out['box_err'] = p.stderr.decode('utf-8', 'replace')[-300:]
    return out


def versions(box, work, bindir, outp):
    """what every compiler says about itself (asked inside the sandbox) and the SHA-256 of every release binary"""
    import hashlib
    cell = os.path.join(work, 'run', 'versions'); shutil.rmtree(cell, ignore_errors=True); os.makedirs(cell)
    def ask(argv):
        p = subprocess.run([box, cell] + argv, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        return p.stdout.decode('utf-8', 'replace').strip().split('\n')[0]
    out = {'ftlc': {}, 'references': {}}
    for v in X.VERSIONS:
        exe = os.path.join(bindir, v, 'ftlc')
        out['ftlc'][v] = {'says': ask([exe, '--version']), 'sha256': hashlib.sha256(open(exe, 'rb').read()).hexdigest(), 'bytes': os.path.getsize(exe)}
    for c in ('gcc', 'g++', 'clang', 'clang++'): out['references'][c] = ask(['/usr/bin/' + c, '--version'])
    out['references']['c++ library'] = ask(['/bin/sh', '-c', "printf '#include <cstddef>\\n__GLIBCXX__ _GLIBCXX_RELEASE\\n' | g++ -x c++ -E -P - | tail -1"]) + ' (libstdc++: date, release; used by g++ and clang++)'
    out['references']['c library'] = ask(['/bin/sh', '-c', 'ldd --version | head -1'])
    out['machine'] = ask(['/bin/sh', '-c', 'uname -sm'])
    shutil.rmtree(cell, ignore_errors=True)
    json.dump(out, open(outp, 'w'), indent=1)


def main():
    if len(sys.argv) == 3 and sys.argv[1] == '--versions':
        work = os.environ.get('FTLC_WORK') or sys.exit('run.py: set FTLC_WORK')
        return versions(os.environ.get('FTLC_BOX') or os.path.join(HERE, 'box.sh'), work, os.environ.get('FTLC_BIN') or os.path.join(work, 'bin'), sys.argv[2])
    args = sys.argv[1:]; only_ftlc = '--only-ftlc' in args; pairs = None
    if '--cases' in args:
        k = args.index('--cases'); pairs = {tuple(x) for x in json.load(open(args[k + 1]))}; del args[k:k + 2]
    args = [a for a in args if a != '--only-ftlc']
    if len(args) < 2: sys.exit(__doc__)
    work = os.environ.get('FTLC_WORK') or sys.exit('run.py: set FTLC_WORK')
    bindir = os.environ.get('FTLC_BIN') or os.path.join(work, 'bin')
    box = os.environ.get('FTLC_BOX') or os.path.join(HERE, 'box.sh')
    for v in X.VERSIONS:
        if not os.path.exists(os.path.join(bindir, v, 'ftlc')): sys.exit(f'run.py: no {v}/ftlc under FTLC_BIN')
    I = X.load_issues(args[0]); outp = args[1]
    nums = [int(a) for a in args[2:]] or sorted(I)
    driver = open(os.path.join(HERE, 'driver.py')).read()
    targets = X.VERSIONS if only_ftlc else TARGETS
    done = set()
    if os.path.exists(outp):
        for l in open(outp):
            j = json.loads(l); done.add((j['n'], j['case'], j['target'], j.get('plan')))
    t0 = time.time(); ncell = 0
    with open(outp, 'a') as fo:
        for n in nums:
            r = X.extract(I[n])
            if not r['ok']: continue
            for ci, case in enumerate(r['cases'][:MAX_CASES]):
                if pairs is not None and (n, ci) not in pairs: continue
                ps = plan_sha(case)
                for tg in targets:
                    if (n, ci, tg, ps) in done: continue
                    res = run_cell(box, os.path.join(work, 'run', str(n), f'c{ci}-{tg}'), plan_for(case, tg, bindir), driver)
                    res.update(n=n, case=ci, target=tg, plan=ps)
                    fo.write(json.dumps(res) + '\n'); fo.flush(); ncell += 1
            shutil.rmtree(os.path.join(work, 'run', str(n)), ignore_errors=True)
            if ncell and n % 25 == 0: print(f'#{n} done, {ncell} cells, {time.time() - t0:.0f} s', flush=True)
    print(f'total {ncell} cells in {time.time() - t0:.1f} s')


if __name__ == '__main__': main()
