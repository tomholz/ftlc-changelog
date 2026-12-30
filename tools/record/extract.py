"""Facts read from one tag of the FTLC source. Every function takes the upstream clone and a tag.

Nothing here interprets: tables are read as written, patterns are stated in data/record/README.md.
"""
import re

import cpplex

# The fixed mapping of path prefixes to subsystems; the first prefix that matches wins.
SUBSYSTEMS = (
    ("src/front/", "front-end"),
    ("src/ir/", "optimizer"),
    ("src/arch/", "code-generators"),
    ("src/backend/", "code-generators"),
    ("src/os/", "object-formats"),
    ("src/driver/", "driver"),
    ("src/plugin/", "plugin-support"),
    ("src/support/", "support"),
    ("src/rt/prelude/", "library-cxx"),
    ("src/rt/", "library-c-runtime"),
    ("src/tools/train/", "training-programs"),
    ("src/tools/", "build-tools"),
    ("src/", "source-top"),
    ("plugins/", "plugins"),
    ("docs/", "docs"),
    (".github/", "github"),
    ("", "top-level"),
)
SUBSYSTEM_ORDER = []
for _prefix, _name in SUBSYSTEMS:
    if _name not in SUBSYSTEM_ORDER:
        SUBSYSTEM_ORDER.append(_name)

# Source files of the compiler itself (not the library it embeds, not the training programs).
COMPILER_DIRS = ("src/front/", "src/ir/", "src/arch/", "src/backend/", "src/os/", "src/driver/", "src/plugin/",
                 "src/support/")
CODE_SUFFIXES = (".cpp", ".h", ".hpp", ".c", ".inc")

# Functions whose format argument is a diagnostic text, and the class the record files them under.
EMITTERS = {
    "fatal": "error", "error": "error", "soft_error": "error", "ce_error": "error", "option_error": "error",
    "usage": "error", "fail": "error", "type_fail": "error", "unsupported": "error",
    "warning": "warning",
    "diag_help": "note", "diag_label": "note", "diag_note": "note", "diag_note_at": "note",
    "diag_note_kind": "note", "diag_secondary": "note", "note": "note",
}


def subsystem(path):
    for prefix, name in SUBSYSTEMS:
        if path.startswith(prefix):
            return name
    return "top-level"


class Source:
    """One tag's files, tokenized on demand."""

    def __init__(self, upstream, tag):
        self.up, self.tag = upstream, tag
        self._toks = {}

    def paths(self, prefixes, suffixes=CODE_SUFFIXES):
        if isinstance(prefixes, str):
            prefixes = (prefixes,)
        return sorted(p for p in self.up.tree(self.tag) if p.startswith(tuple(prefixes)) and p.endswith(suffixes))

    def text(self, path):
        return self.up.read(self.tag, path)

    def texts(self, paths):
        return self.up.read_many(self.tag, paths)

    def toks(self, path):
        if path not in self._toks:
            text = self.text(path)
            self._toks[path] = cpplex.tokens(text) if text is not None else None
        return self._toks[path]

    def compiler_paths(self):
        return self.paths(COMPILER_DIRS) + [p for p in ("src/targets.h", "src/unity.cpp", "src/version.h")
                                            if p in self.up.tree(self.tag)]


def _find_seq(toks, texts, start=0):
    n = len(texts)
    for i in range(start, len(toks) - n + 1):
        if all(toks[i + k].text == texts[k] and toks[i + k].kind != "str" for k in range(n)):
            return i
    return -1


def version_header(src):
    """The version string of src/version.h."""
    text = src.text("src/version.h")
    if text is None:
        return None
    m = re.search(r'ftlc_public_version\s*=\s*"([^"]*)"', text)
    return m.group(1) if m else None


def checksums(src):
    """The lines of checksums.txt: [{file, sha256}]."""
    text = src.text("checksums.txt")
    if text is None:
        return None
    out = []
    for line in text.splitlines():
        parts = line.split()
        if len(parts) == 2 and re.fullmatch(r"[0-9a-f]{64}", parts[0]):
            out.append({"file": parts[1], "sha256": parts[0]})
    return out


def warnings(src):
    """The FTL_WARNINGS table of src/support/diag.h: [{id, name, groups}] in table order."""
    toks = src.toks("src/support/diag.h")
    if toks is None:
        return None
    i = _find_seq(toks, ["#", "define", "FTL_WARNINGS", "(", "X", ")"])
    if i < 0:
        return None
    i += 6
    out = []
    while i < len(toks):
        if toks[i].text == "\\" and toks[i].kind == "punct":
            i += 1
            continue
        if not (toks[i].text == "X" and toks[i + 1].text == "("):
            break
        close = cpplex.matching(toks, i + 1)
        inner = toks[i + 2:close]
        if not (len(inner) >= 5 and inner[0].kind == "id" and inner[1].text == "," and inner[2].kind == "str"
                and inner[3].text == ","):
            return None
        groups = [t.text for t in inner[4:] if t.kind == "id"]
        out.append({"id": inner[0].text, "name": inner[2].text, "groups": groups})
        i = close + 1
    return out


