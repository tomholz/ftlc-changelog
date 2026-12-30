#!/bin/bash
# box.sh <cell-folder> <command...>
# The sandbox for running issue examples. The examples are text written by strangers: nothing from an issue is ever
# run outside this script.
#
# Inside: no network, own process and user space, the whole system read-only, empty /tmp, /home, /run and /var/tmp;
# of the outside only the cell folder is writable and the release binaries are readable.
# Limits: 8 GB of address space, 120 s of CPU per process, 1 GB per file, no core files, 90 s on the clock for the
# whole command (BOX_SECONDS). One boxed command runs at a time on the machine: later callers wait for the lock, and
# the 90 s start when their turn comes.
#
# Environment:
#   FTLC_WORK  work folder; the cell folder must lie under $FTLC_WORK/run/
#   FTLC_BIN   folder with the release binaries (FTLC_BIN/<version>/ftlc); default $FTLC_WORK/bin
# Needs bubblewrap (bwrap), flock and timeout. Exit code: the command's; 124 on timeout; 97 when the box refuses.
set -u
W=$(realpath -- "${FTLC_WORK:?box.sh: set FTLC_WORK to the work folder}") || exit 97
B=$(realpath -- "${FTLC_BIN:-$W/bin}") || exit 97
[ $# -ge 2 ] || { echo "usage: box.sh <cell-folder> <command...>" >&2; exit 97; }
d=$(realpath -- "$1") || exit 97; shift
case "$d" in "$W"/run/?*) ;; *) echo "box.sh: the cell folder must be under \$FTLC_WORK/run" >&2; exit 97;; esac
[ -d "$d" ] || { echo "box.sh: no such folder: $d" >&2; exit 97; }
[ -d "$B" ] || { echo "box.sh: no such folder: $B" >&2; exit 97; }
ulimit -v 8000000 -t 120 -f 1000000 -c 0
exec flock -o "$W/.box.lock" timeout -k 2 "${BOX_SECONDS:-90}" bwrap --unshare-all --die-with-parent --new-session \
  --ro-bind / / --dev /dev --proc /proc --tmpfs /tmp --tmpfs /home --tmpfs /run --tmpfs /var/tmp \
  --ro-bind "$B" "$B" --bind "$d" "$d" --chdir "$d" \
  --clearenv --setenv HOME "$d" --setenv PATH /usr/bin:/usr/sbin --setenv LANG C.UTF-8 \
  --setenv FTLC_NOCACHE 1 --setenv FTLC_JOBS "${BOX_JOBS:-4}" "$@"
