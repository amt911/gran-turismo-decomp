// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of the string whose character pointer is stored at `field`; the shared empty one is left alone.
void release_string(Game &game, u32 field) {
    const u32 body = word(game, field) - 0xCu;
    if (body == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, word(game, field) - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, body);
}

// Builds the event {value, kind, text, extra} at stack+0x80, pairs it with the key at stack+0x1C and inserts the pair in a map.
// The map is self+0x50, or the word at +8 of the object at self+0x58 when `nested`.
u32 emit_event(Game &game, u32 stack, u32 self, u32 kind, u32 value, bool nested, u32 pair_offset, u32 slot_offset) {
    put(game, stack + 0x80u, value);
    put(game, stack + 0x84u, kind);
    const u32 extra = word(game, self + 0x78u);
    String_copy(game, stack + 0x88u, self + 0x74u);
    const u32 map = nested ? word(game, word(game, self + 0x58u) + 8u) : word(game, self + 0x50u);
    put(game, stack + 0x8Cu, extra);
    construct_record_2(game, stack + pair_offset, stack + 0x1Cu, stack + 0x80u);
    const u64 inserted = insert_unique_unsigned_key(game, map, stack + pair_offset);
    const u32 position = static_cast<u32>(inserted);
    const u32 added = static_cast<u32>(inserted >> 32);
    put(game, stack + 0x154u, added);
    put(game, stack + slot_offset, position);
    put8(game, stack + slot_offset + 4u, added & 0xFFu);
    put(game, stack + 0x150u, position);
    release_string(game, stack + pair_offset + 0xCu);
    Symbol_release(game, stack + pair_offset);
    release_string(game, stack + 0x88u);
    return value;
}

// Appends an element {copy of the key, value, holder} to the vector at object+0x24.
void push_element(Game &game, u32 stack, u32 object, u32 value, u32 empty_offset, u32 copy_offset, u32 value_offset, u32 holder_offset) {
    Holder_make_empty(game, stack + empty_offset);
    Symbol_copy(game, stack + copy_offset, stack + 0x1Cu);
    put(game, stack + value_offset, value);
    Holder_copy_3(game, stack + holder_offset, stack + empty_offset);
    const u32 vector = object + 0x24u;
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_element_at(game, vector, word(game, object + 0x28u), stack + copy_offset);
    } else {
        if (end != 0u) {
            Symbol_copy(game, end, stack + copy_offset);
            put(game, end + 4u, word(game, stack + value_offset));
            Holder_copy_3(game, end + 8u, stack + holder_offset);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 0xCu);
    }
    gt_core_holder_destroy(game, stack + holder_offset);
    Symbol_release(game, stack + copy_offset);
    gt_core_holder_destroy(game, stack + empty_offset);
}

// Appends a new element, numbered after the size of the vector, to the object at self+0x30 and emits it with kind 3.
u32 push_and_emit(Game &game, u32 stack, u32 self, u32 empty_offset, u32 copy_offset, u32 value_offset, u32 holder_offset,
                  u32 pair_offset, u32 slot_offset) {
    u32 object = word(game, self + 0x30u);
    const u32 first_object = object;
    if (object == 0u) {
        gt_core_null_object_check(game);
        object = word(game, self + 0x30u);
    }
    const u32 begin = word(game, first_object + 0x24u);
    const u32 span = static_cast<u32>(signed_of(word(game, first_object + 0x28u) - begin) >> 2);
    const u32 value = ~(span * 0xAAAAAAABu);
    if (object == 0u) gt_core_null_object_check(game);
    push_element(game, stack, object, value, empty_offset, copy_offset, value_offset, holder_offset);
    return emit_event(game, stack, self, 3u, value, false, pair_offset, slot_offset);
}

} // namespace

