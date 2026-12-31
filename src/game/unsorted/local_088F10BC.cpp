// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Stores a value into one of the game's global words.
void store_global(Game &game, u32 address, u32 value) {
    put(game, address, value);
}

} // namespace

// For count in 1..100 and value != 0: 500 * (the low word of value * count, divided by 50), or 500 when that is 0. Otherwise 0.
GT_FUNCTION(0x088F10BCu, compute_stepped_amount, Word, (Game &game, u32 value, u32 count)) {
    if (count - 1u >= 100u || value == 0u) return 0u;
    const u32 result = (high_product(value * count, 0x51EB851Fu) >> 4) * 500u;
    return result != 0u ? result : 500u;
}

// Constructor: builds the base from (self, source), sets the table 0x08CCFB80 and copies the word at source + 0x14C to self + 0x20.
GT_FUNCTION(0x089F51E4u, Class_08CCFB80_construct, Void, (Game &game, Ptr<Object_089F51E4> self, Ptr<Object_089A41A8> source)) {
    GT_FRAME(0x10u);
    Class_08CCF8B0_construct(game, pointer_cast<Object_089E4AEC>(self), source);
    self->method_table = methods_08CCFB80;
    self->held_object = source->f14C;
}

// steer_sound_phase with x folded into [-0.25, 0.25]: -0.5 - x below -0.25, 0.5 - x above 0.25. The other arguments pass through.
GT_FUNCTION(0x08AC88A0u, steer_sound_with_folded_phase, Void, (Game &game, u32 b, u32 c, u32 d, u32 e, u32 g, u32 h, u32 i, u32 j, float x)) {
    float folded = x;
    if (x < -0.25f) {
        folded = -0.5f - x;
    } else if (0.25f < x) {
        folded = 0.5f - x;
    }
    steer_sound_phase(game, b, c, d, e, g, h, i, j, folded);
}

// Takes self and three floats x, y, z: compute_log2 gets y / z, then compute_bandwidth_bandpass_coefficients gets (self, x, sqrt(y * z), that result).
GT_FUNCTION(0x08AD78C8u, set_bandpass_from_band_edges, Void, (Game &game, Ptr<Object_08AD77F0> self, float x, float y, float z)) {
    const float root = std::sqrt(psp_mul(y, z));
    float result = 0.0f;
    {
        GT_FRAME(0x20u);
        result = compute_log2(game, y / z);
    }
    compute_bandwidth_bandpass_coefficients(game, self, x, root, result);
}

// Walks the list after `list` (node: +4 next, +8 a signed value; a negative value ends the walk). When `buffer` is set, stores
// each node's value there in turn. Returns the number of nodes.
GT_FUNCTION(0x08AD8C5Cu, collect_node_values, Word, (Game &game, Ptr<Object_08AD8C5C> list, Ptr<u32> buffer)) {
    Ptr<Object_08AD8C5C_node> node = list->head;
    if (signed_of(node->f8) < 0) node = 0u;
    u32 count = 0u;
    Ptr<u32> out = buffer;
    while (node != 0u) {
        ++count;
        if (buffer != 0u) *out = node->f8;
        node = node->next;
        ++out;
        if (signed_of(node->f8) < 0) node = 0u;
    }
    return count;
}

// Formats (format, up to six arguments) into a stack buffer and hands the buffer and the out to set_flag_by_name.
GT_FUNCTION(0x08ADFF20u, set_flag_by_formatted_name, Void, (Game &game, u32 format, u32 out, u32 b, u32 c, u32 d, u32 e, u32 g, u32 h)) {
    GT_SHARED_FRAME(0x430u);
    GT_LOCAL(s8, local_0, 0u);
    GT_LOCAL(u32[6], local_418, 0x418u);
    local_418[0] = b;
    local_418[1] = c;
    local_418[2] = d;
    local_418[3] = e;
    local_418[4] = g;
    local_418[5] = h;
    gt_libc_vsprintf(game, address_of(local_0), format, address_of(local_418[0]));
    set_flag_by_name(game, &local_0, out);
}

// Sets the global at 0x08D471C0.
GT_FUNCTION(0x08AF7CB8u, func_08AF7CB8, Word, (Game &game, u32 value)) {
    store_global(game, &g_sprite_owner, value);
    return 0x08D40000u;
}

// Sets the global at 0x08D471BC.
GT_FUNCTION(0x08AF7DE8u, func_08AF7DE8, Void, (Game &game, u32 value)) {
    store_global(game, &g_sprite_index_base, value);
}

// Sets the global at 0x08D472A4.
GT_FUNCTION(0x08AFA9F8u, func_08AFA9F8, Void, (Game &game, u32 value)) {
    store_global(game, &g_08D472A4, value);
}

// Sets the global at 0x08D472A0.
GT_FUNCTION(0x08AFAA10u, func_08AFAA10, Void, (Game &game, Ptr<Object_08AFA5C0> value)) {
    store_global(game, &g_08D472A0, value);
}

// Looks up the object for the handle and calls its method at table +0x8C with (object, handle); -1 (both words) when there is none.
GT_FUNCTION(0x08B0C56Cu, call_handle_virtual_doubleword, DoubleWord, (Game &game, Ptr<Object_08AC0290_1> handle)) {
    GT_FRAME(0x10u);
    const u32 object = func_08B0C43C(game, pointer_cast<Object_08B0C43C>(handle));
    if (object == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    frame.close();
    const GuestResult result = call_virtual(game, object, 0x8Cu, {object, handle});
    return pair(result.v0, result.v1);
}

// Stores at self + 0x14 the float that the object held by `holder` answers through slot 0x54.
GT_FUNCTION(0x08B889D4u, hFloat_assign_value_2, Word, (Game &game, Ptr<hFloat> self, Ptr<Object_08B889D4_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult result = call_virtual(game, object, 0x54u, {object});
    self->f14 = result.f0;
    return result.v0;
}

} // namespace gt::game
