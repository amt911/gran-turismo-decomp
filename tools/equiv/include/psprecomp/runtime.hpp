// Verification replacement for psprecomp/runtime.hpp (python -m tools.equiv; spec
// docs/superpowers/specs/2026-12-03-formal-equivalence-design.md). Compiled by ESBMC instead of the real runtime,
// for both the recompiler's original and the decompiled function.
//
// Memory model (docs/FINDINGS.md, formal equivalence spike): one symbolic entry RAM shared by both runs, never
// copied (a 32 MB copy is unrolled byte by byte); each run keeps an overlay (value + the epoch of its last store);
// a call starts a new epoch whose base is a fresh symbolic RAM shared by both runs ("a callee may write anything").
#pragma once
// The real context (tools/src/lcs-recomp/include, MIT): same registers, and the FPU/VFPU helpers with the runtime's
// exact semantics. Only memory and the runtime are replaced.
#include "psprecomp/allegrex_context.hpp"
#include <array>
#include <bit>
#include <cstdint>

extern "C" void __VERIFIER_assume(int);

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

constexpr unsigned kMaxCalls = 16u;
// bases[0]: the entry RAM; bases[k]: the RAM after the k-th call. Set by the harness to uninitialised (symbolic)
// arrays.
extern std::uint8_t *bases[kMaxCalls + 1u];
// The dead stack below the entry sp, as RAM indexes [dead_lo, dead_hi). Precondition: before the first call, no
// run reads it without having written it (no live object lives in free stack); after a call a callee may have
// written there (out-parameters).
extern std::uint32_t dead_lo, dead_hi;

struct Ram {
    std::uint8_t *value;
    std::uint16_t *stamp;  // epoch + 1 of the last store to the byte
    std::uint16_t epoch = 0u;
    // The original's spill area [protect_lo, protect_hi) as RAM indexes: only its sp-relative spill accesses reach it
    // (equiv_spill_*). Precondition: no other access does (no input pointer points into a frame's spill slots).
    std::uint32_t protect_lo = 0u, protect_hi = 0u;
    void unprotected(std::uint32_t i) const { __VERIFIER_assume(i - protect_lo >= protect_hi - protect_lo); }
    std::uint8_t read(std::uint32_t a) const {
        valid(a);
        const std::uint32_t i = index_of(a);
        unprotected(i);
        if (stamp[i] == epoch + 1u) return value[i];
        if (epoch == 0u) __VERIFIER_assume(i - dead_lo >= dead_hi - dead_lo);
        return bases[epoch][i];
    }
    // The harness's own reads (keeping spill slots across a call): no precondition, or a precondition on the
    // harness itself could prune every path and make the verdict vacuous.
    std::uint8_t raw(std::uint32_t a) const {
        const std::uint32_t i = index_of(a);
        return stamp[i] == epoch + 1u ? value[i] : bases[epoch][i];
    }
    void raw_write(std::uint32_t a, std::uint8_t v) {  // the harness's own stores (no precondition)
        const std::uint32_t i = index_of(a);
        value[i] = v;
        stamp[i] = static_cast<std::uint16_t>(epoch + 1u);
    }
    void write(std::uint32_t a, std::uint8_t v) {
        valid(a);
        const std::uint32_t i = index_of(a);
        unprotected(i);
        value[i] = v;
        stamp[i] = static_cast<std::uint16_t>(epoch + 1u);
    }
};
}  // namespace equiv

namespace psprecomp {
class GuestMemory {
public:
    equiv::Ram *ram = nullptr;
    std::uint8_t load8(std::uint32_t a) const { return ram->read(a); }
    std::uint16_t load16(std::uint32_t a) const {
        return static_cast<std::uint16_t>(load8(a) | (static_cast<std::uint32_t>(load8(a + 1u)) << 8));
    }
    std::uint32_t load32(std::uint32_t a) const {
        return static_cast<std::uint32_t>(load8(a)) | (static_cast<std::uint32_t>(load8(a + 1u)) << 8) |
               (static_cast<std::uint32_t>(load8(a + 2u)) << 16) | (static_cast<std::uint32_t>(load8(a + 3u)) << 24);
    }
    void store8(std::uint32_t a, std::uint8_t v) { ram->write(a, v); }
    void store16(std::uint32_t a, std::uint16_t v) {
        store8(a, static_cast<std::uint8_t>(v));
        store8(a + 1u, static_cast<std::uint8_t>(v >> 8));
    }
    void store32(std::uint32_t a, std::uint32_t v) {
        store8(a, static_cast<std::uint8_t>(v));
        store8(a + 1u, static_cast<std::uint8_t>(v >> 8));
        store8(a + 2u, static_cast<std::uint8_t>(v >> 16));
        store8(a + 3u, static_cast<std::uint8_t>(v >> 24));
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
        return static_cast<std::uint16_t>(ram->raw(a) | (static_cast<std::uint32_t>(ram->raw(a + 1u)) << 8));
    }
    std::uint32_t equiv_spill_load32(std::uint32_t a) const {
        return static_cast<std::uint32_t>(ram->raw(a)) | (static_cast<std::uint32_t>(ram->raw(a + 1u)) << 8) |
               (static_cast<std::uint32_t>(ram->raw(a + 2u)) << 16) | (static_cast<std::uint32_t>(ram->raw(a + 3u)) << 24);
    }
    void equiv_spill_store8(std::uint32_t a, std::uint8_t v) { ram->raw_write(a, v); }
    void equiv_spill_store16(std::uint32_t a, std::uint16_t v) {
        ram->raw_write(a, static_cast<std::uint8_t>(v));
        ram->raw_write(a + 1u, static_cast<std::uint8_t>(v >> 8));
    }
    void equiv_spill_store32(std::uint32_t a, std::uint32_t v) {
        ram->raw_write(a, static_cast<std::uint8_t>(v));
        ram->raw_write(a + 1u, static_cast<std::uint8_t>(v >> 8));
        ram->raw_write(a + 2u, static_cast<std::uint8_t>(v >> 16));
        ram->raw_write(a + 3u, static_cast<std::uint8_t>(v >> 24));
    }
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
