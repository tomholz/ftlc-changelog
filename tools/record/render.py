"""releases/<version>/record.md from one object of data/releases.json."""
import re

FOLD = 12  # lists longer than this are folded


def notes_file(v):
    """Upstream's notes for release v: one file for all releases up to 0.5.7, one file per release from 0.5.8 on."""
    return "docs/changes.md" if [int(x) for x in v.split(".")] <= [0, 5, 7] else "docs/changes/v%s.md" % v


def code(s):
    s = str(s)
    if "`" not in s:
        return "`" + s + "`"
    fence = "`" * (max(len(m) for m in re.findall(r"`+", s)) + 1)
    return fence + " " + s + " " + fence


def cell(s):
    return str(s).replace("|", "\\|").replace("\n", " ")


def table(headers, rows, right=()):
    out = ["| " + " | ".join(headers) + " |",
           "| " + " | ".join("---:" if i in right else "---" for i in range(len(headers))) + " |"]
    for row in rows:
        out.append("| " + " | ".join(cell(c) for c in row) + " |")
    return "\n".join(out) + "\n"


def block(lines, lang="text"):
    body = "\n".join(lines)
    runs = re.findall(r"`{3,}", body)
    fence = "`" * (max((len(r) for r in runs), default=2) + 1)
    return "%s%s\n%s\n%s\n" % (fence, lang, body, fence)


def details(summary, body):
    return "\n<details><summary>%s</summary>\n\n%s\n</details>\n\n" % (summary, body)


def listing(title, items, lang="text", always_fold=False):
    """A titled list: inline when short, folded when long. Empty lists give nothing."""
    items = list(items)
    if not items:
        return ""
    if len(items) <= FOLD and not always_fold and all(len(str(i)) <= 60 and "\n" not in str(i) for i in items):
        return "- %s (%d): %s\n" % (title, len(items), ", ".join(code(i) for i in items))
    return details("%s (%d)" % (title, len(items)), block([str(i) for i in items], lang))


def plus_minus(title, added, removed, lang="text"):
    """Added and removed entries under one title."""
    if not added and not removed:
        return ""
    return listing(title + ", added", added, lang) + listing(title + ", removed", removed, lang)


def diff_block(title, added, removed, fold=True):
    if not added and not removed:
        return ""
    lines = ["-" + line for line in removed] + ["+" + line for line in added]
    body = block(lines, "diff")
    summary = "%s (+%d, -%d lines)" % (title, len(added), len(removed))
    return details(summary, body) if fold and len(lines) > FOLD else "%s:\n\n%s" % (summary, body)


def duration(seconds):
    if seconds is None:
        return "n/a"
    sign = "-" if seconds < 0 else ""
    seconds = abs(seconds)
    d, rest = divmod(seconds, 86400)
    h, rest = divmod(rest, 3600)
    m, s = divmod(rest, 60)
    if d:
        return "%s%d d %d h %d min" % (sign, d, h, m)
    if h:
        return "%s%d h %d min" % (sign, h, m)
    return "%s%d min %d s" % (sign, m, s)


def yes_no(v):
    return "n/a" if v is None else ("yes" if v else "no")


def no_change(parts, what="No difference."):
    text = "".join(parts)
    return text if text.strip() else what + "\n"


SUBSYSTEM_PATHS = {
    "front-end": "src/front/", "optimizer": "src/ir/", "code-generators": "src/arch/, src/backend/",
    "object-formats": "src/os/", "driver": "src/driver/", "plugin-support": "src/plugin/", "support": "src/support/",
    "library-cxx": "src/rt/prelude/", "library-c-runtime": "src/rt/ (other)", "training-programs": "src/tools/train/",
    "build-tools": "src/tools/ (other)", "source-top": "src/ (files)", "plugins": "plugins/", "docs": "docs/",
    "github": ".github/", "top-level": "other files",
}


