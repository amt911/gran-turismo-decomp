// Structured rewrites of functions from 08BDE2F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE2F0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_zr468(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

// Stores the float argument f12 at frame+0 and calls 0x0896A9C4(a0, 0, 0, frame+0, 0); returns what the call leaves.
void func_08BE96B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float value = float_argument(ctx, 0);
    put_float(rt, frame.at(0u), value);
    call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, frame.at(0u), 0u}, {value});
}

// Drops the record at `buffer` from the vector at `container` (0x30-byte records, end at +4): the later records move
// down by one (the 0x2C bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns buffer.
void func_08BECA44(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 end = word(rt, container + 4u);
    if (buffer + 0x30u != end) {
        const s32 units = signed_of(end - (buffer + 0x30u)) >> 4;
        // Exact division by 3: the low word of the product with the inverse of 3.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 record = buffer;
            for (s32 index = 0; index != moved; ++index, record += 0x30u) {
                for (u32 offset = 4u; offset < 0x30u; offset += 4u) put(rt, record + offset, word(rt, record + 0x30u + offset));
            }
            end = word(rt, container + 4u);
        }
    }
    const u32 last = end - 0x30u;
    put(rt, container + 4u, last);
    const u32 table = word(rt, end - 0x30u);
    call(rt, ctx, word(rt, table), {last});
    give(ctx, buffer);
}

// Removes the record at `destination` from the vector at `self` (0x28-byte records, end at +4): the later records move
// down by one (the 0x24 bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns destination.
void func_08BF4814(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 end = word(rt, self + 4u);
    if (destination + 0x28u != end) {
        const s32 units = signed_of(end - (destination + 0x28u)) >> 3;
        // Exact division by 5: the low word of the product with the inverse of 5.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xCCCCCCCDu);
        if (moved > 0) {
            u32 record = destination;
            for (s32 index = 0; index != moved; ++index, record += 0x28u) {
                for (u32 offset = 4u; offset < 0x28u; offset += 4u) put(rt, record + offset, word(rt, record + 0x28u + offset));
            }
            end = word(rt, self + 4u);
        }
    }
    const u32 last = end - 0x28u;
    put(rt, self + 4u, last);
    const u32 table = word(rt, end - 0x28u);
    call(rt, ctx, word(rt, table), {last});
    give(ctx, destination);
}

} // namespace st_08BDE2F0
} // namespace gt::game

GT_DECOMP(0x08BE96B0u, gt::game::st_08BDE2F0::func_08BE96B0, gt::ReturnKind::Word);
GT_DECOMP(0x08BECA44u, gt::game::st_08BDE2F0::func_08BECA44, gt::ReturnKind::Word);
GT_DECOMP(0x08BF4814u, gt::game::st_08BDE2F0::func_08BF4814, gt::ReturnKind::Word);
