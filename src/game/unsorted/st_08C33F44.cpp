// Structured rewrites of functions from 08C33F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C33F44 {

using namespace gt::game::structured;

// Asks the object in *source (argument 2) for a temporary string (virtual +0xC), hands it to 0x08C33F1C with the
// target (argument 1) and drops the string's reference.
void func_08C33F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    call(rt, ctx, 0x08C33F1Cu, {target, text});

    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) {  // the shared empty string is not counted
        give(ctx, 0x08D74FD0u);
        return;
    }
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
}

// Gets a holder from the object in *source (argument 2, virtual +0xF0), passes a copy of it to 0x08C34248 with the
// target (argument 1) and destroys both holders.
void func_08C34520(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 copy = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B8u});
    call_virtual(rt, ctx, object, 0xF0u, {holder, object});
    call(rt, ctx, 0x08A76ABCu, {copy, holder});
    call(rt, ctx, 0x08C34248u, {target, copy});
    call(rt, ctx, guest::holder_destroy, {copy});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Destroys the holder at +4 of every 12-byte element in [first, end).
void func_08C35198(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != end; element += 0xCu) {
        call(rt, ctx, guest::holder_destroy, {element + 4u});
    }
}

// Builds a 0x24-byte object (vtable 0x08CD5A40) holding the two word pairs at arguments 2 and 3, and stores a
// shared pointer to it into self (argument 0). Argument 1 goes to the constructor of the temporary.
void func_08C38B2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 first_pair = argument(ctx, 2);
    const u32 second_pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(8u);
    const u32 pointer = frame.at(4u);
    const u32 raw = frame.at(0u);
    const u32 first_low = word(rt, first_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 second_low = word(rt, second_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {text, name, first_pair, second_pair});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {object, text});
    put(rt, object, 0x08CD5A40u);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    give(ctx, first_high);
    call(rt, ctx, 0x08A69D68u, {text, first_low, 0x08B80000u});
    put(rt, raw, object);
    call(rt, ctx, 0x08A5D414u, {pointer, raw});
    call(rt, ctx, 0x08A7C5C8u, {self, pointer});
    call(rt, ctx, guest::holder_destroy, {pointer});
}

// Reads one signed byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
void func_08C39AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 count = call_virtual(rt, ctx, stream, 0x108u, {stream, buffer, 1u});
    give(ctx, count == 1u ? static_cast<u32>(s8_at(rt, buffer)) : 0u);
}

// Reads one unsigned byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
void func_08C39CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 count = call_virtual(rt, ctx, stream, 0x108u, {stream, buffer, 1u});
    give(ctx, count == 1u ? u8_at(rt, buffer) : 0u);
}

// Constructor: runs 0x08B0DF38 on the object and 0x08B0C304 on its member at +0xF8, then fills in their fields.
void func_08C3C6D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = self + 0xF8u;
    call(rt, ctx, 0x08B0DF38u, {self});
    call(rt, ctx, 0x08B0C304u, {member});
    put(rt, member + 0x18u, 0x08AC0290u);
    put(rt, member + 0x1Cu, 0u);
    put(rt, self + 0x54u, member);
    put(rt, self + 0x6Cu, 0x08B10588u);
    put(rt, self + 0x74u, 0x08B10590u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x70u, 0u);
    give(ctx, 0x08B10588u);
}

// Constructor of (object, argument 1, size): the base 0x08B24954 with 0x2000, then the vtable 0x08CD6790.
void func_08C3CCE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B24954u, {object, source, 0x2000u, size});
    put(rt, object, 0x08CD6790u);
    give(ctx, 0x08CD6790u);
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
void func_08C3CF6C(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    for (u32 i = 0u; i != count; ++i) {
        put(rt, destination, value);
        destination += 4u;
    }
    give(ctx, destination);
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
void func_08C3D074(Runtime &rt, AllegrexContext &ctx) {
    u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    for (u32 i = 0u; i != count; ++i) {
        put(rt, destination, value);
        destination += 4u;
    }
    give(ctx, destination);
}

// Fills the words in [first, end) with the word at argument 2; returns end, and leaves v0 alone for an empty range.
void func_08C3D0A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 value = word(rt, argument(ctx, 2));
    if (first == end) return;
    for (u32 cursor = first; cursor != end; cursor += 4u) put(rt, cursor, value);
    give(ctx, end);
}

// Passes a non-null pointer (argument 1) on to 0x08B64654 as its first argument.
void func_08C3D4F8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 block = argument(ctx, 1);
    if (block == 0u) return;
    tail_call(ctx, 0x08B64654u, {block});
}

} // namespace st_08C33F44
} // namespace gt::game

GT_DECOMP(0x08C33F44u, gt::game::st_08C33F44::func_08C33F44, gt::ReturnKind::Word);
GT_DECOMP(0x08C34520u, gt::game::st_08C33F44::func_08C34520, gt::ReturnKind::Word);
GT_DECOMP(0x08C35198u, gt::game::st_08C33F44::func_08C35198, gt::ReturnKind::Word);
GT_DECOMP(0x08C38B2Cu, gt::game::st_08C33F44::func_08C38B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C39AF8u, gt::game::st_08C33F44::func_08C39AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C39CD8u, gt::game::st_08C33F44::func_08C39CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C6D4u, gt::game::st_08C33F44::func_08C3C6D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CCE0u, gt::game::st_08C33F44::func_08C3CCE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CF6Cu, gt::game::st_08C33F44::func_08C3CF6C, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D074u, gt::game::st_08C33F44::func_08C3D074, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D0A4u, gt::game::st_08C33F44::func_08C3D0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D4F8u, gt::game::st_08C33F44::func_08C3D4F8, gt::ReturnKind::Word);
