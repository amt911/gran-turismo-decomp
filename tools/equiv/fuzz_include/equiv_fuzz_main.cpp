// tools.equiv.fuzz: the libFuzzer entry and runtime around one transformed tools.equiv harness (HARNESS, a path).
// Spec docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md. Built by tools/equiv/fuzz.py:
//   clang++ -std=c++20 -fsanitize=fuzzer -include equiv_fuzz_decl.hpp -DHARNESS="..." -I <fuzz include copy> ...
//
// One input = one entry state: every __VERIFIER_nondet_* reads the input through a decoder biased to what guest code
// needs (RAM pointers, small and special values, reuse of earlier pointers), and a word of RAM a run reads before it
// writes it is drawn once per (epoch, word) and shared by both runs. A failed __VERIFIER_assume rejects the input (the
// original's preconditions); a failed __ESBMC_assert or assert aborts, and libFuzzer saves the input: that abort is a
// mismatch. The original runs in phase 1, the decompiled side in phase 2: a time-out or the draw budget rejects the
// input in phase 1 and is a mismatch in phase 2 (the decompiled side does not end where the original did).
#include <algorithm>
#include <csetjmp>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/time.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>
#include HARNESS

namespace fz {
constexpr unsigned long kDrawBudget = 200000u;
constexpr std::uint32_t kPastEnd = 0x09800000u;
constexpr long kMicroseconds = 200000;  // the original's run; the decompiled run gets ten times as long: a slower
constexpr long kDecompiledMicroseconds = 2000000;  // but correct draft is not a hang (each phase restarts the clock)
const std::uint8_t *data;
std::size_t size, pos;
sigjmp_buf reject;
unsigned long draws;
int phase;
std::uint32_t recent[16];  // the last pointers drawn
unsigned nrecent;
std::uint32_t drawn[64];  // the last values drawn, of any kind: entry registers and RAM words alike
unsigned ndrawn;
std::unordered_map<std::uint64_t, std::uint32_t> base;
struct Dirty {
    const std::uint16_t *stamp = nullptr;
    std::vector<std::uint32_t> words;
    std::vector<std::uint8_t> seen;
};
Dirty dirty[2];
std::vector<std::unordered_map<std::uint32_t, std::uint32_t>> snapshots;

void arm() {
    itimerval timer{};
    const long limit = phase == 2 ? kDecompiledMicroseconds : kMicroseconds;
    timer.it_value.tv_sec = limit / 1000000;
    timer.it_value.tv_usec = limit % 1000000;
    setitimer(ITIMER_VIRTUAL, &timer, nullptr);
}
void disarm() {
    itimerval timer{};
    setitimer(ITIMER_VIRTUAL, &timer, nullptr);
}
[[noreturn]] void mismatch(const char *message) {
    // async-signal-safe: also called from the SIGVTALRM and SIGFPE handlers. The timer stops first: firing again
    // inside libFuzzer's crash handler would abort it before it saves the input.
    disarm();
    const char head[] = "MISMATCH ";
    (void)!write(2, head, sizeof head - 1);
    (void)!write(2, message, std::strlen(message));
    (void)!write(2, "\n", 1);
    std::abort();
}
// Words a comparison reads that neither run read are fresh draws, but not the run's: they must not spend the budget
// that tells a hang (08BA9498 was reported as one).
bool counting = true;
struct Uncounted {
    const bool saved = counting;
    Uncounted() { counting = false; }
    ~Uncounted() { counting = saved; }
};
[[noreturn]] void give_up() {
    if (phase == 2) mismatch("decompiled run does not end");
    siglongjmp(reject, 1);
}
std::uint8_t byte() { return pos < size ? data[pos++] : 0u; }
std::uint32_t u32() {
    std::uint32_t v = 0u;
    for (int i = 0; i < 4; ++i) v |= static_cast<std::uint32_t>(byte()) << (8 * i);
    return v;
}
void remember(std::uint32_t pointer) { recent[nrecent++ & 15u] = pointer; }
std::uint32_t pick();
std::uint32_t value() {
    const std::uint32_t v = pick();
    drawn[ndrawn++ & 63u] = v;
    return v;
}
std::uint32_t pick() {
    if (counting && ++draws > kDrawBudget) give_up();
    // Past the end of the input every value is one valid RAM address (heap): a short input then runs instead of
    // failing at its first load, so libFuzzer has accepted inputs to grow from (from 0, every input of 08911B80 and
    // 0889A5BC was rejected at a load through a small integer).
    if (pos >= size) return kPastEnd;
    const std::uint8_t selector = byte();
    if (selector < 32) return u32();
    if (selector < 64) return byte();
    if (selector < 176) {  // a word-aligned RAM address from 0x08800000 (the game's load base region) to the end of RAM
        const std::uint32_t offset = byte() | (static_cast<std::uint32_t>(byte()) << 8) |
                                     (static_cast<std::uint32_t>(byte()) << 16);
        const std::uint32_t pointer = 0x08800000u + (offset % 0x600000u) * 4u;
        remember(pointer);
        return pointer;
    }
    if (selector < 200) {
        static const std::uint32_t special[8] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 2u, 0xFFFFu, 0x10000u};
        return special[selector & 7u];
    }
    if (selector < 232) {  // into a structure a recent pointer points at
        if (nrecent == 0u) return 0u;
        return recent[byte() % (nrecent < 16u ? nrecent : 16u)] + 4u * (selector & 15u);
    }
    // a recent value plus a small signed offset: a RAM word equal to a register, or to it minus 12 (089865DC's
    // `gpr_22 == load(sp + 4) - 12` stayed uncovered for 600 s)
    if (ndrawn == 0u) return 0u;
    const std::uint32_t base = drawn[byte() % (ndrawn < 64u ? ndrawn : 64u)];
    return base + static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(byte())));
}
Dirty &dirty_of(const std::uint16_t *stamp) {
    for (Dirty &d : dirty)
        if (d.stamp == stamp) return d;
    for (Dirty &d : dirty)
        if (!d.stamp) {
            d.stamp = stamp;
            d.seen.assign(equiv::kRamWords / 8u, 0u);
            return d;
        }
    mismatch("fuzz runtime: more than two RAM images");
}
bool spill_slot(std::uint32_t word, std::uint32_t sp) {
    const std::uint32_t index = word * 4u, stack = equiv::index_of(sp);
    for (unsigned n = 0; n < equiv_fuzz_nspill; ++n)
        if (index == ((stack + equiv_fuzz_spill[n]) & ~3u)) return true;
    return false;
}
bool dead_stack(std::uint32_t word, std::uint32_t sp) {
    return word * 4u - (equiv::index_of(sp) - 65536u) < 65536u;  // the harness's DEAD_STACK below the current sp
}
std::uint32_t address(std::uint32_t word) { return word * 4u + equiv::kRamBase; }
void on_alarm(int) { give_up(); }
void on_fpe(int) {
    if (phase == 2) mismatch("decompiled run traps (SIGFPE)");
    siglongjmp(reject, 1);
}
}  // namespace fz

