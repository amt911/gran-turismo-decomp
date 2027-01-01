// Structured rewrites of functions from 08AF4CEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (phase, priority): answers 0xFFFF, or tail-calls 0x08B28DC4 for phase 0 / 0x08B28DCC for phase 1 with 0x08D470C4 when priority is 0xFFFF.
GT_FUNCTION(0x08AF4F34u, manage_static_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return LightMutex_create(game, &g_static_mutex);
        return 0xFFFFu;
    }
    if (phase == 0u && priority == 0xFFFFu) return LightMutex_delete_mutex(game, &g_static_mutex);
    return 0xFFFFu;
}

// (object, flag): runs the sub-object slots 0x14 (flag byte at +0x426 set, flag zero) or sets up the sub-objects and runs the slots
// 0x18/0x3C and 0x08AF5040 (byte clear, flag non-zero), stores the flag at +0x427 and unlocks the mutex after the frame is closed.
GT_FUNCTION(0x08AF5164u, set_flag_and_run_subobjects, Word, (Game &game, Ptr<Object_08AF5164> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08AFA5C0> first_sub = address_of(self->first_sub);
        const Ptr<Object_08AFA5C0> second_sub = address_of(self->second_sub);
        const u32 third_sub = self + 0xD4u;
        if (self->f426 != 0u) {
            if (flag == 0u) {
                call_virtual(game, first_sub, 0x14u, {first_sub});
                call_virtual(game, second_sub, 0x14u, {second_sub});
            }
        } else if (flag != 0u) {
            create_textured_picture(game, first_sub, 0x1E0u, 0x110u, 3u, 0u, 0u);
            create_textured_picture(game, second_sub, 0x1E0u, 0x110u, 3u, 0u, 0u);
            call_virtual(game, first_sub, 0x18u, {first_sub});
            call_virtual(game, self, 0x3Cu, {self, 0u, 0u});
            subdivide_textured_rectangle(game, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f);
            call_virtual(game, second_sub, 0x18u, {second_sub});
            call_virtual(game, third_sub, 0x3Cu, {third_sub, 0u, 0u});
            subdivide_textured_rectangle(game, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f);
        }
        gt_libc_page_heap_heap_lock(game, &g_static_mutex);
        self->f427 = flag;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_static_mutex));
}

// (self, key): looks up key (a1) in the table at word(self + 0xA0) with count u16_at(self + 0x9A) through 0x08C3FE50;
// answers the found entry's +4 word, or -1 when the lookup returns null.
GT_FUNCTION(0x08AF5668u, find_keyed_entry_value, Word, (Game &game, Ptr<Object_088A7C20> self, u32 key, u32, u32 search_argument)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C3FE50_result> node = find_keyed_entry_2(game, self->lookup_table, self->entry_count, key, search_argument);
    u32 result = 0xFFFFFFFFu;
    if (node != 0u) result = node->f4;
    return result;
}

// (self, arg): creates two resources through 0x08B52814 when self +0x10 / +0x1C are unset and their +0xC / +0x18 are set, stores
// the results; then tail-calls 0x08B537B4 with word(word(self + 0x2C) + 0x30) and leaves word(self + 0x2C) in v0.
GT_FUNCTION(0x08AF89B4u, create_vertex_index_buffers, Void, (Game &game, Ptr<Object_08AF89B4> self, Ptr<Object_08AF89B4_1> arg)) {
    {
        GT_FRAME(0x10u);
        if (self->f10 == 0u) {
            const u32 part = self->first_part;
            if (part != 0u) {
                const u32 count = self->f8;
                const u32 flag = arg->f19;
                const u32 result = func_08B52814(game, 0x8892u, count * flag, part);
                self->f10 = result;
            }
        }
        if (self->f1C == 0u) {
            const u32 part = self->second_part;
            if (part != 0u) {
                const u32 scale = (self->flags & 0x40u) != 0u ? 4u : 2u;
                const u32 result = func_08B52814(game, 0x8893u, self->index_count * scale, part);
                self->f1C = result;
            }
        }
        frame.close();
        func_08B537B4(game);
    }
}

// (self, value): calls 0x08C42424(word(self + 0x34), word(self + 0x34) + u16_at(self + 0x12)*8, frame + 0x10) after storing value
// at frame + 0x10.
GT_FUNCTION(0x08AF9DF0u, find_string_range, DoubleWord, (Game &game, Ptr<Object_088853F0_1> self, u32 value, u32, u32 flag)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08C42398> base = self->name_entries;
    put(game, frame.at(0x10u), value);
    return find_string_equal_range(game, base, address_of(base->string_entries[self->string_index]), frame.at(0x10u), flag);
}

// (self): calls 0x08AFAC58(self), then tail-calls 0x08B52910(self + 0x2C) after the frame is closed.
GT_FUNCTION(0x08AFACA4u, Class_08CD7738_reset_and_free_picture, Word, (Game &game, Ptr<Object_08AFA3F0> self)) {
    {
        GT_FRAME(0x10u);
        reset_size(game, pointer_cast<Object_08AFAC58>(self));
        const Ptr<Object_08B5284C> field = address_of(self->picture);
        frame.close();
        return render::free_picture(game, pointer_cast<Object_08B52910>(field));
    }
}

} // namespace gt::game
