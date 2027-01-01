// Structured rewrites of functions from 089AD2F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AD2F8 {

using namespace gt::game::structured;

namespace {

// The object in a holder slot; a null one is reported first.
static u32 held_object_r230(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA59E4});
    return object;
}

// Drops one use of a string's characters and frees its block on the last one; the shared empty string is left alone.
static void release_text_r230(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 scratch) {
    const u32 block = characters - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, scratch});
}

} // namespace

} // namespace st_089AD2F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AD2F8;

// Pushes a clip box (x, y, w, h floats) on the object's stack (top index +0x5C, boxes +0x58), intersected with the
// previous one, and applies it through virtual +0x144 when it is not empty.
GT_FUNCTION(0x089AD2F8u, push_clip_box, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Vector4> box)) {
    GT_FRAME(0x20u);
    if (func_089A8EA8(game, object) == 0u) return;
    u32 top_index = bits(object->navigation_state.rest_limit) + 1u;
    bits(object->navigation_state.rest_limit) = top_index;
    Ptr<Vector4> boxes = 0u;
    if (signed_of(top_index) > 0) {
        boxes = object->navigation_state.f40;
        const Ptr<Vector4> entry = boxes + top_index * 16u;
        const Ptr<Vector4> previous = entry - 16u;
        const float x = box->x;
        const float previous_x = previous->x;
        const float left = previous_x < x ? x : previous_x;
        const float y = box->y;
        const float previous_y = previous->y;
        const float top = previous_y < y ? y : previous_y;
        const float previous_right = previous_x + previous->z;
        const float box_right = x + box->z;
        const float right = previous_right < box_right ? previous_right : box_right;
        const float previous_bottom = previous_y + previous->w;
        const float box_bottom = y + box->w;
        const float bottom = previous_bottom < box_bottom ? previous_bottom : box_bottom;
        float width = right - left;
        float height = bottom - top;
        if (width <= 0.0f || height <= 0.0f) {
            width = 0.0f;
            height = 0.0f;
        }
        put_float(game, frame.at(0u), left);
        put_float(game, frame.at(4u), top);
        put_float(game, frame.at(8u), width);
        put_float(game, frame.at(0xCu), height);
        if (entry != frame.at(0u)) {
            entry->w = height;
            entry->x = left;
            entry->y = top;
            entry->z = width;
            top_index = bits(object->navigation_state.rest_limit);
            boxes = object->navigation_state.f40;
        }
    } else {
        const Ptr<Vector4> entry = object->navigation_state.f40 + top_index * 16u;
        if (entry != box) {
            const float height = box->w;
            const float x = box->x;
            const float y = box->y;
            const float width = box->z;
            entry->w = height;
            entry->x = x;
            entry->y = y;
            entry->z = width;
        }
        call_virtual(game, object, 0x13Cu, {object});
        top_index = bits(object->navigation_state.rest_limit);
        boxes = object->navigation_state.f40;
    }
    const Ptr<Vector4> current = boxes + top_index * 16u;
    if (!(0.0f < current->z)) return;
    if (!(0.0f < current->w)) return;
    call_virtual(game, object, 0x144u, {object, current});
}

// a0 = output, a2 = selector, a3 = pointer to the source object: selector > 0 stores the source's virtual slot 0x3C at
// +0x248 of the object 0x089BEE4C looks up; otherwise builds the output from that object's +0x248.
GT_FUNCTION(0x089C0450u, mMovieFace_audio_track, Void, (Game &game, u32 out, u32 source, s32 selector, Ptr<Object_089C0450_3> source_holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    if (selector > 0) {
        mMovieFace_holder_from(game, address_of(local_8), source);
        const Ptr<Object_089C0450_object> object = local_8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C0450_node> node = source_holder->track_node;
        if (node == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C0450_vtable> vtable = node->f0;
        const u32 value = call_pointer(game, vtable->track_method, {node}).v0;
        object->f248 = value;
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    mMovieFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089C0450_object_v2> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = object->f248;
    GT_LOCAL(u32, text, 4u);
    adhoc_new_integer_object(game, address_of(text), value);
    if (out != address_of(text)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &text);
    gt_core_holder_destroy(game, &local_0);
}

// Constructor: base 0x089B0EAC(self), vtable 0x08CCD190, +0x180 = -1, +0x184 = 2, member at +0x188 initialized by 0x08AFB4B4,
// +0x25C = 0; then rounds the two floats at 0x08CDE760/0x08CDE764 to whole numbers and stores them at +0xC/+8 of the object
// pointed to by 0x08CF68E8. v0 ends as 0x08CF0000.
GT_FUNCTION(0x089C4590u, mRenderContextPSP_construct, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089771F4> a1)) {
    GT_FRAME(0x10u);
    mRenderContext_construct(game, pointer_cast<Object_089A8CA8>(self), a1);
    self->method_table = pointer_cast<Object_08988F44_answer>(methods_of_mRenderContextPSP);
    self->colour_state.f8 = 0xFFFFFFFFu;
    self->colour_state.fC = 2u;
    Class_08CD77F0_construct(game, self + 0x188u);
    put(game, self + 0x25Cu, 0u);
    const float first_whole = static_cast<float>(gt::trunc_word(g_default_height));
    const float second_whole = static_cast<float>(gt::trunc_word(g_default_width));
    const Ptr<Object_089C4590_target> target = g_game_global;
    target->fC = first_whole;
    target->f8 = second_whole;
}

} // namespace gt::game
