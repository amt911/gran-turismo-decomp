// Structured rewrites of functions from 0889CA80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889CA80 {

using namespace gt::game::structured;

namespace {

// Writes a {object, control} pair of the shared pointer `out` at frame + at, retains the control block, and returns the
// object address. Shared by the sub-task registrations of 0x0889CA80.
static u32 hold_pointer_525(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 out, u32 at) {
    const u32 object = word(rt, out);
    const u32 control = word(rt, out + 4u);
    put(rt, frame.at(at), object);
    put(rt, frame.at(at + 4u), control);
    retain_block(rt, ctx, control);
    return object;
}

} // namespace

} // namespace st_0889CA80
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0889CA80;

// Locks the heap, clears word +0x30 of the object held at self, and unlocks the heap in a tail call.
GT_FUNCTION(0x0889D910u, clear_entries_locked, Word, (Game &game, Ptr<Object_0889D910> self)) {
    const Ptr<Object_0889D910_object> object = self->f0;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        object->f30 = 0u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// When a0 holds a helper pointer at +4, calls its first virtual (helper, value at +0) and clears both fields.
GT_FUNCTION(0x0889D940u, release_through_helper, Void, (Game &game, Ptr<Object_0889D940> self)) {
    GT_FRAME(0x10u);
    const u32 helper = self->helper;
    if (helper == 0u) return;
    call_virtual(game, helper, 0u, {helper, self->f0});
    self->f0 = 0u;
    self->helper = 0u;
}

// Configures the view at self + 0x30 (mode, byte flag, c), then tail-calls 0x0891570C(view, *a, object).
GT_FUNCTION(0x0889DC3Cu, Class_08CC2420_configure_view_and_forward, Word, (Game &game, Ptr<Object_0889DB2C> self, Ptr<Object_0889DC3C_1> a, u32 object, u32 flag_word, u32 b_word, u32 mode, u32 c)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 b = b_word & 0xFFu;
    const Ptr<Object_0891126C> view = address_of(self->view);
    {
        GT_FRAME(0x20u);
        bool keep = false;
        if (flag != 0u && call_virtual(game, self, 0x20u, {self}).v0 != 0u)
            keep = call_virtual(game, object, 0x30u, {object}).v0 == 0u;
        if (!keep) mode = 3u;
        func_08911284(game, view, mode);
        func_0891126C(game, view, b);
        func_08911278(game, view, c);
    }
    return func_0891570C(game, view, a->f0, object);
}

// Forwards to 0x0889DC3C on the member at self + 4, with the byte arguments masked.
GT_FUNCTION(0x0889DDA4u, func_0889DDA4, Word, (Game &game, Ptr<Object_0889DD7C> self, Ptr<Object_0889DC3C_1> first, u32 object, u32 first_byte, u32 second_byte, u32 mode, u32 last)) {
    return Class_08CC2420_configure_view_and_forward(game, address_of(self->f4), first, object, first_byte & 0xFFu, second_byte & 0xFFu, mode, last);
}

// Forwards to 0x0889E01C on the member at self + 4, with the fifth argument cut to a byte.
GT_FUNCTION(0x0889E24Cu, func_0889E24C, Void, (Game &game, Ptr<Object_0889DD7C> self, Ptr<Object_08881E10_1> second, u32 first_word, u32 second_word, u32 flag_word)) {
    Class_08CC2420_apply_visibility_texture_colour(game, address_of(self->f4), second, first_word, second_word, flag_word & 0xFFu);
}

// index, flag, value, buffer, size: picks the format string for `index` (0-10, else null), with 0x72 / 0x66 as the
// extra argument for indices 8 and 9, and tail-calls 0x08B3767C(buffer, size, text, value, extra).
GT_FUNCTION(0x088A0DD4u, format_value_by_index, Void, (Game &game, u32 index, u32 flag, u32 value, u32 buffer, u32 size)) {
    static constexpr u32 kStrings[11] = {text_08CA08DC, text_08CA08E8, text_08CA08F8, text_08CA0908, text_08CA091C, text_08CA092C,
                                         text_08CA0938, text_08CA0948, text_08CA0958, text_08CA096C, text_08CA08CC};
    u32 text = 0u;
    u32 extra = size;
    if (index < 11u) {
        text = kStrings[index];
        if (index == 8u || index == 9u) extra = flag != 0u ? 0x72u : 0x66u;
    }
    gt_libc_snprintf(game, buffer, size, text, value, extra);
}

} // namespace gt::game
