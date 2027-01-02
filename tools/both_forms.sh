#!/usr/bin/env bash
# both_forms.sh [--sabotage] [ROUTE...]: plays routes with the game's structs in their checked form (build/) and in the plain one
# (build-plain/: a field is a plain member, `-DGT_PLAIN_MEMORY=ON`) and compares what each leaves: the memory every 1500 vblanks, a picture every
# 120 frames, the sound of each channel, the files it read, what it saved, the calls to the system of the PSP, in their order, the turns of the threads (tools/turns_compare.py), and every list of commands
# that it gave to the graphics chip, word for word (host/list_log.hpp). When a route differs the checked form plays it once more, so that what is not repeatable shows as
# that and not as a difference of the plain form. --sabotage gives the plain form the same script with its first press half a second later: it must be told apart.
# The plain form keeps the local variables of the functions in this program's own stack, so the emulated stacks are left out of its comparison
# (tools/compare_memory.py); everything else in the memory has to be equal.
# (Another start time, the first sabotage, changes nothing in these routes; it looked detected because the plain form crashed. So a run that
# does not reach its end is now its own result, never a difference.)
# GT_FORMS_PLAIN=DIR and GT_FORMS_CHECKED=DIR compare other builds: build-based, or both with -DGT_FRAME_PATTERN=ON. Those fill every new frame with the
# byte of the environment (GT_FRAME_PATTERN=0x5A), so a variable that the game reads before it writes it has one value in both forms and any difference
# left is a mistake of ours. Without it such a variable differs by itself: last bits of a coordinate, the unused half of a word.
# GT_FORMS_CHANGE=1 says that GT_FORMS_CHECKED is the build before a change and GT_FORMS_PLAIN the one after it, both of one form: with two checked ones
# the whole memory has to be equal, the stacks too, and it needs no pattern. Two plain ones also differ in the addresses of variables that the game keeps in its
# memory, which are in the stack of each program (16 bytes of distance when a frame grows).
# GT_FORMS_PROGRAM=gt_play plays with the graphics card (without a window, no picture left out) and compares also what the card gets for each picture: its
# draws, vertices and indices (host/draw_log.hpp). It draws in the thread of the game (LCS_GE_ASYNC=0): with the other thread, a texture that the game changes
# while it is being drawn is read before or after, and two runs of one program differ. It needs a computer with the card; gt_native, the default, draws with the renderer in software.
# GT_FORMS_DIRECT=1, with it and with GT_FORMS_CHANGE=1, plays the second one without lists of commands ([Rendering] Direct=true): what the card gets has to be the
# same as with them, and the memory too, except where the lists would be.
# GT_FORMS_SKIP=every:N leaves out one picture of each N, as a slow computer does (GT_FRAMESKIP).
# GT_FORMS_RUNNER="COMMAND ARGUMENTS" starts the second program through a command: qemu-aarch64 for one built for 64-bit ARM.
# GT_FORMS_JOBS=N runs at once (6) and GT_FORMS_SECONDS=N for each (1200): with more runs than cores each one needs longer.
# GT_FORMS_CALLS=N calls to the system are written (40 million). A run that makes more counts as different, and says so.
# Both builds must be there. Not a real-time gate: the runs are uncapped and their clock is fixed. Exit 1 if anything differs, 3 if a run did not reach its end.
set -u
cd "$(dirname "$0")/.." || exit 2
late=0
[ "${1:-}" = --sabotage ] && { late=30; shift; }
routes=("$@"); [ ${#routes[@]} -eq 0 ] && routes=(race garage save_garage)
seconds=${GT_FORMS_SECONDS:-1200}
calls=${GT_FORMS_CALLS:-40000000}  # a route makes 10 to 13 million calls to the system
native=${GT_FORMS_PLAIN:-build-plain}; checked=${GT_FORMS_CHECKED:-build}; program=${GT_FORMS_PROGRAM:-gt_native}
for b in "$checked" "$native"; do [ -x $b/$program ] || { echo "$b/$program is not there: build both forms first"; exit 2; }; done
is_plain() { grep -q '^GT_PLAIN_MEMORY:BOOL=ON' "$1/CMakeCache.txt" 2> /dev/null; }
form=plain; direct=${GT_FORMS_DIRECT:-}
[ -z "$direct" ] || [ "$program" = gt_play ] || { echo "GT_FORMS_DIRECT needs GT_FORMS_PROGRAM=gt_play"; exit 2; }
if [ -n "${GT_FORMS_CHANGE:-}" ]; then
    is_plain "$native" || form=checked
    is_plain "$checked" && other=plain || other=checked
    [ $form = $other ] || { echo "$checked and $native are not of the same form"; exit 2; }
else
    is_plain "$native" || { echo "$native is not the plain form"; exit 2; }
fi
# On the disk: a dump in /tmp is memory, and counts in the limit of the slice (3 GB of old dumps slowed the runs down until they stopped).
out=$(mktemp -d "$PWD/$native/both-forms.XXXXXX"); echo "logs and dumps: $out"

play() { # NAME BUILD LATE ROUTE: the first press of the script LATE vblanks later
    local d=$out/$1.$4
    mkdir -p "$d/save"
    awk -F: -v OFS=: -v late="$3" '!done && /^[0-9]+:/ { $1 += late; done = 1 } 1' "config/pad_routes/$4.pad" > "$d/script.pad"
    [ "$4" != race ] || echo ",600:CROSS:2400" >> "$d/script.pad"  # the route ends at the start of the race: here the car also drives
    case $4 in save_* | perf_*) cp -rL game_files/UCES01245-GAMEDAT "$d/save/" ;; esac
    local card=() runner=() lists=$d/lists
    [ "$1" != plain ] || read -ra runner <<< "${GT_FORMS_RUNNER:-}"
    if [ "$program" = gt_play ]; then
        printf '[Rendering]\nBackend=Vulkan\nNativeGE=true\nInternalResolutionMode=Scale\nInternalScale=1\n' > "$d/card.ini"
        if [ -n "$direct" ] && [ "$1" = plain ]; then echo Direct=true; lists=; else echo Direct=false; fi >> "$d/card.ini"
        card=(env SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy PSPRECOMP_CONFIG="$d/card.ini" GT_NO_MODS=1 GT_FRAMESKIP="${GT_FORMS_SKIP:-0}" GT_GPU_NO_DROP=1 LCS_GE_ASYNC=0 GT_DRAW_LOG="$d/draws")
    fi
    GT_SAVEDATA_DIR=$d/save GT_FIXED_CLOCK=1262304000 GT_IO_LOG=1 GT_SCHED_LOG=1 GT_PAD_LOG=1 GT_FRAME_DUMP=$d/frames GT_FRAME_EVERY=120 GT_AUDIO_DUMP=$d/audio GT_LIST_LOG=$lists \
        GT_RAM_DUMP=$d/ram:$(seq -s, 3000 1500 27000) LCS_UNCAPPED=1 GT_PAD_EXIT_AFTER=1800 GT_PAD_FILE=$d/script.pad \
        systemd-run --user --scope --quiet --slice=gt-heavy.slice -- timeout $((seconds + 100)) "${card[@]}" "${runner[@]}" "$2/$program" --max-seconds "$seconds" --trace "$d/trace" --trace-limit "$calls" --decomp on > "$d/log" 2>&1
    echo "$? $(grep -ac '\[pad\] script done' "$d/log")" > "$d/end"
}

differ_by_line() { # FILE FILE WHAT ONE: records with a line for each list or picture, "NUMBER vblank VBLANK …": the first line that differs
    if [ ! -s "$1" ] || [ ! -s "$2" ]; then echo "$3: none was written"; return; fi
    awk -v what="$3" -v one="$4" 'NR == FNR { first[FNR] = $0; lines = FNR; next }
         FNR <= lines && first[FNR] != $0 { if (!bad++) { split($0, word, " "); name = one " " word[1] ", of vblank " word[3] } }
         END { if (FNR != lines) print what ": " lines " and " FNR
               if (bad) print what ": the first is " name " (" bad " of " lines " differ)" }' "$1" "$2"
}

differ() { # ROUTE NAME: what differs from the first run of the checked form
    local a=$out/first.$1 b=$out/$2.$1 f what n without=
    [ -z "$direct" ] || [ "$2" != plain ] || without=1
    [ -n "$without" ] || differ_by_line "$a/lists" "$b/lists" "the lists of commands" list
    [ "$program" != gt_play ] || differ_by_line "$a/draws" "$b/draws" "the pictures of the graphics card" picture
    { (cd "$a" && find ram frames audio save -type f) ; (cd "$b" && find ram frames audio save -type f); } 2> /dev/null | sort -u | while read -r f; do
        cmp -s "$a/$f" "$b/$f" && continue
        case $2:$form$without:$f in plain:*1:ram/lists_*) continue ;; plain:plain*:ram/ram_*.bin | plain:checked1:ram/ram_*.bin)
            n=${f#ram/ram_}; n=${n%.bin}
            local stacks=$a/ram/stacks_$n.txt lists=()
            [ $form = plain ] || stacks=/dev/null  # they are in the memory of both
            [ -z "$without" ] || lists=(--lists "$b/ram/lists_$n.txt")
            what=$("${GT_PYTHON:-.venv/bin/python}" -m tools.compare_memory "$a/$f" "$b/$f" "$stacks" "${lists[@]}" 2>&1) && continue
            echo "$f: $(tail -n 1 <<< "$what")"; continue ;;
        esac
        echo "$f"
    done
    what=$("${GT_PYTHON:-.venv/bin/python}" -m tools.turns_compare "$a/log" "$b/log" 2>&1) || echo "the turns of the threads: $(tr -s ' \n' ' ' <<< "$what")"
    diff <(grep -a '\[io\]' "$a/log") <(grep -a '\[io\]' "$b/log") > /dev/null || echo "the files it read"
    for f in "$a" "$b"; do
        what=$(sed -n 's/^Traced \([0-9]*\) import calls.*/\1/p' "$f/log"); n=$(wc -l < "$f/trace")
        [ "$n" = "$what" ] || echo "${f##*/}: only $n of its ${what:-?} calls to the system were written (GT_FORMS_CALLS=$calls)"
    done
    what=$(cmp "$a/trace" "$b/trace" 2>&1) || echo "the calls to the system: ${what##*, }"
}

