#!/usr/bin/env python3
"""analyze.py: cells -> verdict per issue and release, timelines, flags; writes the repository's data.

  analyze.py <snapshot-dir> <cells.jsonl> <data-dir> [--rerun cells-rerun.jsonl] [--changes docs/changes]
             [--versions versions.json] [--select-reruns out.json]

<snapshot-dir> holds issues.jsonl and snapshot.json from fetch.py. Writes <data-dir>/issues.jsonl and
<data-dir>/snapshot.json. Reads <data-dir>/reviews.json when it exists (what a reader found; see data/README.md) and
copies it into the `review` block; nothing else in a row comes from a hand.
With --select-reruns nothing is written but the list of [issue, case] pairs whose ftlc cells should run a second
time (see README.md for the rule).

No text of a reporter goes into the data: no body, no comment, no source, no login name.
"""
import json, sys, os, re, collections, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract as X
from run import MAX_CASES, REFS, plan_sha

V = X.VERSIONS
LATEST = V[-1]
BAD = ('differs', 'crash', 'timeout')
COMPILE = ('compile', 'compile-sh')
RUNS = ('run', 'run-sh', 'script', 'compile-run')
ICE_RX = r'internal compiler error|This is a bug in FTLC'
STDOUT_KEEP = 200


def clean(s): return re.sub('\x1b\\[[0-9;]*[A-Za-z]', '', s or '')


CELL_PATH = re.compile(r'(?:/[\w.@+~-]+)+/run/\d+/c\d+-[\w.]+')
HOME_PATH = re.compile(r'/home/[^\s\'":,;)]+')
TMP_NAME = re.compile(r'/tmp/cc[A-Za-z0-9]{6}')


def scrub_cell(cell):
    """take the machine's paths out of what a cell printed: the cell folder becomes <cell>, a compiler's temporary
    file gets one name. Where a program printed the folder, the hash of its output is made again from the cleaned
    text, so that the same output in two cells compares as the same."""
    for st in cell['steps']:
        for k in ('out_head', 'err_head'):
            t = st.get(k)
            if not t or '/' not in t: continue
            u = TMP_NAME.sub('/tmp/ccXXXXXX', HOME_PATH.sub('<path>', CELL_PATH.sub('<cell>', t)))
            if u != t:
                st[k] = u
                if k == 'out_head' and st.get('out_sha'): st['out_sha'] = hashlib.sha256(u.encode()).hexdigest()
    return cell


def nrm(s): return '\n'.join(l.rstrip() for l in (s or '').replace('\r', '').strip().split('\n'))


def words(s):
    return re.sub(r'[^a-z0-9]+', ' ', re.sub(r"\S+\.(?:c|cpp|h|hpp):\d+(?::\d+)?:?", '', (s or '').lower()).replace('_', '')).strip()


def first_err(s):
    s = clean(s)
    for l in s.split('\n'):
        if re.search(r'internal compiler error|\berror\b|fatal|Segmentation fault|signal \d+|undefined (reference|symbol)|multiple definition|ld returned|Killed|Aborted|terminate called|not an option|unrecognized', l): return l.strip()[:300]
    for l in s.split('\n'):
        if l.strip(): return l.strip()[:300]
    return None


# ---------- one cell

def step_state(s, ftlc):
    """the outcome of one step in the form that is compared between targets"""
    if 'skipped' in s: return ('skipped',)
    if s.get('timeout'): return ('timeout',)
    k = s['kind']; rc = s.get('rc', 0); txt = (s.get('err_head') or '') + (s.get('out_head') or '')
    if k in COMPILE or (k == 'compile-run' and rc != 0 and re.search(r'\berror\b|' + ICE_RX, txt)):
        if rc == 0: return ('ok',)
        if ftlc and (s.get('signal') or re.search(ICE_RX, txt)): return ('crash',)
        return ('fail',)
    if k in RUNS: return ('ran', rc, (s.get('out_sha') or '')[:16])
    return ('ok',) if rc == 0 else ('fail',)


def sig(cell, ftlc=True):
    t = tuple((s['i'],) + step_state(s, ftlc) for s in cell['steps'])
    return t if cell.get('complete') else t + (('incomplete', cell.get('box_rc')),)


def summary(cell, ftlc=True):
    """compile status and what the runs printed, over all steps of the cell"""
    comp = {'rc': 0, 'err': None, 'crash': False, 'timeout': False, 'stderr': '', 'aux_fail': False, 'n': 0}; run = None
    for s in cell['steps']:
        st = step_state(s, ftlc); k = s['kind']
        if st[0] == 'skipped': continue
        if k in COMPILE or (k == 'compile-run' and st[0] in ('fail', 'crash')):
            comp['n'] += 1
            if st[0] != 'ok' and comp['rc'] == 0:
                err = clean(s.get('err_head')) or clean(s.get('out_head'))
                comp.update(rc=s.get('rc') or 124, err=first_err(err), crash=st[0] == 'crash', timeout=st[0] == 'timeout', stderr=err[:800])
        elif k in RUNS:
            if run is None: run = {'rc': 0, 'out': '', 'sha': hashlib.sha256(), 'len': 0, 'timeout': False, 'n_runs': 0, 'each': []}
            run['each'].append({'rc': s.get('rc', 0), 'out': s.get('out_head') or '', 'timeout': st[0] == 'timeout'})
            run['rc'] = s.get('rc', 0); run['out'] += s.get('out_head') or ''; run['sha'].update((s.get('out_sha') or '').encode())
            run['len'] += s.get('out_len') or 0; run['n_runs'] += 1
            if st[0] == 'timeout': run['timeout'] = True
        elif st[0] != 'ok': comp['aux_fail'] = True
    if not cell.get('complete') and comp['rc'] == 0: comp.update(rc=124, timeout=True, err='the cell ran into the time limit of the sandbox')
    if run is not None: run['sha'] = run['sha'].hexdigest()[:16]
    return {'compile': comp, 'run': run, 'has_run_step': any(s['kind'] in RUNS for s in cell['steps'])}


