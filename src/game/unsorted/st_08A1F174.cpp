// Structured rewrites of functions from 08A1F174 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1F174 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text`; the shared empty string is left
// alone. `scratch` is the stack slot passed to the final free call.
static void release_string_086(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyString = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Reports a null object through the release-build check and returns the object.
static u32 checked_object_086(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Assigns the holder at `source` to `destination` unless they are the same address, then destroys the source holder.
static void move_holder_086(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    if (destination != source) call(rt, ctx, guest::holder_reset, {destination, word(rt, source)});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Calls virtual slot 0xDC of the object held by `holder` with (object, 0), reporting a null object first.
static u32 get_slot_dc_086(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 class_name) {
    const u32 object = checked_object_086(rt, ctx, word(rt, holder), class_name);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xDCu);
    give_pair(ctx, method, table);
    return call(rt, ctx, method, {object, 0u});
}

} // namespace

// (out, a1, level, ref): with level > 0, stores the float that virtual +0x54 of the object at *ref returns into +0x1C of
// the object of 0x08A20CC8's holder and destroys it; otherwise copies that object's +0x1C float into `out` as a float object.
void func_08A20EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 level = signed_of(argument(ctx, 2));
    const u32 reference = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (level > 0) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x08A20CC8u, {holder});
        const u32 object = checked_object_086(rt, ctx, word(rt, holder), 0x08CAA7F4u);
        const u32 source = checked_object_086(rt, ctx, word(rt, reference), 0x08CAA7ECu);
        const u32 table = word(rt, source);
        const u32 method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        const float value = call_float(rt, ctx, method, {source});
        put_float(rt, object + 0x1Cu, value);
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A20CC8u, {holder});
    const u32 object = checked_object_086(rt, ctx, word(rt, holder), 0x08CAA7F4u);
    const u32 result = frame.at(4u);
    call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, object + 0x1Cu)});
    move_holder_086(rt, ctx, out, result);
    call(rt, ctx, guest::holder_destroy, {holder});
}

// (out, a1, argc, args): with argc > 0, reads a string (virtual +0xC) from args[0], looks the string up in the object of
// 0x08A20CC8(a1), stores the boolean answer as an object in `out` and releases the string.
void func_08A213C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 text_holder = frame.at(0xCu), lookup_holder = frame.at(4u), result_holder = frame.at(8u);
    const u32 argument = checked_object_086(rt, ctx, word(rt, args), 0x08CAA7ECu);
    const u32 table = word(rt, argument);
    const u32 method = word(rt, table + 0xCu);
    give_pair(ctx, method, table);
    call(rt, ctx, method, {text_holder, argument});
    call(rt, ctx, 0x08A20CC8u, {lookup_holder, key});
    const u32 lookup = checked_object_086(rt, ctx, word(rt, lookup_holder), 0x08CAA7F4u);
    const u32 answer = call(rt, ctx, 0x08A20AA4u, {lookup, word(rt, text_holder)});
    call(rt, ctx, guest::new_bool_object, {result_holder, answer});
    move_holder_086(rt, ctx, out, result_holder);
    call(rt, ctx, guest::holder_destroy, {lookup_holder});
    release_string_086(rt, ctx, word(rt, text_holder), frame.at(0u));
}

// (out, a1, count, source): builds a temporary holder at 0x08A21818; with count > 0 stores virtual +0x54 of the object at
// *source into its object's +0x1C, otherwise makes a float object from +0x1C and assigns it to `out`; destroys both.
void func_08A21928(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 result = frame.at(0u), holder = frame.at(4u);
    call(rt, ctx, 0x08A21818u, {holder});
    const u32 temporary = word(rt, holder);
    if (count > 0) {
        const u32 object = checked_object_086(rt, ctx, word(rt, source), 0x08CAA8B4u);
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        const float value = call_float(rt, ctx, method, {object});
        put_float(rt, temporary + 0x1Cu, value);
    } else {
        if (temporary == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA91Cu});
        call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, temporary + 0x1Cu)});
        move_holder_086(rt, ctx, out, result);
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// (out, a1, count, holder, source, offset): opens a block from 0x08ABC2B8(source) filled by 0x08ABC608; with count > 0
// stores virtual +0x54 of *holder's object into block+offset (and notifies 0x08ABBE30 when it changed), else makes a float
// object from that slot and assigns it to `out`.
void func_08A22CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 handle = call(rt, ctx, 0x08ABC2B8u, {source});
    if (handle == 0u) return;
    const u32 block = frame.at(4u);
    if (call(rt, ctx, 0x08ABC608u, {handle, block}) == 0u) return;
    const u32 slot = block + offset;
    if (count > 0) {
        const u32 object = checked_object_086(rt, ctx, word(rt, holder), 0x08CAAA48u);
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        give(ctx, table);
        const float answer = call_float(rt, ctx, method, {object});
        if (!(answer == float_at(rt, slot))) {
            put_float(rt, slot, answer);
            call(rt, ctx, 0x08ABBE30u, {handle, block});
        }
        return;
    }
    const u32 result = frame.at(0u);
    call(rt, ctx, guest::new_float_object, {result}, {float_at(rt, slot)});
    move_holder_086(rt, ctx, out, result);
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08A1F174
} // namespace gt::game

GT_DECOMP(0x08A20EC0u, gt::game::st_08A1F174::func_08A20EC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A213C0u, gt::game::st_08A1F174::func_08A213C0, gt::ReturnKind::Word);
GT_DECOMP(0x08A21928u, gt::game::st_08A1F174::func_08A21928, gt::ReturnKind::Word);
GT_DECOMP(0x08A22CF0u, gt::game::st_08A1F174::func_08A22CF0, gt::ReturnKind::Word);
