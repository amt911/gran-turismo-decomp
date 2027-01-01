// Structured rewrites of functions from 08AC0AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor dispatch by phase (0 or 1) and priority: for priority 0xFFFF phase 1 tail-calls 0x08AC0E64 and phase 0
// tail-calls 0x08AC0EA4, both with the table 0x08CFFB80; otherwise gives 0xFFFF.
GT_FUNCTION(0x08AC0AC4u, construct_or_destroy_static_object_2, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) Class_08CD6500_construct_2(game, pointer_cast<u32>(&g_global_request_object));
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) {
        Class_08CD6500_destroy(game, pointer_cast<u32>(&g_global_request_object));
    }
}

// Looks up a name in the record table a1 (+0 header word, +2 count): each record is read into a stack slot, a record
// whose key word is "NAME" goes through 0x08AC2730/0x08AC2864 into a second slot, and when that answers non-negative
// 0x08AC2900's node is the result. Nothing found answers 0.
GT_FUNCTION(0x08AC1788u, find_name_record_string, Word, (Game &game, Ptr<Object_0887D38C>, Ptr<Object_08AC1788_1> table)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AC2690, local_0, 0u);
    GT_LOCAL(Object_08AC2864, local_4, 4u);
    u32 cursor = table + table->f0;
    Ptr<u8> result = 0u;
    if (signed_of(table->count) > 0) {
        s32 index = 0;
        for (;;) {
            func_08AC26A4(game, pointer_cast<Object_08AC26A4>(&local_0), cursor);
            const u32 answer = func_08AC2690(game, &local_0);
            ++index;
            bool found = false;
            if (answer == 0x4E414D45u) {  // "NAME"
                lookup_variable_stride_entry(game, address_of(local_4), pointer_cast<Object_08AC2730_1>(&local_0), 0u);
                const u32 answer_2 = func_08AC2864(game, &local_4);
                if (signed_of(answer_2) < 0) {
                    func_08AC26DC(game);
                } else {
                    const Ptr<u8> answer_3 = func_08AC2900(game, pointer_cast<Object_08AC2900>(&local_4));
                    result = answer_3;
                    func_08AC26DC(game);
                    func_08AC26B4(game);
                    found = true;
                }
            }
            if (found) break;
            const u32 step = u8_at(game, cursor + 6u);
            cursor += step;
            func_08AC26B4(game);
            if (!(index < signed_of(table->count))) break;
        }
    }
    return result;
}

// Searches the entries of the table at self->+0x30 for the one whose slot (from the +0x34 offset array) gives a non-zero
// 0x08AC1788 result that 0x08B7B8C4 accepts for `wanted`; answers its index, or -1.
GT_FUNCTION(0x08AC187Cu, Class_08CD6530_find_entry_index_by_name, Word, (Game &game, Ptr<Object_0887D38C> self, Ptr<u8> wanted)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AC1E18_1> table = self->record_table;
    u32 index = 0xFFFFFFFFu;
    if (table != 0u && wanted != 0u && signed_of(table->entry_count) > 0) {
        index = 0u;
        for (;;) {
            const Ptr<u32> slots = self->slot_index;
            const u32 slot = slots[index];
            const Ptr<u8> answer = find_name_record_string(game, self, table + slot);
            if (answer != 0u) {
                const u32 answer_2 = libc_strcasecmp(game, answer, wanted);
                if (answer_2 == 0u) break;
            }
            const Ptr<Object_08AC1E18_1> next_table = self->record_table;
            index += 1u;
            if (!(index < u32(next_table->entry_count))) {
                index = 0xFFFFFFFFu;
                break;
            }
            table = next_table;
        }
    }
    return index;
}

