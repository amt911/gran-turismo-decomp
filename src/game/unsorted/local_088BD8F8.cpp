// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// 0x088EDD5C: queues the request (a1 = the first word, a2 = the 28-byte payload) in the four-slot ring of the object a0 (slots of 0x28 bytes from +4, the
// next index in +0x4F0, the lock word at +0x4E8): it waits for the lock to be free (0 -> 3; while it is taken a state word of 4 at +0x4E8 gives up with
// v0 = 4, else 0x08B2E2B8(500) sleeps), claims the next slot index (counter + 1 modulo 4) and, when the slot's state word (+0x24) is clear, stores the word,
// the payload, 0x3C and the state 1 into it before the lock goes back to 0 (when it still held 3). v0 = 1 on a queued or aborted release, else the busy state.
void queue_ring_request(Game &game, u32 self, u32 first, u32 payload) {
    u32 answer_4 = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x20u);
    const u32 lock = self + 0x4E8u;
    const u32 counter = self + 0x4F0u;
    for (;;) {
        // ll / sc: the lock word is taken (0 -> 3) when it is free
        const u32 state = word(game, lock);
        if (state == 0u) {
            put(game, lock, 3u);
        }
        if (state == 0u) break;
        answer = word(game, lock);
        if (answer == 4u) return;
        sleep_microseconds(game, 0x1F4u);
    }
    u32 index;
    u32 current;
    do {
        index = word(game, counter);
        const u32 next = static_cast<u32>(static_cast<s32>(index + 1u) % 4);
        current = word(game, counter);
        if (index == current) {
            put(game, counter, next);
        }
    } while (current != index);
    const u32 slot = self + index * 0x28u;
    const u32 entry = slot + 4u;
    answer_2 = word(game, entry + 0x24u);
    if (answer_2 != 0u) return;
    put(game, entry, first);
    put(game, entry + 4u, word(game, payload));
    put(game, entry + 8u, word(game, payload + 4u));
    put(game, entry + 0xCu, word(game, payload + 8u));
    put(game, entry + 0x10u, word(game, payload + 0xCu));
    put(game, entry + 0x14u, word(game, payload + 0x10u));
    put(game, entry + 0x18u, word(game, payload + 0x14u));
    put(game, entry + 0x1Cu, word(game, payload + 0x18u));
    put(game, entry + 0x20u, 0x3Cu);
    put(game, entry + 0x24u, 1u);
    for (;;) {
        answer_3 = word(game, lock) ^ 3u;
        answer_4 = 0u < answer_3 ? 1u : 0u;
        if (answer_4 != 0u) return;
        put(game, lock, answer_4);
        break;
    }
}

// 0x088BD8F8 (a0 = the record, a1 = the source, a2 = the address of the table pointer, a3 = the scene, f12 = the ceiling; result in f0): the ceiling itself
// when the record's first byte is clear; otherwise the point value x * w + y clamped between the one-time constant at 0x08CE30A8 (5.5555553, set under the
// guard 0x08CE3050) and the ceiling, where w comes from 0x088BB664 and x is the source's float +8 (scaled by 0x089468C0 of the table's float +0x4B0 when
// the flag byte at the table + the record's signed byte +0x12 + 0x1318 is clear) and y the float +0x10 plus the record's signed byte +2 * 0.2777778 (not
// below -126). v0 = 0 or 0x08CE0000.
float clamp_weighted_value(Game &game, u32 record, u32 source, u32 table_address, u32 scene, float ceiling) {
    u32 answer = 0u;
    u32 guard_state = 0u;
    GT_FRAME(0x30u);
    answer = u8_at(game, record);
    if (answer == 0u) {
        return ceiling;
    }
    const float answer_2 = blend_directional_curve_value(game, record, source, table_address, scene, 0u);
    const float weight_input = answer_2;
    const float answer_3 = iterate_square_root_estimate(game, record, source, weight_input);
    const float weight = answer_3;
    const s32 angle = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (record + 2u))))));
    guard_state = static_cast<u32>(angle);
    float y = float_at(game, source + 0x10u);
    float x = float_at(game, source + 8u);
    if (!(angle < -126)) y = y + hot::psp_mul(static_cast<float>(angle), std::bit_cast<float>(0x3E8E38E4u));
    const u32 table = word(game, table_address);
    const u32 flag_address = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (record + 0x12u))))) + table + 0x1318u;
    if (u8_at(game, flag_address) == 0u) {
        const float scale_input = float_at(game, table + 0x4B0u);
        const float answer_4 = evaluate_curve_by_bisection(game, scene + 0x160u, scale_input);
        x = hot::psp_mul(x, answer_4);
    }
    float value = y + hot::psp_mul(x, weight);
    constexpr u32 kGuard = &g_08CE3050;
    constexpr u32 kFloor = &g_08CE30A8;
    guard_state = static_cast<u32>(s8_at(game, kGuard));
    if (guard_state == 0u) {
        const u32 first_time = static_cast<u32>(cxa_guard_acquire(game, kGuard));
        if (first_time != 0u) {
            put_float(game, kFloor, std::bit_cast<float>(0x40B1C71Du));
            cxa_guard_release(game, kGuard);
        }
    }
    if (ceiling < value) {
        value = ceiling;
    } else {
        const float floor_value = float_at(game, kFloor);
        if (value < floor_value) value = floor_value;
    }
    return value;
}

