# Readings of the source differences

For each release listed here, the source difference to the previous release was cut into slices of about 600
changed lines and each slice was read by an AI agent that did not see upstream's notes, the issue tracker or the
other readers' work. The instructions the readers were given are in
[`tools/notes/READER.md`](../tools/notes/READER.md).

Per release:

- `manifest.json`: every hunk of the difference with an id, its file and position, and the slice it is in
  (made by `tools/notes/slices.py`; the slices themselves are not stored, the script reproduces them from the
  upstream repository).
- `slice-NN.entries.json`: the reader's entries. Each cites the hunks it rests on, says how it is known
  (`tested`, `read`, `guess`), and carries the results of its tests on the two released x64-linux compilers
  and on GCC and Clang.
- `tests/`: the readers' test programs, also those that showed no difference.
- `rerun.txt`: the result of running every test a second time, independently of the reader
  (`tools/notes/verify.py`), with every test whose result was not the recorded one.

- `libcxx.json`: every C++ test run once more with Clang and libc++ (`tools/notes/refrun.py`), and whether
  libc++ gives GCC's result and the new release's. The readers' GCC and Clang both used libstdc++.
- `later.json`: every test whose result at the entry's release was not GCC's, run with the latest release at
  the time of writing (`tools/notes/later.py`): is the difference still there?

These are the readers' raw entries. They are not merged across slices, and they are not compared with
upstream's notes or with the issue table; a change that looks like a new difference from GCC and Clang here may
be one that upstream announces as intended. The pages under `releases/` are where that comparison is made
(`releases/<release>/changes.json` names the entries each change rests on).

Read so far: 0.4.23 to 0.4.28, 0.5.1 to 0.5.4 and 0.5.7. Not read: 0.5.0, 0.5.5, 0.5.6.

Limits: only the x64-linux compilers could be run; speed changes were not timed; GCC and Clang used the same C
and C++ libraries (glibc, libstdc++), so for library behaviour they are one reference, not two. `libcxx.json`
adds a second C++ library; the libc++ used lacks `std::chrono::parse`, `<syncstream>` and `<spanstream>`.
