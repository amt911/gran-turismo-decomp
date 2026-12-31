// Structured rewrites of functions from 08ACBFF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/films.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the object self (a0): sets byte +0x305, clears +0x306 and +0x304, builds a record {0, 0x08ACE964, self, 0x800},
// gets an id from 0x08B2E314(3, 0) -> 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0x300.
GT_FUNCTION(0x08ACCCB4u, start_self_tagged_worker, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    self->enabled = 1u;
    self->stop_requested = 0u;
    self->is_running = 0u;
    local_0[0] = 0u;
    local_0[1] = 0x800u;
    put(game, frame.at(8u), 0x08ACE964u);
    put(game, frame.at(0xCu), self);
    const u32 answer = get_ranged_priority(game, 3u, 0u);
    const u32 id = func_08B2E134(game, answer);
    const u32 handle = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), id, 0u);
    self->worker_thread_handle = handle;
}

// Per-slot update: the slot at base + 236 * index has a flag byte at +0x41D. When set, calls 0x08ACD4F0(base, slot + 0x334)
// and 0x08ACD404(base, slot + 0x334) and clears the flag. v0 = 236 * index when nothing is done, else the last call's v0.
GT_FUNCTION(0x08ACD55Cu, stop_slot_worker_if_active, Void, (Game &game, Ptr<Object_08ACCB50> base, u32 index)) {
    GT_FRAME(0x10u);
    const u32 offset = index * 236u;
    const Ptr<Object_08ACD55C_slot> slot = base + offset;
    const Ptr<Object_08ACD404_1> entry = address_of(slot->f334);
    const u32 flag = u8_at(game, slot + 0x41Du);
    if (flag != 0u) {
        signal_waiter_if_flag_taken(game, base, entry);
        stop_worker_thread(game, base, entry);
        put8(game, slot + 0x41Du, 0u);
    }
}

// Releases the pending pointer at self(a1) + 0xD0 (cleared first). When it was set: 0x08B344E0(self + 0x80), clears byte +0xD4,
// 0x08B3457C(self + 0x80) and tail-calls 0x08B1B99C(pointer).
GT_FUNCTION(0x08ACD7F4u, stop_worker_thread_2, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD7F4_1> self)) {
    const u32 pending = self->channel.fA8;
    self->channel.fA8 = 0u;
    if (pending == 0u) return;
    u32 released;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self + 0x80u);
        put8(game, self + 0xD4u, 0u);
        gt_libc_page_heap_heap_unlock(game, self + 0x80u);
        released = pending;
    }
    destroy_and_delete_global_thread(game, released);
}

// a0 = base, a1 = index: the record at base + 240 * index has a byte at +0x4F5; when zero, returns 0. Otherwise runs
// 0x08ACD8B4(base, entry), 0x08B24278(word at record+0x4C8), 0x08ACDC00(base, entry), 0x08ACD7F4(base, entry) (entry =
// record + 0x420), clears the byte and returns the last call's v0.
GT_FUNCTION(0x08ACDC90u, shut_down_channel_if_active, Void, (Game &game, Ptr<Object_08ACCB50> base, u32 index)) {
    const u32 record = base + index * 240u;
    const Ptr<Object_08ACD7F4_1> entry = record + 0x420u;
    if (u8_at(game, record + 0x4F5u) == 0u) {
        return;
    }
    GT_FRAME(0x10u);
    take_flag_and_wake_waiter(game, base, entry);
    set_flag_and_signal_waiters(game, word(game, record + 0x4C8u));
    stop_channel_and_free_buffer(game, base, entry);
    stop_worker_thread_2(game, base, entry);
    put8(game, record + 0x4F5u, 0u);
}

// Object self (a1): sets byte +0xD4, builds a record {0, 0x08ACDBF4, self, 0x2800}, gets an id via 0x08B2E314(3, 0) ->
// 0x08B2E134 and stores 0x08B1B92C(&record, &flags, id, 0) at self + 0xD0.
GT_FUNCTION(0x08ACEA1Cu, start_element_tagged_worker, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACEA1C_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    self->fD4 = 1u;
    local_0[0] = 0u;
    local_0[1] = 0x2800u;
    put(game, frame.at(8u), 0x08ACDBF4u);
    put(game, frame.at(0xCu), self);
    const u32 answer = get_ranged_priority(game, 3u, 0u);
    const u32 id = func_08B2E134(game, answer);
    const u32 handle = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), id, 0u);
    self->worker_handle = handle;
}

