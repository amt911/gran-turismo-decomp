// Functions from 08B1C000 on, in address order.
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D70.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"
#include "gt/render/pictures.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Atomically clears bit a1 of *a0 (returns 1); a negative bit stores 0 and returns 0.
GT_FUNCTION(0x08B1C03Cu, clear_bit_or_all, Word, (Game &game, Ptr<Object_08B1C03C> address, s32 bit)) {
    if (bit < 0) {
        address->f0 = 0u;
        return 0u;
    }
    const u32 value = address->f0 & ~(1u << (bit & 31));
    address->f0 = value;
    return 1u;
}

GT_FUNCTION(0x08B1C08Cu, func_08B1C08C, Void, (Game &game, u32 address)) {
    clear_bit_or_all(game, address, 0xFFFFFFFFu);
}

// func_08B1C0C8 with other constants:
GT_FUNCTION(0x08B1C094u, func_08B1C094, Word, (Game &game, Ptr<Object_08B1C094> self)) {
    {
        GT_FRAME(0x10u);
        func_08B1C08C(game, self);
    }
    self->fC = 0xFFFFFFFFu;
    self->f4 = 0xFFFFFFFFu;
    self->f8 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// 0x08B1C0C8: func_31808C(this); this+0xC, +4, +8 = -1; v0 = -1.
GT_FUNCTION(0x08B1C0C8u, func_08B1C0C8, Word, (Game &game, Ptr<Object_08B1C0C8> self)) {
    {
        GT_FRAME(0x10u);
        func_08B1C08C(game, self);
    }
    self->fC = 0xFFFFFFFFu;
    self->f4 = 0xFFFFFFFFu;
    self->f8 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B1C0FCu, func_08B1C0FC, Word, (Game &game, u32 address)) {
    return clear_bit_or_all(game, address, 4294967295u);
}

GT_FUNCTION(0x08B1C140u, func_08B1C140, Word, (Game &game, Ptr<u32> flags, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    return (*flags & mask) != 0u ? 1u : 0u;
}

// clear_bit_or_all with other constants:
GT_FUNCTION(0x08B1C264u, clear_bit_or_all_2, Word, (Game &game, Ptr<Object_08B1C264> address, s32 bit)) {
    if (bit < 0) {
        address->f0 = 0u;
        return 0u;
    }
    const u32 value = address->f0 & ~(1u << (bit & 31));
    address->f0 = value;
    return 1u;
}

GT_FUNCTION(0x08B1C2B4u, func_08B1C2B4, Void, (Game &game, u32 address)) {
    clear_bit_or_all_2(game, address, 0xFFFFFFFFu);
}

// 0x08B1C2EC: base 0x08B1C2B4(this); the two words at +4 and +8 become -1; v0 = -1.
GT_FUNCTION(0x08B1C2ECu, func_08B1C2EC, Word, (Game &game, Ptr<Object_08B1C2EC> self)) {
    GT_FRAME(0x10u);
    func_08B1C2B4(game, self);
    self->f8 = 0xFFFFFFFFu;
    self->f4 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B1C31Cu, func_08B1C31C, Word, (Game &game, u32 address)) {
    return clear_bit_or_all_2(game, address, 4294967295u);
}

GT_FUNCTION(0x08B1C360u, func_08B1C360, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    return wait_for_counter_value(game, pointer_cast<Object_08B1C590>(&g_counter_1), a1, a0, a1);
}

GT_FUNCTION(0x08B1C374u, func_08B1C374, Void, (Game &game)) {
    advance_counter_and_wake(game, &g_counter_1, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// 0x08B1C3E4 (a0, a1): 0x08B1C590(0x08D68A50, a1, a0, a1) — the constant goes to a0, a2 takes the original a0 and a3 the
// original a1.
GT_FUNCTION(0x08B1C3E4u, func_08B1C3E4, Void, (Game &game, u32 a0, u32 a1)) {
    wait_for_counter_value(game, pointer_cast<Object_08B1C590>(&g_counter_2), a1, a0, a1);
}

GT_FUNCTION(0x08B1C3F8u, func_08B1C3F8, Void, (Game &game)) {
    advance_counter_and_wake(game, &g_counter_2, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// func_08B1C468 / func_08B1C3F8 / func_08B1C374(-, item): posts the item to one of three global
// queues (advance_counter_and_wake(queue, item, -1, -1)).
GT_FUNCTION(0x08B1C468u, func_08B1C468, Void, (Game &game)) {
    advance_counter_and_wake(game, &g_counter_3, later_argument(game, 1u), 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// 0x08B1C47C: 0x08B1C590(0x08D68A70, a1, -5, -1) — only the first argument is built here.
GT_FUNCTION(0x08B1C47Cu, func_08B1C47C, Void, (Game &game)) {
    wait_for_counter_value(game, pointer_cast<Object_08B1C590>(&g_counter_3), 0u, 0xFFFFFFFBu, 0xFFFFFFFFu);
}

// func_08B1C490() -> the u64 at 0x08D68A80 (v0:v1).
GT_FUNCTION(0x08B1C490u, func_08B1C490, DoubleWord, (Game &game)) {
    constexpr u32 kClockValue = &g_clock_value;
    return pair(word(game, kClockValue), word(game, kClockValue + 0x4u));
}

// Class_08CD9340_construct_2 with other constants:
GT_FUNCTION(0x08B1C500u, Class_08CD9340_construct, Void, (Game &game, Ptr<Object_08B1C500> self)) {
    self->method_table = methods_08CD9340;
    {
        GT_FRAME(0x10u);
        (void)func_08B34DA8(game, address_of(self->critical_section));
    }
    self->following_head = 0u;
    self->counter_low = 0u;
    self->counter_high = 0u;
}

// Class_08CD9340_construct_2(this): vtable 0x08CD9340, func_08B34DA8(this + 4), then +0x18, +0x10, +0x14 = 0.
GT_FUNCTION(0x08B1C548u, Class_08CD9340_construct_2, Void, (Game &game, Ptr<Object_08B1C500> self)) {
    self->method_table = methods_08CD9340;
    {
        GT_FRAME(0x10u);
        (void)func_08B34DA8(game, address_of(self->critical_section));
    }
    self->following_head = 0u;
    self->counter_low = 0u;
    self->counter_high = 0u;
}

// 0x08B1C590 (a0 = a counter {+0x10 / +0x14 deadline, +0x18 handle}, a2 / a3 = a 64-bit low / high): after
// 0x08B28D34(sp) and 0x08B34D40(a0 + 4), a zero pair or a negative high becomes deadline - (low, high); when the new
// pair is past the deadline the handle is kept in sp+0x2C and the pair in sp+0x30 / 0x34 with a0's handle replaced by
// sp; 0x08B34D80(a0 + 4), then 0x08B28CD4(sp) only when that happened, and 0x08B28BE0(sp). v0 / v1 = low / high.
GT_FUNCTION(0x08B1C590u, wait_for_counter_value, DoubleWord, (Game &game, Ptr<Object_08B1C590> self, u32, u32 low, u32 high)) {
    GT_FRAME(0x60u);
    RecursiveLock_reset(game, frame.at(0u));
    enter_critical_section(game, address_of(self->critical_section));
    if (static_cast<s32>(high) < 0 || (high == 0u && low == 0u)) {
        const u32 base_low = self->base_low;
        const u32 base_high = self->f14;
        const u32 difference = base_low - low;
        const u32 borrow = base_low < difference ? 1u : 0u;
        high = base_high - high - borrow;
        low = difference;
    }
    const u32 deadline_low = self->base_low;
    const u32 deadline_high = self->f14;
    const bool expired = static_cast<s32>(deadline_high) < static_cast<s32>(high) ||
                         (deadline_high == high && deadline_low < low);
    bool taken = false;
    if (expired) {
        const u32 handle = self->handle;
        self->handle = frame.at(0u);
        put(game, frame.at(0u) + 0x30u, low);
        put(game, frame.at(0u) + 0x34u, high);
        put(game, frame.at(0u) + 0x2Cu, handle);
        taken = true;
    }
    leave_critical_section(game, address_of(self->critical_section));
    if (taken) wait_for_signal_guarded(game, frame.at(0u));
    func_08B28BE0(game);
    return pair(low, high);
}

// Walks the list at word(a0 + 0x18) (next link at +0x2C; keys at +0x34 and +0x30 against a3 and a2). Entries that stay ahead of
// the key keep their place; the others are unlinked onto a second list. 0x08B34D40 runs on a0 + 4 first, 0x08B34D80 on it after
// the walk, and the second list is freed node by node with 0x08B28D04.
GT_FUNCTION(0x08B1C68Cu, remove_entries_up_to_key, Void, (Game &game, Ptr<Object_08B1C500> owner, u32, u32 key_b, u32 key_a)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B2C2C8> base = address_of(owner->critical_section);
    enter_critical_section(game, base);

    Ptr<Object_08B1C68C_following> kept = 0u;
    Ptr<Object_08B1C68C_following> unlinked = 0u;
    for (Ptr<Object_08B1C68C_following> node = owner->following_head; node != 0u;) {
        const Ptr<Object_08B1C68C_following> next = node->next;
        const u32 key = node->key;
        const bool keep = static_cast<s32>(key_a) < static_cast<s32>(key) || (key == key_a && key_b < node->key_b);
        if (keep) {
            kept = node;
        } else {
            if (kept == 0u) owner->following_head = next;
            else put(game, kept + 0x2Cu, next);
            node->next = unlinked;
            unlinked = node;
        }
        node = next;
    }

    leave_critical_section(game, base);
    while (unlinked != 0u) {
        const Ptr<Object_08B1C68C_following> following = unlinked->next;
        signal_waiter_guarded(game, pointer_cast<Object_08ACD404_1>(unlinked));
        unlinked = following;
    }
}

// 0x08B1C7A8: *self = 0x08CD9340; 0x08B1C68C(self, a1, -1, -1); then tail-calls 0x08B34DA0(self + 4).
GT_FUNCTION(0x08B1C7A8u, Class_08CD9340_destroy, Void, (Game &game, Ptr<Object_08B1C500> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9340;
        remove_entries_up_to_key(game, self, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    func_08B34DA0(game);
}

// func_08B1C8D4 with other constants:
GT_FUNCTION(0x08B1C8BCu, func_08B1C8BC, Word, (Game &game)) {
    g_08D68A91 = 1u;
    g_08D68A90 = 0u;
    return 1u;
}

// Sets one global flag byte and clears the one before it.
GT_FUNCTION(0x08B1C8D4u, func_08B1C8D4, Void, (Game &game)) {
    g_08D68A91 = 1u;
    g_08D68A90 = 0u;
}

// func_08A61614 with other constants:
GT_FUNCTION(0x08B1C8ECu, func_08B1C8EC, Word, (Game &game)) {
    g_08D68A90 = 1u;
    return ((data_08D70A90) & 0xFFFF0000u);
}

GT_FUNCTION(0x08B1C8FCu, func_08B1C8FC, Void, (Game &game)) {
    g_08D68A90 = 1u;
}

// func_08B1C920 with other constants:
GT_FUNCTION(0x08B1C90Cu, func_08B1C90C, Void, (Game &game, Ptr<Object_08B1C90C> self)) {
    self->fC = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
}

// func_08B1C920(this): +0xC, +0x0, +0x4 = 0 and byte +0x8 = 0.
GT_FUNCTION(0x08B1C920u, func_08B1C920, Void, (Game &game, Ptr<Object_08B1C920> self)) {
    self->bit_count = 0u;
    self->f0 = 0u;
    self->cursor = 0u;
    self->current_byte = 0u;
}

// Initialises a two-pointer record.
GT_FUNCTION(0x08B1C934u, func_08B1C934, Void, (Game &game, Ptr<Object_08B1C934> self, u32 start)) {
    self->f4 = start;
    self->fC = 0u;
    self->f0 = start;
    self->f8 = 0u;
}

GT_FUNCTION(0x08B1C948u, func_08B1C948, Void, (Game &)) {
}

GT_FUNCTION(0x08B1C950u, func_08B1C950, Void, (Game &)) {
}

// read_bits(reader, count) -> (v0, v1): the next count bits of the bit reader {+4: byte pointer, +8: current byte,
// +0xC: bits left in it}, most significant first, as a 64-bit value; the reader is written back. A leaf.
GT_FUNCTION(0x08B1C958u, read_bits, DoubleWord, (Game &game, Ptr<Object_08B1C920> reader, u32 wanted)) {
    GT_FRAME(0x10u);
    u32 current = reader->current_byte;
    u32 pointer = reader->cursor;
    u32 left = reader->bit_count;
    u64 value = 0u;
    while (wanted != 0u) {
        u32 taken = wanted;
        if (left == 0u) {
            current = *Ptr<u8>{pointer};
            left = 8u;
            ++pointer;
        }
        if (signed_of(left) < signed_of(wanted)) {
            taken = left;
            wanted -= left;
            left = 0u;
        } else {
            left -= wanted;
            wanted = 0u;
        }
        value = (value << taken) | (current >> (8u - taken));
        current = (current << taken) & 0xFFu;
    }
    reader->bit_count = left;
    reader->cursor = pointer;
    reader->current_byte = current;
    return pair(static_cast<u32>(value), static_cast<u32>(value >> 32));
}

// Resets a small record: links node as both head and tail, count 0 and flag 0.
GT_FUNCTION(0x08B1CB6Cu, func_08B1CB6C, Void, (Game &game, Ptr<Object_08B1CB6C> self, u32 node)) {
    self->f4 = node;
    self->fC = 0u;
    self->f0 = node;
    self->f8 = 0u;
}

GT_FUNCTION(0x08B1CB80u, terminate_and_update_length, Word, (Game &game, Ptr<Object_08B1262C> self)) {
    GT_FRAME(0x10u);
    const u32 length = self->capacity;
    const u32 end = self->buffer + length;
    put8(game, end - 1u, 0u);
    self->length = gt_libc_strlen(game, self->buffer);
    return self;
}

// Puts one character in a small string, or clears it when it already holds one.
GT_FUNCTION(0x08B1CBC0u, assign_character, Word, (Game &game, Ptr<Object_08B1CBC0> self, u32 value)) {
    const u32 state = self->state;
    const auto character = static_cast<u8>(value);
    if (state != 0u) {
        const Ptr<Object_08B1CBC0_text> text = self->f0;
        if (state == 0x1u) {
            text->f0 = 0u;
            self->f8 = 0u;
        } else {
            text->f0 = character;
            self->f0->f1 = 0u;
            self->f8 = 0x1u;
        }
    }
    return self;
}

// assign_bounded_string_and_terminate(this, x): libc_strncpy(the pointer +0x0, x, the size +0x4), then terminate_and_update_length(this) (tail call).
GT_FUNCTION(0x08B1CBFCu, assign_bounded_string_and_terminate, Void, (Game &game, Ptr<Object_08B1262C> self, Ptr<u8> src)) {
    {
        GT_FRAME(0x10u);
        (void)libc_strncpy(game, self->buffer, src, self->capacity);
    }
    terminate_and_update_length(game, self);
}

// Appends a character to a bounded string.
GT_FUNCTION(0x08B1CC2Cu, append_character, Word, (Game &game, Ptr<Object_08B1CC2C> self, u32 value)) {
    const u32 length = self->f8;
    const u32 capacity = self->capacity;
    const auto character = static_cast<u8>(value);
    if (capacity - length >= 0x2u) {
        const u32 next = length + 1u;
        self->buffer[length] = character;
        self->buffer[next] = 0u;
        self->f8 = next;
    }
    return self;
}

// libc_strncpy gets (word +0, src, word +4) first. Then a byte at buffer(+0) + index is cleared when index < length
// (+4, unsigned), and the tail call goes to terminate_and_update_length with this.
GT_FUNCTION(0x08B1CC6Cu, assign_string_truncated, Word, (Game &game, Ptr<Object_08B1262C> self, Ptr<u8> src, u32 index)) {
    {
        GT_FRAME(0x10u);
        libc_strncpy(game, self->buffer, src, self->capacity);
        const u32 length = self->capacity;
        if (index < length) {
            const Ptr<u8> at = address_of(self->buffer[index]);
            *at = 0u;
        }
    }
    return terminate_and_update_length(game, self);
}

// append_string_to_buffer(this, x): libc_strncpy(data + read, x, end - read) over the buffer (data +0x0, end
// +0x4, read +0x8), then terminate_and_update_length(this).
GT_FUNCTION(0x08B1CD8Cu, append_string_to_buffer, Void, (Game &game, Ptr<Object_08B1262C> self, Ptr<u8> src)) {
    const u32 read = self->length;
    {
        GT_FRAME(0x10u);
        libc_strncpy(game, address_of(self->buffer[read]), src, self->capacity - read);
    }
    terminate_and_update_length(game, self);
}

// 0x08B1CDC8 (a0 = buffer record, a2 = offset): base = word(a0) + word(a0+8), length = word(a0+4) - word(a0+8);
// 0x08B7C830(base, src, length); if offset < length, byte base+offset = 0; tail call 0x08B1CB80(a0, src).
GT_FUNCTION(0x08B1CDC8u, append_string_truncated, Word, (Game &game, Ptr<Object_08B1262C> self, Ptr<u8> src, u32 offset)) {
    {
        GT_FRAME(0x20u);
        const Ptr<u8> base = self->buffer + self->length;
        const u32 length = self->capacity - self->length;
        libc_strncpy(game, base, src, length);
        if (offset < length) {
            base[offset] = 0u;
        }
    }
    return terminate_and_update_length(game, self);
}

// compute_rotating_string_hash(const char *text) -> a 64-bit hash: the sum of two accumulators updated per byte as
// a = rotl(a, 7) + c and b = rotl(b, 8) + c.
GT_FUNCTION(0x08B1CE38u, compute_rotating_string_hash, DoubleWord, (Game &game, u32 at)) {
    u64 a = 0u, b = 0u;
    for (u32 c = *Ptr<u8>{at}; c != 0u; c = u8_at(game, ++at)) {
        a = std::rotl(a, 7) + c;
        b = std::rotl(b, 8) + c;
    }
    const u64 hash = a + b;
    return pair(static_cast<u32>(hash), static_cast<u32>(hash >> 32));
}

// Class_08CD9350_construct_2(this, a, b): vtable 0x08CD9350, LightMutex_create(this + 4), +0x2C = a, +0x30 = b, +0x34 = 0.
GT_FUNCTION(0x08B1CFC8u, Class_08CD9350_construct_2, Void, (Game &game, Ptr<Object_08B1CEF0> self, Ptr<Object_08B1CF70_1> entries, u32 value)) {
    self->method_table = pointer_cast<Object_08AD3638_vtable>(methods_08CD9350);
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, address_of(self->mutex));
    }
    self->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(entries);
    self->mutex.channel.f4 = value;
    self->mutex.channel.head = 0u;
}

GT_FUNCTION(0x08B1D020u, func_08B1D020, Word, (Game &game, Ptr<Object_08B1CEF0> self)) {
    self->method_table = pointer_cast<Object_08AD3638_vtable>(methods_08CD9350);
    return LightMutex_delete_mutex(game, self + 4u);
}

GT_FUNCTION(0x08B1D034u, Class_08CD9350_destroy, Word, (Game &game, Ptr<Object_08B1CEF0> self)) {
    self->method_table = pointer_cast<Object_08AD3638_vtable>(methods_08CD9350);
    return LightMutex_delete_mutex(game, self + 4u);
}

GT_FUNCTION(0x08B1D048u, Class_08CD9350_destroy_and_free, Void, (Game &game, Ptr<Object_08B1CEF0> self)) {
    self->method_table = pointer_cast<Object_08AD3638_vtable>(methods_08CD9350);
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0x4u);
    }
    operator_delete(game, self);
}

// find_entry_index_by_64bit_key(this, _, key) -> the index of the 64-bit key among the sorted 16-byte entries at +0x2C
// (count +0x34), or -(insertion point) - 1.
GT_FUNCTION(0x08B1D080u, find_entry_index_by_64bit_key, Word, (Game &game, Ptr<Object_08B1CEF0> self, u32, u32 key_low, u32 key_high)) {
    const Ptr<Object_08B1CF70_1> entries = pointer_cast<Object_08B1CF70_1>(self->mutex.channel.waiters);
    s32 low = 0, high = static_cast<s32>(self->mutex.channel.head);
    s32 mid = high >> 1;
    while (low < high) {
        const Ptr<Object_08B1D080_entry> entry = address_of(entries->entries[mid]);
        const u32 entry_low = entry->entry_low;
        const u32 entry_high = entry->entry_high;
        if (entry_low == key_low && entry_high == key_high) {
            return static_cast<u32>(mid);
        }
        if (key_high < entry_high || (key_high == entry_high && key_low < entry_low)) high = mid;
        else low = mid + 1;
        mid = (low + high) >> 1;
    }
    return static_cast<u32>(-low - 1);
}

// get_entry_value(this, i) -> the 64-bit value at +0x8 of entry i (16 bytes, table at +0x2C), 0 when i is
// not below the count at +0x34.
GT_FUNCTION(0x08B1D1BCu, get_entry_value, Word, (Game &game, Ptr<Object_08B1CEF0> self, u32 i)) {
    u32 low = 0u;
    if (i < self->mutex.channel.head) {
        const Ptr<Object_08B1D080_entry> entry = self->mutex.channel.waiters + (i << 4);
        low = entry->f8;
    }
    return low;
}

// compute_string_hash(const char *s) -> its 64-bit hash: the byte sum times 1 + 2^12 + 2^24 + 2^36 + 2^48, then
// for each byte rotated left by 7 and the byte added.
GT_FUNCTION(0x08B1D1F4u, compute_string_hash, DoubleWord, (Game &game, Ptr<u8> text)) {
    u32 length;
    {
        GT_FRAME(0x10u);
        length = gt_libc_strlen(game, text);
    }
    u64 sum = 0u;
    for (u32 i = 0u; i < length; ++i) sum += text[i];
    u64 hash = sum + (sum << 12) + (sum << 24) + (sum << 36) + (sum << 48);
    for (u32 i = 0u; i < length; ++i) hash = ((hash << 7) | (hash >> 57)) + u32(text[i]);
    return pair(static_cast<u32>(hash), static_cast<u32>(hash >> 32));
}

// 0x08B1D430 (a0 = self, a2 = mid, a3 = pass): 0x08B344E0 on self+4; 0x08B1D080 finds the index; when the index is
// not negative the element at index is removed from the array at +0x2C through 0x08B79BAC (unless it is the last
// one) and the count at +0x34 drops by one. Tail call 0x08B3457C(self+4).
GT_FUNCTION(0x08B1D430u, remove_locked_array_entry_by_key, Word, (Game &game, Ptr<Object_08B1CEF0> self, u32 a1, u32 mid, u32 pass)) {
    const Ptr<Object_08ACD7F4_1> member = address_of(self->mutex);
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, member);
    const u32 index = find_entry_index_by_64bit_key(game, self, a1, mid, pass);
    if (static_cast<s32>(index) >= 0) {
        const u32 last = self->mutex.channel.head - 1u;
        if (index != last) {
            const u32 row = self->mutex.channel.waiters + (index << 4);
            gt_libc_memmove(game, row, row + 0x10u, (last << 4) - 0x10u);
        }
        self->mutex.channel.head = self->mutex.channel.head - 1u;
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, member));
}

// func_08B1D4DC with other constants:
GT_FUNCTION(0x08B1D4D0u, func_08B1D4D0, Void, (Game &game, Ptr<Object_08B1D4D0> self, u32 value)) {
    self->f8 = value;
    self->f0 = 0u;
}

// func_08B1D4DC(this, v): +0x8 = v, +0x0 = 0.
GT_FUNCTION(0x08B1D4DCu, func_08B1D4DC, Void, (Game &game, Ptr<Object_08B1D4DC> self, u32 value)) {
    self->f8 = value;
    self->f0 = 0u;
}

// func_08B1D5B0 with other constants:
GT_FUNCTION(0x08B1D4E8u, func_08B1D4E8, Word, (Game &game, Ptr<Object_08B1D4E8> self, u32 value)) {
    self->f8 = value;
    self->f0 = 1u;
    return 1u;
}

GT_FUNCTION(0x08B1D4F8u, func_08B1D4F8, Word, (Game &game, Ptr<Object_08B1D4F8> self, u32 value)) {
    self->f8 = value;
    self->f0 = 1u;
    return 1u;
}

// Sets type 2 and its two values.
GT_FUNCTION(0x08B1D508u, func_08B1D508, Word, (Game &game, Ptr<Object_08B1D508> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 2u;
    return 2u;
}

// Fills a tagged pair record with tag 2 and the two values value, other_value.
GT_FUNCTION(0x08B1D51Cu, func_08B1D51C, Word, (Game &game, Ptr<Object_08B1D51C> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 2u;
    return 2u;
}

// Fills a tagged pair record with tag 3 and the two values value, other_value.
GT_FUNCTION(0x08B1D530u, func_08B1D530, Word, (Game &game, Ptr<Object_08B1D530> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 3u;
    return 3u;
}

// Fills a tagged pair record with tag 3 and the two values value, other_value.
GT_FUNCTION(0x08B1D544u, func_08B1D544, Word, (Game &game, Ptr<Object_08B1D544> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 3u;
    return 3u;
}

// Sets the type to 4 and the float at +8.
GT_FUNCTION(0x08B1D558u, func_08B1D558, Word, (Game &game, Ptr<Object_08B1D558> object, float value)) {
    object->f8 = value;
    object->f0 = 4u;
    return 4u;
}

// Stores type 4 and the float f12 into the object at a0.
GT_FUNCTION(0x08B1D568u, func_08B1D568, Word, (Game &game, Ptr<Object_08B1D568> self, float value)) {
    self->f8 = value;
    self->f0 = 4u;
    return 4u;
}

// Fills a tagged pair record with tag 5 and the two values value, other_value.
GT_FUNCTION(0x08B1D578u, func_08B1D578, Word, (Game &game, Ptr<Object_08B1D578> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 5u;
    return 5u;
}

// Fills a tagged pair record with tag 5 and the two values value, other_value.
GT_FUNCTION(0x08B1D58Cu, func_08B1D58C, Word, (Game &game, Ptr<Object_08B1D58C> self, u32, u32 value, u32 other_value)) {
    self->f8 = value;
    self->fC = other_value;
    self->f0 = 5u;
    return 5u;
}

GT_FUNCTION(0x08B1D5A0u, func_08B1D5A0, Word, (Game &game, Ptr<Object_08B1D5A0> self, u32 value)) {
    self->f8 = value;
    self->f0 = 6u;
    return 6u;
}

GT_FUNCTION(0x08B1D5B0u, func_08B1D5B0, Void, (Game &game, Ptr<Object_08B1D4DC> self, u32 data_08C87C88)) {
    self->f8 = data_08C87C88;
    self->f0 = 6u;
}

// run_static_init_destroy_2 with other constants:
GT_FUNCTION(0x08B1D748u, init_or_destroy_static_node, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) push_static_node_onto_global_list(game, pointer_cast<Object_08B1DDEC>(&g_global_tree), &g_static_node, text_08CB5360, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority == 0xFFFFu) func_08B1DE1C(game);
}

// get_string_or_default(key, const char *fallback) -> the string value (kind 6, +0x8) the table 0x08D68A94 holds
// for key (find_node_by_path), else the fallback, else 0x08C932C4 ("").
GT_FUNCTION(0x08B1D7F0u, get_string_or_default, Word, (Game &game, u32 key, u32 fallback)) {
    u32 entry;
    {
        GT_FRAME(0x10u);
        entry = find_node_by_path(game, &g_global_tree, key);
    }
    if (entry != 0u) {
        if (const Ptr<Object_08B1D7F0_value> value = Ptr<Object_08B1D7F0_entry>(entry)->f0; value != 0u && value->type == 6u) {
            return value->string_value;
        }
    }
    return fallback != 0u ? fallback : data_default_string.address;
}

// 0x08B1D860 (path = id, a1 = fallback): look the id up through 0x08B1DEB4 and decode the record's
// +0 word: kinds 0-3 return the +8 word, kind 4 the truncated +8 float, kind 5 0x08B71DC8's result;
// a null record, a null lookup or a kind of 6 or more returns the fallback.
GT_FUNCTION(0x08B1D860u, get_integer_or_default, Word, (Game &game, u32 path, u32 fallback)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08B1D860_outer> outer = find_node_by_path(game, &g_global_tree, path);
    if (outer == 0u) { return fallback;  }
    const Ptr<Object_08B1D860_record> record = outer->record;
    if (record == 0u) { return fallback;  }
    const u32 kind = record->kind;
    if (kind >= 6u) { return fallback;  }
    switch (kind) {
    case 0u:
    case 1u:
    case 2u:
    case 3u: result = bits(record->f8); break;
    case 4u: result = static_cast<u32>(gt::trunc_word(record->f8)); break;
    default: result = convert_double_to_int(game, bits(record->f8), record->value_high); break;
    }
    return result;
}

// Looks `key` up in the table at 0x08D68A94 and returns its tagged value as a 64-bit integer (floating values are converted).
// `low` / `high` are the default, returned when there is no entry or its type is not handled.
GT_FUNCTION(0x08B1DA9Cu, get_value_as_int64, DoubleWord, (Game &game, u32 key, u32, u32 low, u32 high)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08B1DA9C_slot> slot = find_node_by_path(game, &g_global_tree, key);
    if (slot == 0u) return pair(low, high);
    const Ptr<Object_08B1DA9C_entry> entry = slot->f0;
    if (entry == 0u) return pair(low, high);
    const u32 type = entry->type;
    if (type >= 6u) return pair(low, high);
    // The jump table of the original: the address of the case selects the conversion.
    switch (methods_08C93310[type]) {
    case 0x08B1DB04u: {
        const u32 value = bits(entry->value_low);
        return pair(value, static_cast<u32>(static_cast<s32>(value) >> 31));
    }
    case 0x08B1DB14u:
        return pair(bits(entry->value_low), 0u);
    case 0x08B1DB20u: {
        const u32 first = bits(entry->value_low);
        return pair(first, entry->fC);
    }
    case 0x08B1DB2Cu:
        return convert_float_to_uint64(game, entry->value_low);
    case 0x08B1DB40u: {
        const u32 first = bits(entry->value_low);
        return convert_double_to_uint64(game, first, entry->fC);
    }
    default:
        return pair(low, high);
    }
}

GT_FUNCTION(0x08B1DCB8u, init_or_destroy_static_node_2, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) push_static_node_onto_global_list(game, &g_static_node, &g_path_node, text_08CB5368, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority == 0xFFFFu) func_08B1DE1C(game);
}

// construct_empty_container_for_static_init with other constants:
GT_FUNCTION(0x08B1DD2Cu, func_08B1DD2C, Word, (Game &game, Ptr<Object_08B1DD2C> self)) {
    self->f4 = data_empty_container;
    self->f14 = 0u;
    self->f0 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    return data_empty_container;
}

// Constructor of an empty container.
GT_FUNCTION(0x08B1DD50u, construct_empty_container_for_static_init, Word, (Game &game, Ptr<Object_08B1DD50> self)) {
    self->f4 = data_empty_container;
    self->f14 = 0u;
    self->f0 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    return data_empty_container;
}

// the same as push_static_node_onto_global_list: fills the node and pushes it onto the global list at 0x08D68ADC
GT_FUNCTION(0x08B1DD74u, link_node_to_global_list, Word, (Game &game, Ptr<Object_08B1DD74> node, u32 first, u32 second, u32 third)) {
    constexpr u32 kListHead8ADC = &g_pending_node_list;
    node->f0 = third;
    node->f4 = second;
    node->f8 = first;
    node->fC = 0u;
    node->f10 = 0u;
    const u32 old_head = word(game, kListHead8ADC);
    node->next = old_head;
    put(game, kListHead8ADC, node);
    return old_head;
}

// fills the node and pushes it onto the global list at 0x08D68ADC (next at +0x14)
GT_FUNCTION(0x08B1DD9Cu, link_node_to_global_list_2, Word, (Game &game, Ptr<Object_08B1DD9C> node, u32 first, u32 second, u32 third)) {
    constexpr u32 kListHead8ADC = &g_pending_node_list;
    node->f0 = third;
    node->f4 = second;
    node->f8 = first;
    node->fC = 0u;
    node->f10 = 0u;
    const u32 old_head = word(game, kListHead8ADC);
    node->next = old_head;
    put(game, kListHead8ADC, node);
    return old_head;
}

// fills the node and pushes it onto the global list at 0x08D68ADC (next at +0x14)
GT_FUNCTION(0x08B1DDC4u, link_node_to_global_list_3, Word, (Game &game, Ptr<Object_08B1DDC4> node, u32 first, u32 second, u32 third)) {
    constexpr u32 kListHead8ADC = &g_pending_node_list;
    node->f0 = third;
    node->f4 = second;
    node->f8 = first;
    node->fC = 0u;
    node->f10 = 0u;
    const u32 old_head = word(game, kListHead8ADC);
    node->next = old_head;
    put(game, kListHead8ADC, node);
    return old_head;
}

// push_static_node_onto_global_list(node, first, second, third): fills node (third, second, first, 0, 0) and pushes it onto the global list at
// 0x08D68ADC (next at +0x14).
GT_FUNCTION(0x08B1DDECu, push_static_node_onto_global_list, Word, (Game &game, Ptr<Object_08B1DDEC> node, u32 first, u32 second, u32 third)) {
    constexpr u32 kListHead8ADC = &g_pending_node_list;
    node->f0 = third;
    node->f4 = second;
    node->f8 = first;
    node->fC = 0u;
    node->f10 = 0u;
    const u32 old_head = word(game, kListHead8ADC);
    node->next = old_head;
    put(game, kListHead8ADC, node);
    return old_head;
}

GT_FUNCTION(0x08B1DE14u, func_08B1DE14, Void, (Game &)) {
}

GT_FUNCTION(0x08B1DE1Cu, func_08B1DE1C, Void, (Game &)) {
}

// insert_pending_nodes_sorted(): takes the chain at 0x08D68ADC (the head cleared first) and runs insert_node_sorted_by_name on each node, its
// next pointer (+0x14) cleared before.
GT_FUNCTION(0x08B1DF7Cu, insert_pending_nodes_sorted, Void, (Game &game)) {
    Ptr<Object_08B1DE24> node = g_pending_node_list;
    g_pending_node_list = 0u;
    GT_FRAME(0x10u);
    while (node != 0u) {
        const Ptr<Object_08B1DE24> next = node->next;
        node->next = 0u;
        (void)insert_node_sorted_by_name(game, node);
        node = next;
    }
}

// Skips a leading slash of the path and passes it on with a global object.
GT_FUNCTION(0x08B1DFC0u, find_global_node_by_path, Word, (Game &game, Ptr<u8> path)) {
    const u32 slash = *path == 0x2Fu ? 1u : 0u;
    return find_node_by_path(game, pointer_cast<Object_08B1DEB4>(&g_path_node), address_of(path[slash]));
}

GT_FUNCTION(0x08B1DFE0u, get_global_value_by_path, Word, (Game &game, u32 path)) {
    GT_FRAME(0x10u);
    const Ptr<u32> found = find_global_node_by_path(game, path);
    return found != 0u ? u32(*found) : 0u;
}

GT_FUNCTION(0x08B1E00Cu, initialize_global_empty_container, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return construct_empty_container_for_static_init(game, &g_path_node);
    return 0xFFFFu;
}

GT_FUNCTION(0x08B1E0ECu, func_08B1E0EC, Word, (Game &game, Ptr<Object_08B1E0C0> self)) {
    self->method_table = methods_08CD9360;
    return methods_08CD9360;
}

GT_FUNCTION(0x08B1E0FCu, Class_08CD9360_destroy, Word, (Game &game, Ptr<Object_08B1E0C0> self)) {
    self->method_table = methods_08CD9360;
    return methods_08CD9360;
}

GT_FUNCTION(0x08B1E10Cu, Class_08CD9360_destroy_and_free, Void, (Game &game, Ptr<Object_08B1E0C0> self)) {
    self->method_table = methods_08CD9360;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B1E11Cu, func_08B1E11C, Word, (Game &game, Ptr<Object_08B1E11C> self)) {
    self->method_table = methods_08CD9370;
    return methods_08CD9370;
}

GT_FUNCTION(0x08B1E12Cu, Class_08CD9370_destroy, Word, (Game &game, Ptr<Object_08B1E11C> self)) {
    self->method_table = methods_08CD9370;
    return methods_08CD9370;
}

GT_FUNCTION(0x08B1E13Cu, Class_08CD9370_destroy_and_free, Void, (Game &game, Ptr<Object_08B1E11C> self)) {
    self->method_table = methods_08CD9370;
    operator_delete(game, self);
}

// apply_item_if_enabled(): fetch_item_and_apply() when the byte at 0x08D68AE0 is set.
GT_FUNCTION(0x08B1E1C0u, apply_item_if_enabled, Word, (Game &game, u32 object)) {
    constexpr u32 kFlag8AE0 = &g_items_enabled;
    const u32 value = u8_at(game, kFlag8AE0);
    if (value != 0u) return fetch_item_and_apply(game, object);
    return 0x08D70000u;
}

GT_FUNCTION(0x08B1E210u, func_08B1E210, Void, (Game &)) {
}

GT_FUNCTION(0x08B1E218u, func_08B1E218, Word, (Game &)) {
    return 0u;
}

// 0x08B1E220(wanted_word = a byte): walks the list at 0x08D773E8 (nodes {next, object}); for each object whose byte at +0x10 equals wanted_word & 0xFF it calls
// 0x08B1E14C(object).
GT_FUNCTION(0x08B1E220u, apply_items_of_kind, Void, (Game &game, u32 wanted_word)) {
    const u32 wanted = wanted_word & 0xFFu;
    GT_FRAME(0x10u);
    for (Ptr<Object_08B1E220_node> node = g_kind_items_list; node != 0u; node = node->next) {
        const Ptr<Object_08B1E220_object> object = node->f4;
        const u32 kind = object->kind;
        if (kind == wanted) fetch_item_and_apply(game, pointer_cast<Object_08B1E14C>(object));
    }
}

// apply_all_items(): apply_items_of_kind(1), apply_items_of_kind(0), byte 0x08D68AE0 = 1.
GT_FUNCTION(0x08B1E278u, apply_all_items, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        (void)apply_items_of_kind(game, 1u);
        (void)apply_items_of_kind(game, 0u);
    }
    g_items_enabled = 1u;
}

GT_FUNCTION(0x08B1E2A8u, func_08B1E2A8, Void, (Game &game)) {
    g_items_enabled = 0u;
}

// 0x08B1E2B4: 0x08B1E048(caller's name) and v0 = (v0 != 0) (`sltu v0, zero, v0`).
GT_FUNCTION(0x08B1E2B4u, has_object_named, Word, (Game &game, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    const u32 answer = find_object_by_name(game, name);
    return answer != 0u ? 1u : 0u;
}

// 0x08B1E43C (72 B): the global record at 0x08D68AE8 is passed to 0x08C4E874 with its word +8; then its links are reset and v0 = 0x08D68AEC.
GT_FUNCTION(0x08B1E43Cu, clear_global_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C4E874> record = pointer_cast<Object_08C4E874>(&g_string_tree);
    destroy_string_tree_subtree(game, record, record->subtree);
    const u32 list = &g_string_tree_end;
    record->f10 = list;
    record->f14 = 0u;
    record->fC = list;
    record->subtree = 0u;
    return list;
}

// Reads a string-like value through construct_string_from_c_string_2 and find_node_by_string_2 at the 0x08D68B00 table, releases the temporary
// (exchange_and_add, and func_08C74884 when the count drops to zero), and returns the value's +0x14 field (0 when the value is
// the table's end sentinel).
GT_FUNCTION(0x08B1E528u, get_value_by_name, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    gt_libc_page_heap_heap_lock(game, &g_string_tree_mutex);
    construct_string_from_c_string_2(game, &local_4, self, frame.at(1u));
    const Ptr<Object_08B5F174> found = find_node_by_string_2(game, &g_string_tree, pointer_cast<Object_08C4E950_1>(&local_4));
    const u32 data = local_4;
    const u32 representation = data - 0xCu;
    const Ptr<Object_08A5D460> result = found != &g_string_tree_end ? u32(found->entry.key) : 0u;
    if (representation != &g_empty_string_rep) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08C74884(game, representation);
    }
    gt_libc_page_heap_heap_unlock(game, &g_string_tree_mutex);
    return result;
}

// 0x08B1E5E8: v0 = parse_boolean_or_default(get_value_by_name(self), byte_word & 0xFF).
GT_FUNCTION(0x08B1E5E8u, get_bool_by_name, Word, (Game &game, u32 self, u32 byte_word)) {
    GT_FRAME(0x10u);
    const u32 byte = byte_word & 0xFFu;
    const Ptr<u8> inner = get_value_by_name(game, self);
    return parse_boolean_or_default(game, inner, byte);
}

// construct_hregexp_member with other constants:
GT_FUNCTION(0x08B1E960u, func_08B1E960, Word, (Game &game, Ptr<Object_08B1E960> self)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return 1u;
}

GT_FUNCTION(0x08B1E97Cu, construct_hregexp_member, Void, (Game &game, Ptr<Object_08B1E97C> self)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->buffer = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08B1EB40u, func_08B1EB40, Word, (Game &game, Ptr<Object_08B1EB40> self)) {
    const u32 old = self->f4;
    self->f4 = old + 1u;
    return old;
}

// Resets the object, then jumps to the routine that goes on.
GT_FUNCTION(0x08B1EC58u, func_08B1EC58, Word, (Game &game, Ptr<Object_08B1EC58> self, Ptr<u8> setting)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return rebuild_target_and_entry_table(game, pointer_cast<Object_08B1EB50>(self), setting);
}

// Clears the record fields and tail-calls rebuild_target_and_entry_table.
GT_FUNCTION(0x08B1EC74u, func_08B1EC74, Word, (Game &game, Ptr<Object_08B1EC74> self, Ptr<u8> setting)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return rebuild_target_and_entry_table(game, pointer_cast<Object_08B1EB50>(self), setting);
}

// Clears the record fields and tail-calls rebuild_target_and_entry_table.
GT_FUNCTION(0x08B1EC90u, func_08B1EC90, Word, (Game &game, Ptr<Object_08B1EC90> self, Ptr<u8> setting)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return rebuild_target_and_entry_table(game, pointer_cast<Object_08B1EB50>(self), setting);
}

// Clears the record fields and tail-calls rebuild_target_and_entry_table.
GT_FUNCTION(0x08B1ECACu, func_08B1ECAC, Word, (Game &game, Ptr<Object_08B1ECAC> self, Ptr<u8> setting)) {
    self->fD = 1u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    return rebuild_target_and_entry_table(game, pointer_cast<Object_08B1EB50>(self), setting);
}

// get_time_mixed_random() -> step_random_state(the object at 0x08D68B2C) + func_08C7A9F8().
GT_FUNCTION(0x08B1ECC8u, get_time_mixed_random, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 first = step_random_state(game, &g_08D68B2C);
    return first + platform::get_system_time_low(game);
}

// get_random_scaled_float(scale) -> convert_bits_to_unit_float(get_time_mixed_random()) * scale.
GT_FUNCTION(0x08B1ECFCu, get_random_scaled_float, Float, (Game &game, float scale)) {
    GT_FRAME(0x20u);
    const u32 source = get_time_mixed_random(game);
    const float value = convert_bits_to_unit_float(game, source);
    return hot::psp_mul(value, scale);
}

// init_static_magic_value with other constants:
GT_FUNCTION(0x08B1ED2Cu, init_static_magic_value_2, Word, (Game &game, u32 initialise, u32 priority)) {
    u32 result = 0xFFFFu;
    if (initialise == 1u) {
        result = 0x12340000u;
        if (priority == 0xFFFFu) {
            result = 0x12345678u;
            g_08D68B2C->random_state = 0x12345678u;
        }
    }
    return result;
}

// step_random_state(unsigned *state) -> hash(*state = *state * 17 + 17): a pseudo-random step.
GT_FUNCTION(0x08B1ED60u, step_random_state, Word, (Game &game, Ptr<Object_08B1ED60> self)) {
    const u32 next = self->random_state * 17u + 17u;
    self->random_state = next;
    return hash_word_crc32(game, next);
}

GT_FUNCTION(0x08B1EDD8u, func_08B1EDD8, Word, (Game &game, u32 state, u32 seed)) {
    return seed_mersenne_twister(game, state, seed);
}

GT_FUNCTION(0x08B1EDE0u, func_08B1EDE0, Word, (Game &game, u32 state, u32 seed)) {
    return seed_mersenne_twister(game, state, seed);
}

// get_next_twister_value(mt) -> the next tempered 32-bit Mersenne Twister output (state of 624 words, index at
// +0x9C0; regenerate_twister_state regenerates).
GT_FUNCTION(0x08B1EEF0u, get_next_twister_value, Word, (Game &game, Ptr<Object_08B1EDE8> mt)) {
    if (static_cast<s32>(mt->index) >= 624) {
        GT_FRAME(0x10u);
        (void)regenerate_twister_state(game, mt);
    }
    const u32 index = mt->index;
    u32 y = mt->state[index];
    mt->index = index + 1u;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680u;
    y ^= (y << 15) & 0xEFC60000u;
    y ^= y >> 18;
    return y;
}

// 0x08B1EF70 (f0 =): 0x08B1EEF0()'s word is taken as a float's bit pattern; a non-negative one is converted to float as it is, a negative one
// has the word shifted right by one with its lowest bit ORed back, converted and doubled, and the value is multiplied by the float whose bits
// are 0x2F800000.
GT_FUNCTION(0x08B1EF70u, get_random_unit_float, Float, (Game &game, Ptr<Object_08B1EDE8> mt)) {
    GT_FRAME(0x10u);
    // mt is still the caller's word at the jal
    const u32 raw = get_next_twister_value(game, mt);
    const u32 halved = (raw >> 1) | (raw & 0x1u);
    const bool negative = static_cast<s32>(raw) < 0;
    float converted = static_cast<float>(static_cast<s32>(negative ? halved : raw));
    if (negative) converted = converted + converted;
    return hot::psp_mul(converted, std::bit_cast<float>(0x2F800000u));
}

// linear interpolation from `start` to `end` by what get_random_unit_float returns for `source`
GT_FUNCTION(0x08B1EFBCu, get_random_float_in_range_2, Float, (Game &game, Ptr<Object_08B1EDE8> source, float start, float end)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    local_14 = bits_of(0.0f);
    local_10 = bits_of(0.0f);
    const float fraction = get_random_unit_float(game, source);
    const float span = end - start;
    return start + hot::psp_mul(span, fraction);
}

// convert_bits_to_unit_float(bits) -> bits / 2^32 as a float in [0, 1) (built from the leading-zero count:
// exponent 0x7E - clz, the bits after the leading 1 as mantissa); 0.0 for 0.
GT_FUNCTION(0x08B1EFF8u, convert_bits_to_unit_float, Float, (Game &, u32 bits)) {
    const u32 exponent = 0x7Eu - static_cast<u32>(std::countl_zero(bits));
    const u32 mantissa = (bits << ((0u - exponent) & 31u)) >> 9;
    const u32 result = bits == 0u ? 0u : (exponent << 23) | mantissa;
    return std::bit_cast<float>(result);
}

GT_FUNCTION(0x08B1F028u, get_instance_with_methods_08, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_instance_08_is_ready);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_instance_08_is_ready)) != 0u) {
            if (true) put8(game, &g_instance_08_init_flag, static_cast<u8>(1u));
            else g_instance_08_init_flag = 1u;
            g_methods_instance_1 = methods_08CD9438;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_instance_08_is_ready));
            (void)libc_atexit(game, 0x08B1F118u);
        }
    }
    return &g_methods_instance_1;
}

