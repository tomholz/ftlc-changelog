# The scripted record: fields, sources, reliability

`data/releases.json` has one object per FTLC release with facts that a script reads from two places:

- **source**: the files of the release's tag in <https://github.com/rysana-os/ftlc>, compared with the
  previous tag (`git` only);
- **binary**: the answers of the released `ftlc-x64-linux` compiler to cheap questions (`--version`, the
  help, the predefined macros of an empty file, one `#include` or one option on a one-line file). The
  answers are stored in `data/record/probes/<version>/`, so the record can be rebuilt without running
  anything.

Nothing is interpreted: no entry says whether a change is a fix, a feature or a regression. The pages
`releases/<version>/record.md` show the same facts. The scripts are in `tools/record/`.

FTLC's source and notes are quoted under its MIT licence, Copyright (c) 2026 Rysana, Inc.

## Reliability labels

| Label | Meaning |
| --- | --- |
| exact | Read from git, from GitHub's release list, or from a table of the source as written. Checked by hand against `git`, `grep` and `diff` on the release pairs listed in *Validation*. |
| exact, x64-linux only | What the released x64-linux compiler answered. Says nothing about the other targets' compilers. |
| approximate | Found by a pattern that is stated with the field. Can miss entries and can contain entries that are not what the name suggests. |

A field that is `null` could not be read for that tag (a table that the tag does not have, for example).
The first release (0.4.22) has no previous release: its object has totals, and no `added` / `removed` lists.

## Files

| File | Content |
| --- | --- |
| `data/releases.json` | `{schema, upstream, releases: [...]}`, oldest release first. Fields below. |
| `data/record/snapshots/<version>.json` | The full lists read from the source of one tag (warning table, option tables, environment names, message texts, header tables, unsupported features, runtime functions, file totals), so any two releases can be compared, not only neighbours. |
| `data/record/github-releases.json` | The release list from GitHub's API, reduced to fields that do not change after publication: tag, name, target commit, creation and publication time, text, files with size and SHA-256. Download counts are left out. |
| `data/record/probes/candidate-headers.txt` | The header names every compiler is asked about. |
| `data/record/probes/candidate-options.txt` | The option spellings every compiler is asked about. |
| `data/record/probes/<version>/version.txt`, `help.txt`, `help-all.txt`, `plugins.txt` | Standard output of `ftlc --version`, `--help`, `help all`, `--plugins`. |
| `data/record/probes/<version>/predefined-c.txt`, `predefined-cxx.txt` | Standard output of `ftlc -E -dM empty.c` and `ftlc -E -dM empty.cpp`. |
| `data/record/probes/<version>/headers.tsv` | Per header name: `#include` accepted as C and as C++, `__has_include` true as C and as C++. |
| `data/record/probes/<version>/options.tsv` | Per option spelling: exit status and first line of the error output. |
| `data/record/probes/<version>/status.json` | Size and SHA-256 of the compiler that was asked; exit status and error output of the other probes. |

## Fields of a release object

`version`, `previous`: the tag, and the tag before it by version number (`null` for the first).

### `release`: exact

| Field | Source |
| --- | --- |
| `tag`, `commit`, `tree`, `parents`, `subject` | `git log -1` of the tag. |
| `commit_time`, `author_time` | Committer and author time of the tag's commit, in UTC. |
| `published_at`, `github_name`, `github_body`, `assets` (name, size, sha256) | GitHub's release list (`data/record/github-releases.json`). |
| `seconds_from_commit_to_publication`, `seconds_since_previous_commit`, `seconds_since_previous_publication` | Differences of the times above. |
| `targets_with_binaries` | Release files named `ftlc-<arch>-<os>` or `ftlc-<arch>-<os>.wasm`. |
| `assets_added`, `assets_removed` | Release file names compared with the previous release. |
| `checksums_txt` | The lines of `checksums.txt` of the tag. |

### `consistency`: exact

One source of a fact checked against another. Each check is `true`, `false`, or `null` when one side is
missing.