// 0x08B804B0: makes the stdio-like stream a0 ready for writing: its flags (halfword +0xC) need bit 8 (write mode) or bit 0x10 (else v0 = -1); a stream in
// read mode with flag 4 gives back its pushed-back buffer (+0x30: 0x08B354A4 unless it is the inline one at +0x40), clears flags 0x24 and resets the
// cursor (+0) to the buffer (+0x10) with the count (+4) 0, then sets flag 8; a missing buffer is allocated (0x08B797F0); the space left (+8) is the size
// (+0x14), 0 for a line-buffered stream (flag 2), and with flag 1 (unbuffered) 0 and +0x18 = -size. v0 = 0.
u32 prepare_stream_for_writing(Game &game, u32 stream) {
    GT_FRAME(0x10u);
    const u32 context = libc_reent(game);
    if (word(game, context + 0x38u) == 0u) {
        const u32 again = libc_reent(game);
        initialize_standard_streams(game, again);
    }
    u32 flags = u16_at(game, stream + 0xCu);
    if ((flags & 8u) == 0u) {
        if ((flags & 0x10u) == 0u) {
            return 0xFFFFFFFFu;
        }
        if ((flags & 4u) == 0u) {
            flags |= 8u;
            put16(game, stream + 0xCu, static_cast<u16>(flags));
        } else {
            const u32 pushed_back = word(game, stream + 0x30u);
            if (pushed_back != 0u) {
                if (pushed_back == stream + 0x40u) {
                    put(game, stream + 0x30u, 0u);
                } else {
                    const u32 owner = libc_reent(game);
                    func_08B354A4(game, owner, word(game, stream + 0x30u));
                    flags = u16_at(game, stream + 0xCu);
                    put(game, stream + 0x30u, 0u);
                }
            }
            const u32 cleared = flags & 0xFFFFFFDBu;
            const u32 buffer = word(game, stream + 0x10u);
            put16(game, stream + 0xCu, static_cast<u16>(cleared));
            flags = cleared | 8u;
            put(game, stream + 4u, 0u);
            put(game, stream, buffer);
            put16(game, stream + 0xCu, static_cast<u16>(flags));
        }
    }
    if (word(game, stream + 0x10u) == 0u) {
        allocate_stream_buffer(game, stream);
        flags = u16_at(game, stream + 0xCu);
    }
    if ((flags & 1u) != 0u) {
        put(game, stream + 8u, 0u);
        put(game, stream + 0x18u, 0u - word(game, stream + 0x14u));
    } else {
        put(game, stream + 8u, (flags & 2u) != 0u ? 0u : word(game, stream + 0x14u));
    }
    return 0u;
}

// 0x088D876C: releases the shared-pointer style holder of the object a0 (the handle at +0x14 must pass 0x088FE2A4 / 0x088FE2AC, which give their non-zero
// answer back): a1 is stored at +0x650, the holder at +0x6B8 and the word +0x6B4 are cleared and the holder's two counts (+4, +8) are decremented, calling its
// virtual +8 when the first and +0xC when the second reaches zero; 0x088FEB9C(handle, a0 + 0x6A4) runs and, without a callback id at +0x6C8, a
// callback record (0x088D8764, a0) is registered (0x08B2E314 / 0x08B2E134 / 0x08B1B96C) into +0x6C8; the pair at +0x700 / +0x704 is cleared. v0 = 0.
void release_binding(Game &game, u32 self, u32 argument_value) {
    u32 answer = 0u;
    GT_FRAME(0x20u);
    const u32 first_answer = func_088FE2A4(game, word(game, self + 0x14u));
    if (first_answer != 0u) return;
    const u32 second_answer = func_088FE2AC(game, word(game, self + 0x14u));
    if (second_answer != 0u) return;
    const u32 holder = word(game, self + 0x6B8u);
    put(game, self + 0x650u, argument_value);
    put(game, self + 0x6B4u, 0u);
    put(game, self + 0x6B8u, 0u);
    if (holder != 0u) {
        // ll / sc: each count is decremented in place and the old value tells whether it reached zero
        u32 count = word(game, holder + 4u);
        put(game, holder + 4u, count - 1u);
        if (count == 1u) {
            call_pointer(game, word(game, word(game, holder) + 8u), {holder});
            count = word(game, holder + 8u);
            put(game, holder + 8u, count - 1u);
            if (count == 1u) call_pointer(game, word(game, word(game, holder) + 0xCu), {holder});
        }
    }
    set_shared_sources(game, word(game, self + 0x14u), self + 0x6A4u);
    answer = word(game, self + 0x6C8u);
    if (answer == 0u) {
        put8(game, self + 0x6F8u, 0u);
        const u32 thread = get_ranged_priority(game, 2u, 0u);
        const u32 event = func_08B2E134(game, thread);
        put(game, frame.at(0u), 0x088D8764u);
        put(game, frame.at(4u), self);
        const u32 callback = create_thread_record_with_empty_callback(game, frame.at(0u), event, 0u);
        put(game, self + 0x6C8u, callback);
    }
    put(game, self + 0x700u, 0u);
    put(game, self + 0x704u, 0u);
}

