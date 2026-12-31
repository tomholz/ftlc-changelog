# tools/issues: the issue × release table

These scripts build `data/issues.jsonl`: for every public issue of [rysana-os/ftlc](https://github.com/rysana-os/ftlc)
that carries a runnable example, how that example behaves on every released `ftlc` binary and with two reference
compilers. `data/README.md` describes the result and states every rule.

Python 3 standard library only. Linux, with `bwrap` (bubblewrap), `flock`, `timeout`, `gcc`/`g++` and
`clang`/`clang++` installed, and the GitHub command `gh` for the snapshot.

## Safety

Issue texts are written by strangers. The scripts treat them as data: `extract.py` only parses text, and every
compile and every run of an example happens inside `box.sh` (no network, read-only system, an empty home, limits on
memory, CPU, file size and time, one command at a time). Do not run an example any other way. `box.sh` hides `/home`
and gives the example only its cell folder, so keep the work folder under `/home`.

## Folders

Nothing with a reporter's text is written into this repository. Everything raw stays in a work folder of your choice:

    $FTLC_WORK/issues/<name>/issues.jsonl   the snapshot (bodies, comments, login names)
    $FTLC_WORK/bin/<version>/ftlc           one release binary per folder (or set FTLC_BIN)
    $FTLC_WORK/run/                         cell folders, made and removed by run.py
    $FTLC_WORK/cells.jsonl                  raw results, with program output

## Rerun

    export FTLC_WORK=/home/you/ftlc-work          # FTLC_BIN defaults to $FTLC_WORK/bin
    T=tools/issues

    # 1. snapshot of all issues, comments and close events (read-only GraphQL queries through gh)
    python3 -I $T/fetch.py $FTLC_WORK/issues/snap

    # 2. look at what the extractor reads from single issues (optional)
    python3 -I $T/extract.py $FTLC_WORK/issues/snap/issues.jsonl 1083

    # 3. run every example on every release and on the references; can be interrupted and started again
    python3 -I $T/run.py $FTLC_WORK/issues/snap/issues.jsonl $FTLC_WORK/cells.jsonl
    python3 -I $T/run.py --versions $FTLC_WORK/versions.json

    # 4. second run of the ftlc cells of the cases that need it (rule below)
    python3 -I $T/analyze.py $FTLC_WORK/issues/snap $FTLC_WORK/cells.jsonl data --select-reruns $FTLC_WORK/reruns.json
    python3 -I $T/run.py $FTLC_WORK/issues/snap/issues.jsonl $FTLC_WORK/cells-rerun.jsonl --only-ftlc --cases $FTLC_WORK/reruns.json

    # 5. the data
    python3 -I $T/analyze.py $FTLC_WORK/issues/snap $FTLC_WORK/cells.jsonl data \
        --rerun $FTLC_WORK/cells-rerun.jsonl --versions $FTLC_WORK/versions.json --changes <ftlc source>/docs/changes
    python3 -I $T/report.py data

A new release: put its binary into `$FTLC_BIN/<version>/`, add the version and the time of its tag to `VERSIONS`
and `TAG_TIME` in `extract.py`, and repeat from step 1 (or from step 3 to keep the snapshot). `run.py` only runs
the cells that are missing.

## The scripts

| | |
|---|---|
| `fetch.py` | all issues with comments and close/reopen events → `issues.jsonl`, `snapshot.json` (with the times of the snapshot) |
| `extract.py` | issue body → files, command split into steps, named version, platform words, what was expected and what was got, kind labels. Reads fenced and indented blocks, labels such as `**Command**`, tables, commands in backticks, several examples in one issue, assembly files, here-documents, scripts that write the sources |
| `box.sh` | the sandbox |
| `driver.py` | runs inside the sandbox: writes the example's files and runs the steps of one cell in the same sandbox, so they share the folder and `/tmp`; one result line per step |
| `refshim.py` | stands in for `ftlc` in the reference cells: `g++`/`clang++` for C++, `gcc`/`clang` for C, each language on its own when a command mixes them; `-std=gnu++23`/`-std=gnu23` when the command names none (ftlc's documented defaults); `-fstrict-std` → `-pedantic-errors`; options only ftlc has are dropped |
| `run.py` | one sandbox call per cell (case × target), one at a time; targets are the releases and `gcc`, `gcc-pedantic`, `clang`, `clang-pedantic` |
| `analyze.py` | verdicts, timelines, the comparison with the maintainer's comments and with upstream's notes (`docs/changes/`), review flags → `data/` |
| `report.py` | counts read off `data/` |
| `show.py` | one issue in full for a reader: its text from the snapshot, every cell, the verdicts (prints reporters' text: for the work folder, not for this repository) |

## Which cells run a second time

An outcome seen once may be chance (a race in the example, an address in the output, a time limit). All ftlc
cells of a case run a second time when one of these holds for the case:

1. its outcome changes at two or more releases (this includes every "as expected, then differs, then as expected");
2. a step timed out, the compiler crashed, or a program ended by a signal, on any release;
3. a reference printed something else in its plain run than in its pedantic run (the program's output is not fixed);
4. its verdicts go from as expected to differs at some release;
5. a cell did not finish inside the sandbox's time limit.

A cell whose two runs differ is `unstable`: its verdict becomes `unclear` and the case is flagged. A case with a
single change point runs once; an example that fails by chance less often than once in as many runs as there are releases can pass as stable.

## Limits

- x64-linux binaries on one machine. Reports for other systems are judged only when the example shows the reported
  behaviour here.
- The claim reader (what the reporter expected and got) works by rules and is the weakest part; `data/README.md`
  gives the measured error rate.
- The reporter's own `gcc`/`clang` lines are not run; the references are run the same way for every issue, which is
  not always how the reporter ran them (other options, another C library, libc++).
- At most 12 examples per issue.