| Field | Check |
| --- | --- |
| `version_header`, `version_header_is_tag` | `ftlc_public_version` in `src/version.h` equals the tag. |
| `changes_first_heading`, `changes_first_heading_is_tag` | The first `## <version> (<date>)` heading of upstream's notes names the tag. The notes are `docs/changes.md` up to 0.5.7 and one file per release in `docs/changes/` from 0.5.8 on, read here newest first. |
| `changes_date_is_commit_date_utc` | That heading's date equals the UTC date of the commit. `false` does not mean an error: the heading may be in local time. |
| `github_target_is_tag_commit` | GitHub's release points at the tag's commit. |
| `checksums_txt_matches_assets`, `binaries_not_in_checksums_txt` | Every line of `checksums.txt` equals GitHub's SHA-256 of the release file of that name; release binaries that have no line. |
| `binary_version_line`, `binary_version_line_names_tag` | `ftlc --version` prints `ftlc <tag> ...`. |
| `probed_binary_sha256`, `probed_binary_is_asset` | The compiler that was asked has the SHA-256 of the release file `ftlc-x64-linux`. |
| `warning_names_only_in_table`, `warning_names_only_in_help` | Names of the source's warning table against the names that `ftlc help warnings` lists. |
| `help_environment_names_not_read_in_source` | Environment variables named in the help that no `getenv` call of the source names. |

### `totals` and `size`: exact

`totals`: files, lines and bytes of the tag, in all and by subsystem. `size`: `git diff --numstat -M`
between the previous tag and this one: `files_changed`, `lines_added`, `lines_removed`, the same by
subsystem, `files_added`, `files_removed`, `files_renamed` (git's rename detection at its default
similarity) and the ten `largest` files by lines added plus removed.

The subsystem of a file is the first matching prefix of this fixed list:

| Subsystem | Prefix |
| --- | --- |
| `front-end` | `src/front/` |
| `optimizer` | `src/ir/` |
| `code-generators` | `src/arch/`, `src/backend/` |
| `object-formats` | `src/os/` |
| `driver` | `src/driver/` |
| `plugin-support` | `src/plugin/` |
| `support` | `src/support/` |
| `library-cxx` | `src/rt/prelude/` |
| `library-c-runtime` | `src/rt/` (the rest: `runtime/`, `os/`, `arch/`) |
| `training-programs` | `src/tools/train/` |
| `build-tools` | `src/tools/` (the rest) |
| `source-top` | `src/` (files directly in it) |
| `plugins` | `plugins/` |
| `docs` | `docs/` |
| `github` | `.github/` |
| `top-level` | everything else (`readme.md`, `LICENSE`, `checksums.txt`) |

### `command_line`

| Field | Label | How it is read |
| --- | --- | --- |
| `help.lines`, `help.lines_added`, `help.lines_removed`, `help.short_help` | exact, x64-linux only | Line difference of `ftlc help all` (and of `ftlc --help`) between the two compilers. The release's own version number in the text is replaced by `<version>` first, so that it alone is not a difference. |
| `help_options` | exact, x64-linux only | Words in the first column of `ftlc help all`: on lines that start with two spaces and `-`, the text up to the next two or more spaces; in it, words are taken while they start with `-`; a word that starts with `<` or `[` stays with the option before it (`-o <file>`). |
| `help_environment` | exact, x64-linux only | Upper-case names in the first column of `ftlc help all`. |
| `option_probe` | exact, x64-linux only | For each spelling of `candidate-options.txt`: exit status and first line of the error output of `ftlc -fsyntax-only tiny.c <option>` (`tiny.c` is `int main(void) { return 0; }`). `status_changed`: the exit status differs from the previous release. `message_changed`: same status, other first line. Options that need a value are tried without one, so their status is that of a missing value. The candidates are the option-like literals (below) that do not end in `=` or `,` and the entries of `accepted_f_options` without `*`, of every tag. |
| `accepted_f_options` | exact | The `accepted_f_options` table of `src/driver/main.cpp`: `-f` options the driver takes and that change nothing. `warns_changed`: the entry's second field (a warning is printed) changed. |
| `driver_option_literals` | approximate | Every string literal in `src/driver/*.cpp`, except `upgrade.cpp`, that matches `--?[A-Za-z][A-Za-z0-9_+.-]*[=,]?`. The driver compares its arguments with such literals; some of them are not options (parts of target names, values). Options the driver recognizes by other means are missed. |
| `environment_read` | approximate | The string literal that is the first argument of a call of a function whose name ends in `getenv`, anywhere in `src/`; the value says where the calls are: `compiler`, `library` (`src/rt/`, so read by the programs FTLC builds) or `tools` (`src/tools/`). A name passed through a variable is missed. |
| `environment_mentioned` | approximate | Other string literals of the form `FTLC_NAME` or `FTLC_NAME=` in `src/`. The source says nothing here about how they are used. |

