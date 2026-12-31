#!/usr/bin/env python3
"""prepublish.py --repo <this repository> --snapshot <issues.jsonl with bodies and comments> [--maintainer LOGIN]

Two checks before anything is pushed to the public repository.

1. Local details: no file git tracks or would add, and no commit of the history, may contain this machine's name, a path
   under /home or /Users, or an e-mail address other than the no-reply addresses of the commits.
2. Reporters' text: the editors' free text in releases/*/changes.json is compared with every issue body and
   comment that is not the maintainer's. Every run of nine or more words that both share is printed, for a
   person to judge: compiler messages and lists of names are expected, copied sentences are not.

Exit code 1 when check 1 finds something; check 2 only reports."""
import argparse, glob, json, os, re, socket, subprocess, sys

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--repo", required=True); ap.add_argument("--snapshot"); ap.add_argument("--maintainer", default="jrysana")
    a = ap.parse_args(); bad = 0
    host = socket.gethostname(); names = {host, host.split(".")[0]} - {"", "localhost"}
    pats = [re.compile(re.escape(n)) for n in names if len(n) > 3] + [re.compile(r"/(home|Users)/(?!you/)[A-Za-z0-9_.-]+/"), re.compile(r"[A-Za-z0-9._+-]+@(?!users\.noreply\.github\.com|anthropic\.com|example\.)[A-Za-z0-9-]+\.[a-z]{2,}")]
    files = subprocess.run(["git", "-C", a.repo, "ls-files", "-z", "--cached", "--others", "--exclude-standard"], capture_output=True, text=True).stdout.split("\0")
    for f in filter(None, files):
        try: t = open(os.path.join(a.repo, f), encoding="utf-8").read()
        except (UnicodeDecodeError, IsADirectoryError): continue
        for p in pats:
            for m in p.finditer(t):
                if f.endswith("prepublish.py") or f.endswith("analyze.py") and "/home/" in p.pattern: continue
                print("local detail in %s: %s" % (f, t[max(0, m.start() - 30):m.end() + 30].replace("\n", " "))); bad += 1; break
    log = subprocess.run(["git", "-C", a.repo, "log", "--all", "--format=%an <%ae> %cn <%ce>%n%B"], capture_output=True, text=True).stdout
    for p in pats:
        for m in p.finditer(log): print("local detail in a commit message or author: %s" % m.group(0)); bad += 1
    print("check 1: %d files, %d finding(s)" % (len(files) - 1, bad))
    if a.snapshot:
        words = lambda s: re.findall(r"[A-Za-z0-9_']+", (s or "").lower()); N = 9; grams = {}
        for l in open(a.snapshot):
            it = json.loads(l)
            for who, t in [("", it.get("body"))] + [((c.get("author") or {}).get("login", ""), c.get("body")) for c in it.get("comments") or [] if isinstance(c, dict)]:
                if who == a.maintainer: continue
                w = words(t)
                for i in range(len(w) - N + 1): grams.setdefault(" ".join(w[i:i + N]), it["number"])
        n = 0
        def chk(s, where):
            nonlocal n
            w = words(s); i = 0
            while i <= len(w) - N:
                g = " ".join(w[i:i + N])
                if g in grams:
                    j = i
                    while j <= len(w) - N and " ".join(w[j:j + N]) in grams: j += 1
                    print("shared with #%d in %s: %s" % (grams[g], where, " ".join(w[i:j + N - 1])[:200])); n += 1; i = j + N - 1
                else: i += 1
        for f in sorted(glob.glob(os.path.join(a.repo, "releases", "*", "changes.json"))):
            L = json.load(open(f)); v = os.path.basename(os.path.dirname(f)); chk(L.get("remarks"), v + " remarks")
            for c in L["changes"]:
                chk(c["summary"], c["id"] + " summary"); chk(c.get("note"), c["id"] + " note")
                for i in c.get("issues", []): chk(i.get("why"), c["id"] + " why")
            for x in L.get("issues_without_change", []): chk(x.get("why"), v + " without-change")
        print("check 2: %d shared run(s) of %d or more words" % (n, N))
    sys.exit(1 if bad else 0)

if __name__ == "__main__": main()
