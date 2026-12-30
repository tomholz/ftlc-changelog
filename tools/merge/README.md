# tools/merge: from the three sources to the release pages

| Script | What it does |
|---|---|
| `digest.py` | Puts the three sources of one release side by side for the editor: the readers' entries (`entries.tsv`), the issues connected with the release (`issues.tsv`), upstream's notes and docs changes (`upstream.md`). With `--areas` it makes the digest of a part of a large release. |
| `EDITOR.md` | The instructions given to the editor, an AI agent, who writes `links.json` from a digest. |
| `linkcheck.py` | Checks an editor's `links.json`: every entry in exactly one change, every issue of the digest linked or listed, only known kinds, effects and areas, every change resting on something. |
| `combine.py` | Joins the `links.json` files of the parts of a large release into one. |
| `render.py` | Writes `releases/<release>/README.md` for every release and `CHANGELOG.md`, from `releases/<release>/changes.json` (the editor's `links.json`), `readings/`, `data/issues.jsonl`, `data/reviews.json` and `data/releases.json`. |

```sh
python3 tools/merge/digest.py --repo . --upstream <clone of rysana-os/ftlc> --snapshot <issues with comments> \
        --out <work folder>/0.5.3 0.5.2 0.5.3
# the editor writes <work folder>/0.5.3/links.json
python3 tools/merge/linkcheck.py --repo . <work folder>/0.5.3 <work folder>/0.5.3/links.json
cp <work folder>/0.5.3/links.json releases/0.5.3/changes.json
python3 tools/merge/render.py --repo .
```

`--snapshot` takes the issue snapshot with the maintainer's comments, as `tools/issues/fetch.py` writes it. The
comments are shown to the editor and are not stored in this repository.

## Before a push

`prepublish.py --repo . --snapshot <issues.jsonl of the work folder>` makes two checks on what would be
published. It fails when a tracked file or a commit holds a detail of the local machine (its name, a path under
`/home`, an e-mail address that is not a no-reply one). And it prints every run of nine or more words that the
editors' text shares with an issue body or a comment not written by the maintainer, for a person to judge:
compiler messages and lists of names are expected there, copied sentences are not.
