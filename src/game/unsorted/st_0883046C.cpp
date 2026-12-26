// Structured rewrites of functions from 0883046C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883046C {

using namespace gt::game::structured;

namespace {

// The script's running context, read through 0x088297A8 into the stack slot `holder` (which is destroyed again).
static u32 script_context_010(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 source) {
    call(rt, ctx, 0x088297A8u, {holder, source});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 context = call(rt, ctx, 0x088294D0u, {held});
    call(rt, ctx, guest::holder_destroy, {holder});
    return context;
}

// The object a smart pointer holds, reported through the release-build check when it is null.
static u32 checked_object_010(Runtime &rt, AllegrexContext &ctx, u32 pointer) {
    const u32 object = word(rt, pointer);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    return object;
}

// Assigns the holder in the stack slot `holder` to `destination` (unless they are the same) and destroys the slot.
static void move_holder_010(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 holder) {
    if (destination != holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Drops one use of a reference-counted string given its characters; the shared empty string is left alone.
static void release_string_010(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 header = characters - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const u32 uses = call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu});
    if (signed_of(uses) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Calls 0x088DF324 with the context's converted value and the virtual +0x3C of the object at a3 (-1 when count (a2) is
// not positive) and stores the integer answer in the destination (a0).
void func_088314BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 converted = call(rt, ctx, 0x0885EDECu, {context});
    u32 value = 0xFFFFFFFFu;
    if (count > 0) {
        const u32 object = checked_object_010(rt, ctx, pointer);
        value = call_virtual(rt, ctx, object, 0x3Cu, {object});
    }
    const u32 result = call(rt, ctx, 0x088DF324u, {converted, value, 0u});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), result});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

// Builds an array of integer objects from the signed halfwords at table+0x560 (their number at table+6), the table
// coming from the context, and assigns the array to the destination (a0).
void func_088330DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 member = call(rt, ctx, 0x0885EE58u, {context});
    const u32 table = call(rt, ctx, 0x08893768u, {member});
    const s32 count = s16_at(rt, table + 6u);
    call(rt, ctx, 0x08A98C1Cu, {frame.at(8u), static_cast<u32>(count)});
    for (s32 index = 0; index < count; ++index) {
        const u32 array = word(rt, frame.at(8u));
        const u32 value = static_cast<u32>(s16_at(rt, table + static_cast<u32>(index) * 2u + 0x560u));
        const u32 element = word(rt, array + 0x14u) + static_cast<u32>(index) * 4u;
        call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
        move_holder_010(rt, ctx, element, frame.at(0u));
    }
    move_holder_010(rt, ctx, destination, frame.at(8u));
}

// Stores in the destination (a0) an integer object with what 0x088D698C reads from the context.
void func_08833FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 context = script_context_010(rt, ctx, frame.at(4u), source);
    const u32 object = call(rt, ctx, 0x0885EDF8u, {context});
    const u32 value = call(rt, ctx, 0x088D698Cu, {object});
    call(rt, ctx, guest::new_integer_object, {frame.at(0u), value});
    move_holder_010(rt, ctx, destination, frame.at(0u));
}

} // namespace st_0883046C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883046C;

