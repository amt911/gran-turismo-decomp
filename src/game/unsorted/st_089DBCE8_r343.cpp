// Structured rewrites of functions from 089DBCE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DBCE8_r343 {

using namespace gt::game::structured;

namespace {

// $s0 and $s1 as the original holds them across its calls, put back on exit: callees save them in their frames, and a
// later callee reads those dead stack words into guest memory.
struct KeptRegisters_r343 {
    AllegrexContext &ctx;
    const u32 before_first;
    const u32 before_second;
    KeptRegisters_r343(AllegrexContext &context, u32 first, u32 second)
        : ctx(context), before_first(context.gpr[16]), before_second(context.gpr[17]) {
        ctx.gpr[16] = first;
        ctx.gpr[17] = second;
    }
    ~KeptRegisters_r343() {
        ctx.gpr[16] = before_first;
        ctx.gpr[17] = before_second;
    }
};

} // namespace

} // namespace st_089DBCE8_r343
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089DBCE8_r343;

// Destructor of the object at a0: resets its two vtables, releases the string at +0x134, destroys the six member arrays
// from +0x128 down to +0xEC (two of each kind per loop) and finishes with 0x0896BC0C.
GT_FUNCTION(0x089DBCE8u, mImageShape_destroy, Word, (Game &game, Ptr<mImageShape> self)) {
    GT_FRAME(0x30u);
    self->method_table = methods_of_mImageShape;
    self->f38 = methods_08CBC970;
    gt_core_holder_destroy(game, self + 0x13Cu);
    gt_core_holder_destroy(game, self + 0x138u);
    const u32 text = self->image_path;
    const u32 header = text - 0xCu;
    // The shared empty string is left alone.
    if (header != &g_empty_string_sentinel && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
    for (u32 cursor = self + 0x128u; cursor != self + 0x110u; cursor -= 0xCu) {
        func_08C06684(game, Ptr<Object_089E8408_current>(cursor)->f0[0u], Ptr<Object_089E8408_current>(cursor)->f0[1u]);
        const u32 block = Ptr<Object_089E8408_current>(cursor)->f0[0u];
        if (block != 0u) gt_libc_free(game, block);
    }
    for (u32 cursor = self + 0x110u; cursor != self + 0xF8u; cursor -= 0xCu) {
        func_08BF0BF0(game, Ptr<Object_089E8408_current>(cursor)->f0[0u], Ptr<Object_089E8408_current>(cursor)->f0[1u]);
        const u32 block = Ptr<Object_089E8408_current>(cursor)->f0[0u];
        if (block != 0u) gt_libc_free(game, block);
    }
    for (u32 cursor = self + 0xF8u; cursor != self + 0xE0u; cursor -= 0xCu) {
        func_08BF0BF0(game, Ptr<Object_089E8408_current>(cursor)->f0[0u], Ptr<Object_089E8408_current>(cursor)->f0[1u]);
        const u32 block = Ptr<Object_089E8408_current>(cursor)->f0[0u];
        if (block != 0u) gt_libc_free(game, block);
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// Resizes the active vector of 16-byte elements (bit 9 of +0x140 picks it) of a0 to a2 elements, then copies a2 elements
// from the source array a1 into it.
GT_FUNCTION(0x089DCD6Cu, set_vector4_list, Void, (Game &game, Ptr<Object_089DCD6C> self, u32 source, u32 want)) {
    GT_FRAME(0x30u);
    const float one = 1.0f;
    put_float(game, frame.at(0u), one);
    put_float(game, frame.at(4u), one);
    put_float(game, frame.at(8u), one);
    put_float(game, frame.at(0xCu), one);
    const u32 active = bit_field(self->vector_list_index, 9u, 1u);
    const Ptr<Object_089E8408_current> vector = address_of(self->vector_lists[active]);
    const Ptr<Object_08BF0C9C_1> begin = vector->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 4);
    if (want < count) {
        erase_vector_range_2(game, vector, begin + want * 0x10u, end);
    } else {
        fill_insert_vec4(game, vector, end, want - count, frame.at(0u));
    }
    for (u32 index = 0u; index < want; ++index) {
        const u32 active_now = bit_field(self->vector_list_index, 9u, 1u);
        const u32 element_offset = index * 0x10u;
        const u32 data = self->vector_lists[active_now].f0[0u];
        Vector4_assign(game, data + element_offset, source + index * 0x10u);
    }
}

// Appends a 16-byte float record to the vector at object (a0) + 0x3C. An empty vector takes the record at a1; otherwise the
// new one combines it with the last (x, y = max; z, w = min; z = x, w = y when z <= x or w <= y). 0x08C16984 grows it.
GT_FUNCTION(0x08A15DA8u, push_intersected_rectangle, Void, (Game &game, Ptr<Object_08A15534> object, Ptr<Vector4> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    const Ptr<Object_08C16984> vector = address_of(object->entry_list);
    const Ptr<Object_08C15F9C> end = vector->end;
    const Ptr<Object_08C15F9C> begin = vector->begin;
    if (signed_of(end - begin) >> 4 == 0) {
        const u32 capacity = vector->f8;
        if (end == capacity) {
            insert_element_into_vector(game, vector, end, record);
            return;
        }
        Ptr<Object_08C15F9C> slot = end;
        if (end != 0u) {
            const float w = record->w;
            const float x = record->x;
            const float y = record->y;
            const float z = record->z;
            end->fC = w;
            end->x[0u] = std::bit_cast<u32>(x);
            end->y = y;
            end->z = z;
            slot = vector->end;
        }
        vector->end = slot + 0x10u;
        return;
    }
    const Ptr<Vector4> last = end - 0x10u;
    float x = last->x;
    const float new_x = record->x;
    if (x < new_x) x = new_x;
    float y = last->y;
    const float new_y = record->y;
    if (y < new_y) y = new_y;
    float z = last->z;
    const float new_z = record->z;
    if (!(z < new_z)) z = new_z;
    float w = last->w;
    const float new_w = record->w;
    if (!(w < new_w)) w = new_w;
    if (z <= x || w <= y) {
        z = x;
        w = y;
    }
    const u32 capacity = vector->f8;
    local_0.x = x;
    local_0.y = y;
    local_0.z = z;
    local_0.w = w;
    if (end == capacity) {
        insert_element_into_vector(game, vector, end, &local_0);
        return;
    }
    Ptr<Object_08C15F9C> slot = end;
    if (end != 0u) {
        end->fC = w;
        end->x[0u] = std::bit_cast<u32>(x);
        end->y = y;
        end->z = z;
        slot = vector->end;
    }
    vector->end = slot + 0x10u;
}

} // namespace gt::game