// call_instance_first_method: the object from the call is dispatched: its vtable slot 0x08 is tail-called with the object.
GT_FUNCTION(0x08B1F0A0u, call_instance_first_method, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_instance_with_methods_08(game);
    }
    const u32 target = Ptr<Object_08B1F0A0_object>(object)->f0->f8;
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

// call_instance_first_method with other constants:
GT_FUNCTION(0x08B1F0C8u, call_instance_second_method, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_instance_with_methods_08(game);
    }
    const u32 target = Ptr<Object_08B1F0C8_object>(object)->f0->fC;
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

GT_FUNCTION(0x08B1F0F0u, call_instance_third_method, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_instance_with_methods_08(game);
    }
    const u32 target = Ptr<Object_08B1F0F0_object>(object)->f0->f10;
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

GT_FUNCTION(0x08B1F118u, func_08B1F118, Word, (Game &game)) {
    g_methods_instance_1 = methods_08CD9460;
    return methods_08CD9460;
}

GT_FUNCTION(0x08B1F12Cu, call_listed_objects_slot_c, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08B1F12C_node> node = g_listed_objects; node != 0u; node = node->next) {
            const Ptr<Object_08B1F12C_object> object = node->f4;
            call_pointer(game, object->method_table->fC, {object});
        }
    }
}