// 0x088D7DFC: for an object a0 with a word at +0x640 (else v0 = 0): fills the record at sp (0x088D671C from a0 + 4, then 0x088D4988 from a0 + 0xC when
// mode_word is non-zero, else from a1), and for a non-zero table a3 (halfwords, -1 ending it) the 0x088D9F80 entries of the buffer at sp + 8 are set to 0xFFFF and
// then entry (a3[i]) gets i with its bytes swapped (0x088D4D48 applies the buffer); the record is written (0x088D5028 with +0x130 + 0x5C), the
// two calls 0x088E52CC(*(a0 + 0x640), *(a0 + 0x130)) / 0x088E65E0(*(a0 + 0x640), mode_word, a3) run and 0x088D5CF0(sp) closes. v0 = 1.
u32 apply_slot_table(Game &game, u32 self, u32 source, u32 mode_word, u32 table) {
    u32 answer = 0u;
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08861CB0_1, local_0, 0u);
    answer = word(game, self + 0x640u);
    if (answer == 0u) {
        return 0u;
    }
    copy_race_parameter_block(game, &local_0, self + 4u);
    if (mode != 0u) copy_selected_fields(game, &local_0, self + 0xCu);
    else copy_selected_fields(game, &local_0, source);
    const u32 slots = frame.at(8u);
    if (table != 0u) {
        u32 cursor = slots;
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(func_088D9F80(game, self)); ++index) {
            put16(game, cursor, 0xFFFFu);
            cursor += 2u;
        }
        u32 entries = table;
        u32 index = 0u;
        for (;;) {
            const s32 count = static_cast<s32>(func_088D9F80(game, self));
            const u32 swapped = (((index & 0x00FF00FFu) << 8) | ((index & 0xFF00FF00u) >> 8));
            const bool more = static_cast<s32>(index) < count;
            ++index;
            if (!more) break;
            const u32 slot = static_cast<u32>(s16_at(game, entries));
            entries += 2u;
            if (slot == 0xFFFFFFFFu) break;
            put16(game, slots + slot * 2u, static_cast<u16>(swapped));
        }
        set_grid_list(game, &local_0, slots);
    }
    write_header_to_buffer(game, &local_0, word(game, self + 0x130u) + 0x5Cu);
    store_match_confirmed_flag(game, word(game, self + 0x640u), word(game, self + 0x130u));
    mark_slots_and_send_mode(game, word(game, self + 0x640u), mode, table);
    release_owned_object(game, &local_0);
    return 1u;
}

