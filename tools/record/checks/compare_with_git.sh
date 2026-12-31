#!/bin/bash
# Independent checks of the record with git, grep and diff only (none of the record's own Python code).
# compare_with_git.sh <upstream> <repo> <old> <new>
U=$1; R=$2; A=$3; B=$4
g() { git -C "$U" "$@"; }
j() { python3 -c "import json,sys; d=json.load(open('$R/data/releases.json')); r=[x for x in d['releases'] if x['version']=='$B'][0]; print(eval(sys.argv[1]))" "$1"; }
echo "=== $A -> $B"
echo "[size] git: $(g diff --shortstat -M $A $B)"
echo "[size] rec: $(j "(r['size']['files_changed'], r['size']['lines_added'], r['size']['lines_removed'])")"
for pre in src/front/ src/ir/ src/rt/prelude/ src/driver/ docs/ plugins/; do
  echo "[size] $pre git: $(g diff --numstat $A $B -- $pre | awk '{a+=$1; r+=$2; n++} END {print n+0, a+0, r+0}')"
done
echo "[size] rec by subsystem: $(j "[(b['subsystem'], b['files_changed'], b['lines_added'], b['lines_removed']) for b in r['size']['by_subsystem'] if b['subsystem'] in ('front-end','optimizer','library-cxx','driver','docs','plugins')]")"
echo "[size] added git: $(g diff --diff-filter=A --name-only $A $B | wc -l) removed: $(g diff --diff-filter=D --name-only $A $B | wc -l) rec: $(j "(len(r['size']['files_added']), len(r['size']['files_removed']), len(r['size']['files_renamed']))")"
echo "[totals] git files: $(g ls-tree -r --name-only $B | wc -l) lines: $(g grep -c '' $B | awk -F: '{s+=$NF} END {print s}') rec: $(j "(r['totals']['files'], r['totals']['lines'])")"
for T in $A $B; do
  echo "[warn] $T grep entries: $(g show $T:src/support/diag.h | grep -c '^    X([A-Za-z0-9]*, "') names: $(g show $T:src/support/diag.h | grep -o '^    X([A-Za-z0-9]*, "[^"]*"' | sed 's/.*"\(.*\)"/\1/' | sort -u | wc -l)"
