#!/usr/bin/env python3
"""Second opinion on the message texts: for every text the record lists as added (removed), count the
places where the literal occurs as written in the compiler source of the old and of the new tag, using
`git grep -F` on the raw files (no tokenizer). Expected: added texts 0 times in the old tag and at least
once in the new; removed texts the other way round. Also the reverse: literals on diff lines that name
an emitter and are in no source line of the other tag must be in the record.
compare_messages.py <upstream> <repo> <old> <new>"""
import json, re, subprocess, sys
U, R, A, B = sys.argv[1:5]
DIRS = ["src/front", "src/ir", "src/arch", "src/backend", "src/os", "src/driver", "src/plugin", "src/support", "src/targets.h", "src/unity.cpp"]
def c_escape(s):
    return s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t")
def count(tag, lit):
    r = subprocess.run(["git", "-C", U, "grep", "-c", "-F", "-e", lit, tag, "--"] + DIRS, stdout=subprocess.PIPE, text=True)
    return sum(int(l.rsplit(":", 1)[1]) for l in r.stdout.splitlines())
rec = [x for x in json.load(open(R + "/data/releases.json"))["releases"] if x["version"] == B][0]["diagnostics"]["messages"]
bad = 0; partial = 0
for kind, old_want_zero in (("added", True), ("removed", False)):
    for m in rec[kind]:
        lit = c_escape(m["text"])
        a, b = count(A, '"' + lit + '"'), count(B, '"' + lit + '"')
        if a == 0 and b == 0:
            partial += 1   # written as several adjacent literals: compare the first 25 characters
            lit = lit[:25]
            a, b = count(A, '"' + lit), count(B, '"' + lit)
        ok = (a == 0 and b > 0) if old_want_zero else (a > 0 and b == 0)
        if not ok:
            bad += 1
            print("  CHECK %s: %r old=%d new=%d" % (kind, m["text"][:90], a, b))
print("%s -> %s: %d added, %d removed texts checked; %d compared by prefix; %d need a look" % (A, B, len(rec["added"]), len(rec["removed"]), partial, bad))
# reverse direction
EM = r"\b(fatal|error|soft_error|ce_error|option_error|usage|fail|type_fail|unsupported|warning|diag_help|diag_label|diag_note|diag_note_at|diag_note_kind|diag_secondary|note)\("
diff = subprocess.run(["git", "-C", U, "diff", "-U0", A, B, "--"] + DIRS, stdout=subprocess.PIPE, text=True).stdout
known = {"added": {c_escape(m["text"]) for m in rec["added"]}, "removed": {c_escape(m["text"]) for m in rec["removed"]}}
miss = 0; seen = 0
for line in diff.splitlines():
    if line[:1] not in "+-" or line[:3] in ("+++", "---"): continue
    m = re.search(EM + r'[^"]*"((?:[^"\\]|\\.)*)"', line)
    if not m: continue
    lit = m.group(2); kind = "added" if line[0] == "+" else "removed"; other = A if line[0] == "+" else B
    if count(other, '"' + lit + '"') > 0: continue   # the text is in the other tag too: moved or edited around
    seen += 1
    if not any(k == lit or k.startswith(lit) for k in known[kind]):
        miss += 1
        print("  NOT IN RECORD (%s): %s" % (kind, line[:160]))
print("%s -> %s: %d one-line emitter literals on diff lines are in one tag only; %d of them are not in the record" % (A, B, seen, miss))
