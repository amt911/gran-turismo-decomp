// Functions from 08ACC000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D00.hpp"
#include "gt/globals/08D20.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/films.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/start.hpp"
#include "gt/render/video_memory.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08ACC0EC: j 0x08ACBC10; lw self, 0x0(self)
GT_FUNCTION(0x08ACC0ECu, func_08ACC0EC, Word, (Game &game, Ptr<Object_08ACC0EC> self)) {
    return run_when_not_busy(game, self->busy_object);
}

// 0x08ACC0F4 (a0 = holder): 0x08ACC0EC(holder); when the object at +4 exists, its vtable[0] is called with
// (object, word(holder)) and both slots are cleared. v0 is the first call's when there is no object.
GT_FUNCTION(0x08ACC0F4u, shut_down_and_release_handle_2, Word, (Game &game, Ptr<Object_08ACC0EC> self)) {
    GT_FRAME(0x10u);
    u32 result = func_08ACC0EC(game, self);
    const Ptr<Object_08ACC0F4_object> object = self->f4;
    if (object == 0u) return result;
    const u32 target = object->f0->f0;
    result = call_pointer(game, target, {object, self->busy_object}).v0;
    self->busy_object = 0u;
    self->f4 = 0u;
    return result;
}

GT_FUNCTION(0x08ACC2BCu, Class_08CD6AA0_construct, Void, (Game &game, Ptr<Object_08ACC2BC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    self->method_table = methods_08CD6AA0;
    RecursiveLock_reset(game, address_of(self->recursive_lock));
    self->recursive_lock.node.f8.count = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    self->recursive_lock.node.f4 = 0u;
}

GT_FUNCTION(0x08ACC4A4u, func_08ACC4A4, Word, (Game &game, Ptr<Object_08ACC4A4> self)) {
    return get_first_locked_word(game, self->f0);
}

// Class_08CD6AA0_construct with other constants:
GT_FUNCTION(0x08ACC4ACu, Class_08CD6AA0_construct_2, Word, (Game &game, Ptr<Object_08ACC2BC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    self->method_table = methods_08CD6AA0;
    const u32 result = RecursiveLock_reset(game, address_of(self->recursive_lock));
    self->recursive_lock.node.f8.count = 0u;
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    self->recursive_lock.node.f4 = 0u;
    return result;
}

// 0x08ACC504 (a0 = object): under the 0x08B34888 lock, platform::utility_msg_dialog_get_status gives a state; a set byte at +0x8C with a state
// outside 1..4 makes platform::utility_msg_dialog_init_start create the object at +0x98 (recorded at +0x90, +0x8D set when it failed), otherwise
// state 2/3 run platform::utility_msg_dialog_update(1) / platform::utility_msg_dialog_shutdown_start and state 0 with +0x8D set hands the value at +0x2D8 to +0x94 and
// 0x08B34CA0; state 0 with +0x8D clear returns 0 without releasing. The object's +0x60 goes on to 0x08B34B24.
GT_FUNCTION(0x08ACC504u, Class_08CD6AA0_update_message_dialog, Word, (Game &game, Ptr<Object_08ACC2BC> self)) {
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, address_of(self->recursive_lock));
    const u32 state = platform::utility_msg_dialog_get_status(game);
    if (u8_at(game, self + 0x8Cu) != 0u && state - 1u >= 4u) {
        put8(game, self + 0x8Cu, 0u);
        const u32 created = platform::utility_msg_dialog_init_start(game, self + 0x98u);
        self->recursive_lock.node.f4 = created;
        if (created == 0u) {
            put8(game, self + 0x8Du, 1u);
        }
    } else if (state == 2u) {
        platform::utility_msg_dialog_update(game, 1);
    } else if (state == 3u) {
        platform::utility_msg_dialog_shutdown_start(game);
    } else if (state == 0u) {
        if (u8_at(game, self + 0x8Du) == 0u) {
        } else {
            const u32 value = self->f2D8;
            put8(game, self + 0x8Du, 0u);
            self->recursive_lock.node.f8.count = value;
            move_pending_nodes_to_list(game, address_of(self->recursive_lock));
        }
    }
    frame.close();
    return static_cast<u32>(RecursiveLock_release(game, address_of(self->recursive_lock)));
}

// 0x08ACC5DC (self = object): lock object + 0x60, platform::utility_msg_dialog_abort asks for a value, unlock; v0 = (value < 1).
GT_FUNCTION(0x08ACC5DCu, abort_message_dialog, Void, (Game &game, Ptr<Object_08ACC5DC> self)) {
    const Ptr<Object_08ACD404_1> handle = address_of(self->handle);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, handle);
    platform::utility_msg_dialog_abort(game);
    RecursiveLock_release(game, handle);
}

// 0x088750E4 (self = pointer to the argument): 0x08875CD0(*self); v0 = its result.
// 0x08892084 (self = pointer to the object): 0x08891F04(*self); v0 = its result.
// 0x08ACBBF4 (self = pointer to the object): 0x08ACBBA8(*self); v0 = its result.
// 0x08ACC624 (self = pointer to the object): 0x08ACC5DC(*self); v0 = its result.
GT_FUNCTION(0x08ACC624u, abort_dialog, Void, (Game &game, Ptr<Object_08ACC624> self)) {
    GT_FRAME(0x10u);
    abort_message_dialog(game, self->message_dialog);
}

// 0x089F0AF4: j 0x08B0B8CC; addiu self, self, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 0x5
// 0x08ACC0EC: j 0x08ACBC10; lw self, 0x0(self)
// 0x08ACC6B4: j 0x08ACC640; lw self, 0x0(self)
GT_FUNCTION(0x08ACC6B4u, func_08ACC6B4, Word, (Game &game, Ptr<Object_08ACC6B4> self)) {
    return run_while_flagged_and_take(game, self->dialog);
}

// 0x08ACC6BC: byte-identical body to 0x08ACC0F4 with 0x08ACC6B4 in place of 0x08ACC0EC.
GT_FUNCTION(0x08ACC6BCu, finish_and_invoke_callback, Word, (Game &game, Ptr<Object_08ACC6B4> self)) {
    GT_FRAME(0x10u);
    u32 result = func_08ACC6B4(game, self);
    const Ptr<Object_08ACC6BC_object> object = self->f4;
    if (object == 0u) return result;
    const u32 target = object->f0->f0;
    result = call_pointer(game, target, {object, self->dialog}).v0;
    self->dialog = 0u;
    self->f4 = 0u;
    return result;
}

// 0x08ACC704 on the held object with the mode cleared, the two words passed on and no source.
GT_FUNCTION(0x08ACC8C0u, func_08ACC8C0, Void, (Game &game, Ptr<Object_08ACC6B4> holder, u32 third, u32 fourth)) {
    start_message_dialog(game, holder->dialog, 0u, third, fourth, 0u);
}

// 0x08ACC704 on the held object with the mode set, the fourth argument cleared and a source.
GT_FUNCTION(0x08ACC8D8u, func_08ACC8D8, Void, (Game &game, Ptr<Object_08ACC6B4> holder, u32 third, Ptr<u8> source)) {
    start_message_dialog(game, holder->dialog, 1u, third, 0u, source);
}

// ---- 0x08ACC944 ----
// 0x08ACC6B4(this) (it tail-jumps to 0x08ACC640 with a0 = *this) answers; zero continues in 0x08ACC93C(this), anything
// else is returned as it is.
GT_FUNCTION(0x08ACC944u, get_first_nonzero_answer, Word, (Game &game, Ptr<Object_08ACC6B4> self)) {
    GT_FRAME(0x10u);
    const u32 answer = func_08ACC6B4(game, self);
    if (answer == 0u) { frame.close(); return func_08ACC93C(game, self); }
    return answer;
}

// 0x08ACC980 (a0 = object): calls 0x08ACC8C0(object), then tail calls 0x08ACC944(object).
GT_FUNCTION(0x08ACC980u, dispatch_then_get_first_nonzero_answer, Word, (Game &game, Ptr<Object_08ACC6B4> self, u32 a1, u32 a2)) {
    {
        GT_FRAME(0x10u);
        func_08ACC8C0(game, self, a1, a2);
    }
    return get_first_nonzero_answer(game, self);
}

// 0x08ACC9A8 (a0 = object): calls 0x08ACC8D8(object), then tail calls 0x08ACC944(object).
GT_FUNCTION(0x08ACC9A8u, run_dialog_with_text, Word, (Game &game, Ptr<Object_08ACC6B4> self, u32 a1, Ptr<u8> source)) {
    {
        GT_FRAME(0x10u);
        func_08ACC8D8(game, self, a1, source);
    }
    return get_first_nonzero_answer(game, self);
}