GT_FUNCTION(0x08B1F178u, call_listed_objects_slot_8, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08B1F178_node> node = g_listed_objects; node != 0u; node = node->next) {
        const Ptr<Object_08B1F178_object> object = node->f4;
        (void)call_pointer(game, object->f0->f8, {object});
    }
}

// 0x08B1F2B8 (a0 = object): loops: current = 0x08B1F67C(object + 0x10, &out); length = 0x08B1F4DC(current); a failed
// 0x08B1F4F4(object + 0x10, current, out) retries; a zero length answers 0; a failed 0x08B1F5DC(object + 0x10, current, length, out, out + 1)
// retries; next = 0x08B1F67C(object, &out) and, when it is the same entry as current, 0x08B1F5DC(object, next, length, out, out + 1);
// a current that is not the end marker (object + 0x20) answers current, else 0x08B1F1C4(object) and again.
GT_FUNCTION(0x08B1F2B8u, pop_node_lock_free, Word, (Game &game, Ptr<Object_08B1F1C4> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B1F67C_1, local_0, 0u);
    const Ptr<Object_08B1F1C4> list = self + 0x10u;
    const u32 end_marker = self + 0x20u;
    Ptr<Object_08B19FF4> current = 0u;
    for (;;) {
        current = get_pair(game, list, &local_0);
        const u32 length = func_08B1F4DC(game, pointer_cast<Object_08B1F4DC>(current));
        const u32 found = is_pair_equal(game, list, current, local_0.slot);
        if ((found & 0xFFu) == 0u) continue;
        if (length == 0u) {
            current = 0u;
            break;
        }
        const u32 offset = local_0.slot;
        const u32 done = compare_and_swap_pair(game, list, current, length, offset, offset + 1u);
        if ((done & 0xFFu) == 0u) continue;
        const u32 next = get_pair(game, self, &local_0);
        if (current == next) {
            const u32 next_offset = local_0.slot;
            compare_and_swap_pair(game, self, next, length, next_offset, next_offset + 1u);
        }
        if (current != end_marker) break;
        enqueue_node_lock_free(game, self, current);
    }
    return current;
}

