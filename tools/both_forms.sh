#!/usr/bin/env bash
# both_forms.sh [--sabotage] [ROUTE...]: plays routes with the game's structs in their checked form (build/) and in the plain one
# (build-plain/: a field is a plain member, `-DGT_PLAIN_MEMORY=ON`) and compares what each leaves: the memory at seven moments, a picture every
# 120 frames, the files it read and what it saved. The checked form runs twice, so that what is not repeatable shows as that and not as a
# difference of the plain form. --sabotage gives the plain form another start time: it must be told apart.
# Both builds must be there. Not a real-time gate: the runs are uncapped and their clock is fixed. Exit 1 if anything differs.
set -u
cd "$(dirname "$0")/.." || exit 2
clock=1262304000; other=$clock
[ "${1:-}" = --sabotage ] && { other=$((clock + 86400)); shift; }
routes=("$@"); [ ${#routes[@]} -eq 0 ] && routes=(race garage save_garage)
for b in build build-plain; do [ -x $b/gt_native ] || { echo "$b/gt_native is not there: build both forms first"; exit 2; }; done
grep -q '^GT_PLAIN_MEMORY:BOOL=ON' build-plain/CMakeCache.txt || { echo "build-plain is not the plain form"; exit 2; }
# On the disk: a dump in /tmp is memory, and counts in the limit of the slice (3 GB of old dumps slowed the runs down until they stopped).
out=$(mktemp -d "$PWD/build-plain/both-forms.XXXXXX"); echo "logs and dumps: $out"

play() { # NAME BUILD CLOCK ROUTE
    local d=$out/$1.$4
    mkdir -p "$d/save"
    case $4 in save_*) cp -rL game_files/UCES01245-GAMEDAT "$d/save/" ;; esac
    GT_SAVEDATA_DIR=$d/save GT_FIXED_CLOCK=$3 GT_IO_LOG=1 GT_PAD_LOG=1 GT_FRAME_DUMP=$d/frames GT_FRAME_EVERY=120 \
        GT_RAM_DUMP=$d/ram:3000,6000,9000,12000,15000,18000,20000 LCS_UNCAPPED=1 GT_PAD_EXIT_AFTER=1800 GT_PAD_FILE=config/pad_routes/$4.pad \
        systemd-run --user --scope --quiet --slice=gt-heavy.slice -- timeout 700 "$2/gt_native" --max-seconds 650 --decomp on > "$d/log" 2>&1
    echo "$? $(grep -ac '\[pad\] script done' "$d/log")" > "$d/end"
}

differ() { # ROUTE NAME: what differs from the first run of the checked form
    local a=$out/first.$1 b=$out/$2.$1 f
    { (cd "$a" && find ram frames save -type f) ; (cd "$b" && find ram frames save -type f); } 2> /dev/null | sort -u | while read -r f; do
        cmp -s "$a/$f" "$b/$f" || echo "$f"
    done
    diff <(grep -a '\[io\]' "$a/log") <(grep -a '\[io\]' "$b/log") > /dev/null || echo "the files it read"
}

running() { jobs -rp | wc -l; }
for route in "${routes[@]}"; do
    for run in "first build $clock" "second build $clock" "plain build-plain $other"; do
        while [ "$(running)" -ge "${GT_FORMS_JOBS:-6}" ]; do wait -n; done
        read -r name tree start <<< "$run"
        play "$name" "$tree" "$start" "$route" &
    done
done
wait

bad=0
for route in "${routes[@]}"; do
    for name in first second plain; do
        [ "$(cat "$out/$name.$route/end")" = "0 1" ] || { echo "$route $name: did not reach its end ($(cat "$out/$name.$route/end"))"; bad=1; }
    done
    files=$(cd "$out/first.$route" && find ram frames save -type f 2> /dev/null | wc -l)
    [ "$files" -gt 10 ] || { echo "$route: only $files files to compare"; bad=1; }
    again=$(differ "$route" second); plain=$(differ "$route" plain)
    echo "$route: $files files, $(grep -c . <<< "$again") differ between two runs of the checked form, $(grep -c . <<< "$plain") in the plain one"
    [ -z "$again$plain" ] || { printf '%s\n' "$again" "$plain" | grep . | head -n 6 | sed 's/^/    /'; bad=1; }
done
[ $bad = 0 ] && echo "both forms: the same" || echo "both forms: DIFFERENT"
exit $bad
