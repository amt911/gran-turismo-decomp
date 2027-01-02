#include <bit>
#include "diff_harness.hpp"

#include "direct_call.hpp"
#include "game_exception.hpp"
#include "guest_call.hpp"
#include "platform/turns.hpp"
#include "import_replay.hpp"
#include "terminal_stop.hpp"
#include "type_notes.hpp"
#include "unwind_input.hpp"
#include "known_difference.hpp"
#include "vector_leftovers.hpp"
#include "kernel_isolation.hpp"
#include "kernel_replay_state.hpp"

#include "decomp_registry.hpp"
#include "diff_compare.hpp"
#include "dirty_pages.hpp"
#include "synth_case.hpp"
#include "synth_report.hpp"
#include "psprecomp/common.hpp"

#include <sstream>
#include <poll.h>
#include <cstdio>
#include <csignal>
#ifdef __linux__
#include <sys/prctl.h>
#endif
#include <sys/wait.h>
#include <unistd.h>
#include <algorithm>
#include <functional>
#include <array>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string_view>
#include <exception>
#include <optional>
#include <ranges>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Coverage builds (-fprofile-instr-generate): the runtime keeps the parent's profile name after fork (LLVM_PROFILE_FILE wins over
// __llvm_profile_set_filename), so a case child dumps its counters to <dir of LLVM_PROFILE_FILE>/<pid>.profraw itself.
extern "C" std::uint64_t __llvm_profile_get_size_for_buffer(void) __attribute__((weak));
extern "C" int __llvm_profile_write_buffer(char *) __attribute__((weak));
// The instrumentation counters (coverage builds): the search counts the non-zero ones to see whether a case reached anything new.
extern "C" char *__llvm_profile_begin_counters(void) __attribute__((weak));
extern "C" char *__llvm_profile_end_counters(void) __attribute__((weak));