def same_outcome(c, ref):
    """step by step: same compile status, same exit code and stdout of every run, same success of every other step"""
    a = {s['i']: step_state(s, True) for s in c['steps']}; b = {s['i']: step_state(s, False) for s in ref['steps']}
    if not c.get('complete') or not ref.get('complete'): return False
    return all(a.get(i) == b.get(i) for i in set(a) | set(b))


def public_cell(cell, ftlc):
    """what the repository keeps of a cell: exit codes, the compiler's first error line, shortened stdout with its hash"""
    out = []
    for s in cell['steps']:
        k = s['kind']; d = {'kind': k}
        if 'skipped' in s: d['skipped'] = s['skipped']; out.append(d); continue
        d['rc'] = s.get('rc')
        if s.get('signal'): d['signal'] = s['signal']
        if s.get('timeout'): d['timeout'] = True
        st = step_state(s, ftlc)
        if st[0] in ('fail', 'crash') and (k in COMPILE or k == 'compile-run'):
            d['err'] = first_err(s.get('err_head') or s.get('out_head'))
            if st[0] == 'crash': d['compiler_crash'] = True
        elif k in RUNS:
            o = s.get('out_head') or ''
            d['stdout'] = o[:STDOUT_KEEP]; d['stdout_sha'] = (s.get('out_sha') or '')[:16]; d['stdout_len'] = s.get('out_len') or 0
        out.append(d)
    r = {'steps': out}
    if not cell.get('complete'): r['incomplete'] = True
    return r


# ---------- references

UNUSABLE_RX = r'unrecognized (command-line|argument)|unknown argument|unknown warning option|unsupported option|(?:gcc|g\+\+|clang(?:\+\+)?): (?:fatal )?error: \S+: No such file|no input files|cannot find -l|unable to find library|not allowed with'


def one_ref(cc, name, claim):
    """one reference compiler: its cell to compare with, or the reason it cannot be used"""
    ref = cc.get(name); rp = cc.get(name + '-pedantic')
    if ref is None or rp is None: return None, 'not-run'
    use = rp if (claim['expected_kind'] == 'reject' or claim['got_kind'] == 'accepts') else ref
    su = summary(use, False); k = su['compile']
    if k['rc'] and re.search(UNUSABLE_RX, k['stderr'] or k['err'] or '', re.I): return None, 'cannot-take-the-command'
    if k['timeout'] or (su['run'] and su['run']['timeout']) or not use.get('complete'): return None, 'timeout'
    a = {s['i']: step_state(s, False) for s in ref['steps']}; b = {s['i']: step_state(s, False) for s in rp['steps']}
    if any(a[i][0] == 'ran' and b.get(i, ('',))[0] == 'ran' and a[i] != b[i] for i in a): return None, 'output-not-stable'
    return use, None


def ref_state(cc, claim):
    """-> (cell to compare with or None, state, details). Two usable references that differ from each other give no
    reference: the case is 'references-disagree' and neither is chosen."""
    g, gw = one_ref(cc, 'gcc', claim); c, cw = one_ref(cc, 'clang', claim)
    d = {'gcc': gw or 'usable', 'clang': cw or 'usable'}
    if 'output-not-stable' in (gw, cw): return None, 'program-output-not-stable', d      # what the program prints changes from run to run
    if g is not None and c is not None:
        return (g, 'both-agree', d) if sig(g, False) == sig(c, False) else (None, 'references-disagree', d)
    if g is not None: return g, 'gcc-only', d
    if c is not None: return c, 'clang-only', d
    return None, 'no-usable-reference', d


# ---------- the reporter's Expected and Got against a cell

def shows_value(r, v):
    """one run prints the value, or prints nothing and exits with it"""
    if v is None or r is None: return False
    so = nrm(r['out'])
    if so and (so == v or so.split() == v.split()): return True
    return bool(re.fullmatch(r'-?\d+', v)) and not so and r['rc'] == int(v) % 256


EXIT_LINE = re.compile(r'(?i)^\s*(?:exit(?:[ _-]?(?:code|status))?|rc|status|\$\?)\s*[=:]?\s*(-?\d+)\s*$')