### `diagnostics`

| Field | Label | How it is read |
| --- | --- | --- |
| `warnings` | exact | The `FTL_WARNINGS(X)` table of `src/support/diag.h`: `X(Identifier, "name", groups)`. `total`, `added`, `removed`: different `-W` names. `table_entries`, `ids_added`, `ids_removed`: entries (two entries can share a name). `group_changes`: an entry whose groups (`WDefault`, `WAll`, ...) changed. |
| `messages` | approximate | Calls of `fatal`, `error`, `soft_error`, `ce_error`, `option_error`, `usage`, `fail`, `type_fail`, `unsupported` (class `error`), `warning` (class `warning`), `diag_help`, `diag_label`, `diag_note`, `diag_note_at`, `diag_note_kind`, `diag_secondary`, `note` (class `note`) in `src/front/`, `src/ir/`, `src/arch/`, `src/backend/`, `src/os/`, `src/driver/`, `src/plugin/`, `src/support/` and the files directly in `src/`. Of each call, the first argument that has a string literal outside nested brackets is the format; all such literals of that argument are taken (adjacent literals joined). `calls`, `calls_with_text`: calls found, and those that gave a text. `added`, `removed`: by class and text. `reclassified`: the same text under another class. |

Limits of `messages`: a text built at run time is not seen, or is seen in pieces (`"'" + name + "' has no
VEX form"` gives `'` and `' has no VEX form`); a call that passes a variable gives nothing; a function
of the list that is something else in one file (a local `note`) is read all the same; texts printed by
other functions are missed; a literal that was in the source before, outside such a call, shows as added
when a call starts to use it. The texts are format strings, not what the user sees.

### `library`

| Field | Label | How it is read |
| --- | --- | --- |
| `header_probe.include_c`, `include_cxx` | exact, x64-linux only | For each name of `candidate-headers.txt`: `ftlc -E -P` (and `-E -P -x c++`) of a file with only `#include <name>` exits with status 0. `gained`, `lost`: compared with the previous release. |
| `header_probe.has_include_c`, `has_include_cxx` | exact, x64-linux only | `__has_include(<name>)` is true in a file preprocessed as C, as C++. |
| `header_probe.*.controls_accepted` | exact, x64-linux only | The same for made-up names (`zz-no-such-header.h` in every folder of the list, and `zz_no_such_header`). Where a control is accepted, the compiler accepts any name in that folder, and the answer for a real name there says nothing about the header's content. |
| `header_tables.known_system_header`, `cxx_standard_header` | exact | The string lists of the functions of these names in `src/front/preprocess.cpp`. They are for every target. |
| `prelude_section_names` | exact | Words on the `//@section`, `//@section-c` and `//@section-cr` lines of `src/rt/prelude/*.hpp`, without the words that start with `*`, `&`, `@` or `?`. They name the headers a part of the library text belongs to. |
| `runtime_functions` | approximate | In `src/rt/**/*.c` with comments removed: a name followed by `(...)` and `{` on a line that starts with an identifier other than `static`, `typedef`, `extern`, `struct`, `union`, `enum`. Per file; names with a leading underscore are counted (`underscore_added`, `underscore_removed`), others listed. A file is for one target or for all, so a name can be new for one target only. Functions of the C++ library and macros are not covered. |
| `identifiers` | approximate | Every identifier without a leading underscore in `src/rt/prelude/` (`cxx`) and in the rest of `src/rt/` (`c`): those that occur in this tag and not in the previous one, and the reverse. This is more than the names declared (parameters, locals), and it misses a name that the library already used anywhere. |

The candidate header names are: the two header tables, the `//@section` names, and every word that ends
in `.h` or `.hpp` in a string literal of `src/front/` or `src/driver/`, of every tag; without the names of
the compiler's own source files.