namespace gt {

std::vector<DecompiledFunction> &decompiled_functions() {
    static std::vector<DecompiledFunction> functions;
    return functions;
}

namespace {

constexpr std::uint32_t kRamBase = 0x08000000u;
constexpr std::uint32_t kVramBase = 0x04000000u;  // physical VRAM, 2 MiB (its mirrors map onto it)
constexpr std::size_t kVramSize = 0x200000u;
constexpr std::uint32_t kRamSize = 32u * 1024u * 1024u;
// The ELF's writable data segment (.data, .sbss, .bss, .bss.NNNN) at run time: program header 1, vaddr 0x4d8500 + 0x9afac,
// plus the load base 0x08804000 (FACTS § Runtime). The only words a synthetic `global:` shape may poke.
constexpr std::uint32_t kDataSegmentBegin = 0x08804000u + 0x4d8500u, kDataSegmentEnd = 0x08804000u + 0x4d8500u + 0x9afacu;
// Return addresses planted for isolated runs, outside guest memory: the run ends when the original
// returns to its case's one. Each case takes one from a pool, because a case that continues live
// (below) keeps its address until the original really returns there — maybe never (a thread loop).
constexpr std::uint32_t kSentinelBase = 0x0BAD0000u;
constexpr std::uint32_t kSentinelSlots = 1024u;
std::vector<std::uint32_t> g_free_sentinels;
std::uint32_t g_sentinel = 0u;  // the running case's
// Synthetic cases (docs/superpowers/specs/2026-10-25-synthetic-cases-design.md): with GT_SYNTH set no live call is
// sampled; run_synthetic_cases issues the only cases, each with g_synthetic_call set while it runs.
bool g_synth_mode = false;
bool g_synthetic_call = false;
// Per-case timeout (spec 2026-12-21-synth-small-gate-features-design.md B3): a case child writes `[p]` lines (host/synth_report.hpp) to
// g_progress_fd so the parent knows which case, and which of its two runs, was in flight when it kills the child.
int g_progress_fd = -1;
unsigned g_case_ordinal = 0u;
void send_progress(const std::string &text) {
    for (std::size_t written = 0; g_progress_fd >= 0 && written < text.size();) {
        const ssize_t n = write(g_progress_fd, text.data() + written, text.size() - written);
        if (n <= 0) break;
        written += static_cast<std::size_t>(n);
    }
}
// GT_SYNTH_FAULT=0xADDR:orig|dec:ORDINAL makes that case's original (or decompiled) run spin forever: the test of the timeout
// (tools/synth_hang_check.sh), never set in a real gate run. 0xADDR:slow:ORDINAL makes the original take 0.4 s and the decompiled run
// 4 s (longer than GT_SYNTH_CASE_SECONDS, within 20 x the original's time) and both finish: a slow body is not a hang.
// 0xADDR:crash:ORDINAL kills the child with SIGBUS in the decompiled run, as a host array read outside its bounds does.
struct SynthFault {
    std::uint32_t address{};
    bool decompiled{};
    bool slow{};
    bool crash{};
    unsigned ordinal{};
    bool active{};
};
const SynthFault &synth_fault() {
    static const SynthFault fault = [] {
        SynthFault f;
        const char *text = std::getenv("GT_SYNTH_FAULT");
        char side[8] = {};
        unsigned long address = 0, ordinal = 0;
        if (text != nullptr && std::sscanf(text, "%lx:%7[a-z]:%lu", &address, side, &ordinal) == 3) {
            f.address = static_cast<std::uint32_t>(address);
            f.decompiled = std::string(side) == "dec";
            f.slow = std::string(side) == "slow";
            f.crash = std::string(side) == "crash";
            f.ordinal = static_cast<unsigned>(ordinal);
            f.active = true;
        }
        return f;
    }();
    return fault;
}
void spin_if_faulted(std::uint32_t address, bool decompiled) {
    const SynthFault &fault = synth_fault();
    if (g_synthetic_call && fault.active && fault.slow && fault.address == address && fault.ordinal == g_case_ordinal) {
        timespec length{decompiled ? 4 : 0, decompiled ? 0 : 400'000'000};
        nanosleep(&length, nullptr);
        return;
    }
    if (g_synthetic_call && fault.active && fault.crash && decompiled && fault.address == address && fault.ordinal == g_case_ordinal) {
        std::signal(SIGBUS, SIG_DFL);  // the page tracker's handler would return from a raised signal
        std::raise(SIGBUS);
    }
    if (g_synthetic_call && fault.active && !fault.slow && !fault.crash && fault.address == address && fault.decompiled == decompiled && fault.ordinal == g_case_ordinal)
        for (volatile unsigned long spin = 0;; spin = spin + 1u) {}
}
constexpr std::uint64_t kMaxSteps = 1'000'000u;
constexpr auto kMaxIsolatedTime = std::chrono::milliseconds(250);
constexpr auto kMaxSyntheticTime = std::chrono::milliseconds(20);
// Dead stack below the caller's sp that an original may scribble on (spilled registers).
constexpr std::uint32_t kDeadStackWindow = 64u * 1024u;

struct Entry {
    DecompiledFunction info;
    psprecomp::Runtime::RecompiledFunction original{};
    double hang_seconds{};  // wall time its killed cases cost (the per-function budget of the synthetic timeout)
    unsigned compared{};
    unsigned equal{};
    unsigned mismatched{};
    unsigned skipped{};
    unsigned informative{};   // compared cases where the original actually changed memory
    unsigned v2_compared{};   // of `compared`, the cases of generator v2 (spec 2026-11-19-synthetic-pointer-graphs-design.md)
    unsigned v2_equal{};
    unsigned hung_original{};     // cases killed by the per-case timeout while the original ran (not comparable)
    unsigned hung_decompiled{};   // ... while the decompiled run ran after the original returned (a mismatch)
    // Compared cases that made scripted import calls (spec 2026-12-21-synth-blocking-imports-design.md): weaker evidence, counted apart.
    unsigned scripted_cases{};
    unsigned scripted_equal{};
    std::uint64_t scripted_calls{};
    // Compared cases where the original reached the unwinder (spec 2026-12-21-synth-exceptions-design.md): only the unwinder's
    // input is compared, not a landing, so they are weaker evidence, counted apart.
    unsigned unwound_cases{};
    unsigned unwound_equal{};
    // Compared cases where the original entered a routine that never returns (spec 2026-12-22-last-functions-design.md): compared
    // there and no further.
    unsigned terminal_cases{};
    unsigned terminal_equal{};
    unsigned excused_cases{};  // of `compared`, those with the difference that config/known_differences.txt writes down for this function
    std::uint64_t calls{};    // all calls seen, to spread the compared cases over the run
    std::uint64_t next_sample{};
    std::string first_mismatch;
    std::string first_skip;   // why the first not-comparable case was dropped
    // Runs of this function nested inside another decompiled function's case (its decompiled run executes
    // decompiled callees too), counted by how that case ended. A function the routes reach only through
    // its decompiled callers is verified this way: a bug in it makes the caller's case mismatch.
    unsigned nested_equal{};
    unsigned nested_mismatched{};
};

// Decompiled functions that ran nested inside the current case's decompiled run (each once).
std::vector<struct Entry *> g_nested_ran;
// Each distinct mismatching case: its function and what ran nested in it ("0x0890ABCD nested 0x..,0x.." or
// "nested -"). tools.decomp_gate pins a sabotage on a function only where it was the one sabotaged function
// in such a case: with nested callees running decompiled, a parent's mismatch may be its callee's fault.
std::set<std::string> g_mismatch_cases;
constexpr std::size_t kMaxMismatchCases = 4096;
std::size_t g_mismatch_cases_dropped = 0;  // reported: a sabotage can't be pinned on what isn't listed

// Why the last run_to_sentinel gave up (for the report).
std::string g_last_stop;

// GT_SYNTH_SKIP_LOG=1 prints every not-comparable case, not only the first one the report keeps: which side stopped,
// at which call, and why. Agents chasing a hand-built corpus that does not compare patched this in by hand each time.
void log_skip(const Entry &entry, const char *side) {
    static const bool enabled = std::getenv("GT_SYNTH_SKIP_LOG") != nullptr;
    if (enabled) std::cerr << "[decomp] skip " << entry.info.name << " call " << entry.calls << ": " << side << ": " << g_last_stop << "\n";
}

// Compared calls: the first few, then geometrically further apart (each ~1.6x the previous call
// index, plus a small jitter), so a function called 100,000 times is still compared late in the run
// and the samples don't lock onto one call site of a periodic loop. A fixed 1-in-64 stride spent the
// whole budget in the first ~2,000 calls (boot) and kept hitting the same trivial site
// (docs/FINDINGS.md).
constexpr std::uint64_t kFirstCases = 4u;

std::uint64_t next_sample_after(std::uint64_t call) {
    const std::uint64_t jitter = ((call + 1u) * 0x9E3779B97F4A7C15ull) >> 61u;  // 0..7
    return call + 1u + call * 3u / 5u + jitter;
}

DecompMode g_mode = DecompMode::Off;
unsigned g_cases = 32u;
unsigned g_v2_cases = 8u;       // generator v2 cases per function after the v1 ones (GT_SYNTH_V2, 0 = off)
// Functions whose shape sets global holders (addendum 2026-11-20): their v2 cases are reported on their own line.
std::set<std::uint32_t> g_global_shapes;
unsigned g_case_budget = 32u;  // cases a function may compare in one run: g_cases, and in a case child also the corpus and the search
std::unordered_map<std::uint32_t, Entry> g_entries;
// The trampoline runs on every call of a decompiled function: a hash lookup there cost as much as the memory
// accessors of the decompiled code itself (sampled profile, 2026-11-05). Entries never move once registered
// (unordered_map nodes are stable), so a dense table over [g_dense_base, +4 * size) indexes them directly.
std::vector<Entry *> g_dense;
std::uint32_t g_dense_base = 0u;

void index_entries() {
    g_dense.clear();
    if (g_entries.empty()) return;
    std::uint32_t low = UINT32_MAX, high = 0u;
    for (const auto &[address, entry] : g_entries) {
        low = std::min(low, address);
        high = std::max(high, address);
    }
    g_dense_base = low & ~3u;
    g_dense.assign((high - g_dense_base) / 4u + 1u, nullptr);
    for (auto &[address, entry] : g_entries)
        if ((address & 3u) == 0u) g_dense[(address - g_dense_base) / 4u] = &entry;
}

Entry *find_entry(std::uint32_t pc) {
    const std::uint32_t delta = pc - g_dense_base;
    if ((delta & 3u) == 0u && delta / 4u < g_dense.size()) return g_dense[delta / 4u];
    const auto it = g_entries.find(pc);  // a misaligned address (never registered) or one outside the table
    return it == g_entries.end() ? nullptr : &it->second;
}
std::uint64_t g_imports = 0u;

// --- Import gate (docs/superpowers/specs/2026-10-13-import-record-replay-design.md) ---------------
// Every import stub is wrapped in diff mode. Live: the HLE runs as usual. While an original runs
// isolated: recordable imports run and are recorded, anything else is noted (registers before the call)
// so an abort can resume just before it. While the decompiled run replays: recordable imports are
// matched against the record and its effect applied instead of running the HLE again.
enum class ImportPhase { Live, Recording, Replaying };
// Sets the gate's phase for one run of a case; back to Live however the run ends (exceptions too).
struct PhaseScope {
    explicit PhaseScope(ImportPhase phase);
    ~PhaseScope();
    PhaseScope(const PhaseScope &) = delete;
    PhaseScope &operator=(const PhaseScope &) = delete;
};
struct Gate {
    ImportStub info;
    psprecomp::Runtime::RecompiledFunction original{};
};
std::unordered_map<std::uint32_t, Gate> g_gates;
ImportPhase g_phase = ImportPhase::Live;
PhaseScope::PhaseScope(ImportPhase phase) { g_phase = phase; }
PhaseScope::~PhaseScope() { g_phase = ImportPhase::Live; }
ImportLog g_log;
constexpr std::size_t kMaxRecordsPerCase = 64u;  // each record costs two RAM snapshots
// Refused sleeps the harness answers in one case. A guest lock that another thread holds wakes, finds it taken and sleeps again:
// without a limit such a case ran to the 64 records (about 1 s) and 200 functions took 7 to 10 s instead of 0.3.
constexpr unsigned kMaxScriptedSleeps = 2u;
constexpr std::string_view kSleepRefused = "sleep would block";
std::optional<psprecomp::AllegrexContext> g_before_import;  // the last non-recorded import's registers
std::map<std::string, std::uint64_t> g_skips_by_import;    // not-comparable cases per blocking import
std::uint64_t g_unsampled_no_sentinel = 0u;                 // sampled calls run unchecked: pool empty
const bool g_trace = std::getenv("GT_DECOMP_TRACE") != nullptr;  // logs records and live continuations

struct ReplayMismatch : std::runtime_error {
    using std::runtime_error::runtime_error;
};

const Gate *gate_at(std::uint32_t address) {
    const auto it = g_gates.find(address);
    return it != g_gates.end() ? &it->second : nullptr;
}
// Scripted imports (spec 2026-12-21-synth-blocking-imports-design.md): only inside a synthetic case, and not with GT_SYNTH_SCRIPTED=off.
const bool g_scripted_enabled = [] {
    const char *text = std::getenv("GT_SYNTH_SCRIPTED");
    return text == nullptr || std::string_view(text) != "off";
}();
std::map<std::uint32_t, std::uint32_t> g_scripted_replies;  // the running case's recipe replies, by scripted call number
unsigned g_scripted_sleeps = 0u;                              // refused sleeps answered in this case
std::uint32_t g_scripted_seen = 0u;                          // scripted calls the original's run has made in this case
bool scripted_here(const Gate *gate) { return gate != nullptr && gate->info.scripted != nullptr && g_synthetic_call && g_scripted_enabled; }
bool allowed_in_case(const Gate *gate) {
    return gate != nullptr && (gate->info.replay_safe || gate->info.recordable || scripted_here(gate));
}

// Continuing an aborted case live: the original returns to its case's sentinel, whose handler jumps to
// the call's real return address and frees the sentinel.
std::unordered_map<std::uint32_t, std::uint32_t> g_continuations;  // sentinel -> real return address
// True while a case runs (original or decompiled): a case never opens another case inside itself.
// Nested calls to decompiled functions run their originals in the original's run and their decompiled
// versions in the decompiled run (see trampoline), so the case compares the two whole call trees.
bool g_in_case = false;

// Both runs of a case are isolated from the kernel (host/kernel_isolation.hpp) for their whole
// length — the decompiled run too: its call_guest loops dispatch guest code just the same.
struct InCase {
    InCase() {
        g_in_case = true;
        set_kernel_isolated(true);
    }
    ~InCase() {
        g_in_case = false;
        set_kernel_isolated(false);
    }
};

// The stop at a throw (spec 2026-12-21-synth-exceptions-design.md, stage 2), synthetic runs only: entry to the unwinder ends
// a case's run, whatever call depth it is at (the recompiled and decompiled frames unwind on the host as for GuestStopped),
// and what the guest unwinder would read is captured there. Not a std::exception: nothing else may catch it.
struct UnwindReached {
    UnwindInput input;
};
EhTable g_eh_rows;
psprecomp::Runtime::RecompiledFunction g_unwind_original = nullptr;

void unwind_stop(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (!g_synthetic_call || !g_in_case) {
        g_unwind_original(rt, ctx);
        return;
    }
    UnwindRegisters regs;
    for (unsigned r = 0u; r < 32u; ++r) {
        regs.gpr[r] = ctx.gpr[r];
        regs.fpr[r] = ctx.fpr_bits(r);
    }
    for (std::size_t i = 0u; i < regs.vfpu.size(); ++i) regs.vfpu[i] = std::bit_cast<std::uint32_t>(ctx.vfpu[i]);
    for (std::size_t i = 0u; i < regs.vfpu_ctrl.size(); ++i) regs.vfpu_ctrl[i] = static_cast<std::uint32_t>(ctx.vfpu_ctrl[i]);
    throw UnwindReached{capture_unwind_input(g_eh_rows, regs, [&](std::uint32_t address) { return rt.memory().load32(address); })};
}

// GT_SYNTH_UNWIND=off: no stop, so a function that ends in a throw is not comparable, as before. The table is written by
// tools.decomp_gate (GT_SYNTH_EH_ROWS names another one).
void install_unwind_stop(psprecomp::Runtime &runtime) {
    if (const char *off = std::getenv("GT_SYNTH_UNWIND"); off != nullptr && std::string_view(off) == "off") return;
    const char *path = std::getenv("GT_SYNTH_EH_ROWS");
    std::ifstream file(path != nullptr ? path : "recomp/analysis/eh_rows.tsv");
    std::stringstream text;
    text << file.rdbuf();
    g_eh_rows = EhTable::parse(text.str());
    g_unwind_original = runtime.function_at(kUnwindRaise);
    if (g_eh_rows.size() == 0u || g_unwind_original == nullptr) {
        std::cerr << "[decomp] unwind stop off: no unwind rows (.venv/bin/python -m tools.decomp_gate writes recomp/analysis/eh_rows.tsv)\n";
        return;
    }
    runtime.register_function(kUnwindRaise, &unwind_stop, "unwind-stop");
}

// The stop at a routine that never returns to its caller (spec 2026-12-22-last-functions-design.md), synthetic runs only: as the
// unwinder's, for the addresses of config/terminal_routines.txt. The function under test may be one of them: its own entry is not
// a stop (run_original_isolated starts it past the hook), an entry from inside the case is.
struct TerminalReached {
    TerminalInput input;
};
struct TerminalHook {
    psprecomp::Runtime::RecompiledFunction original;  // what the address ran before the hook
    unsigned arguments{};
};
std::unordered_map<std::uint32_t, TerminalHook> g_terminal;

bool terminal_here(std::uint32_t address) { return g_synthetic_call && g_in_case && g_terminal.contains(address); }

[[noreturn]] void reach_terminal(const psprecomp::AllegrexContext &ctx) {
    TerminalInput input;
    input.address = ctx.pc;
    for (unsigned r = 0u; r < 32u; ++r) input.gpr[r] = ctx.gpr[r];
    throw TerminalReached{input};
}

void terminal_stop(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    if (terminal_here(ctx.pc)) reach_terminal(ctx);
    g_terminal.at(ctx.pc).original(rt, ctx);
}

// GT_SYNTH_TERMINAL=off: no stop, so a function that ends in one of them is not comparable, as before. Called once the imports'
// gates and the decompiled functions are in place: the hook goes over both. GT_SYNTH_TERMINAL_ROUTINES names another list.
void install_terminal_stops(psprecomp::Runtime &runtime) {
    if (const char *off = std::getenv("GT_SYNTH_TERMINAL"); off != nullptr && std::string_view(off) == "off") return;
    const char *path = std::getenv("GT_SYNTH_TERMINAL_ROUTINES");
    std::ifstream file(path != nullptr ? path : "config/terminal_routines.txt");
    std::stringstream text;
    text << file.rdbuf();
    const auto routines = parse_terminal_routines(text.str());  // a bad line throws: the run does not start on half a list
    if (routines.empty()) std::cerr << "[decomp] terminal stop off: no config/terminal_routines.txt\n";
    for (const TerminalRoutine &routine : routines) {
        const auto original = runtime.function_at(routine.address);
        if (original == nullptr) throw std::runtime_error("terminal routines: no function at " + psprecomp::hex32(routine.address));
        g_terminal.emplace(routine.address, TerminalHook{original, routine.arguments});
        runtime.register_function(routine.address, &terminal_stop, "terminal-stop:" + routine.name);
    }
}

// The calls that the body under test makes find the stack below them filled.
struct FilledStack {
    explicit FilledStack(bool fill) { depth_with_filled_stack = fill ? call_place.depth + 1u : 0u; }
    ~FilledStack() { depth_with_filled_stack = 0u; }
    FilledStack(const FilledStack &) = delete;
    FilledStack &operator=(const FilledStack &) = delete;
};

// The known difference of a function, or none (config/known_differences.txt). A bad line throws: nothing is compared with half a list.
std::optional<KnownDifference> known_difference_of(std::uint32_t address) {
    static const auto known = [] {
        std::ifstream file("config/known_differences.txt");
        std::stringstream text;
        text << file.rdbuf();
        return parse_known_differences(text.str());
    }();
    const auto found = known.find(address);
    return found == known.end() ? std::nullopt : std::optional(found->second);
}

// What a function that was written again leaves no more in the vector registers, or none (config/vector_leftovers.txt).
const std::unordered_map<std::uint32_t, VectorLeftover> &vector_leftovers() {
    static const auto list = [] {
        std::ifstream file("config/vector_leftovers.txt");
        std::stringstream text;
        text << file.rdbuf();
        return parse_vector_leftovers(text.str());
    }();
    return list;
}

void mark_leftover(std::uint32_t address, psprecomp::AllegrexContext &ctx) {
    if (const auto leftover = vector_leftovers().find(address); leftover != vector_leftovers().end()) mark(leftover->second, ctx.vfpu, ctx.vfpu_ctrl);
}

// The original of a function called in the decompiled run. What it leaves and nobody reads gets the mark as well: with ours in its place, as in the game that
// is played, it would not be there. Only when it came to its end: a recompiled function also comes back here to have another one called.
void run_called_original(std::uint32_t address, psprecomp::Runtime::RecompiledFunction original, psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t return_address = ctx.gpr[31];
    original(rt, ctx);
    if (ctx.pc == return_address) mark_leftover(address, ctx);
}

// Whole-RAM snapshots, now only around a recorded import (record_import). They reuse a few 32 MiB buffers:
// allocating (and faulting in) a fresh one per snapshot
// cost more than the copy.
std::vector<std::vector<std::uint8_t>> g_spare_buffers;

std::vector<std::uint8_t> snapshot_ram(const psprecomp::Runtime &rt) {
    std::vector<std::uint8_t> ram;
    if (!g_spare_buffers.empty()) {
        ram = std::move(g_spare_buffers.back());
        g_spare_buffers.pop_back();
    }
    ram.resize(kRamSize);
    rt.memory().copy_out(kRamBase, ram);
    return ram;
}

// The RAM pages a case's runs write (host/dirty_pages.hpp): a case copies, restores and compares only those,
// not all 32 MiB — with every function installed, whole-RAM copies slowed the game to a few frames a second.
DirtyPages g_pages;

// The imports allowed in a case (host/main.cpp) write guest RAM through GuestMemory, which faults on a protected
// page like any store. One that wrote through a system call would fail (EFAULT) instead: before running such an
// import in a case, call g_pages.materialize().

void recycle(std::vector<std::uint8_t> &&ram) {
    if (g_spare_buffers.size() < 4u) g_spare_buffers.push_back(std::move(ram));
}


std::array<std::uint32_t, 32> fpr_bits(const psprecomp::AllegrexContext &ctx) {
    std::array<std::uint32_t, 32> bits{};
    for (unsigned r = 0u; r < 32u; ++r) bits[r] = ctx.fpr_bits(r);
    return bits;
}

std::array<std::uint32_t, 8> argument_registers(const psprecomp::AllegrexContext &ctx) {
    return {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]};
}

void record_scripted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Gate &gate, const ScriptedImport &import);

// The return addresses found on the guest stack above sp (words that follow a jal / jalr): a backtrace without unwinding.
void append_guest_callers(char *text, std::size_t size, psprecomp::Runtime &rt, std::uint32_t sp) {
    std::size_t used = std::strlen(text);
    unsigned found = 0u;
    for (std::uint32_t at = sp & ~3u; at < sp + 0x400u && found < 8u && used + 12u < size; at += 4u) {
        if (at < 0x08804000u || at >= 0x0A000000u) return;
        const std::uint32_t value = rt.memory().load32(at);
        if (value < 0x08804028u || value >= 0x08C7A7DCu || (value & 3u) != 0u) continue;  // the ELF's .text
        const std::uint32_t call = rt.memory().load32(value - 8u);
        if ((call >> 26u) != 3u && ((call >> 26u) != 0u || (call & 0x3Fu) != 9u)) continue;
        used += static_cast<std::size_t>(std::snprintf(text + used, size - used, " %08X", value));
        ++found;
    }
}