GT_FUNCTION(0x08ACCB98u, func_08ACCB98, Void, (Game &)) {
}

// set_mode_and_value_pair(this, mode): +0x510 = mode, then +0x514 / +0x518 by mode: 0 -> 3 / 4, 1 -> 0 / 2, 2 -> 1 / 2, 3 -> 2 / 2,
// otherwise -1 / 0.
GT_FUNCTION(0x08ACCBA0u, set_mode_and_value_pair, Void, (Game &game, Ptr<Object_08ACCB50> self, u32 mode)) {
    put(game, self + 1296u, mode);
    u32 first = 0xFFFFFFFFu;
    u32 second = 0u;
    switch (mode) {
    case 0u: first = 3u; second = 4u; break;
    case 1u: first = 0u; second = 2u; break;
    case 2u: first = 1u; second = 2u; break;
    case 3u: first = 2u; second = 2u; break;
    default: break;
    }
    put(game, self + 1304u, second);
    put(game, self + 1300u, first);
}

GT_FUNCTION(0x08ACCC20u, func_08ACCC20, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ACCC28u, func_08ACCC28, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08ACCC30u, func_08ACCC30, Void, (Game &)) {
}

GT_FUNCTION(0x08ACCC38u, func_08ACCC38, Void, (Game &)) {
}

GT_FUNCTION(0x08ACCC40u, func_08ACCC40, Void, (Game &)) {
}

GT_FUNCTION(0x08ACCC48u, func_08ACCC48, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ACCC50u, func_08ACCC50, Void, (Game &)) {
}

GT_FUNCTION(0x08ACCC58u, func_08ACCC58, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08ACCC60u, func_08ACCC60, Word, (Game &game, Ptr<Object_08ACCB50> player)) {
    return static_cast<s32>(player->audio_count) > 0 ? 1u : 0u;
}

GT_FUNCTION(0x08ACCC6Cu, func_08ACCC6C, Void, (Game &)) {
}

// func_08BA4C90 with other constants:
GT_FUNCTION(0x08ACCC74u, func_08ACCC74, DoubleWord, (Game &)) {
    return pair(0x1u, 0x0u);
}

GT_FUNCTION(0x08ACCC80u, func_08ACCC80, DoubleWord, (Game &game, Ptr<Object_08ACCB50> self)) {
    return pair(self->start_time, 0x0u);
}

GT_FUNCTION(0x08ACCC8Cu, func_08ACCC8C, DoubleWord, (Game &game, Ptr<Object_08ACCB50> self)) {
    return pair(self->end_time, 0x0u);
}

GT_FUNCTION(0x08ACCC98u, func_08ACCC98, Void, (Game &)) {
}

GT_FUNCTION(0x08ACCCA0u, func_08ACCCA0, Void, (Game &)) {
}

// func_08ACCCA8(this) -> the byte +0x162.
GT_FUNCTION(0x08ACCCA8u, func_08ACCCA8, Word, (Game &game, Ptr<Object_08ACCB50> player)) {
    return u8_at(game, player + 354u);
}

GT_FUNCTION(0x08ACCD2Cu, func_08ACCD2C, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    start_self_tagged_worker(game, self);
}

// 0x08ACCD34 (a0, a1 = object, value = a word, a3 = an argument): value is stored at the global 0x08D00408 and its address becomes
// a3; the tail call func_08C7AD20 gets word(a1+0xB4), word(a1+0xBC), word(a1+0xD0), 0x08D00408 and a3 as t0.
GT_FUNCTION(0x08ACCD34u, decode_avc_frame, Word, (Game &game, Ptr<Object_08ACCD34>, Ptr<Object_08ACCD34_1> object, Ptr<u8> value, u32 last)) {
    g_avc_decode_result = value;
    const u32 argument3 = word(game, object + 0xD0u);
    const u32 argument0 = word(game, object + 0xB4u);
    const Ptr<Object_08ACCD34_argument1> argument1 = object->f0.fBC;  // the jump's delay slot runs before the tail call
    return platform::mpeg_avc_decode(game, argument0, argument1, argument3, &g_avc_decode_result, last);
}

// 0x08ACCD54 (a1 = object, init_flag = a pointer to a word): tail jump into platform::mpeg_atrac_decode(object[0xB0], object[0xB8], output_buffer, *init_flag)
// with v0 = object; v0, v1 and f0 are the callee's.
GT_FUNCTION(0x08ACCD54u, func_08ACCD54, Word, (Game &game, Ptr<Object_08ACCD54>, Ptr<Object_08ACCD54_1> object, u32 output_buffer, Ptr<Object_08ACCD54_3> init_flag)) {
    const u32 value = init_flag->init_flag;
    const Ptr<Object_08ACCD54_second> second = word(game, object + 0xB8u);
    const u32 first = word(game, object + 0xB0u);
    const u32 result = platform::mpeg_atrac_decode(game, first, second, output_buffer, value);
    return result;
}

// Reads a2 sectors (64 KiB when more than 32) and answers the sector count, -1 for a partial one, or the error.
GT_FUNCTION(0x08ACCD68u, read_sectors, Word, (Game &game, u32 self, u32 buffer, u32 sectors)) {
    const u32 fits = sectors < 0x21u ? 1u : 0u;
    const u32 size = fits != 0u ? sectors << 11 : 0x10000u;
    GT_FRAME(0x20u);
    put(game, frame.at(0x0u), buffer);
    put(game, frame.at(0x4u), size);
    const u32 got = forward_value_with_flag(game, self + 0x40u, frame.at(0x0u));
    const u32 rest = got & 0x7FFu;
    if (static_cast<s32>(got) < 0) return got;
    return rest == 0u ? static_cast<u32>(static_cast<s32>(got) >> 11) : 0xFFFFFFFFu;
}

// Rotates three arguments and jumps.
GT_FUNCTION(0x08ACCDB4u, func_08ACCDB4, Word, (Game &game, u32 first, u32 second, u32 a2)) {
    return read_sectors(game, a2, first, second);
}

// Steps through a range in blocks of 0x20 with a delay per block (only the registers change).
GT_FUNCTION(0x08ACCDCCu, walk_range_in_blocks, Void, (Game &, u32, s32 size)) {
    u32 offset = 0u;
    if (size > 0) {
        do {
            offset += 0x20u;
        } while (static_cast<s32>(offset) < size);
    }
}

GT_FUNCTION(0x08ACCDFCu, func_08ACCDFC, Void, (Game &)) {
}

// are_all_entries_flagged(this): 0 when this[0x304] is zero. Otherwise the table of this[0x328] entries (stride 0xEC, flag byte at +0x415) and then the table of this[0x32C] entries (stride 0xF0, flag byte at
// +0x4E9) must have every flag byte non-zero for the answer 1; the first zero flag answers 0. An empty table counts as all set.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything past the first test: every compared case has this[0x304] == 0 and answers 0. The tables are read from the asm only: the 0xEC-stride flag bytes at +0x415 (count this[0x328]; an empty table jumps to the second count), the 0xF0-stride flag bytes at +0x4E9 (count this[0x32C]) — the first zero byte answers 0, an empty second table or all set answers 1 (the `addiu v0, 1` of the `blez` delay slot).
GT_FUNCTION(0x08ACCE04u, are_all_entries_flagged, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    if (self->is_running == 0u) {
        return 0u;
    }
    const s32 first_count = static_cast<s32>(self->video_count);
    if (first_count > 0) {
        for (s32 i = 0; i < first_count; ++i) {
            if (u8_at(game, self + 0x415u + 0xECu * static_cast<u32>(i)) == 0u) {
                return 0u;
            }
        }
    }
    const s32 second_count = static_cast<s32>(self->audio_count);
    if (second_count > 0) {
        for (s32 i = 0; i < second_count; ++i) {
            if (u8_at(game, self + 0x4E9u + 0xF0u * static_cast<u32>(i)) == 0u) {
                return 0u;
            }
        }
    }
    return 1u;
}

// initialize_entries_with_slices(entries, n, memory, stride): n 20-byte entries, each numbered (+0x4) and given its slice of
// memory (+0x0, cleared first: n x stride bytes), the rest cleared.
GT_FUNCTION(0x08ACCF00u, initialize_entries_with_slices, Void, (Game &game, Ptr<Object_08ACCF00> entry, u32 n, Ptr<u8> memory, u32 stride)) {
    if (memory != 0u) {
        GT_FRAME(0x20u);
        (void)gt_libc_memset(game, memory, 0u, static_cast<u32>(static_cast<s32>(n) * static_cast<s32>(stride)));
    }
    for (u32 i = 0u; i != n; ++i, ++entry, memory += stride) {
        entry->index = i;
        entry->memory = memory;
        for (const u32 at : {8u, 12u, 16u}) put(game, entry + at, 0u);
    }
}