def split_exit(block, r=None, on=True):
    """an output block that also shows `echo exit=$?` lines -> the block without them, the exit codes.
    A block of bare numbers, where the runs printed nothing, is the output of `echo $?`: all of it is exit codes."""
    if not on: return nrm(block), []
    keep = []; codes = []; lines = nrm(block).split('\n')
    bare = r is not None and not nrm(r['out']) and all(re.fullmatch(r'\s*-?\d{1,3}\s*', l) for l in lines) and len(lines) in (1, len(r['each']))
    for l in lines:
        m = EXIT_LINE.match(l) or (bare and re.match(r'\s*(-?\d+)', l))
        if m: codes.append(int(m[1]) % 256)
        else: keep.append(l)
    return '\n'.join(keep).strip('\n'), codes


def exits_ok(r, codes):
    if not codes: return True
    rcs = [x['rc'] for x in r['each']]
    return rcs == codes if len(codes) == len(rcs) else (rcs[-1] == codes[-1] if len(codes) == 1 else True)


def expected_check(su, claim):
    """does the cell show what the reporter expected? -> ('yes' | 'no' | None, 'strong' | 'weak').
    A command with several runs: an expected exit code or value must hold for every run; an expected output block
    is compared with what all runs printed, one after the other."""
    e = claim['expected_kind']; k = su['compile']; r = su['run']
    if k['crash'] or k['timeout']: return 'no', 'strong'
    if e == 'reject': return ('yes' if k['rc'] else 'no'), ('strong' if k['n'] <= 1 else 'weak')   # several compiles: which of them should fail is not said
    if e == 'unknown': return None, None
    if k['rc']: return 'no', 'strong'
    if e == 'builds':
        # a command that only compiles, and a report that the compile fails: a compile that succeeds is the Expected
        return 'yes', ('strong' if (not su['has_run_step'] and claim['got_kind'] in ('compile_error', 'ice')) else 'weak')
    if r is None: return 'yes', 'weak'          # it compiled, and the command runs nothing
    if e == 'output':
        eo, codes = split_exit(claim['expected_output'], r, claim.get('echo_status')); eo = eo[:1400]; so = nrm(r['out'])[:1400]
        each = r['n_runs'] > 1 and all(nrm(x['out'])[:1400] == eo for x in r['each'])    # or every run prints the block
        return ('yes' if (so == eo or each) and exits_ok(r, codes) else 'no'), 'strong'
    if e == 'exit': return ('yes' if all(x['rc'] == claim['expected_exit'] % 256 for x in r['each']) else 'no'), 'strong'
    if e == 'output_inline':
        ev = claim.get('expected_value'); gv = claim.get('got_value')
        if shows_value(r, ev) or all(shows_value(x, ev) for x in r['each']): return 'yes', 'strong'
        if shows_value(r, gv) or any(shows_value(x, gv) for x in r['each']): return 'no', 'strong'
        return None, None
    return None, None


def claim_check(su, claim):
    """does the cell show what the reporter says they got? -> 'yes' | 'no' | None (cannot be read mechanically).
    With several runs it is enough that one of them shows it."""
    g = claim['got_kind']; k = su['compile']; r = su['run']
    if g == 'ice': return 'yes' if k['crash'] else 'no'
    if g in ('compile_error', 'compile_error?'): return 'yes' if (k['rc'] and not k['timeout']) else 'no'
    if g == 'accepts': return 'yes' if k['rc'] == 0 else 'no'
    if g == 'accepts?': return None             # a guess from title words: too weak to say
    if g == 'run_exit' and not su['has_run_step'] and claim['got_exit'] is not None:
        # "exits with status 1" where the command runs nothing: the exit status is the compiler's
        return 'yes' if (k['rc'] != 0) == (claim['got_exit'] != 0) else 'no'
    if k['rc']: return 'no' if g in ('run_exit', 'run_crash', 'run_output', 'run_output_inline') else None  # the report says it compiled
    if r is None: return None
    if g == 'run_exit':
        if claim['got_exit'] == claim.get('expected_exit'): return None
        return 'yes' if any(x['rc'] == claim['got_exit'] % 256 for x in r['each']) else 'no'
    if g == 'run_crash': return 'yes' if any(x['rc'] >= 128 or x['timeout'] for x in r['each']) else 'no'
    if g == 'run_output_inline':
        ev = claim.get('expected_value'); gv = claim.get('got_value')
        if shows_value(r, gv) or any(shows_value(x, gv) for x in r['each']): return 'yes'
        if shows_value(r, ev) or all(shows_value(x, ev) for x in r['each']): return 'no'
        return None
    if g == 'run_output':
        go, gcodes = split_exit(claim['got_output'], r, claim.get('echo_status')); eo, ecodes = split_exit(claim.get('expected_output'), r, claim.get('echo_status')); so = nrm(r['out'])
        if go and (so == go or (len(go) > 3 and go in so)) and exits_ok(r, gcodes): return 'yes'
        if not go and gcodes and gcodes != ecodes: return 'yes' if exits_ok(r, gcodes) and len(gcodes) in (1, len(r['each'])) else 'no'
        if (eo or ecodes) and exits_ok(r, ecodes) and (so == eo or (r['n_runs'] > 1 and all(nrm(x['out']) == eo for x in r['each']))): return 'no'
        return None
    return None


def msg_match(su, claim):
    """is the error message that the report quotes the one the cell printed?"""
    ge = claim.get('got_error')
    if not ge or not su['compile']['rc']: return None
    a = words(ge); b = words(su['compile']['stderr'] or su['compile']['err'] or '')
    if not a: return None
    return a[:60] in b or ' '.join(a.split()[:4]) in b