// Gives the case up and says which import stopped it: its name, a0 and who called it, the way to the loop or lock.
void break_isolation_at(psprecomp::Runtime &rt, const char *reason, const char *import, const psprecomp::AllegrexContext &ctx) {
    static char text[320];  // the reason is read after the run, one case at a time
    std::snprintf(text, sizeof text, "%s, last %s a0=0x%08X from %08X", reason, import, ctx.gpr[4], ctx.gpr[31]);
    append_guest_callers(text, sizeof text, rt, ctx.gpr[29]);
    break_kernel_isolation(text);
}

// The original's run executes a recordable import and records what it did.
void record_import(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Gate &gate) {
    if (g_log.size() >= kMaxRecordsPerCase) {  // too slow to record: give the case up, resume just before
        g_before_import = ctx;
        break_isolation_at(rt, "more than 64 recorded imports", gate.info.name.c_str(), ctx);
        return;
    }
    g_before_import = ctx;  // where to resume live if the kernel refuses the call in isolation
    ImportRecord record;
    record.stub = gate.info.address;
    record.arg_mask = gate.info.arg_mask;
    record.args = argument_registers(ctx);
    record.kernel_before = save_kernel_replay_state();
    const psprecomp::AllegrexContext before = ctx;
    auto ram_before = snapshot_ram(rt);
    const std::uint64_t generation = psprecomp::runtime_thread_switch_generation();
    gate.original(rt, ctx);
    if (kernel_isolation_broken() && gate.info.scripted_fallback != nullptr && g_synthetic_call && g_scripted_enabled &&
        std::string_view(kernel_isolation_reason()) == gate.info.scripted_fallback->reason &&
        (kernel_isolation_reason() != kSleepRefused || ++g_scripted_sleeps <= kMaxScriptedSleeps)) {
        // A wait that would block: the HLE refused before changing anything, so the harness answers it (a scripted call).
        clear_kernel_isolation_break();
        recycle(std::move(ram_before));
        g_before_import.reset();
        record_scripted(rt, ctx, gate, gate.info.scripted_fallback->import);
        return;
    }
    if (kernel_isolation_broken()) {  // refused (it would have switched threads): nothing happened
        recycle(std::move(ram_before));
        return;
    }
    if (!psprecomp::runtime_thread_switch_generation_matches(generation)) {
        rt.stop("diff harness: recordable import " + gate.info.name + " switched PSP threads; it must not be "
                "recordable (host/main.cpp)");
        recycle(std::move(ram_before));
        return;
    }
    auto ram_after = snapshot_ram(rt);
    record.gprs = changed_registers(before.gpr, ctx.gpr);
    record.fprs = changed_registers(fpr_bits(before), fpr_bits(ctx));
    // The results always, even when the original's register already held the same value: the
    // decompiled run's stale value there may differ.
    const auto force = [](RegisterChanges &changes, unsigned index, std::uint32_t value) {
        if (std::none_of(changes.begin(), changes.end(), [&](const auto &c) { return c.first == index; }))
            changes.emplace_back(index, value);
    };
    force(record.gprs, 2u, ctx.gpr[2]);
    force(record.gprs, 3u, ctx.gpr[3]);
    force(record.fprs, 0u, ctx.fpr_bits(0));
    g_before_import.reset();  // it ran: an abort later resumes after it, not before
    record.ram = ram_changes(ram_before, ram_after, kRamBase);
    record.kernel_after = save_kernel_replay_state();
    recycle(std::move(ram_before));
    recycle(std::move(ram_after));
    if (g_trace)
        std::cerr << "[decomp-trace] recorded " << gate.info.name << " v0=" << psprecomp::hex32(ctx.gpr[2])
                  << " ram runs " << record.ram.size() << "\n";
    g_log.append(std::move(record));
}

// The decompiled run reaches a recordable import: it must be the original's next call; its recorded
// effect is applied instead of running the HLE a second time.
void replay_import(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Gate &gate) {
    const ImportLog::Match match = g_log.next(gate.info.address, argument_registers(ctx));
    if (match.record == nullptr) throw ReplayMismatch(gate.info.name + ": " + match.error);
    const ImportRecord &record = *match.record;
    apply_registers(ctx.gpr, record.gprs);
    auto fprs = fpr_bits(ctx);
    apply_registers(fprs, record.fprs);
    for (unsigned r = 0u; r < 32u; ++r) ctx.set_fpr_bits(r, fprs[r]);
    for (const RamRun &run : record.ram) rt.memory().copy_in(run.address, run.bytes);
    KernelReplayState kernel = save_kernel_replay_state();
    if (!apply_kernel_delta(kernel, record.kernel_before, record.kernel_after))
        throw ReplayMismatch(gate.info.name + ": kernel state the import changes differs from the original's");
    restore_kernel_replay_state(kernel);
    ctx.pc = ctx.gpr[31];  // the stub returns to its caller
}

// Applies a scripted record's answer: registers, the bytes it stores, and the return to the caller. No HLE, no kernel state.
void apply_scripted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const ImportRecord &record) {
    apply_registers(ctx.gpr, record.gprs);
    for (const RamRun &run : record.ram) rt.memory().copy_in(run.address, run.bytes);
    ctx.pc = ctx.gpr[31];
}

// The original's run reaches a scripted import: the harness answers it (no HLE, no RAM snapshot) and records what it read.
void record_scripted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Gate &gate, const ScriptedImport &import) {
    if (g_log.size() >= kMaxRecordsPerCase) {
        break_isolation_at(rt, "more than 64 recorded imports", gate.info.name.c_str(), ctx);
        return;
    }
    std::optional<std::uint32_t> reply;
    if (const auto it = g_scripted_replies.find(g_scripted_seen); it != g_scripted_replies.end()) reply = it->second;
    ++g_scripted_seen;
    ImportRecord record = plan_scripted_call(gate.info.address, import, argument_registers(ctx),
                                             [&](std::uint32_t address) { return rt.memory().load8(address); }, reply);
    apply_scripted(rt, ctx, record);
    if (g_trace)
        std::cerr << "[decomp-trace] scripted " << gate.info.name << " v0=" << psprecomp::hex32(ctx.gpr[2]) << "\n";
    g_log.append(std::move(record));
}

// The decompiled run reaches a scripted import: the original's next call, with the same registers and the same bytes behind its pointers.
void replay_scripted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Gate &gate) {
    const auto args = argument_registers(ctx);
    const std::vector<ReadRange> reads =
        read_ranges(*gate.info.scripted, args, [&](std::uint32_t address) { return rt.memory().load8(address); });
    const ImportLog::Match match = g_log.next(gate.info.address, args, &reads);
    if (match.record == nullptr) throw ReplayMismatch(gate.info.name + ": " + match.error);
    apply_scripted(rt, ctx, *match.record);
}

void import_gate(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const Gate *gate = gate_at(ctx.pc);
    if (gate == nullptr) {
        rt.unsupported(ctx.pc, 0u, "import gate reached for an unknown stub");
        return;
    }
    switch (g_phase) {
    case ImportPhase::Live:
        gate->original(rt, ctx);
        return;
    case ImportPhase::Recording:
        if (scripted_here(gate)) {
            record_scripted(rt, ctx, *gate, *gate->info.scripted);
            return;
        }
        if (gate->info.recordable) {
            record_import(rt, ctx, *gate);
            return;
        }
        g_before_import = ctx;
        if (!gate->info.replay_safe) {  // reached without the dispatch check: refuse, resume live before it
            break_kernel_isolation("an import reached outside the dispatch check");
            return;
        }
        gate->original(rt, ctx);
        if (!kernel_isolation_broken()) g_before_import.reset();
        return;
    case ImportPhase::Replaying:
        if (scripted_here(gate)) {
            replay_scripted(rt, ctx, *gate);
            return;
        }
        if (gate->info.recordable) {
            replay_import(rt, ctx, *gate);
            return;
        }
        if (!gate->info.replay_safe)
            throw ReplayMismatch("the decompiled run called " + gate->info.name + ", which the original's run didn't");
        gate->original(rt, ctx);
        return;
    }
}

// Where an aborted case's original returns once it continues live.
void sentinel_return(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const auto continuation = g_continuations.find(ctx.pc);
    if (continuation == g_continuations.end()) {
        rt.unsupported(ctx.pc, 0u, "diff harness sentinel reached without a pending continuation");
        return;
    }
    g_free_sentinels.push_back(continuation->first);
    ctx.pc = continuation->second;
    g_continuations.erase(continuation);
}

EndState end_state(const psprecomp::AllegrexContext &ctx, std::vector<std::uint8_t> ram, std::uint32_t entry_sp) {
    EndState state;
    for (unsigned r = 0; r < 32u; ++r) state.gpr[r] = ctx.gpr[r];
    state.f0_bits = ctx.fpr_bits(0);
    for (std::size_t i = 0; i < state.vfpu_bits.size(); ++i) state.vfpu_bits[i] = std::bit_cast<std::uint32_t>(ctx.vfpu[i]);
    state.vfpu_ctrl = ctx.vfpu_ctrl;
    state.ram = std::move(ram);
    state.ram_base = kRamBase;
    state.ignore_begin = entry_sp - kDeadStackWindow;
    state.ignore_end = entry_sp;
    return state;
}

// Runs guest code from ctx.pc until it returns to the case's sentinel. False when it would enter an
// import that isn't replay-safe, switches threads, exceeds the step bound, or stops the runtime:
// then the case is not comparable.
void trampoline(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx);

bool run_to_sentinel(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool own_entry = false) {
    g_last_stop.clear();
    const std::uint64_t generation = psprecomp::runtime_thread_switch_generation();
    // Also bounded in time: an original that spins waiting for another thread (which never runs in
    // isolation) would otherwise burn its whole step budget per case and stall the game.
    // synthetic cases: generated inputs often spin (a loop over garbage), and 59k cases at 250 ms each would take hours
    const auto deadline = std::chrono::steady_clock::now() + (g_synth_mode ? kMaxSyntheticTime : kMaxIsolatedTime);
    for (std::uint64_t step = 0; ctx.pc != g_sentinel; ++step) {
        // A run that has stopped enters nothing more: a `break` leaves its own address in pc, and 08B35530, which is nothing else, looked
        // like a second entry there.
        if (terminal_here(ctx.pc) && !(own_entry && step == 0u) && !rt.stopped()) reach_terminal(ctx);
        const Gate *gate = gate_at(ctx.pc);
        const bool replay_safe = allowed_in_case(gate);
        if (gate != nullptr && !replay_safe) {
            g_last_stop = "import stub " + psprecomp::hex32(ctx.pc) + " (" + gate->info.name + ")";
            return false;
        }
        if (step >= kMaxSteps || rt.stopped()) {
            g_last_stop = rt.stopped() ? "runtime stopped" : "step bound";
            return false;
        }
        if ((step & 0x3FFu) == 0x3FFu && std::chrono::steady_clock::now() > deadline) {
            g_last_stop = "time bound";
            return false;
        }
        // Nested decompiled functions: the original's run runs their originals; the decompiled run runs their
        // decompiled versions (through the trampoline, which knows the phase), so the whole decompiled call
        // tree is compared against the whole original one.
        const Entry *decompiled = find_entry(ctx.pc);
        const auto fn = decompiled == nullptr ? rt.function_at(ctx.pc)
                        : g_phase == ImportPhase::Replaying && decompiled->info.nested ? &trampoline
                                                                                      : decompiled->original;
        if (fn == nullptr) {
            g_last_stop = "no function at " + psprecomp::hex32(ctx.pc);
            return false;
        }
        const std::uint64_t imports_before = g_imports;
        if (decompiled != nullptr && fn == decompiled->original && g_phase == ImportPhase::Replaying) run_called_original(decompiled->info.address, fn, rt, ctx);
        else fn(rt, ctx);
        ctx.gpr[0] = 0u;
        if (g_imports != imports_before && !replay_safe) {
            g_last_stop = "import inside " + psprecomp::hex32(ctx.pc);
            return false;
        }
        if (kernel_isolation_broken()) {
            g_last_stop = std::string("kernel isolation (") + kernel_isolation_reason() + ")";
            return false;
        }
        if (!psprecomp::runtime_thread_switch_generation_matches(generation)) {
            g_last_stop = "thread switch";
            return false;
        }
    }
    return true;
}

bool run_original_isolated(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const Entry &entry) {
    spin_if_faulted(entry.info.address, false);
    ctx.gpr[31] = g_sentinel;
    ctx.pc = entry.info.address;
    return run_to_sentinel(rt, ctx, true);
}

// Runs the decompiled function. Returns to ra unless it ended with gt::tail_call, in which case
// ctx.pc is the tail target and the guest code there returns to ra by itself.
void run_decompiled(Entry &entry, psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    gt::run_decompiled(rt, ctx, entry.info.fn, entry.info.address);
    if (g_mode == DecompMode::On) return;  // the marks are for the comparison
    mark_leftover(entry.info.address, ctx);
}