// Looks up the last element of the {begin, end} list in the entries of the object, from the newest one, and emits an event
// for it. Returns the emitted value, the word at +0x14 of the answer, or 0. The third argument is a byte flag.
GT_FUNCTION(0x08A8EF38u, emit_symbol_access, Word, (Game &game, Ptr<Object_08A192D4_1> self, Ptr<Object_08A75ED8> list, u32 flag_word)) {
    GT_FRAME(0x190u);
    GT_LOCAL(u32, local_80, 0x80u);
    const u32 stack = frame.at(0u);
    const u32 flag = flag_word & 0xFFu;
    GT_LOCAL(u32, key, 0x1Cu);
    copy_last_symbol(game, &key, pointer_cast<Object_08A75A14_1>(list));  // a copy of the list's last element

    const s32 count = signed_of(self->end - self->begin) >> 2;
    const s32 last = count - 1;
    bool found = false;
    Ptr<Object_08A8EF38_answer> answer = 0u;
    bool answered = false;
    if (last >= 0) {
        u32 offset = static_cast<u32>(last) << 2;
        s32 index = 0;
        for (;;) {
            const u32 element = word(game, self->begin + offset);
            answer = func_08C2AFBC(game, element, &key);
            const Ptr<Object_08A8EF38_again> again = word(game, self->begin + offset);
            const bool differs = last != index;
            ++index;
            offset -= 4u;
            if (answer != again + 4u) {
                // The answer is not the element's own node: from here everything works on answer + 0x14.
                answered = answer + 0x14u != 0u;
                break;
            }
            if (again->is_different != 0u) found = differs;
            if (index == count) break;
        }
    }

    u32 result = 0u;
    if (!answered) {
        Ptr<u32> end = list->end;
        Ptr<u32> begin = list->begin;
        if (static_cast<u32>(signed_of(end - begin) >> 2) < 2u && flag != 0u) {
            duplicate_single_symbol(game, list);
            end = list->end;
            begin = list->begin;
        }
        const bool fewer_than_two = static_cast<u32>(signed_of(end - begin) >> 2) < 2u;
        u32 kind = fewer_than_two ? 3u : 8u;
        const Ptr<Object_08A8EF38_control> control = self->control;
        if (control->enabled != 0u && !fewer_than_two) {
            resolve_symbol_path(game, pointer_cast<Object_08A8CE2C>(&local_80), self, pointer_cast<Object_08A8CE2C_2>(list));
            const Ptr<Object_08A8EF38_node> node = local_80;
            if (node != 0u) kind = node->f14;
            gt_core_holder_destroy(game, &local_80);
        }
        if (kind == 3u) {
            const u32 value = take_next_stamp(game, self);
            result = emit_event(game, stack, self, 3u, value, false, 0x130u, 0x60u);
        } else {
            const u32 value = take_next_counter_value(game, self);
            result = emit_event(game, stack, self, kind, value, true, 0x11Cu, 0x58u);
        }
    } else {
        const Ptr<Object_08A8EF38_node_v2> node = address_of(answer->node);
        const u32 node_kind = node->f4;
        const s32 list_count = signed_of(list->end - list->begin) >> 2;
        if (static_cast<u32>(list_count) < 2u) {
            if (!found) {
                if (node_kind != 3u) duplicate_single_symbol(game, list);
                result = node->f0;
            } else if (node_kind == 3u) {
                if (flag != 0u) {
                    result = push_and_emit(game, stack, self, 0x18u, 0x74u, 0x78u, 0x7Cu, 0x108u, 0x50u);
                } else {
                    result = push_and_emit(game, stack, self, 0x14u, 0x68u, 0x6Cu, 0x70u, 0xF4u, 0x48u);
                }
            } else {
                duplicate_single_symbol(game, list);
                const u32 value = take_next_counter_value(game, self);
                // The kind is read again after the calls.
                result = emit_event(game, stack, self, node->f4, value, true, 0xE0u, 0x40u);
            }
        } else if (!found) {
            result = node_kind == 3u ? 0u : u32(node->f0);
        } else {
            const u32 value = take_next_counter_value(game, self);
            u32 pair_offset;
            u32 slot_offset;
            if (node_kind == 3u) {
                pair_offset = flag != 0u ? 0xCCu : 0xB8u;
                slot_offset = flag != 0u ? 0x38u : 0x30u;
            } else {
                pair_offset = flag != 0u ? 0xA4u : 0x90u;
                slot_offset = flag != 0u ? 0x28u : 0x20u;
            }
            result = emit_event(game, stack, self, 8u, value, true, pair_offset, slot_offset);
        }
    }
    Symbol_release(game, &key);
    return result;
}

} // namespace gt::game
