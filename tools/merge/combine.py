#!/usr/bin/env python3
"""combine.py <digest folder of the whole release> <part links.json> ... > links.json

Joins the links of the editors of a large release's parts into one file: the changes one after the other under
the ids their editors gave them, and under issues_without_change every issue of the digest that no part linked."""
import csv, json, os, sys

def main():
    d = sys.argv[1]; parts = [json.load(open(p)) for p in sys.argv[2:]]
    iss = [int(r["issue"][1:]) for r in csv.DictReader(open(os.path.join(d, "issues.tsv")), delimiter="\t", quoting=csv.QUOTE_NONE)]
    out = {"release": parts[0]["release"], "previous": parts[0]["previous"], "editor": parts[0].get("editor"), "parts": len(parts), "changes": [], "issues_without_change": [], "remarks": " ".join(p.get("remarks", "") for p in parts).strip()}
    linked = set(); why = {}
    for p in parts:
        for c in p["changes"]:
            out["changes"].append(c)  # the parts' ids (a001, b001 ...) stay: notes refer to them
            linked |= {i["issue"] for i in c.get("issues", [])}
        for x in p.get("issues_without_change", []): why.setdefault(x["issue"], x.get("why", ""))
    for n in iss:
        if n not in linked: out["issues_without_change"].append({"issue": n, "why": why.get(n) or "No editor of the release's parts connected an entry with it."})
    json.dump(out, sys.stdout, indent=1, ensure_ascii=False); print()

if __name__ == "__main__": main()