// One case: the original and the decompiled function from the same state. A function of its own, never inlined: its contexts and lists take 7 KB of stack, and
// the trampoline is on it once for each call that goes through a pointer. A hundred of them in a row, which the game does, was all a megabyte holds.
[[gnu::noinline]] void compare_case(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, Entry &entry) {
    wait_for_ge_idle();  // a GE list still running would write RAM during the case
    g_sentinel = g_free_sentinels.back();
    g_free_sentinels.pop_back();
    struct SentinelBack {  // back to the pool when the case ends, unless it continues live
        const std::uint32_t mine = g_sentinel;  // a call that runs for real below may have cases inside, of this thread or of another one
        bool keep = false;
        ~SentinelBack() { if (!keep) g_free_sentinels.push_back(mine); }
    } sentinel_back;
    const psprecomp::AllegrexContext entry_ctx = ctx;
    std::uint8_t *const ram = rt.memory().raw_pointer(kRamBase, kRamSize);
    if (ram == nullptr) {
        rt.stop("diff harness: guest RAM is not one host block");
        return;
    }
    g_pages.begin(ram, kRamSize);  // the entry state: each page is saved when a run first writes it
    struct PagesEnd {
        ~PagesEnd() { g_pages.end(); }
    } pages_end;
    const KernelReplayState allocator_before = save_kernel_replay_state();
    // A synthetic pointer can land in VRAM (a float's bits, 0x447A0000, is an uncached VRAM mirror): the dirty-page
    // tracker covers RAM only, so a synthetic case keeps VRAM's entry bytes and puts them back around each run.
    std::uint8_t *const vram = g_synthetic_call ? rt.memory().raw_pointer(kVramBase, kVramSize) : nullptr;
    static std::vector<std::uint8_t> vram_entry, vram_original;
    if (vram != nullptr) vram_entry.assign(vram, vram + kVramSize);
    const auto restore_vram = [&] {
        if (vram != nullptr) std::memcpy(vram, vram_entry.data(), kVramSize);
    };

    psprecomp::AllegrexContext original_ctx = entry_ctx;
    bool original_ran;
    bool original_refused = false;  // the kernel refused an import (read before InCase clears the flag)
    g_log.clear();
    g_scripted_seen = 0u;
    g_scripted_sleeps = 0u;
    g_nested_ran.clear();
    g_before_import.reset();
    std::optional<UnwindInput> original_unwound, decompiled_unwound;
    std::optional<TerminalInput> original_terminal, decompiled_terminal;
    {
        InCase in_case;
        PhaseScope recording(ImportPhase::Recording);
        if (g_synthetic_call) {
            try {
                original_ran = run_original_isolated(rt, original_ctx, entry);
            } catch (const UnwindReached &reached) {  // it threw: the case ends here for both runs
                original_unwound = reached.input;
                original_ran = true;
            } catch (const TerminalReached &reached) {  // it entered a routine that never returns: so does this
                original_terminal = reached.input;
                original_ran = true;
            } catch (const GuestStopped &) {
                throw;
            } catch (const std::exception &error) {  // generated inputs: the original faulted, so nothing to compare
                // Where it was: the function entered last and the last return address. The words after "stack" come from a scan that
                // starts at sp, so for a function without a frame of its own they are what an earlier call left there, not its callers.
                char callers[200];
                std::snprintf(callers, sizeof callers, " in %08X ra %08X stack", original_ctx.pc, original_ctx.gpr[31]);
                append_guest_callers(callers, sizeof callers, rt, original_ctx.gpr[29]);
                g_last_stop = std::string("faulted: ") + error.what() + callers;
                original_ran = false;
            }
        } else {
            original_ran = run_original_isolated(rt, original_ctx, entry);
        }
        original_refused = kernel_isolation_broken();
    }
    if (original_unwound && !unwind_can_leave(*original_unwound, g_sentinel)) {  // decided by the original alone, as before the stop
        original_ran = false;
        g_last_stop = "unwinder stop: no handler can be reached from this throw";
    }
    if (!original_ran) {
        ++entry.skipped;
        if (entry.first_skip.empty()) entry.first_skip = "original: " + g_last_stop;
        log_skip(entry, "original");
        if (g_last_stop.rfind("import stub", 0) == 0) ++g_skips_by_import[g_last_stop];
        if (g_synthetic_call) {  // never continued live nor re-run: the entry state back, and the case is over
            restore_vram();
            g_pages.restore_pristine();
            restore_kernel_replay_state(allocator_before);
            return;
        }
        if (g_log.size() != 0u && !rt.stopped()) {
            // A recorded import already ran for real: don't run the call again. Continue live from where
            // the isolated run stopped — or, when the kernel refused an import, from just before it.
            if (original_refused && !g_before_import) {
                rt.stop(std::string("diff harness: the kernel refused a call in ") + entry.info.name +
                        " outside an import gate; the case can't resume live");
                return;
            }
            ctx = original_refused ? *g_before_import : original_ctx;
            if (g_trace)
                std::cerr << "[decomp-trace] " << entry.info.name << " continues live at " << psprecomp::hex32(ctx.pc)
                          << " (" << g_last_stop << ", " << g_log.size() << " recorded, sentinel "
                          << psprecomp::hex32(g_sentinel) << " -> " << psprecomp::hex32(entry_ctx.gpr[31]) << ")\n";
            g_continuations[g_sentinel] = entry_ctx.gpr[31];
            sentinel_back.keep = true;
            return;
        }
        if (g_last_stop.rfind("import inside", 0) == 0) {  // an import ran outside the gate: can't re-run
            rt.stop(std::string("diff harness: ") + entry.info.name + ": " + g_last_stop +
                    " ran an import without its gate; the case can neither be re-run nor continued");
            return;
        }
        g_pages.restore_pristine();
        restore_kernel_replay_state(allocator_before);
        g_pages.end();
        entry.original(rt, ctx);  // no recordable import ran yet: replay the call normally
        return;
    }
    original_ctx.gpr[31] = entry_ctx.gpr[31];
    const EndState original = end_state(original_ctx, {}, entry_ctx.gpr[29]);
    if (vram != nullptr) {
        vram_original.assign(vram, vram + kVramSize);
        restore_vram();
    }
    const KernelReplayState allocator_original = save_kernel_replay_state();
    // The pages the original wrote, as it left them.
    constexpr std::size_t kPage = DirtyPages::kPageSize;
    const std::vector<std::size_t> original_pages = g_pages.ever_written();
    static std::vector<std::uint8_t> original_bytes;
    static std::vector<std::int32_t> original_slot;  // page -> index in original_pages, or -1
    original_bytes.resize(original_pages.size() * kPage);
    original_slot.assign(g_pages.page_count(), -1);
    for (std::size_t i = 0; i < original_pages.size(); ++i) {
        std::memcpy(original_bytes.data() + i * kPage, g_pages.page_address(original_pages[i]), kPage);
        original_slot[original_pages[i]] = static_cast<std::int32_t>(i);
    }
    const auto original_image = [&](std::size_t page) -> const std::uint8_t * {
        const std::int32_t slot = original_slot[page];
        return slot >= 0 ? original_bytes.data() + static_cast<std::size_t>(slot) * kPage : g_pages.pristine_page(page);
    };
    // The game continues with the original's result, so diff mode never changes the run: every page either
    // run wrote gets the original's bytes back (the entry bytes where only the decompiled run wrote).
    const auto keep_original_result = [&] {
        g_pages.disarm();
        if (g_synthetic_call) {  // a synthetic case leaves nothing behind: the next one starts from the same state
            restore_vram();
            g_pages.restore_pristine();
            restore_kernel_replay_state(allocator_before);
            return;
        }
        for (const std::size_t page : g_pages.ever_written()) {
            std::size_t begin = 0, end = 0;
            g_pages.page_span(page, begin, end);
            const std::size_t offset = static_cast<std::size_t>(ram + begin - g_pages.page_address(page));
            std::memcpy(ram + begin, original_image(page) + offset, end - begin);
        }
        restore_kernel_replay_state(allocator_original);
    };

    g_pages.restore_pristine();
    restore_kernel_replay_state(allocator_before);
    g_pages.rearm();
    psprecomp::AllegrexContext decompiled_ctx = entry_ctx;
    decompiled_ctx.gpr[31] = g_sentinel;
    bool decompiled_ran = false;
    std::string decompiled_fault;
    std::string replay_error;
    const auto known_difference = known_difference_of(entry.info.address);
    try {
        InCase in_case;
        const FilledStack filled(known_difference == KnownDifference::UnwrittenStack);
        PhaseScope replaying(ImportPhase::Replaying);
        if (g_synthetic_call) {  // the original returned: a hang from here on is the decompiled body's (a mismatch)
            send_progress("[p] dec " + std::to_string(g_case_ordinal) + "\n");
            spin_if_faulted(entry.info.address, true);
        }
        run_decompiled(entry, rt, decompiled_ctx);
        if (kernel_isolation_broken()) g_last_stop = std::string("kernel isolation (") + kernel_isolation_reason() + ")";
        decompiled_ran = !kernel_isolation_broken() &&
                         (decompiled_ctx.pc == g_sentinel || run_to_sentinel(rt, decompiled_ctx));
        if (decompiled_ran) {
            if (const auto leftover = g_log.leftover()) replay_error = *leftover;
        } else if (g_last_stop.rfind("import stub", 0) == 0) {
            // the original never reached that import (its run would have stopped there): a difference
            replay_error = "the decompiled run called " + g_last_stop.substr(std::string("import stub ").size()) +
                           ", which the original's run didn't";
            decompiled_ran = true;
        }
    } catch (const UnwindReached &reached) {
        decompiled_unwound = reached.input;
        decompiled_ran = true;
        if (const auto leftover = g_log.leftover()) replay_error = *leftover;
    } catch (const TerminalReached &reached) {
        decompiled_terminal = reached.input;
        decompiled_ran = true;
        if (const auto leftover = g_log.leftover()) replay_error = *leftover;
    } catch (const ReplayMismatch &error) {  // a different import call than the original's
        replay_error = error.what();
        decompiled_ran = true;
    } catch (const GuestStopped &) {  // the runtime stopped under the case: not the function's fault, and nothing to compare
        g_last_stop = "runtime stopped: " + rt.stop_reason();
        decompiled_ran = false;
    } catch (const std::exception &error) {  // e.g. a guest memory access the original never made
        decompiled_fault = error.what();
        decompiled_ran = true;
    }
    if (g_synthetic_call && rt.stopped() && !rt.stop_reason().starts_with("Wall-clock")) {
        // the original returned, the decompiled run stopped the runtime (a call to no function...): a difference
        decompiled_fault = "runtime stopped: " + rt.stop_reason();
        decompiled_ran = true;
        rt.clear_stop();
    }
    g_pages.disarm();  // what the runs wrote is known; comparing and restoring write nothing tracked
    if (!decompiled_ran) {
        ++entry.skipped;
        // the decompiled run (or its tail target) left what the harness can replay: keep the original's
        if (entry.first_skip.empty()) entry.first_skip = "decompiled: " + g_last_stop;
        log_skip(entry, "decompiled");
        keep_original_result();
        ctx = original_ctx;
        ctx.pc = entry_ctx.gpr[31];
        return;
    }
    decompiled_ctx.gpr[31] = entry_ctx.gpr[31];
    EndState decompiled = end_state(decompiled_ctx, {}, entry_ctx.gpr[29]);
    excuse_marked(original.vfpu_bits, decompiled.vfpu_bits);
    excuse_marked_condition(original.vfpu_ctrl, decompiled.vfpu_ctrl);

    std::optional<std::string> unwind_difference;
    if (original_unwound && decompiled_unwound) {
        const UnwindVerdict verdict = judge_unwind(*original_unwound, *decompiled_unwound, kCallReturnSentinel, g_sentinel);
        if (verdict.kind == UnwindVerdict::Kind::NotComparable) {
            ++entry.skipped;
            g_last_stop = verdict.text;
            if (entry.first_skip.empty()) entry.first_skip = g_last_stop;
            log_skip(entry, "unwind");
            keep_original_result();
            ctx = original_ctx;
            ctx.pc = entry_ctx.gpr[31];
            return;
        }
        if (verdict.kind == UnwindVerdict::Kind::Mismatch) unwind_difference = verdict.text;
    } else if (original_unwound) {
        unwind_difference = "the original threw (reached the unwinder), the decompiled run did not";
    } else if (decompiled_unwound) {
        unwind_difference = "the decompiled run threw (reached the unwinder), the original did not";
    }
    const bool unwound = original_unwound || decompiled_unwound;
    std::optional<std::string> terminal_mismatch;
    if (original_terminal && decompiled_terminal) {
        terminal_mismatch = terminal_difference(*original_terminal, *decompiled_terminal, g_terminal.at(original_terminal->address).arguments);
    } else if (original_terminal) {
        terminal_mismatch = "the original ended in the terminal routine " + psprecomp::hex32(original_terminal->address) + ", the decompiled run did not";
    } else if (decompiled_terminal) {
        terminal_mismatch = "the decompiled run ended in the terminal routine " + psprecomp::hex32(decompiled_terminal->address) + ", the original did not";
    }
    const bool terminal = original_terminal || decompiled_terminal;

    ++entry.compared;
    const std::size_t scripted_in_case = g_log.scripted_count();
    // Every page either run wrote, by address; the rest of RAM is the entry state in both runs.
    std::vector<std::size_t> pages = g_pages.ever_written();
    std::sort(pages.begin(), pages.end());
    const auto guest_address = [&](std::size_t page) {
        return kRamBase + static_cast<std::uint32_t>(g_pages.page_address(page) - ram);
    };
    std::vector<PageImages> written, by_original;
    for (const std::size_t page : pages) {
        written.push_back({guest_address(page), original_image(page), g_pages.page_address(page)});
        if (original_slot[page] >= 0) by_original.push_back({guest_address(page), g_pages.pristine_page(page), original_image(page)});
    }
    if (first_page_difference(by_original, kPage, original.ignore_begin, original.ignore_end)) ++entry.informative;
    if (known_difference) {  // the original's result is put back below, so the decompiled one can be written over
        unsigned words = 0u;
        for (const std::size_t page : pages) words += excuse(*known_difference, {original_image(page), kPage}, {g_pages.page_address(page), kPage});
        if (*known_difference == KnownDifference::NanBits)
            words += excuse(*known_difference, {reinterpret_cast<const std::uint8_t *>(original.vfpu_bits.data()), sizeof original.vfpu_bits},
                            {reinterpret_cast<std::uint8_t *>(decompiled.vfpu_bits.data()), sizeof decompiled.vfpu_bits});
        if (words != 0u) ++entry.excused_cases;
    }
    auto difference = !replay_error.empty() ? std::optional<std::string>("import replay: " + replay_error)
                      : !decompiled_fault.empty() ? std::optional<std::string>("decompiled run faulted: " + decompiled_fault)
                                                  : terminal ? terminal_mismatch
                                                  : unwound ? unwind_difference
                                                  : first_difference(original, decompiled, entry.info.returns);
    if (!difference) {
        difference = first_page_difference(written, kPage, original.ignore_begin, original.ignore_end);
        if (difference) *difference += page_difference_detail(written, kPage, original.ignore_begin, original.ignore_end);
    }
    if (!difference && vram != nullptr) {
        const PageImages whole[] = {{kVramBase, vram_original.data(), vram}};
        difference = first_page_difference(whole, kVramSize, 0u, 0u);
    }
    if (!difference && save_kernel_replay_state() != allocator_original)
        difference = "kernel state differs (memory blocks or thread priorities)";
    if (scripted_in_case != 0u) {
        ++entry.scripted_cases;
        entry.scripted_calls += scripted_in_case;
    }
    if (original_unwound) {
        ++entry.unwound_cases;
        if (!difference) ++entry.unwound_equal;
    }
    if (original_terminal) {
        ++entry.terminal_cases;
        if (!difference) ++entry.terminal_equal;
    }
    if (difference) {
        ++entry.mismatched;
        std::string mismatch_case = psprecomp::hex32(entry.info.address) + " nested ";
        std::vector<std::uint32_t> nested_addresses;
        for (Entry *nested : g_nested_ran)
            if (nested != &entry) {
                ++nested->nested_mismatched;
                nested_addresses.push_back(nested->info.address);
            }
        std::sort(nested_addresses.begin(), nested_addresses.end());
        for (std::size_t i = 0; i < nested_addresses.size(); ++i)
            mismatch_case += (i ? "," : "") + psprecomp::hex32(nested_addresses[i]);
        if (nested_addresses.empty()) mismatch_case += "-";
        if (g_mismatch_cases.size() < kMaxMismatchCases) g_mismatch_cases.insert(std::move(mismatch_case));
        else ++g_mismatch_cases_dropped;
        if (entry.first_mismatch.empty()) {
            entry.first_mismatch = *difference + " (a0=" + psprecomp::hex32(entry_ctx.gpr[4]) +
                                   " a1=" + psprecomp::hex32(entry_ctx.gpr[5]) +
                                   " a2=" + psprecomp::hex32(entry_ctx.gpr[6]) + ")";
        }
    } else {
        ++entry.equal;
        if (scripted_in_case != 0u) ++entry.scripted_equal;
        for (Entry *nested : g_nested_ran)
            if (nested != &entry) ++nested->nested_equal;
    }

    keep_original_result();
    ctx = original_ctx;
    ctx.pc = entry_ctx.gpr[31];
}

