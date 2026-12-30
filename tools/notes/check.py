#!/usr/bin/env python3
"""check.py <folder>: every hunk of manifest.json must be cited by an entry of its slice's entries file
(<folder>/slice-NN.entries.json, field "hunks") or stand in that file's "not_explained" list.
Prints the hunks nobody accounted for, unknown hunk ids, and the share of changed lines by confidence."""
import collections, json, os, sys

FIELDS = {
 "kind": {"fix", "new", "stricter", "looser", "speed", "behaviour", "removed", "internal", "unknown"},
 "effect": {"wrong-code", "compile-accepts", "compile-rejects", "crash", "missing-name", "diagnostic", "speed", "memory",
            "output-format", "none-visible", "unknown"},
 "area": {"c/front-end", "c++/parse", "c++/templates", "c++/overload-and-lookup", "c++/classes", "c++/constant-evaluation",
          "preprocessor", "several-files", "optimizer", "codegen-x64", "codegen-a64", "codegen-wasm", "linker-and-objects",
          "c-library", "c++-library", "headers-and-os-names", "driver-and-options", "diagnostics", "plugins",
          "build-and-release", "other"},
 "confidence": {"tested", "read", "guess"}}

def main():
    d = sys.argv[1]; man = json.load(open(os.path.join(d, "manifest.json")))
    size = {h["id"]: h["added"] + h["removed"] for h in man["hunks"]}; where = {h["id"]: h["slice"] for h in man["hunks"]}
    seen, lines, bad = set(), collections.Counter(), 0
    for s in man["slices"]:
        p = os.path.join(d, s["slice"] + ".entries.json")
        if not os.path.exists(p): print("missing:", p); bad += 1; continue
        e = json.load(open(p)); best = {}
        rank = {"tested": 0, "read": 1, "guess": 2, "not-explained": 3}
        for x in e.get("entries", []):
            for f, allowed in FIELDS.items():
                if x.get(f) not in allowed: print("value not in the list:", x.get("id"), f, repr(x.get(f))); bad += 1
            for t in x.get("tests", []):
                if not os.path.exists(os.path.join(d, t.get("path", "?"))): print("test not found:", x.get("id"), t.get("path")); bad += 1
            if x.get("confidence") == "tested" and not any(t.get("shows_difference") for t in x.get("tests", [])):
                print("tested without a test that shows a difference:", x.get("id")); bad += 1
            for h in x.get("hunks", []):
                if where.get(h) != s["slice"]: print("unknown or foreign hunk", h, "in", x.get("id")); bad += 1; continue
                c = x.get("confidence", "guess"); best[h] = min(best.get(h, c), c, key=lambda v: rank.get(v, 2))
        for x in e.get("not_explained", []):
            for h in x.get("hunks", []): best.setdefault(h, "not-explained")
        for h, c in best.items(): seen.add(h); lines[c] += size.get(h, 0)
    miss = [h for h in size if h not in seen]
    for h in miss: print("not accounted for:", h, where[h])
    tot = sum(size.values()) or 1
    print("changed lines by best confidence of an entry citing the hunk:",
          ", ".join("%s %d (%.0f%%)" % (k, v, 100.0 * v / tot) for k, v in sorted(lines.items())),
          "; not accounted for %d" % sum(size[h] for h in miss))
    sys.exit(1 if miss or bad else 0)

if __name__ == "__main__": main()
