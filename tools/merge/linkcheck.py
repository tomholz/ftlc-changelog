#!/usr/bin/env python3
"""linkcheck.py --repo <this repository> <digest folder> <links.json>: every reader entry of the release must
be in exactly one change of links.json; issue numbers and upstream bullets must be ones the digest lists; the
fixed lists of kinds, effects and areas hold. Prints what is wrong and the counts."""
import argparse, collections, csv, json, os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "notes"))
from check import FIELDS

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--repo", required=True); ap.add_argument("digest"); ap.add_argument("links")
    ap.add_argument("--part", action="store_true", help="the digest holds a part of the release's entries: issues need not all be accounted for")
    a = ap.parse_args(); bad = 0
    ents = [r["id"] for r in csv.DictReader(open(os.path.join(a.digest, "entries.tsv")), delimiter="\t", quoting=csv.QUOTE_NONE)]
    iss = {int(r["issue"][1:]) for r in csv.DictReader(open(os.path.join(a.digest, "issues.tsv")), delimiter="\t", quoting=csv.QUOTE_NONE)}
    known = {json.loads(l)["number"] for l in open(os.path.join(a.repo, "data", "issues.jsonl"))}
    nb = len(re.findall(r"^\[U\d+\]", open(os.path.join(a.digest, "upstream.md")).read(), re.M))
    L = json.load(open(a.links)); seen = collections.Counter(); li = collections.Counter(); lb = set(); ids = set()
    for c in L["changes"]:
        if c["id"] in ids: print("change id twice:", c["id"]); bad += 1
        ids.add(c["id"])
        for f in ("kind", "effect", "area"):
            if c.get(f) not in FIELDS[f]: print("value not in the list:", c["id"], f, repr(c.get(f))); bad += 1
        if not c.get("summary"): print("no summary:", c["id"]); bad += 1
        if not (c.get("entries") or c.get("upstream") or c.get("docs")): print("change rests on no entry, upstream bullet or docs file:", c["id"]); bad += 1
        for e in c.get("entries", []): seen[e] += 1
        for i in c.get("issues", []):
            n = i["issue"] if isinstance(i, dict) else i; li[n] += 1
            if n not in known: print("no such issue:", c["id"], n); bad += 1
            elif n not in iss: print("note: issue outside the digest (allowed, say why in the link):", c["id"], n)
            if isinstance(i, dict) and i.get("link") not in ("certain", "probable"): print("link must be certain or probable:", c["id"], n); bad += 1
        for u in c.get("upstream", []):
            lb.add(u)
            if not (1 <= u <= nb): print("no such upstream bullet:", c["id"], u); bad += 1
    for e in ents:
        if seen[e] != 1: print("entry in %d changes:" % seen[e], e); bad += 1
    for e in seen:
        if e not in ents: print("unknown entry:", e); bad += 1
    listed = {x["issue"] for x in L.get("issues_without_change", [])}
    if not a.part:
        for n in sorted(iss - set(li) - listed): print("issue neither linked nor listed as without change:", n); bad += 1
    print("%d changes; %d entries; issues linked %d of %d, listed without change %d; upstream bullets linked %d of %d" %
          (len(L["changes"]), len(ents), len(set(li) & iss), len(iss), len(listed), len(lb), nb))
    sys.exit(1 if bad else 0)

if __name__ == "__main__": main()
