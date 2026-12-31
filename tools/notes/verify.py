#!/usr/bin/env python3
"""verify.py <release folder> [slice-NN ...]: runs every test of the entries files again with the old and
the new release and compares exit code and output with what the reader wrote down. A second, independent
run of the "tested" evidence. Prints every test whose result is not the recorded one.

Environment as for try.py: FTLC_CHANGELOG_BIN, FTLC_CHANGELOG_RUN, FTLC_CHANGELOG_BOX."""
import json, os, shutil, subprocess, sys

def run(box, case, cmd):
    try:
        r = subprocess.run([box, case, "sh", "-c", cmd], capture_output=True, timeout=600)
        return r.returncode, r.stdout.decode("utf-8", "replace").replace(case, "<case>")
    except subprocess.TimeoutExpired:
        return None, ""

def main():
    d = sys.argv[1]; only = set(sys.argv[2:])
    binf, runf, box = (os.environ.get(k) for k in ("FTLC_CHANGELOG_BIN", "FTLC_CHANGELOG_RUN", "FTLC_CHANGELOG_BOX"))
    if not (binf and runf and box): sys.exit("set FTLC_CHANGELOG_BIN, FTLC_CHANGELOG_RUN and FTLC_CHANGELOG_BOX")
    man = json.load(open(os.path.join(d, "manifest.json"))); n = same = 0; out = []
    for s in man["slices"]:
        p = os.path.join(d, s["slice"] + ".entries.json")
        if (only and s["slice"] not in only) or not os.path.exists(p): continue
        for x in json.load(open(p)).get("entries", []):
            for i, t in enumerate(x.get("tests", [])):
                src = os.path.join(d, t.get("path", "?")); cmd = t.get("command", "")
                if not os.path.exists(src) or "$FTLC" not in cmd:
                    out.append((x["id"], t.get("path"), "cannot be rerun: no file or no $FTLC command")); n += 1; continue
                ok = True; notes = []
                for label, ver in (("old", man["old"]), ("new", man["new"])):
                    case = os.path.join(runf, "verify", x["id"] + "-%d" % i, label); shutil.rmtree(case, ignore_errors=True); os.makedirs(case)
                    if os.path.isdir(src):
                        for f in os.listdir(src):
                            if f != "command.txt": shutil.copy(os.path.join(src, f), case)
                    else: shutil.copy(src, case)
                    rc, so = run(box, case, cmd.replace("$FTLC", os.path.join(binf, ver, "ftlc")))
                    rec = t.get(label) or {}
                    if rc != rec.get("rc") or (rec.get("stdout") is not None and so[:400] != rec["stdout"][:400]):
                        ok = False; notes.append("%s: recorded rc %r %r, now rc %r %r" % (label, rec.get("rc"), (rec.get("stdout") or "")[:60], rc, so[:60]))
                n += 1; same += ok
                if not ok: out.append((x["id"], t.get("path"), "; ".join(notes)))
    for o in out: print(*o, sep=" | ")
    print("%d tests rerun, %d with the recorded result, %d not" % (n, same, n - same))

if __name__ == "__main__": main()
