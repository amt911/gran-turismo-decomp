// Structured rewrites of functions from 089AC200 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AC200 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the string whose characters are at `text` (header 0xC bytes before them), unless it is the shared
// empty one; `scratch` is a stack byte for the deallocation.
static void release_string_347(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_089AC200
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AC200;

// Under the heap lock: if byte +0x6C of `self` is set, calls its virtual +0x108 with a frame record and then 0x089AC0A0;
// then runs 0x089A73B8 on the member at +0x68 when there is one.
GT_FUNCTION(0x089AC200u, draw_and_relink_held_object, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, data_state_lock);
    if (u8_at(game, self + 0x6Cu) != 0u) {
        const u32 record = frame.at(0u);
        const Ptr<Object_08988F44_answer> table = self->method_table;
        const u32 method = table->callback;
        put_float(game, record + 0xCu, 1.0f);
        put(game, record, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
        low_word_before(game, table);
        call_address(game, method, {self, record});
        const float third = g_default_width;
        const float fourth = g_default_height;
        draw_textured_quad(game, self, 0.0f, 0.0f, third, fourth);
    }
    const Ptr<mRootTransition> member = bits(self->navigation_state.f50);
    if (member != 0u) relink_held_object_to_owner(game, member, self);
    gt_libc_page_heap_heap_unlock(game, data_state_lock);
}

// Under the heap lock: stores the low byte of `flag` at +0xFC of `self` (clearing +0xFD when it turns on), then builds a
// temporary string with 0x089ACBB4, hands it to 0x089AF334 and releases it.
GT_FUNCTION(0x089AF5E8u, mRenderContext_set_cursor_visible, Word, (Game &game, Ptr<Object_08809BB0_1> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 name = frame.at(4u);
    gt_libc_page_heap_heap_lock(game, data_state_lock);
    if (flag != 0u) {
        const u32 previous = self->cursor_visible;
        if (previous == 0u) self->fFD = 0u;
    }
    self->cursor_visible = flag;
    mRenderContext_get_cursor(game, name, self);
    mRenderContext_set_cursor(game, self, name);
    release_string_347(game.rt, game.ctx, word(game, name), frame.at(0u));
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, data_state_lock));
}

// Under the heap lock, replaces the object in the weak slot at +0x44 of `self` by `incoming`: tells 0x08968E00 about the old
// one (0) and the new one (1), and moves the weak reference.
GT_FUNCTION(0x089B05F8u, replace_flagged_weak_object, Void, (Game &game, Ptr<Object_08809BB0_1> value, Ptr<Object_08808D54> replacement)) {
    {
        const Ptr<Object_08809BB0_1> self = value;
        const Ptr<Object_08808D54> incoming = replacement;
        const Ptr<Object_089B05F8_slot> slot = self + 0x44u;
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_state_lock);
        const Ptr<Object_08808D54> record = slot->f0;
        if (record != 0u) {
            const u32 state = record->f4;
            if (state != 0u) {
                const Ptr<Object_08808D54> current = slot->f0;
                if (current != 0u) {
                    const u32 current_state = current->f4;
                    set_flag_bit_two_on_chain(game, current_state != 0u ? current : nullptr, 0u);
                }
            }
        }
        if (incoming != 0u) {
            set_flag_bit_two_on_chain(game, incoming, 1u);
            gt_core_object_retain_weak(game, incoming);
        }
        const Ptr<Object_08808D54> held = slot->f0;
        if (held != 0u) gt_core_object_release_weak(game, held);
        slot->f0 = incoming;
    }
    gt_libc_page_heap_heap_unlock(game, data_state_lock);
}

} // namespace gt::game

