# ftlc-changelog

An unofficial, evidence-based record of what changes between releases of the
[FTLC](https://github.com/rysana-os/ftlc) C and C++ compiler.

**Status, 2026-12-31.** It covers the 17 releases from 0.4.22 to 0.5.9 on x86-64 Linux; the source difference
of every release after the first has been read, except the new folder `ts/` of 0.5.9 (a TypeScript compiler). How far each kind of statement can be
trusted is measured and described in [METHODS.md](METHODS.md).

This project is not affiliated with Rysana, Inc. FTLC is their work and their trademark; upstream's own notes
are in [`docs/changes/`](https://github.com/rysana-os/ftlc/tree/master/docs/changes) of the FTLC source.
The aim here is to add to those notes, for users and for the maintainers: which reported examples behave
differently from one release to the next, measured on the released binaries, and what the source differences
between releases show.

## Start here

- **[CHANGELOG.md](CHANGELOG.md)**: all releases in one table, newest first.
- **`releases/<version>/README.md`**: the page of a release. Every change says how it is known: **tested** on
  the released binaries, stated by **upstream**, or *read* from the source difference.
- **[METHODS.md](METHODS.md)**: how the record is made, what was measured about its reliability, and its limits.
  Please read it before quoting a number from here.

## What a release page can answer

- I am moving from release A to B: what may stop compiling, and what behaves differently?
- At which release did the example of issue #N start to behave as expected, and did it stop again later?
- What does a release change that upstream's notes do not name?

## What is in the repository

| Path | Content |
|---|---|
| `releases/<v>/README.md` | the page of a release, generated |
| `releases/<v>/changes.json` | the changes of a release with the reader entries, issues and upstream statements each rests on |
| `releases/<v>/record.md` | the scripted record: files, size of the change, options, warnings, headers, upstream's notes |
| `data/issues.jsonl` | every public issue with a runnable example against every release ([description](data/README.md)) |
| `readings/<v>/` | the readers' entries on the source difference, with their test programs ([description](readings/README.md)) |
| `tools/` | the scripts and the instructions given to the AI agents that did the reading and the joining |

The data files are JSON with documented fields, so that other tools, and other agents, can use them without
reading the pages.

## Made with AI agents

The reading, the joining and the scripts were done by AI agents under the direction of the repository's
owner, who read the first version before publication. The instructions the agents worked from are published with
the tools, and METHODS.md reports how the result was checked. Corrections are welcome: please open an issue
and name the change.

## Licence

MIT, see [LICENSE](LICENSE). Text quoted from upstream's notes and docs is upstream's, under FTLC's licence.
