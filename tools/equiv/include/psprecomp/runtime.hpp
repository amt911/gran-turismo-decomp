// Verification replacement for psprecomp/runtime.hpp (python -m tools.equiv; spec
// docs/superpowers/specs/2026-12-03-formal-equivalence-design.md). Compiled by ESBMC instead of the real runtime,
// for both the recompiler's original and the decompiled function.
//
// Memory model (docs/FINDINGS.md, formal equivalence spike): one symbolic entry RAM shared by both runs, never
// copied (a 32 MB copy is unrolled element by element); each run keeps an overlay (value + the epoch of its last store);
// a call starts a new epoch whose base is a fresh symbolic RAM shared by both runs ("a callee may write anything").
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <math.h>
#include <type_traits>
#include <utility>

extern "C" void __VERIFIER_assume(int);
extern "C" void __ESBMC_assert(bool, const char *);

// NaN hazards (docs/FINDINGS.md, "free NaN bits"). Floats are bit vectors (--fp2bv), so a NaN keeps its bits through
// copies; an operation on a NaN returns the model's NaN, not the hardware's (x86: the first NaN operand, quieted).
// ESBMC's --nan-check flags + - * / and fma; these rounding, root and min/max functions it does not, so under
// -DEQUIV_NAN_HAZARD their float arguments are asserted not NaN. A proof is accepted only when the hazard run passes:
// a NaN that can reach an operation is not proven equal, never silently equal.
namespace equiv {
template <class T>
inline T not_nan(T x) {
#ifdef EQUIV_NAN_HAZARD
    __ESBMC_assert(x == x, "equiv: a NaN reaches a float operation");
#endif
    return x;
}
}  // namespace equiv
#define sqrt(x) sqrt(equiv::not_nan(x))
#define sqrtf(x) sqrtf(equiv::not_nan(x))
#define floor(x) floor(equiv::not_nan(x))
#define floorf(x) floorf(equiv::not_nan(x))
#define ceil(x) ceil(equiv::not_nan(x))
#define ceilf(x) ceilf(equiv::not_nan(x))
#define trunc(x) trunc(equiv::not_nan(x))
#define truncf(x) truncf(equiv::not_nan(x))
#define round(x) round(equiv::not_nan(x))
#define roundf(x) roundf(equiv::not_nan(x))
#define rint(x) rint(equiv::not_nan(x))
#define nearbyint(x) nearbyint(equiv::not_nan(x))
#define fmin(a, b) fmin(equiv::not_nan(a), equiv::not_nan(b))
#define fminf(a, b) fminf(equiv::not_nan(a), equiv::not_nan(b))
#define fmax(a, b) fmax(equiv::not_nan(a), equiv::not_nan(b))
#define fmaxf(a, b) fmaxf(equiv::not_nan(a), equiv::not_nan(b))
#define fmod(a, b) fmod(equiv::not_nan(a), equiv::not_nan(b))

// The real context (tools/src/lcs-recomp/include, MIT): same registers, and the FPU/VFPU helpers with the runtime's
// exact semantics. Only memory and the runtime are replaced.
#include "psprecomp/allegrex_context.hpp"

#ifdef EQUIV_RODATA
// Read-only data the function reads (its jump tables, tools.equiv.extract.rodata_prelude): the ELF's words, constants in
// both runs and in every epoch (a callee cannot change them), keyed by RAM byte index. The harness defines it before
// this header.
bool equiv_rodata(std::uint32_t ram_index, std::uint32_t &word);
#endif

