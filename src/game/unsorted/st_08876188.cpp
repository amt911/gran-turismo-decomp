// Structured rewrites of functions from 08876188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08876188 {

using namespace gt::game::structured;

} // namespace st_08876188
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08876188;

// Destructor of the object at self (a0): first calls 0x08882854(word(self+0xC), word(self+8)), then, when the object
// at self+0x10 is set, calls its vtable slot 0 with (object, word(self+0xC)); clears self+0xC and self+0x10 and stores
// the base vtable 0x08CBF428 at self. Leaves v0 = 0x08CBF428.
GT_FUNCTION(0x08882DC0u, Class_08CC1460_destroy, Word, (Game &game, Ptr<Object_08881A4C> self)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
    const Ptr<Object_088737EC> first = self->first_table;
    const Ptr<Object_0886AF24> second = self->f8;
    self->method_table = methods_08CC1460;
    release_block_and_handle(game, first, second);
    const Ptr<Object_08882928_helper> object = self->helper;
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, self->first_table});
        self->first_table = 0u;
        self->helper = 0u;
    }
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// Builds a 0x13 record in the frame with a 64-bit tick count (low, high) and the millisecond duration (milliseconds /
// 1000.0f), passes it to 0x088D9C70(self+4, low, high, milliseconds, extra), converts the ticks to seconds through
// 0x08B6EF68 (halving first when 0x08B6EE4C says they are not positive) and posts it to 0x088936A4(word(self+0x18)).
GT_FUNCTION(0x0888B980u, Class_08CC1B78_post_message_nineteen, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 low, u32 high, s32 milliseconds, u32 extra)) {
    GT_FRAME(0xB0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {31u, 0xACu}});
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const Ptr<Object_08865F04_2> source = self->entry_list;
    put(game, frame.at(0x10u), extra);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(8u), low);
    put(game, frame.at(0u), 0x13u);
    put_float(game, frame.at(0x14u), length);
    const u64 count = get_time_milliseconds(game, source);
    float ticks;
    if (static_cast<s32>(compare_signed_int64(game, static_cast<u32>(count), static_cast<u32>(count >> 32), 0u, 0u)) > 0) {
        ticks = convert_int64_to_float(game, static_cast<u32>(count), static_cast<u32>(count >> 32));
    } else {
        // Unsigned 64-bit to float: convert half (keeping the low bit for rounding) and double it.
        const u32 shifted = static_cast<u32>(count) >> 1 | static_cast<u32>(count >> 32) << 31;
        const u32 half_high = static_cast<u32>(count >> 32) >> 1;
        const u32 low_bit = static_cast<u32>(count) & 1u;
        const float half = convert_int64_to_float(game, low_bit | shifted, half_high);
        ticks = half + half;
    }
    const float seconds = ticks / 1000.0f;
    const Ptr<Object_08865F04_4> sink = self->callback_target;
    put_float(game, frame.at(0x18u), seconds);
    return invoke_object_callback(game, pointer_cast<Object_088936A4>(sink), frame.at(0u));
}

// Per-frame pass over the list self[0x58][0x10] (a0 = self, flag_word = flag byte): virtual 0xA8 of self[0xB04] fills four 0x10-byte entries;
// when some entry's first float is above 0, links a stack record into self[0xB88][0x68] and draws each element whose entry is lit.
GT_FUNCTION(0x0889B810u, draw_lit_list_elements, Void, (Game &game, Ptr<Object_0889B810> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0xA0u);
    const Ptr<Object_0889B810_holder> holder = self->holder;
    put(game, frame.at(0x50u), flag);
    if (holder == 0u) return;
    const Ptr<Object_0889B810_list> list = holder->list;
    if (list == 0u) return;
    const Ptr<Object_088853F0_1> objects = self->fB88;
    if (objects == 0u) return;
    const u32 entries = frame.at(0xCu);
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_0889B810_entry> entry = entries + index * 0x10u;
        entry->f0 = 0u;
        entry->f4 = 1.0f;
        entry->f8 = 0u;
        entry->fC = 0u;
    }
    u32 lit = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 object = self->fB04;
        call_virtual(game, object, 0xA8u, {object, entries + index * 0x10u, index});
        if (0.0f < float_at(game, entries + index * 0x10u)) lit = 1u;
    }
    if (lit == 0u) return;
    const Ptr<Object_08AF7FF8_1> owner = self->fB88->track;
    const u32 record = frame.at(0u);
    put(game, record, methods_08CC2260);
    put(game, record + 4u, owner);
    put(game, record + 8u, 0u);
    owner->bytecode = record;
    s32 count = list->count;
    // The flag is read back from the frame: the calls above can write over it.
    const Ptr<Object_0889B810> flag_slot = count > 0 ? Ptr<Object_0889B810>(self + word(game, frame.at(0x50u)) * 4u) : self;
    u32 offset = 0u;
    for (s32 index = 0; index < count; ++index, offset += 0x18u) {
        const Ptr<Vector3> entry = entries + (static_cast<u32>(index) & 3u) * 0x10u;
        const float height = entry->x;
        if (height <= 0.0f) continue;
        const Ptr<Object_0889B810_element> element = list->elements + offset;
        render::push_matrix(game);
        render::translate(game, element->position_x, element->position_y, element->position_z);
        const float raw = compute_arccosine_checked(game, element->cosine);
        const float angle = psp_mul(raw, 180.0f) / float_of(0x40490FDBu) - 90.0f;
        const float other = compute_arctangent2_checked(game, element->fC, element->f14);
        render::rotate_y(game, psp_mul(other, 180.0f) / float_of(0x40490FDBu));
        float scale;
        if (word(game, frame.at(0x50u)) == 0u) {
            render::rotate_x(game, angle);
            render::rotate_z(game, entry->z);
            scale = g_lit_list_scale_a;
        } else {
            scale = g_lit_list_scale_b;
        }
        const float size = psp_mul(scale, entry->y);
        render::scale(game, size, size, size);
        put_float(game, record + 8u, height);
        owner->height = height;
        render::disable(game, 0x6Du);
        run_one_or_all_track_entries(game, self->fB88, flag_slot->fB8C, 0u, 0u);
        render::enable(game, 0x6Du);
        render::pop_matrix(game);
        count = list->count;
    }
    owner->bytecode = 0u;
    put(game, record, methods_08CC2260);
    func_08AF86DC(game, record);
}

} // namespace gt::game

