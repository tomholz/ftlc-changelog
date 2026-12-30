#!/usr/bin/env python3
"""report.py <data-dir>: the tables that can be read off data/issues.jsonl, as text.

Counts per release (examples that became as expected, examples that began to differ), the maintainer's "Fixed in X"
against the measurement, closed issues whose example still differs, open issues whose example is as expected,
and the review flags by count. Everything is an observation about examples on one machine.
"""
import json, sys, os, collections


def vkey(v): return [int(x) for x in v.split('.')]


def nums(xs, limit=400):
    xs = sorted(xs); s = ', '.join('#%d' % x for x in xs[:limit])
    return s + (f', … ({len(xs)} in all)' if len(xs) > limit else '')


def main():
    if len(sys.argv) != 2: sys.exit(__doc__)
    d = sys.argv[1]
    rows = [json.loads(l) for l in open(os.path.join(d, 'issues.jsonl'))]
    sn = json.load(open(os.path.join(d, 'snapshot.json'))); V = sn['releases']; latest = sn['latest']
    BAD = ('differs', 'crash', 'timeout')
    P = print
    P(f"Snapshot {sn['snapshot_started']} … {sn['snapshot_ended']}: {sn['issues']} issues ({sn['open']} open, {sn['closed']} closed), {sn['comments']} comments")
    run = [r for r in rows if r['cases']]
    P(f"Extracted {sum(r['extract']['ok'] for r in rows)}; run {len(run)} issues, {sum(len(r['cases']) for r in rows)} cases; cells {sn['counts']['cells']}, run twice {sn['counts']['cells_run_a_second_time']}")
    C = collections.Counter(r['extract']['fail'] for r in rows if not r['extract']['ok'])
    P('Not extracted:', dict(C.most_common()))
    P()
    P('## Timelines (issue level)')
    T = collections.Counter((r['timeline']['summary'], r['state']) for r in rows)
    for s in ('differs-then-as-expected', 'differs-on-latest', 'differs-then-unclear', 'never-differs', 'unclear', 'not-applicable', 'not-run'):
        P(f"  {s:28} closed {T[(s, 'closed')]:5}  open {T[(s, 'open')]:5}")
    VC = collections.Counter(v for r in run for c in r['cases'] for v in c['verdicts'].values())
    P('  verdicts of all case × release cells:', dict(VC.most_common()))
    P()
    P('## Per release: transitions of the verdict from the release before')
    P('  release   cases: became as expected / began to differ    issues: became as expected / began to differ   cases whose outcome changed at all')
    for i, v in enumerate(V):
        if i == 0: continue
        p = V[i - 1]
        cg = sum(1 for r in run for c in r['cases'] if c['verdicts'][v] == 'as-expected' and c['verdicts'][p] in BAD)
        cb = sum(1 for r in run for c in r['cases'] if c['verdicts'][v] in BAD and c['verdicts'][p] == 'as-expected')
        ig = [r['number'] for r in run if r['verdicts'][v] == 'as-expected' and r['verdicts'][p] in BAD]
        ib = [r['number'] for r in run if r['verdicts'][v] in BAD and r['verdicts'][p] == 'as-expected']
        oc = sum(1 for r in run for c in r['cases'] if v in c['outcome_changes_at'])
        P(f"  {v:8}  {cg:5} / {cb:<5}                                   {len(ig):5} / {len(ib):<5}                               {oc:5}" + (f"   began to differ: {nums(ib)}" if ib else ''))
    P()
    P('## Issues whose example was as expected in a release and differs in a later one')
    for r in run:
        x = r['timeline'].get('as_expected_then_differs_at')
        if x: P(f"  #{r['number']} ({r['state']}): at {', '.join(x)}; now {r['timeline']['summary']}" + (f", as expected from {r['timeline']['as_expected_from']}" if r['timeline'].get('as_expected_from') else '') + (f"   [reviewed: {r['review']['finding']}]" if r['review']['by'] else ''))
    P()
    P('## "Fixed in X" (maintainer comment) against the measurement')
    F = collections.defaultdict(list)
    for r in rows:
        if r['fix_claim']: F[(r['fix_claim']['from'], r['fix_claim']['result'])].append(r['number'])
    for k in sorted(F): P(f"  {k[0]:22} {k[1]:45} {len(F[k]):4}   {nums(F[k], 40) if k[1] != 'confirmed' else ''}")
    P('  by claimed release (fixed-in only): confirmed / measurable')
    for v in V:
        xs = [r for r in rows if r['fix_claim'] and r['fix_claim']['from'] == 'fixed-in' and r['fix_claim']['claimed'] == v]
        me = [r for r in xs if r['fix_claim']['result'].split('-with-')[0] in ('confirmed', 'measured-earlier', 'measured-later', 'still-differs')]
        if xs: P(f"    {v:8} {sum(r['fix_claim']['result'] == 'confirmed' for r in xs):4} / {len(me):<4} (claims: {len(xs)})")
    P()
    P('## Timeline unclear, and the example meets the reporter\'s exact Expected from a release on (one oracle alone, not a verdict)')
    um = [r for r in run if r['timeline']['summary'] in ('unclear', 'differs-then-unclear') and r.get('reporters_expected_met_from')]
    for v in V:
        xs = [r for r in um if r['reporters_expected_met_from'] == v]
        if xs:
            same = [r for r in xs if r['maintainer']['fixed_in'] == v]; other = [r for r in xs if r['maintainer']['fixed_in'] not in (None, v)]
            named = [r for r in xs if v in r['maintainer']['named_in_changes_md']]
            P(f"    {v:8} {len(xs):4}   \"Fixed in\" names the same release: {len(same)}, another: {len(other)}; upstream's notes for it name the issue: {len(named)}   {nums([r['number'] for r in xs], 30)}")
    P()
    cl = [r for r in rows if r['state'] == 'closed']
    P('## Closed issues')
    P('  closed by:', dict(collections.Counter(r['closed_by'] for r in cl)), ' state reason:', dict(collections.Counter(r['state_reason'] for r in cl)))
    P('  closing comment of the maintainer:', dict(collections.Counter(r['maintainer']['closing_comment'] for r in cl).most_common()))
    sd = [r for r in cl if r['timeline']['summary'] == 'differs-on-latest']
    P(f"  closed and the example differs on {latest}: {len(sd)}")
    for r in sd: P(f"    #{r['number']}: closing comment {r['maintainer']['closing_comment']}, fixed_in {r['maintainer']['fixed_in']}, tracked_in {r['maintainer']['tracked_in']}, self-check {r['self_check']}" + (f"   [reviewed: {r['review']['finding']}]" if r['review']['by'] else ''))
    P()
    op = [r for r in rows if r['state'] == 'open']
    oa = [r for r in op if r['timeline']['summary'] == 'differs-then-as-expected']
    P(f"## Open issues whose example is as expected on {latest}: {len(oa)} of {sum(1 for r in op if r['cases'])} run")
    by = collections.defaultdict(list)
    for r in oa: by[r['timeline']['as_expected_from']].append(r['number'])
    for v in sorted(by, key=vkey):
        named = sum(1 for n in by[v] if any(v in rr['maintainer']['named_in_changes_md'] for rr in rows if rr['number'] == n))
        P(f"  as expected from {v}: {len(by[v])} ({named} of them named in upstream's notes for {v}): {nums(by[v], 60)}")
    P()
    P('## Self-check on the version the reporter named (issue level)')
    P(' ', dict(collections.Counter(r['self_check'] for r in run).most_common()))
    P('## References (case level)')
    P(' ', dict(collections.Counter(c['references'] for r in run for c in r['cases']).most_common()))
    P('## Kinds (issue level, an issue can have several)')
    P(' ', dict(collections.Counter(k for r in rows for k in r['kinds']).most_common()))
    P()
    P('## Review flags (issues; an issue can have several)')
    FL = collections.Counter(f for r in rows for f in r['review']['needed'])
    for k, n in FL.most_common(): P(f"  {k:42} {n:5}")
    P(f"  issues with at least one flag: {sum(1 for r in rows if r['review']['needed'])}; reviewed by a reader: {sum(1 for r in rows if r['review']['by'])}")


if __name__ == '__main__': main()