// check_pair_zero_until_equal(x) -> whether func_08B1F4DC(...) was 0 at the end: repeats get_pair(x, &out), func_08B1F4DC(.), is_pair_equal(x, ., out)
// until the last returns 1.
GT_FUNCTION(0x08B1F3A8u, check_pair_zero_until_equal, Word, (Game &game, Ptr<Object_08B1F1C4> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B1F67C_1, local_0, 0u);
    u32 second;
    u32 done;
    do {
        const u32 first = get_pair(game, x, &local_0);
        second = func_08B1F4DC(game, first);
        done = is_pair_equal(game, x, first, local_0.slot);
    } while (((done ^ 1u) & 255u) != 0u);
    return second < 1u ? 1u : 0u;
}

// 0x08B1F414 (a0 = this): two embedded self-pointers and two calls to 0x08B34DA8 on this+8 and this+0x18, then
// this+0x20 = this+0x24 = 0 and a tail call 0x08B34DA8 on this+0x28. v0 = this+0x10 from before the second call.
GT_FUNCTION(0x08B1F414u, func_08B1F414, Void, (Game &game, Ptr<Object_08B1F414> self)) {
    GT_FRAME(0x10u);
    self->f0 = self + 0x20u;
    self->f4 = 0u;
    func_08B34DA8(game, address_of(self->f8));
      // addiu v0, s0, 0x10
    self->f10 = self + 0x20u;
    self->f14 = 0u;
    func_08B34DA8(game, address_of(self->f18));
    self->f20 = 0u;
    self->f24 = 0u;
    frame.close();
    func_08B34DA8(game, address_of(self->f28));
}

