# Corrections

Corrections to the record are listed here, newest first, with the change or issue they concern and what was wrong.

- 2026-12-30, issue #1288 (`data/reviews.json`, `data/issues.jsonl`): the hand check said that releases up to
  0.5.4 did not know `__VA_OPT__` at all. A reader's test for 0.5.5 shows that 0.5.4 expands a plain
  `__VA_OPT__` and left only a nested one as text. The note was reworded; its finding (the timeline is
  misleading) stands. Found by the editor of 0.5.5 when the sources were joined.
