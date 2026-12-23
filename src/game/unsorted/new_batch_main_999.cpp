// Main-session batch 999: functions drafted by hand as structured C from `tools.disasm`.
// Draft only (no gate run here): each body keeps the original's v0 on every exit path, every argument register a
// callee reads, the delay slot of a `jal` before the call, and the frame size of the original's prologue.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_999 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the body keeps state in: the original saves them in its prologue and restores them from
// the frame before it returns, so the caller sees them unchanged.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

// 0x08C481C8 (a0 = first record, a1 = end, a2 = destination): copies the 0xF0-byte records from a0 up to (not
// including) a1 into a2, stepping both by 0xF0. A null destination still walks the records (nothing is written), and
// v0 = the destination past the last record in both cases.

// The graphics library's pool: `kPool` holds the two block lists and the lock words, `kFreeList` (+0x14) the head of
// the free list and (+0x20) its byte count, and `kGuard` the byte that says the free list was initialised.
inline constexpr u32 kPool = 0x08D75F9Cu;
inline constexpr u32 kFreeList = 0x08D75F5Cu;
inline constexpr u32 kGuard = 0x08D75F50u;
inline constexpr u32 kPoolBlock = 0x08D75FC0u;

// 0x088B82DC (no arguments): gives the two pool blocks at 0x08D75FC0 and at 0x08D75F9C+0 back to the free list at
// 0x08D75F5C between the two lock calls 08BB1B20 / 08BB1B30 (the second one clears 0x08D75F9C+0x14 first). v0 = the
// free list's address once a block was inserted, else the second lock call's answer.

// The handle pair 0x08B398CC builds at `out`: `kBasicTable` for the intermediate value, `kDerivedTable` for the result.
// A payload is a reference-counted object: the count at +4 and the vtable at +0, whose slot +4 releases it.
inline constexpr u32 kBasicTable = 0x08CDA8F8u;
inline constexpr u32 kDerivedTable = 0x08CDA908u;

} // namespace
} // namespace new_batch_main_999
} // namespace gt::game

#define NEW999(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_999::name, gt::ReturnKind::kind)