// construct_member_after_recursive_lock_reset(this): +0x0 = this + 0x20, +0x4 = 0, func_08B34DA8(+0x8); +0x10 = this + 0x20, +0x14 = 0,
// func_08B34DA8(+0x18); +0x20 = +0x24 = 0, then func_08B34DA8(+0x28) (tail call).
GT_FUNCTION(0x08B1F478u, construct_member_after_recursive_lock_reset, Void, (Game &game, Ptr<Object_08B1F478> self)) {
    const Ptr<Object_08B1F478_end> end = address_of(self->f20);
    self->f0 = end;
    self->f4 = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_08B34DA8(game, address_of(self->f8));
        self->f10 = end;
        self->f14 = 0u;
        (void)func_08B34DA8(game, address_of(self->f18));
    }
    self->f20.f0 = 0u;
    end->f4 = 0u;
    func_08B34DA8(game, address_of(self->f28));
}

GT_FUNCTION(0x08B1F4DCu, func_08B1F4DC, Word, (Game &game, Ptr<Object_08B1F4DC> self)) {
    return self->f0;
}

GT_FUNCTION(0x08B1F4E8u, func_08B1F4E8, Word, (Game &game, Ptr<Object_08B19FF4> self)) {
    return self->f4;
}

// 0x08B1F56C (a0 = object, a1 = key, a2 = value): 0x08B34D40(a0+8, a1, a2, a3); when word(a0) == a1: word(a0+4) = a2
// and the answer is 1. Then 0x08B34D80(a0+8). v0 = answer (0 otherwise).
GT_FUNCTION(0x08B1F56Cu, set_value_if_key_matches, Word, (Game &game, Ptr<Object_08B1F56C> self, u32 wanted, u32 value)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        enter_critical_section(game, address_of(self->critical_section));
        if (self->f0 == wanted) {
            self->f4 = value;
            result = 1u;
        }
        leave_critical_section(game, address_of(self->critical_section));
    }
    return result;
}