// clear_buffer_and_entry_words(this, n, buffer, size): with buffer: gt_libc_memset(buffer, 0, n * size); then the word at +0x2004 of each of the
// n 8200-byte entries from this = 0.
GT_FUNCTION(0x08ACCF90u, clear_buffer_and_entry_words, Void, (Game &game, Ptr<Object_08ACCF90> self, u32 n, Ptr<u8> buffer, u32 size)) {
    GT_FRAME(0x10u);
    if (buffer != 0u) {
        const auto product = static_cast<s64>(static_cast<s32>(n)) * static_cast<s64>(static_cast<s32>(size));
        (void)gt_libc_memset(game, buffer, 0u, static_cast<u32>(product));
    }
    if (n == 0u) return;
    for (u32 i = 0u; i != n; ++i) self[i].f2004 = 0u;
}

// set_all_entry_values(this, x): for each of the +0x32C entries (240 bytes from +0x4A0), under its lock (gt_libc_page_heap_heap_lock /
// gt_libc_page_heap_heap_unlock): the float x at +0x4F8 of the 240-byte step.
GT_FUNCTION(0x08ACD174u, set_all_entry_values, Void, (Game &game, Ptr<Object_08ACCB50> self, float value)) {
    const u32 x = std::bit_cast<u32>(value);
    if (static_cast<s32>(self->audio_count) <= 0) return;
    GT_FRAME(0x30u);
    s32 i = 0;
    do {
        const u32 lock = self + 1184u + 240u * static_cast<u32>(i);
        (void)gt_libc_page_heap_heap_lock(game, lock);
        put(game, self + 240u * static_cast<u32>(i) + 1272u, x);
        (void)gt_libc_page_heap_heap_unlock(game, lock);
        ++i;
    } while (i < static_cast<s32>(self->audio_count));
}

// get_entry_locked_word(this, i) -> the word at +0x500 of slot i (240 bytes), read under the slot's mutex (+0x4A0).
GT_FUNCTION(0x08ACD284u, get_entry_locked_word, Word, (Game &game, Ptr<Object_08ACCB50> table, u32 index)) {
    const u32 slot = table + index * 240u;
    GT_FRAME(0x20u);
    (void)gt_libc_page_heap_heap_lock(game, slot + 0x4A0u);
    const u32 value = word(game, slot + 0x500u);
    (void)gt_libc_page_heap_heap_unlock(game, slot + 0x4A0u);
    return value;
}

// 0x08ACD4A8 (a0 unused, a1 = object): lock a1 + 0x84, store the byte 1 at a1 + 0xE2, unlock, then a tail call of
// 0x08B28C44(a1 + 0x58).
GT_FUNCTION(0x08ACD4A8u, set_flag_and_wait_signal, Void, (Game &game, Ptr<Object_08ACCD34>, Ptr<Object_08ACCD34_1> object)) {
    const u32 handle = object + 0x84u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, handle);
        put8(game, object + 0xE2u, 1u);
        gt_libc_page_heap_heap_unlock(game, handle);
    }
    wait_for_signal_locked(game, object + 0x58u);
}

// 0x08ACD5D4 (a0 = the owner, a1 = the object): a state-machine step of a loader: while the flag byte at object + 0xE8
// is set, it locks the object's mutex (0x08B344E0 / 0x08B3457C around the work), asks platform::mpeg_get_avc_au for a status from
// the words at + 0xB4 / + 0xBC / + 0xC0, and either appends a 0xC-byte record to the list its arithmetic on the words
// at + 4 / + 0x10 / + 0x14 addresses (0x08B79A88 sizes the buffer), waits (0x08B2E2B8) and repeats, or clears the
// flag and returns. Status 0x80618001 with the owner's byte at + 0x304 set raises the hurry flag at + 0xE1 and waits
// 10000, otherwise it waits 1000 or runs 0x08ACD4A8. v0 = the last callee's result.
GT_FUNCTION(0x08ACD5D4u, run_video_decode_loop, Word, (Game &game, Ptr<Object_08ACCD34> owner, Ptr<Object_08ACCD34_1> object)) {
    const u32 mutex = object + 0x84u;
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    for (;;) {
        gt_libc_page_heap_heap_lock(game, mutex);
        if (object->f0.fE8 == 0u) {
            return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
        }
        gt_libc_page_heap_heap_unlock(game, mutex);
        const u32 inner = word(game, object + 0xB0u) + 0x164u;
        gt_libc_page_heap_heap_lock(game, inner);
        const u32 hurry = owner->hurry & 0xFFu;
        const u32 status = platform::mpeg_get_avc_au(game, word(game, object + 0xB4u), object->f0.fC0, object->f0.fBC, sp);
        gt_libc_page_heap_heap_unlock(game, inner);
        if (status != 0u) {
            if (status != 0x80618001u) {
                // the delay-slot lui / ori left v0 = 0x80618001
                object->f0.fE8 = 0u;
                return 0x80618001u;
            }
            if (hurry != 0u) {
                sleep_microseconds(game, 0x2710u);
                put8(game, object + 0xE1u, 1u);
            } else {
                set_flag_and_wait_signal(game, owner, object);
            }
            continue;
        }
        const Ptr<Object_08ACCD34_argument1> list = object->f0.fBC;
        u32 record = list->record;
        const Ptr<u8> extra = word(game, object + 0xDCu);
        if (record == 0xFFFFFFFFu) record = word(game, object + 0xD4u) + 0xBBBu;
        put(game, object + 0xD4u, record);
        if (decode_avc_frame(game, owner, object, extra, sp + 4u) != 0u) {
            const u32 result = word(game, sp + 4u);  // the branch's delay slot `lw v0, 4(sp)`
            object->f0.fE8 = 0u;
            return result;
        }
        if (word(game, sp + 4u) == 0u) {
            sleep_microseconds(game, 0x7D0u);
            continue;
        }
        RecursiveLock_acquire(game, address_of(object->f0));
        Ptr<Object_08B242AC> table = object->f0.list;
        if (table->capacity == table->count) {
            wait_releasing_lock(game, address_of(object->f0));
            gt_libc_page_heap_heap_lock(game, mutex);
            if (object->f0.fE8 == 0u) {
                gt_libc_page_heap_heap_unlock(game, mutex);
                return static_cast<u32>(RecursiveLock_release(game, address_of(object->f0)));
            }
            gt_libc_page_heap_heap_unlock(game, mutex);
            table = object->f0.list;
        }
        const Ptr<Object_08ACD5D4_slot> slot = table->f10 + table->write_index * table->stride;
        const u32 stride = (owner->f518 << 17) + (owner->f518 << 13);
        gt_libc_memcpy(game, slot->destination, word(game, object + 0xDCu), stride);
        slot->record = record;
        slot->fC = word(game, object + 0xD8u);
        put(game, object + 0xD8u, word(game, object + 0xD8u) + 1u);
        advance_write_position(game, object->f0.list, 1u);
        RecursiveLock_release(game, address_of(object->f0));
        sleep_microseconds(game, 0x7D0u);
    }
}

// func_08ABFA0C with other constants:
GT_FUNCTION(0x08ACD7E8u, func_08ACD7E8, Word, (Game &game, Ptr<Object_08ACCD34_1> self)) {
    return run_video_decode_loop(game, word(game, self + 0xB0u), self);
}