// Constructor of the large record self (a0): stores vtable 0x08CD6B28 at word(self), sets up the sub-objects at +4, +0x18,
// +0x2C and +0x40, clears bytes +0x160 and +0x162, initialises the blocks from +0x164 on, links +0x244 = self + 0x240,
// zeroes +0x300..+0x330, sets +0x510 = 4, +0x514 = -1, +0x518 = 0, releases +4/+0x18/+0x2C (0x08B2EEB8), calls
// platform::mpeg_init() and clears word(self + 0x240). v0 = platform::mpeg_init's answer.
GT_FUNCTION(0x08ACECFCu, Class_08CD6B28_construct_2, Void, (Game &game, Ptr<Object_08ACCB50> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD6B28;
    init_module_entry(game, address_of(self->member_a), 2u, 0x300u);
    init_module_entry(game, address_of(self->f18), 2u, 0x303u);
    init_module_from_path(game, address_of(self->member_c), text_08CB49D4);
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
    step_module_load(game, address_of(self->member_a));
    step_module_load(game, address_of(self->f18));
    step_module_load(game, address_of(self->member_c));
    platform::mpeg_init(game);
    put(game, self + 0x240u, 0u);
}

// Fills the settings record self (a0): this[0] = -2, words +0x420/+0x424/+0x428 = 1, float +0x42C = 4.0f, bytes +0x10
// and +0xC = 1, word +8 = 0x20, bytes +4, +6, +0xD, +0xE, +0xF and words +0x414, +0x418, +0x41C, +0x430 = 0; formats the
// name at +0x11 via 0x08B2DE38(buf, 0x20) and 0x08B37640(self + 0x11, 0x08CB49E0, buf); copies the 5 bytes at 0x08CB4A00
// to self + 0x211. v0 = first four source bytes, v1 = the fifth.
GT_FUNCTION(0x08AD04ACu, set_default_settings_3, Void, (Game &game, Ptr<Object_08AD04AC> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    self->f0 = 0xFFFFFFFEu;
    self->f428 = 1u;
    self->f420 = 1u;
    self->f424 = 1u;
    self->f10 = 1u;
    self->f42C = 4.0f;
    self->fC = 1u;
    self->f8 = 0x20u;
    self->f4 = 0u;
    self->f6 = 0u;
    self->fD = 0u;
    self->fE = 0u;
    self->fF = 0u;
    self->f414 = 0u;
    self->f418 = 0u;
    self->f41C = 0u;
    self->f430 = 0u;
    copy_constant_string(game, &local_0, 0x20u);
    gt_libc_sprintf(game, self + 0x11u, text_08CB49E0, address_of(local_0));
    const u32 first = unaligned_word(game, table_default_settings);
    put_unaligned(game, self + 0x211u, first);
    const u32 fifth = g_08CB4A04;
    self->f215 = fifth;
}

// Resets the record self (a0), leaf: zeroes the 12-byte blocks at +0x40, +0x4C, +0x58, +0x64 except floats 1.0 at +0x54
// and +0x5C; word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
GT_FUNCTION(0x08AD1098u, reset_08ad1528_record_fields, Void, (Game &game, Ptr<Object_08AD1098> self)) {
    self->f70 = 0u;
    self->f74 = 1.0f;
    self->f78 = 0u;
    self->f79 = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f50 = 0u;
    self->f54 = 1.0f;
    self->f58 = 0u;
    self->f5C = 1.0f;
    self->f60 = 0u;
    self->f64 = 0u;
    self->f68 = 0u;
    self->f6C = 0u;
}

// Same reset as 0x08AD1098 (self in a0): zeroes the blocks at +0x40, +0x4C, +0x58, +0x64 with floats 1.0 at +0x54 and
// +0x5C, word 0 at +0x70, float 1.0 at +0x74, bytes 0 at +0x78 and +0x79.
GT_FUNCTION(0x08AD1168u, reset_record_returning_first_block, Word, (Game &game, Ptr<Object_08AD1168> self)) {
    self->f70 = 0u;
    self->f74 = 1.0f;
    self->f78 = 0u;
    self->f79 = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f50 = 0u;
    self->f54 = 1.0f;
    self->f58 = 0u;
    self->f5C = 1.0f;
    self->f60 = 0u;
    self->f64 = 0u;
    self->f68 = 0u;
    self->f6C = 0u;
    return self + 0x40u;
}

} // namespace gt::game