// A boolean from two virtual getters of the object (slots 0xDC and 0xD8), combined with the context by `combine`.
static void combine_getters_010(Game &game, u32 destination, u32 source, s32 count, u32 pointer, u32 combine) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    const u32 first_object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 first = call_virtual(game, first_object, 0xDCu, {first_object, 0u}).v0;
    const u32 second_object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 second = call_virtual(game, second_object, 0xD8u, {second_object}).v0;
    const u32 result = call_address(game, combine, {context, first, second}).v0;
    adhoc_new_bool_object(game, frame.at(0u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
}

// When count (a2) > 0, calls 0x088DA9E0 with the context's converted value and the virtual +0x3C of the object at a3;
// a result that is not negative is stored in the destination (a0) as an integer object.
GT_FUNCTION(0x0883046Cu, MOrganizer_getGhostSlotID, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    const u32 converted = func_0885EDEC(game, context);
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
    const u32 result = func_088DA9E0(game, converted, value);
    if (signed_of(result) < 0) return;
    adhoc_new_integer_object(game, frame.at(0u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
}

// When count (a2) > 0, takes a 64-bit value from the object at a3 (parsed by 0x08931014 when it is a string, else its
// virtual +0x50), passes it to 0x0885FD54 and stores the boolean answer in the destination (a0).
GT_FUNCTION(0x08830D6Cu, MOrganizer_reloadCourse, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    GuestResult both{};
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(8u), source);
    const u32 probe = checked_object_010(game.rt, game.ctx, pointer);
    const u32 string_class = func_08A6BF34(game);
    const bool is_string = gt_game_isInstanceOf(game, probe, string_class) != 0u;
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    u32 low = 0u, high = 0u;
    if (is_string) {
        call_virtual(game, object, 0xCu, {frame.at(0xCu), object});
        const u64 parsed = func_08931014(game, word(game, frame.at(0xCu)));
        const u32 characters = word(game, frame.at(0xCu));
        low = static_cast<u32>(parsed);
        high = static_cast<u32>(parsed >> 32);
        release_string_010(game.rt, game.ctx, characters, frame.at(0u));
    } else {
        low = (both = call_virtual(game, object, 0x50u, {object})).v0;
        high = both.v1;
    }
    const u32 result = func_0885FD54(game, context, 0u, low, high);
    adhoc_new_bool_object(game, frame.at(4u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(4u));
}

// When count (a2) > 0, gets a string from the object at a3 (virtual +0xC), passes it with the context to 0x088DAF90 and
// stores the integer answer in the destination (a0).
GT_FUNCTION(0x088312C0u, MOrganizer_getGadgetIDFromName, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    call_virtual(game, object, 0xCu, {frame.at(0xCu), object});
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(8u), source);
    const u32 target = func_0885EDF8(game, context);
    const u32 result = func_088DAF90(game, target, word(game, frame.at(0xCu)));
    adhoc_new_integer_object(game, frame.at(4u), result);
    move_holder_010(game.rt, game.ctx, destination, frame.at(4u));
    release_string_010(game.rt, game.ctx, word(game, frame.at(0xCu)), frame.at(0u));
}

// Makes a temporary at sp+4, fills it from the chain 0x08B0979C / 0x08B0980C / 0x08B08AC0, converts it to an object with
// 0x08848DB8 and assigns that to the destination (a0).
GT_FUNCTION(0x08833454u, MOrganizer_extractRaceParameterFromGameWorld, Void, (Game &game, u32 destination)) {
    Frame frame(game, 0x20u);
    func_088D65DC(game, frame.at(4u));
    const u32 root = func_08B0979C(game);
    const u32 node = func_08B0980C(game, root);
    const u32 data = func_08B08AC0(game, node);
    func_088D5108(game, frame.at(4u), data);
    func_08848DB8(game, frame.at(0u), frame.at(4u));
    move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
    func_088D5CF0(game, frame.at(4u));
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x08864AC8 and stores
// the boolean answer in the destination (a0).
GT_FUNCTION(0x08833850u, MOrganizer_prepareReplayBuffer, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    combine_getters_010(game, destination, source, count, pointer, 0x08864AC8u);
}

// When count (a2) > 0, passes the context and the virtual +0xDC and +0xD8 of the object at a3 to 0x0885EEC0 and stores
// the boolean answer in the destination (a0).
GT_FUNCTION(0x088339F8u, MOrganizer_beginExternalReplayBuffer, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    combine_getters_010(game, destination, source, count, pointer, 0x0885EEC0u);
}

// With count (a2) > 0 it is a setter: the virtual +0x3C of the object at a3 picks 0x0885EF18 (non-zero) or 0x0885EF0C.
// Otherwise a getter: stores in the destination (a0) an integer object with what 0x0885EEEC reads.
GT_FUNCTION(0x088341ECu, MOrganizer_pauseHandleAvailable, Void, (Game &game, u32 destination, u32 source, s32 count, u32 pointer)) {
    Frame frame(game, 0x30u);
    const u32 context = script_context_010(game.rt, game.ctx, frame.at(4u), source);
    if (count <= 0) {
        const u32 value = func_0885EEEC(game, context);
        adhoc_new_integer_object(game, frame.at(0u), value);
        move_holder_010(game.rt, game.ctx, destination, frame.at(0u));
        return;
    }
    const u32 object = checked_object_010(game.rt, game.ctx, pointer);
    if (call_virtual(game, object, 0x3Cu, {object}).v0 != 0u) {
        func_0885EF18(game, context);
    } else {
        func_0885EF0C(game, context);
    }
}

// When count (a2) > 0, hands the string made from the first argument of the list (a3) to 0x088350E4 of the current
// record; when there is a second one of the class 0x088292D0 gives, it is assigned to the record's +0x7C.
GT_FUNCTION(0x088355B4u, func_088355B4, Void, (Game &game, u32, u32 a1, s32 count, u32 list)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    func_088354AC(game, frame.at(0u), a1);
    func_08969244(game, frame.at(4u), list);
    const u32 record = word(game, frame.at(0u));
    u32 name = word(game, frame.at(4u));
    if (record == 0u) {
        gt_core_null_object_check(game);
        name = word(game, frame.at(4u));
    }
    func_088350E4(game, record, name);
    if (count >= 2) {
        const u32 second = word(game, list + 4u);
        if (second == 0u) gt_core_null_object_check(game);
        const u32 wanted_class = func_088292D0(game);
        if (gt_game_isInstanceOf(game, second, wanted_class) != 0u) {
            func_088297A8(game, frame.at(8u), list + 4u);
            const u32 current = word(game, frame.at(0u));
            if (current == 0u) gt_core_null_object_check(game);
            move_holder_010(game.rt, game.ctx, current + 0x7Cu, frame.at(8u));
        }
    }
    gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Sets up the object (a0): passes a temporary string to its virtual +0x108, replaces the weak reference at +0x38 and
// registers its handlers and two attribute pairs of member-function descriptors.
GT_FUNCTION(0x088357A0u, func_088357A0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, frame.at(4u), 0x08C9B5DCu, frame.at(1u));
    call_address(game, method, {object, frame.at(4u)});
    release_string_010(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));

    const u32 found = func_08A0F03C(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, found);

    func_08B8850C(game, object, 0x08CF6F14u, 0x08835760u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x088355B4u);

    const u32 first_low = word(game, 0x08C880D4u), first_high = word(game, 0x08C880D8u);
    const u32 second_low = word(game, 0x08C880CCu), second_high = word(game, 0x08C880D0u);
    put(game, frame.at(0x20u), first_low);
    put(game, frame.at(0x24u), first_high);
    put(game, frame.at(0x18u), second_low);
    put(game, frame.at(0x1Cu), second_high);
    func_08B8C958(game, object, 0x08C9B5ECu, frame.at(0x20u), frame.at(0x18u));

    const u32 third_low = word(game, 0x08C880C4u), third_high = word(game, 0x08C880C8u);
    const u32 fourth_low = word(game, 0x08C880BCu), fourth_high = word(game, 0x08C880C0u);
    put(game, frame.at(0x10u), third_low);
    put(game, frame.at(0x14u), third_high);
    put(game, frame.at(8u), fourth_low);
    put(game, frame.at(0xCu), fourth_high);
    return func_08B8C7DC(game, object, 0x08C9B5F4u, frame.at(0x10u), frame.at(8u));
}

} // namespace gt::game

GT_DECOMP(0x088314BCu, gt::game::st_0883046C::func_088314BC, gt::ReturnKind::Word);
GT_DECOMP(0x088330DCu, gt::game::st_0883046C::func_088330DC, gt::ReturnKind::Word);
GT_DECOMP(0x08833FCCu, gt::game::st_0883046C::func_08833FCC, gt::ReturnKind::Word);
