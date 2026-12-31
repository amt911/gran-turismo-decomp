// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 vcall(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table); return call_pointer(game, function, arguments).v0;
}

u32 atomic_dec(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old;
}

void release(Game &game, u32 counted) {
    if (counted == 0u) return;
    if (atomic_dec(game, counted + 4u) != 1u) return;
    vcall(game, counted, 8u, {counted});
    if (atomic_dec(game, counted + 8u) != 1u) return;
    vcall(game, counted, 0xCu, {counted});
}

void copy_words(Runtime &rt, u32 destination, u32 source, u32 count) {
    for (u32 i = 0; i < count; ++i) put(rt, destination + 4u * i, word(rt, source + 4u * i));
}

struct Record {
    u32 w[15]{};
    u8 b10{}, b11{};
    u32 begin{}, end{}, capacity{}, tail{};
};

void load_record(Runtime &rt, Record &r, u32 at) {
    for (u32 i = 0; i < 15u; ++i)
        if (i != 4u) r.w[i] = word(rt, at + 4u * i);
    r.b10 = u8_at(rt, at + 0x10u);
    r.b11 = u8_at(rt, at + 0x11u);
}

void store_record(Runtime &rt, const Record &r, u32 at) {
    for (u32 i = 0; i < 15u; ++i)
        if (i != 4u) put(rt, at + 4u * i, r.w[i]);
    put8(rt, at + 0x10u, r.b10);
    put8(rt, at + 0x11u, r.b11);
}

void assign_count(Game &game, u32 slot, u32 count) {
    if (count == word(game, slot)) return;
    if (count != 0u) {
                         u32 address = count + 4u;
                         put(game, address, word(game, address) + 1u);
                     }
    release(game, word(game, slot));
    put(game, slot, count);
}

} // namespace

// 0x088D9588 (a0 = object, flag_word = a flag byte): the 64-bit deadline at +0x710/+0x714 is computed by 0x088D9C24 from the clock at
// +0x90/+0x94 when it is not set yet (a clear flag then returns 0). While the clock (+0x94 signed high word, +0x90 low) is before the
// deadline: returns 0, or, from the waiting loop, polls 0x08B1A844 (non-zero ends the wait) and sleeps 0x2710 through 0x08B2E2B8.
// Past the deadline the shared pairs at +0x678/+0x67C, +0x680/+0x684, +0x688/+0x68C, +0x690/+0x694 are reset to {0, 0}
// (releasing the old counted blocks), 0x08B90024/0x08B8FE44/0x08B35254 run on the member at +0x698, the deadline is cleared and v0 = 1.
GT_FUNCTION(0x088D9588u, reset_shared_members_after_deadline, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    GT_FRAME(0x50u);
    const u32 flag = flag_word & 0xFFu;
    const u32 deadline_low = word(game, self + 0x710u);
    const u32 deadline_high = word(game, self + 0x714u);
    bool wait = false;
    if ((deadline_low | deadline_high) != 0u) {
        const u32 high = self->timestamp_high;
        if (static_cast<s32>(high) < static_cast<s32>(deadline_high)) {
            return 0u;
        }
        const u32 low = self->timestamp_low;
        if (high == deadline_high && low < deadline_low) {
            return 0u;
        }
    } else {
        const u64 target = func_088D9C24(game, self, flag_word, self->timestamp_low, self->timestamp_high);
        high_word_before(game, static_cast<u32>(target >> 32));
        put(game, self + 0x710u, static_cast<u32>(target));
        put(game, self + 0x714u, static_cast<u32>(target >> 32));
        if (flag == 0u) {
            return 0u;
        }
        const u32 high = self->timestamp_high;
        const u32 low = self->timestamp_low;
        wait = static_cast<s32>(high) < static_cast<s32>(static_cast<u32>(target >> 32)) || (high == static_cast<u32>(target >> 32) && low < static_cast<u32>(target));
    }
    while (wait) {
        if (query_exit_game_flag(game) != 0u) break;
        sleep_microseconds(game, 0x2710u);
        const u32 high_target = word(game, self + 0x714u);
        const u32 high = self->timestamp_high;
        const u32 low_target = word(game, self + 0x710u);
        const u32 low = self->timestamp_low;
        if (static_cast<s32>(high) < static_cast<s32>(high_target)) continue;
        if (high != high_target) break;
        if (low < low_target) continue;
        break;
    }
    // reset the shared members: the temporaries on the frame stay zero, so every assignment stores {0, 0}
    const Ptr<Object_088D9588_members> members = self + 0x678u;
    const Ptr<Object_088D8918_holder> old_block = word(game, self + 0x67Cu);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, frame.at(offset), 0u);
    put(game, self + 0x678u, 0u);
    release(game, old_block);
    put(game, self + 0x67Cu, 0u);
    members->f8 = word(game, frame.at(0xCu));
    assign_count(game, members + 0xCu, word(game, frame.at(0x10u)));
    members->f10 = word(game, frame.at(0x14u));
    assign_count(game, members + 0x14u, word(game, frame.at(0x18u)));
    members->f18 = word(game, frame.at(0x1Cu));
    assign_count(game, members + 0x1Cu, word(game, frame.at(0x20u)));
    assign_shared_entry_vector(game, address_of(members->f20), frame.at(0x24u));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x24u)), word(game, frame.at(0x28u)), frame.at(0u));
    const u32 text = word(game, frame.at(0x24u));
    if (text != 0u) gt_libc_free(game, text);
    release(game, word(game, frame.at(0x20u)));
    release(game, word(game, frame.at(0x18u)));
    release(game, word(game, frame.at(0x10u)));
    release(game, word(game, frame.at(8u)));
    put(game, self + 0x710u, 0u);
    put(game, self + 0x714u, 0u);
    return 1u;
}