void trampoline_body(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    Entry *found = find_entry(ctx.pc);
    if (found == nullptr) {
        rt.unsupported(ctx.pc, 0u, "decomp trampoline reached for an unregistered address");
        return;
    }
    Entry &entry = *found;
    static const bool notes = type_notes::enabled();
    if (notes) type_notes::note(rt.memory(), entry.info.address, argument_registers(ctx));
    if (g_mode == DecompMode::On) {
        run_decompiled(entry, rt, ctx);
        return;
    }
    if (g_in_case) {
        if (g_phase != ImportPhase::Replaying) {
            entry.original(rt, ctx);
            return;
        }
        if (!entry.info.nested) {
            run_called_original(entry.info.address, entry.original, rt, ctx);
            return;
        }
        if (std::find(g_nested_ran.begin(), g_nested_ran.end(), &entry) == g_nested_ran.end())
            g_nested_ran.push_back(&entry);
        // A function ending in tail_call leaves ctx.pc at its target, which the dispatcher
        // that called this trampoline (run_to_sentinel or call_guest; chained calls check ctx.pc) runs next.
        run_decompiled(entry, rt, ctx);
        return;
    }
    if (g_synth_mode && !g_synthetic_call) {  // synthetic runs compare only the cases run_synthetic_cases makes
        entry.original(rt, ctx);
        return;
    }
    const std::uint64_t call = entry.calls++;
    // GT_DECOMP_DENSE=0xADDR compares every call of that one function (up to the case budget), to
    // reach branches the spread-out samples miss.
    static const std::uint32_t dense = [] {
        const char *text = std::getenv("GT_DECOMP_DENSE");
        return text != nullptr ? static_cast<std::uint32_t>(std::strtoul(text, nullptr, 0)) : 0u;
    }();
    const bool sampled = g_synthetic_call || call < kFirstCases || call == entry.next_sample || entry.info.address == dense;
    if (sampled && call >= kFirstCases) entry.next_sample = next_sample_after(call);
    if (call + 1u == kFirstCases) entry.next_sample = next_sample_after(call);
    if (sampled && entry.compared + entry.skipped < g_case_budget && g_free_sentinels.empty()) ++g_unsampled_no_sentinel;
    if (!sampled || entry.compared + entry.skipped >= g_case_budget || g_free_sentinels.empty()) {  // not sampled / budget spent: run as recompiled
        entry.original(rt, ctx);
        return;
    }
    compare_case(rt, ctx, entry);
}

// The dispatcher's entry into decompiled code. A call_guest on a stopped runtime unwinds the decompiled frames with
// GuestStopped (host/guest_call.hpp); it ends here, and the dispatcher, which checks the stop, ends the run with its
// reason.
void trampoline(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    try {
        trampoline_body(rt, ctx);
    } catch (const GuestStopped &) {
    }
}

} // namespace

bool parse_decomp_mode(std::string_view text, DecompMode &mode) {
    if (text == "off") mode = DecompMode::Off;
    else if (text == "on") mode = DecompMode::On;
    else if (text == "diff") mode = DecompMode::Diff;
    else return false;
    return true;
}

void set_imports(std::vector<ImportStub> stubs) {
    g_gates.clear();
    for (ImportStub &stub : stubs) {
        const std::uint32_t address = stub.address;
        g_gates[address] = Gate{std::move(stub), nullptr};
    }
}

void note_import() noexcept { ++g_imports; }

void install_decompiled(psprecomp::Runtime &runtime, DecompMode mode, unsigned cases_per_function) {
    g_mode = mode;
    g_cases = cases_per_function;
    g_case_budget = cases_per_function;
    if (const char *synth = std::getenv("GT_SYNTH"); synth != nullptr && mode == DecompMode::Diff) {
        g_synth_mode = true;
        g_cases = static_cast<unsigned>(std::strtoul(synth, nullptr, 10));
        g_case_budget = g_cases;
    }
    if (mode == DecompMode::Off) return;
    {
        std::vector<std::pair<std::uint32_t, std::string>> registrations;
        for (const auto &function : decompiled_functions()) registrations.emplace_back(function.address, function.name);
        if (const auto duplicate = duplicate_registration(registrations))
            throw std::runtime_error("decompiled functions: " + *duplicate);
    }
    if (mode == DecompMode::Diff) {  // the import gate and the continuation sentinel only exist in diff mode
        for (auto &[address, gate] : g_gates) {
            gate.original = runtime.function_at(address);
            if (gate.original != nullptr) runtime.register_function(address, &import_gate, "import-gate:" + gate.info.name);
        }
        for (std::uint32_t slot = kSentinelSlots; slot-- > 0u;) {
            const std::uint32_t sentinel = kSentinelBase + 4u * slot;
            runtime.register_function(sentinel, &sentinel_return, "decomp-diff-sentinel");
            g_free_sentinels.push_back(sentinel);
        }
    }
    if (g_synth_mode) install_unwind_stop(runtime);
    // GT_DECOMP_ONLY=0xADDR,0xADDR... installs only those functions; the rest run recompiled. A batch's
    // gate and sabotage runs compare just the batch, so the game isn't slowed by ~25,000 cases of
    // functions already proven (docs/agents/decomp-workflow.md). The full gate still runs before a PR.
    std::optional<std::unordered_set<std::uint32_t>> only;
    if (const char *text = std::getenv("GT_DECOMP_ONLY"); text != nullptr && *text != '\0') {
        only = parse_address_list(text);
        if (!only) throw std::runtime_error(std::string("GT_DECOMP_ONLY: not a list of hex addresses: ") + text);
        for (const std::uint32_t address : *only) {
            const bool known = std::any_of(decompiled_functions().begin(), decompiled_functions().end(),
                                           [&](const DecompiledFunction &f) { return f.address == address; });
            if (!known) std::cerr << "[decomp] GT_DECOMP_ONLY: " << psprecomp::hex32(address) << " is not registered\n";
        }
    }
    // GT_DIRECT_CALLS=0 sends the calls between converted functions through the dispatcher in play too: a route run both ways has to
    // leave the same trace.
    const char *const direct_text = std::getenv("GT_DIRECT_CALLS");
    exceptions_in_cpp = mode == DecompMode::On && !only;  // no recompiled function on the way of a throw
    // Without C++ exceptions a function that throws leaves through the dispatcher (leave_through), which a direct caller would not see.
    const bool direct_calls = exceptions_in_cpp && (direct_text == nullptr || std::string_view(direct_text) != "0");
    for (const auto &function : decompiled_functions()) {
        if (only && !only->contains(function.address)) continue;
        const auto original = runtime.function_at(function.address);
        if (original == nullptr) {
            std::cerr << "[decomp] " << function.name << ": no recompiled function at "
                      << psprecomp::hex32(function.address) << ", not installed\n";
            continue;
        }
        g_entries.emplace(function.address, Entry{function, original});
        runtime.register_function(function.address, &trampoline, std::string("decomp:") + function.name);
        if (direct_calls) allow_direct_calls(function.address);
    }
    if (direct_calls && !g_gates.empty()) {
        const auto [first, last] = std::ranges::minmax(g_gates | std::views::keys);
        allow_direct_system_calls(first, last);
    }
    index_entries();
    if (g_synth_mode) install_terminal_stops(runtime);
    std::cerr << "[decomp] mode=" << (mode == DecompMode::On ? "on" : "diff") << " functions=" << g_entries.size()
              << " cases/function=" << cases_per_function << "\n";
}

bool synthetic_mode() { return g_synth_mode; }

// Resident set of this process in bytes (/proc/self/statm), 0 when unreadable: the search stops a function early when its child grows.
static std::uint64_t resident_bytes() {
    std::ifstream statm("/proc/self/statm");
    std::uint64_t pages = 0u, resident = 0u;
    if (!(statm >> pages >> resident)) return 0u;
    return resident * static_cast<std::uint64_t>(sysconf(_SC_PAGESIZE));
}

