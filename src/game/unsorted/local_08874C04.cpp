// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void retain(Game &game, u32 control) {
    if (control == 0u) return;
    put(game, control + 4u, word(game, control + 4u) + 1u);
}

void release(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 count = word(game, control + 4u);
    put(game, control + 4u, count - 1u);
    if (count != 1u) return;
    call_virtual(game, control, 0x08u, {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak == 1u) call_virtual(game, control, 0x0Cu, {control});
}

} // namespace

// ---- 0x08874C04 ----
GT_FUNCTION(0x08874C04u, set_source_from_spec_2, Word, (Game &game, Ptr<Object_08874C04> self, Ptr<Object_0886AF24> loader, Ptr<u8> path)) {
    constexpr u32 kEmptyText = data_shared_empty_cell;
    GT_FRAME(0x240u);
    GT_LOCAL(u32[2], holder, 0u);
    const u32 prefix = frame.at(8u);
    const u32 suffix = frame.at(0x28u);
    const u32 body = frame.at(0x48u);
    const u32 first_name = frame.at(0x108u);
    const u32 second_name = frame.at(0x188u);
    const Ptr<Object_08B99268> member = address_of(self->member);

    if ((u16_at(game, member->entry + 0x26u) & 1u) != 0u) {
        const Ptr<Object_08B973D0> object = static_cast<u32>(operator_new(game, 0x68u));
        object->method_table = pointer_cast<Object_08B973E0_table>(methods_08CBFB30);
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = kEmptyText + 0xCu;
        object->f10 = kEmptyText + 0xCu;
        for (u32 k = 0x14u; k < 0x24u; k += 4u) put(game, object + k, 0u);
        put8(game, object + 0x24u, 0u);
        put8(game, object + 0x25u, 0u);
        const u32 bits = object->flags;
        object->method_table = pointer_cast<Object_08B973E0_table>(methods_08CBFAF0);
        object->flags = bits & ~0x10000u;
        holder[0] = object;
        const Ptr<Object_08B977DC> control = static_cast<u32>(operator_new(game, 0x10u));
        control->method_table = methods_08CBFBB0;
        control->f4 = 1u;
        control->child = object;
        control->f8 = 1u;
        holder[1] = control;
        ignore_variadic_arguments(game, address_of(holder[1]), object, object);

        const Ptr<Object_08874C04_entry> new_object = holder[0];
        const Ptr<Object_08874C04_entry> old_object = member->entry;
        const u32 new_control = holder[1];
        const u32 old_control = member->holder;
        holder[0] = old_object;
        member->entry = new_object;
        member->holder = new_control;
        holder[1] = old_control;
        release(game, old_control);
    }

    put8(game, body, 0u);
    put8(game, suffix, 0u);
    put8(game, prefix, 0u);
    u32 length = 0u;
    u32 start = 0u;
    u32 skip = 0u;
    if (*path != 0u) {
        s32 colon = -1;
        s32 percent = -1;
        u32 c = *path;
        do {
            const s32 signed_c = static_cast<s8>(c);
            if (signed_c == ':') colon = static_cast<s32>(length);
            if (signed_c == '%') percent = static_cast<s32>(length);
            ++length;
            c = path[length];
        } while (c != 0u);
        if (colon >= 0) {
            gt_libc_memcpy(game, prefix, path, static_cast<u32>(colon));
            skip = static_cast<u32>(colon) + 1u;
            put8(game, prefix + static_cast<u32>(colon), 0u);
            start = skip;
        }
        if (percent >= 0) {
            length = length - static_cast<u32>(percent) - 1u;
            gt_libc_memcpy(game, suffix, address_of(path[percent + 1u]), length);
            put8(game, suffix + length, 0u);
            length = static_cast<u32>(percent);
        }
    }
    length -= start;
    gt_libc_memcpy(game, body, address_of(path[skip]), length);
    put8(game, body + length, 0u);

    Ptr<u8> name = path;
    Ptr<u8> extra = 0u;
    if (gt_libc_strcmp(game, prefix, text_08C9F99C) == 0u) {
        gt_libc_sprintf(game, first_name, text_08C9F9A4, body);
        const u32 present = func_0886AF64(game, loader);
        name = first_name;
        if (present != 0u) {
            gt_libc_sprintf(game, second_name, text_08C9F9B8, body);
            extra = second_name;
        }
    }
    const Ptr<Object_08874C04_entry> entry = member->entry;
    entry->flags |= 0x10000u;
    Ptr<Object_08874C04_entry> record = member->entry;
    record->f8 = func_0886B0A4(game, loader);
    record = member->entry;
    record->f4 = func_0886B0C8(game, loader);
    const Ptr<Object_08874C04_entry> file = member->entry;
    if (extra != 0u) {
        put8(game, file + 0x24u, 2u);
        const u32 length_extra = gt_libc_strlen(game, extra);
        assign_chars_2(game, address_of(file->text), extra, length_extra);
        const u32 length_name = gt_libc_strlen(game, name);
        assign_chars_2(game, file + 0x10u, name, length_name);
    } else {
        put8(game, file + 0x24u, 1u);
        const u32 length_name = gt_libc_strlen(game, name);
        assign_chars_2(game, address_of(file->text), name, length_name);
    }
    create_object_from_member_handles(game, member);
    increment_held_first_counter(game, loader);
    return 1u;
}