def verdict(cell, su, ref, kinds, claim):
    """-> verdict, oracle used (data/README.md states the rule)"""
    if any(k in kinds for k in ('speed', 'memory', 'feature-request')): return 'not-applicable', None
    k = su['compile']
    if k['crash']: return 'crash', None
    if k['timeout'] or (su['run'] and su['run']['timeout']): return 'timeout', None
    e, strength = expected_check(su, claim)
    strong = e is not None and strength == 'strong'
    if strong and ref is not None:
        f = same_outcome(cell, ref)
        if f != (e == 'yes'): return 'unclear', 'report-and-reference-disagree'
        good, by = f, 'report+reference'
    elif strong:
        # no usable reference: a compile failure proves nothing unless it is the failure that was reported
        if k['rc'] and claim['expected_kind'] != 'reject' and msg_match(su, claim) is not True: return 'unclear', 'no-reference'
        good, by = e == 'yes', 'report'
    elif ref is not None: good, by = same_outcome(cell, ref), 'reference'
    else: return 'unclear', 'no-reference'
    if good and claim_check(su, claim) == 'yes': return 'unclear', by
    return ('as-expected' if good else 'differs'), by


def timeline(vs):
    """vs: verdict per release in order -> change points and the summary"""
    ch = []
    for i, v in enumerate(V):
        if i == 0 or vs[i] != vs[i - 1]: ch.append([v, vs[i]])
    bad = [x in BAD for x in vs]; good = [x == 'as-expected' for x in vs]
    s = {'changes': ch}
    if all(x == 'not-applicable' for x in vs): s['summary'] = 'not-applicable'; return s
    if not any(bad) and (not any(good) or 'unclear' in vs): s['summary'] = 'unclear'; return s
    if not any(bad): s['summary'] = 'never-differs'; return s
    if bad[-1]: s['summary'] = 'differs-on-latest'
    else:
        last_bad = max(i for i, b in enumerate(bad) if b)
        if good[-1]:
            # the release after the last one that differs, or, when unclear cells follow it, the first as-expected one
            s['summary'] = 'differs-then-as-expected'; s['as_expected_from'] = V[next(i for i in range(last_bad + 1, len(V)) if good[i])]
        else: s['summary'] = 'differs-then-unclear'; s['differs_until'] = V[last_bad]
    first_bad = bad.index(True)
    if first_bad > 0 and all(good[:first_bad]): s['differs_from'] = V[first_bad]
    reg = [V[i] for i in range(1, len(V)) if bad[i] and good[i - 1]]
    if reg: s['as_expected_then_differs_at'] = reg
    return s


# ---------- what the maintainer's comments and the close event say

def vkey(v): return [int(x) for x in v.split('.')]


def maintainer_info(it, changes):
    out = {'fixed_in': None, 'partly_fixed_in': [], 'no_longer_reproduces_as_of': None, 'tracked_in': None,
           'could_not_reproduce': False, 'by_design': False, 'closing_comment': None, 'named_in_changes_md': changes.get(it['number'], [])}
    seen = []; fixed_at = None
    for c in it['comments']:
        if c['login'] not in X.MAINTAINERS: continue
        b = c['body']; kind = 'other'
        if re.search(r'(?i)\bby design\b', b): out['by_design'] = True; kind = 'by-design'
        if re.search(r'(?i)\bcould not reproduce\b|\bcannot reproduce\b|\bunable to reproduce\b', b): out['could_not_reproduce'] = True; kind = 'could-not-reproduce'
        m = re.search(r'(?i)\btracked in #(\d+)', b)
        if m: out['tracked_in'] = int(m[1]); kind = 'tracked-in'
        m = re.search(r'(?i)\bno longer reproduces as of\s+v?(0\.[45]\.\d{1,2})\b', b)
        if m: out['no_longer_reproduces_as_of'] = m[1]; kind = 'no-longer-reproduces'
        for m in re.finditer(r'(?i)\b(partly |partially )?fixed\b[^.\n]{0,30}?\bin\s+v?(0\.[45]\.\d{1,2})\b', b):
            partly = m[1] or re.search(r'(?i)\bstill open\b|\bnot changed\b|\bkeeping this open\b|\bstays? open\b|\bremains? open\b|\bleft open\b|\bnot fixed\b|\bnot yet\b', b)
            if partly: out['partly_fixed_in'].append(m[2]); kind = 'partly-fixed-in' if kind == 'other' else kind
            else: out['fixed_in'] = m[2]; kind = 'fixed-in'; fixed_at = c['created_at']
        if re.search(r'(?i)\breopen(ing|ed)\b', b): kind = 'reopening'
        seen.append((c['created_at'], kind))
    if it['state'] == 'closed':
        # the maintainer's last comment up to five minutes after the close event
        upto = [k for t, k in seen if _secs(t) <= _secs(it['closed_at']) + 300]
        out['closing_comment'] = upto[-1] if upto else 'none'
    # an issue that is open again after "Fixed in X": the claim no longer stands
    out['reopened_after_fixed_in'] = bool(fixed_at and it['state'] == 'open' and any(e['type'] == 'ReopenedEvent' and e['at'] > fixed_at for e in it['events']))
    return out


