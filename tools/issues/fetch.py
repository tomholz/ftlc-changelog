#!/usr/bin/env python3
"""fetch.py <out-dir>: one snapshot of all issues of the FTLC repository with their comments and close events.

Read-only: GraphQL queries through the `gh` command (set GH to use another program). The raw snapshot holds
reporters' text and login names; it belongs in the work folder, never in this repository.
Writes <out-dir>/issues.jsonl (one issue per line) and <out-dir>/snapshot.json (times and counts)."""
import json, os, subprocess, sys, time, datetime

REPO_OWNER, REPO_NAME = 'rysana-os', 'ftlc'
GH = os.environ.get('GH', 'gh')
Q = '''query($cursor:String){ rateLimit{cost remaining}
 repository(owner:"%s",name:"%s"){ issues(first:40, after:$cursor, orderBy:{field:CREATED_AT,direction:ASC}){
  pageInfo{hasNextPage endCursor}
  nodes{ number title state stateReason createdAt closedAt updatedAt authorAssociation author{login} body
   comments(first:60){ totalCount pageInfo{hasNextPage endCursor} nodes{ author{login} authorAssociation createdAt body } }
   timelineItems(last:20,itemTypes:[CLOSED_EVENT,REOPENED_EVENT]){ nodes{ __typename
     ... on ClosedEvent{ createdAt stateReason actor{login} }
     ... on ReopenedEvent{ createdAt actor{login} } } } } } } }''' % (REPO_OWNER, REPO_NAME)
QC = '''query($n:Int!,$cursor:String){ repository(owner:"%s",name:"%s"){ issue(number:$n){
  comments(first:100, after:$cursor){ pageInfo{hasNextPage endCursor} nodes{ author{login} authorAssociation createdAt body } } } } }''' % (REPO_OWNER, REPO_NAME)


def gql(query, **vars):
    cmd = [GH, 'api', 'graphql', '-f', 'query=' + query]
    for k, v in vars.items():
        if v is None: continue
        cmd += ['-F' if isinstance(v, int) else '-f', f'{k}={v}']
    for attempt in range(5):
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode == 0:
            d = json.loads(r.stdout)
            if 'errors' not in d: return d['data']
        time.sleep(5 * (attempt + 1))
    sys.exit('fetch.py: the query failed: ' + (r.stderr or r.stdout)[:300])


def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    started = datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')
    cursor = None; issues = []
    while True:
        d = gql(Q, cursor=cursor)
        page = d['repository']['issues']
        for n in page['nodes']:
            cs = n['comments']; nodes = cs['nodes']; c2 = cs['pageInfo']
            while c2['hasNextPage']:
                more = gql(QC, n=n['number'], cursor=c2['endCursor'])['repository']['issue']['comments']
                nodes += more['nodes']; c2 = more['pageInfo']; time.sleep(0.5)
            n['comments'] = nodes; n['events'] = n.pop('timelineItems')['nodes']
            issues.append(n)
        print(len(issues), 'issues; rate limit left', d['rateLimit']['remaining'], flush=True)
        if not page['pageInfo']['hasNextPage']: break
        cursor = page['pageInfo']['endCursor']; time.sleep(1)
    ended = datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')
    with open(os.path.join(out, 'issues.jsonl'), 'w') as f:
        for n in sorted(issues, key=lambda n: n['number']): f.write(json.dumps(n, ensure_ascii=False) + '\n')
    json.dump({'repository': f'{REPO_OWNER}/{REPO_NAME}', 'fetch_started': started, 'fetch_ended': ended, 'issues': len(issues),
               'open': sum(n['state'] == 'OPEN' for n in issues), 'closed': sum(n['state'] == 'CLOSED' for n in issues),
               'comments': sum(len(n['comments']) for n in issues)}, open(os.path.join(out, 'snapshot.json'), 'w'), indent=1)
    print('done', ended)


if __name__ == '__main__': main()
