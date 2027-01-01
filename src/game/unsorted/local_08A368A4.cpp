// Functions that share the helpers of this file.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_keeping_v0(Game &game, u32 value, u32 target, std::initializer_list<u32> arguments) {
    low_word_before(game, value);
    const u32 result = call_address(game, target, arguments, {}).v0;
    return result;
}

void release_reference(Game &game, u32 value, u32 scratch) {
    const u32 block = value - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, value - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

u32 crc_chain(Runtime &rt, u32 source, u32 state, u32 table) {
    for (u32 index = 0u; index != 0x800u; ++index) {
        state = word(rt, table + ((u8_at(rt, source + index) ^ (state >> 24)) << 2)) ^ (state << 8);
    }
    return state;
}

} // namespace

// ---------------------------------------------------------------------------------------------------------
// Starts a stream for `owner` from the sub-objects of the source record, picked by mode: 2 takes only +4,
// 3 adds the +8 one, 4 adds the +0xC one, 5 adds the +0x10 one, whose virtual at 0x54 gives the scale.
// In that fall-through order it reads the virtual 0x30 of the +0xC object (a byte), 0x3C of the +8 object
// and 0xC of the +4 object and then of the +0 object (each an output smart pointer in the frame), passes both
// smart-pointer results through 0x08B855E0 into frame slots and hands them to 0x08A354EC / 0x08A3523C with
// the two sub-object values and the scale; then the temporaries are released. The second argument of the
// function is ignored.
GT_FUNCTION(0x08A368A4u, MSound_startStreamEx, Void, (Game &game, u32, u32 owner, u32 mode, Ptr<Object_08A368A4_3> source)) {
    GT_FRAME(0x50u);
    const u32 sp = frame.at(0u);
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    put(game, sp + 0x10u, kEmpty + 0xCu);
    put(game, sp + 0x14u, kEmpty + 0xCu);

    Ptr<Object_08A368A4_s0> object = 0u;
    Ptr<Object_08A3523C_4> byte_of_fourth = 0u;
    u32 value_of_third = 0xFFFFFFFFu;
    float scale = 1.0f;
    u32 step = 0u;  // 3 = only the +0xC object, 2 = the +8 object, 1 = the +4 object, 0 = none
    if (mode == 2u) {
        step = 1u;
    } else if (mode == 3u) {
        step = 2u;
    } else if (mode == 4u) {
        object = source->fC;
        step = 3u;
    } else if (mode == 5u) {
        object = source->f10;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A368A4_vtable> vtable = object->method_table;
        scale = call_pointer(game, vtable->scale_method, {object}).f0;
        object = source->fC;
        step = 3u;
    }

    if (step == 3u) {
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A368A4_vtable> vtable = object->method_table;
        byte_of_fourth = call_pointer(game, vtable->byte_method, {object}).v0 & 0xFFu;
        step = 2u;
    }
    if (step == 2u) {
        object = source->f8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A368A4_vtable> vtable = object->method_table;
        value_of_third = call_pointer(game, vtable->value_method, {object}).v0;
        step = 1u;
    }
    if (step == 1u) {
        const Ptr<Object_08A3523C_4> second_object = source->f4;
        if (second_object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A368A4_second_vtable> second_vtable = second_object->f0;
        call_keeping_v0(game, second_vtable, second_vtable->method, {sp + 0xCu, second_object});
        String_assign(game, sp + 0x14u, sp + 0xCu);
        release_reference(game, word(game, sp + 0xCu), sp + 3u);

        const Ptr<Object_08A3523C_4> first_object = source->f0;
        if (first_object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A368A4_second_vtable> first_vtable = first_object->f0;
        call_keeping_v0(game, first_vtable, first_vtable->method, {sp + 8u, first_object});
        String_assign(game, sp + 0x10u, sp + 8u);
        release_reference(game, word(game, sp + 8u), sp + 2u);

        mSound_holder_from_2(game, sp + 4u, owner);
        const Ptr<Object_08A3523C> stream = word(game, sp + 4u);
        if (stream == 0u) gt_core_null_object_check(game);
        start_music_stream_with_params(game, stream, word(game, sp + 0x10u), word(game, sp + 0x14u), value_of_third, byte_of_fourth, scale);
        gt_core_holder_destroy(game, sp + 4u);
        release_reference(game, word(game, sp + 0x14u), sp + 1u);
    }
    release_reference(game, word(game, sp + 0x10u), sp);
}

// ---------------------------------------------------------------------------------------------------------
// 0x08B12D50 (a0 = state, a1 = a bit index): takes the state's lock at +0x1E0, and unless the flag byte at
// +0x258 is clear, sets the index's bit in the byte table at +0x268 and, when a cache slot at +0x238 has to
// be rebuilt, reloads the 0x800-byte block through 0x08B11F30. Then 0x08B11F8C gives the record for the
// index (its base word summed with index*16 & 0x7FF), and 0x20 rounds of 0x08B33D3C read 0x800 bytes each
// into the buffer at +0x270, over which four CRC-like chains run (32-bit state, table[byte ^ state >> 24]
// ^ state << 8, tables at 0x08CB616C / 0x08CB6170 / 0x08CB6174 / 0x08CB6178). When the four words at the
// record match, the index's bit is set in the second table at +0x26C. v0 = whether the bit is set there.
GT_FUNCTION(0x08B12D50u, verify_block_checksum, Word, (Game &game, Ptr<Object_08B0CE24> state, u32 index)) {
    GT_FRAME(0x40u);

    gt_libc_page_heap_heap_lock(game, state + 0x1E0u);  // lock
    u32 result = 0u;
    bool check = u8_at(game, state + 0x258u) != 0u;
    const u32 byte_index = index >> 3;
    const u32 bit = (1u << (index & 7u)) & 0xFFu;
    if (check) {
        const Ptr<u8> table = word(game, state + 0x268u) + byte_index;
        if ((*table & bit) == 0u) {
            *table = bit | *table;
            const u32 shifted = index << 4;
            const u32 slot = shifted >> 11;
            if (slot != word(game, state + 0x238u)) {
                put(game, state + 0x238u, slot);
                gt_libc_page_heap_heap_lock(game, state + 0x1B8u);  // lock
                seek_and_read_file(game, state, word(game, state + 0x234u) + (slot << 11), word(game, state + 0x23Cu), 0x800u);
                gt_libc_page_heap_heap_unlock(game, state + 0x1B8u);
            }
            const Ptr<Object_08B12D50_record> record = word(game, state + 0x23Cu) + (shifted & 0x7FFu);
            const u32 handle = open_file_at_offset(game, state, address_of(state->path_buffer), index << 16);
            const u32 buffer = word(game, state + 0x270u);
            bool matched = true;
            if (static_cast<s32>(handle) < 0) {
                matched = false;
                clear_two_buffers(game, state);
            } else {
                u32 third = 0u;
                u32 second = 0u;
                u32 first = 0u;
                u32 fourth = 0u;
                for (u32 round = 0x20u; round != 0u; --round) {
                    if (read_file_3(game, handle, buffer, 0x800u) != 0x800u) {
                        matched = false;
                        close_handle_with_retry(game, handle);
                        clear_two_buffers(game, state);
                        break;
                    }
                    const u32 source = word(game, state + 0x270u);
                    third = crc_chain(game, source, third, g_checksum_third_seed);
                    second = crc_chain(game, source, second, g_checksum_second_seed);
                    first = crc_chain(game, source, first, g_checksum_first_seed);
                    fourth = crc_chain(game, source, fourth, g_checksum_fourth_seed);
                }
                if (matched) {
                    close_handle_with_retry(game, handle);
                    matched = record->third_checksum == third && record->f4 == second &&
                              record->first_checksum == first && record->fC == fourth;
                    if (matched) {
                        const Ptr<u8> second_table = word(game, state + 0x26Cu) + byte_index;
                        *second_table = bit | *second_table;
                    }
                }
            }
        }
    }
    if (check) {
        const Ptr<u8> second_table = word(game, state + 0x26Cu) + byte_index;
        result = ((bit & *second_table) != 0u) ? 1u : 0u;
    }
    gt_libc_page_heap_heap_unlock(game, state + 0x1E0u);  // unlock
    return result;
}

} // namespace gt::game