def _secs(t):
    import datetime
    return datetime.datetime.strptime(t[:19], '%Y-%m-%dT%H:%M:%S').timestamp()


def closed_by(it):
    if it['state'] != 'closed': return None
    ev = [e for e in it['events'] if e['type'] == 'ClosedEvent']
    if not ev: return 'unknown'
    who = ev[-1]['login']
    return 'maintainer' if who in X.MAINTAINERS else 'reporter' if who == it['login'] else 'other'


def read_changes(path):
    """upstream's notes (docs/changes.md, or the folder docs/changes/ of 0.5.8 and later) -> {issue number: [releases whose section names it]}"""
    out = collections.defaultdict(list); cur = None
    if not path: return out
    files = [os.path.join(path, f) for f in sorted(os.listdir(path)) if f.endswith('.md')] if os.path.isdir(path) else [path]
    for l in (l for f in files for l in open(f)):
        m = re.match(r'^##\s+v?(\d+\.\d+\.\d+)', l)
        if m: cur = m[1]; continue
        if cur:
            for n in re.findall(r'#(\d+)\b', l):
                if cur not in out[int(n)]: out[int(n)].append(cur)
    return out


# ---------- one issue

SELF_ORDER = ['shows-reported', 'differs-from-expected', 'differs-but-not-as-reported', 'not-shown', 'unclear', 'not-judged', 'version-not-among-the-releases']


