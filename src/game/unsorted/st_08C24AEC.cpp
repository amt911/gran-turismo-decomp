// Structured rewrites of functions from 08C24AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C24AEC {

using namespace gt::game::structured;

// vector<char>::insert of one byte: vector {begin, end, capacity end}, position, pointer to the byte. With spare room the
// tail moves up in place; otherwise the size is doubled into a new buffer and the old one is freed.
void func_08C24AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}});
    const u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        u32 old_end = end;
        if (old_end != 0u) {
            put8(rt, old_end, u8_at(rt, old_end - 1u));
            old_end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, old_end + 1u);
        const u32 count = old_end - 1u - position;
        const u32 byte = u8_at(rt, source);
        call(rt, ctx, guest::memmove, {old_end - count, position, count});
        put8(rt, position, byte);
        return;
    }
    const u32 size = end - word(rt, vector);
    if (size == 0xFFFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CB09FCu});  // length error: throws
    u32 bytes = 1u;
    if (size != 0u) {
        bytes = size * 2u;
        if (bytes < size) bytes = 0xFFFFFFFFu;
    }
    const u32 buffer = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08C24A38u, {word(rt, vector), position, buffer, frame.at(2u)});
    if (gap != 0u) put8(rt, gap, u8_at(rt, source));
    const u32 new_end = call(rt, ctx, 0x08C24A38u, {position, word(rt, vector + 4u), gap + 1u, frame.at(1u)});
    call(rt, ctx, 0x08C24A18u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_buffer = word(rt, vector);
    const u32 old_capacity_end = word(rt, vector + 8u);
    if (old_buffer != 0u) call(rt, ctx, 0x08A5BC54u, {old_buffer, old_capacity_end - old_buffer, 4u});
    const u32 capacity_end = buffer + bytes;
    give(ctx, capacity_end);
    put(rt, vector + 8u, capacity_end);
    put(rt, vector + 4u, new_end);
    put(rt, vector, buffer);
}

} // namespace st_08C24AEC
} // namespace gt::game

GT_DECOMP(0x08C24AECu, gt::game::st_08C24AEC::func_08C24AEC, gt::ReturnKind::Word);
