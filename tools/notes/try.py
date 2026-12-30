#!/usr/bin/env python3
"""try.py --old <version> --new <version> <test> [--flags "..."] [--more <version> ...]

Runs one test program with two FTLC releases and with GCC and Clang, each inside the sandbox, one after the
other, and prints one JSON object with what each did. <test> is a .c or .cpp file, or a folder with the
sources and a file command.txt holding one shell command in which $FTLC stands for the compiler, for example
    $FTLC a.cpp b.cpp -o p && ./p
For a single file the command is: $FTLC <flags> <file> -o p && ./p   (--compile-only leaves out the run).
Write flags with an equals sign: --flags=-O0. The printed stdout is the first 400 characters.
For GCC and Clang, $FTLC becomes "g++ -std=c++23" / "clang++ -std=c++23", or "gcc -std=gnu23" /
"clang -std=gnu23" when the test has C sources only.

Environment: FTLC_CHANGELOG_BIN (folder with <version>/ftlc), FTLC_CHANGELOG_RUN (folder for case folders),
FTLC_CHANGELOG_BOX (sandbox program, called as: <box> <case folder> sh -c <command>)."""
import argparse, hashlib, json, os, re, shutil, subprocess, sys

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("test"); ap.add_argument("--old", required=True); ap.add_argument("--new", required=True)
    ap.add_argument("--more", nargs="*", default=[]); ap.add_argument("--flags", default=""); ap.add_argument("--compile-only", action="store_true")
    ap.add_argument("--name", default=None)
    a = ap.parse_args()
    binf, runf, box = (os.environ.get(k) for k in ("FTLC_CHANGELOG_BIN", "FTLC_CHANGELOG_RUN", "FTLC_CHANGELOG_BOX"))
    if not (binf and runf and box): sys.exit("set FTLC_CHANGELOG_BIN, FTLC_CHANGELOG_RUN and FTLC_CHANGELOG_BOX")
    t = os.path.abspath(a.test); isdir = os.path.isdir(t)
    files = sorted(os.listdir(t)) if isdir else [os.path.basename(t)]
    if isdir: cmd = open(os.path.join(t, "command.txt")).read().strip()
    else: cmd = "$FTLC %s %s -o p%s" % (a.flags, files[0], "" if a.compile_only else " && ./p")
    # C++ references when a C++ file is among the test's files or is named in its command (a file the command makes)
    conly = not any(re.search(r"\.(cpp|cc|cxx|hpp)$", f) for f in files) and not re.search(r"\.(cpp|cc|cxx)\b", cmd)
    comps = [(v, os.path.join(binf, v, "ftlc")) for v in [a.old, a.new] + a.more]
    lm = " -Wl,--no-as-needed -lm"  # FTLC needs no -lm; the C references do
    comps += [("gcc", "gcc -std=gnu23" + lm if conly else "g++ -std=c++23"), ("clang", "clang -std=gnu23" + lm if conly else "clang++ -std=c++23")]
    name = a.name or re.sub(r"[^A-Za-z0-9_.-]", "_", os.path.basename(t)); res = {"test": name, "command": cmd, "results": {}}
    for label, cc in comps:
        case = os.path.join(runf, name, label); shutil.rmtree(case, ignore_errors=True); os.makedirs(case)
        for f in files:
            if f != "command.txt": shutil.copy(os.path.join(t, f) if isdir else t, os.path.join(case, f))
        try:
            r = subprocess.run([box, case, "sh", "-c", cmd.replace("$FTLC", cc)], capture_output=True, timeout=600)
            out = r.stdout.decode("utf-8", "replace").replace(case, "<case>"); err = r.stderr.decode("utf-8", "replace").replace(case, "<case>")
            first = next((re.sub("\x1b\\[[0-9;]*m", "", l)[:200] for l in err.split("\n") if re.search(r"\berror\b|\bfault\b|\babort|\bsignal\b", l, re.I)), "")
            res["results"][label] = {"rc": r.returncode, "stdout": out[:400], "stdout_cut": len(out) > 400, "stdout_sha": hashlib.sha256(r.stdout).hexdigest()[:12],
                                     "first_error": first, "stderr_head": re.sub("\x1b\\[[0-9;]*m", "", err)[:300], "stderr_lines": err.count("\n")}
        except subprocess.TimeoutExpired:
            res["results"][label] = {"rc": None, "timeout": True}
    key = lambda x: (x.get("rc"), x.get("stdout_sha"), bool(x.get("first_error")))
    R = res["results"]; res["old_new_differ"] = key(R[a.old]) != key(R[a.new])
    # the same exit code and output, but another message: a difference of its own kind
    res["old_new_message_differs"] = R[a.old].get("first_error") != R[a.new].get("first_error")
    res["references_agree"] = key(R["gcc"]) == key(R["clang"]); res["new_matches_gcc"] = key(R[a.new]) == key(R["gcc"])
    print(json.dumps(res, indent=1))

if __name__ == "__main__": main()