def _array_after(toks, names, start=0):
    """Token range (open, close) of the braces of `names[-1][] = {...}` found after the earlier names in order."""
    i = start
    for name in names[:-1]:
        i = _find_seq(toks, [name], i)
        if i < 0:
            return None
        i += 1
    while True:
        i = _find_seq(toks, [names[-1], "[", "]", "=", "{"], i)
        if i < 0:
            return None
        open_ = i + 4
        close = cpplex.matching(toks, open_)
        return (open_, close) if close > 0 else None


def accepted_f_options(src):
    """The accepted_f_options table of the driver: -f options taken and ignored. [{name, warns}]"""
    toks = src.toks("src/driver/main.cpp")
    r = _array_after(toks, ["accepted_f_options"]) if toks else None
    if r is None:
        return None
    out = []
    i = r[0] + 1
    while i < r[1]:
        if toks[i].text == "{" and toks[i].kind == "punct":
            close = cpplex.matching(toks, i)
            inner = toks[i + 1:close]
            if inner and inner[0].kind == "str":
                out.append({"name": inner[0].text, "warns": any(t.text == "true" for t in inner[1:])})
            i = close + 1
        else:
            i += 1
    return out


def feature_macro_table(src):
    """The cxx_feature_macros table of src/front/predef.cpp: {name: value as written}."""
    toks = src.toks("src/front/predef.cpp")
    r = _array_after(toks, ["cxx_feature_macros"]) if toks else None
    if r is None:
        return None
    out = {}
    i = r[0] + 1
    while i < r[1]:
        if toks[i].text == "{" and toks[i].kind == "punct":
            close = cpplex.matching(toks, i)
            inner = toks[i + 1:close]
            if len(inner) >= 3 and inner[0].kind == "str" and inner[1].text == ",":
                out[inner[0].text] = "".join(t.text for t in inner[2:])
            i = close + 1
        else:
            i += 1
    return out


def _string_list(src, path, names):
    toks = src.toks(path)
    r = _array_after(toks, names) if toks else None
    if r is None:
        return None
    return [t.text for t in toks[r[0] + 1:r[1]] if t.kind == "str"]


def header_tables(src):
    """Header-name tables of src/front/preprocess.cpp, as written (they cover every target)."""
    return {
        "known_system_header": _string_list(src, "src/front/preprocess.cpp", ["known_system_header", "hdrs"]),
        "cxx_standard_header": _string_list(src, "src/front/preprocess.cpp", ["cxx_standard_header", "names"]),
    }


_SECTION = re.compile(r"^//@section(-cr|-c)?[ \t]+(.*)$", re.M)


def prelude_section_names(src):
    """Names on the //@section lines of the prelude (the headers a section belongs to), without the
    entries that start with *, &, @ or ?."""
    names = set()
    paths = src.paths("src/rt/prelude/")
    texts = src.texts(paths)
    for p in paths:
        for m in _SECTION.finditer(texts[p]):
            for word in m.group(2).split():
                if word[0] not in "*&@?":
                    names.add(word)
    return sorted(names)


def unsupported_features(src):
    """The entries of namespace Unsupported in src/front/unsupported.h: [{id, feature, use}]."""
    toks = src.toks("src/front/unsupported.h")
    if toks is None:
        return None
    i = _find_seq(toks, ["namespace", "Unsupported", "{"])
    if i < 0:
        return None
    end = cpplex.matching(toks, i + 2)
    out = []
    j = i + 3
    while j < end:
        if toks[j].kind == "id" and toks[j + 1].text == "{" and toks[j + 1].kind == "punct":
            close = cpplex.matching(toks, j + 1)
            strs = [t.text for t in toks[j + 2:close] if t.kind == "str"]
            if strs:
                out.append({"id": toks[j].text, "feature": strs[0], "use": strs[1] if len(strs) > 1 else None})
            j = close + 1
        else:
            j += 1
    return out


def _area(path):
    if path.startswith("src/rt/"):
        return "library"
    if path.startswith("src/tools/"):
        return "tools"
    return "compiler"


_ENV_NAME = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
_FTLC_NAME = re.compile(r"(FTLC_[A-Z0-9_]*[A-Z0-9])=?\Z")


def environment(src):
    """Environment variable names.

    read: the string literal that is the first argument of a call of a function whose name ends in
    `getenv`, with the areas (compiler, library, tools) of the files that have the call.
    mentioned: other string literals of the form FTLC_NAME or FTLC_NAME= (never passed to getenv directly).
    """
    read, mentioned = {}, {}
    for path in src.paths("src/"):
        toks = src.toks(path)
        area = _area(path)
        for i, t in enumerate(toks):
            if t.kind == "str":
                m = _FTLC_NAME.match(t.text)
                if m:
                    mentioned.setdefault(m.group(1), set()).add(area)
            elif (t.kind == "id" and t.text.endswith("getenv") and i + 2 < len(toks) and toks[i + 1].text == "("
                  and toks[i + 2].kind == "str" and _ENV_NAME.match(toks[i + 2].text)):
                read.setdefault(toks[i + 2].text, set()).add(area)
    return {
        "read": {k: sorted(v) for k, v in sorted(read.items())},
        "mentioned": {k: sorted(v) for k, v in sorted(mentioned.items()) if k not in read},
    }