// 0x08ACD86C: the same with the lock at a1 + 0x80, the byte at a1 + 0xCA and the tail argument a1 + 0x54.
GT_FUNCTION(0x08ACD86Cu, set_flag_and_wait_signal_2, Void, (Game &game, Ptr<Object_08ACCD54>, Ptr<Object_08ACCD54_1> object)) {
    const u32 handle = object + 0x80u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, handle);
        put8(game, object + 0xCAu, 1u);
        gt_libc_page_heap_heap_unlock(game, handle);
    }
    wait_for_signal_locked(game, address_of(object->signal));
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08ACD920 (a0 = owner, a1 = state block): submit/poll loop under the lock at word(state+0xAC)+0x164. Byte state+0xD4
// clear returns the unlock's result at once. Word state+0xCC picks the path: 1 runs the platform::mpeg_get_pcm_au dispatch up to 16
// times (each null answer repeats it), 0 the platform::mpeg_get_atrac_au dispatch and its 0x08ACCD54 / 0x08B24580 follow-up, anything
// else sleeps 20 s and starts over. s7 counts the mode-1 attempts; the per-attempt record at sp+0xC is 0x140 bytes.
GT_FUNCTION(0x08ACD920u, run_audio_decode_loop_2, Word, (Game &game, Ptr<Object_08ACCD54> owner, Ptr<Object_08ACCD54_1> state)) {
    const u32 lock = state + 0x80u;
    GT_FRAME(0x2050u);
    GT_LOCAL(Object_08ACCD54_3, local_0, 0u);
    local_0.init_flag = 1u;
    u32 result = 0u;
    u32 attempts = 0u;
    u32 record = frame.at(0xCu);

    // The state+0xCC == 0 body: one dispatch, its follow-up, then back to the lock or out.
    const auto mode0 = [&]() -> bool {  // true: take the lock again; false: return
        const u32 guard = word(game, state + 0xACu) + 0x164u;
        gt_libc_page_heap_heap_lock(game, guard);
        const u32 owner_flag = owner->f304;
        result = platform::mpeg_get_atrac_au(game, word(game, state + 0xB0u), word(game, state + 0xBCu), word(game, state + 0xB8u), frame.at(8u));
        const u32 answer = result;
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, guard));
        if (answer != 0u) {
            if (answer != 0x80618001u) {
                put8(game, state + 0xD4u, 0u);
                return false;
            }
            if (owner_flag != 0u) {
                sleep_microseconds(game, 0x2710u);
                put8(game, state + 0xC9u, 1u);
            } else {
                set_flag_and_wait_signal_2(game, owner, state);
            }
            return true;
        }
        const Ptr<Object_08ACCD54_second> queue = word(game, state + 0xB8u);
        const u32 value = queue->f4;
        if (value != 0xFFFFFFFFu) {
            put(game, state + 0xC4u, value);
        } else {
            put(game, state + 0xC4u, word(game, state + 0xC4u) + 0x1053u);
        }
        const u32 progressed = func_08ACCD54(game, owner, state, frame.at(0xCu), &local_0);
        if (progressed != 0u) {
            put8(game, state + 0xD4u, 0u);
            sleep_microseconds(game, 0x4E20u);
            return true;
        }
        put(game, frame.at(0x200Cu), 0x2000u);
        put(game, frame.at(0x2010u), word(game, state + 0xC4u));
        local_0.init_flag = 0u;
        const u32 waited = wait_until_writable(game, word(game, state + 0xA8u));
        if (waited != 0xFFFFFFFFu) {
            write_elements_blocking(game, word(game, state + 0xA8u), frame.at(0xCu), 1u);
        } else {
            put8(game, state + 0xD4u, 0u);
        }
        sleep_microseconds(game, 0x4E20u);
        return true;
    };

    // The state+0xCC == 1 body: up to 16 dispatch attempts; a null answer repeats, 0x80618001 may run 0x08ACD86C
    // (or sleep 10 s and raise +0xC9) and recompute the record from the attempt count.
    const auto mode1 = [&]() -> bool {
        for (;;) {
            const u32 guard = word(game, state + 0xACu) + 0x164u;
            gt_libc_page_heap_heap_lock(game, guard);
            const u32 owner_flag = owner->f304;
            const u32 pending = u8_at(game, state + 0xD4u);
            result = platform::mpeg_get_pcm_au(game, word(game, state + 0xB0u), word(game, state + 0xBCu), word(game, state + 0xB8u), frame.at(4u));
            const u32 answer = result;
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, guard));
            const Ptr<Object_0880D054_2> slot = record;
            record += 0x140u;
            if (pending == 0u) return false;
            if (answer == 0u) {
                const Ptr<Object_08ACCD54_second> queue = word(game, state + 0xB8u);
                const u32 value = queue->f4;
                attempts += 1u;
                if (value != 0xFFFFFFFFu) {
                    put(game, state + 0xC4u, value);
                } else {
                    put(game, state + 0xC4u, word(game, state + 0xC4u) + 0xA3u);
                }
                gt_libc_memcpy(game, slot, queue->source, queue->f14);
                sleep_microseconds(game, 0x1388u);
                if (static_cast<s32>(attempts) < 0x10) continue;
                put(game, frame.at(0x200Cu), 0x1400u);
                put(game, frame.at(0x2010u), word(game, state + 0xC4u));
                const u32 waited = wait_until_writable(game, word(game, state + 0xA8u));
                if (waited != 0xFFFFFFFFu) {
                    write_elements_blocking(game, word(game, state + 0xA8u), frame.at(0xCu), 1u);
                } else {
                    put8(game, state + 0xD4u, 0u);
                }
                sleep_microseconds(game, 0x4E20u);
                return true;
            }
            if (answer != 0x80618001u) {
                put8(game, state + 0xD4u, 0u);
                return false;
            }
            if (owner_flag != 0u) {
                sleep_microseconds(game, 0x2710u);
                put8(game, state + 0xC9u, 1u);
            } else {
                set_flag_and_wait_signal_2(game, owner, state);
            }
            record = frame.at(0xCu) + (attempts << 6) + (attempts << 8);
        }
    };

    for (;;) {
        result = gt_libc_page_heap_heap_lock(game, lock);
        if (u8_at(game, state + 0xD4u) == 0u) {
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
            break;
        }
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        const u32 mode = word(game, state + 0xCCu);
        bool again;
        if (mode == 0u) {
            again = mode0();
        } else if (mode == 1u) {
            attempts = 0u;
            record = frame.at(0xCu);
            again = mode1();
        } else {
            attempts = 0u;
            sleep_microseconds(game, 0x4E20u);
            again = true;
        }
        if (!again) break;
    }
    return result;
}

GT_FUNCTION(0x08ACDBF4u, func_08ACDBF4, Word, (Game &game, Ptr<Object_08ACCD54_1> self)) {
    return run_audio_decode_loop_2(game, word(game, self + 0xACu), self);
}

// 0x08ACDC00 (a1 = the object): the word at +0xE8 is detached first; when there was one, under the +0x80 lock the
// byte at +0xED is cleared, 0x08B28C74(object + 0x28) and 0x08B1B99C(detached) run; then 0x08AF07C8(0, 1) and the
// word at +0xE4 released through 0x08B35254.
GT_FUNCTION(0x08ACDC00u, stop_channel_and_free_buffer, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD7F4_1> self)) {
    GT_FRAME(0x10u);
    const u32 lock = self + 0x80u;
    const u32 detached = self->channel.fC0;
    self->channel.fC0 = 0u;
    if (detached != 0u) {
        gt_libc_page_heap_heap_lock(game, lock);
        self->channel.fC5 = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        signal_waiter_locked(game, address_of(self->channel));
        destroy_and_delete_global_thread(game, detached);
    }
    stop_and_free_channel(game, 0u, 1u);
    const u32 object = self->channel.fBC;
    if (object != 0u) {
        gt_libc_free(game, object);
        self->channel.fBC = 0u;
    }
}

