# FTLC 0.5.0

Released 2026-12-28, after 0.4.28. Unofficial record; upstream's own notes are quoted in the [scripted record](record.md) and linked below.

> **The source difference of this release has not been read.** This page has the scripted record, the issue
> examples that changed at this release, and upstream's notes. It does not list changes that nobody reported.

## Issue examples that changed at this release

From the [issue-by-release table](../../data/README.md): the example of each public issue, run on every released x64-linux compiler.
A timeline of this table was wrong or misleading for 6 of 60 issues read by hand.

**Behave as expected from 0.5.0 on (14):** [#115](https://github.com/rysana-os/ftlc/issues/115), [#181](https://github.com/rysana-os/ftlc/issues/181), [#215](https://github.com/rysana-os/ftlc/issues/215), [#254](https://github.com/rysana-os/ftlc/issues/254), [#258](https://github.com/rysana-os/ftlc/issues/258), [#285](https://github.com/rysana-os/ftlc/issues/285), [#299](https://github.com/rysana-os/ftlc/issues/299), [#305](https://github.com/rysana-os/ftlc/issues/305), [#313](https://github.com/rysana-os/ftlc/issues/313), [#390](https://github.com/rysana-os/ftlc/issues/390), [#613](https://github.com/rysana-os/ftlc/issues/613), [#796](https://github.com/rysana-os/ftlc/issues/796), [#834](https://github.com/rysana-os/ftlc/issues/834), [#871](https://github.com/rysana-os/ftlc/issues/871)

**Worked before and differ from 0.5.0 on (4), each read by hand:**

- [#880](https://github.com/rysana-os/ftlc/issues/880). As expected again from 0.5.1. Only 0.5.0 differs: the program exits 1 and the second command ends with an internal compiler error. Releases up to 0.4.28 and from 0.5.1 on build both and exit 0. This agrees with the report's title and with the maintainer's comment, which names 0.5.1 for the fix.
- [#1032](https://github.com/rysana-os/ftlc/issues/1032). As expected again from 0.5.7. The example prints 'invalid=0' up to 0.4.28, 'invalid=1' from 0.5.0 to 0.5.6, and 'invalid=0' again on 0.5.7, where upstream's notes name the issue. The report says the same for the releases it tried (0.4.28, 0.5.3, 0.5.4).
- [#1201](https://github.com/rysana-os/ftlc/issues/1201). As expected again from 0.5.7. The example builds up to 0.4.28, shows the reported error from 0.5.0 to 0.5.6, and builds again on 0.5.7. The report (for a64-macos) says 0.4.25 compiles it and 0.5.4 and 0.5.5 do not; the same shows on x64-linux. The issue is open and upstream's notes for 0.5.7 do not name it.
- [#1389](https://github.com/rysana-os/ftlc/issues/1389). Still differs on 0.5.7. The example builds up to 0.4.28 and shows the reported error from 0.5.0 to 0.5.7; gcc and clang build it. The report names 0.5.5 and 0.5.6 only; the measurement adds that earlier releases accepted this order of the two calls.

## More

- [Scripted record](record.md): release files, size of the change, options, warnings, headers, and upstream's notes in full.
- Upstream: [release](https://github.com/rysana-os/ftlc/releases/tag/0.5.0), [source at the tag](https://github.com/rysana-os/ftlc/tree/0.5.0), [difference to 0.4.28](https://github.com/rysana-os/ftlc/compare/0.4.28...0.5.0).
