#!/usr/bin/env python3
"""later.py <release folder under readings/> <latest release>: for every reader's test whose result on the
entry's release is not GCC's (by exit code and the first 400 characters of output), runs the test with the
latest release. Writes <release folder>/later.json: what the latest release does, and whether that is GCC's
result, the entry's release's result, or neither. A page can then say whether a difference a reader saw at
one release is still there.

Environment as for try.py: FTLC_CHANGELOG_BIN, FTLC_CHANGELOG_RUN, FTLC_CHANGELOG_BOX."""
import json, os, re, shutil, subprocess, sys

def main():
    d, latest = sys.argv[1], sys.argv[2]
    binf, runf, box = (os.environ.get(k) for k in ("FTLC_CHANGELOG_BIN", "FTLC_CHANGELOG_RUN", "FTLC_CHANGELOG_BOX"))
    if not (binf and runf and box): sys.exit("set FTLC_CHANGELOG_BIN, FTLC_CHANGELOG_RUN and FTLC_CHANGELOG_BOX")
    man = json.load(open(os.path.join(d, "manifest.json"))); out = []; cc = os.path.join(binf, latest, "ftlc")
    key = lambda r: None if not r else (r.get("rc"), (r.get("stdout") or "")[:400])
    for s in man["slices"]:
        p = os.path.join(d, s["slice"] + ".entries.json")
        if not os.path.exists(p): continue
        for x in json.load(open(p)).get("entries", []):
            for i, t in enumerate(x.get("tests", [])):
                src = os.path.join(d, t.get("path", "?")); cmd = t.get("command", "")
                if not os.path.exists(src) or "$FTLC" not in cmd or not t.get("gcc") or not t.get("new"): continue
                if key(t["new"]) == key(t["gcc"]): continue
                files = sorted(os.listdir(src)) if os.path.isdir(src) else [os.path.basename(src)]
                case = os.path.join(runf, "later", x["id"] + "-%d" % i); shutil.rmtree(case, ignore_errors=True); os.makedirs(case)
                for f in files:
                    if f != "command.txt": shutil.copy(os.path.join(src, f) if os.path.isdir(src) else src, case)
                try:
                    r = subprocess.run([box, case, "sh", "-c", cmd.replace("$FTLC", cc)], capture_output=True, timeout=600)
                    res = {"rc": r.returncode, "stdout": r.stdout.decode("utf-8", "replace").replace(case, "<case>")[:400]}
                    res["first_error"] = next((re.sub("\x1b\\[[0-9;]*m", "", l)[:200] for l in r.stderr.decode("utf-8", "replace").replace(case, "<case>").split("\n") if re.search(r"\berror\b|\bfault\b|\babort|\bsignal\b", l, re.I)), "")
                except subprocess.TimeoutExpired:
                    res = {"rc": None, "stdout": "", "first_error": "timeout"}
                k = key(res); out.append({"entry": x["id"], "test": t["path"], "latest": res,
                                          "latest_is": "as-gcc" if k == key(t["gcc"]) else "as-the-entry's-release" if k == key(t["new"]) else "neither"})
    json.dump({"latest": latest, "tests": out}, open(os.path.join(d, "later.json"), "w"), indent=1, ensure_ascii=False)
    c = {}
    for o in out: c[o["latest_is"]] = c.get(o["latest_is"], 0) + 1
    print("%s: %d tests differed from GCC at the entry's release; on %s: %s" % (os.path.basename(d.rstrip("/")), len(out), latest, c))

if __name__ == "__main__": main()