// tear_down_mpeg_player(self): tears down the two channel lists: stop_slot_worker_if_active(self, i) for i < self+0x328 and shut_down_channel_if_active(self, i)
// for i < self+0x32C, then per 0xEC-byte slot of the first kind releases +0x410 (gt_libc_free) and the handles +0x3EC /
// +0x3F4 on the device self+0x244 (after func_08C7AD50), and per 0xF0-byte slot of the second +0x4D4 and +0x4DC. Then
// stops self+0x40 if +0x160 is set, zeroes the counters, closes the device if +0x162 is set and frees +0x31C / +0x30C / +0x314.
GT_FUNCTION(0x08ACDD14u, tear_down_mpeg_player, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x10u);
    const auto count = [&](u32 offset) { return signed_of(word(game, self + offset)); };
    for (s32 i = 0; i < count(0x328u); ++i) stop_slot_worker_if_active(game, self, static_cast<u32>(i));
    for (s32 i = 0; i < count(0x32Cu); ++i) shut_down_channel_if_active(game, self, static_cast<u32>(i));
    if (count(0x328u) > 0) {
        u32 slot = self;
        s32 k = 0;
        do {
            platform::mpeg_avc_decode_flush(game, word(game, self + 0x244u));
            ++k;
            gt_libc_free(game, word(game, slot + 0x410u));
            const u32 first = word(game, slot + 0x3ECu);
            if (first != 0u) platform::mpeg_free_avc_es_buf(game, word(game, self + 0x244u), first);
            const u32 second = word(game, slot + 0x3F4u);
            put(game, slot + 0x3ECu, 0u);
            if (second != 0u) platform::mpeg_unregister_stream(game, word(game, self + 0x244u), second);
            put(game, slot + 0x3F4u, 0u);
            slot += 0xECu;
        } while (k < count(0x328u));
    }
    if (count(0x32Cu) > 0) {
        u32 slot = self;
        s32 k = 0;
        do {
            const u32 buffer = word(game, slot + 0x4D4u);
            ++k;
            if (buffer != 0u) {
                gt_libc_free(game, buffer);
                put(game, slot + 0x4D4u, 0u);
            }
            const u32 handle = word(game, slot + 0x4DCu);
            if (handle != 0u) platform::mpeg_unregister_stream(game, word(game, self + 0x244u), handle);
            put(game, slot + 0x4DCu, 0u);
            slot += 0xF0u;
        } while (k < count(0x32Cu));
    }
    if (u8_at(game, self + 0x160u) != 0u) {
        close_and_release_file(game, address_of(self->movie_file));
        put8(game, self + 0x160u, 0u);
    }
    const u32 open = u8_at(game, self + 0x162u);
    self->movie_file.archive_data.file_request.f4 = 0u;
    self->movie_file.archive_data.file_request.method_table = 0u;
    self->f330 = 0u;
    self->video_count = 0u;
    self->audio_count = 0u;
    if (open != 0u) {
        platform::mpeg_delete(game, word(game, self + 0x244u));
        platform::mpeg_ringbuffer_destruct(game, self + 0x1C0u);
        put8(game, self + 0x162u, 0u);
    }
    for (const u32 offset : {0x31Cu, 0x30Cu, 0x314u}) {
        const u32 buffer = word(game, self + offset);
        if (buffer == 0u) continue;
        gt_libc_free(game, buffer);
        put(game, self + offset, 0u);
    }
}

GT_FUNCTION(0x08ACDEF0u, open_movie_stream, Void, (Game &game, Ptr<Object_08ACCB50> self, u32 open_first, Ptr<Object_08AC04B4_4> open_second)) {
    constexpr u32 kHeaderSize = 0x800u;
    constexpr u32 kRingbufferCallback = 0x08ACCDB4u;
    GT_SHARED_FRAME(0x8E0u);  // the disc is read into it, and its place within 64 bytes says how many calls clean the cache (08B33D3C)
    const u32 sp = frame.at(0u);
    const u32 header = sp + 0x90u;  // 0x800 bytes
    const Ptr<Object_08AC0290_1> file = address_of(self->movie_file);
    const u32 psmf = self + 0x2C8u;

    const auto teardown = [&] { (void)tear_down_mpeg_player(game, self); };

    reset_fields_and_records(game, sp + 0x50u);
    teardown();
    if (static_cast<s32>(func_08B0C9AC(game, file, open_first, open_second)) < 0) {
        return;
    }
    put8(game, self + 0x160u, 1u);
    put(game, sp + 0x30u, header);
    put(game, sp + 0x34u, kHeaderSize);
    if (forward_value_with_flag(game, file, sp + 0x30u) != kHeaderSize) { teardown(); return; }
    if (platform::psmf_verify_psmf(game, header) != 0) { teardown(); return; }

    const u32 ring_size = platform::mpeg_ringbuffer_query_mem_size(game, 0x400);
    self->ring_size = ring_size;
    const u32 ring_data = allocate_with_retry(game, ring_size);
    const u32 ring = self + 0x1C0u;
    const u32 ring_bytes = self->ring_size;
    self->ring_data = ring_data;
    if (platform::mpeg_ringbuffer_construct(game, ring, 0x400u, ring_data, ring_bytes, kRingbufferCallback, self) != 0) {
        { teardown(); return; }
    }

    const u32 mpeg_size = platform::mpeg_query_mem_size(game, 0);
    self->mpeg_size = mpeg_size;
    const u32 mpeg_data = static_cast<u32>(gt_libc_memalign(game, 0x40u, mpeg_size));
    const u32 handle = self + 0x240u;
    const u32 data_size = self->mpeg_size;
    self->mpeg_data = mpeg_data;
    put(game, self + 0x244u, handle);
    if (platform::mpeg_create(game, handle, mpeg_data, data_size, ring, 0x200u, 0u, 0u) != 0) { teardown(); return; }

    const u32 pixel_mode = word(game, self + 0x514u);
    if (static_cast<s32>(pixel_mode) < 0) { teardown(); return; }
    const u32 decode_mpeg = word(game, self + 0x244u);
    put(game, sp + 0x40u, 0xFFFFFFFFu);
    put(game, sp + 0x44u, pixel_mode);
    if (platform::mpeg_avc_decode_mode(game, decode_mpeg, sp + 0x40u) != 0) { teardown(); return; }
    if (platform::mpeg_query_stream_offset(game, word(game, self + 0x244u), header, sp) != 0) { teardown(); return; }
    if (platform::mpeg_query_stream_size(game, header, sp + 4u) != 0) { teardown(); return; }
    if (platform::psmf_query_stream_offset(game, header, sp + 8u) != 0) { teardown(); return; }
    if (platform::psmf_query_stream_size(game, header, sp + 0xCu) != 0) { teardown(); return; }
    const u32 offset = word(game, sp);
    if (offset != word(game, sp + 8u)) { teardown(); return; }
    const u32 stream_size = word(game, sp + 4u);
    if (stream_size != word(game, sp + 0xCu)) { teardown(); return; }

    self->movie_file.archive_data.file_request.f4 = stream_size;
    self->movie_file.archive_data.file_request.method_table = offset;
    self->offset = offset;
    const u32 copy = static_cast<u32>(gt_libc_malloc(game, offset));
    self->copy = copy;
    for (u32 at = 0u; at < kHeaderSize; at += 16u) {
        u8 block[16];
        for (u32 i = 0u; i < 16u; ++i) block[i] = static_cast<u8>(u8_at(game, header + at + i));
        for (u32 i = 0u; i < 16u; ++i) put8(game, copy + at + i, block[i]);
    }
    const u32 data_offset = word(game, sp + 8u);
    if (data_offset >= kHeaderSize + 1u) {
        put(game, sp + 0x28u, self->copy + kHeaderSize);
        put(game, sp + 0x2Cu, data_offset - kHeaderSize);
        forward_value_with_flag(game, file, sp + 0x28u);
    }

    if (platform::psmf_set_psmf(game, psmf, self->copy) != 0) { teardown(); return; }
    platform::psmf_get_psmf_version(game, psmf);
    if (platform::psmf_get_presentation_start_time(game, psmf, sp + 0x10u) != 0) { teardown(); return; }
    if (platform::psmf_get_presentation_end_time(game, psmf, sp + 0x14u) != 0) { teardown(); return; }
    const u32 end_time = word(game, sp + 0x14u);
    const u32 start_time = word(game, sp + 0x10u);
    self->end_time = end_time;
    self->start_time = start_time;
    const s32 video_streams = platform::psmf_get_number_of_specific_streams(game, psmf, 0);
    platform::psmf_get_number_of_specific_streams(game, psmf, 1);
    platform::psmf_get_number_of_specific_streams(game, psmf, 2);
    const s32 audio_streams = platform::psmf_get_number_of_specific_streams(game, psmf, 0xF);
    const s32 count = static_cast<s32>(static_cast<u32>(video_streams) + static_cast<u32>(audio_streams));
    put(game, sp + 0x894u, static_cast<u32>(count));
    if (video_streams <= 0 || audio_streams < 0 || video_streams >= 2 || audio_streams >= 2) { teardown(); return; }

    u32 videos = 0u;
    u32 audios = 0u;
    self->f330 = static_cast<u32>(count);
    put8(game, self + 0x161u, 0u);
    if (count > 0) {
        put(game, sp + 0x890u, 0u);
        u32 au = self + 0x248u;
        u32 audio = self;
        u32 video = self;
        do {
            const u32 index = word(game, sp + 0x890u);
            if (platform::psmf_specify_stream(game, psmf, index) != 0) { teardown(); return; }
            if (platform::psmf_get_current_stream_type(game, psmf, sp + 0x20u, sp + 0x24u) != 0) { teardown(); return; }
            const s32 type = static_cast<s32>(word(game, sp + 0x20u));
            if (type == 0) {
                if (videos == 0u) {
                    if (platform::psmf_specify_stream(game, psmf, word(game, sp + 0x890u)) == 0 &&
                        platform::psmf_check_ep_map(game, psmf) == 0) {
                        put8(game, self + 0x161u, 1u);
                    }
                    if (platform::psmf_get_video_info(game, psmf, sp + 0x38u) != 0) { teardown(); return; }
                    const u32 channel = word(game, sp + 0x24u);
                    const u32 stream = platform::mpeg_register_stream(game, word(game, self + 0x244u), 0u, channel);
                    if (stream == 0u) { teardown(); return; }
                    const u32 es = platform::mpeg_malloc_avc_es_buf(game, word(game, self + 0x244u));
                    if (platform::mpeg_init_au(game, word(game, self + 0x244u), es, au) != 0) { teardown(); return; }
                    const u32 packets = word(game, self + 0x518u);
                    ++videos;
                    const u32 pictures = allocate_aligned_with_retry(game, 0x40u, (packets << 13) + (packets << 17));
                    put(game, video + 0x410u, pictures);
                    put(game, video + 0x3F4u, stream);
                    put(game, video + 0x3ECu, es);
                    put(game, video + 0x3E4u, self);
                    put(game, video + 0x3F0u, au);
                    put(game, video + 0x3F8u, word(game, sp + 0x890u));
                    const u32 mpeg = word(game, self + 0x244u);
                    const u32 width = word(game, sp + 0x38u);
                    const u32 height = word(game, sp + 0x3Cu);
                    const u32 start = word(game, sp + 0x10u);
                    put(game, video + 0x3E8u, mpeg);
                    put(game, video + 0x3FCu, width);
                    put8(game, video + 0x41Du, 0u);
                    put(game, video + 0x400u, height);
                    put(game, video + 0x408u, start);
                    put(game, video + 0x404u, 0x200u);
                    put8(game, video + 0x414u, 1u);
                    put(game, video + 0x418u, 0u);
                    put8(game, video + 0x41Cu, 0u);
                    put(game, video + 0x40Cu, 0u);
                    put8(game, video + 0x415u, 0u);
                    put8(game, video + 0x416u, 0u);
                    video += 0xECu;
                }
            } else if (type > 0 && type < 3 && audios == 0u) {
                const u32 channel = word(game, sp + 0x24u);
                const u32 stream = platform::mpeg_register_stream(game, word(game, self + 0x244u), static_cast<u32>(type), channel);
                if (stream == 0u) { teardown(); return; }
                const u32 query = word(game, sp + 0x20u) == 1u ? platform::stub::mpeg_query_atrac_es_size : platform::stub::mpeg_query_pcm_es_size;
                call_address(game, query, {word(game, self + 0x244u), sp + 0x18u, sp + 0x1Cu});
                const u32 es = static_cast<u32>(gt_libc_memalign(game, 0x40u, word(game, sp + 0x18u)));
                if (es == 0u) { teardown(); return; }
                if (platform::mpeg_init_au(game, word(game, self + 0x244u), es, au) != 0) { teardown(); return; }
                const u32 final_type = word(game, sp + 0x20u);
                put(game, audio + 0x4DCu, stream);
                ++audios;
                put(game, audio + 0x4ECu, final_type != 1u ? 1u : 0u);
                put(game, audio + 0x4D4u, es);
                put(game, audio + 0x4CCu, self);
                put(game, audio + 0x4D8u, au);
                put(game, audio + 0x4E0u, word(game, sp + 0x890u));
                const u32 mpeg = word(game, self + 0x244u);
                const u32 start = word(game, sp + 0x10u);
                put8(game, audio + 0x4F5u, 0u);
                put(game, audio + 0x4D0u, mpeg);
                put8(game, audio + 0x4F4u, 0u);
                put(game, audio + 0x4E4u, start);
                put8(game, audio + 0x50Eu, 0u);
                put8(game, audio + 0x4E8u, 1u);
                put8(game, audio + 0x50Du, 0u);
                put(game, audio + 0x4F0u, 0u);
                put_float(game, audio + 0x4F8u, 1.0f);
                put(game, audio + 0x4FCu, 0u);
                put(game, audio + 0x508u, 0u);
                put8(game, audio + 0x50Cu, 0u);
                put(game, audio + 0x500u, start);
                put8(game, audio + 0x4E9u, 0u);
                put8(game, audio + 0x4EAu, 0u);
                audio += 0xF0u;
            }
            au += 0x40u;
            put(game, sp + 0x890u, word(game, sp + 0x890u) + 1u);
        } while (word(game, sp + 0x890u) != word(game, sp + 0x894u));
    }
    put8(game, self + 0x162u, 1u);
    self->video_count = videos;
    self->audio_count = audios;
}

