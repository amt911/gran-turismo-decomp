// Big function 0x08978D3C (a0 = a manager, a1 = a class): runs a virtual call on every registered object of a class, when the
// manager's flag vector says its last flag is set.
//   * the manager's lightweight mutex sits at a0 + 0x20 (0x08B344E0 locks, 0x08B3457C unlocks, both over the Sony LwMutex imports);
//   * under it, 0x08BEDF34(a0 + 0x18, class, list) moves every node of the manager's circular list (a0 + 0x18: next, prev, the
//     Adhoc reference to the object at +8) whose object is a kind of `class` into a list on this frame (the sentinel is the frame
//     itself: next = prev = sp), keeping a reference to the object;
//   * the flag vector is a std::vector<bool>: its start is the pointer at a0 + 0x7C with the bit offset a0 + 0x80, its end the
//     pointer a0 + 0x74 with the offset a0 + 0x78. For each moved node, when the vector is not empty and the bit just before its end
//     (end - 1: word end_bit - 1 divided by 32, the word the start pointer reaches) is set, the node's object runs its virtual slot
//     0x108 (a null object reports the Adhoc null error 0x08A5BB7C and is dereferenced anyway, as the original does);
//   * finally 0x08BEDD64 releases and frees the moved nodes. v0 is the last call's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08978D3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kMoveMatching = 0x08BEDF34u;  // (list head, class, destination list)
constexpr u32 kReleaseList = 0x08BEDD64u;   // (list)
constexpr u32 kNullError = 0x08A5BB7Cu;
constexpr u32 kNullText = 0x08CA2F7Cu;
constexpr u32 kRunSlot = 0x108u;

u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The word of the flag vector that holds the bit just before its end, and the bit's index in it.
struct FlagBit {
    u32 word_address;
    u32 bit;
};
FlagBit last_flag(Runtime &rt, u32 manager) {
    const u32 base = word(rt, manager + 0x7Cu);
    const s32 position = static_cast<s32>(word(rt, manager + 0x80u)) - 1;
    s32 quotient = (position >= 0 ? position : position + 31) >> 5;
    s32 remainder = position - quotient * 32;
    u32 address = base + (static_cast<u32>(quotient) << 2);
    if (remainder < 0) {
        address -= 4u;
        remainder += 32;
    }
    return {address, static_cast<u32>(remainder)};
}

void func_08978D3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 manager = ctx.gpr[4];
    const u32 cls = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 mutex = manager + 0x20u;
    const u32 list = frame.at(0u);
    put(rt, list, list);
    put(rt, list + 4u, list);

    call_keep(rt, ctx, kLock, {mutex});
    call_keep(rt, ctx, kMoveMatching, {manager + 0x18u, cls, list});
    call_keep(rt, ctx, kUnlock, {mutex});

    for (u32 node = word(rt, list); node != list; node = word(rt, node)) {
        const bool same_start = word(rt, manager + 0x74u) == word(rt, manager + 0x7Cu);
        const bool same_offset = word(rt, manager + 0x78u) == word(rt, manager + 0x80u);
        if (same_start && same_offset) continue;
        const FlagBit flag = last_flag(rt, manager);
        if (((1u << (flag.bit & 31u)) & word(rt, flag.word_address)) == 0u) continue;
        const u32 object = word(rt, node + 8u);
        if (object == 0u) call_keep(rt, ctx, kNullError, {kNullText});
        const u32 table = word(rt, object);
        call_keep(rt, ctx, word(rt, table + kRunSlot), {object});
    }
    call_keep(rt, ctx, kReleaseList, {list});
}

} // namespace
} // namespace big_08978D3C
} // namespace gt::game

GT_DECOMP(0x08978D3Cu, gt::game::big_08978D3C::func_08978D3C, gt::ReturnKind::Word);
