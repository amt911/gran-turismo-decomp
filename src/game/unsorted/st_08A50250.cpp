// Structured rewrites of functions from 08A50250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets a0's +0x10 to its +8 and, with a key a1, walks the list at a0 + 0x14 (sentinel a0 + 0x18, payload at node + 0x10):
// the first payload whose first word 0x08B35FD8 compares equal to the key is stored at +0x10. Answers 1.
GT_FUNCTION(0x08A506B8u, select_entry_by_name, Void, (Game &game, Ptr<Object_08A50288> self, Ptr<u8> key)) {
    GT_FRAME(0x20u);
    self->current_font = self->default_font;
    if (key != 0u && self->f28 != 0u) {
        const u32 sentinel = self + 0x18u;
        Ptr<Object_08A506B8_node> node = self->node;
        while (node != sentinel) {
            const Ptr<Object_08A4F73C> item = node->item;
            const u32 match = gt_libc_strcmp(game, item->name, key);
            if (match == 0u) {
                self->current_font = item;
                break;
            }
            node = func_08B5F16C(game, node);
        }
    }
}

// Shuts down the global object at word(0x08CF68E8): releases its +0x6C, closes ids 0x8002 and 2, then tail-calls 0x08B58874(0x6D).
GT_FUNCTION(0x08A50CB0u, end_drawing, Void, (Game &game)) {
    const Ptr<Object_08A50CB0_global> global = g_game_global;
    GT_FRAME(0x10u);
    const u32 resource = global->f6C;
    if (resource != 0u) render::pop_matrix(game);
    render::disable(game, 0x8002u);
    render::disable(game, 2u);
    frame.close();
    render::enable(game, 0x6Du);
}

// Answers 0xFFFF, or with priority a1 0xFFFF tail-calls 0x08B28DCC (phase a0 = 1) or 0x08B28DC4 (phase 0) on 0x08CF6D34.
GT_FUNCTION(0x08A50F70u, create_or_delete_mutex, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return LightMutex_create(game, &g_font_lock);
        return 0xFFFFu;
    }
    if (phase != 0u) return 0xFFFFu;
    if (priority == 0xFFFFu) return LightMutex_delete_mutex(game, &g_font_lock);
    return 0xFFFFu;
}

