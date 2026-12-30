#!/usr/bin/env python3
"""render.py --repo <this repository> [<release> ...]

Writes releases/<release>/README.md (the page of a release) from files of this repository only:
  releases/<release>/changes.json   the editor's list of changes (absent for a release whose source
                                    difference has not been read)
  readings/<release>/               the readers' entries, for the tests behind a change
  data/issues.jsonl, reviews.json   the issue-by-release table and its hand checks
  data/releases.json                release facts and upstream's own notes
and CHANGELOG.md over all releases. The same input gives the same output."""
import argparse, collections, glob, json, os, re

UP = "https://github.com/rysana-os/ftlc"
KINDS = [("stricter", "Programs that compiled before and are now rejected or warned about"),
         ("behaviour", "Behaviour that changes"), ("removed", "Removed"), ("new", "New"), ("fix", "Fixes"),
         ("looser", "Now accepted or no longer warned about"), ("speed", "Speed and memory"),
         ("unknown", "Changes whose effect could not be told"), ("internal", "Internal")]
EFFECT = {"wrong-code": "built programs behaved differently", "compile-accepts": "valid programs were rejected", "compile-rejects": "programs are now rejected",
          "crash": "the compiler stopped abnormally", "missing-name": "library and header names", "diagnostic": "messages and warnings",
          "speed": "speed", "memory": "memory", "output-format": "output format", "none-visible": "no visible effect", "unknown": "effect not known"}

def issue(n): return "[#%d](%s/issues/%d)" % (n, UP, n)
def txt(s):
    """Free text of an editor or reviewer: a bare #N means upstream's issue, so link it there (GitHub would
    otherwise link it to an issue of this repository)."""
    return re.sub(r"(?<![\w/\[&])#(\d+)\b", lambda m: issue(int(m.group(1))), (s or "").strip())
def vkey(v): return [int(x) for x in v.split(".")]

def shown(n, issues, rel):
    """Is the link of issue n to release rel backed by a run or by upstream: its example changes at rel, or the
    maintainer or upstream's notes name rel for it. Otherwise the link rests on the issue's text alone."""
    x = issues.get(n, {}); m = x.get("maintainer") or {}
    return rel in (x.get("outcome_changes_at") or []) or m.get("fixed_in") == rel or rel in (m.get("partly_fixed_in") or []) or rel in (m.get("named_in_changes_md") or [])

def basis(c, entries, issues, rel):
    """How a change is known: by a reader's test, by an issue's example, by upstream's statement, or read."""
    b = []
    if any(entries.get(e, {}).get("confidence") == "tested" for e in c.get("entries", [])): b.append("reader's test")
    ex = [i["issue"] for i in c.get("issues", []) if i.get("link") == "certain" and rel in (issues.get(i["issue"], {}).get("outcome_changes_at") or [])]
    if ex: b.append("issue example")
    st = bool(c.get("upstream")) or bool(c.get("docs")) or any((issues.get(i["issue"], {}).get("maintainer") or {}).get("fixed_in") == rel or rel in ((issues.get(i["issue"], {}).get("maintainer") or {}).get("named_in_changes_md") or []) for i in c.get("issues", []))
    return b, st