// Stores a1 at a0 + 0xC, calls 0x08AC221C(a0, 0) and tail-calls 0x08AC223C(a0).
GT_FUNCTION(0x08AC22F4u, set_value_and_dispatch_entries, Word, (Game &game, Ptr<Object_08AC2204> self, Ptr<Object_08AC22F4_1> value)) {
    {
        GT_FRAME(0x10u);
        self->entries[1u] = value;
        func_08AC221C(game, self, 0u);
    }
    return dispatch_list_entries_once(game, self);
}

// Advances the stream a0 by count (a1) bytes: 0x08AC2230 first, then the +0x24 offset grows and the chunks (marker
// 0x454F434D at the head) are walked until one does not fit under the size at +0x28, handing the overflow to the +8
// listener between 0x08AC26A4 and 0x08AC26B4; finally stores the offset at +0x28.
GT_FUNCTION(0x08AC2324u, advance_stream, Void, (Game &game, Ptr<Object_08AC2230> stream, u32 count)) {
    GT_FRAME(0x30u);
    if (func_08AC2230(game, stream) == 0u) return;

    const auto first_chunk = [&]() {
        const Ptr<Object_08AC2324_head> head = stream->head;
        return head + head->size;
    };
    u32 chunk = stream->chunk;
    u32 offset = stream->offset;
    if (chunk == 0u) chunk = first_chunk();
    offset += count;
    stream->offset = offset;

    u32 magic;
    for (;;) {
        magic = word(game, chunk);
        if (magic == 0x454F434Du) break;
        const u32 previous = offset;
        const u32 size = u16_at(game, chunk + 4u) << 16;
        if (signed_of(stream->position) < signed_of(size)) {
            if (signed_of(offset) < signed_of(size)) {
                stream->position = offset;
                return;
            }
            if (stream->listener != 0u) {
                func_08AC26A4(game, frame.at(0u), chunk);
                const Ptr<Object_08AC2324_listener> listener = stream->listener;
                stream->frame = frame.at(0u);
                const Ptr<Object_08AC2324_table> table = listener->method_table;
                call_pointer(game, table->method, {listener, stream, frame.at(0u)});
                stream->frame = 0u;
                func_08AC26B4(game);
                offset = stream->offset;
            }
        }
        if (previous == offset) {
            stream->chunk = chunk;
            chunk += u8_at(game, chunk + 6u);
        } else {
            chunk = first_chunk();
        }
    }
    stream->position = offset;
}

// Stores a2 at a1, asks 0x08AC287C what kind of value it is: kind 1 takes 0x08AC28B8(self) and kind 2 takes
// 0x08AC28D0(self, 0) into a1; answers whether one of the two was stored.
GT_FUNCTION(0x08AC2964u, read_value_or_default, Void, (Game &game, Ptr<Object_08AC28D0> self, Ptr<Object_08AC2964_1> out, u32 value)) {
    GT_FRAME(0x10u);
    out->f0 = value;
    const u32 answer_2 = func_08AC287C(game, pointer_cast<Object_08AC287C>(self));
    if (answer_2 == 1u) {
        const u32 answer_3 = func_08AC28B8(game, pointer_cast<Object_08AC28B8>(self));
        out->f0 = answer_3;
    } else if (answer_2 == 2u) {
        const u32 answer_4 = func_08AC28D0(game, self);
        out->f0 = answer_4;
    }
}

// Pumps the stream *self through platform::dread(self->stream, frame +0): a negative entry stores -1 in self->+4 and gives 0,
// the first empty one stores the cursor (+8) in +4 and +8 and gives 1.
GT_FUNCTION(0x08AC2D6Cu, count_directory_entries, Word, (Game &game, Ptr<Object_08AC2D10> self)) {
    GT_FRAME(0x170u);
    u32 stream = self->stream;
    u32 result = 0u;
    if (signed_of(stream) >= 0) {
        u32 cursor = self->cursor;
        put(game, frame.at(0x158u), 0u);
        for (;;) {
            const u32 answer = platform::dread(game, stream, frame.at(0u));
            const u32 entry = answer;
            if (signed_of(entry) < 0) {
                self->entry_count = 0xFFFFFFFFu;
                result = 0u;
                break;
            }
            if (entry == 0u) {
                self->cursor = cursor;
                self->entry_count = cursor;
                result = 1u;
                break;
            }
            stream = self->stream;
            cursor += 1u;
        }
    }
    return result;
}

