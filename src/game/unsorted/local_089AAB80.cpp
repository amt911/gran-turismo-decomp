// Functions that share the helpers of this file.
#include "gt/globals/08CF4.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static float quiet_r2064(float value) { return float_of(bits_of(value) | 0x00400000u); }
static float add_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : a + b; }
static float mul_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : psp_mul(a, b); }

} // namespace

// Updates the two floats of `object` (a0) at +0xE4 / +0xE8 from a 4-float record at +0xA0 (the record 0x089AA48C or 0x089A3130(a1) returns,
// filled by 0x08969B98 when that is non-zero), moved halfway to the previous record; passes the new pair through 0x089A8A78 under
// the lock at 0x08CF4A2C.
GT_FUNCTION(0x089AAB80u, set_position_to_widget_center, Void, (Game &game, Ptr<Object_089AA48C> object, Ptr<Object_08968668> aux)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    u32 result = get_first_live_link(game, object);
    if (aux != 0u) result = get_focused_widget(game, aux);
    bits(local_10) = 0u;
    bits(local_14) = 0u;
    bits(local_18) = 0u;
    bits(local_1C) = 0u;
    const Ptr<Vector4> record = address_of(object->position);
    if (result != 0u) {
        get_screen_box(game, result, &local_10, &local_14, &local_18, &local_1C);
    } else if (address_of(local_10) != record) {
        local_1C = record->w;
        local_10 = record->x;
        local_14 = record->y;
        local_18 = record->z;
    }
    const float half = float_of(0x3F000000u);
    const float y_new = add_r2064(local_14, mul_r2064(local_1C, half));
    const float x_new = add_r2064(local_10, mul_r2064(local_18, half));
    local_4 = y_new;
    local_0 = x_new;
    clamp_point_to_rect(game, pointer_cast<Object_08809BB0_1>(object), &local_0, &local_4);
    gt_libc_page_heap_heap_lock(game, data_position_pair_lock);
    const float fy = local_4;
    const float fx = local_0;
    object->position_y = fy;
    object->position_x = fx;
    gt_libc_page_heap_heap_unlock(game, data_position_pair_lock);
}

// Moves the 0x20-byte elements from source up to self+4 down to destination (copying each with Vector4_assign and its +0x10 word),
// tells func_08B892A0 the final cursor and the old end, then shrinks the count at self+4 by the moved distance rounded down to 0x20.
GT_FUNCTION(0x08B895E0u, erase_vector4_element_range, Void, (Game &game, Ptr<Object_08B893E8> self, Ptr<Object_08B892A0> destination, Ptr<Object_08B892A0_1> source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(self->end - source) >> 5;
    Ptr<Object_08B892A0> out = destination;
    if (count > 0) {
        Ptr<Object_08B892A0_1> from = source;
        for (s32 i = 0; i < count; ++i) {
            if (from != out) {
                Vector4_assign(game, out, from);
                out->f10 = from->f10;
            }
            ++from;
            ++out;
        }
    }
    func_08B892A0(game, out, self->end);
    const Ptr<Object_08B892A0_1> size = self->end;
    self->end = size - ((source - destination) & ~31u);
}

} // namespace gt::game
