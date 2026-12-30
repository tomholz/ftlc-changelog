"""Read the stored answers of the released compilers (data/record/probes/<version>/, written by probe.py)."""
import json
import os
import re


def load(probes_dir, version):
    """The stored answers of one version, parsed, or None when the version was not probed."""
    d = os.path.join(probes_dir, version)
    if not os.path.isdir(d):
        return None

    def text(name):
        with open(os.path.join(d, name), encoding="utf-8") as f:
            return f.read()

    def unversioned(s):
        return s.replace(version, "<version>")

    status = json.loads(text("status.json"))
    help_all = unversioned(text("help-all.txt"))
    all_headers = headers(text("headers.tsv"))
    return {
        "status": status,
        "version_line": text("version.txt").strip(),
        "help": unversioned(text("help.txt")),
        "help_all": help_all,
        "help_options": help_options(help_all),
        "help_env": help_env(help_all),
        "help_warning_groups": help_warning_groups(help_all),
        "plugins": [line for line in text("plugins.txt").splitlines() if line.strip()],
        "predefined": {"c": predefined(text("predefined-c.txt")), "cxx": predefined(text("predefined-cxx.txt"))},
        "headers": {k: v for k, v in all_headers.items() if not is_control(k)},
        "header_controls": {k: v for k, v in all_headers.items() if is_control(k)},
        "options": {k: {"exit_status": v["exit_status"], "stderr": unversioned(v["stderr"])}
                    for k, v in options(text("options.tsv")).items()},
    }


def is_control(header):
    """True for the made-up header names that probe.py adds (see CONTROL_HEADER there)."""
    return header.rsplit("/", 1)[-1] in ("zz-no-such-header.h", "zz_no_such_header")


def help_options(text):
    """Option names in the first column of the help: lines that start with two spaces and a '-'.

    The first column is the text up to two or more spaces. In it, words are taken while they start with '-'
    (a ',' after them dropped); a word that starts with '<' or '[' is kept with the option before it
    (`-o <file>`).
    """
    out = []
    for line in text.splitlines():
        if not line.startswith("  -"):
            continue
        # The first column ends at two or more spaces; a long first column is followed by one space only,
        # and then the words decide.
        column = re.split(r" {2,}", line[2:], maxsplit=1)[0]
        last = None
        for word in column.split():
            if word.startswith("-"):
                last = word.rstrip(",")
                out.append(last)
            elif word[0] in "<[" and last is not None and out and out[-1] == last:
                out[-1] = last = last + " " + word.rstrip(",")
            else:
                break
    return sorted(set(out))


_ENV_LINE = re.compile(r"  ([A-Z][A-Z0-9_]+(?:=\S+)?(?:, [A-Z][A-Z0-9_]+)*)\s")


def help_env(text):
    """Environment variable names in the first column of the help (lines that start with two spaces and an
    upper-case name)."""
    out = set()
    for line in text.splitlines():
        m = _ENV_LINE.match(line)
        if m:
            for name in m.group(1).split(", "):
                out.add(name.split("=")[0])
    return sorted(out)


def help_warning_groups(text):
    """{heading: [warning names]} for the lists that `help warnings` prints (names indented by four spaces)."""
    out = {}
    heading = None
    for line in text.splitlines():
        if line.endswith(":") and not line.startswith(" "):
            heading = line[:-1]
        elif line.startswith("    ") and not line.startswith("     ") and heading is not None \
                and re.fullmatch(r"[a-z0-9+ -]+", line.strip()):
            out.setdefault(heading, []).extend(line.split())
    return out


_DEFINE = re.compile(r"#define ([A-Za-z_$][\w$]*(?:\([^)]*\))?)(?: (.*))?\Z")


def predefined(text):
    """{macro (with its parameter list): replacement} from the output of -E -dM."""
    out = {}
    for line in text.splitlines():
        m = _DEFINE.match(line)
        if m:
            out[m.group(1)] = m.group(2) or ""
    return out


def headers(text):
    out = {}
    for line in text.splitlines()[1:]:
        name, c, cxx, has_c, has_cxx = line.split("\t")
        out[name] = {"include_c": c == "yes", "include_cxx": cxx == "yes", "has_include_c": has_c == "1",
                     "has_include_cxx": has_cxx == "1"}
    return out


def options(text):
    out = {}
    for line in text.splitlines()[1:]:
        name, rc, err = (line.split("\t") + ["", ""])[:3]
        out[name] = {"exit_status": int(rc), "stderr": err}
    return out
