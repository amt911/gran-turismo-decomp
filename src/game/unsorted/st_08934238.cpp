// Structured rewrites of functions from 08934238 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08934238 {

using namespace gt::game::structured;

namespace {

// The first callee-saved register: callees read it as a left-over, so these bodies keep the original's value in it.
static u32 &kept_register_r2190(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

} // namespace st_08934238
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08934238;

// Multiplies the 3x3 matrix at a1 (stored by columns) by the vector at a2 and writes the vector to a0.
GT_FUNCTION(0x08B4AB04u, func_08B4AB04, Void, (Game &game, u32 result, u32 matrix, u32 vector)) {
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const u32 row_address = matrix + offset;
        const float sum = psp_mul(float_at(game, row_address), float_at(game, vector)) +
                          psp_mul(float_at(game, row_address + 0xCu), float_at(game, vector + 4u)) +
                          psp_mul(float_at(game, row_address + 0x18u), float_at(game, vector + 8u));
        put_float(game, result + offset, sum);
    }
}

// Constructs `count` (a1) records of 0x1C bytes at a0 as copies of the record at a2 (a word and two vectors of 2-byte elements).
// The count is kept at frame+0x10 before the first copy and checked again at the end of each record; it is left in v0.
GT_FUNCTION(0x08BDE5B0u, func_08BDE5B0, Void, (Game &game, u32 records, u32 count, u32 source)) {
    Frame frame(game, 0x50u);
    if (count == 0u) return;
    put(game, frame.at(0x10u), count);
    u32 record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            put(game, record, word(game, source));
            const u32 source_end = word(game, source + 8u);
            const u32 source_begin = word(game, source + 4u);
            put(game, record + 8u, 0u);
            const s32 elements = signed_of(source_end - source_begin) >> 1;
            put(game, record + 4u, 0u);
            put(game, record + 0xCu, 0u);
            u32 bytes = 0u;
            u32 buffer = 0u;
            if (elements != 0) {
                bytes = static_cast<u32>(elements) * 2u;
                buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
            }
            put(game, record + 8u, buffer);
            put(game, record + 4u, buffer);
            put(game, record + 0xCu, buffer + bytes);
            const u32 end = func_08BDD8D8(game, word(game, source + 4u), word(game, source + 8u), buffer);
            put(game, record + 8u, end);
            const u32 second_source_end = word(game, source + 0x14u);
            const u32 second_source_begin = word(game, source + 0x10u);
            put(game, record + 0x14u, 0u);
            const s32 second_elements = signed_of(second_source_end - second_source_begin) >> 1;
            put(game, record + 0x10u, 0u);
            put(game, record + 0x18u, 0u);
            u32 second_bytes = 0u;
            u32 second_buffer = 0u;
            if (second_elements != 0) {
                second_bytes = static_cast<u32>(second_elements) * 2u;
                second_buffer = static_cast<u32>(gt_libc_malloc(game, second_bytes));
            }
            put(game, record + 0x14u, second_buffer);
            put(game, record + 0x10u, second_buffer);
            put(game, record + 0x18u, second_buffer + second_bytes);
            const u32 second_end = func_08BDD910(game, word(game, source + 0x10u), word(game, source + 0x14u), second_buffer);
            put(game, record + 0x14u, second_end);
        }
        record += 0x1Cu;
    } while (word(game, frame.at(0x10u)) != index);
}

} // namespace gt::game
