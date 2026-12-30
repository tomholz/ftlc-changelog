#!/usr/bin/env python3
"""refrun.py <release folder under readings/>: runs every C++ test of the readers' entries once more with
Clang and libc++ (the readers' GCC and Clang both used libstdc++, so for the C++ library they were one
reference). Writes <release folder>/libcxx.json: per test what libc++ did, and whether that is what GCC with
libstdc++ did and what the new FTLC release did, by exit code and the first 400 characters of output.

Environment as for try.py: FTLC_CHANGELOG_RUN, FTLC_CHANGELOG_BOX."""
import json, os, re, shutil, subprocess, sys

CC = "clang++ -std=c++23 -stdlib=libc++"

def main():
    d = sys.argv[1]; runf, box = os.environ.get("FTLC_CHANGELOG_RUN"), os.environ.get("FTLC_CHANGELOG_BOX")
    if not (runf and box): sys.exit("set FTLC_CHANGELOG_RUN and FTLC_CHANGELOG_BOX")
    man = json.load(open(os.path.join(d, "manifest.json"))); out = []
    for s in man["slices"]:
        p = os.path.join(d, s["slice"] + ".entries.json")
        if not os.path.exists(p): continue
        for x in json.load(open(p)).get("entries", []):
            for i, t in enumerate(x.get("tests", [])):
                src = os.path.join(d, t.get("path", "?")); cmd = t.get("command", "")
                if not os.path.exists(src) or "$FTLC" not in cmd: continue
                files = sorted(os.listdir(src)) if os.path.isdir(src) else [os.path.basename(src)]
                if not any(re.search(r"\.(cpp|cc|cxx|hpp)$", f) for f in files): continue
                case = os.path.join(runf, "libcxx", x["id"] + "-%d" % i); shutil.rmtree(case, ignore_errors=True); os.makedirs(case)
                for f in files:
                    if f != "command.txt": shutil.copy(os.path.join(src, f) if os.path.isdir(src) else src, case)
                try:
                    r = subprocess.run([box, case, "sh", "-c", cmd.replace("$FTLC", CC)], capture_output=True, timeout=600)
                    so = r.stdout.decode("utf-8", "replace").replace(case, "<case>")[:400]; rc = r.returncode
                    err = next((re.sub("\x1b\\[[0-9;]*m", "", l)[:200] for l in r.stderr.decode("utf-8", "replace").replace(case, "<case>").split("\n") if re.search(r"\berror\b", l)), "")
                except subprocess.TimeoutExpired:
                    so, rc, err = "", None, "timeout"
                same = lambda rec: None if not rec else (rec.get("rc") == rc and (rec.get("stdout") or "")[:400] == so)
                out.append({"entry": x["id"], "test": t["path"], "libcxx": {"rc": rc, "stdout": so, "first_error": err},
                            "same_as_gcc_libstdcxx": same(t.get("gcc")), "same_as_new_release": same(t.get("new")), "same_as_old_release": same(t.get("old"))})
    json.dump({"reference": CC, "tests": out}, open(os.path.join(d, "libcxx.json"), "w"), indent=1, ensure_ascii=False)
    n = len(out); g = sum(1 for o in out if o["same_as_gcc_libstdcxx"]); w = sum(1 for o in out if o["same_as_new_release"])
    print("%s: %d C++ tests; libc++ same as GCC with libstdc++ %d; same as the new release %d" % (os.path.basename(d.rstrip("/")), n, g, w))

if __name__ == "__main__": main()
