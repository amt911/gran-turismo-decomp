// Structured rewrites of functions from 08934238 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08934238 {

using namespace gt::game::structured;

namespace {

// The first callee-saved register: callees read it as a left-over, so these bodies keep the original's value in it.
static u32 &kept_register_r2190(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

// Multiplies the 3x3 matrix at a1 (stored by columns) by the vector at a2 and writes the vector to a0.
void func_08B4AB04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const u32 row_address = matrix + offset;
        const float sum = psp_mul(float_at(rt, row_address), float_at(rt, vector)) +
                          psp_mul(float_at(rt, row_address + 0xCu), float_at(rt, vector + 4u)) +
                          psp_mul(float_at(rt, row_address + 0x18u), float_at(rt, vector + 8u));
        put_float(rt, result + offset, sum);
    }
}

// Constructs `count` (a1) records of 0x1C bytes at a0 as copies of the record at a2 (a word and two vectors of 2-byte elements).
// The count is kept at frame+0x10 before the first copy and checked again at the end of each record; it is left in v0.
void func_08BDE5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    if (count == 0u) return;
    put(rt, frame.at(0x10u), count);
    u32 record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            put(rt, record, word(rt, source));
            const u32 source_end = word(rt, source + 8u);
            const u32 source_begin = word(rt, source + 4u);
            put(rt, record + 8u, 0u);
            const s32 elements = signed_of(source_end - source_begin) >> 1;
            put(rt, record + 4u, 0u);
            put(rt, record + 0xCu, 0u);
            u32 bytes = 0u;
            u32 buffer = 0u;
            if (elements != 0) {
                bytes = static_cast<u32>(elements) * 2u;
                buffer = call(rt, ctx, guest::malloc, {bytes});
            }
            put(rt, record + 8u, buffer);
            put(rt, record + 4u, buffer);
            put(rt, record + 0xCu, buffer + bytes);
            give(ctx, buffer + bytes);
            const u32 end = call(rt, ctx, 0x08BDD8D8u, {word(rt, source + 4u), word(rt, source + 8u), buffer, frame.at(1u)});
            put(rt, record + 8u, end);
            const u32 second_source_end = word(rt, source + 0x14u);
            const u32 second_source_begin = word(rt, source + 0x10u);
            put(rt, record + 0x14u, 0u);
            const s32 second_elements = signed_of(second_source_end - second_source_begin) >> 1;
            put(rt, record + 0x10u, 0u);
            put(rt, record + 0x18u, 0u);
            u32 second_bytes = 0u;
            u32 second_buffer = 0u;
            if (second_elements != 0) {
                second_bytes = static_cast<u32>(second_elements) * 2u;
                second_buffer = call(rt, ctx, guest::malloc, {second_bytes});
            }
            put(rt, record + 0x14u, second_buffer);
            put(rt, record + 0x10u, second_buffer);
            put(rt, record + 0x18u, second_buffer + second_bytes);
            give(ctx, second_buffer + second_bytes);
            const u32 second_end = call(rt, ctx, 0x08BDD910u, {word(rt, source + 0x10u), word(rt, source + 0x14u), second_buffer, frame.at(0u)});
            put(rt, record + 0x14u, second_end);
        }
        record += 0x1Cu;
    } while (word(rt, frame.at(0x10u)) != index);
    give(ctx, word(rt, frame.at(0x10u)));
}

} // namespace st_08934238
} // namespace gt::game

GT_DECOMP(0x08B4AB04u, gt::game::st_08934238::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08BDE5B0u, gt::game::st_08934238::func_08BDE5B0, gt::ReturnKind::Word);
