// Structured rewrites of functions from 08ACAA20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/films.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACAA20 {

using namespace gt::game::structured;

} // namespace st_08ACAA20
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ACAA20;

// Scans the directory `path` (a1) and copies up to `limit` (a3) matching file entries (name, then the size word) into 0x44-byte
// records (a2); the number copied goes to *count_out (t0) at the end of the listing. Stops after 0x80 matches.
GT_FUNCTION(0x08ACAA20u, list_matching_files, Word, (Game &game, Ptr<Object_08ACA300>, u32 path, Ptr<Object_08ACA300> records, u32 limit, Ptr<Object_08ACAA20_4> count_out)) {
    GT_FRAME(0x190u);
    if (path == 0u || (records != 0u && limit == 0u) || count_out == 0u) {
        return 0x80001000u;
    }
    count_out->f0 = 0u;
    const s32 handle = platform::dopen(game, path);
    if (handle < 0) {
        return translate_error_code(game, handle);
    }
    const u32 entry = frame.at(0u);
    const u32 name = frame.at(0x58u);
    u32 stored = 0u;
    u32 matched = 0u;
    for (;;) {
        put(game, frame.at(0x158u), 0u);
        const s32 status = platform::dread(game, handle, entry);
        if (status < 0) break;
        if (status == 0) {
            count_out->f0 = stored;
            break;
        }
        if (gt_libc_strcmp(game, name, table_skipped_filename) == 0u) continue;
        if (gt_libc_strcmp(game, name, text_08CB49C4) == 0u) continue;
        if ((word(game, entry) & 0xF000u) != 0x2000u) continue;
        const u32 length = gt_libc_strlen(game, name);
        if (length < 8u) continue;
        if (compare_prefix_ignoring_case(game, name, text_08CB49C8, 3u) != 0u) continue;
        if (compare_prefix_ignoring_case(game, name + length - 5u, text_08CB49CC, 5u) != 0u) continue;
        if (records != 0u && stored < limit) {
            const Ptr<Object_08ACAA20_record> record = address_of(records->records[stored]);
            libc_strncpy(game, address_of(record->name), name, 0x40u);
            ++stored;
            record->f40 = word(game, frame.at(8u));
        }
        if (++matched >= 0x80u) break;
    }
    platform::dclose(game, handle);
    return 0u;
}

// Checks the handle (a1): 0x80001000 when it is null or fails 0x08ACA4BC, 0x80001005 when what 0x08B3412C returns differs from
// the word at handle+4, else 0.
GT_FUNCTION(0x08ACAD3Cu, check_handle_is_current, Word, (Game &game, u32, Ptr<Object_08ACAD3C_1> handle)) {
    GT_FRAME(0x10u);
    if (handle == 0u || func_08ACA4BC(game, address_of(handle->f0)) == 0u) {
        return 0x80001000u;
    }
    const u32 current = func_08B3412C(game);
    return current != handle->generation ? 0x80001005u : 0u;
}

// Restarts the object (a0) with `value` (a1): resets it, stores the value, runs virtual +0x1C and sets the flag at +0x8C, all
// between 0x08B34888 and 0x08B34B24 on its member at +0x60.
GT_FUNCTION(0x08ACB548u, restart_with_value, Void, (Game &game, Ptr<Object_08ACB484> object, Ptr<Object_08A1CDBC> value)) {
    const Ptr<Object_08ACD404_1> member = address_of(object->f60);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, member);
        run_while_flag_then_take(game, object);
        object->f60.node.f8.count = value;
        object->f60.node.f4 = 0u;
        call_virtual(game, object, 0x1Cu, {object});
        put8(game, object + 0x8Cu, 1u);
    }
    RecursiveLock_release(game, member);
}

// Makes sure the object at 0x08D69170 is open, lets 0x08ACB910 fill a block for this object (a0) and, if it does, hands the
// block to 0x08ACBC78 with its word +0x30 cleared.
GT_FUNCTION(0x08ACC070u, request_connect_infrastructure, Word, (Game &game, Ptr<Object_08ACB910> object)) {
    GT_FRAME(0x60u);
    if (func_08B319A4(game) == 0u) {
        const u32 opened = Class_08CDA730_switch_network_mode(game, &g_network_manager, 1u);
        if (opened == 0u) return 0u;
    }
    GT_LOCAL(Object_08ACB788_1, block, 0u);
    if (initialize_record_from_global_table(game, object, pointer_cast<Object_08ACB910_1>(&block)) == 0u) {
        return 0u;
    }
    block.requests[3].f0 = 0u;
    return start_with_record_if_idle(game, object, &block);
}

// Runs platform::psmf_specify_stream on the member at +0x2C8 of the object (object) and, if that succeeds, platform::psmf_get_ep_with_timestamp with `value` (a2) and a scratch
// buffer. Returns 1 only when both returned 0.
GT_FUNCTION(0x08ACCE9Cu, find_stream_entry_point, Word, (Game &game, Ptr<Object_08ACCB50> object, u32 stream_number, u32 value)) {
    const u32 member = object + 0x2C8u;
    GT_FRAME(0x20u);
    bool done = false;
    if (platform::psmf_specify_stream(game, member, stream_number) == 0) done = platform::psmf_get_ep_with_timestamp(game, member, value, frame.at(0u)) == 0;
    return done ? 1u : 0u;
}

