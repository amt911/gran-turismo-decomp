// Structured rewrites of functions from 08853DF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08853DF8 {

using namespace gt::game::structured;

namespace {

// Looks `key` up through the holder at `holder`, takes what 0x08854678 gives for the object found and destroys the holder.
// A null object is reported under `message` first.
static u32 looked_up_018(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 key, u32 message) {
    call(rt, ctx, 0x088547C4u, {holder, key});
    const u32 found = word(rt, holder);
    if (found == 0u) call(rt, ctx, guest::null_object_check, {message});
    const u32 entry = call(rt, ctx, 0x08854678u, {found});
    call(rt, ctx, guest::holder_destroy, {holder});
    return entry;
}

// Stores the holder's object in `output` (unless it is the holder itself) and destroys the holder.
static void hand_over_018(Runtime &rt, AllegrexContext &ctx, u32 output, u32 holder) {
    const u32 value = word(rt, holder);
    u32 second = value;  // what a1 holds when the holder is destroyed
    if (output != holder) second = call_full(rt, ctx, guest::holder_reset, {output, value}).a1;
    call(rt, ctx, guest::holder_destroy, {holder, second});
}

// Releases the string whose pointer is at `text`: the count is 4 bytes below the characters, the block 0xC below.
static void release_string_018(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 characters = word(rt, text);
    const u32 block = characters - 0xCu;
    give(ctx, &g_empty_string_sentinel);  // the shared empty string, never released
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

} // namespace

} // namespace st_08853DF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08853DF8;

// (output, key, count, object_pointer): with count > 0 looks the object up in the key's entry, by number or by text
// according to its class, and gives `output` a bool object with the answer (false for a null object).
GT_FUNCTION(0x08855990u, MCarParameter_setCarCode, Void, (Game &game, u32 output, Ptr<Object_0881BF5C_2> key, s32 count, Ptr<Object_08855990_3> object_pointer)) {
    GT_FRAME(0x40u);
    if (count <= 0) return;
    const u32 object = object_pointer->car_code;
    if (object == 0u) {
        adhoc_new_bool_object(game, frame.at(0x10u), 0u);
        hand_over_018(game.rt, game.ctx, output, frame.at(0x10u));
        return;
    }
    const u32 text_class = hString_the_class(game);
    u32 answer;
    if (gt_game_isInstanceOf(game, object, text_class) == 0u) {
        const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(0xCu), key, text_08C9E188);
        const u32 number = object_pointer->car_code;
        if (number == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, number, 0x50u, {number});
        const u32 low = both.v0;
        const u32 high = both.v1;
        answer = set_car_code(game, entry, 0u, low, high);
    } else {
        const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(8u), key, text_08C9E188);
        const u32 source = object_pointer->car_code;
        if (source == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x14u);
        call_virtual(game, source, 0xCu, {text, source});
        answer = set_car_code_2(game, entry, word(game, text));
        release_string_018(game.rt, game.ctx, text, frame.at(0u));
    }
    adhoc_new_bool_object(game, frame.at(4u), answer);
    hand_over_018(game.rt, game.ctx, output, frame.at(4u));
}

// (output, key): gives `output` a two-element list holding the front and rear tire categories of the key's entry.
GT_FUNCTION(0x08855C68u, MCarParameter_getTireCategories, Word, (Game &game, u32 output, u32 key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_088A6414_1, front, 0xCu);
    GT_LOCAL(Object_088A6414_2, rear, 0x10u);
    GT_LOCAL(u32, list, 0x14u);
    const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(8u), key, text_08C9E188);
    CarParameter_tire_categories(game, entry, &front, &rear);
    ArrayObject_make(game, &list, 2u);

    const u32 front_element = word(game, list + 0x14u);
    adhoc_new_integer_object(game, address_of(local_4), front.front_tire_category);
    if (front_element != address_of(local_4)) gt_core_holder_reset(game, front_element, local_4);
    gt_core_holder_destroy(game, &local_4);

    const u32 elements = word(game, list + 0x14u);
    adhoc_new_integer_object(game, address_of(local_0), rear.rear_tire_category);
    const u32 rear_element = elements + 4u;
    if (rear_element != address_of(local_0)) gt_core_holder_reset(game, rear_element, local_0);
    gt_core_holder_destroy(game, &local_0);

    if (output != address_of(list)) gt_core_holder_reset(game, output, list);
    return gt_core_holder_destroy(game, &list);
}

// (output, key): gives `output` a string object with the weight of the key's entry, formatted into a text.
GT_FUNCTION(0x08856D40u, MCarParameter_getWeightString, Void, (Game &game, u32 output, Ptr<Object_0881BF5C_2> key)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, buffer, 0x10u);
    GT_LOCAL(u32, holder, 0xCu);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    GT_LOCAL(u32, result, 8u);
    mCarParameter_holder_from(game, &holder, key);
    const Ptr<Object_0881B068> found = holder;
    if (found == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A5A90> entry = func_08854678(game, found);
    const u32 weight = CarParameter_weight(game, entry);
    gt_libc_snprintf(game, address_of(buffer), 0x80u, text_08C9E518, weight, text_08C9E52C.address);
    gt_core_holder_destroy(game, &holder);
    String_from_text(game, &text, &buffer, frame.at(1u));
    StringObject_make(game, &result, pointer_cast<u32>(&text));
    if (output != address_of(result)) gt_core_holder_reset(game, output, result);
    gt_core_holder_destroy(game, &result);
    release_string_018(game.rt, game.ctx, address_of(text), frame.at(0u));
}

} // namespace gt::game

