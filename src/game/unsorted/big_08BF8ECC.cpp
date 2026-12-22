// Big function 0x08BF8ECC (a0 = first 8-byte element, a1 = one past the last): the insertion-sort loop over {object, extra}
// pairs. Each element after the first is keyed by its object's word at +0x134 (ties by the pair's extra word); one that sorts
// before the first element is rotated to the front by moving [begin, element) up one slot, any other is placed by 0x08BF8E6C
// (the unguarded linear insert, handed a copy of the pair on the frame). Returns nothing.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BF8ECC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kInsertUnguarded = 0x08BF8E6Cu;  // (slot, pair, slot): shifts larger pairs up and stores the pair
constexpr u32 kKeyOffset = 0x134u;             // the sort key inside the pair's object

void func_08BF8ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (begin == end) return;
    u32 current = begin + 8u;
    if (current == end) return;
    u32 distance = current - begin;
    while (current != end) {
        const u32 object = word(rt, current);
        const u32 extra = word(rt, current + 4u);
        const s32 first_key = static_cast<s32>(word(rt, word(rt, begin) + kKeyOffset));
        const s32 key = static_cast<s32>(word(rt, object + kKeyOffset));
        bool before_first;
        if (key < first_key) before_first = true;
        else if (first_key < key) before_first = false;
        else before_first = static_cast<s32>(extra) < static_cast<s32>(word(rt, begin + 4u));
        if (before_first) {
            const s32 count = static_cast<s32>(distance) >> 3;
            for (s32 i = 0; i < count; ++i) {
                const u32 from = current - 8u * static_cast<u32>(i + 1);
                const u32 to = current - 8u * static_cast<u32>(i);
                put(rt, to, word(rt, from));
                put(rt, to + 4u, word(rt, from + 4u));
            }
            put(rt, begin + 4u, extra);
            put(rt, begin, object);
        } else {
            put(rt, frame.at(4u), extra);
            put(rt, frame.at(0u), object);
            ctx.gpr[2] = call_guest(rt, ctx, kInsertUnguarded, {current, frame.at(0u), current});
        }
        current += 8u;
        distance += 8u;
    }
}

} // namespace
} // namespace big_08BF8ECC
} // namespace gt::game

GT_DECOMP(0x08BF8ECCu, gt::game::big_08BF8ECC::func_08BF8ECC, gt::ReturnKind::Void);