def analyze_issue(it, cells, rerun, changes):
    n = it['number']; r = X.extract(it)
    com = it['comments']
    row = {'number': n, 'title': it['title'], 'state': it['state'], 'state_reason': it['state_reason'], 'created_at': it['created_at'],
           'closed_at': it['closed_at'], 'closed_by': closed_by(it),
           'reopened': sum(1 for e in it['events'] if e['type'] == 'ReopenedEvent'),
           'comments': {'total': len(com), 'maintainer': sum(1 for c in com if c['login'] in X.MAINTAINERS),
                        'reporter': sum(1 for c in com if c['login'] == it['login'] and c['login'] not in X.MAINTAINERS)},
           'maintainer': maintainer_info(it, changes),
           'extract': {'ok': r['ok'], 'fail': r['fail'] if isinstance(r['fail'], (str, type(None))) else str(r['fail']),
                       'notes': [re.sub(r':.*', '', x) for x in r['notes']], 'command_from': r.get('cmd_origin'),
                       'cases_found': len(r.get('cases', [])), 'tool_version': X.TOOL_VERSION},
           'named_version': r['version'], 'named_version_from': r['version_how'], 'versions_mentioned': r['versions_mentioned'],
           'platforms': r['platforms'], 'kinds': r.get('kinds', [])}
    cl = r['claim']
    row['claim'] = {'got_kind': cl['got_kind'], 'expected_kind': cl['expected_kind'], 'got_exit': cl['got_exit'], 'expected_exit': cl['expected_exit'],
                    'quotes_a_message': bool(cl.get('got_error')), 'has_expected_output': bool(cl.get('expected_output')), 'has_got_output': bool(cl.get('got_output'))}
    row['cases'] = []; want_rerun = []; memo = {}; cl0 = cl

    def case_claim(cj):
        """the claim as it applies to case cj: does its command print the exit status with `echo $?`"""
        return dict(cl0, echo_status=any(s.get('argv') and s['argv'][0] == 'echo' and '$?' in s['argv'] for s in r['cases'][cj]['steps']))

    def ref_meets(cj):
        """does the reference show the reporter's exact Expected on case cj? 'yes' | 'no' | None"""
        if cj not in memo:
            memo[cj] = None
            ccj = {t: c for t, c in cells.get((n, cj), {}).items() if c.get('plan') == plan_sha(r['cases'][cj])}
            if all(t in ccj for t in REFS):
                rj = ref_state(ccj, case_claim(cj))[0]
                if rj is not None:
                    e_, s_ = expected_check(summary(rj, False), case_claim(cj))
                    if s_ == 'strong': memo[cj] = e_
        return memo[cj]
    if r['ok']:
        for ci, case in enumerate(r['cases'][:MAX_CASES]):
            ps = plan_sha(case); cl = cl_issue = case_claim(ci); expected_elsewhere = False
            cc = {t: c for t, c in cells.get((n, ci), {}).items() if c.get('plan') == ps}
            if any(t not in cc for t in V + REFS): continue
            rr = {t: c for t, c in rerun.get((n, ci), {}).items() if c.get('plan') == ps}
            unstable = [v for v in V if v in rr and sig(rr[v]) != sig(cc[v])]
            ref, rstate, rdet = ref_state(cc, cl)
            if ref is not None and len(r['cases']) > 1:
                # several cases, one Expected: where the reference does not show it on this case and does on another,
                # the Expected is taken to belong to the other case, and the reference alone decides here
                if ref_meets(ci) == 'no' and any(ref_meets(cj) == 'yes' for cj in range(min(len(r['cases']), MAX_CASES)) if cj != ci):
                    cl = dict(cl_issue, expected_kind='unknown'); expected_elsewhere = True
            if ref is not None and summary(ref, False)['compile']['rc'] and cl['expected_kind'] in ('builds', 'exit', 'output', 'output_inline'):
                ref = None; rstate = 'no-reference-builds-the-example'
            # an example that includes a header this machine does not have (a library outside the issue) has no reference
            miss = [re.search(r'fatal error: .*(?:No such file or directory|file not found)', summary(cc[t], False)['compile']['stderr'] or '') for t in ('gcc', 'clang')]
            if all(miss): ref = None; rstate = 'needs-a-header-this-machine-lacks'
            su = {v: summary(cc[v]) for v in V}
            vo = [verdict(cc[v], su[v], ref, row['kinds'], cl) for v in V]
            vo = [('unclear', 'unstable-outcome') if (v in unstable and x[0] != 'not-applicable') else x for v, x in zip(V, vo)]
            if rstate == 'needs-a-header-this-machine-lacks':   # a compile that fails here says nothing: the header is missing for every compiler
                vo = [('unclear', 'no-reference') if (x[0] in ('as-expected', 'differs') and su[v]['compile']['rc'] and not su[v]['compile']['crash']) else x for v, x in zip(V, vo)]
            if rstate == 'program-output-not-stable':     # nothing that rests on what the program prints can be judged
                vo = [('unclear', 'program-output-not-stable') if (x[0] in ('as-expected', 'differs') and not su[v]['compile']['rc']) else x for v, x in zip(V, vo)]
            vs = [x[0] for x in vo]; oracles = sorted({x[1] for x in vo if x[1]})
            meets = {}
            for nm in ('gcc', 'clang'):
                rc_, _ = one_ref(cc, nm, cl)
                if rc_ is not None:
                    e_, s_ = expected_check(summary(rc_, False), cl); meets[nm] = e_ if s_ == 'strong' else None
            # each oracle on its own, for the reader of an `unclear` cell
            def _exact(v):
                e_, s_ = expected_check(su[v], cl_issue)
                return e_ if s_ == 'strong' else None
            me = {v: _exact(v) for v in V}
            sr = {v: (same_outcome(cc[v], ref) if ref is not None else None) for v in V}
            mlist = [me[v] for v in V]; met_from = None
            if 'no' in mlist and mlist[-1] == 'yes':
                last_no = max(i for i, x in enumerate(mlist) if x != 'yes')
                if all(x == 'yes' for x in mlist[last_no + 1:]): met_from = V[last_no + 1]
            script = any(s['kind'] == 'script' for s in case['steps'])
            rep = {v: (None if script else claim_check(su[v], cl)) for v in V}
            tl = timeline(vs)
            nv = r['version'] if r['version'] in V else None
            chk = {'on': nv}
            if nv:
                chk['as_reported'] = rep[nv]; chk['verdict'] = vs[V.index(nv)]; chk['message_matches'] = msg_match(su[nv], cl)
                if chk['as_reported'] == 'yes': chk['result'] = 'shows-reported'
                elif chk['as_reported'] is None and chk['verdict'] in BAD: chk['result'] = 'differs-from-expected'
                elif chk['as_reported'] == 'no' and chk['verdict'] in BAD: chk['result'] = 'differs-but-not-as-reported'
                elif chk['verdict'] == 'not-applicable' and chk['as_reported'] is None: chk['result'] = 'not-judged'
                elif chk['verdict'] == 'unclear' and chk['as_reported'] is None: chk['result'] = 'unclear'
                else: chk['result'] = 'not-shown'
            else: chk['result'] = 'version-not-among-the-releases'
            shown_here = chk['result'] == 'shows-reported' or (chk['result'] == 'differs-from-expected' and vo[V.index(nv)][1] in ('report+reference', 'report'))
            # or: on the named release the compile fails where the reference compiles (a difference in the front end, not in the system)
            if nv and not shown_here and chk['result'] == 'differs-from-expected' and ref is not None:
                kc = su[nv]['compile']; shown_here = bool(kc['rc']) and not kc['timeout'] and not summary(ref, False)['compile']['rc']
            no_ref_here = rstate == 'needs-a-header-this-machine-lacks' or (rstate == 'no-reference-builds-the-example' and not (chk['result'] == 'shows-reported' and chk.get('message_matches')))
            if 'other-platform' in row['kinds'] and (not shown_here or no_ref_here):
                vs = ['not-applicable'] * len(V); tl = timeline(vs); chk['result'] = 'not-judged'; chk['why'] = 'reported for another platform and not shown on x64-linux'
            sg = [('unstable',) if v in unstable else sig(cc[v]) for v in V]
            oc = [V[i] for i in range(1, len(V)) if sg[i] != sg[i - 1]]
            er = [su[v]['compile']['err'] for v in V]
            ec = [V[i] for i in range(1, len(V)) if er[i] != er[i - 1] and er[i] and er[i - 1]]
            outcomes = []; idx = {}; where = {}
            for t in V + REFS:
                pc = public_cell(cc[t], t in V); key = json.dumps(pc, sort_keys=True)
                if key not in idx: idx[key] = len(outcomes); outcomes.append(pc)
                where[t] = idx[key]
            row['cases'].append({
                'case': ci, 'command': [X.step_shape(s) for s in case['steps']], 'files': X.file_shape(case['files']),
                'references': rstate, 'reference_detail': rdet, 'oracle': oracles, 'references_show_reporters_expected': meets,
                'reporters_expected_taken_for_another_case': expected_elsewhere,
                'meets_reporters_expected': me, 'reporters_expected_met_from': met_from, 'same_as_reference': sr,
                'outcomes': outcomes, 'cells': where, 'verdicts': dict(zip(V, vs)), 'as_reported': rep, 'timeline': tl,
                'outcome_changes_at': oc, 'error_line_changes_at': ec, 'self_check': chk, 'unstable': unstable, 'ran_twice': bool(rr),
                'seconds': {'ftlc': round(sum(cc[v]['wall'] for v in V), 2), 'references': round(sum(cc[t]['wall'] for t in REFS), 2)}})
            # second run needed? (see README.md)
            states = [x for v in V for s in cc[v]['steps'] for x in [step_state(s, True)]]
            refrun = any(w == 'output-not-stable' for w in rdet.values())
            if len(oc) >= 2 or any(x[0] in ('timeout', 'crash') or (x[0] == 'ran' and x[1] >= 128) for x in states) or refrun or tl.get('as_expected_then_differs_at') or any(not cc[v].get('complete') for v in V):
                want_rerun.append([n, ci])
    # ---- the issue as a whole: it differs on a release while any of its cases does
    cs = row['cases']
    if cs:
        iv = []
        for v in V:
            xs = [c['verdicts'][v] for c in cs]
            iv.append(next((b for b in ('crash', 'timeout', 'differs') if b in xs), None) or ('as-expected' if 'as-expected' in xs else 'unclear' if 'unclear' in xs else 'not-applicable'))
        row['verdicts'] = dict(zip(V, iv)); row['timeline'] = timeline(iv)
        row['outcome_changes_at'] = sorted({x for c in cs for x in c['outcome_changes_at']}, key=vkey)
        row['self_check'] = min((c['self_check']['result'] for c in cs), key=SELF_ORDER.index)
        mf = [c['reporters_expected_met_from'] for c in cs if any(x is not None for x in c['meets_reporters_expected'].values()) and not c['reporters_expected_taken_for_another_case']]
        row['reporters_expected_met_from'] = max(mf, key=vkey) if mf and all(mf) else None
    else:
        row['verdicts'] = None; row['timeline'] = {'summary': 'not-run', 'changes': []}; row['outcome_changes_at'] = []; row['self_check'] = None
        row['reporters_expected_met_from'] = None
    row['fix_claim'] = fix_claim(row)
    row['flags'] = flags(row)
    return row, want_rerun


