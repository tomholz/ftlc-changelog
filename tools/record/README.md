# tools/record: the scripted record

These scripts produce `data/releases.json`, `data/record/snapshots/`, and `releases/<version>/record.md`:
for every FTLC release, the facts a script can read from the source of two tags and from the released
compilers, without interpretation. What every field means and how far it can be trusted is in
[`data/record/README.md`](../../data/record/README.md).

Needs: Python 3 (standard library only) and git.

## Rebuild the record

```sh
git clone https://github.com/rysana-os/ftlc ftlc-upstream        # all tags come with it
python3 tools/record/record.py --upstream ftlc-upstream all      # or one version: ... 0.5.3
```

This reads the clone, `data/record/github-releases.json` and `data/record/probes/`, and writes the
record. It runs no compiler and uses no network. The same inputs give the same bytes; `git diff` after a
run shows what changed. (`FTLC_UPSTREAM` can replace `--upstream`.)

## Refresh the inputs (for a new release)

1. `git -C ftlc-upstream fetch --tags`
2. `python3 tools/record/fetch_releases.py` (one read-only request to GitHub's API; `--gh gh` sends it
   through the GitHub CLI instead). Writes `data/record/github-releases.json`.
3. Put the release's x64-linux compiler at `<bin>/<version>/ftlc`, executable, and compare its SHA-256 with
   `checksums.txt` of the tag.
4. `python3 tools/record/probe.py candidates --upstream ftlc-upstream` rebuilds the lists of header names
   and options to ask about. They come from the source of every tag, so a new tag can add names; then
   every version is asked again.
5. `python3 tools/record/probe.py run --bin <bin> --work <work> all` asks each compiler (about a minute
   for 15 releases). `<work>` is a folder for the probe files; `<work>/<version>` is emptied and rewritten.
6. `python3 tools/record/record.py --upstream ftlc-upstream all`

The probes run a downloaded program. `probe.py run --runner <program>` (or `FTLC_RECORD_RUNNER`) runs each
version's probe script as `<program> <case folder> sh probe.sh <ftlc>`, so a sandbox of your choice can
confine it to that folder; without `--runner` it runs directly. Every probe is cheap: the help, the
predefined macros of an empty file, one `#include` or one option on a one-line file.

## Files

| File | Role |
| --- | --- |
| `record.py` | Entry point: snapshots of two tags, their difference, the JSON and the pages. |
| `extract.py` | What is read from one tag: tables, patterns, the subsystem mapping. |
| `cpplex.py` | A small C and C++ tokenizer (comments, string literals). |
| `gitsrc.py` | Read-only access to the clone. |
| `probes.py` | Parsers of the stored compiler answers. |
| `render.py` | The Markdown page of a release. |
| `probe.py` | Asks the released compilers; writes `data/record/probes/`. |
| `fetch_releases.py` | Stores GitHub's release list. |
| `checks/compare_with_git.sh` | Compares one release's record with `git`, `grep` and `diff` only. |
| `checks/compare_messages.py` | Compares the message texts of one release with `git grep -F`. |

## Check the record

```sh
tools/record/checks/compare_with_git.sh ftlc-upstream . 0.5.2 0.5.3
python3 tools/record/checks/compare_messages.py ftlc-upstream . 0.5.2 0.5.3
```

Each prints what git says next to what the record says, for one pair of neighbouring releases. They share
no code with the scripts above.
