// Structured rewrites of functions from 08A98B10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A98B10 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `data` (header 0xC bytes before, count at data-4); the empty
// string is left alone, and `sink` is scratch stack for the free. False for the empty string.
static bool release_string_600(Runtime &rt, AllegrexContext &ctx, u32 data, u32 sink) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return false;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, sink});
    return true;
}

} // namespace

// Constructor of `object`: base constructor, vtable 0x08CB7108, three words at +0x14 and the byte at +0x20 cleared.
void func_08A98B10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    put(rt, object, 0x08CB7108u);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x1Cu, 0u);
    put(rt, object + 0x18u, 0u);
    put8(rt, object + 0x20u, 0u);
    give(ctx, 0x08CB7108u);
}

// Builds `object` from (text, name, value): when the last four characters of *name compare equal to the string made from
// 0x08CB2698, the default holder is replaced by one made from `text` and `name`; then 0x08A9C1C0 constructs it. Returns object.
void func_08A9D0D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const u32 holder = frame.at(0x14u);
    const u32 extra = frame.at(0x8u);
    put(rt, frame.at(0x20u), argument(ctx, 3));
    call(rt, ctx, 0x08A90470u, {holder, 0x08CF6ED8u});
    const u32 length = word(rt, word(rt, name) - 0xCu);
    if (signed_of(length) >= 4) {
        const u32 start = length - 4u;
        if (length < start) call(rt, ctx, 0x08B5AEDCu, {0x08CB2680u, 0u, start, 4u});
        call(rt, ctx, 0x08B8D96Cu, {frame.at(0x10u), name, start, 4u});
        call(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08CB2698u, frame.at(0x2u)});
        u32 suffix = word(rt, frame.at(0x10u));
        const u32 expected = word(rt, frame.at(0x4u));
        const u32 suffix_length = word(rt, suffix - 0xCu);
        put(rt, frame.at(0x18u), suffix_length);
        const u32 expected_length = word(rt, expected - 0xCu);
        put(rt, frame.at(0x1Cu), expected_length);
        const u32 shorter = expected_length < suffix_length ? frame.at(0x1Cu) : frame.at(0x18u);
        s32 order = signed_of(suffix_length - expected_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {suffix, expected, word(rt, shorter), suffix_length, shorter});
        if (compared != 0u) order = signed_of(compared);
        if (release_string_600(rt, ctx, expected, frame.at(0x1u))) suffix = word(rt, frame.at(0x10u));
        release_string_600(rt, ctx, suffix, frame.at(0x0u));
        if (order == 0) {
            const u32 replacement = frame.at(0xCu);
            call(rt, ctx, 0x08A9C7B8u, {replacement, text, name});
            call(rt, ctx, guest::holder_reset, {holder, word(rt, replacement)});
            call(rt, ctx, guest::holder_destroy, {replacement});
        }
    }
    call(rt, ctx, 0x08A76AA0u, {extra});
    call(rt, ctx, 0x08A9C1C0u, {object, text, holder, word(rt, frame.at(0x20u)), extra, 0u, 0u});
    call(rt, ctx, guest::holder_destroy, {extra});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, object);
}

// Runs 0x08A9D0D4 on `object` with (text, name) and the value text + 0x40; returns object.
void func_08A9D2AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A9D0D4u, {object, text, argument(ctx, 2), text + 0x40u});
    give(ctx, object);
}

// Singleton at 0x08CFF6EC: a nonzero low byte of the argument forgets it; otherwise it is created (0x80 bytes) if null.
// Returns the pointer as stored.
void func_08A9DCB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 forget = argument(ctx, 0) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    if (forget != 0u) {
        put(rt, 0x08CFF6ECu, 0u);
    } else if (word(rt, 0x08CFF6ECu) == 0u) {
        const u32 block = call(rt, ctx, 0x08A5BC20u, {0x80u, 4u});
        call(rt, ctx, 0x08A9DBE0u, {block});
        put(rt, 0x08CFF6ECu, block);
    }
    give(ctx, word(rt, 0x08CFF6ECu));
}

