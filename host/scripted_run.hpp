// Whether a run keeps the guest on logical time: a scripted run never fast-forwards guest time over vblanks the host was
// too slow for, so the script's times, the game's timers and its input handling stay in step however loaded the machine
// is (docs/FINDINGS.md 2026-11-05; gt_kernel.cpp scripted_run_keeps_logical_time).
#pragma once

namespace gt {

// pad = GT_PAD, pad_file = GT_PAD_FILE, pad_record = GT_PAD_RECORD, skip_vblanks = GT_PAD_SKIP_VBLANKS (nullptr or "" = unset).
inline bool keeps_logical_time(const char *pad, const char *pad_file, const char *pad_record, const char *skip_vblanks) {
    const auto set = [](const char *value) { return value != nullptr && *value != '\0'; };
    return (set(pad) || set(pad_file) || set(pad_record)) && !set(skip_vblanks);
}

}  // namespace gt
