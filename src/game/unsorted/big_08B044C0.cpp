// Big function 0x08B044C0 (a0 = the manager, f12 = the time step). Void.
//
// The manager holds a chain of 0xF0-byte entries: the container word at +0x24 (its word 0 is the entry array) and a
// second view at +0x1C (halfword +0: the first entry's index, +2: the first index of another chain, word +8: the
// container). Entries are chained by the halfword at +0xE8 (negative ends the chain) and carry a flags halfword at +0xE2.
// First pass: every entry of the chain whose flags have none of the bits 0x4, 0x80 and 0x100 goes to 0x08AFF62C
// (entry, the manager's +0xB4, dt). Then 0x08B04000 (the manager) and 0x08B03F10 (the manager, dt) run. Second pass over
// the chain (re-read after those calls): an entry without bit 0x4 or 0x80 goes to 0x08B00220 (entry, dt) and, when the
// manager's pair at +0x38/+0x3C has distinct words, to 0x08AFD748 (entry, the word the first one points to).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B044C0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kEntrySize = 0xF0u;

// The entry for a signed index: null for a negative one, else the container's array + index * 0xF0.
u32 entry_at(Runtime &rt, u32 container, s32 index) {
    if (index < 0) return 0u;
    return word(rt, container) + (static_cast<u32>(index) << 8) - (static_cast<u32>(index) << 4);
}
s32 half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

} // namespace

void func_08B044C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float dt = ctx.fpr[12];
    const u32 view = self + 0x1Cu;
    GuestFrame frame(ctx, 0x80u);
    (void)frame;

    // The original also loads the second chain's first entry address (a dead value) and so reads through +0x24.
    if (half_at(rt, view + 2u) >= 0) (void)word(rt, word(rt, self + 0x24u));
    u32 container = word(rt, view + 8u);
    u32 entry = entry_at(rt, container, half_at(rt, view));
    while (entry != 0u) {
        const u32 flags = rt.memory().load16(entry + 0xE2u);
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u && (flags & 0x100u) == 0u)
            (void)call_floats(rt, ctx, 0x08AFF62Cu, {entry, self + 0xB4u}, {dt});
        entry = entry_at(rt, container, half_at(rt, entry + 0xE8u));
    }

    (void)call_floats(rt, ctx, 0x08B04000u, {self}, {});
    (void)call_floats(rt, ctx, 0x08B03F10u, {self}, {dt});

    container = word(rt, view + 8u);
    entry = entry_at(rt, container, half_at(rt, view));
    while (entry != 0u) {
        const u32 flags = rt.memory().load16(entry + 0xE2u);
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u) {
            (void)call_floats(rt, ctx, 0x08B00220u, {entry}, {dt});
            const u32 first = word(rt, self + 0x38u);
            if (first != word(rt, self + 0x3Cu)) (void)call_floats(rt, ctx, 0x08AFD748u, {entry, word(rt, first)}, {});
        }
        entry = entry_at(rt, container, half_at(rt, entry + 0xE8u));
    }
}

} // namespace big_08B044C0
} // namespace gt::game

GT_DECOMP(0x08B044C0u, gt::game::big_08B044C0::func_08B044C0, gt::ReturnKind::Void);