// ---- 0x088D81C4 ----
GT_FUNCTION(0x088D81C4u, run_course_load_loop, Word, (Game &game, Ptr<Object_088D81C4> self)) {
    GT_FRAME(0x110u);
    GT_LOCAL(u32[2], pair_frame, 0u);
    const u32 path = frame.at(8u);
    const u32 stat = frame.at(0x48u);
    const u32 found = frame.at(0x90u);
    const Ptr<Object_088D5FDC> name = address_of(self->f4);
    const Ptr<Object_088D81C4_pair_member> pair_member = address_of(self->pair_member);

    for (;;) {
        wait_for_signal_locked(game, address_of(self->f6CC));
        if (self->f14 != 0u && u8_at(game, self + 0x6F8u) == 0u) {
            put8(game, path + 0u, 'c');
            put8(game, path + 1u, 'r');
            put8(game, path + 3u, '/');
            put8(game, path + 2u, 's');
            format_database_string(game, name, path + 4u, 0x3Cu);
            get_file_status(game, found, path);
            for (u32 k = 0u; k < 0x3Cu; k += 4u) put(game, stat + k, word(game, found + k));

            const u32 status = word(game, stat);
            const u32 size = word(game, stat + 0x10u);
            const u32 old_control = pair_member->control;
            pair_member->f0 = 0u;
            const u32 wanted = (status == 0u) ? size : 0u;
            pair_member->control = 0u;
            release(game, old_control);

            if (wanted != 0u) {
                const Ptr<Object_088D81C4_source> source = func_089624EC(game, self + 0x6A4u);
                const Ptr<Object_08BBD3B4> holder = source->holder;
                u32 value = 0u;
                if (holder != 0u) {
                    const Ptr<Object_08ACD404_1> mutex = address_of(holder->lock);
                    RecursiveLock_acquire(game, mutex);
                    value = allocate_aligned_block_3(game, address_of(holder->allocator), wanted, 0x80u);
                    RecursiveLock_release(game, mutex);
                    const Ptr<Object_088AFBA4_owner_v2> control = source->control;
                    const Ptr<Object_08BBD3B4> object = source->holder;
                    retain(game, control);
                    pair_frame[0] = value;
                    retain(game, control);
                    retain(game, control);

                    const Ptr<Object_08BAEEBC> node = static_cast<u32>(operator_new(game, 0x18u));
                    node->f4 = 1u;
                    node->method_table = methods_08CC2F90;
                    node->fC = value;
                    node->f8 = 1u;
                    node->f10 = object;
                    node->f14 = control;
                    retain(game, control);
                    pair_frame[1] = node;
                    release(game, control);
                    if (pair_frame[1] == 0u) {
                        const Ptr<Object_08ACD404_1> mutex2 = address_of(object->lock);
                        RecursiveLock_acquire(game, mutex2);
                        free_block_3(game, address_of(object->allocator), value);
                        const u32 used = get_largest_free_block_size(game, address_of(object->allocator));
                        if (used == object->capacity) move_pending_nodes_to_list(game, mutex2);
                        RecursiveLock_release(game, mutex2);
                    }
                    release(game, control);
                    ignore_variadic_arguments(game, address_of(pair_frame[1]), value, value);
                    release(game, control);
                } else {
                    pair_frame[0] = 0u;
                    pair_frame[1] = 0u;
                }

                const u32 next_control = pair_frame[1];
                const u32 previous = pair_member->control;
                pair_member->f0 = pair_frame[0];
                if (next_control != previous) {
                    retain(game, next_control);
                    const u32 displaced = pair_member->control;
                    release(game, displaced);
                    pair_member->control = next_control;
                }
                release(game, pair_frame[1]);
                load_and_relocate_file(game, self->f18, path, pair_member->f0, wanted);
            }

            format_database_string_alternate(game, name, path, 0x40u);
            const Ptr<Object_088DE24C_2> extra = self->extra;
            if (extra != 0u) {
                set_current_record_words(game, extra, path, self->record_word_1, self->record_word_2);
            }
            const Ptr<Object_088D81C4_screen> screen = self->screen;
            const u32 low = self->record_word_1;
            const u32 high = self->record_word_2;
            screen->low_word = low;
            screen->high_word = high;
            load_resources_by_name(game, self->f14, path);
        }
        const u32 quit = u8_at(game, self + 0x6F8u);
        if (quit != 0u) return quit;
    }
}

} // namespace gt::game
