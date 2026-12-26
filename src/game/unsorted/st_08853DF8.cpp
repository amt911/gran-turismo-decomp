// Structured rewrites of functions from 08853DF8 on, in address order (each was a register-style body before; same address, same behaviour).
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
    give(ctx, 0x08D74FD0u);  // the shared empty string, never released
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

} // namespace

// (output, key, count, object_pointer): with count > 0 stores the object's virtual +0x3C result in byte +0x162 of the
// key's selected block; otherwise gives `output` an integer object holding that byte.
void func_08853DF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 entry = looked_up_018(rt, ctx, frame.at(8u), key, 0x08C9D3BCu);
        const u32 block = call(rt, ctx, guest::selected_block_address, {entry});
        const u32 source = word(rt, object_pointer);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        put8(rt, block + 0x162u, call_virtual(rt, ctx, source, 0x3Cu, {source}));
    } else {
        const u32 entry = looked_up_018(rt, ctx, frame.at(4u), key, 0x08C9D3BCu);
        const u32 block = call(rt, ctx, 0x088A65E8u, {entry});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), u8_at(rt, block + 0x162u)});
        hand_over_018(rt, ctx, output, frame.at(0u));
    }
}

// (output, key, count, object_pointer): with count > 0 stores the object's virtual +0x3C result in byte +0x163 of the
// key's selected block; otherwise gives `output` an integer object holding that byte.
void func_08853EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 entry = looked_up_018(rt, ctx, frame.at(8u), key, 0x08C9D3BCu);
        const u32 block = call(rt, ctx, guest::selected_block_address, {entry});
        const u32 source = word(rt, object_pointer);
        if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D394u});
        put8(rt, block + 0x163u, call_virtual(rt, ctx, source, 0x3Cu, {source}));
    } else {
        const u32 entry = looked_up_018(rt, ctx, frame.at(4u), key, 0x08C9D3BCu);
        const u32 block = call(rt, ctx, 0x088A65E8u, {entry});
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), u8_at(rt, block + 0x163u)});
        hand_over_018(rt, ctx, output, frame.at(0u));
    }
}

// Script binding setup of the class object in the first argument: names it, keeps a weak reference to the class at
// +0x38 and registers its attributes and methods.
void func_08854EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08C9E188u, frame.at(1u)});
    call_pointer(rt, ctx, set_name, {object, name});
    release_string_018(rt, ctx, name, frame.at(0u));

    const u32 parent = call(rt, ctx, 0x08A76A94u);
    if (parent != 0u) call(rt, ctx, guest::object_retain_weak, {parent});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, parent);

    const auto method = [&](u32 label, u32 handler) { call(rt, ctx, 0x08B87108u, {object, label, handler}); };
    const auto accessor = [&](u32 label, u32 handler) { call(rt, ctx, 0x08B878E8u, {object, label, handler, handler}); };

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08855698u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08858090u});
    method(0x08C9E1C4u, 0x088556D8u);
    method(0x08C9E1D0u, 0x088548B0u);
    call(rt, ctx, 0x08B86FB0u, {object, 0x08C9E1D8u, 0x0885576Cu});
    method(0x08C9E1E0u, 0x08854908u);
    method(0x08C9E1ECu, 0x088549C4u);
    method(0x08C9E200u, 0x088557B4u);
    method(0x08C9E20Cu, 0x088558F8u);
    method(0x08C9E218u, 0x08855990u);
    method(0x08C9E224u, 0x08855B74u);
    method(0x08C9E234u, 0x08854A78u);
    method(0x08C9E248u, 0x08854ACCu);
    method(0x08C9E258u, 0x08855C68u);
    method(0x08C9E26Cu, 0x08855D78u);
    method(0x08C9E284u, 0x08855E54u);
    method(0x08C9E298u, 0x08855F30u);
    method(0x08C9E2A8u, 0x088554D8u);
    method(0x08C9E2BCu, 0x0885600Cu);
    accessor(0x08C9E2CCu, 0x088560B8u);
    accessor(0x08C9E2D4u, 0x088561B0u);
    accessor(0x08C9E2DCu, 0x088562A8u);
    accessor(0x08C9E2ECu, 0x088563A0u);
    method(0x08C9E2F4u, 0x088564B0u);
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08C9E300u, 0x08856544u, 0u});
    accessor(0x08C9E310u, 0x088565D8u);
    method(0x08C9E320u, 0x08854B20u);
    method(0x08C9E338u, 0x08854B74u);
    method(0x08C9E344u, 0x08854BC8u);
    method(0x08C9E34Cu, 0x088566E8u);
    method(0x08C9E358u, 0x088567F4u);
    method(0x08C9E368u, 0x088569CCu);
    method(0x08C9E374u, 0x08856AD8u);
    method(0x08C9E384u, 0x08856CB0u);
    method(0x08C9E390u, 0x08856D40u);
    method(0x08C9E3A0u, 0x08856E5Cu);
    accessor(0x08C9E3A8u, 0x08856EF8u);
    accessor(0x08C9E3B8u, 0x08856FF8u);
    accessor(0x08C9E3CCu, 0x088570F8u);
    accessor(0x08C9E3E0u, 0x088571F8u);
    accessor(0x08C9E3F0u, 0x088572F8u);
    method(0x08C9E410u, 0x08854C1Cu);
    accessor(0x08C9E420u, 0x088573F8u);
    method(0x08C9E42Cu, 0x088574F0u);
    method(0x08C9E438u, 0x08857584u);
    method(0x08C9E448u, 0x08857618u);
    method(0x08C9E45Cu, 0x0885765Cu);
    method(0x08C9E46Cu, 0x08857704u);
    method(0x08C9E480u, 0x08857798u);
    method(0x08C9E48Cu, 0x088578B0u);
    method(0x08C9E494u, 0x0885794Cu);
    method(0x08C9E4A0u, 0x088579E8u);
    method(0x08C9E4B8u, 0x088579E8u);
    method(0x08C9E4C0u, 0x08857A78u);
    call(rt, ctx, 0x0884F808u, {object});
    method(0x08C9E4CCu, 0x0885468Cu);
}

} // namespace st_08853DF8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08853DF8;

