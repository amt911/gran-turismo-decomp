// Structured rewrites of functions from 08934238 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B4.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x08B4AB04u, multiply_matrix3_by_vector3, Void, (Game &game, u32 result, u32 matrix, Ptr<Vector3> vector)) {
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const Ptr<Object_08B4AB04_row_address> row_address = matrix + offset;
        const float sum = psp_mul(row_address->x_coefficient, vector->x) +
                          psp_mul(row_address->y_coefficient, vector->y) +
                          psp_mul(row_address->z_coefficient, vector->z);
        put_float(game, result + offset, sum);
    }
}

// Constructs `count` (a1) records of 0x1C bytes at a0 as copies of the record at a2 (a word and two vectors of 2-byte elements).
// The count is kept at frame+0x10 before the first copy and checked again at the end of each record; it is left in v0.
GT_FUNCTION(0x08BDE5B0u, construct_repeated_28byte_records, Void, (Game &game, Ptr<Object_08BDE5B0> records, u32 count, Ptr<Object_08BDE5B0_2> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_10, 0x10u);
    if (count == 0u) return;
    local_10 = count;
    Ptr<Object_08BDE5B0> record = records;
    u32 index = 0u;
    do {
        ++index;
        if (record != 0u) {
            record->f0 = source->f0;
            const u32 source_end = source->source_end;
            const Ptr<Object_08BDD8D8> source_begin = source->source_begin;
            record->f8 = 0u;
            const s32 elements = signed_of(source_end - source_begin) >> 1;
            record->f4 = 0u;
            record->fC = 0u;
            u32 bytes = 0u;
            Ptr<Object_08BDD8D8_2> buffer = 0u;
            if (elements != 0) {
                bytes = static_cast<u32>(elements) * 2u;
                buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
            }
            record->f8 = buffer;
            record->f4 = buffer;
            record->fC = buffer + bytes;
            const u32 end = copy_first_pair_vector(game, source->source_begin, source->source_end, buffer);
            record->f8 = end;
            const u32 second_source_end = source->f14;
            const Ptr<Object_08BDD910> second_source_begin = source->f10;
            record->f14 = 0u;
            const s32 second_elements = signed_of(second_source_end - second_source_begin) >> 1;
            record->f10 = 0u;
            record->f18 = 0u;
            u32 second_bytes = 0u;
            Ptr<Object_08BDD910_2> second_buffer = 0u;
            if (second_elements != 0) {
                second_bytes = static_cast<u32>(second_elements) * 2u;
                second_buffer = static_cast<u32>(gt_libc_malloc(game, second_bytes));
            }
            record->f14 = second_buffer;
            record->f10 = second_buffer;
            record->f18 = second_buffer + second_bytes;
            const u32 second_end = copy_second_pair_vector(game, source->f10, source->f14, second_buffer);
            record->f14 = second_end;
        }
        ++record;
    } while (local_10 != index);
}

} // namespace gt::game