// Sets (flag flag_word nonzero) or clears the byte at +0x50C of every 0xF0-byte entry of the object (a0, count at +0x32C) under the
// entry's mutex at +0x4A0; when clearing, 0x08B28C74 then runs on every entry at +0x448.
GT_FUNCTION(0x08ACD2ECu, set_all_entry_flags_2, Void, (Game &game, Ptr<Object_08ACCB50> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const s32 count = signed_of(object->audio_count);
    if (count <= 0) {
        return;
    }
    const u32 value = flag != 0u ? 1u : 0u;
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(object->audio_count); ++index, offset += 0xF0u) {
        gt_libc_page_heap_heap_lock(game, object + 0x4A0u + offset);
        put8(game, object + offset + 0x50Cu, value);
        gt_libc_page_heap_heap_unlock(game, object + 0x4A0u + offset);
    }
    if (flag == 0u) {
        Ptr<Object_08ACD404_1> entry = object + 0x448u;
        for (s32 index = 0; index < signed_of(object->audio_count); ++index, ++entry) {
            signal_waiter_locked(game, entry);
        }
    }
}

// Starts a thread-like job for the object (a1): marks it at +0xE8, builds its parameters on the stack (entry 0x08ACD7E8,
// 0x800, the object) and stores what 0x08B1B92C creates at +0xE4.
GT_FUNCTION(0x08ACE96Cu, start_record_tagged_worker, Void, (Game &game, Ptr<Object_08ACCB50>, Ptr<Object_08ACD404_1> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    object->fE8 = 1u;
    local_0[1] = 0x800u;
    put(game, frame.at(0xCu), object);
    put(game, frame.at(8u), 0x08ACD7E8u);
    local_0[0] = 0u;
    const u32 first = get_ranged_priority(game, 3u, 0xFFFFFFFEu);
    const u32 second = func_08B2E134(game, first);
    const u32 created = create_tagged_thread_record(game, frame.at(8u), address_of(local_0[0]), second, 0u);
    object->reference = created;
}

// Forwards to the virtual function at +0x4C of the object (a0), arguments unchanged.
GT_FUNCTION(0x08AD0028u, func_08AD0028, Word, (Game &game, Ptr<Object_08AD0028> object)) {
    const Ptr<Object_08AD0028_table> table = object->table;
    low_word_before(game, table);
    return call_address(game, table->function_pointer, {object}).v0;
}

// Calls 0x08B32228 on the object at 0x08D69170, then passes what 0x08ABDC6C returns to 0x08B319B8 on the same object.
GT_FUNCTION(0x08AD083Cu, pass_product_number_to_network, Void, (Game &game)) {
    Ptr<u8> found = 0u;
    {
        GT_FRAME(0x10u);
        Class_08CDA730_initialize_network_once(game, &g_network_manager);
        found = get_product_number_short(game);
    }
    func_08B319B8(game, pointer_cast<Object_08B319B8>(&g_network_manager), found);
}

// Runs 0x08B2F0D4 with the caller's arguments, then the virtual function at +0x24 of the singleton at 0x08CFFAAC.
GT_FUNCTION(0x08AD0878u, release_thread_and_notify_instance, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        release_global_thread(game);
    }
    const Ptr<Object_08AD0878_object> object = g_global_manager;
      // the high half of the singleton's address
    call_address(game, object->method_table->f24, {object});
}

// Level follower in decibels for the state (a0) over time step f12: moves the level (+4) toward the target made from +0 and the
// rate (+0xC), at the attack (+0x14) or release (+0x10) speed, capped at +0x1C / +0. A zero rate sets the level to 1.
GT_FUNCTION(0x08AD1374u, update_level_envelope, Void, (Game &game, Ptr<Object_08AD1374> state, float step)) {
    GT_FRAME(0x30u);
    const float rate = state->fC;
    if (rate == 0.0f) {
        state->current_level = 1.0f;
        return;
    }
    const float input = state->input;
    float target = 1.0f;
    if (0.0f <= input) {
        const float power = compute_power(game, input, -rate);
        target = psp_mul(power, state->f8);
        if (!(target < 1000.0f)) target = 1000.0f;
    }
    const float speed = state->current_level < target ? float(state->rise_speed) : float(state->fall_speed);
    const float log10_2 = float_of(0x3E9A209Bu);
    float target_db = compute_log2(game, target) * log10_2 * 20.0f;
    if (target_db < -120.0f) target_db = -120.0f;
    float level_db = compute_log2(game, state->current_level) * log10_2 * 20.0f;
    if (level_db < -120.0f) level_db = -120.0f;
    float mix = psp_mul(speed, step);
    if (!(mix < 1.0f)) mix = 1.0f;
    const float mixed_db = level_db + psp_mul(mix, target_db - level_db);
    const float ln_10 = float_of(0x40135D8Eu);
    float level = compute_exponential(game, mixed_db * float_of(0x3D4CCCCDu) * ln_10);
    const float cap = state->cap_value / state->input;
    if (!(level < cap)) level = cap;
    state->current_level = level;
}

} // namespace gt::game