namespace equiv {
// Guest RAM: 32 MiB at 0x08000000; an address maps to its RAM byte as the runtime does (& 0x1FFFFFFF, then the
// offset from 0x08000000; psprecomp/guest_memory.hpp), so mirrors alias as on the PSP.
#ifndef EQUIV_RAM_BITS
#define EQUIV_RAM_BITS 25  // tests of the tool itself use less (synthetic code only)
#endif
constexpr std::uint32_t kRamSize = 1u << EQUIV_RAM_BITS;
constexpr std::uint32_t kRamBase = 0x08000000u;
inline std::uint32_t index_of(std::uint32_t a) { return (a & 0x1FFFFFFFu) - kRamBase; }
// Precondition: every access is in RAM (outside it the runtime faults; the differential gate does not model that).
inline void valid(std::uint32_t a) { __VERIFIER_assume(index_of(a) < kRamSize); }

constexpr std::uint32_t kRamWords = kRamSize / 4u;
#ifndef EQUIV_MAX_CALLS
#define EQUIV_MAX_CALLS 16  // calls the oracle models per run; tools.equiv.run raises it to 64 for a vacuous proof
#endif
constexpr unsigned kMaxCalls = EQUIV_MAX_CALLS;
// bases[0]: the entry RAM; bases[k]: the RAM after the k-th call, as 32-bit words. Set by the harness to
// uninitialised (symbolic) arrays.
extern std::uint32_t *bases[kMaxCalls + 1u];
// The dead stack below the entry sp, as RAM byte indexes [dead_lo, dead_hi) (word aligned). Precondition: before the
// first call, no run reads a word there it has not written (no live object lives in free stack); after a call a
// callee may have written there (out-parameters).
extern std::uint32_t dead_lo, dead_hi;

// RAM in 32-bit words (an lw is one array read, not four): a byte or halfword access works on its word; a partial
// store merges into the word as it stands. Words are little-endian, as the PSP and the runtime.
struct Ram {
    std::uint32_t *value;
    std::uint16_t *stamp;  // epoch + 1 of the last store to the word
    std::uint16_t epoch = 0u;
    // The original's spill area [protect_lo, protect_hi) as RAM byte indexes (word aligned): only its sp-relative
    // spill accesses reach it (equiv_spill_*). Precondition: no other access does (no input pointer points into a
    // frame's spill slots).
    std::uint32_t protect_lo = 0u, protect_hi = 0u;
    // The decompiled run's RAM: the original's preconditions (in RAM; no read of free stack it never wrote before the
    // first call) are checked there, not assumed, so a decompiled access the original does not make is a difference
    // instead of a pruned path (the original runs first: its assumptions have already chosen the inputs).
    bool checked = false;
    void require(bool condition, const char *message) const {
        if (checked) __ESBMC_assert(condition, message);
        else __VERIFIER_assume(condition);
    }
    static std::uint32_t word_of(std::uint32_t a) { return index_of(a) >> 2; }
    // The harness's own accesses (spill slots across a call, probes): no precondition, or a precondition on the
    // harness itself could prune every path and make the verdict vacuous.
    std::uint32_t raw_word(std::uint32_t a) const {
        const std::uint32_t w = word_of(a);
        return stamp[w] == epoch + 1u ? value[w] : bases[epoch][w];
    }
    void raw_word_write(std::uint32_t a, std::uint32_t v) {
        const std::uint32_t w = word_of(a);
        value[w] = v;
        stamp[w] = static_cast<std::uint16_t>(epoch + 1u);
    }
    std::uint8_t raw(std::uint32_t a) const { return static_cast<std::uint8_t>(raw_word(a) >> ((a & 3u) * 8u)); }
    // A data access of the function: in RAM, outside the protected spill area; an unwritten dead-stack word is not
    // read before the first call.
    std::uint32_t read_word(std::uint32_t a) const {
        require(index_of(a) < kRamSize, "equiv: decompiled access outside RAM");
        const std::uint32_t i = index_of(a) & ~3u;
        __VERIFIER_assume(i - protect_lo >= protect_hi - protect_lo);
        const std::uint32_t w = i >> 2;
#ifdef EQUIV_RODATA
        std::uint32_t constant;
        if (equiv_rodata(i, constant)) return constant;
#endif
        if (stamp[w] == epoch + 1u) return value[w];
        if (epoch == 0u) require(i - dead_lo >= dead_hi - dead_lo, "equiv: decompiled read of free stack it never wrote");
        return bases[epoch][w];
    }
    void write_word(std::uint32_t a, std::uint32_t v, std::uint32_t mask) {
        require(index_of(a) < kRamSize, "equiv: decompiled access outside RAM");
        const std::uint32_t i = index_of(a) & ~3u;
        __VERIFIER_assume(i - protect_lo >= protect_hi - protect_lo);
        const std::uint32_t merged = mask == 0xFFFFFFFFu ? v : (raw_word(a) & ~mask) | (v & mask);
        raw_word_write(a, merged);
    }
};
}  // namespace equiv

