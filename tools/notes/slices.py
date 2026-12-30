#!/usr/bin/env python3
"""slices.py --upstream <clone> --out <folder> <old> <new> [--max 600]

Cuts the source difference between two FTLC tags into slices for readers. Every hunk gets an id (H0001, ...)
and belongs to exactly one slice. Writes <folder>/slice-NN.patch (the hunks, with their ids in the hunk
headers) and <folder>/manifest.json (every hunk: file, position, lines added and removed, slice).

Read are src/, plugins/ and .github/. docs/, readme.md and checksums.txt are left out on purpose: readers
work without upstream's own statements, which are compared afterwards. The same input gives the same output."""
import argparse, json, os, re, subprocess, sys

PATHS = ["src", "plugins", ".github"]

def hunks(upstream, old, new):
    out = subprocess.run(["git", "-C", upstream, "diff", "-U5", "-M", "--no-color", old, new, "--"] + PATHS,
                         check=True, capture_output=True).stdout.decode("utf-8", "replace")
    res, head, cur, name = [], [], None, None
    for line in out.split("\n"):
        if line.startswith("diff --git "):
            cur, head = None, [line]
            m = re.match(r"diff --git a/(.*) b/(.*)$", line)
            name = m.group(2) if m else line
        elif line.startswith("@@"):
            cur = {"file": name, "head": list(head), "header": line, "lines": [], "added": 0, "removed": 0}
            res.append(cur)
        elif cur is None:
            head.append(line)
            if line.startswith("Binary files"):
                res.append({"file": name, "head": list(head), "header": "@@ binary @@", "lines": [], "added": 0, "removed": 0})
        else:
            cur["lines"].append(line)
            if line.startswith("+"): cur["added"] += 1
            elif line.startswith("-"): cur["removed"] += 1
    for h in res:
        while h["lines"] and h["lines"][-1] == "": h["lines"].pop()
    return res

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--upstream", default=os.environ.get("FTLC_UPSTREAM")); ap.add_argument("--out", required=True)
    ap.add_argument("--max", type=int, default=600); ap.add_argument("old"); ap.add_argument("new")
    a = ap.parse_args()
    if not a.upstream: sys.exit("give --upstream or FTLC_UPSTREAM")
    hs = hunks(a.upstream, a.old, a.new)
    slices, size = [[]], 0
    for i, h in enumerate(hs):
        h["id"] = "H%04d" % (i + 1)
        n = h["added"] + h["removed"]
        if slices[-1] and size + n > a.max: slices.append([]); size = 0
        slices[-1].append(h); size += n
    os.makedirs(a.out, exist_ok=True)
    man = {"old": a.old, "new": a.new, "paths": PATHS, "max_changed_lines_per_slice": a.max, "slices": [], "hunks": []}
    for k, sl in enumerate(slices):
        if not sl: continue
        sid = "slice-%02d" % (k + 1); text, last = [], None
        for h in sl:
            if h["file"] != last: text += h["head"]; last = h["file"]
            text.append(re.sub(r"^(@@[^@]*@@)", r"\1 [" + h["id"] + "]", h["header"])); text += h["lines"]
            m = re.match(r"@@ -(\d+)(?:,\d+)? \+(\d+)", h["header"])
            man["hunks"].append({"id": h["id"], "slice": sid, "file": h["file"], "old_line": int(m.group(1)) if m else None,
                                 "new_line": int(m.group(2)) if m else None, "added": h["added"], "removed": h["removed"]})
        with open(os.path.join(a.out, sid + ".patch"), "w") as f: f.write("\n".join(text) + "\n")
        man["slices"].append({"slice": sid, "hunks": len(sl), "files": sorted({h["file"] for h in sl}),
                              "added": sum(h["added"] for h in sl), "removed": sum(h["removed"] for h in sl)})
    with open(os.path.join(a.out, "manifest.json"), "w") as f: json.dump(man, f, indent=1); f.write("\n")
    for s in man["slices"]: print(s["slice"], s["hunks"], "hunks", "+%d -%d" % (s["added"], s["removed"]), len(s["files"]), "files")

if __name__ == "__main__": main()