_OPTION = re.compile(r"--?[A-Za-z][A-Za-z0-9_+.-]*[=,]?\Z")


def driver_option_literals(src):
    """String literals of src/driver/*.cpp that have the form of an option (-x, --x, -x=, -Wl,).

    src/driver/upgrade.cpp is left out: its literals of this form are arguments for the download program.
    """
    out = set()
    for path in src.paths("src/driver/"):
        if path == "src/driver/upgrade.cpp":
            continue
        for t in src.toks(path):
            if t.kind == "str" and _OPTION.match(t.text):
                out.add(t.text)
    return sorted(out)


def messages(src):
    """Diagnostic texts: string literals in the format argument of calls of the EMITTERS.

    The format argument is the first argument that has a string literal outside nested brackets; all such
    literals of that argument are taken (the alternatives of a ?: for example). Returns {(class, text)}.
    """
    out = set()
    calls = with_text = 0
    for path in src.compiler_paths():
        toks = src.toks(path)
        n = len(toks)
        for i, t in enumerate(toks):
            if t.kind != "id" or t.text not in EMITTERS or i + 1 >= n or toks[i + 1].text != "(" \
                    or toks[i + 1].kind != "punct":
                continue
            calls += 1
            depth = 0
            found = []
            j = i + 1
            while j < n:
                u = toks[j]
                if u.kind == "punct":
                    if u.text in "([{":
                        depth += 1
                    elif u.text in ")]}":
                        depth -= 1
                        if depth == 0:
                            break
                    elif u.text == "," and depth == 1 and found:
                        break
                    elif u.text == ";":
                        break
                elif u.kind == "str" and depth == 1:
                    found.append(u.text)
                j += 1
            if found:
                with_text += 1
                for text in found:
                    out.add((EMITTERS[t.text], text))
    return out, {"calls": calls, "calls_with_text": with_text}


_FUNC_DEF = re.compile(
    r"^(?!static\b|typedef\b|extern\b|struct\b|union\b|enum\b|return\b|else\b|if\b|for\b|while\b|switch\b|do\b)"
    r"[A-Za-z_][^;{}()=\n#]*?[\s*]([A-Za-z_]\w*)[ \t]*\([^;{}]*?\)[ \t\n]*\{", re.M)


def runtime_functions(src):
    """Functions defined at the start of a line in the C runtime (src/rt/**/*.c), not static: {file: [names]}."""
    out = {}
    paths = [p for p in src.paths("src/rt/") if p.endswith(".c")]
    texts = src.texts(paths)
    for p in paths:
        names = set(m.group(1) for m in _FUNC_DEF.finditer(cpplex.comment_free(texts[p])))
        out[p] = sorted(names)
    return out


def library_identifiers(src):
    """Identifiers (not starting with an underscore) in the library source: {"cxx": set, "c": set}."""
    out = {"cxx": set(), "c": set()}
    for path in src.paths("src/rt/"):
        part = "cxx" if path.startswith("src/rt/prelude/") else "c"
        s = out[part]
        for t in src.toks(path):
            if t.kind == "id" and t.text[0] != "_":
                s.add(t.text)
    return out


def train_programs(src):
    return [p[len("src/tools/train/"):] for p in src.up.paths(src.tag, "src/tools/train/")]


def plugins(src):
    """{plugin folder: [files]} of plugins/."""
    out = {}
    for p in src.up.paths(src.tag, "plugins/"):
        parts = p.split("/")
        if len(parts) >= 3:
            out.setdefault(parts[1], []).append("/".join(parts[2:]))
    return out


def totals(src):
    """Files, lines and bytes of the tag by subsystem."""
    tree = src.up.tree(src.tag)
    texts = src.up.read_many(src.tag, sorted(tree))
    by = {}
    for path in sorted(tree):
        row = by.setdefault(subsystem(path), {"files": 0, "lines": 0, "bytes": 0})
        row["files"] += 1
        row["lines"] += _line_count(texts[path])
        row["bytes"] += tree[path][1]
    rows = [dict(subsystem=name, **by[name]) for name in SUBSYSTEM_ORDER if name in by]
    return {"files": sum(r["files"] for r in rows), "lines": sum(r["lines"] for r in rows),
            "bytes": sum(r["bytes"] for r in rows), "by_subsystem": rows}


def _line_count(text):
    n = text.count("\n")
    return n + (1 if text and not text.endswith("\n") else 0)