done
echo "[warn] rec: $(j "(r['diagnostics']['warnings']['table_entries'], r['diagnostics']['warnings']['total'], r['diagnostics']['warnings']['added'], r['diagnostics']['warnings']['removed'])")"
echo "[warn] grep diff: $(diff <(g show $A:src/support/diag.h | grep -o '^    X([A-Za-z0-9]*, "[^"]*"' | sed 's/.*"\(.*\)"/\1/' | sort -u) <(g show $B:src/support/diag.h | grep -o '^    X([A-Za-z0-9]*, "[^"]*"' | sed 's/.*"\(.*\)"/\1/' | sort -u) | grep '^[<>]' | tr '\n' ' ')"
fopt() { g show $1:src/driver/main.cpp | sed -n '/^constexpr AcceptedOption accepted_f_options\[\] = {/,/^};/p' | grep -o '{"-f[^"]*"' | sed 's/{"//; s/"//' | sort; }
echo "[fopt] grep $A: $(fopt $A | wc -l) $B: $(fopt $B | wc -l) diff: $(diff <(fopt $A) <(fopt $B) | grep '^[<>]' | tr '\n' ' ')"
echo "[fopt] rec: $(j "(r['command_line']['accepted_f_options']['total'], r['command_line']['accepted_f_options']['added'], r['command_line']['accepted_f_options']['removed'])")"
env() { g grep -h -o -E 'getenv\("[A-Za-z_0-9]+"' $1 -- src | sed 's/getenv("//; s/"//' | sort -u; }
echo "[env] grep $A: $(env $A | wc -l) $B: $(env $B | wc -l) diff: $(diff <(env $A) <(env $B) | grep '^[<>]' | tr '\n' ' ')"
echo "[env] rec: $(j "(r['command_line']['environment_read']['total'], [x['name'] for x in r['command_line']['environment_read']['added']], [x['name'] for x in r['command_line']['environment_read']['removed']])")"
echo "[help] diff lines (version line apart): $(diff <(sed "s/$A/<version>/g" $R/data/record/probes/$A/help-all.txt) <(sed "s/$B/<version>/g" $R/data/record/probes/$B/help-all.txt) | grep -c '^>') added, $(diff <(sed "s/$A/<version>/g" $R/data/record/probes/$A/help-all.txt) <(sed "s/$B/<version>/g" $R/data/record/probes/$B/help-all.txt) | grep -c '^<') removed; rec: $(j "(len(r['command_line']['help']['lines_added']), len(r['command_line']['help']['lines_removed']))")"
for L in c cxx; do
  echo "[predef $L] diff: > $(diff $R/data/record/probes/$A/predefined-$L.txt $R/data/record/probes/$B/predefined-$L.txt | grep -c '^>') < $(diff $R/data/record/probes/$A/predefined-$L.txt $R/data/record/probes/$B/predefined-$L.txt | grep -c '^<'); rec added/removed/changed: $(j "(len(r['language']['predefined_macros']['$L']['added']), len(r['language']['predefined_macros']['$L']['removed']), len(r['language']['predefined_macros']['$L']['changed']))") (diff '>' = added + changed, '<' = removed + changed)"
done
fm() { g show $1:src/front/predef.cpp | sed -n '/cxx_feature_macros\[\] = {/,/^LexOptions/p' | grep -o '{"[A-Za-z_0-9]*", [0-9]*}' | sort; }
echo "[fm] grep $A: $(fm $A | wc -l) $B: $(fm $B | wc -l) diff: > $(diff <(fm $A) <(fm $B) | grep -c '^>') < $(diff <(fm $A) <(fm $B) | grep -c '^<'); rec: $(j "(r['language']['feature_macro_table']['total'], len(r['language']['feature_macro_table']['added']), len(r['language']['feature_macro_table']['removed']), len(r['language']['feature_macro_table']['changed']))")"
echo "[unsup] rec: $(j "(r['language']['unsupported_features']['total'], [u['id'] for u in r['language']['unsupported_features']['added']], [u['id'] for u in r['language']['unsupported_features']['removed']])") git diff lines of unsupported.h: $(g diff --numstat $A $B -- src/front/unsupported.h | tr '\t' ' ')"
echo "[hdr] git diff of known_system_header region: $(diff <(g show $A:src/front/preprocess.cpp | sed -n '/^static bool known_system_header/,/return any_of/p' | grep -o '"[^"]*"' | sort) <(g show $B:src/front/preprocess.cpp | sed -n '/^static bool known_system_header/,/return any_of/p' | grep -o '"[^"]*"' | sort) | grep '^[<>]' | tr '\n' ' '); rec: $(j "(r['library']['header_tables']['known_system_header'])")"
echo "[sect] grep diff: $(diff <(g grep -h '^//@section' $A -- src/rt/prelude | tr ' ' '\n' | grep -v '^//@\|^[*&@?]' | sort -u) <(g grep -h '^//@section' $B -- src/rt/prelude | tr ' ' '\n' | grep -v '^//@\|^[*&@?]' | sort -u) | grep '^[<>]' | tr '\n' ' '); rec: $(j "(r['library']['prelude_section_names'])")"
echo "[has_include] rec gained C: $(j "r['library']['header_probe']['has_include_c']['gained']")"
echo "[docs] git: $(g diff --numstat $A $B -- docs readme.md | awk '{printf "%s +%s -%s; ", $3, $1, $2}')"
echo "[docs] rec: $(j "'; '.join('%s +%d -%d' % (f['path'], f['added'], f['removed']) for f in r['docs']['files_changed'])")"
echo "[changes] section equal to file text: $(diff <({ g show $B:docs/changes.md 2>/dev/null || g show $B:docs/changes/v$B.md; } | awk -v v="## $B " 'index($0, v)==1 {on=1; next} /^## / {on=0} on' | sed -e :a -e '/^\n*$/{$d;N;ba' -e '}' | sed '/./,$!d') <(j "r['docs']['changes_section']['text']") > /dev/null && echo yes || echo NO)"
echo "[train/plugins/.github] git: $(g diff --name-status $A $B -- src/tools/train plugins .github | tr '\t\n' ' ;')"
echo "[train/plugins] rec: $(j "(r['training_programs']['added'], r['training_programs']['changed'], r['plugins']['added'], r['plugins']['changed'], [f['path'] for f in r['github_folder']['files_changed']])")"
echo "[rtfunc] git added lines that start a function in src/rt/**/*.c: $(g diff -U0 $A $B -- 'src/rt/*.c' | grep -E '^\+[A-Za-z_][^;=]*\) *\{' | grep -v -E '^\+(static|typedef) ' | sed -E 's/\(.*//; s/.*[ *]//' | grep -v '^_' | sort -u | tr '\n' ' ')"
echo "[rtfunc] rec added: $(j "sorted(set(n for f in r['library']['runtime_functions']['files'] for n in f['added']))")"
echo "[msgs] rec +$(j "len(r['diagnostics']['messages']['added'])") -$(j "len(r['diagnostics']['messages']['removed'])"); git diff lines naming an emitter with a literal: +$(g diff -U0 $A $B -- src/front src/ir src/arch src/backend src/os src/driver src/plugin src/support | grep -c -E '^\+.*\b(fatal|error|soft_error|ce_error|option_error|usage|fail|type_fail|unsupported|warning|diag_help|diag_label|diag_note|diag_note_at|diag_note_kind|diag_secondary|note)\(.*"') -$(g diff -U0 $A $B -- src/front src/ir src/arch src/backend src/os src/driver src/plugin src/support | grep -c -E '^-.*\b(fatal|error|soft_error|ce_error|option_error|usage|fail|type_fail|unsupported|warning|diag_help|diag_label|diag_note|diag_note_at|diag_note_kind|diag_secondary|note)\(.*"')"