// exchange_pair: the record at a0+8 is refreshed around the two calls; the old word +0 is returned, the old word +4 goes to a3.
GT_FUNCTION(0x08B1F730u, exchange_pair, Word, (Game &game, Ptr<Object_08B1F730> self, u32 value, u32 paired_value, Ptr<Object_08B1F730_3> out)) {
    GT_FRAME(0x20u);
    const u32 inner = self + 8u;
    enter_critical_section(game, inner);
    const u32 first = self->f0;
    const u32 second = self->f4;
    out->f0 = second;
    self->f0 = value;
    self->f4 = paired_value;
    leave_critical_section(game, inner);
    return first;
}

// Constructors over a base: Class_08CD9488_construct (func_08B1FD44, vtable, then LightMutex_create(this + 0xC)),
// Class_08CD77F0_construct (Class_08CD7798_construct_2, vtable, then render::reset_textured_picture(this + 0x2C)).
GT_FUNCTION(0x08B1F810u, Class_08CD9488_construct, Void, (Game &game, Ptr<Object_08B1F810> self)) {
    constexpr u32 kVtable9488 = methods_08CD9488;
    {
        GT_FRAME(0x10u);
        (void)func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    }
    self->f0 = kVtable9488;
    LightMutex_create(game, address_of(self->light_mutex));
}