void run_synthetic_cases(psprecomp::Runtime &rt, const psprecomp::AllegrexContext &thread, std::uint64_t seed) {
    if (!g_synth_mode) return;
    SynthLayout layout;
    layout.arena_bytes = 0x10000u;
    layout.arena_base = (thread.gpr[29] & ~0xFFFFu) - 0x100000u;  // 1 MiB below the thread's stack
    // Trivial real functions for the arena's tables, so a virtual call through an arena object lands on code that
    // returns: `jr $ra` with a delay slot that sets v0 (`li v0, K` or `move v0, zero`). One that leaves v0 alone made
    // its caller's v0 the jump target in the original and 0 in the decompiled run (call_guest does not load the
    // target into v0): 9 of the first 20 synthetic mismatches.
    // Chosen from the code alone, decompiled or not, so the inputs depend neither on GT_DECOMP_ONLY nor on what later
    // batches register (leaving the registered ones out changed every function's inputs with each batch). A decompiled
    // one runs its decompiled version in the decompiled run, which its own cases already compare.
    constexpr std::uint32_t kTextBegin = 0x08804028u, kTextEnd = 0x08C7A7DCu;
    for (std::uint32_t address = kTextBegin; address < kTextEnd && layout.leaf_functions.size() < 64u; address += 4u) {
        const std::uint32_t slot = rt.memory().load32(address + 4u);
        if (rt.memory().load32(address) == 0x03E00008u && ((slot & 0xFFFF0000u) == 0x24020000u || slot == 0x00001021u) &&
            rt.function_at(address) != nullptr)
            layout.leaf_functions.push_back(address);
    }
    // Live objects (spec addendum 2026-10-26): heap words that point to RAM whose first word is a vtable (an address in
    // .rodata / .data whose first word is a function), distinct and sorted, at most 4096 evenly spaced.
    {
        constexpr std::uint32_t kHeapBegin = 0x08D80000u, kDataBegin = 0x08C7A7DCu, kDataEnd = 0x08DA0000u;
        const auto is_object = [&](std::uint32_t address) {
            if (address < kHeapBegin || address >= layout.arena_base || (address & 3u) != 0u) return false;
            const std::uint32_t table = rt.memory().load32(address);
            if (table < kDataBegin || table >= kDataEnd || (table & 3u) != 0u) return false;
            const std::uint32_t first = rt.memory().load32(table);
            return first >= kTextBegin && first < kTextEnd && rt.function_at(first) != nullptr;
        };
        std::set<std::uint32_t> found;
        for (std::uint32_t address = kHeapBegin; address < layout.arena_base; address += 4u) {
            const std::uint32_t value = rt.memory().load32(address);
            if (is_object(value)) found.insert(value);
        }
        std::vector<std::uint32_t> all(found.begin(), found.end());
        constexpr std::size_t kMaxLive = 4096u;
        if (all.size() <= kMaxLive) layout.live_objects = all;
        else
            for (std::size_t i = 0; i < kMaxLive; ++i) layout.live_objects.push_back(all[i * all.size() / kMaxLive]);
    }
    // Class-matched a0 (spec 2026-11-10-recorded-arguments-design.md): a function inside a vtable run of .rodata/.data
    // gets, as a0, a live object of that class when one exists (GT_SYNTH_CLASS=0 turns it off, for comparing runs).
    if (const char *off = std::getenv("GT_SYNTH_CLASS"); off == nullptr || std::strcmp(off, "0") != 0) {
        constexpr std::uint32_t kT0 = 0x08804028u, kT1 = 0x08C7A7DCu, kD1 = 0x08DA0000u;
        const auto runs = find_vtable_runs(
            kT1, kD1, [&](std::uint32_t address) { return rt.memory().load32(address); },
            [&](std::uint32_t word) { return word >= kT0 && word < kT1 && rt.function_at(word) != nullptr; });
        std::vector<std::pair<std::uint32_t, std::uint32_t>> objects;
        for (const std::uint32_t object : layout.live_objects) objects.emplace_back(object, rt.memory().load32(object));
        layout.class_instances = class_instances(runs, objects);
        std::cerr << "[decomp] synthetic: " << layout.class_instances.size() << " functions have a live instance of their class\n";
    }
    std::uint8_t *const arena = rt.memory().raw_pointer(layout.arena_base, layout.arena_bytes);
    if (arena == nullptr) {
        rt.stop("synthetic cases: the arena is not guest RAM");
        return;
    }
    std::cerr << "[decomp] synthetic cases: " << g_cases << " per function, seed " << seed << ", arena "
              << psprecomp::hex32(layout.arena_base) << ", " << layout.leaf_functions.size() << " trivial functions, "
              << layout.live_objects.size() << " live objects\n";
    // Each function's cases run in a forked child (fork copies the emulator's state, copy-on-write): a case that loops
    // inside one recompiled function (the dispatcher's bounds never see it), crashes the host or stops the runtime
    // ends only that child. The parent keeps GT_SYNTH_JOBS children running and kills one after kChildSeconds.
    const unsigned jobs = [] {
        const char *text = std::getenv("GT_SYNTH_JOBS");
        if (text != nullptr) return std::max(1u, static_cast<unsigned>(std::strtoul(text, nullptr, 10)));
        return std::getenv("GT_SYNTH_SEARCH") != nullptr ? 3u : 6u;  // a search child keeps its cases' state: fewer at once
    }();
    // GT_SYNTH_SEARCH (spec 2026-11-11-coverage-guided-synthetic-inputs-design.md): cases after the normal ones, steered by new
    // counters; GT_SYNTH_SEARCH_SECONDS (default 10) bounds a function's search and the child may run that long more.
    const unsigned search_cases = [] {
        const char *text = std::getenv("GT_SYNTH_SEARCH");
        return text != nullptr ? static_cast<unsigned>(std::strtoul(text, nullptr, 10)) : 0u;
    }();
    const unsigned search_seconds = [] {
        const char *text = std::getenv("GT_SYNTH_SEARCH_SECONDS");
        return text != nullptr ? static_cast<unsigned>(std::strtoul(text, nullptr, 10)) : 10u;
    }();
    const bool can_search = search_cases != 0u && __llvm_profile_begin_counters != nullptr && __llvm_profile_end_counters != nullptr;
    if (search_cases != 0u && !can_search)
        std::cerr << "[decomp] GT_SYNTH_SEARCH needs a coverage build (tools.decomp_gate coverage --synth --search): no search\n";
    const int kChildSeconds = 10 + (can_search ? static_cast<int>(search_seconds) : 0);
    // Generator v2: GT_SYNTH_V2=<n> cases per function after the v1 ones (default 8, 0 = off); shapes from config/synth_shapes.txt
    // (GT_SYNTH_SHAPES=<file>, optional).
    constexpr unsigned kMaxV2Cases = 64u;
    g_v2_cases = 8u;
    if (const char *v2_env = std::getenv("GT_SYNTH_V2"); v2_env != nullptr) {
        unsigned requested = 0u;
        if (!parse_case_count(v2_env, UINT32_MAX, requested))
            throw std::runtime_error(std::string("GT_SYNTH_V2 must be a number of cases (decimal digits), got '") + v2_env + "'");
        if (requested > kMaxV2Cases) std::cerr << "[decomp] GT_SYNTH_V2=" << requested << " clamped to " << kMaxV2Cases << "\n";
        g_v2_cases = requested > kMaxV2Cases ? kMaxV2Cases : requested;
    }
    const unsigned v2_cases = g_v2_cases;
    // Optional shapes (config/synth_shapes.txt, or GT_SYNTH_SHAPES=<file>, which must then exist): a parse error or a duplicate fails the run.
    std::map<std::uint32_t, Shape> shapes;
    if (v2_cases != 0u) {
        const char *shapes_env = std::getenv("GT_SYNTH_SHAPES");
        const std::string shapes_path = shapes_env != nullptr ? shapes_env : "config/synth_shapes.txt";
        std::ifstream shapes_file(shapes_path);
        if (!shapes_file) {
            if (shapes_env != nullptr) throw std::runtime_error("GT_SYNTH_SHAPES: cannot read " + shapes_path);
        } else {
            std::ostringstream text;
            text << shapes_file.rdbuf();
            std::string shapes_error;
            shapes = parse_shapes(text.str(), &shapes_error, kDataSegmentBegin, kDataSegmentEnd);
            if (!shapes_error.empty()) throw std::runtime_error(shapes_path + ": " + shapes_error);
            std::cerr << "[decomp] synthetic shapes: " << shapes.size() << " functions\n";
            for (const auto &[address, shape] : shapes)
                if (!shape.globals.empty()) g_global_shapes.insert(address);
        }
    }
    // The corpus: recipes that earlier searches found (config/synth_corpus/<ADDRESS>.txt; GT_SYNTH_CORPUS=<dir>, "off" disables).
    std::map<std::uint32_t, std::vector<Recipe>> corpus;
    {
        const char *dir_env = std::getenv("GT_SYNTH_CORPUS");
        const std::string dir = dir_env != nullptr ? dir_env : "config/synth_corpus";
        if (dir != "off" && std::filesystem::is_directory(dir)) {
            for (const auto &item : std::filesystem::directory_iterator(dir)) {
                if (item.path().extension() != ".txt") continue;
                std::ifstream file(item.path());
                std::string line;
                if (!std::getline(file, line) || line != "# layout 1") continue;
                bool other_generator = false;  // `# generator N` (default 1): recipes of another generator index other inputs
                while (std::getline(file, line)) {
                    if (line.rfind("# generator ", 0) == 0 && line != "# generator 1") other_generator = true;
                    std::uint32_t function = 0u;
                    Recipe recipe;
                    if (!other_generator && parse_recipe(line, function, recipe, kDataSegmentBegin, kDataSegmentEnd)) corpus[function].push_back(recipe);
                }
            }
            std::size_t total = 0u;
            for (const auto &[function, recipes] : corpus) total += recipes.size();
            std::cerr << "[decomp] synthetic corpus: " << total << " recipes for " << corpus.size() << " functions\n";
        }
    }
    // Per-case timeout (spec 2026-12-21-synth-small-gate-features-design.md B3). A child is killed when one case runs longer than
    // GT_SYNTH_CASE_SECONDS (default 3, 0 = off; GT_SYNTH_RESUME=off too): its tally up to the last finished case is kept, the case
    // is counted (original run: not comparable; decompiled run after the original returned: a mismatch) and a continuation child
    // starts at the next case. At most kMaxResumes continuations per function, then the rest is skipped.
    const double case_seconds = [] {
        const char *text = std::getenv("GT_SYNTH_CASE_SECONDS");
        return text != nullptr ? std::strtod(text, nullptr) : 3.0;
    }();
    const bool progress_enabled = case_seconds > 0.0 && [] {
        const char *text = std::getenv("GT_SYNTH_RESUME");
        return text == nullptr || std::string(text) != "off";
    }();
    constexpr unsigned kMaxResumes = 4u;
    // A decompiled run may take kSlowFactor x the original's time on the case (at least case_seconds), never more than
    // kMaxCaseSeconds; a function's hung cases together are held to kHangBudgetSeconds (the rest of its cases is not run). This bounds
    // the time a looping body costs the whole scene: ~22.8k functions run side by side and a loaded machine stretches every clock.
    const double kSlowFactor = [] { const char *t = std::getenv("GT_SYNTH_SLOW_FACTOR"); return t != nullptr ? std::strtod(t, nullptr) : 20.0; }();
    constexpr double kMaxCaseSeconds = 8.0;
    constexpr double kHangBudgetSeconds = 12.0;
    std::vector<std::pair<double, std::uint32_t>> function_seconds;  // wall time of each function's children, for the slowest list
    const auto total_ordinals = [&](std::uint32_t address) {
        return g_cases + v2_cases + static_cast<unsigned>(corpus.count(address) != 0u ? corpus.at(address).size() : 0u);
    };
    struct Child {
        Entry *entry;
        int fd;
        std::string output;
        std::chrono::steady_clock::time_point started;
        std::chrono::steady_clock::time_point case_started;
        std::size_t scanned;  // output bytes already looked at for [p] lines
        bool in_flight;       // a case started and has not finished
        bool in_decompiled;   // ... and its original run returned (the decompiled run is on)
        std::chrono::steady_clock::time_point decompiled_started;
        double original_seconds;  // how long that original run took
        unsigned start;       // first case ordinal this child runs
        unsigned resumes;     // continuations before it
    };
    std::map<pid_t, Child> children;
    unsigned done = 0u, hung = 0u;
    bool spawn_failed = false;
    const auto started = std::chrono::steady_clock::now();
    const auto spawn = [&](Entry &entry, unsigned start, unsigned resumes) -> bool {
        const std::uint32_t address = entry.info.address;
        int pipe_fds[2];
        if (pipe(pipe_fds) != 0) {
            rt.stop("synthetic cases: pipe failed");
            return false;
        }
        const pid_t pid = fork();
        if (pid == 0) {  // the child: this function's cases, its counters to the pipe, then _exit (no parent cleanup)
            close(pipe_fds[0]);
#ifdef __linux__
            // No core dump: writing one keeps the crashed child's pipe open for seconds, and the parent reads that as a hang.
            prctl(PR_SET_DUMPABLE, 0);
#endif
            g_mismatch_cases.clear();
            const Entry base = entry;  // earlier segments' tally is in the parent's entry: this child reports its own deltas
            g_progress_fd = progress_enabled ? pipe_fds[1] : -1;
            const unsigned corpus_count = static_cast<unsigned>(corpus.count(address) != 0u ? corpus[address].size() : 0u);
            const unsigned v2_begin = g_cases + corpus_count;  // ordinals: v1 cases, corpus recipes, v2 cases
            std::string sent_mismatch = base.first_mismatch, sent_skip = base.first_skip;
            std::set<std::string> sent_cases;
            const auto begin_case = [&](unsigned ord) {
                g_case_ordinal = ord;
                send_progress("[p] start " + std::to_string(ord) + "\n");
            };
            const auto end_case = [&](unsigned ord, unsigned v2c, unsigned v2e) {
                if (g_progress_fd < 0) return;
                const auto one_line = [](std::string text) {
                    for (char &c : text) if (c == '\n') c = ' ';
                    return text;
                };
                std::ostringstream line;
                if (entry.first_mismatch != sent_mismatch) { sent_mismatch = entry.first_mismatch; line << "[p] mm " << one_line(sent_mismatch) << '\n'; }
                if (entry.first_skip != sent_skip) { sent_skip = entry.first_skip; line << "[p] sk " << one_line(sent_skip) << '\n'; }
                for (const std::string &mismatch_case : g_mismatch_cases)
                    if (sent_cases.insert(mismatch_case).second) line << "[p] case " << one_line(mismatch_case) << '\n';
                line << "[p] done " << ord << ' ' << entry.compared - base.compared << ' ' << entry.equal - base.equal << ' '
                     << entry.mismatched - base.mismatched << ' ' << entry.skipped - base.skipped << ' '
                     << entry.informative - base.informative << ' ' << v2c << ' ' << v2e << ' ' << entry.unwound_cases - base.unwound_cases
                     << ' ' << entry.unwound_equal - base.unwound_equal << ' ' << entry.terminal_cases - base.terminal_cases << ' '
                     << entry.terminal_equal - base.terminal_equal << '\n';
                send_progress(line.str());
            };
            g_case_budget = g_cases + v2_cases + static_cast<unsigned>(corpus.count(address) != 0u ? corpus[address].size() : 0u) + (can_search ? search_cases : 0u);  // the parent's entry already counts the cases of earlier segments
            const auto run_case = [&](const SynthInputs &inputs, unsigned index) {
                std::memcpy(arena, inputs.arena.data(), layout.arena_bytes);  // little-endian host and guest
                std::vector<ScenePoke> pokes = scene_pokes(address, index);
                pokes.insert(pokes.end(), inputs.pokes.begin(), inputs.pokes.end());  // global holders of a v2 shape
                std::vector<std::uint32_t> poked_before;
                for (const ScenePoke &poke : pokes) {
                    poked_before.push_back(rt.memory().load32(poke.address));
                    rt.memory().store32(poke.address, poke.value);
                }
                psprecomp::AllegrexContext ctx = thread;
                for (unsigned r = 0; r < 8u; ++r) ctx.gpr[4u + r] = inputs.gpr[r];
                for (unsigned r = 0; r < 8u; ++r) ctx.fpr[12u + r] = std::bit_cast<float>(inputs.fpr[r]);
                ctx.gpr[29] = (thread.gpr[29] - 0x400u) & ~0xFu;  // a margin below the thread's live frame
                ctx.gpr[31] = 0u;
                ctx.pc = address;
                g_synthetic_call = true;
                g_scripted_replies = inputs.replies;
                try {
                    trampoline_body(rt, ctx);
                } catch (...) {
                }
                g_synthetic_call = false;
                g_scripted_replies.clear();
                // reverse order, so a word poked twice (a scene poke and a global holder at the same address) ends at its original
                for (std::size_t k = pokes.size(); k-- > 0u;) rt.memory().store32(pokes[k].address, poked_before[k]);
                // a stop inside the original's run ends only that case (not comparable)
                if (rt.stopped()) rt.clear_stop();
            };
            const auto non_zero_counters = [&]() {
                std::uint64_t count = 0u;
                const auto *begin = reinterpret_cast<const std::uint64_t *>(__llvm_profile_begin_counters());
                const auto *end = reinterpret_cast<const std::uint64_t *>(__llvm_profile_end_counters());
                for (const std::uint64_t *p = begin; p < end; ++p) count += *p != 0u;
                return count;
            };
            std::vector<Recipe> found;  // what the search keeps: recipes that reached a new counter
            std::uint64_t seen = can_search ? non_zero_counters() : 0u;
            for (unsigned index = 0; index < g_cases && !rt.stopped(); ++index) {
                if (index >= start) {
                    begin_case(index);
                    run_case(make_synth_case(address, index, seed, layout), index);
                    end_case(index, 0u, 0u);
                }
                if (can_search) {
                    const std::uint64_t now = non_zero_counters();
                    if (now > seen) found.push_back(Recipe{index, seed, {}});
                    seen = now;
                }
            }
            if (const auto it = corpus.find(address); it != corpus.end())
                for (unsigned j = 0; j < it->second.size(); ++j) {
                    const Recipe &recipe = it->second[j];
                    if (rt.stopped()) break;
                    if (g_cases + j < start) continue;
                    begin_case(g_cases + j);
                    run_case(make_recipe_case(address, recipe, layout), recipe.index);
                    end_case(g_cases + j, 0u, 0u);
                    if (can_search) seen = non_zero_counters();
                    if (can_search) found.push_back(recipe);  // already known: parents for the search, not printed again
                }
            std::vector<std::string> printed;
            if (can_search && std::getenv("GT_SYNTH_SEARCH_DEBUG") != nullptr)
                std::fprintf(stderr, "[search] %08X counters %zu non-zero %llu stopped %d\n", address,
                             static_cast<std::size_t>((reinterpret_cast<const std::uint64_t *>(__llvm_profile_end_counters()) - reinterpret_cast<const std::uint64_t *>(__llvm_profile_begin_counters()))),
                             static_cast<unsigned long long>(seen), rt.stopped() ? 1 : 0);
            if (can_search && start == 0u && !rt.stopped()) {  // a resumed child does not search
                const std::uint64_t rss_start = resident_bytes();
                constexpr std::uint64_t kSearchGrowth = 768ull << 20;  // stop a function's search after its child grew this much
                MutationRandom random{seed * 0x9E3779B97F4A7C15ull ^ address};
                const auto limit = std::chrono::steady_clock::now() + std::chrono::seconds(search_seconds);
                unsigned idle = 0u;
                const unsigned idle_limit = [] { const char *t = std::getenv("GT_SYNTH_SEARCH_IDLE"); return t != nullptr ? static_cast<unsigned>(std::strtoul(t, nullptr, 10)) : 40u; }();
                for (unsigned step = 0; step < search_cases && idle < idle_limit && std::chrono::steady_clock::now() < limit && !rt.stopped() &&
                                      resident_bytes() < rss_start + kSearchGrowth; ++step) {
                    Recipe parent{g_cases + random.below(256u), seed, {}};
                    if (!found.empty() && random.below(10u) != 0u) parent = found[random.below(static_cast<std::uint32_t>(found.size()))];
                    const Recipe child = mutate_recipe(address, parent, random, layout, hot_offsets(make_recipe_case(address, parent, layout), layout));
                    run_case(make_recipe_case(address, child, layout), child.index);
                    const std::uint64_t now = non_zero_counters();
                    if (now > seen) {
                        seen = now;
                        idle = 0u;
                        found.push_back(child);
                        printed.push_back("[corpus] " + format_recipe(address, child));
                    } else {
                        ++idle;
                    }
                }
            }
            if (can_search && std::getenv("GT_SYNTH_SEARCH_DEBUG") != nullptr)
                std::fprintf(stderr, "[search] %08X done: compared %u skipped %u found %zu non-zero %llu\n", address, entry.compared, entry.skipped, printed.size(), static_cast<unsigned long long>(seen));
            const auto send = [&](const std::string &text) {
                for (std::size_t written = 0; written < text.size();) {
                    const ssize_t n = write(pipe_fds[1], text.data() + written, text.size() - written);
                    if (n <= 0) break;
                    written += static_cast<std::size_t>(n);
                }
            };
            std::ostringstream out;
            out << entry.compared - base.compared << ' ' << entry.equal - base.equal << ' ' << entry.mismatched - base.mismatched << ' '
                << entry.skipped - base.skipped << ' ' << entry.informative - base.informative << '\n' << entry.first_mismatch << '\n' << entry.first_skip << '\n';
            for (const std::string &mismatch_case : g_mismatch_cases) out << mismatch_case << '\n';
            for (const std::string &line : printed) out << line << '\n';
            if (v2_cases != 0u) out << "[v1-end]\n";  // the v1 results are safe from here: a kill during the v2 cases loses only those
            send(out.str());
            if (v2_cases != 0u) {  // generator v2 (spec 2026-11-19-synthetic-pointer-graphs-design.md): after the v1 report, own results
                const Entry before = entry;
                const std::set<std::string> known_mismatches = g_mismatch_cases;
                const bool shaped = shapes.count(address) != 0u;
                std::string shape_skip;  // why the shape's first failed case was dropped: the reason to correct it by, not a random v1 case's
                for (unsigned k = 0; k < v2_cases && !rt.stopped(); ++k) {
                    if (v2_begin + k < start) continue;
                    begin_case(v2_begin + k);
                    const std::string v1_skip = entry.first_skip;
                    if (shaped) entry.first_skip.clear();
                    run_case(make_synth_case_v2(address, k, seed, layout, &shapes), g_cases + k);
                    if (shaped) {
                        if (shape_skip.empty()) shape_skip = entry.first_skip;
                        if (!v1_skip.empty()) entry.first_skip = v1_skip;
                    }
                    end_case(v2_begin + k, entry.compared - before.compared, entry.equal - before.equal);
                }
                std::ostringstream tail;
                tail << "[v2] " << entry.compared - before.compared << ' ' << entry.equal - before.equal << ' ' << entry.mismatched - before.mismatched
                     << ' ' << entry.skipped - before.skipped << ' ' << entry.informative - before.informative << '\n';
                if (entry.mismatched != before.mismatched && !entry.first_mismatch.empty() && entry.first_mismatch != before.first_mismatch)
                    tail << "[v2-mismatch] " << entry.first_mismatch << '\n';
                if (!shape_skip.empty()) tail << "[v2-skip] " << shape_skip << '\n';
                else if (before.first_skip.empty() && !entry.first_skip.empty()) tail << "[v2-skip] " << entry.first_skip << '\n';
                for (const std::string &mismatch_case : g_mismatch_cases)
                    if (known_mismatches.count(mismatch_case) == 0u) tail << mismatch_case << '\n';
                send(tail.str());
            }
            send("[scripted] " + std::to_string(entry.scripted_calls) + ' ' + std::to_string(entry.scripted_cases) + ' ' +
                 std::to_string(entry.scripted_equal) + '\n');
            send("[unwound] " + std::to_string(entry.unwound_cases - base.unwound_cases) + ' ' +
                 std::to_string(entry.unwound_equal - base.unwound_equal) + '\n');
            send("[terminal] " + std::to_string(entry.terminal_cases - base.terminal_cases) + ' ' +
                 std::to_string(entry.terminal_equal - base.terminal_equal) + '\n');
            if (entry.excused_cases != base.excused_cases) send("[excused] " + std::to_string(entry.excused_cases - base.excused_cases) + '\n');
            if (__llvm_profile_get_size_for_buffer != nullptr && __llvm_profile_write_buffer != nullptr) {
                if (const char *pattern = std::getenv("LLVM_PROFILE_FILE"); pattern != nullptr) {
                    const std::string path(pattern);
                    std::vector<char> profile(__llvm_profile_get_size_for_buffer());
                    if (__llvm_profile_write_buffer(profile.data()) == 0) {
                        const std::string file = path.substr(0, path.rfind('/') + 1) + std::to_string(getpid()) + ".profraw";
                        std::ofstream(file, std::ios::binary).write(profile.data(), static_cast<std::streamsize>(profile.size()));
                    }
                }
            }
            _exit(0);
        }
        close(pipe_fds[1]);
        if (pid < 0) {
            close(pipe_fds[0]);
            rt.stop("synthetic cases: fork failed");
            return false;
        }
        const auto now = std::chrono::steady_clock::now();
        children.emplace(pid, Child{&entry, pipe_fds[0], {}, now, now, 0u, false, false, now, 0.0, start, resumes});
        return true;
    };
    enum class Kill { None, Segment, Case };
    const auto finish = [&](pid_t pid, Child &child, Kill kill_kind) {
        int status = 0;
        waitpid(pid, &status, 0);
        const bool killed = kill_kind != Kill::None;
        if (killed) {  // the dead child's last lines are still in the pipe
            char buffer[4096];
            for (ssize_t n; (n = read(child.fd, buffer, sizeof buffer)) > 0;) child.output.append(buffer, static_cast<std::size_t>(n));
        }
        close(child.fd);
        Entry &entry = *child.entry;
        const std::uint32_t address = entry.info.address;
        function_seconds.emplace_back(std::chrono::duration<double>(std::chrono::steady_clock::now() - child.started).count(), address);
        Progress progress;
        const std::string output = strip_progress(child.output, progress);
        const unsigned total = total_ordinals(address);
        // A child that died of a signal in the middle of a case is handled like one stopped there: its tally up to that case is
        // kept, the case is counted by the side that was running, and the rest of the cases still run.
        const bool crashed = !killed && WIFSIGNALED(status);
        if ((kill_kind == Kill::Case || crashed) && progress.in_flight) {
            entry.compared += progress.compared;
            entry.equal += progress.equal;
            entry.mismatched += progress.mismatched;
            entry.skipped += progress.skipped;
            entry.informative += progress.informative;
            entry.v2_compared += progress.v2_compared;
            entry.v2_equal += progress.v2_equal;
            entry.unwound_cases += progress.unwound_cases;
            entry.unwound_equal += progress.unwound_equal;
            entry.terminal_cases += progress.terminal_cases;
            entry.terminal_equal += progress.terminal_equal;
            entry.calls += progress.compared + progress.skipped + 1u;  // the hung case too
            if (entry.first_mismatch.empty()) entry.first_mismatch = progress.first_mismatch;
            if (entry.first_skip.empty()) entry.first_skip = progress.first_skip;
            for (const std::string &line : progress.case_lines)
                if (g_mismatch_cases.size() < kMaxMismatchCases) g_mismatch_cases.insert(line);
            const std::string ordinal_text = std::to_string(progress.ordinal);
            if (progress.in_decompiled) {  // the original returned: a body that never does is a difference
                ++entry.compared;
                ++entry.mismatched;
                ++entry.hung_decompiled;
                if (progress.ordinal >= total - v2_cases) ++entry.v2_compared;
                if (entry.first_mismatch.empty() && crashed)
                    entry.first_mismatch = "decompiled run crashed (signal " + std::to_string(WTERMSIG(status)) + ") where the original returned (case " + ordinal_text + ")";
                else if (entry.first_mismatch.empty())
                    entry.first_mismatch = "decompiled run hung where the original returned (case " + ordinal_text + ", the original took " +
                                           std::to_string(child.original_seconds) + " s, the decompiled run was stopped after " +
                                           std::to_string(std::min(kMaxCaseSeconds, std::max(case_seconds, kSlowFactor * child.original_seconds))) + " s)";
                if (g_mismatch_cases.size() < kMaxMismatchCases) g_mismatch_cases.insert(psprecomp::hex32(address) + " nested -");
                else ++g_mismatch_cases_dropped;
            } else {
                ++entry.skipped;
                ++entry.hung_original;
                if (entry.first_skip.empty())
                    entry.first_skip = crashed ? "original crashed (signal " + std::to_string(WTERMSIG(status)) + ", case " + ordinal_text + ")"
                                               : "original hung (case " + ordinal_text + ")";
            }
            const unsigned next = progress.ordinal + 1u;
            if (next < total) {
                entry.hang_seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - child.case_started).count();
                if (child.resumes < kMaxResumes && entry.hang_seconds < kHangBudgetSeconds) {
                    if (!spawn(entry, next, child.resumes + 1u)) spawn_failed = true;
                } else {
                    entry.skipped += total - next;
                    entry.calls += total - next;
                    if (entry.first_skip.empty() || entry.first_skip.rfind("original hung", 0) == 0 || entry.first_skip.rfind("original crashed", 0) == 0)
                        entry.first_skip = "synthetic: more than " + std::to_string(child.resumes + 1u) + " cases hung or crashed (" + std::to_string(static_cast<int>(entry.hang_seconds)) + " s), the remaining " +
                                           std::to_string(total - next) + " were not run";
                }
            }
            return;
        }
        const ChildReport report = parse_child_report(output, killed, g_v2_cases != 0u);
        if (report.ok) {
            entry.compared += report.compared;
            entry.equal += report.equal;
            entry.mismatched += report.mismatched;
            entry.skipped += report.skipped;
            entry.informative += report.informative;
            entry.v2_compared += report.v2_compared;
            entry.v2_equal += report.v2_equal;
            entry.scripted_calls += report.scripted_calls;
            entry.scripted_cases += report.scripted_cases;
            entry.scripted_equal += report.scripted_equal;
            entry.unwound_cases += report.unwound_cases;
            entry.unwound_equal += report.unwound_equal;
            entry.terminal_cases += report.terminal_cases;
            entry.excused_cases += report.excused_cases;
            entry.terminal_equal += report.terminal_equal;
            entry.calls += report.compared + report.skipped;
            if (!report.first_mismatch.empty()) entry.first_mismatch = report.first_mismatch;
            if (!report.first_skip.empty()) entry.first_skip = report.first_skip;
            if (report.v2_lost) {
                const unsigned v2_run = std::min(g_v2_cases, total - std::max(child.start, total - g_v2_cases));
                entry.skipped += v2_run;
                entry.calls += v2_run;
                if (entry.first_skip.empty()) entry.first_skip = "synthetic: the v2 cases hung or ended without a report (v1 results kept)";
            }
            for (const std::string &line : report.other_lines)
                if (line.rfind("[corpus] ", 0) == 0) std::cerr << line << "\n";
                else if (g_mismatch_cases.size() < kMaxMismatchCases) g_mismatch_cases.insert(line);
        } else {
            const unsigned lost = child.start == 0u ? g_cases : total - child.start;
            entry.skipped += lost;
            entry.calls += lost;
            if (entry.first_skip.empty())
                entry.first_skip = killed ? "synthetic: hung (killed after " + std::to_string(kChildSeconds) + " s)"
                                          : WIFSIGNALED(status) ? "synthetic: the case process ended without a report (signal " + std::to_string(WTERMSIG(status)) + ")"
                                                     : "synthetic: the case process ended without a report";
            ++hung;
        }
        if (++done % 500u == 0u)
            std::cerr << "[decomp] synthetic: " << done << " / " << g_entries.size() << " functions, "
                      << std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - started).count()
                      << " s\n";
    };
    const auto poll_children = [&](int timeout_ms) {
        std::vector<pollfd> fds;
        std::vector<pid_t> pids;
        for (auto &[pid, child] : children) {
            fds.push_back({child.fd, POLLIN, 0});
            pids.push_back(pid);
        }
        poll(fds.data(), fds.size(), timeout_ms);
        for (std::size_t i = 0; i < fds.size(); ++i) {
            Child &child = children.at(pids[i]);
            bool ended = false;
            if (fds[i].revents & (POLLIN | POLLHUP)) {
                char buffer[4096];
                const ssize_t n = read(child.fd, buffer, sizeof buffer);
                if (n > 0) child.output.append(buffer, static_cast<std::size_t>(n));
                else ended = true;
            }
            const bool segment_late = std::chrono::steady_clock::now() - child.started > std::chrono::seconds(kChildSeconds);
            // [p] lines seen so far: which case is in flight, and since when
            for (std::size_t end; (end = child.output.find('\n', child.scanned)) != std::string::npos; child.scanned = end + 1u) {
                if (child.output.compare(child.scanned, 10u, "[p] start ") == 0) {
                    child.in_flight = true;
                    child.in_decompiled = false;
                    child.case_started = std::chrono::steady_clock::now();
                } else if (child.output.compare(child.scanned, 8u, "[p] dec ") == 0) {
                    child.in_decompiled = true;
                    child.decompiled_started = std::chrono::steady_clock::now();
                    child.original_seconds = std::chrono::duration<double>(child.decompiled_started - child.case_started).count();
                } else if (child.output.compare(child.scanned, 9u, "[p] done ") == 0) {
                    child.in_flight = false;
                    child.in_decompiled = false;
                }
            }
            // The original's run is held to case_seconds. The decompiled run, started after the original returned, is held to
            // max(case_seconds, kSlowFactor x the original's own time on this case), at most kMaxCaseSeconds: a body that is only
            // slower than the original (a loaded machine, many children at once) is not a hang; one that never returns still is.
            const auto now = std::chrono::steady_clock::now();
            const double allowed = child.in_decompiled
                                       ? std::min(kMaxCaseSeconds, std::max(case_seconds, kSlowFactor * child.original_seconds))
                                       : case_seconds;
            const double running = std::chrono::duration<double>(now - (child.in_decompiled ? child.decompiled_started : child.case_started)).count();
            const bool case_late = progress_enabled && child.in_flight && !ended && running > allowed;
            // the segment limit does not cut a decompiled run that is still inside its allowance
            const bool late = segment_late && !(progress_enabled && child.in_flight && child.in_decompiled && !case_late);
            if ((late || case_late) && !ended) kill(pids[i], SIGKILL);
            if (ended || late || case_late) {
                finish(pids[i], child, ended ? Kill::None : case_late ? Kill::Case : Kill::Segment);
                children.erase(pids[i]);
            }
        }
    };
    std::cerr.flush();
    for (auto &[address, entry] : g_entries) {
        while (children.size() >= jobs) poll_children(100);
        if (spawn_failed || !spawn(entry, 0u, 0u)) return;
    }
    while (!children.empty()) poll_children(100);
    std::sort(function_seconds.begin(), function_seconds.end(), std::greater<>());
    for (std::size_t i = 0; i < function_seconds.size() && i < 12u; ++i)
        std::cerr << "[decomp] synthetic: slow child " << psprecomp::hex32(function_seconds[i].second) << " " << function_seconds[i].first << " s\n";
    std::cerr << "[decomp] synthetic: " << done << " functions in "
              << std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - started).count()
              << " s, " << hung << " hung or crashed\n";
}

