// Big function 0x08BF9F3C (a0..a1 = the first sorted range, a2..a3 = the second sorted range, t0 = the output):
// std::merge for 8-byte elements {object *, int}, the tail of the merge loop that begins at 0x08BF9ED4 (the entry's
// first instruction branches back there; 0x08BF9ECC is a `j 0x08BF9F3C`). The whole path is written as one function.
//   * while neither range is empty: the element with the smaller key (word +0x134 of the object its first word points
//     to, signed) is copied to the output; on equal keys the element with the smaller second word (signed) goes first,
//     and the first range wins a tie;
//   * the rest of the first range is copied, then the rest of the second range;
//   * returns the output end (t0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08BF9F3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kKeyOffset = 0x134u;

void copy_range(Runtime &rt, u32 &from, s32 count, u32 &to) {
    for (s32 i = 0; i < count; ++i) {
        put(rt, to, word(rt, from));
        put(rt, to + 4u, word(rt, from + 4u));
        from += 8u;
        to += 8u;
    }
}

void func_08BF9F3C(Runtime &rt, AllegrexContext &ctx) {
    u32 first = ctx.gpr[4];
    const u32 first_end = ctx.gpr[5];
    u32 second = ctx.gpr[6];
    const u32 second_end = ctx.gpr[7];
    u32 out = ctx.gpr[8];

    while (second != second_end && first != first_end) {
        const u32 second_object = word(rt, second);
        const u32 first_object = word(rt, first);
        const s32 second_key = static_cast<s32>(word(rt, second_object + kKeyOffset));
        const s32 first_key = static_cast<s32>(word(rt, first_object + kKeyOffset));
        bool take_second = false;
        if (second_key < first_key) {
            take_second = true;
        } else if (!(first_key < second_key)) {
            const s32 first_tag = static_cast<s32>(word(rt, first + 4u));
            const s32 second_tag = static_cast<s32>(word(rt, second + 4u));
            take_second = second_tag < first_tag;
        }
        if (take_second) {
            put(rt, out, second_object);
            put(rt, out + 4u, word(rt, second + 4u));
            second += 8u;
        } else {
            put(rt, out, first_object);
            put(rt, out + 4u, word(rt, first + 4u));
            first += 8u;
        }
        out += 8u;
    }

    copy_range(rt, first, static_cast<s32>(first_end - first) >> 3, out);
    copy_range(rt, second, static_cast<s32>(second_end - second) >> 3, out);
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08BF9F3C
} // namespace gt::game

GT_DECOMP(0x08BF9F3Cu, gt::game::big_08BF9F3C::func_08BF9F3C, gt::ReturnKind::Word);
