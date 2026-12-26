// Structured rewrites of functions from 089CE3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CE3CC {

using namespace gt::game::structured;

namespace {

// Drops one reference to the counted string whose characters are at `text` (header 0xC before them), except the shared empty
// one; `marker` is the stack byte handed to the free routine.
static void release_string_072(Runtime &rt, AllegrexContext &ctx, u32 text, u32 marker) {
    constexpr u32 empty_block = 0x08D74FD0u;
    const u32 block = text - 0xCu;
    give(ctx, empty_block);
    if (block == empty_block) return;
    const u32 remaining = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
    if (signed_of(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {block, marker});
}

} // namespace

} // namespace st_089CE3CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089CE3CC;

// Under the lock, if 089CE170 accepts the current index (+0x198), hands the cell of every other index in [+0x1B0, +0x1B4]
// to 08A01B7C (a0 = object, a1 = the target passed on), and the current one's last.
GT_FUNCTION(0x089CE3CCu, func_089CE3CC, Word, (Game &game, u32 object, u32 target)) {
    u32 result = 0u;
    constexpr u32 lock = 0x08CF5134u;
    {
        Frame frame(game, 0x20u);
        func_08A01C30(game, object, target);
        if ((result = func_08968C38(game, object)) == 0u) return result;
        gt_libc_page_heap_heap_lock(game, lock);
        s32 current = s32_at(game, object + 0x198u);
        if (signed_of(func_089CE170(game, object, static_cast<u32>(current))) >= 0) {
            s32 low = s32_at(game, object + 0x1B0u);
            s32 high = s32_at(game, object + 0x1B4u);
            if (high >= low) {
                s32 index = low;
                do {
                    if (index != current) {
                        const u32 cell = func_089CE23C(game, object, static_cast<u32>(index));
                        if (cell != 0u) func_08A01B7C(game, object, target, cell);
                        current = s32_at(game, object + 0x198u);
                        high = s32_at(game, object + 0x1B4u);
                    }
                    index = signed_of(static_cast<u32>(index) + 1u);
                } while (high >= index);
                low = s32_at(game, object + 0x1B0u);
            }
            if (current < low || high < current) {
            } else {
                const u32 cell = func_089CE23C(game, object, static_cast<u32>(current));
                if (cell != 0u) func_08A01B7C(game, object, target, cell);
            }
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Changes the object's current index (+0x198) to a1, clamped to the count of 089CE0F8 unless flag 4 of +0x14C is set, and
// marks +0x1C0. 089CE694 is run for the old and the new index when 089CE03C accepts it and +0x1A0 is negative.
GT_FUNCTION(0x089CE820u, func_089CE820, Void, (Game &game, u32 object, u32 requested)) {
    u32 flags = 0u;
    u32 index = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 previous = word(game, object + 0x198u);
        if (func_089CE03C(game, object, previous) != 0u) {
            const u32 pending = word(game, object + 0x1A0u);
            if (signed_of(pending) < 0) func_089CE694(game, object, previous, 0u);
        }
        flags = word(game, object + 0x14Cu);
        put(game, object + 0x198u, requested);
        if ((flags & 4u) == 0u) {
            const u32 count = func_089CE0F8(game, object);
            if (signed_of(requested) < 0) {
                if (signed_of(count) > 0) put(game, object + 0x198u, 0u);
            } else if (signed_of(requested) >= signed_of(count)) {
                put(game, object + 0x198u, count - 1u);
            }
        }
        index = word(game, object + 0x198u);
        put(game, object + 0x1C0u, 1u);
        if (func_089CE03C(game, object, index) == 0u) return;
        const u32 pending = word(game, object + 0x1A0u);
        if (signed_of(pending) >= 0) return;
    }
    func_089CE694(game, object, index, flags & 1u);
}

// Fills the holder a0 (returned) with the text held for the pair (a1, a2); if it stays empty and the flag a3 is set, builds
// the text from a1 and passes it to 089CF330.
GT_FUNCTION(0x089CF584u, func_089CF584, Void, (Game &game, u32 object, u32 first, u32 second, u32 flag)) {
    constexpr u32 lock = 0x08CF5134u;
    Frame frame(game, 0x30u);
    const u32 made = func_089CE09C(game, first, second);
    func_08969188(game, object, 0x08CF6ED8u);
    if (made != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 entry = func_089CE1F4(game, first, second);
        if (object != entry + 0xCu) gt_core_holder_reset(game, object, word(game, entry + 0xCu));
        gt_libc_page_heap_heap_unlock(game, lock);
        if (flag != 0u && word(game, object) == 0u) {
            const u32 source = frame.at(0x0u);
            func_089CD49C(game, source, first);
            const u32 node = word(game, source);
            const u32 name = frame.at(0x4u);
            if (node == 0u) gt_core_null_object_check(game);
            func_08A77444(game, name, node);
            const u32 built = frame.at(0x8u);
            func_08969244(game, built, name);
            if (object != built) gt_core_holder_reset(game, object, word(game, built));
            gt_core_holder_destroy(game, built);
            gt_core_holder_destroy(game, name);
            gt_core_holder_destroy(game, source);
            func_089CF330(game, first, second, flag, object);
        }
    }
}

// Takes the object of the local holder 089CD62C fills. Kind (a2) 0: assigns a text made from it to the holder a0. Kind 1:
// the object behind *a3 writes a string (virtual +0xC) that 089CD344 stores in it. Other kinds do nothing.
GT_FUNCTION(0x089D0BE0u, func_089D0BE0, Word, (Game &game, u32 out, u32 a1, u32 kind, u32 source)) {
    Frame frame(game, 0x40u);
    const u32 holder = frame.at(0x10u);
    func_089CD62C(game, holder, a1);
    if (kind == 0u) {
        const u32 object = word(game, holder);
        const u32 string = frame.at(0x8u);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0xCu);
        func_089CD884(game, string, object);
        func_08A6D2D4(game, text, string);
        if (out != text) gt_core_holder_reset(game, out, word(game, text));
        gt_core_holder_destroy(game, text);
        release_string_072(game.rt, game.ctx, word(game, string), frame.at(0x1u));
    } else if (kind == 1u) {
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 writer = word(game, source);
        if (writer == 0u) gt_core_null_object_check(game);
        const u32 string = frame.at(0x4u);
        call_virtual(game, writer, 0xCu, {string, writer});
        func_089CD344(game, object, string);
        release_string_072(game.rt, game.ctx, word(game, string), frame.at(0x0u));
    }
    return gt_core_holder_destroy(game, holder);
}

// Property accessor on the object 089CD62C supplies. Mode (a2) 0: reads it into the holder a0. Mode 1: stores the value
// built from a3. Other modes only answer 1.
GT_FUNCTION(0x089D30D4u, func_089D30D4, Word, (Game &game, u32 out, u32 a1, u32 mode, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0x4u);
    if (mode == 0u) {
        func_089CD62C(game, holder, a1);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = frame.at(0x0u);
        func_089CC934(game, value, object);
        if (out != value) gt_core_holder_reset(game, out, word(game, value));
        gt_core_holder_destroy(game, value);
        return gt_core_holder_destroy(game, holder);
    }
    if (mode != 1u) return 1u;
    func_089CD62C(game, holder, a1);
    const u32 value = frame.at(0x8u);
    func_08A76ABC(game, value, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_089D30B8(game, object, value);
    gt_core_holder_destroy(game, value);
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
