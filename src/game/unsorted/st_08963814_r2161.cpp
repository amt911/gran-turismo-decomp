// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
GT_FUNCTION(0x0898564Cu, MTextSetting_load_clut, Word, (Game &game, Ptr<Object_0898564C> self, u32 stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    put(game, data, &g_empty_string_table);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(text));
    put(game, text_object, methods_08CCD978);
    call_virtual(game, stream, 8u, {stream, text_object});
    const u32 payload = word(game, data);
    put(game, text_object, methods_08CCD990);
    const u32 owner = payload - 0xCu;
    if (owner != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, payload - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, owner);
        }
    }
    const u32 flag = text;
    const float value = flag == 0u ? 1.0f : 0.0f;
    self->clut_value = value;
    return flag;
}

// Sets the object (a1) up from the settings (a0), the source (a2, width/height at +0x18/+0x1C) and an extra argument (a3):
// computes the rectangle in the frame, calls the virtual +0x110, copies flags, positions and the source pointer, then
// runs 0x089A932C, 0x089A8C24 and the virtual +0x114. Returns the last callee's v0.
GT_FUNCTION(0x089E02C4u, draw_image, Void, (Game &game, Ptr<Object_089BE884> settings, Ptr<Object_08809BB0_1> object, Ptr<Object_089E02C4_2> source, u32 extra)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Vector4, local_0, 0u);
    GT_LOCAL(Vector4, local_10, 0x10u);
    const float width = source->width;
    const float height = source->height;
    const float first = func_089A8B68(game, object);
    const float second = func_089A8B80(game, object);
    const float left = width * settings->f1E8[0u].f0;
    const float bottom = height * settings->f1E8[2u].f4;
    const float right = width * settings->f1E8[2u].f0;
    const float top = height * settings->f1E8[0u].f4;
    local_10.x = left;
    local_10.w = bottom;
    local_0.w = second;
    local_0.z = first;
    local_10.y = top;
    local_10.z = right;
    bits(local_0.x) = 0u;
    bits(local_0.y) = 0u;
    call_virtual(game, object, 0x110u, {object, extra});
    object->drawn = 1u;
    const u32 flags = settings->flags;
    object->f150 = bit_field(flags, 7u, 1u);
    object->f151 = bit_field(flags, 8u, 1u);
    object->f152 = bit_field(flags, 9u, 1u);
    Vector4_assign(game, object + 0x160u, settings + 0x1C0u);
    object->tex_blur_x = settings->tex_blur_x;
    object->delegate = source;
    object->tex_blur_y = settings->tex_blur_y;
    draw_rectangles_in_columns(game, object, &local_0, &local_10);
    clear_state_fields(game, object);
    call_virtual(game, object, 0x114u, {object});
}

} // namespace gt::game