// Destructor of `object` (vtable 0x08CD48C0): forgets the singleton, releases its holders, strings and containers, then
// runs the base destructor and frees the 0x80 bytes.
void func_08A9DDCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CD48C0u);
    call(rt, ctx, 0x08A9DCB0u, {1u});
    call(rt, ctx, guest::holder_destroy, {object + 0x78u});
    call(rt, ctx, guest::holder_destroy, {object + 0x74u});
    call(rt, ctx, 0x08B28DC4u, {object + 0x4Cu});
    release_string_600(rt, ctx, word(rt, object + 0x48u), frame.at(1u));
    release_string_600(rt, ctx, word(rt, object + 0x44u), frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {object + 0x40u});
    call(rt, ctx, guest::holder_destroy, {object + 0x3Cu});
    call(rt, ctx, guest::holder_destroy, {object + 0x38u});
    call(rt, ctx, guest::holder_destroy, {object + 0x34u});
    call(rt, ctx, 0x08C2F9F0u, {object + 0x2Cu});
    call(rt, ctx, 0x08C2F9A4u, {object + 0x24u});
    call(rt, ctx, 0x08C301B0u, {object + 0xCu, word(rt, object + 0x14u)});
    call(rt, ctx, 0x08A5BB5Cu, {object});
    call(rt, ctx, 0x08A5BC54u, {object, 0x80u, 4u});
}

// Constructor of `object`: base constructor, vtable 0x08CD48E0, `value` at +0x20 and +0x24 cleared.
void func_08A9E0F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A9E820u, {object});
    put(rt, object, 0x08CD48E0u);
    put(rt, object + 0x20u, value);
    put(rt, object + 0x24u, 0u);
    give(ctx, 0x08CD48E0u);
}

// Stores the third argument at object+0x24 and tail-calls the virtual method at vtable slot 0x20.
void func_08A9E20C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    put(rt, object + 0x24u, argument(ctx, 2));
    const u32 target = word(rt, table + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Takes the next word of the stream (cursor at stream+0x24) and hands it to 0x08B85EB8 with `object`; returns object.
void func_08A9E268(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 cursor = word(rt, stream + 0x24u);
    put(rt, stream + 0x24u, cursor + 4u);
    call(rt, ctx, 0x08B85EB8u, {object, word(rt, cursor), frame.at(0u)});
    give(ctx, object);
}

// Forwards to 0x08BEED1C on the member at object+0x20; returns object.
void func_08A9E300(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08BEED1Cu, {word(rt, object + 0x20u), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    give(ctx, object);
}

// Forwards to 0x08B89054 on the member at object+0x20; returns object.
void func_08A9E3FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B89054u, {word(rt, object + 0x20u), argument(ctx, 1)});
    give(ctx, object);
}

// Looks up a value with three keys through 0x08AA0690 and, if found, converts it into (object, destination) with
// 0x08B7C830. Returns 1 when that happened, else 0.
void func_08AA0800(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 first_key = argument(ctx, 2);
    const u32 second_key = argument(ctx, 3);
    const u32 third_key = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A6D2D4u, {holder, 0x08CFF348u});
    u32 converted = 0u;
    if (call(rt, ctx, 0x08AA0690u, {holder, first_key, second_key, third_key}) != 0u && word(rt, holder) != 0u) {
        const u32 value = call(rt, ctx, 0x08A6BFFCu, {word(rt, holder)});
        call(rt, ctx, 0x08B7C830u, {object, value, destination});
        converted = 1u;
    }
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, converted);
}

// Tail-calls the virtual method at vtable slot 0x110 with 1 as third argument.
void func_08AA1988(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x110u);
    give(ctx, target);
    tail_call(ctx, target, {object, argument(ctx, 1), 1u});
}

} // namespace st_08A98B10
} // namespace gt::game

GT_DECOMP(0x08A98B10u, gt::game::st_08A98B10::func_08A98B10, gt::ReturnKind::Word);
GT_DECOMP(0x08A9D0D4u, gt::game::st_08A98B10::func_08A9D0D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9D2ACu, gt::game::st_08A98B10::func_08A9D2AC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DCB0u, gt::game::st_08A98B10::func_08A9DCB0, gt::ReturnKind::Word);
GT_DECOMP(0x08A9DDCCu, gt::game::st_08A98B10::func_08A9DDCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E0F4u, gt::game::st_08A98B10::func_08A9E0F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E20Cu, gt::game::st_08A98B10::func_08A9E20C, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E268u, gt::game::st_08A98B10::func_08A9E268, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E300u, gt::game::st_08A98B10::func_08A9E300, gt::ReturnKind::Word);
GT_DECOMP(0x08A9E3FCu, gt::game::st_08A98B10::func_08A9E3FC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA0800u, gt::game::st_08A98B10::func_08AA0800, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1988u, gt::game::st_08A98B10::func_08AA1988, gt::ReturnKind::Word);
