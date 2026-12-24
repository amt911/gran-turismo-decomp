// Structured rewrites of functions from 08C33F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C33F44 {

using namespace gt::game::structured;

// Destroys the holder at +4 of every 12-byte element in [first, end).
void func_08C35198(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != end; element += 0xCu) {
        call(rt, ctx, guest::holder_destroy, {element + 4u});
    }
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

GT_DECOMP(0x08C35198u, gt::game::st_08C33F44::func_08C35198, gt::ReturnKind::Word);
GT_DECOMP(0x08C39AF8u, gt::game::st_08C33F44::func_08C39AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C39CD8u, gt::game::st_08C33F44::func_08C39CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08C3C6D4u, gt::game::st_08C33F44::func_08C3C6D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CCE0u, gt::game::st_08C33F44::func_08C3CCE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C3CF6Cu, gt::game::st_08C33F44::func_08C3CF6C, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D074u, gt::game::st_08C33F44::func_08C3D074, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D0A4u, gt::game::st_08C33F44::func_08C3D0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3D4F8u, gt::game::st_08C33F44::func_08C3D4F8, gt::ReturnKind::Word);
