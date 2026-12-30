#!/usr/bin/env python3
"""Ask the released compilers about themselves and store the answers in data/record/probes/.

    probe.py candidates --upstream <clone>
        Rebuild the lists of header names and options to ask about, from every tag of the source.
    probe.py run --bin <dir> --work <dir> [--runner <program>] <version>|all
        Run <dir>/<version>/ftlc and store its answers.

Every probe is cheap: --version, --help, `help all`, the predefined macros of an empty file, one
`#include` or one option on a one-line file. Nothing is linked or run but the compiler itself. All probes
of a version are one shell script, run once. With --runner the script runs as
`<runner> <case folder> sh probe.sh <ftlc>` (a sandbox that takes the folder it may write to, then the
command); without it, directly in the case folder. The case folder is <work>/<version>; it is emptied first.
"""
import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract  # noqa: E402
import gitsrc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
PROBES = os.path.join(ROOT, "data", "record", "probes")

_HEADER = re.compile(r"[A-Za-z0-9_+-]+(?:/[A-Za-z0-9_+.-]+)*\.h(?:pp)?\Z")
_PLAIN_HEADER = re.compile(r"[a-z_][a-z0-9_]*\Z")
CONTROL_HEADER = "zz-no-such-header.h"
CONTROL_PLAIN = "zz_no_such_header"


def header_candidates(up):
    """Header names the source of any tag mentions: the header tables, the prelude's section lines, and
    every word of a string literal of src/front or src/driver that ends in .h or .hpp. Names of the
    compiler's own source files (src/<name> at any tag) are left out."""
    names = set()
    own = set()
    for tag in up.tags():
        src = extract.Source(up, tag)
        own.update(p[4:] for p in up.tree(tag) if p.startswith("src/"))
        for table in extract.header_tables(src).values():
            names.update(table or [])
        names.update(extract.prelude_section_names(src))
        for path in src.paths(("src/front/", "src/driver/")):
            for t in src.toks(path):
                if t.kind == "str" and ".h" in t.text:
                    for word in t.text.split():
                        if _HEADER.match(word):
                            names.add(word)
        up.forget(tag)
    names = set(n for n in names if n not in own and (_HEADER.match(n) or _PLAIN_HEADER.match(n)))
    # Controls: one name per folder that no system has, to show where any name at all is accepted.
    folders = set(n.rsplit("/", 1)[0] + "/" for n in names if "/" in n)
    names.update(f + CONTROL_HEADER for f in folders)
    names.update((CONTROL_HEADER, CONTROL_PLAIN))
    return sorted(names)


def option_candidates(up):
    """Options to try as written: the option-like literals of the driver that do not end in = or , and the
    entries of accepted_f_options without a *, of every tag."""
    names = set()
    for tag in up.tags():
        src = extract.Source(up, tag)
        for lit in extract.driver_option_literals(src):
            if lit[-1] not in "=,":
                names.add(lit)
        for row in extract.accepted_f_options(src) or []:
            n = row["name"]
            if "*" in n:
                continue
            if n.startswith("-f[no-]"):
                names.add("-f" + n[7:])
                names.add("-fno-" + n[7:])
            else:
                names.add(n)
        up.forget(tag)
    return sorted(names)


def cmd_candidates(args):
    up = gitsrc.Upstream(args.upstream)
    os.makedirs(PROBES, exist_ok=True)
    for name, values in (("candidate-headers.txt", header_candidates(up)),
                         ("candidate-options.txt", option_candidates(up))):
        with open(os.path.join(PROBES, name), "w", encoding="utf-8", newline="\n") as f:
            f.write("".join(v + "\n" for v in values))
        print("%s: %d" % (name, len(values)))


def read_list(name):
    with open(os.path.join(PROBES, name), encoding="utf-8") as f:
        return [line.rstrip("\n") for line in f if line.strip()]


def sh_quote(s):
    return "'" + s.replace("'", "'\\''") + "'"


def build_case(case, headers, options):
    if os.path.isdir(case):
        shutil.rmtree(case)
    os.makedirs(os.path.join(case, "inc"))

    def put(name, text):
        with open(os.path.join(case, name), "w", encoding="utf-8", newline="\n") as f:
            f.write(text)

    put("empty.c", "")
    put("empty.cpp", "")
    put("tiny.c", "int main(void) { return 0; }\n")
    put("has-include.c", "".join("#if __has_include(<%s>)\nHAS %s\n#endif\n" % (h, h) for h in headers))
    for n, h in enumerate(headers):
        put("inc/%d.c" % n, "#include <%s>\n" % h)
    lines = [
        'F="$1"',
        'one() { name="$1"; shift; "$F" "$@" < /dev/null > "$name.out" 2> "$name.err"; echo $? > "$name.rc"; }',
        "one version --version",
        "one help --help",
        "one help-all help all",
        "one plugins --plugins",
        "one predefined-c -E -dM empty.c",
        "one predefined-cxx -E -dM empty.cpp",
        "one has-include-c -E -P has-include.c",
        "one has-include-cxx -E -P -x c++ has-include.c",
        ": > include.res",
    ]
    for n in range(len(headers)):
        lines.append('"$F" -E -P inc/%d.c < /dev/null > /dev/null 2>&1; c=$?; '
                     '"$F" -E -P -x c++ inc/%d.c < /dev/null > /dev/null 2>&1; echo "%d $c $?" >> include.res'
                     % (n, n, n))
    lines.append(": > option.res")
    for n, o in enumerate(options):
        lines.append('timeout 10 "$F" -fsyntax-only tiny.c %s < /dev/null > /dev/null 2> option.err; '
                     'echo "%d $? $(head -n 1 option.err)" >> option.res' % (sh_quote(o), n))
    lines.append("echo complete > done.rc")
    put("probe.sh", "\n".join(lines) + "\n")