namespace psprecomp {
class GuestMemory {
public:
    equiv::Ram *ram = nullptr;
    // MIPS faults on a misaligned lh/lw/sh/sw. In the original run that is a precondition (such an input crashes the
    // game, the gate never compares it); in the decompiled run, where the original did not fault, it is a difference.
    bool faults_are_preconditions = false;
    void aligned(std::uint32_t a, std::uint32_t size) const {
        if (faults_are_preconditions) __VERIFIER_assume((a & (size - 1u)) == 0u);
        else if ((a & (size - 1u)) != 0u) __ESBMC_assert(0, "equiv: misaligned access");
    }
    std::uint8_t load8(std::uint32_t a) const {
        return static_cast<std::uint8_t>(ram->read_word(a) >> ((a & 3u) * 8u));
    }
    std::uint16_t load16(std::uint32_t a) const {
        aligned(a, 2u);
        return static_cast<std::uint16_t>(ram->read_word(a) >> ((a & 2u) * 8u));
    }
    std::uint32_t load32(std::uint32_t a) const {
        aligned(a, 4u);
        return ram->read_word(a);
    }
    void store8(std::uint32_t a, std::uint8_t v) {
        const std::uint32_t shift = (a & 3u) * 8u;
        ram->write_word(a, static_cast<std::uint32_t>(v) << shift, 0xFFu << shift);
    }
    void store16(std::uint32_t a, std::uint16_t v) {
        aligned(a, 2u);
        const std::uint32_t shift = (a & 2u) * 8u;
        ram->write_word(a, static_cast<std::uint32_t>(v) << shift, 0xFFFFu << shift);
    }
    void store32(std::uint32_t a, std::uint32_t v) {
        aligned(a, 4u);
        ram->write_word(a, v, 0xFFFFFFFFu);
    }
    // The recompiler's accessors (generated units use only these).
    std::uint8_t aot_load8(std::uint32_t a) const { return load8(a); }
    std::uint16_t aot_load16(std::uint32_t a) const { return load16(a); }
    std::uint32_t aot_load32(std::uint32_t a) const { return load32(a); }
    void aot_store8(std::uint32_t a, std::uint8_t v) { store8(a, v); }
    void aot_store16(std::uint32_t a, std::uint16_t v) { store16(a, v); }
    void aot_store32(std::uint32_t a, std::uint32_t v) { store32(a, v); }
    // The original's own spill slots (tools.equiv.extract rewrites its sp-relative accesses there to these).
    std::uint8_t equiv_spill_load8(std::uint32_t a) const { return ram->raw(a); }
    std::uint16_t equiv_spill_load16(std::uint32_t a) const {
        return static_cast<std::uint16_t>(ram->raw_word(a) >> ((a & 2u) * 8u));
    }
    std::uint32_t equiv_spill_load32(std::uint32_t a) const { return ram->raw_word(a); }
    void equiv_spill_store8(std::uint32_t a, std::uint8_t v) {
        const std::uint32_t shift = (a & 3u) * 8u;
        ram->raw_word_write(a, (ram->raw_word(a) & ~(0xFFu << shift)) | (static_cast<std::uint32_t>(v) << shift));
    }
    void equiv_spill_store16(std::uint32_t a, std::uint16_t v) {
        const std::uint32_t shift = (a & 2u) * 8u;
        ram->raw_word_write(a, (ram->raw_word(a) & ~(0xFFFFu << shift)) | (static_cast<std::uint32_t>(v) << shift));
    }
    void equiv_spill_store32(std::uint32_t a, std::uint32_t v) { ram->raw_word_write(a, v); }
    // lwl/lwr/swl/swr as the runtime does them (lcs-recomp src/guest_memory.cpp, MIT).
    std::uint32_t aot_load_word_left(std::uint32_t a, std::uint32_t existing) const {
        const std::uint32_t shift = (a & 3u) * 8u;
        return (existing & (0x00FFFFFFu >> shift)) | (load32(a & ~3u) << (24u - shift));
    }
    std::uint32_t aot_load_word_right(std::uint32_t a, std::uint32_t existing) const {
        const std::uint32_t shift = (a & 3u) * 8u;
        return (existing & (0xFFFFFF00u << (24u - shift))) | (load32(a & ~3u) >> shift);
    }
    void aot_store_word_left(std::uint32_t a, std::uint32_t value) {
        const std::uint32_t shift = (a & 3u) * 8u;
        const std::uint32_t aligned = a & ~3u;
        store32(aligned, (value >> (24u - shift)) | (load32(aligned) & (0xFFFFFF00u << shift)));
    }
    void aot_store_word_right(std::uint32_t a, std::uint32_t value) {
        const std::uint32_t shift = (a & 3u) * 8u;
        const std::uint32_t aligned = a & ~3u;
        store32(aligned, (value << shift) | (load32(aligned) & (0x00FFFFFFu >> (24u - shift))));
    }
};

class Runtime {
public:
    GuestMemory mem;
    GuestMemory &memory() { return mem; }
};
}  // namespace psprecomp