// 0x08B1F844: base constructor, vtable 0x08CD9488 at +0, tail LightMutex_create(this + 0xC).
GT_FUNCTION(0x08B1F844u, Class_08CD9488_construct_2, Word, (Game &game, Ptr<Object_08B1F844> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    self->method_table = methods_08CD9488;
    frame.close();
    return LightMutex_create(game, address_of(self->light_mutex));
}

GT_FUNCTION(0x08B1F878u, destroy_class_base_with_light_mutex, Word, (Game &game, Ptr<Object_08B1F844> self)) {
    self->method_table = methods_08CD9488;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0xCu);
    }
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08B1F8B0u, Class_08CD9488_destroy, Word, (Game &game, Ptr<Object_08B1F844> self)) {
    self->method_table = methods_08CD9488;
    {
        GT_FRAME(0x10u);
        LightMutex_delete_mutex(game, self + 0xCu);
    }
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

// ---- 0x08B1F8E8: vtable 0x08CD9488; member 0x08B28DC4(this + 0xC); 0x08B1FD74(this); tail 0x08B64654(this). ----
GT_FUNCTION(0x08B1F8E8u, Class_08CD9488_destroy_and_free, Void, (Game &game, Ptr<Object_08B1F844> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9488;
        LightMutex_delete_mutex(game, self + 0xCu);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

// The member at this+0xC is passed to the first call and tail-called; this is passed to the second.
GT_FUNCTION(0x08B1F928u, run_under_lock, Word, (Game &game, Ptr<Object_08B1F928> self)) {
    const u32 member = self + 0xCu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, member);
        func_08B1FDA4(game, self);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, member));
}

GT_FUNCTION(0x08B1F968u, count_nodes_locked, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0xCu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = count_linked_list_nodes_unlocked(game, pointer_cast<Object_08B1FDB0>(Ptr<Object_08B1F968>(self)));
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Locked calls: append_node_locked_2 / remove_node_locked(this, x) -> append_node_to_doubly_linked_list / remove_node(this, x) under
// the mutex at +0xC; destroy_nodes_of_class_locked(this, x) -> destroy_nodes_of_class(this + 0x18, x) under the one at +0x20.
GT_FUNCTION(0x08B1F9B4u, append_node_locked_2, Word, (Game &game, u32 self, Ptr<Object_0886B5A4> node)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0xCu);
        append_node_to_doubly_linked_list(game, self + 0x0u, node);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0xCu));
}

// insert_node_before_locked(this, a, b): insert_node_before_2(this, a, b) under the lock +0xC.
GT_FUNCTION(0x08B1FA04u, insert_node_before_locked, Void, (Game &game, Ptr<Object_08ABFDD0> self, Ptr<Object_08B1FA04_1> before, Ptr<Object_0886B5A4> node)) {
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, self + 12u);
        (void)insert_node_before_2(game, pointer_cast<Object_08B1FC10>(self), pointer_cast<Object_0886B5A4>(before), node);
    }
    gt_libc_page_heap_heap_unlock(game, self + 12u);
}

GT_FUNCTION(0x08B1FA64u, remove_node_locked, Void, (Game &game, u32 self, Ptr<Object_0886B5A4> node)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0xCu);
        remove_node(game, self + 0x0u, pointer_cast<Object_08B1FC48_1>(node));
    }
    gt_libc_page_heap_heap_unlock(game, self + 0xCu);
}

// 0x08B1FAB4: call 0x08B344E0(this+0xC), call 0x08B1FC78(this, a1, a2), then tail call 0x08B3457C(this+0xC).
GT_FUNCTION(0x08B1FAB4u, unlink_node_range_locked, Word, (Game &game, Ptr<Object_08B1FAB4> self, Ptr<Object_08B1FAB4_1> a1, Ptr<Object_08B1FAB4_2> a2)) {
    const u32 inner = self + 0xCu;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, inner);
        unlink_node_range(game, self, a1, a2);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, inner));
}