// 0x08C178B0 (a0 = first, a1 = last, a2 = key record): while more than one 0x2C-byte element is left, builds three copies of the
// key record (each with its own copy of the vector at +0x3C), moves the last element's pair into the first position's data
// (an element copy: the pair at +0/+4, the 16-byte blocks at +8 and +0x18 when they differ, the word at +0x28) and calls the
// sift 0x08C174D4(first, 0, count, saved last element at sp+8, key copy at sp+0x34), then frees the copies. v0 = 1.
GT_FUNCTION(0x08C178B0u, sort_heap_entries, Void, (Game &game, Ptr<Object_08A15800_1> first, u32 last_end, Ptr<Object_08C178B0_2> key)) {
    GT_FRAME(0x190u);
    u32 span = last_end - first;       // sp+0x124
    u32 span_less_one = span - 0x2Cu;  // sp+0x120
    u32 last_word = last_end - 4u;     // s4: one past the last element's final word
    const u32 saved_b = frame.at(8u);
    const u32 saved_a = frame.at(0x34u);
    // the element count: (span / 4) * 0xBA2E8BA3 is span / 44 for a whole number of elements
    while (static_cast<s32>((static_cast<u32>(static_cast<s32>(span) >> 2)) * 0xBA2E8BA3u) >= 2) {
        Record copy_one;
        load_record(game, copy_one, key);
        const Ptr<Object_08C15F9C> key_begin = key->key_begin;
        const u32 key_end = key->key_end;
        const u32 alloc_size = (key_end - key_begin) & ~0xFu;
        last_end -= 0x2Cu;
        const Ptr<Object_08A15800_1> element = last_end;
        const u32 block_one = allocate_memory(game, alloc_size, 4u);
        copy_one.begin = block_one;
        copy_one.capacity = block_one + alloc_size;
        copy_one.end = block_one;
        copy_one.end = copy_block_range(game, key->key_begin, key->key_end, block_one);
        copy_one.tail = key->tail;
        // the last element's data, read before it is overwritten
        const u32 last_first = word(game, last_word - 0x28u);
        const u32 last_second = word(game, last_word - 0x24u);
        const u32 last_final = Ptr<Object_08C178B0_last_word>(last_word)->f0;
        u32 last_blocks[8];
        for (u32 i = 0; i < 4u; ++i) last_blocks[i] = bits(element->f8[i]);
        for (u32 i = 0; i < 4u; ++i) last_blocks[4u + i] = bits(element->f18[i]);
        Record copy_two = copy_one;
        {
            Ptr<Object_08C15F9C> begin_given = copy_one.begin;
            u32 end_given = copy_one.end;
            u32 tag = frame.at(4u);
            u32 & out_begin = copy_two.begin;
            u32 & out_end = copy_two.end;
            u32 & out_capacity = copy_two.capacity;
            const u32 size = (end_given - begin_given) & ~0xFu;
            const u32 block = allocate_memory(game, size, 4u);
            out_begin = block;
            out_capacity = block + size;
            out_end = block;
            out_end = copy_block_range(game, begin_given, end_given, block);
        }
        copy_two.tail = copy_one.tail;
        // element copy first -> last
        put(game, last_word - 0x28u, first->owner);
        put(game, last_word - 0x24u, first->first_key);
        if (element + 8u != first + 8u) copy_words(game, element + 8u, first + 8u, 4u);
        if (element + 0x18u != first + 0x18u) copy_words(game, element + 0x18u, first + 0x18u, 4u);
        Ptr<Object_08C178B0_last_word>(last_word)->f0 = first->signed_key;
        // the saved last element at sp+8, the key copy at sp+0x34
        const u32 count = (static_cast<u32>(static_cast<s32>(span_less_one) >> 2)) * 0xBA2E8BA3u;
        put(game, saved_b + 0u, last_first);
        put(game, saved_b + 4u, last_second);
        for (u32 i = 0; i < 8u; ++i) put(game, saved_b + 8u + 4u * i, last_blocks[i]);
        put(game, saved_b + 0x28u, last_final);
        store_record(game, copy_two, saved_a);
        Record copy_three = copy_two;
        const u32 size_three = (copy_two.end - copy_two.begin) & ~0xFu;
        const u32 block_three = allocate_memory(game, size_three, 4u);
        copy_three.begin = block_three;
        copy_three.capacity = block_three + size_three;
        copy_three.end = block_three;
        copy_three.end = copy_block_range(game, copy_two.begin, copy_two.end, block_three);
        put(game, saved_a + 0x3Cu, copy_three.begin);
        put(game, saved_a + 0x40u, copy_three.end);
        put(game, saved_a + 0x44u, copy_three.capacity);
        put(game, saved_a + 0x48u, copy_two.tail);
        sift_heap_entry(game, first, 0u, count, saved_b, saved_a);
        {
            u32 begin = word(game, saved_a + 0x3Cu);
            u32 end = word(game, saved_a + 0x40u);
            u32 capacity = word(game, saved_a + 0x44u);
            u32 tag = frame.at(2u);
            func_08BF5B28(game, begin, end);
            if (begin != 0u) free_memory(game, begin);
        }
        {
            u32 begin_given = copy_two.begin;
            u32 end_given = copy_two.end;
            u32 capacity_given = copy_two.capacity;
            u32 tag = frame.at(1u);
            func_08BF5B28(game, begin_given, end_given);
            if (begin_given != 0u) free_memory(game, begin_given);
        }
        {
            u32 begin_given = copy_one.begin;
            u32 end_given = copy_one.end;
            u32 capacity_given = copy_one.capacity;
            u32 tag = frame.at(0u);
            func_08BF5B28(game, begin_given, end_given);
            if (begin_given != 0u) free_memory(game, begin_given);
        }
        span -= 0x2Cu;
        span_less_one -= 0x2Cu;
        last_word -= 0x2Cu;
    }
}

} // namespace gt::game