running() { jobs -rp | wc -l; }
play_all() { # "NAME BUILD LATE" ROUTE...
    local name tree delay route
    read -r name tree delay <<< "$1"; shift
    for route in "$@"; do
        while [ "$(running)" -ge "${GT_FORMS_JOBS:-6}" ]; do wait -n; done
        play "$name" "$tree" "$delay" "$route" &
    done
}
ended() { # NAME ROUTE
    [ "$(cat "$out/$1.$2/end")" = "0 1" ] || { echo "$2 $1: did not reach its end ($(cat "$out/$1.$2/end"))"; return 1; }
}
play_all "first $checked 0" "${routes[@]}"
play_all "plain $native $late" "${routes[@]}"
wait
bad=0; all=1; again=()
for route in "${routes[@]}"; do
    ended first "$route" && ended plain "$route" || { all=0; continue; }
    differ "$route" plain > "$out/plain.$route/differ"
    [ -s "$out/plain.$route/differ" ] && again+=("$route")
done
[ ${#again[@]} -eq 0 ] || { play_all "second $checked 0" "${again[@]}"; wait; }
for route in "${routes[@]}"; do
    [ -e "$out/plain.$route/differ" ] || continue
    files=$(cd "$out/first.$route" && find ram frames audio save -type f 2> /dev/null | wc -l)
    [ "$files" -gt 10 ] || { echo "$route: only $files files to compare"; bad=1; }
    if [ -s "$out/plain.$route/differ" ]; then
        bad=1; ended second "$route" || { all=0; continue; }
        differ "$route" second > "$out/second.$route/differ"
        echo "$route: $files files, $(wc -l < "$out/second.$route/differ") differ between two runs of the checked form, $(wc -l < "$out/plain.$route/differ") in the plain one"
        cat "$out/second.$route/differ" "$out/plain.$route/differ" | head -n 6 | sed 's/^/    /'
    else
        drawn=; [ "$program" != gt_play ] || drawn=" and $(wc -l < "$out/first.$route/draws") pictures of the graphics card"
        echo "$route: $files files, $(wc -l < "$out/first.$route/trace") calls to the system and $(wc -l < "$out/first.$route/lists") lists of commands$drawn, the same"
        rm -f "$out"/{first,plain}."$route"/trace  # about 250 MB each
    fi
done
[ $all = 1 ] || { echo "both forms: NOT COMPARED, a run did not reach its end"; exit 3; }
[ $bad = 0 ] && echo "both forms: the same" || echo "both forms: DIFFERENT"
exit $bad
