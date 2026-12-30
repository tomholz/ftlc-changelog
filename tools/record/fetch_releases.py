#!/usr/bin/env python3
"""Store the public facts of FTLC's GitHub releases in data/record/github-releases.json.

    fetch_releases.py [--gh <program>]

One read-only request (GET repos/rysana-os/ftlc/releases). With --gh the request goes through that
GitHub CLI program (`<program> api ...`); without it, through api.github.com without credentials.
Only fields that do not change after publication are kept (no download counts).
"""
import argparse
import json
import os
import subprocess
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(os.path.dirname(os.path.dirname(HERE)), "data", "record", "github-releases.json")
API = "repos/rysana-os/ftlc/releases?per_page=100"


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--gh", default=None)
    args = p.parse_args()
    if args.gh:
        raw = subprocess.run([args.gh, "api", API], check=True, stdout=subprocess.PIPE).stdout
    else:
        req = urllib.request.Request("https://api.github.com/" + API,
                                     headers={"Accept": "application/vnd.github+json", "User-Agent": "ftlc-record"})
        with urllib.request.urlopen(req) as r:
            raw = r.read()
    releases = []
    for r in json.loads(raw):
        if r.get("draft"):
            continue
        releases.append({
            "tag": r["tag_name"],
            "name": r["name"],
            "prerelease": r["prerelease"],
            "target_commitish": r["target_commitish"],
            "created_at": r["created_at"],
            "published_at": r["published_at"],
            "body": r["body"] or "",
            "assets": sorted(({"name": a["name"], "size": a["size"],
                               "sha256": (a.get("digest") or "").removeprefix("sha256:") or None}
                              for a in r["assets"]), key=lambda a: a["name"]),
        })
    releases.sort(key=lambda r: tuple(int(x) if x.isdigit() else 0 for x in r["tag"].split(".")))
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        json.dump({"source": "https://api.github.com/" + API, "releases": releases}, f, indent=1, ensure_ascii=False)
        f.write("\n")
    print("%d releases" % len(releases))


if __name__ == "__main__":
    main()
