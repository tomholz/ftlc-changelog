#!/usr/bin/env python3
"""digest.py --repo <this repository> --upstream <clone> --out <folder> <previous> <release>

Puts side by side, for one release, what the three sources say, in a compact form for the editor who links them:
  entries.tsv   the readers' entries (readings/<release>/): id, kind, effect, area, confidence, files, summary
  issues.tsv    the issues that the issue table or upstream connects with this release: the example's verdict
                on the previous and on this release, the maintainer's "fixed in", whether upstream's notes name
                it, and what the old and the new compiler did (first error line or exit code)
  upstream.md   upstream's own notes for the release, numbered by bullet, and the other docs changes
Nothing here is new information; every line comes from data/, readings/ or the upstream repository."""
import argparse, glob, json, os, re, subprocess, sys

def outcome(case, target):
    i = case.get("cells", {}).get(target)
    if i is None: return "-"
    parts = []
    for s in case["outcomes"][i].get("steps", []):
        if "skipped" in s: continue
        if s.get("err"): parts.append("%s fails: %s" % (s["kind"], s["err"][:150]))
        elif s.get("kind") == "run": parts.append("run rc %s out %r" % (s.get("rc"), (s.get("stdout") or "")[:60]))
        else: parts.append("%s rc %s" % (s.get("kind"), s.get("rc")))
    return "; ".join(parts) or "-"

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--repo", required=True); ap.add_argument("--upstream", required=True)
    ap.add_argument("--out", required=True); ap.add_argument("prev"); ap.add_argument("rel")
    ap.add_argument("--snapshot", help="issues.jsonl of the work folder's snapshot: adds the maintainer's last comment (the digest then holds upstream's words and stays in the work folder)")
    ap.add_argument("--areas", help="comma-separated areas: only the entries of these areas (to share a large release among editors)")
    a = ap.parse_args(); os.makedirs(a.out, exist_ok=True); clean = lambda s: re.sub(r"\s+", " ", str(s)).strip()
    with open(os.path.join(a.out, "entries.tsv"), "w") as f:
        f.write("id\tkind\teffect\tarea\ttargets\tconfidence\tfiles\tsummary\told_release_message\tnotes\n"); n = 0
        areas = set(a.areas.split(",")) if a.areas else None
        for p in sorted(glob.glob(os.path.join(a.repo, "readings", a.rel, "slice-*.entries.json"))):
            for x in json.load(open(p))["entries"]:
                files = ", ".join(sorted({(e.get("file") or "").replace("src/", "") + (":" + e["function"] if e.get("function") else "") for e in x.get("evidence", [])}))
                if areas and x["area"] not in areas: continue
                msg = next((t["old"].get("first_error") for t in x.get("tests", []) if t.get("shows_difference") and (t.get("old") or {}).get("first_error")), "")
                f.write("\t".join([x["id"], x["kind"], x["effect"], x["area"], ",".join(x.get("targets") or []), x["confidence"], clean(files)[:160],
                                   clean(x["summary"]), clean(msg)[:150] or "-", clean(x.get("notes") or "")[:200] or "-"]) + "\n"); n += 1
    m = 0; last = {}; mention = set()
    if a.snapshot:
        sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "issues"))
        from extract import MAINTAINERS
        for l in open(a.snapshot):
            it = json.loads(l)
            for c in it.get("comments") or []:
                if ((c.get("author") or {}).get("login")) in MAINTAINERS:
                    last[it["number"]] = c.get("body") or ""
                    if re.search(r"(?<![\d.])" + re.escape(a.rel) + r"(?![\d])", c.get("body") or ""): mention.add(it["number"])
    with open(os.path.join(a.out, "issues.tsv"), "w") as f:
        f.write("issue\tstate\tkinds\tverdict_prev\tverdict_rel\toutcome_changes_here\tmaintainer_fixed_in\tnamed_in_upstream_notes\ttitle\told_result\tnew_result\tmaintainers_last_comment\n")
        for l in open(os.path.join(a.repo, "data", "issues.jsonl")):
            r = json.loads(l); mt = r.get("maintainer") or {}; v = r.get("verdicts") or {}
            claim = mt.get("fixed_in") == a.rel or a.rel in (mt.get("partly_fixed_in") or []) or mt.get("no_longer_reproduces_as_of") == a.rel
            named = a.rel in (mt.get("named_in_changes_md") or []); chg = a.rel in (r.get("outcome_changes_at") or [])
            if not (claim or named or chg or r["number"] in mention or (v and v.get(a.prev) != v.get(a.rel))): continue
            c = next((c for c in r.get("cases") or [] if a.rel in (c.get("outcome_changes_at") or [])), (r.get("cases") or [None])[0])
            f.write("\t".join(["#%d" % r["number"], r["state"], ",".join(r.get("kinds") or []) or "-", v.get(a.prev, "-"), v.get(a.rel, "-"),
                               "yes" if chg else "no", mt.get("fixed_in") or "-", "yes" if named else "no", clean(r["title"])[:150],
                               clean(outcome(c, a.prev)) if c else "-", clean(outcome(c, a.rel)) if c else "-",
                               clean(last.get(r["number"], ""))[:300] or "-"]) + "\n"); m += 1
    for notes in ("docs/changes.md", "docs/changes/v%s.md" % a.rel):          # one file per release from 0.5.8 on
        text = subprocess.run(["git", "-C", a.upstream, "show", a.rel + ":" + notes], capture_output=True, text=True).stdout
        if text: break
    sec, on = [], False
    for line in text.split("\n"):
        if line.startswith("## "): on = line.startswith("## " + a.rel + " ")
        elif on: sec.append(line)
    k = 0; out = ["# Upstream's notes for %s (%s of the tag), bullets numbered" % (a.rel, notes), ""]
    for line in sec:
        if line.startswith("- "): k += 1; out.append("[U%d] %s" % (k, line[2:]))
        elif line.strip(): out.append("     " + line.strip())
    d = subprocess.run(["git", "-C", a.upstream, "diff", "-U0", a.prev, a.rel, "--", "docs", "readme.md", ":!docs/changes.md", ":!docs/changes/"], capture_output=True, text=True).stdout
    out += ["", "# Other changes under docs/ and in readme.md (added and removed lines)", ""] + [x for x in d.split("\n") if (x[:1] in "+-" and x[:1] and not x.startswith(("+++ ", "--- "))) or x.startswith("diff ")]
    open(os.path.join(a.out, "upstream.md"), "w").write("\n".join(out) + "\n")
    print(a.rel, "entries", n, "issues", m, "upstream bullets", k)

if __name__ == "__main__": main()
