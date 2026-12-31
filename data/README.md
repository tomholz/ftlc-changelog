# data: the issue ledger and the issue × release table

`issues.jsonl` has one JSON object per line, one per public issue of
[rysana-os/ftlc](https://github.com/rysana-os/ftlc) at the time of the snapshot. For every issue whose text carries a
runnable example it records how that example behaves on each released `ftlc` binary (x64-linux) and with two
reference compilers. `snapshot.json` says when the issues were read and with which compilers the examples were run.
`reviews.json` holds what a reader found for the issues that were checked by hand.

The scripts in `tools/issues/` produce all of it; `tools/issues/README.md` says how to run them again.

## How to read it

- Every statement is about **one example on one machine**. "Differs" means: the outcome of this example on this
  release is not the expected one. It is not a judgement of a release or of the project.
- The verdicts are mechanical. The rules below are exact, and they can be wrong for an issue; the section
  "How often it is wrong" gives the measured rate. Where a reader has checked an issue, the `review` block says so.
- No text of a reporter is stored here: no issue body, no comment, no source file, no account name. What is stored:
  number, title, dates, state, who closed it by role, the shape of the command, hashes and sizes of the example's
  files, the compilers' exit codes and first error lines, the first 200 characters of what the programs printed
  with a hash of all of it, and what the rules concluded. Anyone can rebuild the examples from GitHub with the tools.

## snapshot.json

| Field | Meaning |
|---|---|
| `repository` | `rysana-os/ftlc` |
| `snapshot_started`, `snapshot_ended` | UTC times between which the issues, comments and close events were read |
| `issues`, `open`, `closed`, `comments` | counts in the snapshot |
| `tool_version` | `TOOL_VERSION` of `tools/issues/extract.py` |
| `releases`, `latest`, `tag_times` | the releases that were run, oldest first, and the commit time of each tag |
| `targets` | the columns of the table: the releases, then `gcc`, `gcc-pedantic`, `clang`, `clang-pedantic` |
| `max_cases_per_issue` | examples run per issue at most |
| `counts` | `extracted` (issues with a runnable example), `issues_run`, `cases_run`, `cells` (case × target results), `cells_run_a_second_time`, `timelines` (issues per `timeline.summary`), `reviewed` |
| `compilers` | `ftlc.<version>`: what the binary prints for `--version`, its SHA-256 and size; `references`: the version lines of gcc, g++, clang, clang++, the C++ library both use, the C library; `machine` |
| `upstream_changes_md.issues_named` | how many issue numbers upstream's notes name (`docs/changes.md`; `docs/changes/` from 0.5.8 on) |

## issues.jsonl: one row per issue

### From GitHub

| Field | Meaning |
|---|---|
| `number`, `title`, `state` (`open`/`closed`), `state_reason` (`completed`, `not_planned`, `duplicate`, `reopened`, or null), `created_at`, `closed_at` | as GitHub gives them |
| `closed_by` | role of the account of the last close event: `maintainer`, `reporter`, `other`; null when open |
| `reopened` | number of reopen events |
| `comments` | `total`, and how many are by the `maintainer` and by the `reporter` |

### What the maintainer said (`maintainer`)

Read from the maintainer's comments with fixed patterns; the comment text is not stored.

| Field | Meaning |
|---|---|
| `fixed_in` | the release of the last "Fixed in X" in a comment that names nothing as left over |
| `partly_fixed_in` | releases of "Partly fixed in X", and of "Fixed in X" in a comment that also says what is still open or not changed |
| `reopened_after_fixed_in` | the issue is open now and was reopened after that comment |
| `no_longer_reproduces_as_of` | the release of "This no longer reproduces as of X" |
| `tracked_in` | N of "Tracked in #N" |
| `could_not_reproduce`, `by_design` | such a comment exists |
| `closing_comment` | kind of the maintainer's last comment up to five minutes after the close: `fixed-in`, `partly-fixed-in`, `no-longer-reproduces`, `tracked-in`, `could-not-reproduce`, `by-design`, `reopening`, `other`, `none`; null when open |
| `named_in_changes_md` | releases whose section of upstream's notes names this issue number (the field keeps the name of the file that held them up to 0.5.7) |

### What was read from the issue text

| Field | Meaning |
|---|---|
| `extract.ok` | a runnable example was found |
| `extract.fail` | else why not: `no-example` (no code in the text), `no-source-in-body` (a command but no source), `needs-outside-sources-or-tools` (a download or a build system), `no-command`, `command-has-no-ftlc-step`, `command-names-a-file-the-body-does-not-give`, `cannot-match-blocks-to-file-names`, `unsafe-file-name` |
| `extract.notes` | `multi-case` (several examples for one command), `several-commands-each-with-own-blocks`, `block-title-is-not-the-file-name`, `sources-made-by-a-script-step`, `block-split-into-programs` (one block held several whole programs and no command was given: each program is a case), `run-step-added` (the report is about what the program does and the command only builds it: `&& ./<program>` was added), `command-belongs-to-one-numbered-part` (the only command stands in one part of a numbered list and the sources in others: each source gets the default command), `command-is-a-shell-script`, `N-unnamed-block(s)-not-used`, `local-include-not-given`, `several-programs-in-one-block`, `unclosed-fence` |
| `extract.command_from` | `fence` (a code block), `inline` (backticks in a sentence), `synthesized-from-flags` (the text names only flags; the command is `ftlc <flags> <file> -o repro && ./repro`), `synthesized-default` (nothing named; `ftlc <file> -o repro && ./repro`); a source without `main(` gets `ftlc <flags> -c <file> -o repro.o` instead |
| `extract.cases_found` | examples found; at most 12 are run |
| `named_version`, `named_version_from` | the release the report is about, and where it was read: `version-section`, `title`, `body`, `first-mention`, `inferred-from-date` (none named: the newest release at the time the issue was opened) |
| `versions_mentioned`, `platforms` | release numbers and platform words in the text |
| `kinds` | labels by word patterns: `speed` (also compile time, and reports about vectorization or how the code is generated), `memory`, `feature-request`, `other-platform` (a platform is named and none of them is x64-linux; when the text has one of the compiler's own target names such as `x64-windows`, only these count), `multi-step` |
| `claim.got_kind` | what the report says happened: `ice`, `compile_error`, `accepts` (compiles what should be rejected), `run_crash`, `run_exit`, `run_output`, `run_output_inline` (a value in the sentence), each also with `?` when read from the title only; `unknown` |
| `claim.expected_kind` | what the report says should happen: `reject`, `output` (an output block), `exit`, `output_inline`, `builds`, `unknown` |
| `claim.got_exit`, `claim.expected_exit` | exit codes named |
| `claim.quotes_a_message`, `claim.has_expected_output`, `claim.has_got_output` | the report quotes an error message / gives an output block (the text itself is not stored) |

### The cases (`cases`: one per example that was run)

| Field | Meaning |
|---|---|
| `case` | index of the example in the issue |
| `command` | the steps of the command, in order. `kind`: `compile` (an `ftlc` call), `compile-run` (`ftlc run`), `compile-sh` (an `ftlc` call that needs a shell: variables, globs, loops), `run` (the built program), `run-sh` (a run behind a pipe or in a loop), `script` (a whole shell script), `cd`, `export`, `aux:<tool>` and `aux-sh` (other commands), and three kinds that are not executed: `refline` and `refline-run` (the reporter's own gcc or clang line and the run after it), `skip` (`echo $?` and the like). `join`: how the step follows the one before (`&&`, `;`, `nl` = new line). `shape`: options as written, every other word by its kind (`<cpp>`, `<out>`, `<program>`) |
| `files` | per file of the example: extension, size in bytes, first 16 hex digits of the SHA-256 |
| `outcomes` | the distinct results that occurred, each a list of executed steps |
| `cells` | for every target the index of its result in `outcomes` |
| `references`, `reference_detail` | see "The references" |
| `references_show_reporters_expected` | per usable reference: `yes`/`no` when the reporter's Expected is exact and the reference shows it or not; null when it is not exact |
| `reporters_expected_taken_for_another_case` | see "The verdict of a cell" |
| `oracle` | which oracles decided the verdicts of this case (see the rule) |
| `meets_reporters_expected` | release → `yes`/`no` by the reporter's exact Expected alone; null where it is not exact. Not a verdict: it is here so that a reader of an `unclear` cell sees each oracle on its own |
| `reporters_expected_met_from` | the release from which on every cell is `yes` in `meets_reporters_expected`, after one that was not; else null |
| `same_as_reference` | release → true/false: same result as the reference alone; null without a reference |
| `verdicts` | release → verdict |
| `as_reported` | release → `yes`/`no`/null: does the cell show what the report says was got (null: cannot be read) |
| `timeline` | see "Timelines" |
| `outcome_changes_at` | releases whose result differs from the release before in any step (compile status, exit code or stdout hash). This list does not depend on any oracle |
| `error_line_changes_at` | releases where the compile fails as in the release before, with another first error line |
| `self_check` | see "Self-check" |
| `unstable`, `ran_twice` | releases whose two runs gave different results; whether the case ran twice at all |
| `seconds` | wall time of all ftlc cells and of the 4 reference cells |

A step in `outcomes`: `kind`; `rc` (exit code; 128 + signal number when a signal ended it) with `signal` and
`timeout` when they apply; or `skipped` instead of `rc`: `chain` (an earlier step of the same `&&` chain failed),
`no-program` (the program to run was not built), `time-budget`. A failed compile has `err`, the compiler's first
error line, and `compiler_crash` when it applies. A run has `stdout` (first 200 characters), `stdout_sha` (first 16
hex digits of the SHA-256 of all of it) and `stdout_len`. Paths of the machine that ran the cells are taken out of these
texts: the cell's folder reads `<cell>`, and where a program printed it the hash is that of the first 4,000
characters with the path taken out.

### The issue as a whole

| Field | Meaning |
|---|---|
| `verdicts` | release → verdict of the issue: `crash`, `timeout` or `differs` when any case has it (in this order), else `as-expected` when any case has it, else `unclear` when any case has it, else `not-applicable`. Null when nothing was run |
| `timeline` | timeline of these verdicts; `summary` is `not-run` when nothing was run |
| `outcome_changes_at` | union over the cases |
| `self_check` | the best result of the cases, in the order of the list under "Self-check" |
| `reporters_expected_met_from` | the latest of the cases' `reporters_expected_met_from`, when every case with an exact Expected has one; else null. It can be set where the timeline is `unclear` because the reference shows something else than the report expects |
| `fix_claim` | see "Fixed in X against the measurement" |
| `review` | see "Review" |

## How a cell is run

One cell is one example on one target, in one sandbox call: the files are written into an empty folder and the steps
run in order, sharing that folder and `/tmp`. A step after `&&` is skipped when an earlier step of its chain failed;
a run step is skipped when its program does not exist. Limits per cell: 80 s for all steps, 60 s per step, 8 GB of
address space. In a reference cell `ftlc` is replaced by a script that calls `g++`/`gcc` or `clang++`/`clang` with the
same options (`tools/issues/refshim.py` has the details); the `-pedantic` targets add `-pedantic-errors`.

## The references

Per reference compiler (`reference_detail`): `usable`, or `cannot-take-the-command` (it does not know an option or
needs a file or library it does not have), `timeout`, `output-not-stable` (its plain and its pedantic run printed
different things), `not-run`. The cell that is compared is the pedantic one when the report expects a rejection
(`expected_kind` is `reject` or `got_kind` is `accepts`), else the plain one.

`references`:

| Value | Meaning |
|---|---|
| `both-agree` | both usable, same result step by step; gcc's cell is the reference |
| `references-disagree` | both usable, different results; **neither is chosen**, there is no reference |
| `gcc-only`, `clang-only` | one usable |
| `no-usable-reference` | none usable |
| `program-output-not-stable` | a reference's plain run and its pedantic run printed different things: the program's output changes from run to run. There is no reference, and every cell that compiles is `unclear` (oracle `program-output-not-stable`) |
| `no-reference-builds-the-example` | the reference does not compile the example although the report expects it to build or run; there is no reference |
| `needs-a-header-this-machine-lacks` | gcc and clang both stop at an `#include` of a file that is not installed here (a library outside the issue, or a header of another system); there is no reference, and a cell whose compile fails is `unclear` |

Both references use the same C++ library and C library here, so for library reports they are one reference.

## The verdict of a cell

Two cells have the **same result** when, step by step, the compile steps have the same status (ok or failed), the
runs have the same exit code and the same stdout hash, the other steps succeed or fail alike, and the same steps
were skipped.

The **reporter's Expected** is exact for a cell in these cases: `reject`, when the command has one compile step (met when it fails; with several compile steps the report does not say which of them should fail); `output`
(met when all runs together print the expected block, or when there are several runs and each of them prints it; compared after trimming line ends; where the command prints the exit status with `echo $?`, lines of the block such as `exit=1` or `rc=0` are taken out and compared with the exit codes of the runs, and so is a block of bare numbers when the runs print nothing); `exit` (met when every
run exits with the code); `output_inline` (met when every run prints the value, or prints nothing and exits with
it; not met when a run shows the reported value; else not exact). A failed, crashed or timed-out compile never meets
an Expected other than `reject`. `builds` is exact only when the command runs nothing and the report says the
compile fails (then a compile that succeeds meets it); otherwise `builds`, and any other Expected when the command
runs nothing, are not exact.

The verdict, in this order:

1. `not-applicable`: the issue has the kind `speed`, `memory` or `feature-request`.
2. `crash`: an `ftlc` step ended by a signal or printed `internal compiler error`.
3. `timeout`: a step ran into a time limit.
4. With an exact Expected **and** a reference: when "meets the Expected" and "same result as the reference" agree,
   the verdict is `as-expected` (both true) or `differs` (both false), oracle `report+reference`; when they
   contradict each other it is `unclear`, oracle `report-and-reference-disagree`.
5. With an exact Expected and no reference: `as-expected` or `differs` by the Expected, oracle `report`; but a
   failed compile, where a rejection is not what is expected, counts only when its message is the one the report
   quotes; otherwise `unclear`, oracle `no-reference`.
6. With a reference and no exact Expected: `as-expected` when the result is the same as the reference's, else
   `differs`, oracle `reference`.
7. With neither: `unclear`, oracle `no-reference`.
8. A cell that would be `as-expected` while it also shows what the report says was got (`as_reported` is `yes`) is
   `unclear`: the example does not tell the two apart.
9. A cell whose two runs gave different results is `unclear`, oracle `unstable-outcome`.

An issue with several cases has one Expected. Where the reference does not show it on a case and does show it on
another case of the issue, the Expected is taken to belong to the other case
(`reporters_expected_taken_for_another_case` is true) and rule 6 decides this case.

Afterwards, for an issue of the kind `other-platform`: all verdicts of a case become `not-applicable` unless the
self-check of that case is `shows-reported`, or is `differs-from-expected` with a verdict there that rests on the
reporter's exact Expected (oracle `report+reference` or `report`), or with a compile on the named release that
fails where the reference compiles. They also become `not-applicable` when the references lack a header the
example needs, and when no reference builds the example, except, in this last case, where the cell on the named
release prints the very message the report quotes.

## Timelines

`timeline.changes` lists the releases where the verdict changes, with the new verdict (the first entry is the oldest
release). `crash`, `timeout` and `differs` count as "differs" below.

| `summary` | Meaning |
|---|---|
| `differs-then-as-expected` | differs on some release, and the latest is `as-expected`; `as_expected_from` is the first `as-expected` release after the last one that differs (`unclear` cells may lie between the two) |
| `differs-then-unclear` | differs on some release, and every release after the last one that differs (`differs_until`) is `unclear` or `not-applicable` |
| `differs-on-latest` | differs on the latest release |
| `never-differs` | every release is `as-expected` (or `not-applicable`) |
| `unclear` | no release differs, and some release is `unclear` |
| `not-applicable` | all verdicts are `not-applicable` |
| `not-run` | no example was run (issue level only) |

`differs_from`: the first release that differs, when every release before it is `as-expected`.
`as_expected_then_differs_at`: every release that differs while the release before it is `as-expected`.

## Self-check

Does the example, on the release the report names, show what the report says? `self_check.on` is that release.

| `result` | Meaning |
|---|---|
| `shows-reported` | `as_reported` is `yes` on that release |
| `differs-from-expected` | the report's Got could not be read; the verdict there is `differs`, `crash` or `timeout` |
| `differs-but-not-as-reported` | the verdict there differs, and `as_reported` is `no` |
| `not-shown` | anything else that was judged |
| `unclear` | verdict `unclear` and Got not readable |
| `not-judged` | `not-applicable` |
| `version-not-among-the-releases` | the named version is not one of the releases run |

`as_reported` per kind of Got: `ice`: the compiler crashed; `compile_error`: a compile step failed (`message_matches`
says whether the quoted message is the one printed); `accepts`: all compile steps succeeded (`accepts?` is never judged); `run_exit`: a run
exited with the code (when the command runs nothing: the compiler's exit status is zero or non-zero as the report says); `run_crash`: a run ended by a signal or timed out; `run_output`: the runs printed the quoted
block; `run_output_inline`: a run printed the value. It is null when the case is a shell script.

## "Fixed in X" against the measurement (`fix_claim`)

Present when the maintainer wrote "Fixed in X" (`from`: `fixed-in`) or "no longer reproduces as of X"
(`no-longer-reproduces`). `claimed` is X, `measured` is the issue's `as_expected_from`,
`outcome_changes_at_claimed` says whether any case's result changes at X.
`reporters_expected_met_from` repeats the issue's field of that name: where the result is `not-measurable-unclear`
it shows what the reporter's Expected alone would say.

| `result` | Meaning |
|---|---|
| `confirmed` | the example differs up to the release before X and is as expected from X on; for "no longer reproduces as of X": it is as expected from X or from an earlier release on |
| `measured-earlier`, `measured-later` | `as_expected_from` is another release (`-with-unclear-cells` is appended when the timeline has `unclear` cells, which can move the point) |
| `measured-at-partly-fixed-in` | `as_expected_from` is not X but a release of which the maintainer wrote "Partly fixed in" |
| `issue-reopened-after-the-claim` | the issue was reopened after the "Fixed in X" comment and is open; `measured` is still given |
| `still-differs` | the example differs on the latest release |
| `never-differed` | no release differs |
| `not-measurable-no-example`, `not-measurable-kind`, `not-measurable-unclear` | nothing was run; the issue is of a kind an outcome cannot show; the timeline is `unclear` or `differs-then-unclear` |

A fix can cover more than the example in the issue, and an example can cover less than the report: `measured-earlier`
and `still-differs` are prompts to read the issue, not findings about the fix.

## Review

`review.needed` lists the reasons why a reader should look at the issue:

| Flag | Meaning |
|---|---|
| `as-expected-then-differs` | the timeline has such a point |
| `closed-and-differs-on-latest` | closed, and the example differs on the latest release |
| `changed-at-another-release-than-claimed` | `fix_claim.result` is `measured-earlier…` or `measured-later…` |
| `fix-claimed-but-never-differed` | `fix_claim.result` is `never-differed` |
| `open-and-as-expected-on-latest` | open, and the example differed once and is as expected on the latest release |
| `timeline-unclear`, `some-cells-unclear` | the timeline is `unclear` or `differs-then-unclear`, or some cells of a judged timeline are |
| `never-differs` | the example never showed a difference |
| `crash-or-timeout`, `unstable-outcome` | some cell has it |
| `self-check-not-shown`, `self-check-differs-but-not-as-reported` | the self-check result |
| `claim-not-read` | the self-check is `differs-from-expected`: what the report says was got could not be read |
| `references-disagree`, `no-usable-reference`, `program-output-not-stable`, `needs-a-header-this-machine-lacks`, `report-and-reference-disagree` | some case has it (`no-usable-reference` also stands for `no-reference-builds-the-example`) |
| `cases-differ-among-themselves` | the cases of the issue have different timelines |
| `not-all-cases-run` | more examples than the limit |
| `extraction-note` | a note that may mean the example is not the reporter's (unused blocks, a missing local include, several programs in one block, a shell script, an unclosed fence) |
| `version-not-stated-plainly` | the named version is a guess |
| `not-extracted-but-has-code` | no example was extracted although the text has code or a command |

`review.by`, `review.on`, `review.finding`, `review.note` are null until a reader has looked. They come from
`reviews.json` (issue number → `by`, `on`, `finding`, `note`), the only file here that is written by hand. `finding`
is one of: `timeline-right`, `timeline-right-with-remark`, `timeline-misleading`, `timeline-wrong`, `not-judgeable`.
The note is worded as an observation about the example. The mechanical fields are never edited by hand, also where
a reader found them wrong: read the `review` block first where it is filled.

The reader of this snapshot was an AI agent that read each issue in full (body and all comments) next to every cell
of its example. `review.by` says how the issue came to be read:

| `by` | Meaning |
|---|---|
| `ai-agent: random sample` | one of 60 issues drawn at random to measure the error rate (next section) |
| `ai-agent: targeted check` | read because of what the mechanical result says: every issue with the flag `as-expected-then-differs`, `closed-and-differs-on-latest` or `changed-at-another-release-than-claimed`, and two more |
| `ai-agent: random sample and targeted check` | both |

`finding`:

| Value | Meaning |
|---|---|
| `timeline-right` | the timeline says what the example shows, and that is what the report is about |
| `timeline-right-with-remark` | the same, and the note adds something a reader needs (a side field is off, the example covers less than the report, the comments have to be read together) |
| `timeline-misleading` | the cells are measured correctly, but the timeline suggests something the issue does not support; the note says how to read it |
| `timeline-wrong` | the timeline is not what the report is about; the note says what the cells show |
| `not-judgeable` | the reader could not decide |

## How often it is wrong

Measured once, on the snapshot of 2026-12-30 (1,665 issues, 15 releases, up to 0.5.7), after the tools were frozen (they were not changed afterwards). 60 issues were
drawn at random (seed 20261231) from the 1,396 issues with an extracted example that had not been used to build or
tune the tools. Each was read in full and its mechanical timeline judged.

| Judgement | Issues | |
|---|---|---|
| right | 49 | |
| right, with a side fault that does not change the timeline | 5 | #42, #492, #1128, #1239, #1419 |
| misleading | 3 | #82, #519, #1046 |
| wrong | 3 | #361, #719, #814 |

So 6 of 60 timelines (10 %; with 95 % confidence between 5 % and 20 % of all) should not be taken as they stand.
By the kind of timeline:

| `timeline.summary` | In the sample | Right | Misleading | Wrong |
|---|---|---|---|---|
| `differs-then-as-expected` | 22 | 21 | 1 | 0 |
| `differs-on-latest` | 19 | 16 | 0 | 3 |
| `not-applicable` | 15 | 14 | 1 | 0 |
| `unclear` | 3 | 3 | 0 | 0 |
| `never-differs` | 1 | 0 | 1 | 0 |

What this means for a reader:

- "As expected from release X" was right in 21 of 22 sampled issues, and the one exception rests on two of four
  examples. The release at which an example changes is the strongest thing this table knows.
- "Still differs on the latest release" is the weaker statement: 3 of 19 were wrong, and in two of the three the
  example does change in the way the report asks for. The errors lean towards showing less change than there was.
- Half of the six have one cause: the report is about the text of a compiler message or about a warning (#82, #361,
  #814). The comparison looks at whether the compile succeeds, at exit codes and at what the program prints, not at
  the wording of messages. `cases[].error_line_changes_at` records where the first error line changes and is the
  place to look for such reports.
- The other three: a claim stated in a sentence without labelled sections on a report from another system (#519),
  a command that only compiles where the report says in prose that the program is to be run (#1046), and a report
  about a cross compiler for which no command of the release binary exists (#719).
- Four of the six carry a review flag (#82, #361, #719, #1046); #519 and #814 carry none. An issue without a flag
  is not thereby checked.
- The 65 issues without an extracted example were not part of the draw; whether an example could have been extracted
  from them is not measured (`not-extracted-but-has-code` flags 20 of them).

The targeted check of 2026-12-30 read all 54 issues with one of the three flags named above: 48 timelines right (7 with a
remark), 5 misleading (#773, #823, #1288, #1326, #1582), 1 wrong (#361).

- Of the 21 issues whose example was as expected and then began to differ, 18 are what they look like. For the
  other three (#1288, #1326, #1582) the early releases reject the example because a language or library feature
  was not there yet; the release where it "begins to differ" is the one in which the feature arrived.
- Of the 31 closed issues whose example differs on the latest release, 13 were closed with a reference to a tracking
  issue, 9 by their reporter without a comment from the maintainer, 4 as by design, 1 as not to be provided, and 4
  with a comment that names a fixing release. For each of those four (#122, #361, #773, #823) the reported
  behaviour does change at the named release; what remains is a difference in wording, a property of the sandbox
  or of the library used for comparison, or the misreading described above.
- The three issues that changed at another release than the comment names (#42, #275, #276) agree with the comments
  when these are read in full, or the fix covers more than the example.

The snapshot of 2026-12-31 (2,012 issues, 17 releases, up to 0.5.9) was made with the same rules. The 29 issues that newly had
one of the three flags were read in the same way (`review.on` is 2026-12-31): 24 timelines right (10 with a remark), 4
misleading (#735, #753, #756, #764), 1 wrong (#1205). All 20 issues whose example was as expected and then began to differ are
what they look like. Of the nine others, three (#260, #281, #414) agree with the comments when these are read in full;
#369 got another example after the maintainer's comment; four are closed reports whose behaviour does change at the
release the maintainer names, while the comparison with the references still differs; and #1205 is about macOS and
cannot be judged from the x64-linux binaries. No new random sample was drawn, so the error rate above is the one of 2026-12-30.