// Loads a sprite strip (a0 = object, a1 = file name): opens the file through the import helpers (platform::font_find_optimum_font/platform::font_get_font_info/
// platform::font_open_user_file/platform::font_open/platform::font_set_alt_character_code) under the heap lock 0x08CF6D34, reads the descriptor, derives the byte geometry
// (width, height, bounds at +8..+0xB and the box at +0x14), allocates the strip (+0xC), its row table (+0x10) and flags
// (+0x28) and starts the worker (0x08B2E7DC) stored at +0x2C. v0 is the last call's (the failed allocation's or the
// start call's).
GT_FUNCTION(0x08A511E0u, open_font_and_start_worker, Void, (Game &game, Ptr<Object_08A50EC0> self, u32 source)) {
    constexpr u32 kLock = &g_font_lock;
    constexpr u32 kName = text_08CAF38C;
    constexpr u32 kWorkerEntry = 0x08A5176Cu;
    GT_FRAME(0x1F0u);
    GT_LOCAL(u32, status, 0u);
    const u32 descriptor = frame.at(0x14u);

    gt_libc_memset(game, descriptor, 0u, 0xA8u);
    gt_libc_page_heap_heap_lock(game, kLock);
    if (g_language_setting->language_index == 0xBu) {
        const u32 made = platform::font_open_user_file(game, source, kName, 0u, address_of(status));
        self->made_font = made;
        if (status != 0u) self->made_font = 0u;
    }
    if (self->made_font == 0u) {
        put16(game, frame.at(0x2Eu), 1u);
        put16(game, frame.at(0x28u), 0u);
        put16(game, frame.at(0x2Au), 0u);
        const u32 found = platform::font_find_optimum_font(game, source, descriptor, address_of(status));
        if (status != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
        const u32 opened = platform::font_open(game, source, found, 0u, address_of(status));
        self->made_font = opened;
        if (status != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
    }
    put16(game, frame.at(0x2Eu), 3u);
    put16(game, frame.at(0x28u), 0u);
    put16(game, frame.at(0x2Au), 0u);
    const u32 found = platform::font_find_optimum_font(game, source, descriptor, address_of(status));
    if (status != 0u) {
        gt_libc_page_heap_heap_unlock(game, kLock);
        return;
    }
    const u32 opened = platform::font_open(game, source, found, 0u, address_of(status));
    self->opened_font = opened;
    if (status != 0u) {
        gt_libc_page_heap_heap_unlock(game, kLock);
        return;
    }
    u32 handle = self->made_font;
    if (handle == 0u) handle = opened;
    if (handle != 0u) {
        const u32 read = platform::font_get_font_info(game, handle, frame.at(0xBCu));
        status = read;
        if (read != 0u) {
            gt_libc_page_heap_heap_unlock(game, kLock);
            return;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock);
    const u32 configured = platform::font_set_alt_character_code(game, source, 5u);
    status = configured;
    if (configured != 0u) return;

    const float left = float_at(game, frame.at(0xECu));
    const float top = -float_at(game, frame.at(0xF0u));
    const u32 height = u16_at(game, frame.at(0x10Eu));
    const u32 width = u16_at(game, frame.at(0x10Cu));
    const u32 left_word = static_cast<u32>(trunc_word(left));
    const u32 top_word = static_cast<u32>(trunc_word(top));
    const u32 right = left_word + 1u;
    const u32 below = top_word + 1u;
    self->height = height;
    self->width = width;
    self->right = right;
    self->below = below;
    self->inner_height = height - below;
    const u32 width_byte = self->width;
    self->f14 = 0u;
    self->width_byte = width_byte;
    const u32 height_byte = self->height;
    self->f18 = word(game, frame.at(0xDCu));
    self->f17 = height_byte;
    self->f1A = 0u;

    u32 stride = self->width;
    if ((stride & 3u) != 0u) {
        do {
            stride = (stride + 1u) & 0xFFu;
        } while ((stride & 3u) != 0u);
        self->width = stride;
    }
    const u32 rows = self->height;
    const u32 lines = self->line_count;
    const u32 row_bytes = ((stride >> 1) * rows + 0xFu) & 0xFFF0u;
    self->row_bytes = row_bytes;
    const u32 strip = static_cast<u32>(gt_libc_memalign(game, 0x10u, row_bytes * lines));
    self->strip = strip;
    if (strip == 0u) return;

    const Ptr<u8> table = static_cast<u32>(gt_libc_memalign(game, 0x10u, self->line_count * 2u));
    self->table = table;
    if (table == 0u) return;
    gt_libc_memset(game, table, 0u, self->line_count * 2u);

    const u32 count = self->line_count;
    self->f20 = 0u;
    self->last_index = count - 1u;
    const Ptr<u8> flags = static_cast<u32>(gt_libc_memalign(game, 0x10u, count));
    self->flags = flags;
    if (flags == 0u) return;
    gt_libc_memset(game, flags, 1u, self->line_count);

    put(game, frame.at(0x08u), 0x4000u);
    put(game, frame.at(0x0Cu), kWorkerEntry);
    put(game, frame.at(0x10u), self);
    put(game, frame.at(0x04u), 0u);
    const u32 priority_class = get_ranged_priority(game, 1u, 0u);
    const u32 priority = func_08B2E134(game, priority_class);
    const Ptr<Object_08B1BA0C> worker = create_thread_record(game, frame.at(0x0Cu), frame.at(0x04u), priority);
    self->worker = worker;
    func_08B2E214(game, address_of(worker->thread));
}

// Pumps the strip's ring (a0): under the heap lock it walks from word(a0 + 0x24) down to the next entry, and for each
// pending entry calls platform::font_get_char_info on the handle then platform::font_get_char_glyph_image_clip on the row descriptor, marking it done and stepping the
// cursor back; after the walk it unlocks, calls 0x08B28C44(a0 + 0x30) and repeats until byte +0x5C is set. Answers that byte.
GT_FUNCTION(0x08A5159Cu, run_glyph_render_loop, Word, (Game &game, Ptr<Object_08A5159C> self)) {
    constexpr u32 kLock = &g_font_lock;
    Frame frame(game, 0x80u);
    put8(game, self + 0x5Cu, 0u);
    u32 done = 0u;
    do {
        gt_libc_page_heap_heap_lock(game, kLock);
        const u32 start = self->f24;
        const u32 count = self->count;
        u32 stop = start + 1u;
        if (stop >= count) stop -= count;
        u32 current = start;
        for (;;) {
            const u32 flags = self->flags[current];
            if (((flags ^ 1u) & 1u) != 0u) {
                const u32 entry = self->entries[current];
                if (entry != 0u) {
                    u32 object = self->f0;
                    if (((flags >> 1) & 3u) == 3u) {
                        const u32 other = self->f4;
                        if (other != 0u) object = other;
                    }
                    if (object != 0u) {
                        platform::font_get_char_info(game, object, entry, frame.at(0x18u));
                        const u32 record = self->record_base + current * self->record_size;
                        const u32 middle = self->middle;
                        const u32 first = self->f8;
                        const u32 last = self->last;
                        const u32 shifted = word(game, frame.at(0x20u)) << 6;
                        const u32 adjustment = (middle - word(game, frame.at(0x24u)) - last) << 6;
                        put16(game, frame.at(0x10u), first >> 1);
                        put(game, frame.at(0x14u), record);
                        put16(game, frame.at(0xCu), first & 0xFFu);
                        put16(game, frame.at(0xEu), middle & 0xFFu);
                        put(game, frame.at(4u), shifted);
                        put(game, frame.at(8u), adjustment);
                        put(game, frame.at(0u), 0u);
                        put16(game, frame.at(0x12u), 0u);
                        platform::font_get_char_glyph_image_clip(game, object, self->entries[current], frame.at(0u), 0, 0, first, middle);
                    }
                    const Ptr<u8> mark = address_of(self->flags[current]);
                    *mark |= 1u;
                    if (self->f24 != 0u) self->f24 = current - 1u;
                    else self->f24 = self->count - 1u;
                }
            }
            if (stop == current) break;
            current = current != 0u ? current - 1u : u32(self->count) - 1u;
        }
        gt_libc_page_heap_heap_unlock(game, kLock);
        wait_for_signal_locked(game, address_of(self->lock));
        done = u8_at(game, self + 0x5Cu);
    } while (done == 0u);
    return done;
}

// Rounds offset (a1) up to the alignment the object (a0) reports through its virtual +0x124.
GT_FUNCTION(0x08A527E8u, round_up_to_alignment, Word, (Game &game, u32 self, u32 offset)) {
    GT_FRAME(0x10u);
    const u32 align = call_virtual(game, self, 0x124u, {self}).v0;
    const u32 mask = align - 1u;
    return (offset + mask) & ~mask;
}

// Compares the 4 bytes at a0 + 0x38 with the text a2 through 0x08C1D1AC(a0 + 0x38, a2): answers 1 when the 4 bytes at
// a0 + 0x3C differ from its result.
GT_FUNCTION(0x08A5356Cu, stStructure_has_member, Word, (Game &game, Ptr<stStructure> self, u32, u32 other)) {
    GT_FRAME(0x10u);
    const u32 result = find_structure_member_node(game, address_of(self->member_tree), other);
    return (self + 0x3Cu) ^ result ? 1u : 0u;
}

// Sets up the object (a0): formats a text into frame +4 (0x08B85EB8), passes it to the object's virtual +0x108, drops the
// text, stores a new weak handle at +0x38, installs three handlers and copies the pairs at 0x08C8E9C0 / 0x08C8E9B8 into
// 0x08C1DCAC(object, 0x08CAF5B4, ...). v0 is the last call's.
GT_FUNCTION(0x08A53D4Cu, stStructure_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = object->method_table->registration_method;
    String_from_text(game, text, text_08CAF5A0, frame.at(1u));
    call_pointer(game, virtual_call, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != kEmptyString) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = stType_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A54FA4u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A53C58u);
    register_native_method(game, object, text_08CAF5AC, 0x08A53814u);
    put(game, frame.at(0x10u), method_08C8E9C0[0u]);
    put(game, frame.at(0x14u), g_08C8E9C4);
    local_8[0] = method_08C8E9B8[0u];
    local_8[1] = g_08C8E9BC;
    return register_structure_member_pair(game, object, text_08CAF5B4, frame.at(0x10u), address_of(local_8[0]));
}

// Builds and installs an entry for every node of the list at a0 + 0x44 (sentinel a0 + 0x3C): the object at node + 0x14
// gives the key word(object + 0x10) + word(a1 + 0x1C), or + word(word(a1 + 0x18) + 0xC) when that is zero; 0x08A57B54
// builds the entry on the frame, 0x08A56974 takes it and 0x08A5B9EC destroys it. After the walk v0 is the sentinel
// the last 0x08B5F16C answered (the end pointer); an empty list returns with v0 untouched.
GT_FUNCTION(0x08A54718u, stStructure_process_member_records, Void, (Game &game, Ptr<stStructure> self, Ptr<Object_08A54718_1> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08B5F174> end = self + 0x3Cu;
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->member_tree.member_list.f8);
    if (node == end) return;
    do {
        const Ptr<Object_08A5D460> object = node->entry.key;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A54104_height> base = word(game, object + 0x10u);
        u32 key;
        if (holder->f1C != 0u) {
            key = holder->f1C + base;
        } else {
            const Ptr<Object_08A54718_table> table = holder->table;
            if (table == 0u) gt_core_null_object_check(game);
            key = table->key_offset + base;
        }
        const Ptr<Object_08A5D460> entry_object = node->entry.key;
        if (entry_object == 0u) gt_core_null_object_check(game);
        construct_st_record(game, address_of(local_0), entry_object + 0xCu, address_of(holder->table), key);
        const Ptr<Object_08A56974> built = local_0;
        if (built == 0u) gt_core_null_object_check(game);
        call_held_object_virtual_with_self(game, built);
        gt_core_holder_destroy(game, &local_0);
        node = func_08B5F16C(game, node);
    } while (node != end);
}

} // namespace gt::game