def run_case(case, ftlc, runner):
    cmd = ["sh", "probe.sh", ftlc]
    if runner:
        cmd = [runner, case] + cmd
        env = None
    else:
        env = {"PATH": "/usr/bin:/bin", "HOME": case, "LANG": "C.UTF-8", "FTLC_NOCACHE": "1"}
    subprocess.run(cmd, cwd=case, env=env, check=True, stdin=subprocess.DEVNULL)
    if not os.path.exists(os.path.join(case, "done.rc")):
        raise SystemExit("probe script did not finish in " + case)


def file_digest(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def collect(case, out, version, headers, options, private, binary):
    """Turn the case folder's raw files into the stored answers."""
    def raw(name):
        with open(os.path.join(case, name), encoding="utf-8", errors="replace") as f:
            text = f.read()
        for secret in private:
            text = text.replace(secret, "<path>")
        return text

    os.makedirs(out, exist_ok=True)
    status = {}
    for name in ("version", "help", "help-all", "plugins", "predefined-c", "predefined-cxx", "has-include-c",
                 "has-include-cxx"):
        status[name] = {"exit_status": int(raw(name + ".rc").strip()), "stderr": raw(name + ".err")}
    for name in ("version", "help", "help-all", "plugins", "predefined-c", "predefined-cxx"):
        with open(os.path.join(out, name + ".txt"), "w", encoding="utf-8", newline="\n") as f:
            f.write(raw(name + ".out"))

    has = {}
    for lang in ("c", "cxx"):
        has[lang] = set(line[4:] for line in raw("has-include-%s.out" % lang).splitlines() if line.startswith("HAS "))
    rows = ["header\tinclude_c\tinclude_cxx\thas_include_c\thas_include_cxx"]
    results = {}
    for line in raw("include.res").splitlines():
        n, c, cxx = line.split()
        results[int(n)] = (c, cxx)
    for n, h in enumerate(headers):
        c, cxx = results[n]
        rows.append("%s\t%s\t%s\t%d\t%d" % (h, "yes" if c == "0" else "no", "yes" if cxx == "0" else "no",
                                           h in has["c"], h in has["cxx"]))
    with open(os.path.join(out, "headers.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(rows) + "\n")

    rows = ["option\texit_status\tfirst_line_of_stderr"]
    results = {}
    for line in raw("option.res").splitlines():
        parts = line.split(" ", 2)
        results[int(parts[0])] = (parts[1], parts[2].replace("\t", " ") if len(parts) > 2 else "")
    for n, o in enumerate(options):
        rc, err = results[n]
        rows.append("%s\t%s\t%s" % (o, rc, err))
    with open(os.path.join(out, "options.tsv"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(rows) + "\n")
    with open(os.path.join(out, "status.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump({"version": version, "binary": binary, "probes": status}, f, indent=1, sort_keys=True,
                  ensure_ascii=False)
        f.write("\n")


def cmd_run(args):
    headers = read_list("candidate-headers.txt")
    options = read_list("candidate-options.txt")
    bin_dir = os.path.abspath(args.bin)
    work = os.path.abspath(args.work)
    versions = sorted((d for d in os.listdir(bin_dir) if os.path.exists(os.path.join(bin_dir, d, "ftlc"))),
                      key=gitsrc.version_key) if args.version == "all" else [args.version]
    for v in versions:
        case = os.path.join(work, v)
        ftlc = os.path.join(bin_dir, v, "ftlc")
        build_case(case, headers, options)
        run_case(case, ftlc, args.runner or os.environ.get("FTLC_RECORD_RUNNER"))
        binary = {"file": "ftlc", "bytes": os.path.getsize(ftlc), "sha256": file_digest(ftlc)}
        collect(case, os.path.join(PROBES, v), v, headers, options, [case, os.path.join(bin_dir, v), bin_dir, work],
                binary)
        print("probed", v)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("candidates")
    c.add_argument("--upstream", default=os.environ.get("FTLC_UPSTREAM"), required=not os.environ.get("FTLC_UPSTREAM"))
    c.set_defaults(fn=cmd_candidates)
    r = sub.add_parser("run")
    r.add_argument("--bin", default=os.environ.get("FTLC_BIN"), required=not os.environ.get("FTLC_BIN"))
    r.add_argument("--work", default=os.environ.get("FTLC_WORK"), required=not os.environ.get("FTLC_WORK"))
    r.add_argument("--runner", default=None)
    r.add_argument("version")
    r.set_defaults(fn=cmd_run)
    args = p.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()