extern "C" unsigned int __VERIFIER_nondet_uint() { return fz::value(); }
extern "C" float __VERIFIER_nondet_float() {
    if (fz::counting && ++fz::draws > fz::kDrawBudget) fz::give_up();
    if (fz::pos >= fz::size) return 0.0f;
    const std::uint8_t selector = fz::byte();
    if (selector < 128) {
        const std::uint32_t bits = fz::u32();
        float f;
        std::memcpy(&f, &bits, sizeof f);
        return f;
    }
    return static_cast<float>(static_cast<std::int8_t>(fz::byte())) * ((selector & 1u) ? 0.5f : 1.0f);
}
extern "C" void __VERIFIER_assume(int condition) {
    if (!condition) fz::give_up();
}
extern "C" void __ESBMC_assert(bool condition, const char *message) {
    if (!condition) fz::mismatch(message);
}
// The harness's assert(): glibc calls __assert_fail, interposed here so a failed check stops the timer like any
// other mismatch (see fz::mismatch).
extern "C" void __assert_fail(const char *assertion, const char *, unsigned, const char *) {
    fz::mismatch(assertion);
}

std::uint32_t equiv_fuzz_sp() {
    const std::uint32_t sp = 0x09FF0000u - 16u * fz::byte();  // 16-aligned, high in RAM where the PSP stack lives
    fz::remember(sp - 64u);  // a pointer into the caller's frame for the decoder to reuse
    return sp;
}
void equiv_fuzz_phase(int phase) {
    fz::phase = phase;
    fz::draws = 0u;  // each run has the whole budget: the decompiled side may read words the original did not
    fz::arm();
}
std::uint32_t equiv_fuzz_base(unsigned epoch, std::uint32_t w) {
    const std::uint64_t key = (static_cast<std::uint64_t>(epoch) << 32) | w;
    const auto found = fz::base.find(key);
    if (found != fz::base.end()) return found->second;
    const std::uint32_t v = fz::value();
    fz::base.emplace(key, v);
    return v;
}
// A harness read or write of a spill slot outside RAM: the run's sp left RAM (08C67F3C moves sp by an argument).
// No such input exists for the original; for the decompiled run it is a difference.
void equiv_fuzz_outside(std::uint32_t) {
    if (fz::phase == 2) fz::mismatch("equiv: decompiled sp outside RAM at a call");
    siglongjmp(fz::reject, 1);
}
void equiv_fuzz_touch(const std::uint16_t *stamp, std::uint32_t w) {
    fz::Dirty &d = fz::dirty_of(stamp);
    if (!(d.seen[w >> 3] & (1u << (w & 7u)))) {
        d.seen[w >> 3] |= static_cast<std::uint8_t>(1u << (w & 7u));
        d.words.push_back(w);
    }
}
// The original's RAM at its k-th call, every word it wrote so far (the rest is the epoch's base).
void equiv_fuzz_snapshot(unsigned k, const equiv::Ram &m, std::uint32_t) {
    if (fz::snapshots.size() <= k) fz::snapshots.resize(k + 1u);
    auto &snapshot = fz::snapshots[k];
    snapshot.clear();
    for (const std::uint32_t w : fz::dirty_of(m.stamp).words) snapshot[w] = m.raw_word(fz::address(w));
}
// The decompiled RAM at its k-th call against the original's: every word either wrote, except the dead stack below
// sp and the original's spill slots (the proof's probe exclusions).
void equiv_fuzz_compare(unsigned k, const equiv::Ram &m, std::uint32_t sp) {
    const fz::Uncounted uncounted;
    const auto &snapshot = fz::snapshots[k];
    auto check = [&](std::uint32_t w) {
        if (fz::dead_stack(w, sp) || fz::spill_slot(w, sp)) return;
        const auto found = snapshot.find(w);
        const std::uint32_t original = found != snapshot.end() ? found->second : equiv_fuzz_base(k, w);
        if (m.raw_word(fz::address(w)) != original) {
            char message[96];
            std::snprintf(message, sizeof message, "equiv: memory at call %u (word %08X)", k, fz::address(w));
            fz::mismatch(message);
        }
    };
    for (const auto &entry : snapshot) check(entry.first);
    for (const std::uint32_t w : fz::dirty_of(m.stamp).words) check(w);
}
// RAM at the exit: every word either run wrote, outside the dead stack below the entry sp.
void equiv_fuzz_compare_exit(const equiv::Ram &mo, const equiv::Ram &md) {
    const fz::Uncounted uncounted;
    auto check = [&](std::uint32_t w) {
        if (w * 4u - equiv::dead_lo < equiv::dead_hi - equiv::dead_lo) return;
        if (mo.raw_word(fz::address(w)) != md.raw_word(fz::address(w))) {
            char message[96];
            std::snprintf(message, sizeof message, "equiv: memory at exit (word %08X)", fz::address(w));
            fz::mismatch(message);
        }
    };
    for (const std::uint32_t w : fz::dirty_of(mo.stamp).words) check(w);
    for (const std::uint32_t w : fz::dirty_of(md.stamp).words) check(w);
}

