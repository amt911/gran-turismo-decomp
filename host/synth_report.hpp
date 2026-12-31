// What a synthetic-case child process tells its parent through the pipe (host/diff_harness.cpp), parsed apart so it can be tested.
//
// Format (generator v2 off: exactly what it always was):
//   <compared> <equal> <mismatched> <skipped> <informative>\n <first mismatch>\n <first skip>\n [mismatch case lines | [corpus] lines]...
// With v2 cases the child sends the v1 block first, then the line `[v1-end]`, runs the v2 cases, and sends
//   [v2] <compared> <equal> <mismatched> <skipped> <informative>\n  (+ optional `[v2-mismatch] text` / `[v2-skip] text` lines)
// A child killed during the v2 cases therefore loses only the v2 cases: the v1 block is complete once `[v1-end]` was read.
#pragma once

#include <string>
#include <vector>

namespace gt {

struct ChildReport {
    bool ok{};              // the v1 block was read
    bool v2_lost{};         // killed (or cut) after [v1-end] without a [v2] line
    unsigned compared{}, equal{}, mismatched{}, skipped{}, informative{};
    unsigned v2_compared{}, v2_equal{};  // of the totals above
    unsigned scripted_calls{}, scripted_cases{}, scripted_equal{};  // `[scripted] CALLS CASES EQUAL` (spec 2026-12-21-synth-blocking-imports-design.md)
    unsigned unwound_cases{}, unwound_equal{};  // `[unwound] CASES EQUAL` (spec 2026-12-21-synth-exceptions-design.md)
    unsigned terminal_cases{}, terminal_equal{};  // `[terminal] CASES EQUAL` (spec 2026-12-22-last-functions-design.md)
    unsigned excused_cases{};  // `[excused] CASES`: those with the known difference of the function (known_difference.hpp)
    std::string first_mismatch, first_skip;
    std::vector<std::string> other_lines;  // mismatch case lines and [corpus] lines, as sent
};

// Progress lines (per-case timeout, spec 2026-12-21-synth-small-gate-features-design.md): a child also writes, one line each,
//   [p] start ORD | [p] dec ORD (the decompiled run begins) | [p] done ORD C E M S I VC VE UC UE TC TE (counters of this child so far)
//   [p] mm TEXT | [p] sk TEXT (first mismatch / skip text) | [p] case TEXT (a mismatch case line)
// so the parent knows which case a killed child was in. strip_progress removes them (a last line cut by the kill is ignored)
// and returns the rest, which parse_child_report reads as it always did.
struct Progress {
    bool seen{};            // at least one [p] line
    bool in_flight{};       // the last case started has not finished
    bool in_decompiled{};   // ... and its decompiled run had begun
    unsigned ordinal{};     // the case in flight (or the last started)
    bool any_done{};
    unsigned last_done{};
    unsigned compared{}, equal{}, mismatched{}, skipped{}, informative{}, v2_compared{}, v2_equal{};  // after the last finished case
    unsigned unwound_cases{}, unwound_equal{};
    unsigned terminal_cases{}, terminal_equal{};
    std::string first_mismatch, first_skip;
    std::vector<std::string> case_lines;
};
std::string strip_progress(const std::string &output, Progress &progress);

ChildReport parse_child_report(const std::string &output, bool killed, bool with_v2);

} // namespace gt
