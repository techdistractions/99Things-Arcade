#!/bin/bash
set -u
cd "$(dirname "$0")"
root=$(mktemp -d); trap 'rm -rf "$root"' EXIT
export root SRC="$PWD"
run(){ n=$1; d="$root/$n"; mkdir -p "$d"; cd "$SRC"; extra=(game.c match.c scatter.c); case "$n" in test_stats155) extra=();; test_vorbis) extra=(stb_vorbis.c);; test_save145_win) echo "SKIP $n (Windows only)" > "$d/result"; return;; esac
if cc -std=gnu11 -O1 "$n.c" "${extra[@]}" -lm -o "$d/test" > "$d/log" 2>&1; then
ln -s "$SRC/MUSIC" "$d/MUSIC"; ln -s "$SRC/AUDIO" "$d/AUDIO"; (cd "$d"; timeout 60 ./test) >> "$d/log" 2>&1; rc=$?; if [ "$rc" = 0 ]; then echo "PASS $n" > "$d/result"; else echo "FAIL $n runtime $rc" > "$d/result"; fi
else echo "FAIL $n compile" > "$d/result"; fi
}
export -f run
printf '%s\n' test*.c | sed 's/\.c$//' | xargs -P 12 -n 1 bash -c 'run "$0"'
for d in "$root"/*; do cat "$d/result"; if grep -q '^FAIL' "$d/result"; then tail -12 "$d/log"; fi; done