extern "C" int LLVMFuzzerInitialize(int *, char ***) {
    // CPU time, not wall time: a run at nice 19 on a loaded machine must not look like a hang. SIGALRM stays libFuzzer's
    // (-timeout, a wall-clock backstop).
    std::signal(SIGVTALRM, fz::on_alarm);
    std::signal(SIGFPE, fz::on_fpe);
    return 0;
}
#ifdef EQUIV_FUZZ_COVERAGE
extern "C" char *__llvm_profile_begin_counters(void);
extern "C" char *__llvm_profile_end_counters(void);
namespace fz {
std::vector<char> counters;
}  // namespace fz
#endif
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t *input, std::size_t length) {
    fz::data = input;
    fz::size = length;
    fz::pos = 0u;
    fz::draws = 0u;
    fz::counting = true;  // a siglongjmp out of a comparison skips Uncounted's destructor
    fz::nrecent = 0u;
    fz::ndrawn = 0u;
    fz::base.clear();
    for (fz::Dirty &d : fz::dirty) {
        if (!d.stamp) continue;
        for (const std::uint32_t w : d.words) {
            const_cast<std::uint16_t *>(d.stamp)[w] = 0u;
            d.seen[w >> 3] = 0u;
        }
        d.words.clear();
    }
    equiv_fuzz_reset_harness();
#ifdef EQUIV_FUZZ_COVERAGE
    // Coverage counts only inputs both runs finished: a seed rejected after a branch of the original (an access outside
    // RAM, a run too long) took that branch without any comparison behind it. Its counts are rolled back.
    char *const begin = __llvm_profile_begin_counters(), *const end = __llvm_profile_end_counters();
    fz::counters.assign(begin, end);
#endif
    equiv_fuzz_phase(1);
    const int rejected = sigsetjmp(fz::reject, 1);
    if (!rejected) equiv_harness_main();
    fz::disarm();
    fz::phase = 0;
#ifdef EQUIV_FUZZ_COVERAGE
    if (rejected) std::copy(fz::counters.begin(), fz::counters.end(), begin);
#endif
    // A rejected input still enters the corpus when it reached new code: libFuzzer then grows the inputs that get
    // further. Returning -1 kept every seed of 08911B80 and 0889A5BC out, and the corpus never left the empty input.
    // Coverage is measured on the coverage build, which rolls back what rejected inputs counted.
    (void)rejected;
    return 0;
}
