#!/usr/bin/python3 -I
"""driver.py: runs all steps of one cell inside the sandbox.

run.py starts it as `box.sh <cell folder> python3 -I -c <this file>` and sends the plan as JSON on stdin.
The driver writes the example's files, runs the steps one after another in the same sandbox (so they share the
cell folder and /tmp), and prints one JSON line per step. It never runs outside the sandbox.

Plan: {"files": {name: text}, "shim": text or null, "path": first PATH entry ("@ref" = the reference shim),
       "env": {..}, "budget": seconds for the whole cell, "step_seconds": limit per step,
       "steps": [{"i": n, "kind": k, "join": "&&" | ";" | "nl", "argv": [..] or "sh": text, "env": {..}}]}
"""
import sys, os, json, subprocess, hashlib, threading, time, signal, re, shlex

HEAD_OUT, HEAD_ERR = 4000, 3000


def reader(f, res, key, keep):
    h = hashlib.sha256(); head = b''; n = 0
    while True:
        b = f.read(65536)
        if not b: break
        h.update(b); n += len(b)
        if len(head) < keep: head += b[:keep - len(head)]
    res[key] = (head.decode('utf-8', 'replace'), h.hexdigest(), n)


def run(argv, env, limit):
    rec = {}; t0 = time.monotonic()
    try:
        p = subprocess.Popen(argv, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env, start_new_session=True)
    except OSError as e:
        return {'rc': 127, 'err_head': 'cannot start: ' + (e.strerror or ''), 'out_head': '', 'out_sha': hashlib.sha256().hexdigest(), 'out_len': 0, 't': 0.0}
    res = {}
    ths = [threading.Thread(target=reader, args=(p.stdout, res, 'o', HEAD_OUT), daemon=True),
           threading.Thread(target=reader, args=(p.stderr, res, 'e', HEAD_ERR), daemon=True)]
    for t in ths: t.start()
    st = {}

    def waiter():
        _, status, ru = os.wait4(p.pid, 0); st['status'] = status; st['ru'] = ru
    w = threading.Thread(target=waiter, daemon=True); w.start(); w.join(limit)
    if w.is_alive():
        rec['timeout'] = True
        try: os.killpg(p.pid, signal.SIGKILL)
        except OSError: pass
        w.join()
    rec['t'] = round(time.monotonic() - t0, 3)
    try: os.killpg(p.pid, signal.SIGKILL)      # whatever the step left running in the background
    except OSError: pass
    for t in ths: t.join(5)
    code = os.waitstatus_to_exitcode(st['status']); p.returncode = code
    if code < 0: rec['signal'] = -code; code = 128 - code
    rec['rc'] = code; rec['rss_kb'] = st['ru'].ru_maxrss
    o = res.get('o', ('', '', 0)); e = res.get('e', ('', '', 0))
    rec.update(out_head=o[0], out_sha=o[1], out_len=o[2], err_head=e[0])
    return rec


def main():
    plan = json.load(sys.stdin)
    home = os.getcwd(); t_end = time.monotonic() + plan.get('budget', 80)
    for name, text in plan['files'].items():
        p = name if name.startswith('/tmp/') else os.path.join(home, name)
        os.makedirs(os.path.dirname(p) or '.', exist_ok=True)
        with open(p, 'w') as f: f.write(text)
    first = plan['path']
    if plan.get('shim'):
        os.makedirs(home + '/.ref', exist_ok=True)
        with open(home + '/.ref/ftlc', 'w') as f: f.write(plan['shim'])
        os.chmod(home + '/.ref/ftlc', 0o755); first = home + '/.ref'
    os.environ['PATH'] = first + ':/usr/bin:/usr/sbin'
    os.environ.update(plan.get('env', {}))
    failed = False                              # an earlier step of the same && chain failed
    for s in plan['steps']:
        rec = {'i': s['i'], 'kind': s['kind']}; k = s['kind']
        if s['join'] != '&&': failed = False
        if failed: rec['skipped'] = 'chain'
        elif t_end - time.monotonic() < 1: rec['skipped'] = 'time-budget'
        elif k in ('cd', 'export'):
            try:
                a = [os.path.expanduser(os.path.expandvars(x)) for x in shlex.split(s.get('sh') or ' '.join(shlex.quote(x) for x in s['argv']))]
                if k == 'cd': os.chdir(a[1] if len(a) > 1 else home)
                else:
                    for x in a[1:]:
                        if '=' in x and not x.startswith(('PATH=', 'LD_')): n, v = x.split('=', 1); os.environ[n] = v
                rec['rc'] = 0
            except (OSError, ValueError, IndexError): rec['rc'] = 1
        else:
            argv = s['argv'] if s.get('argv') else ['/bin/sh', '-c', s['sh']]
            prog = None
            if k == 'run': prog = argv[0] if '/' in argv[0] else None
            elif k == 'run-sh':
                m = re.search(r'(?:^|[\s;&|(])(\./[\w./+-]+)', s['sh']); prog = m[1] if m else None
            if prog and not os.path.exists(prog): rec['skipped'] = 'no-program'; failed = True
            else:
                env = dict(os.environ); env.update(s.get('env', {}))
                rec.update(run(argv, env, max(1.0, min(plan.get('step_seconds', 60), t_end - time.monotonic()))))
        if rec.get('rc', 0) != 0 or rec.get('timeout'): failed = True
        print(json.dumps(rec), flush=True)
    print(json.dumps({'done': True}), flush=True)


main()