// 0x08ACE4F4 (a0 = object): stores the vtable 0x08CD6B28 at +0 and runs the teardown of the sub-object ranges
// (+0x4A0/+0x474/+0x448/+0x420, +0x3B8/+0x38C/+0x360/+0x334) unless they are empty, then +0x164/+0x40; the rest goes on
// in 0x08B64654.
GT_FUNCTION(0x08ACE4F4u, Class_08CD6B28_destroy_and_free, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD6B28;
    tear_down_mpeg_player(game, self);
    platform::mpeg_finish(game);
    unload_module_2(game, address_of(self->member_c));
    unload_module_2(game, address_of(self->f18));
    unload_module_2(game, address_of(self->member_a));
    const Ptr<Object_08ACD7F4_1> end = self + 0x420u;
    if (end != self + 0x510u) {
        LightMutex_delete_mutex(game, self + 0x4A0u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        LightMutex_delete_mutex(game, end);
    }
    const Ptr<Object_08ACD404_1> middle = self + 0x334u;
    if (middle != end) {
        LightMutex_delete_mutex(game, self + 0x3B8u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
    }
    LightMutex_delete_mutex(game, self + 0x164u);
    Class_08CD7B80_destroy(game, address_of(self->movie_file));
    frame.close();
    operator_delete(game, self);
}

// func_08ABFA0C with other constants:
GT_FUNCTION(0x08ACE6D4u, func_08ACE6D4, Word, (Game &game, Ptr<Object_08ACE5CC_1> self)) {
    return run_audio_output_loop(game, word(game, self + 0xACu), self);
}

GT_FUNCTION(0x08ACE760u, func_08ACE760, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    stop_worker_thread_3(game, self);
}

// Starts the member at +0x164 and marks the object running.
GT_FUNCTION(0x08ACE768u, mark_running, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    const Ptr<Object_08ACD7F4_1> member = self + 0x164u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, member);
        self->is_running = 1u;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, member));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08ACE7A8: re-initialise a table object.
//
// a0 = this. 08C7ADA8(this + 0x1C0) looks a list entry up (a null answer just returns v0 = 0) and
// 08C7ADA0(this + 0x1C0, entry, entry) reports a code: a negative or zero one finishes with a tail call of
// 08ACE768(this). Otherwise the word at +0x328 records of 0xEC bytes from +0x334 are walked with 08ACD4F0 and the
// word at +0x32C records of 0xF0 bytes from +0x420 with 08ACD8B4 (both counts re-read per iteration, as the asm
// does). v0 = the +0x32C word when it is not positive, else 0.
// ---------------------------------------------------------------------------------------------------------------
GT_FUNCTION(0x08ACE7A8u, feed_ringbuffer_and_wake_waiters, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    bool release = false;
    {
        GT_FRAME(0x10u);
        const u32 entry = platform::mpeg_ringbuffer_available_size(game, self + 0x1C0u);
        if (entry == 0u) return;  // v0 = 0, the lookup's answer
        const s32 code = platform::mpeg_ringbuffer_put(game, self + 0x1C0u, entry, entry);
        if (code <= 0) {
            release = true;
        } else {
            s32 index = 0;
            while (index < static_cast<s32>(self->video_count)) {
                signal_waiter_if_flag_taken(game, self, self + 0x334u + static_cast<u32>(index) * 0xECu);
                ++index;
            }
            const u32 count = self->audio_count;
            if (static_cast<s32>(count) <= 0) {
                return;
            }
            index = 0;
            while (index < static_cast<s32>(self->audio_count)) {
                take_flag_and_wake_waiter(game, self, self + 0x420u + static_cast<u32>(index) * 0xF0u);
                ++index;
            }
              // the loop's `slt` on the last iteration
            return;
        }
    }
    if (release) mark_running(game, self);
}

GT_FUNCTION(0x08ACE964u, func_08ACE964, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    return run_ringbuffer_feed_loop(game, self);
}