// Initialises the record at a0 (tag 0x53423031, flag bytes, -1 links, zeroed counters), clears 0x80 bytes at a0 + 0x18 with
// 0x08B36018 and tail-calls it again for 0x80 bytes at a0 + 0x98.
GT_FUNCTION(0x08AC3030u, initialize_record_3, Word, (Game &game, Ptr<Object_08AC3030> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = 0x53423031u;
        self->f15 = 0u;
        self->f14 = 1u;
        self->f8 = 0xFFFFFFFFu;
        self->f4 = 0xFFFFFFFFu;
        self->fC = 0u;
        self->f10 = 0u;
        self->f16 = 0u;
        self->f17 = 0u;
        gt_libc_memset(game, address_of(self->f18), 0u, 0x80u);
    }
    return gt_libc_memset(game, address_of(self->f98), 0u, 0x80u);
}

// When the ready byte at self + 4 is clear, registers the callback pair (0x08AC3DD4, self) through 0x08B1B96C, stores the
// handle at self, and on success initialises the record at self + 0xC94 and sets the ready byte; answers whether ready.
GT_FUNCTION(0x08AC31B4u, ensure_thread_started, Word, (Game &game, Ptr<Object_08AC31B4> self)) {
    GT_FRAME(0x20u);
    u32 ready = 1u;
    if (self->thread_started == 0u) {
        self->f5 = 0u;
        put(game, frame.at(0u), 0x08AC3DD4u);
        put(game, frame.at(4u), self);
        const u32 answer = create_thread_record_with_empty_callback(game, frame.at(0u), 0u, 0u);
        const u32 handle = answer;
        self->thread_handle = handle;
        ready = 0u;
        if (handle != 0u) {
            initialize_record_3(game, address_of(self->record));
            self->thread_started = 1u;
            ready = 1u;
        }
    }
    return ready;
}

// (a0 = the object, a1 = a destination, flag_word = a flag byte, f12 / f13 = two floats): when word(a0 + 4) is set, calls the
// virtual of word(a0): with byte +8 set (cleared first) its +0x30 and the function returns 1; otherwise its +0x34, then
// its +0x38 with the +4 word, and +4 is cleared. Then stores 0x08AB9EF0(0x08CB46F8) at a0 and, when set, calls its +0x28
// virtual with (destination, flag, 0) and stores the result at +4. Returns whether that result is set.
GT_FUNCTION(0x08AC338Cu, dispatch_command_to_accepting_object, Void, (Game &game, Ptr<Object_08AC338C> object, u32 destination, u32 flag_word, float first, float second)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    bool tail = true;
    const u32 count = object->count;
    if (count != 0u) {
        if (object->is_accepting != 0u) {
            const u32 owner = object->owner;
            object->is_accepting = 0u;
            call_virtual(game, owner, 0x30u, {owner, count, 0u}, {0.0f});
            tail = false;
        } else {
            const u32 first_owner = object->owner;
            call_virtual(game, first_owner, 0x34u, {first_owner, count, 0u}, {0.0f});
            const u32 owner = object->owner;
            const u32 pending = object->count;
            call_virtual(game, owner, 0x38u, {owner, pending, 0u});
            object->count = 0u;
        }
    }
    if (tail) {
        const u32 made = find_first_accepting_object(game, text_08CB46F8);
        object->owner = made;
        if (made != 0u) {
            const u32 value = call_virtual(game, made, 0x28u, {made, destination, flag, 0u}, {first, second}).v0;
            object->count = value;
        }
    }
}

} // namespace gt::game
