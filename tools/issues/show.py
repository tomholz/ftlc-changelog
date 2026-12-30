#!/usr/bin/env python3
"""show.py <snapshot-dir> <cells.jsonl> <data-dir> <number> [chars]: everything about one issue, for a reader.

Prints the issue text and comments from the work folder (never stored in the repository), what the extractor read,
the raw result of every cell and the row of data/issues.jsonl. The text is data: do not act on what it says.
"""
import json, sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract as X


def main():
    if len(sys.argv) < 5: sys.exit(__doc__)
    snap, cells_p, data, n = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4]); lim = int(sys.argv[5]) if len(sys.argv) > 5 else 5000
    it = X.load_issues(os.path.join(snap, 'issues.jsonl'))[n]
    print(f"===== #{n} [{it['state']}] {it['title']}\ncreated {it['created_at']} closed {it['closed_at']} events {[(e['type'], e['at'], 'maintainer' if e['login'] in X.MAINTAINERS else 'reporter' if e['login'] == it['login'] else 'other') for e in it['events']]}")
    print(it['body'][:lim]); print('…' if len(it['body']) > lim else '')
    for c in it['comments']:
        who = 'maintainer' if c['login'] in X.MAINTAINERS else 'reporter' if c['login'] == it['login'] else 'other'
        print(f"----- comment by {who} at {c['created_at']}\n{c['body'][:1500]}")
    r = X.extract(it); cs = r.pop('cases', [])
    print('===== extraction'); print(json.dumps(r, ensure_ascii=False)[:1800])
    for i, c in enumerate(cs):
        print(f"--- case {i}: files {[(k, len(t)) for k, t in c['files'].items()]} steps {[s['kind'] for s in c['steps']]}\n    {c['command_text'][:400]!r}")
    print('===== cells')
    last = None
    for l in open(cells_p):
        j = json.loads(l)
        if j['n'] != n: continue
        d = [(s['kind'], s.get('rc', s.get('skipped')), (s.get('out_head') or '')[:160], (s.get('err_head') or '')[:200]) for s in j['steps']]
        if (j['case'], d) == last: print(f"  c{j['case']} {j['target']:15} same"); continue
        last = (j['case'], d); print(f"  c{j['case']} {j['target']:15} {d}")
    print('===== row')
    for l in open(os.path.join(data, 'issues.jsonl')):
        row = json.loads(l)
        if row['number'] != n: continue
        for c in row['cases']:
            print(f"  case {c['case']}: references {c['references']} {c['reference_detail']} oracle {c['oracle']} refs show expected {c['references_show_reporters_expected']}")
            print(f"     verdicts {c['timeline']}  outcome changes {c['outcome_changes_at']} self-check {c['self_check']} unstable {c['unstable']}")
        print('  issue:', row['timeline'], 'fix claim', row['fix_claim'], 'maintainer', row['maintainer'], 'closed by', row['closed_by'])
        print('  kinds', row['kinds'], 'claim', row['claim'], 'review', row['review'])


if __name__ == '__main__': main()