// 0x08ACEA8C (a0 unused, a1 = the object at +0xD8 float / +0xE4 buffer / +0xE8 handle / +0xED byte):
// gt_libc_memalign(0x40, 0x2000) allocates the buffer (stored at +0xE4) that gt_libc_memset clears and allocate_channel_slot
// (0, 2, buffer, 0x2000) registers; set_channel_volumes_from_floats(0, f12 = f13 = the float at +0xD8) starts it, the byte at +0xED
// is set, and a four-word descriptor on the frame (0, 0x2800, 0x08ACE6D4, the object) goes to
// create_tagged_thread_record(descriptor + 8, descriptor, func_08B2E134(get_ranged_priority(3, -1)), 0), whose answer is the handle at
// +0xE8. v0 = that answer.
GT_FUNCTION(0x08ACEA8Cu, start_audio_output_thread, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACEA1C_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const Ptr<u8> buffer = static_cast<u32>(gt_libc_memalign(game, 0x40u, 0x2000u));
    self->buffer = buffer;
    gt_libc_memset(game, buffer, 0u, 0x2000u);
    allocate_channel_slot(game, 0u, 2u, self->buffer, 0x2000u);
    const float value = self->fD8;
    set_channel_volumes_from_floats(game, 0u, value, value);
    self->fED = 1u;
    local_0[0] = 0u;
    local_0[1] = 0x2800u;
    put(game, frame.at(8u), 0x08ACE6D4u);
    put(game, frame.at(0xCu), self);
    const u32 ticket = get_ranged_priority(game, 3u, 0xFFFFFFFFu);
    const u32 handle = func_08B2E134(game, ticket);
    const u32 answer = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), handle, 0u);
    self->answer = answer;
}

// 0x08ACEB40 (a0 = the table base, a1 = an element index, a2 = the caller's pointer): the element is 0xF0 bytes
// ((index << 8) - (index << 4), as the asm builds it); when its flag byte at +0x4F5 is zero, sets it, stores a2 at
// +0x4C8, calls 0x08B24238(a2), then 0x08ACEA1C and tail-calls 0x08ACEA8C with (a0, element + 0x420). The already-set
// path returns the flag byte in v0.
GT_FUNCTION(0x08ACEB40u, start_element_threads_once, Void, (Game &game, Ptr<Object_08ACCB50> self, u32 index, Ptr<Object_08ACEB40_2> argument_value)) {
    GT_FRAME(0x10u);
    const u32 offset = (index << 8) - (index << 4);
    const Ptr<Object_08ACEB40_element> element = self + offset;
    const Ptr<Object_08ACEA1C_1> table = self + offset + 0x420u;
    const u32 flag = element->f4F5;
    if (flag != 0u) {
        return;
    }
    element->f4F5 = 1u;
    element->f4C8 = argument_value;
    reset_fields_and_flags(game, argument_value);
    start_element_tagged_worker(game, self, table);
    frame.close();
    start_audio_output_thread(game, self, table);
}

// 0x08ACEBC4 (a0 = this): stores the vtable, runs the member initialisers, clears the flags and the counters, tail-calls nothing.
GT_FUNCTION(0x08ACEBC4u, Class_08CD6B28_construct, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B2EDD4> member_a = address_of(self->member_a);
    const Ptr<Object_08B2EDD4> member_b = address_of(self->f18);
    const Ptr<Object_08B2EDD4> member_c = address_of(self->member_c);
    self->method_table = methods_08CD6B28;
    init_module_entry(game, member_a, 2u, 0x300u);
    init_module_entry(game, member_b, 2u, 0x303u);
    init_module_from_path(game, member_c, text_08CB49D4);
    Class_08CD7B80_construct(game, address_of(self->movie_file));
    put8(game, self + 0x160u, 0u);
    put8(game, self + 0x162u, 0u);
    LightMutex_create(game, self + 0x164u);
    put(game, self + 0x244u, self + 0x240u);
    self->worker_thread_handle = 0u;
    self->mpeg_data = 0u;
    self->ring_data = 0u;
    self->copy = 0u;
    self->video_count = 0u;
    self->audio_count = 0u;
    self->f330 = 0u;
    RecursiveLock_reset(game, self + 0x334u);
    RecursiveLock_reset(game, address_of(self->f360));
    RecursiveLock_reset(game, self + 0x38Cu);
    LightMutex_create(game, self + 0x3B8u);
    LightMutex_create(game, self + 0x420u);
    RecursiveLock_reset(game, self + 0x448u);
    RecursiveLock_reset(game, address_of(self->f474));
    LightMutex_create(game, self + 0x4A0u);
    put(game, self + 0x510u, 4u);
    put(game, self + 0x514u, 0xFFFFFFFFu);
    put(game, self + 0x518u, 0u);
    step_module_load(game, member_a);
    step_module_load(game, member_b);
    step_module_load(game, member_c);
    const u32 result = platform::mpeg_init(game);
    put(game, self + 0x240u, 0u);
    return result;
}

// 0x208 (0x08ACEE34, a0 = object): stores the vtable 0x08CD6B28 at +0 and runs 0x08ACDD14, platform::mpeg_finish and 0x08B2EE2C
// on +0x2C, +0x18 and +4. Unless this+0x420 is the address of its second half (+0x510) it also runs 0x08B28DC4 on
// +0x4A0, 0x08B28BE0 on +0x474 and +0x448 and 0x08B28DC4 on +0x420; unless this+0x334 is that same address, 0x08B28DC4
// on +0x3B8 and 0x08B28BE0 on +0x38C, +0x360 and +0x334. 0x08B28DC4(+0x164) runs either way and the work goes on in
// 0x08B0C808(this + 0x40).
GT_FUNCTION(0x08ACEE34u, tear_down_mpeg_player_object, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    const Ptr<Object_08ACD7F4_1> first_block = self + 0x420u;
    const Ptr<Object_08ACD404_1> second_block = self + 0x334u;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD6B28;
        tear_down_mpeg_player(game, self);
        platform::mpeg_finish(game);
        unload_module_2(game, address_of(self->member_c));
        unload_module_2(game, address_of(self->f18));
        unload_module_2(game, address_of(self->member_a));
        if (first_block != 0u && first_block != self + 0x510u) {
            LightMutex_delete_mutex(game, self + 0x4A0u);
            func_08B28BE0(game);
            func_08B28BE0(game);
            LightMutex_delete_mutex(game, first_block);
        }
        if (second_block != 0u && second_block != first_block) {
            LightMutex_delete_mutex(game, self + 0x3B8u);
            func_08B28BE0(game);
            func_08B28BE0(game);
            func_08B28BE0(game);
        }
        LightMutex_delete_mutex(game, self + 0x164u);
    }
    return Class_08CD7B80_destroy(game, address_of(self->movie_file));
}

// 0x08ACEF04 (a0 = this): destructor: vtable 0x08CD6B28; 0x08ACDD14(this), platform::mpeg_finish(), the three 0x08B2EE2C members (+0x2C, +0x18,
// +4), the two inline tables at +0x420 / +0x334 (each with its own two sub-tables, unless it is null or the table after it) and
// 0x08B28DC4(+0x164); ends with a tail call 0x08B0C808(this + 0x40).
GT_FUNCTION(0x08ACEF04u, Class_08CD6B28_destroy, Word, (Game &game, Ptr<Object_08ACCB50> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACD7F4_1> first = self + 0x420u;
        const Ptr<Object_08ACD404_1> second = self + 0x334u;
        self->method_table = methods_08CD6B28;
        tear_down_mpeg_player(game, self);
        platform::mpeg_finish(game);
        unload_module_2(game, address_of(self->member_c));
        unload_module_2(game, address_of(self->f18));
        unload_module_2(game, address_of(self->member_a));
        if (first != 0u && first != self + 0x510u) {
            LightMutex_delete_mutex(game, self + 0x4A0u);
            func_08B28BE0(game);
            func_08B28BE0(game);
            LightMutex_delete_mutex(game, first);
        }
        if (second != 0u && second != first) {
            LightMutex_delete_mutex(game, self + 0x3B8u);
            func_08B28BE0(game);
            func_08B28BE0(game);
            func_08B28BE0(game);
        }
        LightMutex_delete_mutex(game, self + 0x164u);
    }
    return Class_08CD7B80_destroy(game, address_of(self->movie_file));
}

// ---- 0x08ACEFD4 ----
// 0x08B5A344(0) and 0x08AF4EA8(this + 0xFC) run, then 0x08B599E0(1) finishes (the argument is loaded before the frame
// is popped).
GT_FUNCTION(0x08ACEFD4u, Class_08CD6B38_start_screen_rendering, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    GT_FRAME(0x10u);
    render::start_library(game);
    create_screen_pictures(game, self + 0xFCu);
    frame.close();
    return render::wait_vblanks(game, 0x1u);
}