int decomp_report() {
    type_notes::save();
    if (g_mode == DecompMode::Off) return 0;
    int status = 0;
    if (g_mode == DecompMode::On)
        std::cerr << "[decomp] threads: " << turns::stacks() << " stacks, " << turns::turns_given() << " turns given, deepest stack "
                  << turns::deepest_stack() / 1024u << " KiB\n";
    for (const auto &[address, entry] : g_entries) {
        std::cerr << "[decomp] " << entry.info.name << " @" << psprecomp::hex32(address);
        if (g_mode == DecompMode::On) {
            std::cerr << ": replaced\n";
            continue;
        }
        std::cerr << ": compared " << entry.compared << ", equal " << entry.equal << ", mismatched "
                  << entry.mismatched << ", not comparable " << entry.skipped << " (calls " << entry.calls
                  << ", cases that changed memory " << entry.informative << ", nested in " << entry.nested_equal
                  << " equal / " << entry.nested_mismatched << " mismatched cases)\n";
        if (g_synth_mode && g_v2_cases != 0u) std::cerr << "[decomp]   v2 cases: compared " << entry.v2_compared << ", equal " << entry.v2_equal << "\n";
        // A shape's global holders are weaker evidence than a scene: the cases they made comparable are counted on their own line.
        if (g_synth_mode && g_v2_cases != 0u && g_global_shapes.count(address) != 0u && entry.v2_compared != 0u)
            std::cerr << "[decomp]   v2 global cases: compared " << entry.v2_compared << ", equal " << entry.v2_equal << "\n";
        if (entry.hung_original + entry.hung_decompiled != 0u)
            std::cerr << "[decomp]   hung cases: " << entry.hung_original + entry.hung_decompiled << " (original " << entry.hung_original
                      << ", decompiled " << entry.hung_decompiled << ")\n";
        if (g_synth_mode && entry.scripted_cases != 0u)
            std::cerr << "[decomp]   scripted imports: " << entry.scripted_calls << " calls in " << entry.scripted_cases << " cases (equal "
                      << entry.scripted_equal << ")\n";
        if (g_synth_mode && entry.unwound_cases != 0u)
            std::cerr << "[decomp]   unwinder stop: " << entry.unwound_cases << " cases (equal " << entry.unwound_equal << ")\n";
        if (g_synth_mode && entry.terminal_cases != 0u)
            std::cerr << "[decomp]   terminal stop: " << entry.terminal_cases << " cases (equal " << entry.terminal_equal << ")\n";
        if (!entry.first_mismatch.empty()) std::cerr << "[decomp]   first mismatch: " << entry.first_mismatch << "\n";
        if (entry.excused_cases != 0u) std::cerr << "[decomp]   with its known difference: " << entry.excused_cases << " cases\n";
        if (!entry.first_skip.empty()) std::cerr << "[decomp]   first not comparable: " << entry.first_skip << "\n";
        if (entry.mismatched != 0u) status = 2;
        if (entry.compared == 0u && entry.nested_equal + entry.nested_mismatched == 0u)
            std::cerr << "[decomp]   warning: never compared in this run\n";
    }
    if (g_unsampled_no_sentinel != 0u)
        std::cerr << "[decomp] warning: " << g_unsampled_no_sentinel
                  << " sampled calls ran unchecked: every sentinel return address was held by a live continuation\n";
    for (const auto &[stop, count] : g_skips_by_import)
        std::cerr << "[decomp] not comparable, stopped at " << stop << ": " << count << " cases\n";
    for (const std::string &mismatch_case : g_mismatch_cases) std::cerr << "[decomp] mismatch case: " << mismatch_case << "\n";
    if (g_mismatch_cases_dropped != 0u)
        std::cerr << "[decomp] warning: " << g_mismatch_cases_dropped << " more mismatching cases not listed (cap "
                  << kMaxMismatchCases << ")\n";
    return status;
}

} // namespace gt