GT_FUNCTION(0x08B1FB14u, pop_front_node_locked, Word, (Game &game, Ptr<Object_08B1FB14> self)) {
    const u32 lock = self + 0xCu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = pop_front_node(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

GT_FUNCTION(0x08B1FB60u, pop_back_node_locked, Word, (Game &game, Ptr<Object_08B1FB60> self)) {
    const u32 lock = self + 0xCu;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = pop_back_node(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// is_node_in_list(this, node) -> whether `node` is on the chain (next at +0x8) that starts at the pointer +0x4.
GT_FUNCTION(0x08B1FBACu, is_node_in_list, Word, (Game &game, Ptr<Object_08B1FBAC> self, Ptr<Object_0886B5A4> wanted)) {
    if (wanted == 0u) return 0u;
    for (Ptr<Object_08B1FBAC_node> node = self->f4; node != 0u; node = node->next) {
        if (node == wanted) {
            return 1u;
        }
    }
    return 0u;
}

// append_node_to_doubly_linked_list(list, node): appends node to a doubly linked list (head +0x4, tail +0x8; node prev +0x4,
// next +0x8).
GT_FUNCTION(0x08B1FBECu, append_node_to_doubly_linked_list, Word, (Game &game, Ptr<Object_08B1F928> list, Ptr<Object_0886B5A4> node)) {
    node->next = 0u;
    node->prev = list->tail;
    const Ptr<Object_0886B5A4> tail = list->tail;
    if (tail == 0u) list->head = node;
    else tail->next = node;
    list->tail = node;
    return tail;
}

// remove_node(list, node): unlinks node from the doubly linked list of append_node_to_doubly_linked_list.
GT_FUNCTION(0x08B1FC48u, remove_node, Void, (Game &game, Ptr<Object_08B1FC48> list, Ptr<Object_08B1FC48_1> node)) {
    const Ptr<Object_08B1FC48_prev> prev = node->prev;
    const Ptr<Object_08B1FC48_next> next = node->next;
    if (prev != 0u) prev->next = next;
    else list->head = next;
    if (next == 0u) list->f8 = prev;
    else next->prev = prev;
    node->next = 0u;
    node->prev = 0u;
}

// 0x08B1FC78 (a0 = a list head, a1 and a2 = two nodes): splices the node at a1's +4 out of the chain through +8 and the
// node at a2's +8 out of the chain through +4, then clears both; v0 = the word at a2 + 8.
GT_FUNCTION(0x08B1FC78u, unlink_node_range, Void, (Game &game, Ptr<Object_08B1FAB4> head, Ptr<Object_08B1FAB4_1> first, Ptr<Object_08B1FAB4_2> second)) {
    const Ptr<Object_08B1FC78_first_link> first_link = first->f4;
    Ptr<Object_08B1FC78_first_successor> first_successor = 0u;
    if (first_link != 0u) first_successor = first_link->next;
    const Ptr<Object_08B1FC78_second_link> second_link = second->f8;
    Ptr<Object_08B1FC78_second_successor> second_successor = 0u;
    if (second_link != 0u) second_successor = second_link->prev;
    if (first_link == 0u) {
        head->f4 = second_successor;
    } else if (first_successor != 0u) {
        first_successor->prev = second_successor;
    }
    if (second_link == 0u) {
        head->f8 = first_successor;
    } else if (second_successor != 0u) {
        second_successor->next = first_successor;
    }
    first->f4 = 0u;
    second->f8 = 0u;
}

// remove_node_if_present(a, b) -> whether is_node_in_list(a, b) held (then remove_node(a, b)).
GT_FUNCTION(0x08B1FCD4u, remove_node_if_present, Word, (Game &game, u32 a, Ptr<Object_0886B5A4> b)) {
    GT_FRAME(0x10u);
    const u32 found = is_node_in_list(game, pointer_cast<Object_08B1FBAC>(Ptr<Object_08B1F7B4>(a)), b);
    if (found != 0u) (void)remove_node(game, pointer_cast<Object_08B1FC48>(Ptr<Object_08B1F7B4>(a)), pointer_cast<Object_08B1FC48_1>(b));
    return found != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08B1FD24u, func_08B1FD24, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08B1FD24_1> value)) {
    self->f0 = value;
    self->next = 0u;
    self->prev = 0u;
}

// func_08ABF6E0 with other constants:
GT_FUNCTION(0x08B1FD34u, func_08B1FD34, Void, (Game &game, Ptr<Object_08B1FD34> self, u32 value)) {
    self->f0 = value;
    self->f8 = 0u;
    self->f4 = 0u;
}

// Constructors and initialisers: func_08B1FD44 (vtable, two cleared words), clear_contact_record, reset_08
// and reset_fields_and_records (cleared fields; the last then clear_three_records_and_return(this + 0x24, 0)), func_08973CC4 (the
// byte at +0x14 = 1).
GT_FUNCTION(0x08B1FD44u, func_08B1FD44, Void, (Game &game, Ptr<Object_08B1FD44> self)) {
    constexpr u32 kVtable9498 = methods_08CD9498;
    {
        self->method_table = kVtable9498;
    }
    self->f8 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x08B1FD5Cu, func_08B1FD5C, Word, (Game &game, Ptr<Object_08B1F928> self)) {
    self->method_table = methods_08CD9498;
    self->tail = 0u;
    self->head = 0u;
    return methods_08CD9498;
}

GT_FUNCTION(0x08B1FD74u, func_08B1FD74, Word, (Game &game, Ptr<Object_08B1F928> self)) {
    self->method_table = methods_08CD9498;
    return methods_08CD9498;
}

GT_FUNCTION(0x08B1FD84u, Class_08CD9498_destroy, Word, (Game &game, Ptr<Object_08B1F928> self)) {
    self->method_table = methods_08CD9498;
    return methods_08CD9498;
}

GT_FUNCTION(0x08B1FD94u, Class_08CD9498_destroy_and_free, Void, (Game &game, Ptr<Object_08B1F928> self)) {
    self->method_table = methods_08CD9498;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B1FDA4u, func_08B1FDA4, Void, (Game &game, Ptr<Object_08B1F928> self)) {
    self->tail = 0u;
    self->head = 0u;
}

// Counts the nodes of the chain that starts at *(self + 4), linked through +8.
GT_FUNCTION(0x08B1FDB0u, count_linked_list_nodes_unlocked, Word, (Game &game, Ptr<Object_08B1FDB0> self)) {
    Ptr<Object_08B1FDB0_node> node = self->head;
    u32 count = 0u;
    while (node != 0u) {
        node = node->next;
        ++count;
    }
    return count;
}

// 0x08B1FE38: the node at self's +4 and then target_index times the word at +8 of each node — a singly linked list walk that
// returns the node reached (0 when the list ends first; target_index = 0 returns the head). A null head returns 0 at once.
GT_FUNCTION(0x08B1FE38u, get_node_at_index_2, Word, (Game &game, Ptr<Object_08B1FE38> self, u32 target_index)) {
    Ptr<Object_08B1FE38_result> node = self->f4;
    if (node == 0u) {
        return 0u;
    }
    if (target_index == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = node->f8;
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (target_index == index) {
            return node;
        }
    }
}

GT_FUNCTION(0x08B1FE78u, get_node_at_index_3, Word, (Game &game, Ptr<Object_08B1FE78> self, u32 target_index)) {
    Ptr<Object_08B1FE78_result> node = self->head;
    if (node == 0u) {
        return 0u;
    }
    if (target_index == 0u) {
        return node;
    }
    u32 index = 0u;
    for (;;) {
        node = node->next;
        if (node == 0u) {
            return 0u;
        }
        ++index;
        if (target_index == index) {
            return node;
        }
    }
}

// Class_08CCE030_construct(this): vtable 0x08CCE030, +0x4 = -1, +0x8..+0x10 cleared, and two 256-byte tables copied
// in (0x08C9344C to +0x14, 0x08C9334C to +0x118), each followed by a cleared word.
GT_FUNCTION(0x08B1FEB8u, Class_08CCE030_construct, Void, (Game &game, Ptr<Object_08B1FEB8> self)) {
    self->method_table = methods_08CCE030;
    self->f4 = 0xFFFFFFFFu;
    self->bits = 0u;
    self->fC = 0u;
    self->wait = 0u;
    for (u32 i = 0; i < 256u; i += 4u) put(game, self + 20u + i, word(game, data_08C9344C + i));
    self->f114 = 0u;
    for (u32 i = 0; i < 256u; i += 4u) put(game, self + 280u + i, word(game, data_08C9334C + i));
    self->f218 = 0u;
}

// Class_08CCE030_construct with other constants:
GT_FUNCTION(0x08B1FF60u, Class_08CCE030_construct_2, Void, (Game &game, Ptr<Object_08B1FEB8> self)) {
    self->method_table = methods_08CCE030;
    self->f4 = 0xFFFFFFFFu;
    self->bits = 0u;
    self->fC = 0u;
    self->wait = 0u;
    for (u32 i = 0; i < 256u; i += 4u) put(game, self + 20u + i, word(game, data_08C9344C + i));
    self->f114 = 0u;
    for (u32 i = 0; i < 256u; i += 4u) put(game, self + 280u + i, word(game, data_08C9334C + i));
    self->f218 = 0u;
}

// Looks `key` up in the table at 0x08D68A94 and returns its tagged value as a float; `fallback` when there is no entry or its type
// is another one.
GT_FUNCTION(0x08B1DB70u, get_float_by_path, Float, (Game &game, u32 key, float fallback)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B1DA9C_slot> slot = find_node_by_path(game, &g_global_tree, key);
    if (slot == 0u) return fallback;
    const Ptr<Object_08B1DA9C_entry> entry = slot->f0;
    if (entry == 0u) return fallback;
    const u32 low = bits(entry->value_low), high = entry->fC;
    switch (entry->type) {
    case 0u: return static_cast<float>(signed_of(low));
    case 1u: {
        if (signed_of(low) >= 0) return static_cast<float>(signed_of(low));
        const float half = static_cast<float>(signed_of((low >> 1) | (low & 1u)));
        return half + half;
    }
    case 2u: return convert_int64_to_float(game, low, high);
    case 3u: {
        if (signed_of(compare_signed_int64(game, low, high, 0u, 0u)) > 0) return convert_int64_to_float(game, low, high);
        const float half = convert_int64_to_float(game, (low & 1u) | (high << 31) | (low >> 1), high >> 1);
        return half + half;
    }
    case 4u: return entry->value_low;
    case 5u: return double_to_float(game, low, high);
    default: return fallback;
    }
}

} // namespace gt::game
