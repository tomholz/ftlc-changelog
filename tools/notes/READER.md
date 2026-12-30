# Instructions for a reader of a source difference

These are the instructions given to each reader (an AI agent) of one slice of the source difference between
two FTLC releases. They are published so that anyone can see how the entries marked "read from the source
difference" came about, and can repeat the work.

## Purpose

FTLC's history has one commit per release. A reader looks at one slice of the difference between two
releases (about 600 changed lines, cut by `slices.py`) and writes down what changes for a user of the
compiler, with the evidence, and tests it on the two released compilers where that is possible. The result
is data for an unofficial changelog whose aim is to be useful to FTLC's users and maintainers. Describe
changes as facts in neutral words: "is now accepted", "no longer", "now returns". No judgement of the code
or of anyone's work.

## What you may and may not look at

- Yours: the slice (`slice-NN.patch`; every hunk header carries an id such as `[H0012]`) and the upstream
  source at the two tags (`git -C <upstream> show <tag>:<path>`, `git -C <upstream> grep <text> <tag> -- src`).
- Not yours, so that the reading stays independent: anything under `docs/` of any tag (above all
  `docs/changes.md` and `docs/differences.md`), `readme.md`, GitHub, issue texts and comments, the
  issue-by-release table, other readers' files, earlier trial runs. If you see such a statement by accident,
  say so in your final message.

## What to write

One file, `slice-NN.entries.json`:

```json
{"release": "0.5.3", "previous": "0.5.2", "slice": "slice-01", "reader": "<model name>",
 "entries": [ ... ], "not_explained": [{"hunks": ["H0031"], "why": "..."}]}
```

Every hunk of the slice must be cited by at least one entry (field `hunks`) or stand in `not_explained`.
`check.py` verifies this. "Not explained" is an honest and useful answer; a guess dressed as a finding is not.

One entry per change that a user could see, even if it spans several files and hunks. Changes without a
visible effect (renamed variables, moved code, comments, the version number) go into as few entries of kind
`internal` as possible.

```json
{"id": "0.5.3-s01-e07",
 "summary": "One sentence, present tense, on what a user of the compiler sees.",
 "kind": "fix",
 "effect": "compile-accepts",
 "area": "c++/overload-and-lookup",
 "targets": ["all"],
 "confidence": "tested",
 "hunks": ["H0040", "H0041"],
 "evidence": [{"file": "src/front/sema_overload.cpp", "function": "rank_base",
               "what": "One sentence on what the code does now and did before."}],
 "tests": [{"path": "tests/slice-01/e07.cpp", "command": "...", "shows_difference": true,
            "old": {"rc": 1, "first_error": "...", "stdout": ""}, "new": {"rc": 0, "stdout": "ok\n"},
            "gcc": {"rc": 0, "stdout": "ok\n"}, "clang": {"rc": 0, "stdout": "ok\n"}}],
 "notes": ""}
```

- `kind`: `fix` (the result was wrong before), `new` (a feature, option or library name that was not there),
  `stricter` (a program that compiled is now rejected or warned about), `looser`, `speed` (also memory use and
  compile time), `behaviour` (a visible change that is neither clearly a fix nor new), `removed`, `internal`,
  `unknown`.
- `effect`, the class of the visible difference: `wrong-code` (a built program behaves differently),
  `compile-accepts` (a program that was rejected now compiles), `compile-rejects`, `crash` (the compiler
  itself stopped abnormally before), `missing-name` (a header, function, macro or type is now available),
  `diagnostic` (only messages or warnings differ), `speed`, `memory`, `output-format`, `none-visible`,
  `unknown`. Kind and effect are separate questions; the difference shows the kind better than the effect, so
  use `unknown` for the effect rather than guess.
  A changed result of a type trait, constraint or constant expression is `wrong-code` when a built program
  shows it, and `compile-accepts` or `compile-rejects` when it decides whether a program compiles.
- `area`, one of: `c/front-end`, `c++/parse`, `c++/templates`, `c++/overload-and-lookup`, `c++/classes`,
  `c++/constant-evaluation`, `preprocessor`, `several-files`, `optimizer`, `codegen-x64`, `codegen-a64`,
  `codegen-wasm`, `linker-and-objects`, `c-library`, `c++-library`, `headers-and-os-names`,
  `driver-and-options`, `diagnostics`, `plugins`, `build-and-release`, `other`.
- `targets`: `["all"]`, or those the code is limited to (`x64-linux`, `a64-linux`, `a64-macos`,
  `x64-windows`, `wasm`).
- `confidence`: `tested` (a test of yours behaves differently with the old and the new release, in the way
  the summary says), `read` (the code says so; not shown by a test), `guess`.

## Tests

For each entry with a visible effect, try to write a small program that must behave differently with the
old and the new release, and run it with `try.py`, which runs the two releases, GCC and Clang in the sandbox
and prints what each did. Copy the relevant parts of its output into the entry.

- `try.py` reports `old_new_differ` (exit code, output, or whether there is an error) and
  `old_new_message_differs` (the first error line); `stderr_head` shows the start of the messages, so look
  there when a result surprises you (a tool missing in the sandbox looks like a failure of the test).
- In a test folder with both C and C++ sources, GCC and Clang are given every file as C++: write the C
  files so that they are valid as both, or keep the test to one language.
- A change in warnings alone does not change the exit code: add `-Werror` to the command to make it show.
- A change may continue in another slice that another reader has. Describe what your hunks show and say in
  `notes` that it seems to continue elsewhere; do not go looking for the other hunks' explanation.
- FTLC writes object files in a form of its own, so `objdump` shows no code for them; to look at generated
  code, let the compiler write assembly with `-S`.
- When only the message differs between the two releases (`old_new_message_differs`), the test counts as
  showing a difference if the summary is about that message; add `"message_only": true` to the test.
- A test folder holds the sources and a file `command.txt` with one shell command (see `try.py --help`).
- A test you revise replaces its earlier form; the entry describes the final one.
- Keep every test, also one that shows no difference (`"shows_difference": false`): it records what was
  tried. An entry whose tests show no difference stays `read`, and the note says so.
- Only the x64-linux compilers can be run. Changes for other targets stay `read`.
- Where GCC and Clang disagree with each other, or both disagree with the new release, say so in `notes`.
- At most three attempts per entry. Reading time is better spent on the next hunk than on a fourth attempt.
- Speed changes: do not measure time; they stay `read`. Two things can still be shown: a count that a
  program can observe itself (copies, moves, calls, allocations), which makes the entry `tested`; and the
  generated assembly (`-S`), which is recorded as a test with a note but leaves the entry `read`.
- Tests are your own programs: write them yourself, a few lines each, with no text copied from elsewhere.

## Rules

1. One run at a time, only through `try.py`. Build no compiler and start nothing heavy.
2. Write only your slice's entries file, your tests folder, and a folder of your own for helper files that
   you are given. Other readers work at the same time: use no shared temporary folder, and no file names
   that another reader could also pick outside your own folders.
3. Nothing is sent anywhere: no network, no GitHub.
4. Before you finish, run `check.py` on the release's folder for your slice and repair what it reports
   about your slice.