def fix_claim(row):
    """the maintainer's "Fixed in X" (or "no longer reproduces as of X") against the measured timeline"""
    m = row['maintainer']; x = m['fixed_in'] or m['no_longer_reproduces_as_of']
    if not x: return None
    d = {'claimed': x, 'from': 'fixed-in' if m['fixed_in'] else 'no-longer-reproduces', 'measured': None}
    tl = row['timeline']; s = tl['summary']
    d['outcome_changes_at_claimed'] = x in row['outcome_changes_at'] if row['cases'] else None
    d['reporters_expected_met_from'] = row.get('reporters_expected_met_from')
    if m['fixed_in'] and m.get('reopened_after_fixed_in'):
        d['result'] = 'issue-reopened-after-the-claim'
        if s == 'differs-then-as-expected': d['measured'] = tl['as_expected_from']
    elif x not in V: d['result'] = 'claimed-release-not-among-the-releases'
    elif s == 'not-run': d['result'] = 'not-measurable-no-example'
    elif s == 'not-applicable': d['result'] = 'not-measurable-kind'
    elif s in ('unclear', 'differs-then-unclear'): d['result'] = 'not-measurable-unclear'
    elif s == 'never-differs': d['result'] = 'never-differed'
    elif s == 'differs-on-latest': d['result'] = 'still-differs'
    else:
        a = tl['as_expected_from']; d['measured'] = a
        unclear_between = any(row['verdicts'][v] == 'unclear' for v in V)
        d['result'] = 'confirmed' if a == x else ('measured-earlier' if vkey(a) < vkey(x) else 'measured-later')
        if unclear_between and a != x: d['result'] += '-with-unclear-cells'
        if a != x and a in m['partly_fixed_in']: d['result'] = 'measured-at-partly-fixed-in'
        if d['from'] == 'no-longer-reproduces' and vkey(a) <= vkey(x): d['result'] = 'confirmed'     # "as of X" says when it was tried
    return d