GT_FUNCTION(0x08ACF008u, func_08ACF008, Word, (Game &game)) {
    return render::stop_library(game);
}

GT_FUNCTION(0x08ACF12Cu, func_08ACF12C, Void, (Game &game)) {
    render::end_list(game);
}

GT_FUNCTION(0x08ACF134u, func_08ACF134, Word, (Game &, u32 self)) {
    return self + 1320u;
}

GT_FUNCTION(0x08ACF13Cu, func_08ACF13C, Word, (Game &, u32 self)) {
    return self + 1528u;
}

GT_FUNCTION(0x08ACF144u, func_08ACF144, Void, (Game &)) {
}

GT_FUNCTION(0x08ACF14Cu, func_08ACF14C, Float, (Game &)) {
    return std::bit_cast<float>(0x3FE1E1E2u);
}

// func_08886E98 with other constants:
GT_FUNCTION(0x08ACF160u, func_08ACF160, Float, (Game &)) {
    return std::bit_cast<float>(0x3C88AB7Cu);
}

GT_FUNCTION(0x08ACF174u, func_08ACF174, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08ACF17Cu, func_08ACF17C, Void, (Game &)) {
}

GT_FUNCTION(0x08ACF184u, func_08ACF184, Word, (Game &game, Ptr<Object_08ACF184> self, u32 a1)) {
    return set_flag_and_run_subobjects(game, address_of(self->subobjects), a1 & 0xFFu);
}

// Scales the integer at +0xF0 to seconds, hands it to four setters of one global object and finishes the screen setup.
GT_FUNCTION(0x08ACF2D4u, Class_08CD6B38_render_screen_frame, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    GT_FRAME(0x20u);
    const float seconds = hot::psp_mul(static_cast<float>(static_cast<s32>(self->lock.channel.first_node)), std::bit_cast<float>(0x358637BDu));
    run_first_entry_callback(game, table_screen_frame_callbacks);
    run_second_entry_callback(game, table_screen_frame_callbacks);
    run_first_timed_entry_callback(game, table_screen_frame_callbacks, seconds);
    run_second_timed_entry_callback(game, table_screen_frame_callbacks, seconds);
    run_third_timed_entry_callback(game, table_screen_frame_callbacks, seconds);
    render::lock(game);
    begin_next_frame(game, self);
    for_each_entry(game, &g_screen_frame_entries, 0x08ABFC28u);
    func_08ACF12C(game);
    sleep_microseconds(game, 0x320u);
    render::wait_for_list(game);
    frame.close();
    return render::unlock(game);
}

// Class_08CD6B38_queue_sound_item(this, const shared *item): appends a copy of the shared pointer (use count +1) to the
// current bank's queue (sound_queue by +0xF8), starting a 136-byte chunk (gt_libc_malloc) when needed.
GT_FUNCTION(0x08ACF7ECu, Class_08CD6B38_queue_sound_item, Void, (Game &game, Ptr<Object_08ACEFD4> self, Ptr<Object_08ACF7EC_1> item)) {
    const u32 queue = (self + 128u + self->lock.channel.owner_thread * 24u);
    const Ptr<Object_08ACF49C_chunk> chunk = queue + 20u;
    const Ptr<Object_08ACF49C_cursor> cursor = queue + 24u;
    {
        GT_FRAME(0x20u);
        if (const Ptr<Object_08ACF49C_at_> current = chunk->head; current == 0u) {
            const Ptr<Object_08ACF49C_at_> block = static_cast<u32>(gt_libc_malloc(game, 136u));
            block->previous = 0u;
            block->f84 = 0u;
            chunk->head = block;
            cursor->current = block;
            put(game, queue + 12u, chunk->head);
            put(game, queue + 16u, cursor->current);
        } else if (cursor->current == current + 128u) {
            const Ptr<Object_08ACF49C_at_> block = static_cast<u32>(gt_libc_malloc(game, 136u));
            block->previous = current;
            block->f84 = 0u;
            current->f84 = block;
            chunk->head = block;
            cursor->current = block;
        }
    }
    if (const Ptr<Object_08ACF49C_at_> slot = cursor->current; slot != 0u) {
        slot->f0 = item->f0;
        const Ptr<Object_0889B6B0_control> control = item->control;
        slot->control = control;
        if (control != 0u) control->reference_count += 1u;
    }
    const Ptr<Object_08ACF49C_at_> next = cursor->current + 8u;
    cursor->current = next;
    if (const Ptr<Object_08ACF49C_at_> current = chunk->head; next == current + 128u) {
        if (const Ptr<Object_08ACF49C_at_> following = current->f84; following != 0u) {
            cursor->current = following;
            chunk->head = following;
        }
    }
    const u32 answer = word(game, queue + 28u) + 1u;
    put(game, queue + 28u, answer);
}

// 0x08ACF920 (a0 = self): base constructor 0x08ABCEB4 (registers as they arrive), vtable 0x08CD6B38 at +0, two 5-word
// records zeroed from +0x8C and +0xA4, 0x08B1AFB8(self+0xB8), two 0x08AFB4B4 records from self+0xFC and two more from
// self+0x2A4 (0xD4 apart), 0x08AFB4B4(self+0x44C), 0x08B1BC98(self+0x528) and 0x08B1BC98(self+0x5F8); +0xC = 0x8000,
// +0xF0 = 0x3E80, +0xF4 = 0, +0xF8 = 0. v0 = 0x3E80.
GT_FUNCTION(0x08ACF920u, Class_08CD6B38_construct, Word, (Game &game, Ptr<Object_08ACEFD4> self)) {
    GT_FRAME(0x20u);
    Class_08CD62B8_construct(game, pointer_cast<Object_08ABCEB4>(self));
    self->method_table = methods_08CD6B38;
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<u32> record = self + 0x8Cu + i * 0x18u;
        for (u32 j = 0u; j < 5u; ++j) record[j] = 0u;
    }
    func_08B1AFB8(game, address_of(self->lock));
    for (u32 i = 0u; i < 2u; ++i) Class_08CD77F0_construct(game, self + 0xFCu + i * 0xD4u);
    for (u32 i = 0u; i < 2u; ++i) Class_08CD77F0_construct(game, self + 0x2A4u + i * 0xD4u);
    Class_08CD77F0_construct(game, self + 0x44Cu);
    func_08B1BC98(game, address_of(self->f528));
    func_08B1BC98(game, self + 0x5F8u);
    self->fC = 0x8000u;
    self->lock.channel.first_node = 0x3E80u;
    self->lock.channel.last_node = 0u;
    self->lock.channel.owner_thread = 0u;
    return 0x3E80u;
}

// Describes a buffer of 0x20000 bytes with its two ends.
GT_FUNCTION(0x08ACFF00u, init_buffer_descriptor, Word, (Game &game, Ptr<Object_08ACFF00> self)) {
    self->f0 = data_08D00480;
    self->buffer_end = data_08D20480;
    self->buffer_size = 0x20000u;
    self->fC = 0u;
    return 0x20000u;
}

// init_buffer_descriptor with other constants:
GT_FUNCTION(0x08ACFF28u, init_buffer_descriptor_copy, Word, (Game &game, Ptr<Object_08ACFF28> self)) {
    self->buffer_start = data_08D00480;
    self->buffer_end = data_08D20480;
    self->buffer_size = 0x20000u;
    self->fC = 0u;
    return 0x20000u;
}

GT_FUNCTION(0x08ACFF50u, initialize_static_descriptor, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return init_buffer_descriptor(game, pointer_cast<Object_08ACFF00>(&g_buffer_descriptor_table));
    return 0xFFFFu;
}

// Class_08CD6B88_construct_2 with other constants:
GT_FUNCTION(0x08ACFF80u, Class_08CD6B88_construct, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
    }
    self->method_table = methods_08CD6B88;
    self->f60 = 0u;
}

// 0x08ACFFC4: v0 = 0x08CD6B88 (its vtable) is stored at *self, then the base destructor 0x08AC0194 runs on the object.
GT_FUNCTION(0x08ACFFC4u, func_08ACFFC4, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    self->method_table = methods_08CD6B88;
    func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
}

GT_FUNCTION(0x08ACFFD4u, func_08ACFFD4, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    self->method_table = methods_08CD6B88;
    func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
}

GT_FUNCTION(0x08ACFFE4u, Class_08CD6B88_destroy, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    self->method_table = methods_08CD6B88;
    {
        GT_FRAME(0x10u);
        func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
    }
    operator_delete(game, self);
}

} // namespace gt::game