Names newly declared by the C++ library are not in the record: the library is one text cut into
sections, and telling a declaration from a use needs a C++ parser. `runtime_functions` and
`identifiers` are the two approximations that could be checked.

### `language`

| Field | Label | How it is read |
| --- | --- | --- |
| `predefined_macros.c`, `.cxx` | exact, x64-linux only | `ftlc -E -dM` of an empty `.c` and `.cpp` file, default options. `added`, `removed`, `changed` (same name, other replacement). A function-like macro's name includes its parameter list. |
| `feature_macro_table` | exact | The `cxx_feature_macros` table of `src/front/predef.cpp`, name and value as written. |
| `unsupported_features` | exact | The entries of `namespace Unsupported` in `src/front/unsupported.h`: identifier, text, and the alternative the error suggests. `changed`: same identifier, other text. |

Attributes and builtins have no table in the source (the answers of `__has_cpp_attribute` and
`__has_builtin` come from code), so the record has no list of them. Which targets a release supports is
in `release.targets_with_binaries` and in the help text; `src/targets.h` is covered only by the size of
its change.

### `docs`

| Field | Label | How it is read |
| --- | --- | --- |
| `changes_section.heading`, `.text` | exact | The section of upstream's notes at the tag (`docs/changes.md`, or `docs/changes/v<version>.md` from 0.5.8 on) whose heading names the tag, in full. |
| `changes_section.issue_references` | exact | The numbers written `#<n>` in that section. |
| `earlier_sections_changed`, `earlier_sections_removed` | exact | Sections of other versions whose text differs from the previous tag's file, or that are gone. |
| `files_changed` | exact | Per file under `docs/` and for `readme.md`: `git diff -U0` between the tags (no rename detection): status, lines added and removed, as counts and in full. |

### `training_programs`, `plugins`, `github_folder`: exact

`training_programs`: files of `src/tools/train/` added, removed, and changed (same name, other content).
`plugins`: the same for the files of `plugins/`, and its folders. `plugins.built_in` (exact, x64-linux
only): the lines `ftlc --plugins` prints. `github_folder.files_changed`: like `docs.files_changed`, for
`.github/` (the release workflow and the issue templates).

## Validation

Checked with tools that share no code with the record (`tools/record/checks/`: `git`, `grep`, `diff`,
and `git grep -F`), by hand on 0.5.1 to 0.5.2 (18 files), 0.5.2 to 0.5.3 (36 files) and 0.4.28 to 0.5.0
(187 files), and then by comparing the two outputs automatically on all 14 pairs of neighbouring releases:

- size, totals, files added and removed, warning table, `accepted_f_options`, `getenv` names, feature
  macro table, documentation line counts and upstream's section are equal to `git diff --shortstat`,
  `git diff --numstat`, `git ls-tree` and `grep` over `git show` on all 14 pairs; the header table, the
  `//@section` names, training programs, plugins and `.github` on the three pairs;
- help text and predefined macros are equal to `diff` of the stored outputs on all 14 pairs;
- message texts, all 14 pairs: every text listed as added occurs as a literal in the new tag, every text
  listed as removed does not; every one-line literal on a changed line that names one of the functions and
  occurs in one tag only is in the record. Two exceptions, both of the kinds named under *Limits*: in
  0.4.26 one text listed as added was already a literal in 0.4.25, outside a call of the functions; in
  0.5.6 one text built at run time is not in the record;
- runtime functions, three pairs: equal to the function-starting lines that `git diff` adds, apart from
  functions whose definition line changed but whose name was there before (which the record leaves out);
- identifiers, three pairs: every identifier listed as new has no whole-word occurrence in the old tag's
  files, apart from three that occur there only inside a string literal;
- option-like literals: the totals equal a `grep` count on three tags;
- option and header answers: repeated by hand for `-fprofile-values` (0.4.28, 0.5.0), `-mno-sse` (0.5.6,
  0.5.7), `__has_include(<linux/input.h>)` and two feature-test macros (0.5.4 to 0.5.7).

Running the scripts twice gives the same bytes, for the record and for the compiler answers.