def flags(row):
    """why a reader should look at this issue (the second pass)"""
    f = []; tl = row['timeline']; s = tl['summary']; cs = row['cases']; ex = row['extract']
    if not ex['ok']:
        if ex['fail'] != 'no-example': f.append('not-extracted-but-has-code')
        return f
    if not cs: return ['not-run']
    if tl.get('as_expected_then_differs_at'): f.append('as-expected-then-differs')
    if row['state'] == 'closed' and s == 'differs-on-latest': f.append('closed-and-differs-on-latest')
    fc = row['fix_claim']
    if fc and fc['result'].startswith(('measured-earlier', 'measured-later')): f.append('changed-at-another-release-than-claimed')
    if fc and fc['result'] == 'never-differed': f.append('fix-claimed-but-never-differed')
    if row['state'] == 'open' and s == 'differs-then-as-expected': f.append('open-and-as-expected-on-latest')
    if s in ('unclear', 'differs-then-unclear'): f.append('timeline-unclear')
    elif s != 'not-applicable' and any(v == 'unclear' for v in row['verdicts'].values()): f.append('some-cells-unclear')
    if s == 'never-differs': f.append('never-differs')
    if any(v in ('crash', 'timeout') for c in cs for v in c['verdicts'].values()): f.append('crash-or-timeout')
    if any(c['unstable'] for c in cs): f.append('unstable-outcome')
    if row['self_check'] in ('differs-but-not-as-reported', 'not-shown'): f.append('self-check-' + row['self_check'])
    if row['self_check'] == 'differs-from-expected': f.append('claim-not-read')
    if any(c['references'] == 'references-disagree' for c in cs): f.append('references-disagree')
    if any(c['references'] in ('no-usable-reference', 'no-reference-builds-the-example') for c in cs): f.append('no-usable-reference')
    if any(c['references'] == 'program-output-not-stable' for c in cs): f.append('program-output-not-stable')
    if any(c['references'] == 'needs-a-header-this-machine-lacks' for c in cs): f.append('needs-a-header-this-machine-lacks')
    if any('report-and-reference-disagree' in c['oracle'] for c in cs): f.append('report-and-reference-disagree')
    if len({c['timeline']['summary'] + str(c['timeline'].get('as_expected_from')) for c in cs}) > 1: f.append('cases-differ-among-themselves')
    if ex['cases_found'] > len(cs): f.append('not-all-cases-run')
    if any(x in ex['notes'] for x in ('local-include-not-given', 'several-programs-in-one-block', 'command-is-a-shell-script', 'unclosed-fence')) or any('unnamed-block' in x for x in ex['notes']): f.append('extraction-note')
    if row['named_version_from'] in ('inferred-from-date', 'first-mention'): f.append('version-not-stated-plainly')
    return f


def main():
    a = sys.argv[1:]
    def opt(name):
        if name in a:
            k = a.index(name); v = a[k + 1]; del a[k:k + 2]; return v
        return None
    rerun_p = opt('--rerun'); changes_p = opt('--changes'); versions_p = opt('--versions'); select = opt('--select-reruns')
    if len(a) != 3: sys.exit(__doc__)
    snap, cells_p, data = a
    I = X.load_issues(os.path.join(snap, 'issues.jsonl'))
    cells = collections.defaultdict(dict); rerun = collections.defaultdict(dict)
    for l in open(cells_p):
        j = scrub_cell(json.loads(l)); cells[(j['n'], j['case'])][j['target']] = j
    if rerun_p and os.path.exists(rerun_p):
        for l in open(rerun_p):
            j = scrub_cell(json.loads(l)); rerun[(j['n'], j['case'])][j['target']] = j
    changes = read_changes(changes_p)
    reviews = {}
    rp = os.path.join(data, 'reviews.json')
    if os.path.exists(rp): reviews = {int(k): v for k, v in json.load(open(rp)).items()}
    rows = []; want = []
    for n in sorted(I):
        row, w = analyze_issue(I[n], cells, rerun, changes); want += w
        rv = reviews.get(n)
        row['review'] = {'needed': row.pop('flags'), 'by': rv['by'] if rv else None, 'on': rv.get('on') if rv else None,
                         'finding': rv.get('finding') if rv else None, 'note': rv.get('note') if rv else None}
        rows.append(row)
    if select:
        json.dump(want, open(select, 'w')); print(len(want), 'cases to run a second time'); return
    os.makedirs(data, exist_ok=True)
    with open(os.path.join(data, 'issues.jsonl'), 'w') as f:
        for row in rows: f.write(json.dumps(row, ensure_ascii=False, separators=(',', ':')) + '\n')
    sn = json.load(open(os.path.join(snap, 'snapshot.json')))
    C = collections.Counter(r['timeline']['summary'] for r in rows)
    out = {'repository': sn['repository'], 'snapshot_started': sn['fetch_started'], 'snapshot_ended': sn['fetch_ended'],
           'issues': sn['issues'], 'open': sn['open'], 'closed': sn['closed'], 'comments': sn['comments'],
           'tool_version': X.TOOL_VERSION, 'releases': V, 'latest': LATEST, 'tag_times': X.TAG_TIME,
           'targets': V + REFS, 'max_cases_per_issue': MAX_CASES,
           'counts': {'extracted': sum(r['extract']['ok'] for r in rows), 'issues_run': sum(bool(r['cases']) for r in rows),
                      'cases_run': sum(len(r['cases']) for r in rows), 'cells': sum(len(c) for c in cells.values()),
                      'cells_run_a_second_time': sum(len(c) for c in rerun.values()),
                      'timelines': dict(sorted(C.items())), 'reviewed': sum(1 for r in rows if r['review']['by'])}}
    if versions_p and os.path.exists(versions_p): out['compilers'] = json.load(open(versions_p))
    if changes_p: out['upstream_changes_md'] = {'issues_named': len(changes)}
    json.dump(out, open(os.path.join(data, 'snapshot.json'), 'w'), indent=1)
    print(len(rows), 'issues;', dict(C))


if __name__ == '__main__': main()