// (output, key, count, object_pointer): with count > 0 looks the object up in the key's entry, by number or by text
// according to its class, and gives `output` a bool object with the answer (false for a null object).
GT_FUNCTION(0x08855990u, MCarParameter_setCarCode, Void, (Game &game, u32 output, u32 key, s32 count, u32 object_pointer)) {
    Frame frame(game, 0x40u);
    if (count <= 0) return;
    const u32 object = word(game, object_pointer);
    if (object == 0u) {
        adhoc_new_bool_object(game, frame.at(0x10u), 0u);
        hand_over_018(game.rt, game.ctx, output, frame.at(0x10u));
        return;
    }
    const u32 text_class = func_08A6BF34(game);
    u32 answer;
    if (gt_game_isInstanceOf(game, object, text_class) == 0u) {
        const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(0xCu), key, 0x08C9E188u);
        const u32 number = word(game, object_pointer);
        if (number == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, number, 0x50u, {number});
        const u32 low = both.v0;
        const u32 high = both.v1;
        answer = func_088A58A4(game, entry, 0u, low, high);
    } else {
        const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(8u), key, 0x08C9E188u);
        const u32 source = word(game, object_pointer);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 text = frame.at(0x14u);
        call_virtual(game, source, 0xCu, {text, source});
        answer = func_088A5820(game, entry, word(game, text));
        release_string_018(game.rt, game.ctx, text, frame.at(0u));
    }
    adhoc_new_bool_object(game, frame.at(4u), answer);
    hand_over_018(game.rt, game.ctx, output, frame.at(4u));
}

// (output, key): gives `output` a two-element list holding the front and rear tire categories of the key's entry.
GT_FUNCTION(0x08855C68u, MCarParameter_getTireCategories, Word, (Game &game, u32 output, u32 key)) {
    Frame frame(game, 0x40u);
    const u32 front = frame.at(0xCu);
    const u32 rear = frame.at(0x10u);
    const u32 list = frame.at(0x14u);
    const u32 entry = looked_up_018(game.rt, game.ctx, frame.at(8u), key, 0x08C9E188u);
    CarParameter_tire_categories(game, entry, front, rear);
    func_08A98C1C(game, list, 2u);

    const u32 front_element = word(game, word(game, list) + 0x14u);
    adhoc_new_integer_object(game, frame.at(4u), word(game, front));
    if (front_element != frame.at(4u)) gt_core_holder_reset(game, front_element, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));

    const u32 elements = word(game, word(game, list) + 0x14u);
    adhoc_new_integer_object(game, frame.at(0u), word(game, rear));
    const u32 rear_element = elements + 4u;
    if (rear_element != frame.at(0u)) gt_core_holder_reset(game, rear_element, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));

    if (output != list) gt_core_holder_reset(game, output, word(game, list));
    return gt_core_holder_destroy(game, list);
}

// (output, key): gives `output` a string object with the weight of the key's entry, formatted into a text.
GT_FUNCTION(0x08856D40u, MCarParameter_getWeightString, Void, (Game &game, u32 output, u32 key)) {
    Frame frame(game, 0xB0u);
    const u32 buffer = frame.at(0x10u);
    const u32 holder = frame.at(0xCu);
    const u32 text = frame.at(4u);
    const u32 result = frame.at(8u);
    func_088547C4(game, holder, key);
    const u32 found = word(game, holder);
    if (found == 0u) gt_core_null_object_check(game);
    const u32 entry = func_08854678(game, found);
    const u32 weight = CarParameter_weight(game, entry);
    gt_libc_snprintf(game, buffer, 0x80u, 0x08C9E518u, weight, 0x08C9E52Cu);
    gt_core_holder_destroy(game, holder);
    func_08B85EB8(game, text, buffer, frame.at(1u));
    func_08A6D2D4(game, result, text);
    if (output != result) gt_core_holder_reset(game, output, word(game, result));
    gt_core_holder_destroy(game, result);
    release_string_018(game.rt, game.ctx, text, frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x08853DF8u, gt::game::st_08853DF8::func_08853DF8, gt::ReturnKind::Word);
GT_DECOMP(0x08853EFCu, gt::game::st_08853DF8::func_08853EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08854EB4u, gt::game::st_08853DF8::func_08854EB4, gt::ReturnKind::Word);
