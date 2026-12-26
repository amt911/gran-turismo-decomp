// Structured rewrites of functions from 08AB6414 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB6414 {

using namespace gt::game::structured;

// Destructor (a0 = object): stores the vtable and releases the shared-pointer blocks at +0x28, +0x20, +0x14 and +0xC.
// The last block's destroy call (virtual +0xC) is the function's tail call.
void func_08B99ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block;
    u32 destroy;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 0x08CC2F78u);
        put(rt, object, 0x08CC2F78u);
        release_block(rt, ctx, word(rt, object + 0x28u));
        release_block(rt, ctx, word(rt, object + 0x20u));
        release_block(rt, ctx, word(rt, object + 0x14u));
        block = word(rt, object + 0xCu);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        const u32 vtable = word(rt, block);
        destroy = word(rt, vtable + 0xCu);
        give(ctx, vtable);
    }
    tail_call(ctx, destroy, {block});
}

} // namespace st_08AB6414
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB6414;

// (destination, source, mode, object): mode 0 copies the text at +0x24 of the source holder's value into `destination`;
// mode 1 stores the result of the object's virtual +0x3C into that +0x24. Any other mode returns 1.
GT_FUNCTION(0x08AB6414u, func_08AB6414, Word, (Game &game, u32 destination, u32 source, u32 mode, u32 object)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 holder = frame.at(4u);
        const u32 text = frame.at(8u);
        func_08AB61DC(game, holder, source);
        const u32 held = word(game, holder);
        if (held == 0u) gt_core_null_object_check(game);
        const u32 value = word(game, held + 0x24u);
        adhoc_new_integer_object(game, text, value);
        if (destination != text) gt_core_holder_reset(game, destination, word(game, text));
        gt_core_holder_destroy(game, text);
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) return 1u;
    const u32 holder = frame.at(0u);
    func_08AB61DC(game, holder, source);
    const u32 held = word(game, holder);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 inner = word(game, object);
    if (inner == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, inner, 0x3Cu, {inner}).v0;
    put(game, held + 0x24u, result);
    return gt_core_holder_destroy(game, holder);
}

// (voice, value, mode, index, time, field_14, to_group): builds the message {0xC, value, table[mode], index or table[index],
// scaled time, field_14} and sends it to the group or to the voice's channel. A negative table[mode] does nothing.
GT_FUNCTION(0x08AE4688u, func_08AE4688, Void,
            (Game &game, u32 voice, u32 value, u32 mode, u32 index, u32 time, u32 field_14, u32 to_group)) {
    Frame frame(game, 0x50u);
    const u32 table = 0x08CDFCC4u;
    const s32 selected = s32_at(game, table + mode * 4u);
    if (selected < 0) {
        return;
    }
    const float weight = float_at(game, 0x08CB612Cu);
    u32 other = index;
    if (mode == 0x10u || mode == 0x18u || mode == 0x20u || mode == 0x28u) other = word(game, table + index * 4u);
    const u32 message = frame.at(0u);
    put(game, message, 0xCu);
    put(game, message + 4u, value);
    put(game, message + 8u, static_cast<u32>(selected));
    put(game, message + 0xCu, other);
    const u32 scaled = func_08AE4120(game, voice, time, weight);
    put(game, message + 0x10u, scaled);
    put(game, message + 0x14u, field_14);
    if (to_group != 0u) {
        func_08AE4568(game, voice, message);
    } else {
        func_08AE85E8(game, static_cast<u32>(s16_at(game, voice + 0x1Au)), message);
    }
}

// Chains two pointers to member function of a0: the one at +0x14/+0x18 is called on a1, and its result is the object of the
// one at +0x1C/+0x20, which is tail called. Each pair is (function or vtable offset, adjustment * 2 + is_virtual).
GT_FUNCTION(0x08B8CE80u, func_08B8CE80, Word, (Game &game, u32 self, u32 base)) {
    u32 object;
    u32 result;
    u32 target;
    {
        Frame frame(game, 0x10u);
        const s32 packed = s32_at(game, self + 0x18u);
        const u32 function = word(game, self + 0x14u);
        const u32 first_object = base + static_cast<u32>(packed >> 1);
        u32 first = function;
        if ((packed & 1) != 0) {
            const u32 entry = word(game, first_object) + function;
            first = word(game, entry);
        }
        result = call_address(game, first, {first_object, base, function, first}).v0;
        const s32 next_packed = s32_at(game, self + 0x20u);
        object = result + static_cast<u32>(next_packed >> 1);
        if ((next_packed & 1) != 0) {
            const u32 offset = word(game, self + 0x1Cu);
            target = word(game, word(game, object) + offset);
        } else {
            target = word(game, self + 0x1Cu);
        }
        low_word_before(game, target);
    }
    return call_address(game, target, {object, result}).v0;
}

// (self, node, wanted, offset): searches the tree under `node` (children at +4, their offsets at +8) for `wanted`. Returns the
// offset summed along the path plus self's virtual +0xC, or 0 when it is not there.
GT_FUNCTION(0x08B93430u, func_08B93430, Word, (Game &game, u32 self, u32 node, u32 wanted, u32 offset)) {
    u32 returned = 0u;
    Frame frame(game, 0x20u);
    if (node == wanted) {
        const u32 result = call_virtual(game, self, 0xCu, {self, node, wanted, offset}).v0;
        return result + offset;
    }
    u32 child = word(game, node + 4u);
    if (child != 0u) {
        for (u32 child_offset = word(game, node + 8u); word(game, child) != 0u; child += 4u, child_offset += 4u) {
            if ((returned = func_08B93430(game, self, word(game, child), wanted, word(game, child_offset) + offset)) != 0u) return returned;
        }
    }
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08B99ED0u, gt::game::st_08AB6414::func_08B99ED0, gt::ReturnKind::Word);