bool decrement_reaches_zero(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_holder(Game &game, u32 holder) {
    if (!decrement_reaches_zero(game, holder + 4u)) return;
    call_pointer(game, word(game, word(game, holder) + 8u), {holder});
    if (!decrement_reaches_zero(game, holder + 8u)) return;
    call_pointer(game, word(game, word(game, holder) + 0xCu), {holder});
}

// 0x08BD3FC4: destructor (a0 = the object): the vtable 0x08CC5530 is set and the holder at +0x84 released, the vtable 0x08CC5550 and the holder at +0x2C
// released, then the holder at +0x24 loses a weak count (the last one calls its virtual +0xC) and the final vtable 0x08CC3000 is stored. v0 = 0x08CC3000.
u32 destroy_with_holders(Game &game, u32 self) {
    GT_FRAME(0x10u);
    const u32 first = word(game, self + 0x84u);
    put(game, self, methods_08CC5530);
    if (first != 0u) release_holder(game, first);
    const u32 second = word(game, self + 0x2Cu);
    put(game, self, methods_08CC5550);
    if (second != 0u) release_holder(game, second);
    const u32 third = word(game, self + 0x24u);
    if (third != 0u) {
        if (decrement_reaches_zero(game, third + 8u)) call_pointer(game, word(game, word(game, third) + 0xCu), {third});
    }
    put(game, self, methods_08CC3000);
    return methods_08CC3000;
}

// 0x08ADD2C4: after 0x08ADD2AC runs, searches the 32-byte entries of the array at *(a1 + 0x70) (count +0x74, one pass only) for those whose word
// +0x10 is 0 and whose name (the word +0xC rebased by *(a1 + 0x14), or 0x08C90E14 when empty) 0x08B35FD8 finds equal to a2: each match bumps the
// counter at sp and fills the record a0 from the entry (words +0x14 -> +0, +0x1C -> +4, +0x20 -> +8 and the rebased +0x20 / +0x24 -> +0xC / +0x10,
// zero when the offset is zero). v0 = the counter (0 without the array).
u32 find_entries_by_name(Game &game, u32 out, u32 list, u32 key) {
    u32 answer = 0u;
    u32 match_count = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    func_08ADD2AC(game, out);
    answer = word(game, list + 0x70u);
    match_count = 0u;
    if (answer == 0u) {
        return 0u;
    }
    s32 count = static_cast<s32>(word(game, list + 0x74u));
    local_0 = 0u;
    s32 pass = 0;
    u32 pass_offset = 0u;
    do {
        if (count > 0) {
            for (s32 index = 0; index < count;) {
                const u32 entry = word(game, list + 0x70u) + (static_cast<u32>(index) << 5) + 8u;
                if (static_cast<s32>(word(game, entry + 8u)) == pass) {
                    const u32 name_offset = word(game, entry + 4u);
                    const u32 name = name_offset != 0u ? word(game, list + 0x14u) + name_offset : table_entry_default_text.address;
                    if (gt_libc_strcmp(game, name, key) == 0u && pass == 0) {
                        const u32 record = pass_offset + out;
                        local_0 = local_0 + 1u;
                        put(game, out, word(game, list + 0x14u));
                        put(game, out + 4u, word(game, entry + 0xCu));
                        put(game, out + 8u, word(game, entry + 0x14u));
                        const u32 first_offset = word(game, entry + 0x18u);
                        put(game, out + 0xCu, first_offset == 0u ? 0u : word(game, list + 0x14u) + first_offset);
                        const u32 second_offset = word(game, entry + 0x1Cu);
                        put(game, record + 0x10u, second_offset == 0u ? 0u : word(game, list + 0x14u) + second_offset);
                    }
                    count = static_cast<s32>(word(game, list + 0x74u));
                }
                ++index;
            }
        }
        ++pass;
        pass_offset += 0x14u;
    } while (pass <= 0);
    match_count = local_0;
    return match_count;
}

} // namespace

GT_FUNCTION(0x088BD8F8u, clamp_weighted_value_2, Float, (Game &game, Ptr<Object_088BB664> record, Ptr<Object_088BB664_1> source, Ptr<Object_088BC9A8> table_address, Ptr<Object_088BB4B8_1> scene, float ceiling)) {
    return clamp_weighted_value(game, record, source, table_address, scene, ceiling);
}

GT_FUNCTION(0x088D7DFCu, apply_slot_table_2, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 source, u32 mode_word, Ptr<s16> table)) {
    return apply_slot_table(game, self, source, mode_word, table);
}

GT_FUNCTION(0x088D876Cu, release_binding_2, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 argument_value)) {
    release_binding(game, self, argument_value);
}

GT_FUNCTION(0x088EDD5Cu, queue_ring_request_2, Void, (Game &game, Ptr<Object_088EC56C_2> self, u32 first, Ptr<Object_088EDD5C_2> payload)) {
    queue_ring_request(game, self, first, payload);
}

GT_FUNCTION(0x08ADD2C4u, find_entries_by_name_2, Word, (Game &game, Ptr<Object_08ADD2AC> out, Ptr<Object_08ADD2C4_1> list, Ptr<u8> key)) {
    return find_entries_by_name(game, out, list, key);
}

GT_FUNCTION(0x08B804B0u, prepare_stream_for_writing_2, Word, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    return prepare_stream_for_writing(game, stream);
}

GT_FUNCTION(0x08BD3FC4u, Class_08CC5530_destroy, Word, (Game &game, Ptr<Object_08BD3FC4> self)) {
    return destroy_with_holders(game, self);
}

} // namespace gt::game
