// Structured rewrites of functions from 08A1E4B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1E4B4_r2162 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text at `text`; the shared empty string is never counted.
// v0 is left as the original leaves it: the sentinel, or what the last callee returned.
static void release_string_r2162(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);  // the sentinel compared against
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08A1E4B4_r2162
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1E4B4_r2162;

// Script builtin (first, result holder, key, argument count, argument objects): below 4 arguments the result is the integer 0xD;
// otherwise 0x08A1CECC gets the catalog of `key` and the converted arguments (the sixth is a list of names), and result is a pair.
GT_FUNCTION(0x08A1E4B4u, func_08A1E4B4, Word, (Game &game, u32 first, u32 out, u32 key, s32 count, u32 objects)) {
    Frame frame(game, 0x90u);
    put(game, frame.at(0x5Cu), first);
    const u32 holder = frame.at(0x18u);
    func_08A98C1C(game, holder, 2u);
    if (count < 4) {
        const u32 status = frame.at(4u);
          // the `count < 4` test
        adhoc_new_integer_object(game, status, 0xDu);
        if (out != status) gt_core_holder_reset(game, out, word(game, status));
        gt_core_holder_destroy(game, status);
        return gt_core_holder_destroy(game, holder);
    }

    const u32 source_holder = frame.at(0x14u);
    func_08A1D50C(game, source_holder, key);
    const u32 source = word(game, source_holder);
    if (source == 0u) gt_core_null_object_check(game);
    const u32 catalog = func_08A1CB14(game, source);
    put(game, frame.at(0x54u), catalog);
    gt_core_holder_destroy(game, source_holder);

    // The first three arguments as strings, at sp+0x1C, +0x20 and +0x24.
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 object = word(game, objects + i * 4u);
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x1Cu + i * 4u), object});
    }
    const u32 switch_object = word(game, objects + 0xCu);
    if (switch_object == 0u) gt_core_null_object_check(game);
    const u32 flag = call_virtual(game, switch_object, 0x3Cu, {switch_object}).v0 != 0u ? 1u : 0u;

    // The record at sp+0x30: the three strings and two values of the fifth argument.
    const u32 record = frame.at(0x30u);
    const u32 name0 = word(game, frame.at(0x1Cu));
    u32 fifth = word(game, objects + 0x10u);
    put(game, record, name0);
    const u32 name2 = word(game, frame.at(0x24u));
    const u32 name1 = word(game, frame.at(0x20u));
    put(game, record + 8u, name2);
    put(game, record + 4u, name1);
    put(game, frame.at(0x50u), flag);
    if (fifth == 0u) gt_core_null_object_check(game);
    const u32 value_dc = call_virtual(game, fifth, 0xDCu, {fifth, 0u}).v0;
    put(game, frame.at(0x3Cu), value_dc);
    fifth = word(game, objects + 0x10u);
    if (fifth == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0x40u), call_virtual(game, fifth, 0xD8u, {fifth}).v0);

    u32 names = 0u;
      // the `count == 6` test
    if (count == 6) {
        const u32 array = word(game, objects + 0x14u);
        put(game, frame.at(0x58u), objects + 0x14u);
        if (array != 0u) {
            // Copy every element's string into a block of 20-byte entries, ended by an empty one.
            const s32 length = signed_of(call_virtual(game, array, 0x7Cu, {array}).v0);
            names = static_cast<u32>(func_08B6461C(game, (static_cast<u32>(length) + 1u) * 20u));
            const u32 element_holder = frame.at(0x10u);
            const u32 text_slot = frame.at(0x2Cu);
            for (s32 i = 0; i < length; ++i) {
                const u32 list = word(game, word(game, frame.at(0x58u)));
                if (list == 0u) gt_core_null_object_check(game);
                call_virtual(game, list, 0x84u, {element_holder, list, static_cast<u32>(i)});
                const u32 element = word(game, element_holder);
                if (element == 0u) gt_core_null_object_check(game);
                call_virtual(game, element, 0xCu, {text_slot, element});
                gt_core_holder_destroy(game, element_holder);
                func_08B7C830(game, names + static_cast<u32>(i) * 20u, word(game, text_slot), 0x14u);
                release_string_r2162(game.rt, game.ctx, word(game, text_slot), frame.at(3u));
            }
            put8(game, names + static_cast<u32>(length) * 20u, 0u);
              // the end entry's address, as the asm leaves it in v0
        }
    }

    const u32 second_out = frame.at(0x28u);
    put(game, second_out, 0u);
    const u32 main_value = func_08A1CECC(game, word(game, frame.at(0x54u)), word(game, frame.at(0x5Cu)), record, names, second_out, word(game, frame.at(0x50u)));
    func_08B64654(game, names);

    // The result holder has a pair: the returned value and the one left at sp+0x28.
    u32 table = word(game, holder);
    u32 target = word(game, table + 0x14u);
    const u32 first_box = frame.at(0xCu);
    adhoc_new_integer_object(game, first_box, main_value);
    if (target != first_box) gt_core_holder_reset(game, target, word(game, first_box));
    gt_core_holder_destroy(game, first_box);

    const u32 second = word(game, second_out);
    table = word(game, holder);
    target = word(game, table + 0x14u) + 4u;
    const u32 second_box = frame.at(8u);
    adhoc_new_integer_object(game, second_box, second);
    if (target != second_box) gt_core_holder_reset(game, target, word(game, second_box));
    gt_core_holder_destroy(game, second_box);

    if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x24u)), frame.at(2u));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x20u)), frame.at(1u));
    release_string_r2162(game.rt, game.ctx, word(game, frame.at(0x1Cu)), frame.at(0u));
    return gt_core_holder_destroy(game, holder);
}

} // namespace gt::game