def page(r):
    v, prev = r["version"], r["previous"]
    first = prev is None
    rel = r["release"]
    out = []
    w = out.append
    w("# FTLC %s: scripted record\n" % v)
    if first:
        w("Facts that a script read from the source of tag `%s` of [FTLC](https://github.com/rysana-os/ftlc) and from "
          "the released x64-linux compiler. This is the first release, so there is nothing to compare with: the page "
          "gives its facts and totals.\n" % v)
    else:
        w("Facts that a script read from the source of tags `%s` and `%s` of [FTLC](https://github.com/rysana-os/ftlc) "
          "and from the two released x64-linux compilers: what differs, without interpretation.\n" % (prev, v))
    w("Each section names its source. The same facts as data are in [`data/releases.json`](../../data/releases.json); "
      "every field, how it is read and how far it can be trusted is described in "
      "[`data/record/README.md`](../../data/record/README.md). Lists marked *approximate* come from a pattern, "
      "not from a table. FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.\n")

    # ---- release
    w("## Release\n")
    w("Source: the tag in the upstream repository, GitHub's release list, `checksums.txt` and `src/version.h` of "
      "the tag, `ftlc --version` of the released compiler.\n")
    rows = [("Version", code(v)), ("Previous release", code(prev) if prev else "none"),
            ("Tag commit", code(rel["commit"])), ("Commit time (UTC)", rel["commit_time"]),
            ("Published on GitHub (UTC)", rel["published_at"] or "n/a"),
            ("Commit to publication", duration(rel["seconds_from_commit_to_publication"]))]
    if not first:
        rows.append(("Since the previous release's commit", duration(rel["seconds_since_previous_commit"])))
        rows.append(("Since the previous release's publication", duration(rel["seconds_since_previous_publication"])))
    rows.append(("Targets with a binary", ", ".join(code(t) for t in rel["targets_with_binaries"] or []) or "n/a"))
    w(table(("Fact", "Value"), rows))
    if rel["assets"]:
        w(table(("Release file", "Bytes", "SHA-256 (first 16 digits)"),
                [(code(a["name"]), a["size"], code((a["sha256"] or "")[:16])) for a in rel["assets"]], right=(1,)))
        if not first:
            w(no_change([listing("Release files added", rel.get("assets_added", [])),
                         listing("Release files removed", rel.get("assets_removed", []))],
                        "Same set of release files as the previous release."))
    c = r["consistency"]
    checks = [
        ("`src/version.h` has the tag's version", c["version_header_is_tag"]),
        ("First heading of `%s` is the tag's version" % notes_file(v), c["changes_first_heading_is_tag"]),
        ("Its date is the commit's date in UTC", c["changes_date_is_commit_date_utc"]),
        ("GitHub's release points at the tag's commit", c["github_target_is_tag_commit"]),
        ("Every line of `checksums.txt` equals the digest of the release file", c["checksums_txt_matches_assets"]),
    ]
    if "binary_version_line" in c:
        checks.append(("`ftlc --version` names the tag's version (%s)" % code(c["binary_version_line"]),
                       c["binary_version_line_names_tag"]))
        if "probed_binary_is_asset" in c:
            checks.append(("The compiler that was asked is the release file `ftlc-x64-linux`",
                           c["probed_binary_is_asset"]))
    w("\nCross-checks:\n")
    w(table(("Check", "Result"), [(a, yes_no(b)) for a, b in checks]))
    notes = []
    if c.get("changes_first_heading") and c["changes_date_is_commit_date_utc"] is False:
        notes.append("- `%s` dates the release %s; the commit's UTC date is %s.\n"
                     % (notes_file(v), c["changes_first_heading"]["date"], rel["commit_time"][:10]))
    if c.get("binaries_not_in_checksums_txt"):
        notes.append("- Release binaries without a line in `checksums.txt`: %s\n"
                     % ", ".join(code(n) for n in c["binaries_not_in_checksums_txt"]))
    if c.get("warning_names_only_in_table") or c.get("warning_names_only_in_help"):
        notes.append("- Warning names in the source table but not in `ftlc help warnings`: %s; in the help but not "
                     "in the table: %s.\n" % (", ".join(code(n) for n in c["warning_names_only_in_table"]) or "none",
                                              ", ".join(code(n) for n in c["warning_names_only_in_help"]) or "none"))
    if c.get("help_environment_names_not_read_in_source"):
        notes.append("- Environment variables named in the help that no `getenv` call of the source names: %s\n"
                     % ", ".join(code(n) for n in c["help_environment_names_not_read_in_source"]))
    if notes:
        w("\n" + "".join(notes))

    # ---- size
    w("\n## Size of the change\n" if not first else "\n## Size\n")
    t = r["totals"]
    totals_table = table(("Subsystem", "Paths", "Files", "Lines", "Bytes"),
                         [(s["subsystem"], SUBSYSTEM_PATHS[s["subsystem"]], s["files"], s["lines"], s["bytes"])
                          for s in t["by_subsystem"]] + [("**all**", "", t["files"], t["lines"], t["bytes"])],
                         right=(2, 3, 4))
    if first:
        w("Source: the files of tag `%s`.\n" % v)
        w(totals_table)
    else:
        s = r["size"]
        w("Source: `git diff --numstat -M %s %s` (renames detected by git at its default similarity).\n" % (prev, v))
        w("**%d files changed, %d lines added, %d lines removed.**\n"
          % (s["files_changed"], s["lines_added"], s["lines_removed"]))
        w(table(("Subsystem", "Paths", "Files changed", "Lines added", "Lines removed"),
                [(b["subsystem"], SUBSYSTEM_PATHS[b["subsystem"]], b["files_changed"], b["lines_added"],
                  b["lines_removed"]) for b in s["by_subsystem"]], right=(2, 3, 4)))
        w("\n")
        w(no_change([listing("Files added", s["files_added"]), listing("Files removed", s["files_removed"]),
                     listing("Files renamed", ["%s -> %s (%d%% similar)" % (x["from"], x["to"], x["similarity"])
                                               for x in s["files_renamed"]])],
                    "No file was added, removed or renamed."))
        w("\nLargest changes (lines added plus removed):\n")
        w(table(("File", "Added", "Removed"), [(code(f["path"]), f["lines_added"], f["lines_removed"])
                                                 for f in s["largest"]], right=(1, 2)))
        w("\n" + details("Size of tag %s by subsystem (%d files, %d lines)" % (v, t["files"], t["lines"]),
                         totals_table))

    # ---- command line
    cl = r["command_line"]
    w("\n## Command line\n")
    if "help" in cl:
        w("### Help text of the compiler\n")
        w("Source: `ftlc help all` and `ftlc --help` of the released x64-linux compilers.\n")
        if first:
            w("`ftlc help all` prints %d lines and names %d options and %d environment variables in its first "
              "column.\n" % (cl["help"]["lines"], cl["help_options"]["total"], cl["help_environment"]["total"]))
        else:
            h = cl["help"]
            w(no_change([
                diff_block("`ftlc help all`", h["lines_added"], h["lines_removed"]),
                diff_block("`ftlc --help`", h["short_help"]["lines_added"], h["short_help"]["lines_removed"]),
                plus_minus("Options named in the first column of the help", cl["help_options"]["added"],
                           cl["help_options"]["removed"]),
                plus_minus("Environment variables named in the help", cl["help_environment"]["added"],
                           cl["help_environment"]["removed"]),
            ], "The help text is the same (%d lines, %d options)." % (h["lines"], cl["help_options"]["total"])))
    if "option_probe" in cl:
        op = cl["option_probe"]
        w("\n### Options tried on the compiler\n")
        w("Source: `ftlc -fsyntax-only tiny.c <option>` for each of %d option spellings found in the driver source "
          "of any release (the list is `data/record/probes/candidate-options.txt`); the exit status and the first "
          "line of the error output. Exit status 0 is success, 2 a wrong command line. Options that need a value "
          "are tried without one.\n" % op["candidates"])
        w("By exit status: %s.\n" % ", ".join("%s: %d" % kv for kv in op["by_exit_status"].items()))
        if not first:
            parts = []
            if op["status_changed"]:
                parts.append(table(("Option", "Before", "After", "First line of the error output after"),
                                   [(code(x["option"]), x["before"]["exit_status"], x["after"]["exit_status"],
                                     code(x["after"]["stderr"]) if x["after"]["stderr"] else "")
                                    for x in op["status_changed"]]))
            if op["message_changed"]:
                parts.append("\n" + details(
                    "Same exit status, other first line of the error output (%d)" % len(op["message_changed"]),
                    block(["%s (exit status %d)\n-%s\n+%s" % (x["option"], x["exit_status"], x["before"], x["after"])
                           for x in op["message_changed"]], "diff")))
            w(no_change(parts, "Every option spelling has the same exit status and first line as before."))
    w("\n### Option tables in the source\n")
    w("Source: `src/driver/` of the tag. `accepted_f_options` is the driver's table of `-f` options that it takes "
      "and that change nothing. *Approximate:* the option-like literals are all string literals of "
      "`src/driver/*.cpp` (without `upgrade.cpp`) of the form `-x`, `--x`, `-x=` or `-x,`; some are not options of "
      "FTLC (parts of target names, for example).\n")
    fo, lit = cl["accepted_f_options"], cl["driver_option_literals"]
    if first:
        w("`accepted_f_options` has %s entries; the driver has %d option-like literals.\n"
          % (fo["total"] if fo else "n/a", lit["total"]))
    else:
        parts = []
        if fo:
            parts.append(plus_minus("`accepted_f_options` (%d entries)" % fo["total"], fo["added"], fo["removed"]))
            parts.append(listing("`accepted_f_options`: warning flag changed",
                                 ["%s: %s -> %s" % (x["name"], x["before"], x["after"]) for x in fo["warns_changed"]]))
        parts.append(plus_minus("Option-like literals in the driver (%d, approximate)" % lit["total"], lit["added"],
                                lit["removed"]))
        w(no_change(parts, "No difference: %s entries in `accepted_f_options`, %d option-like literals."
                    % (fo["total"] if fo else "n/a", lit["total"])))
    w("\n### Environment variables\n")
    w("*Approximate.* Source: `src/` of the tag. *Read*: the literal first argument of a call of a function whose name ends in "
      "`getenv`, with where the call is (compiler, library, tools). *Mentioned*: other string literals of the form "
      "`FTLC_NAME` or `FTLC_NAME=`.\n")
    er, em = cl["environment_read"], cl["environment_mentioned"]
    if first:
        w("%d names are read, %d more are mentioned.\n" % (er["total"], em["total"]))
    else:
        w(no_change([
            listing("Read, added", ["%s (%s)" % (x["name"], x["value"]) for x in er["added"]]),
            listing("Read, removed", ["%s (%s)" % (x["name"], x["value"]) for x in er["removed"]]),
            listing("Read from another place", ["%s: %s -> %s" % (x["name"], x["before"], x["after"])
                                                for x in er["changed"]]),
            plus_minus("Mentioned", em["added"], em["removed"]),
        ], "No difference: %d names read, %d more mentioned." % (er["total"], em["total"])))

    # ---- diagnostics
    dg = r["diagnostics"]
    w("\n## Diagnostics\n")
    w("### Warning names\n")
    w("Source: the `FTL_WARNINGS` table of `src/support/diag.h` (identifier, `-W` name, groups).\n")
    wn = dg["warnings"]
    if wn is None:
        w("The table was not found in this tag.\n")
    elif first:
        w("%d entries, %d different `-W` names.\n" % (wn["table_entries"], wn["total"]))
    else:
        w(no_change([
            plus_minus("`-W` names", wn["added"], wn["removed"]),
            listing("Table entries added (identifiers)", wn["ids_added"]),
            listing("Table entries removed (identifiers)", wn["ids_removed"]),
            listing("Groups changed", ["%s (%s): %s -> %s" % (x["name"], x["id"], " | ".join(x["before"]) or "0",
                                                              " | ".join(x["after"]) or "0")
                                       for x in wn["group_changes"]], always_fold=False),
        ], "No difference: %d entries, %d different `-W` names." % (wn["table_entries"], wn["total"])))
    w("\n### Message texts\n")
    ms = dg["messages"]
    w("*Approximate.* Source: string literals in the format argument of calls of the diagnostic functions "
      "(`fatal`, `error`, `warning`, `diag_help`, `diag_note` and the others listed in `data/record/README.md`) in "
      "the compiler's source, as written (`{}` and `%s` are places for values). Texts built at run time are not "
      "seen. A reworded text shows as one removed and one added.\n")
    w("%d different texts (%s) from %d calls, %d of them with a literal text.\n"
      % (ms["total"], ", ".join("%s: %d" % kv for kv in ms["by_class"].items()), ms["calls"], ms["calls_with_text"]))
    if not first:
        w(no_change([
            listing("Texts added", ["%s: %s" % (m["class"], m["text"]) for m in ms["added"]], always_fold=True),
            listing("Texts removed", ["%s: %s" % (m["class"], m["text"]) for m in ms["removed"]], always_fold=True),
            listing("Same text, other class", ["%s -> %s: %s" % (m["before"], m["after"], m["text"])
                                               for m in ms["reclassified"]], always_fold=True),
        ], "No text was added or removed."))

    # ---- library
    lib = r["library"]
    w("\n## Library\n")
    if "header_probe" in lib:
        hp = lib["header_probe"]
        w("### Headers the compiler accepts\n")
        w("Source: the released x64-linux compilers. For each of %d header names found in the source of any release "
          "(`data/record/probes/candidate-headers.txt`): whether `ftlc -E -P` of a file with only `#include <name>` "
          "exits with status 0, as C and as C++ (`-x c++`), and whether `__has_include(<name>)` is true.\n"
          % hp["candidates"])
        w(table(("", "C", "C++"),
                [("`#include <name>` accepted", hp["include_c"]["total"], hp["include_cxx"]["total"]),
                 ("`__has_include(<name>)` true", hp["has_include_c"]["total"], hp["has_include_cxx"]["total"])],
                right=(1, 2)))
        labels = (("include_c", "`#include` as C"), ("include_cxx", "`#include` as C++"),
                  ("has_include_c", "`__has_include` as C"), ("has_include_cxx", "`__has_include` as C++"))
        w("\nControls: %d made-up names (`zz-no-such-header.h` in each folder of the list, and "
          "`zz_no_such_header`) are asked too. Where a control is accepted, the compiler accepts any name in that "
          "folder, and the answer for a real name there says nothing about the header's content.\n" % hp["controls"])
        w(no_change([listing(label + ": controls accepted", hp[k]["controls_accepted"]) for k, label in labels],
                    "No control is accepted."))
        if not first:
            w("\n")
            w(no_change([listing(label + ": newly accepted", hp[k]["gained"])
                         + listing(label + ": no longer accepted", hp[k]["lost"])
                         + listing(label + ": controls newly accepted", hp[k]["controls_gained"])
                         + listing(label + ": controls no longer accepted", hp[k]["controls_lost"])
                         for k, label in labels], "Same answers as the previous release for every name."))
    w("\n### Header tables in the source\n")
    w("Source: `known_system_header` and `cxx_standard_header` in `src/front/preprocess.cpp`, and the names on the "
      "`//@section` lines of `src/rt/prelude/` (the headers a part of the C++ library text belongs to). The tables "
      "cover every target, not only x64-linux.\n")
    rows = []
    parts = []
    for key, label in (("known_system_header", "`known_system_header`"),
                       ("cxx_standard_header", "`cxx_standard_header`")):
        d = lib["header_tables"].get(key)
        rows.append((label, d["total"] if d else "not found"))
        if d and not first and "added" in d:
            parts.append(plus_minus(label, d["added"], d["removed"]))
    ps = lib["prelude_section_names"]
    rows.append(("`//@section` names", ps["total"]))
    if not first:
        parts.append(plus_minus("`//@section` names", ps["added"], ps["removed"]))
    w(table(("Table", "Names"), rows, right=(1,)))
    if not first:
        w("\n" + no_change(parts, "No name was added or removed."))
    w("\n### Functions of the C runtime\n")
    rf = lib["runtime_functions"]
    w("*Approximate.* Source: `src/rt/**/*.c` of the tag: names of non-static functions whose definition starts at "
      "the beginning of a line. A file is for one target or for all (`src/rt/os/linux.c`, `src/rt/runtime/`), so a "
      "name can be new for one target only. Names with a leading underscore are counted, not listed.\n")
    w("%d definitions, %d of them without a leading underscore.\n" % (rf["total"], rf["total_without_underscore"]))
    if not first:
        if rf["files"]:
            rows = []
            for f in rf["files"]:
                rows.append((code(f["file"]), ", ".join(code(n) for n in f["added"]) or "",
                             ", ".join(code(n) for n in f["removed"]) or "",
                             "+%d, -%d" % (f["underscore_added"], f["underscore_removed"])))
            w(table(("File", "Added", "Removed", "With underscore"), rows))
        else:
            w("No definition was added or removed.\n")
    w("\n### Identifiers of the library source\n")
    ids = lib["identifiers"]
    w("*Approximate, and more than the names declared.* Source: every identifier without a leading underscore in "
      "`src/rt/prelude/` (C++ library) and the rest of `src/rt/` (C library and runtime)%s. Parameter and local "
      "names are among them; a name the library already used elsewhere does not show as new.\n"
      % ("" if first else ": which occur in this tag and not in the previous one, and the reverse"))
    w(table(("Part", "Identifiers") + (() if first else ("New", "Gone")),
            [(label, ids[k]["total"]) + (() if first else (len(ids[k]["added"]), len(ids[k]["removed"])))
             for k, label in (("cxx", "C++ library (`src/rt/prelude/`)"), ("c", "C library and runtime"))],
            right=(1, 2, 3)))
    if not first:
        w("\n" + "".join([
            listing("C++ library: new identifiers", ids["cxx"]["added"]),
            listing("C++ library: identifiers gone", ids["cxx"]["removed"]),
            listing("C library and runtime: new identifiers", ids["c"]["added"]),
            listing("C library and runtime: identifiers gone", ids["c"]["removed"])]))

    # ---- language
    lang = r["language"]
    w("\n## Language and targets\n")
    if "predefined_macros" in lang:
        w("### Predefined macros\n")
        w("Source: `ftlc -E -dM` of an empty `.c` and an empty `.cpp` file with the released x64-linux compilers "
          "(default options, so `gnu23` and `gnu++23`).\n")
        pm = lang["predefined_macros"]
        w(table(("Language", "Macros") + (() if first else ("Added", "Removed", "Value changed")),
                [(label, pm[k]["total"]) + (() if first else (len(pm[k]["added"]), len(pm[k]["removed"]),
                                                              len(pm[k]["changed"])))
                 for k, label in (("c", "C"), ("cxx", "C++"))], right=(1, 2, 3, 4)))
        if not first:
            parts = []
            for k, label in (("c", "C"), ("cxx", "C++")):
                parts.append(listing("%s: macros added" % label,
                                     ["%s %s" % (m["name"], m["value"]) for m in pm[k]["added"]]))
                parts.append(listing("%s: macros removed" % label,
                                     ["%s %s" % (m["name"], m["value"]) for m in pm[k]["removed"]]))
                parts.append(listing("%s: value changed" % label,
                                     ["%s: %s -> %s" % (m["name"], m["before"], m["after"]) for m in pm[k]["changed"]]))
            w("\n" + no_change(parts, "No difference."))
    w("\n### Feature-test macro table in the source\n")
    fm = lang["feature_macro_table"]
    w("Source: the `cxx_feature_macros` table of `src/front/predef.cpp` (name and value as written).\n")
    if fm is None:
        w("The table was not found in this tag.\n")
    elif first:
        w("%d entries.\n" % fm["total"])
    else:
        w(no_change([
            listing("Entries added", ["%s %s" % (m["name"], m["value"]) for m in fm["added"]]),
            listing("Entries removed", ["%s %s" % (m["name"], m["value"]) for m in fm["removed"]]),
            listing("Value changed", ["%s: %s -> %s" % (m["name"], m["before"], m["after"]) for m in fm["changed"]]),
        ], "No difference: %d entries." % fm["total"]))
    w("\n### Features the source lists as unsupported\n")
    un = lang["unsupported_features"]
    w("Source: the entries of `namespace Unsupported` in `src/front/unsupported.h` (the texts of the compiler's "
      "\"FTLC does not support ...\" errors).\n")
    if un is None:
        w("The table was not found in this tag.\n")
    elif first:
        w("%d entries.\n" % un["total"])
    else:
        w(no_change([
            listing("Entries added", ["%s: %s" % (u["id"], u["feature"]) for u in un["added"]]),
            listing("Entries removed", ["%s: %s" % (u["id"], u["feature"]) for u in un["removed"]]),
            listing("Entries reworded", ["%s: %s -> %s" % (u["id"], u["before"]["feature"], u["after"]["feature"])
                                         for u in un["changed"]], always_fold=True),
        ], "No difference: %d entries." % un["total"]))

    # ---- docs
    docs = r["docs"]
    w("\n## Documentation\n")
    w("### Upstream's notes for this release\n")
    cs = docs["changes_section"]
    if cs is None:
        w("`%s` of tag `%s` has no section for %s.\n" % (notes_file(v), v, v))
    else:
        w("Quoted in full from `%s` of tag `%s` ([upstream file](https://github.com/rysana-os/ftlc/blob/"
          "%s/%s), MIT licence, Copyright (c) 2026 Rysana, Inc.). In this page's Markdown `#` before a "
          "number is written `\\#`, so that issue numbers do not link to this repository; the text is otherwise "
          "unchanged.\n" % (notes_file(v), v, v, notes_file(v)))
        w("> **%s**\n>\n" % cs["heading"].lstrip("# ") + "\n".join(
            ("> " + re.sub(r"#(?=\d)", r"\\#", line)).rstrip() for line in cs["text"].split("\n")) + "\n")
        refs = cs["issue_references"]
        if refs:
            w("\n" + listing("Issue numbers in the section (`#n`)", refs))
        else:
            w("\nThe section names no issue number.\n")
    if first:
        w("\n### Documentation files\n")
        w("Source: the files of tag `%s`.\n" % v)
        w(listing("Files", docs["files"]))
    else:
        if docs["earlier_sections_changed"] or docs["earlier_sections_removed"]:
            w("\n" + listing("Sections of earlier releases whose text differs from tag `%s`" % prev,
                             docs["earlier_sections_changed"])
              + listing("Sections of earlier releases removed", docs["earlier_sections_removed"]))
        else:
            w("\nThe sections of earlier releases are the same as in tag `%s`.\n" % prev)
        w("\n### Documentation files\n")
        w("Source: `git diff -U0 %s %s -- docs/ readme.md`, per file.\n" % (prev, v))
        if docs["files_changed"]:
            w(table(("File", "Status", "Lines added", "Lines removed"),
                    [(code(f["path"]), f["status"], f["added"], f["removed"]) for f in docs["files_changed"]],
                    right=(2, 3)))
            w("\n")
            for f in docs["files_changed"]:
                w(diff_block(code(f["path"]), f["lines_added"], f["lines_removed"]))
        else:
            w("No documentation file differs.\n")

    # ---- training programs and plugins
    tp, pl = r["training_programs"], r["plugins"]
    w("\n## Training programs and plugins\n")
    w("Source: the files of `src/tools/train/` and `plugins/` of the tag%s.\n"
      % ("; `ftlc --plugins` of the released compiler" if "built_in" in pl else ""))
    if first:
        w("%d training programs; %d plugin files in %d folders (%s).\n"
          % (tp["total"], pl["total"], len(pl["folders"]), ", ".join(code(f) for f in pl["folders"])))
    else:
        w(no_change([
            listing("Training programs added", tp["added"]), listing("Training programs removed", tp["removed"]),
            listing("Training programs changed", tp["changed"]),
        ], "Training programs: no difference (%d files)." % tp["total"]))
        w(no_change([
            listing("Plugin folders added", pl["folders_added"]),
            listing("Plugin folders removed", pl["folders_removed"]),
            listing("Plugin files added", pl["added"]), listing("Plugin files removed", pl["removed"]),
            listing("Plugin files changed", pl["changed"]),
        ], "Plugins: no difference (%d files in %d folders)." % (pl["total"], len(pl["folders"]))))
    if "built_in" in pl:
        if pl["built_in"]:
            w(listing("`ftlc --plugins` prints", pl["built_in"], always_fold=True))
        else:
            w("`ftlc --plugins` of the released x64-linux compiler prints nothing.\n")

    # ---- .github
    gf = r["github_folder"]
    w("\n## Release workflow and `.github`\n")
    if first:
        w("Source: the files of tag `%s`.\n" % v)
        w(listing("Files", gf["files"]))
    else:
        w("Source: `git diff -U0 %s %s -- .github/`, per file.\n" % (prev, v))
        if gf["files_changed"]:
            w(table(("File", "Status", "Lines added", "Lines removed"),
                    [(code(f["path"]), f["status"], f["added"], f["removed"]) for f in gf["files_changed"]],
                    right=(2, 3)))
            w("\n")
            for f in gf["files_changed"]:
                w(diff_block(code(f["path"]), f["lines_added"], f["lines_removed"]))
        else:
            w("No file under `.github/` differs.\n")
    text = "\n".join(p.strip("\n") + "\n" for p in out if p.strip())
    return re.sub(r"\n{3,}", "\n\n", text)