def page(repo, rel, R, issues, reviews, vers):
    r = R[rel]; prev = r.get("previous"); d = os.path.join(repo, "releases", rel); L = None
    p = os.path.join(d, "changes.json")
    if os.path.exists(p): L = json.load(open(p))
    entries = {}
    for f in sorted(glob.glob(os.path.join(repo, "readings", rel, "slice-*.entries.json"))):
        for x in json.load(open(f))["entries"]: entries[x["id"]] = x
    date = r["release"]["commit_time"][:10]; o = ["# FTLC %s" % rel, ""]
    o += ["Released %s%s. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below." % (date, ", after %s" % prev if prev else ""), ""]
    became = sorted(n for n, x in issues.items() if (x.get("timeline") or {}).get("as_expected_from") == rel and rel != vers[0])
    began_all = sorted(n for n, x in issues.items() if rel in ((x.get("timeline") or {}).get("as_expected_then_differs_at") or []))
    began = [n for n in began_all if (reviews.get(str(n)) or {}).get("finding") in ("timeline-right", "timeline-right-with-remark")]
    stat = {"changes": 0, "tested": 0, "stated": 0, "read_only": 0, "became": len(became), "began": len(began), "read": L is not None, "kinds": collections.Counter()}
    if L is None and not prev:
        stat["read"] = None
        o += ["This is the first release, so there is no earlier one to compare it with. The [scripted record](record.md) describes what it contains.", ""]
    elif L is None:
        o += ["> **The source difference of this release has not been read.** This page has the scripted record, the issue",
              "> examples that changed at this release, and upstream's notes. It does not list changes that nobody reported.", ""]
    else:
        rows = []
        for c in L["changes"]:
            b, st = basis(c, entries, issues, rel); rows.append((c, b, st)); stat["changes"] += 1; stat["kinds"][c["kind"]] += 1
            stat["tested"] += bool(b); stat["stated"] += st; stat["read_only"] += (not b)
        o += ["## At a glance", "", "| | |", "|---|---:|", "| Changes found in the source difference | %d |" % stat["changes"],
              "| of these, shown by a test on the released compilers | %d |" % stat["tested"],
              "| read from the source only | %d |" % stat["read_only"],
              "| also stated by upstream (notes or a closing comment) | %d |" % stat["stated"],
              "| Issue examples that behave as expected from this release on | %d |" % len(became),
              "| Issue examples that worked before and differ from this release on | %d |" % len(began), ""]
        o += ["Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two",
              "released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.",
              "An issue marked † is linked by its text alone, and \"(probable)\" marks a link that rests on topic and release, not on a concrete match.",
              "How this is made, and how far it can be trusted: [methods](../../METHODS.md).", ""]
        if L.get("remarks"): o += [txt(L["remarks"]), ""]
        textonly = set()
        for kind, title in KINDS:
            sel = [x for x in rows if x[0]["kind"] == kind]
            if not sel: continue
            o += ["## %s (%d)" % (title, len(sel)), ""]
            fold = kind in ("internal",) or len(sel) > 60
            groups = collections.OrderedDict()
            for x in sorted(sel, key=lambda x: (x[0]["area"], x[0]["id"])): groups.setdefault(x[0]["area"], []).append(x)
            for area, xs in groups.items():
                o += ["<details><summary><b>%s</b> (%d)</summary>" % (area, len(xs)), ""] if fold else ["**%s**" % area, ""]
                for c, b, st in xs:
                    tag = "**tested**" if b else "*read*"
                    if st: tag += ", **upstream**"
                    iss = ", ".join(issue(i["issue"]) + ("" if shown(i["issue"], issues, rel) else "†") + ("" if i.get("link") == "certain" else " (probable)") for i in c.get("issues", []))
                    textonly.update((i["issue"], c["id"].split("-")[-1]) for i in c.get("issues", []) if not shown(i["issue"], issues, rel))
                    line = "- %s (%s%s) `%s`" % (txt(c["summary"]), tag, "; " + iss if iss else "", c["id"].split("-")[-1])
                    o.append(line)
                    if c.get("note"): o.append("  - Note: %s" % txt(c["note"]))
                o += ["", "</details>", ""] if fold else [""]
    if L is not None and textonly:
        o += ["## Issues linked by their text alone (%d)" % len({n for n, _ in textonly}), "",
              "† These issues are linked to a change because their text names the construct and the function that the change touches.",
              "No run made for this record shows that the change settles the report, and upstream does not name the release for them.",
              "Open at the time of the snapshot: %s." % (", ".join("%s (`%s`)" % (issue(n), c) for n, c in sorted(textonly) if issues.get(n, {}).get("state") == "open") or "none"), ""]
        closed = [(n, c) for n, c in sorted(textonly) if issues.get(n, {}).get("state") != "open"]
        if closed: o += ["Closed: %s." % ", ".join("%s (`%s`)" % (issue(n), c) for n, c in closed), ""]
    o += ["## Issue examples that changed at this release", "",
          "From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.",
          "A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.", ""]
    if became:
        linked = set()
        if L:
            for c in L["changes"]: linked |= {i["issue"] for i in c.get("issues", [])}
        o += ["**Behave as expected from %s on (%d):** %s" % (rel, len(became), ", ".join(issue(n) + ("" if (n in linked or L is None) else "\\*") for n in became)), ""]
        if L and any(n not in linked for n in became): o += ["\\* no change above could be connected with it.", ""]
    else: o += ["No issue example behaves as expected from this release on.", ""]
    if began:
        o += ["**Worked before and differ from %s on (%d), each read by hand:**" % (rel, len(began)), ""]
        for n in began:
            t = issues[n]["timeline"]; later = t.get("as_expected_from")
            again = (" As expected again from %s." % later) if later and vkey(later) > vkey(rel) else " Still differs on %s." % vers[-1]
            at = sorted(c["id"].split("-")[-1] for c in (L["changes"] if L else []) if any(i["issue"] == n for i in c.get("issues", [])))
            o.append("- %s.%s %s%s" % (issue(n), again, txt(reviews[str(n)].get("note")), " Change: %s." % ", ".join("`%s`" % x for x in at) if at else ""))
        o.append("")
    mech = [n for n in began_all if n not in began]
    if mech: o += ["Not counted: %s, where the table shows a change that the hand check found to be something else (see `data/reviews.json`)." % ", ".join(issue(n) for n in mech), ""]
    if L and L.get("issues_without_change"):
        o += ["<details><summary>Issues connected with this release that no change above could be linked to (%d)</summary>" % len(L["issues_without_change"]), ""]
        for x in L["issues_without_change"]: o.append("- %s: %s" % (issue(x["issue"]), txt(x.get("why"))))
        o += ["", "</details>", ""]
    o += ["## More", "", "- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.",
          "- Upstream: [release](%s/releases/tag/%s), [source at the tag](%s/tree/%s)%s." % (UP, rel, UP, rel, ", [difference to %s](%s/compare/%s...%s)" % (prev, UP, prev, rel) if prev else "")]
    if L: o.append("- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/%s/`](../../readings/%s/) (the readers' entries and tests)." % (rel, rel))
    os.makedirs(d, exist_ok=True); open(os.path.join(d, "README.md"), "w").write("\n".join(o) + "\n")
    return date, stat

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--repo", required=True); ap.add_argument("releases", nargs="*")
    a = ap.parse_args(); R = {x["version"]: x for x in json.load(open(os.path.join(a.repo, "data", "releases.json")))["releases"]}
    vers = sorted(R, key=vkey); issues = {}
    for l in open(os.path.join(a.repo, "data", "issues.jsonl")):
        x = json.loads(l); issues[x["number"]] = x
    reviews = json.load(open(os.path.join(a.repo, "data", "reviews.json")))
    S = {v: page(a.repo, v, R, issues, reviews, vers) for v in vers if not a.releases or v in a.releases}
    if a.releases: return
    o = ["# Changelog", "", "An unofficial record of what changes between releases of [FTLC](%s), newest first. Each release has a page" % UP,
         "with every change and how it is known. [How this is made](METHODS.md).", "",
         "| Release | Date | Changes found | Tested | Stated by upstream | Issue examples as expected from here | Began to differ here |", "|---|---|---:|---:|---:|---:|---:|"]
    for v in reversed(vers):
        date, s = S[v]
        o.append("| [%s](releases/%s/README.md) | %s | %s | %s | %s | %d | %d |" % (v, v, date, s["changes"] if s["read"] else ("first release" if s["read"] is None else "not read"), s["tested"] if s["read"] else "", s["stated"] if s["read"] else "", s["became"], s["began"]))
    o += ["", "\"Not read\": the source difference of that release has not been read; its page has the issue examples and the scripted record only.", ""]
    open(os.path.join(a.repo, "CHANGELOG.md"), "w").write("\n".join(o) + "\n")

if __name__ == "__main__": main()
