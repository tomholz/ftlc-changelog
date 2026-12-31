# FTLC 0.5.9

Released 2026-12-30, after 0.5.8. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

## At a glance

| | |
|---|---:|
| Changes found in the source difference | 13 |
| of these, shown by a test on the released compilers | 3 |
| read from the source only | 10 |
| also stated by upstream (notes or a closing comment) | 10 |
| Issue examples that behave as expected from this release on | 0 |
| Issue examples that worked before and differ from this release on | 0 |

Each line below ends with how it is known: **tested** (a reader's test or an issue's example behaves differently on the two
released x64-linux compilers), *read* (from the source difference only), and **upstream** where upstream states the change.
An issue marked † is linked by its text alone, and "(probable)" marks a link that rests on topic and release, not on a concrete match.
How this is made, and how far it can be trusted: [methods](../../METHODS.md).

This release was read in two slices, and one editor joined the entries. It is mainly about tools that are installed beside ftlc: the commands `ftlc install` and `ftlc uninstall`, building from source, and more files in each release. Upstream also adds the folder ts/ with FTL TS, a TypeScript compiler (about 193,000 lines); it was not read and its programs were not run for this record. Outside ts/, the one change to compiled programs is a fix for macOS; no issue's example began to differ from what is expected, and the two that did at 0.5.8 ([#1760](https://github.com/rysana-os/ftlc/issues/1760) and [#1999](https://github.com/rysana-os/ftlc/issues/1999)) still do. Installing, upgrading and building from source need a network and were read in the source only. Changes for macOS, Windows, arm64 and WebAssembly could not be run either.

## Behaviour that changes (1)

**driver-and-options**

- When a downloaded file does not have the listed SHA-256, `ftlc upgrade` now names the file in its message. (*read*) `c07`
  - Note: It needs a download and was not run; it was read in the source.

## New (9)

**build-and-release**

- A release now also has a source archive (ftlc-<version>-src.tar.gz) and the FTL TS programs for x64-linux, a64-linux, a64-macos, x64-windows and wasm32-wasi (ftl-ts-<target>), each listed in checksums.txt. (*read*, **upstream**) `c09`
  - Note: Read in the release workflow and in checksums.txt; the files were not downloaded for this record. FTL TS (0.25.2 by upstream's notes) is in upstream's repository under ts/ from this release on; its source was not read and its programs were not run.
- The installer script takes names of tools as arguments and installs them after ftlc. (*read*, **upstream**) `c10`
  - Note: Rests on upstream's notes and documentation alone: the script is not in the source difference and was not run.

**driver-and-options**

- `ftlc install` and `ftlc uninstall` are new commands with their own help: `ftlc install` without a name lists the available tools and marks the installed ones, and an unknown tool or argument gets a message; the one tool is `ts` (FTL TS, a TypeScript compiler and type checker). (**tested**, **upstream**) `c01`
  - Note: An input file named exactly `install` or `uninstall` can no longer be the first argument (write ./install). The listing works without a network. FTL TS itself, under ts/ in upstream's repository, was not read.
- `ftlc install ts` downloads the FTL TS program `ftl-ts` of ftlc's own version, checks its SHA-256 and puts it in ftlc's folder; with `--from-source` it builds the program from the release's source archive with the installed ftlc. (*read*, **upstream**) `c02`
  - Note: The installation needs a network and was not run; it was read in the source. The reader's test shows only that 0.5.9 tries to download, reports that it cannot, and leaves no file behind.
- `ftlc uninstall ts` removes the `ftl-ts` program from ftlc's folder, and says so when it is not installed. (**tested**, **upstream**) `c03`
  - Note: Tested with a placeholder file in place of the program.
- `ftlc upgrade` also brings each installed tool to the same release, `--check` names those tools, and a release that has no program of an installed tool for this system is refused with the advice to run `ftlc uninstall <tool>` first. (*read*, **upstream**) `c04`
  - Note: An upgrade needs a network and was not run; this was read in the source. By the source, going back to 0.5.8 or older with `ts` installed is refused in this way, and `ftlc upgrade` without --force ends before it looks at the tools when ftlc is already at the newest version.
- `ftlc upgrade` accepts the new option `--from-source`, and its help describes it. (**tested**, **upstream**) `c05`
  - Note: The tests show that the option is accepted and described. What it does is the next change.
- With `--from-source`, `ftlc upgrade` builds ftlc and then each installed tool from the release's source archive instead of downloading the programs, and with `--check` it says when the release has no source archive. (*read*, **upstream**) `c06`
  - Note: The build needs a network and was not run; it was read in the source. By the source, the compiler is built in three stages and the upgrade stops if the last two do not have the same bytes, as upstream states; it also says whether the result has the bytes of the released program. 0.5.9 is the first release with a source archive.
- On Windows and in the WebAssembly build, `ftlc install` and `ftlc uninstall` check their arguments and then say that they are not available there. (*read*, **upstream**) `c08`
  - Note: Read in the source only. docs/command-line.md states the same for Windows and refers to the installer there.

## Fixes (1)

**c-library**

- On macOS, when a thread that the system or a loaded library started has called into the program and then ends, its cleanup (thread_local destructors, freeing the thread's block) now uses the thread-local block that the calls used, also when the system has already cleared the key that holds it. (*read*, **upstream**) `c11`
  - Note: Upstream states that such a program crashed before; the reader could not establish from the source what a program saw. Read in the source only; macOS could not be run here. Loading libraries on macOS is new in 0.5.8.

## Internal (2)

<details><summary><b>build-and-release</b> (1)</summary>

- Internal: the version number is 0.5.9. (*read*) `c13`

</details>

<details><summary><b>driver-and-options</b> (1)</summary>

- Internal: the upgrade code is split into functions shared by `upgrade`, `install` and `uninstall`, and up to 16 temporary files instead of one are tracked for removal on a signal. (*read*) `c12`

</details>

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

No issue example behaves as expected from this release on.

<details><summary>Issues connected with this release that no change above could be linked to (3)</summary>

- [#898](https://github.com/rysana-os/ftlc/issues/898): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#928](https://github.com/rysana-os/ftlc/issues/928): An open report about run time on a64. Its result is marked as changing here only because the program prints a measured time; no entry concerns it.
- [#1858](https://github.com/rysana-os/ftlc/issues/1858): An open report about getrusage on macOS. Its result is marked as changing here only because the program prints a measured memory figure; no entry concerns it.

</details>

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.9), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.9), [difference to 0.5.8](https://github.com/rysana-os/ftlc/compare/0.5.8...0.5.9).
- Data: [`changes.json`](changes.json) (the changes with their sources), [`readings/0.5.9/`](../../readings/0.5.9/) (the readers' entries and tests).
