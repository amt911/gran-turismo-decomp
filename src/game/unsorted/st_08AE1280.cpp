// Structured rewrites of functions from 08AE1280 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE1280 {

using namespace gt::game::structured;

namespace {

// A list node, or 0 when its key at +8 is negative (the end of the list). v0 is left at that test's result.
static u32 live_node_111(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

} // namespace

} // namespace st_08AE1280
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE1280;

// Advances a position from `start` over `length` units, reporting through 0x08AE0CD8 every table entry (0xC bytes, time at +4) passed.
// Arguments: listener, loop start, loop end (negative: none), table, count, start, length, flags pointer (bit 8 set on wrap). Returns the position.
GT_FUNCTION(0x08AE1D6Cu, advance_position_queueing_events, Word,
            (Game &game, u32 listener, u32 loop_start, u32 loop_end, Ptr<Object_08AE1D6C_3> table, s32 count, u32 position, s32 length, Ptr<u32> flags)) {
    GT_FRAME(0x50u);
    if ((loop_start | loop_end) == 0u) {
        loop_start = 0xFFFFFFFFu;
        loop_end = 0xFFFFFFFFu;
    }
    const bool loops = signed_of(loop_end) >= 0;
    for (s32 done = 0; done < length;) {
        s32 span = length - done;
        if (loops) {
            const s32 room = signed_of(loop_end - position);
            if (room < span) span = room;
        }
        const u32 span_end = position + static_cast<u32>(span);
        if (table != 0u && span > 0 && count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const s32 time = table[index].f4;
                if (time >= signed_of(position) && time < signed_of(span_end)) {
                    push_entry_queue_item(game, listener, static_cast<u32>(index));
                }
            }
        }
        position = span_end;
        if (loops && signed_of(span_end) >= signed_of(loop_end)) {
            position = loop_start;
            if (flags != 0u) *flags |= 0x100u;
        }
        done += span;
    }
    return position;
}

// Starts the sound of object a0: gets a channel (0x08AE69F4), sends it a start message built from the object's fields and
// keeps the channel at +0x98 (-1 when none). Returns 1 on success, else 0; an object without a sound id is reported.
GT_FUNCTION(0x08AE2714u, start_object_sound, Word, (Game &game, Ptr<Object_08AE2670> object, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x50u);
    const s32 sound = object->sound;
    object->f98 = 0xFFFFFFFFu;
    if (sound < 0) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91428, 0x73u, text_08C91438, u32(object->f8));
        }
        return 0u;
    }
    const u32 channel = acquire_free_slot(game, 0u, object);
    if (signed_of(channel) < 0) {
        return 0u;
    }
    func_08AE2668(game);
    const u32 range = object->range;
    const u32 field_18 = object->f18;
    const u32 sound_id = static_cast<u32>(object->sound);
    const u32 low = range & 0xFFFFu;
    const u32 message = frame.at(0u);
    put(game, message, 2u);
    put(game, message + 8u, static_cast<u32>(signed_of(range) >> 16));
    put(game, message + 0x24u, 0xFFFFFFFFu);
    put(game, message + 0xCu, low);
    put(game, message + 0x10u, field_18);
    put(game, message + 0x1Cu, sound_id);
    put(game, message + 0x20u, 0x1000u);
    put(game, message + 4u, 0u);
    put(game, message + 0x14u, 0u);
    put(game, message + 0x18u, 0u);
    put(game, message + 0x28u, 0u);
    put(game, message + 0x2Cu, 0u);
    put(game, message + 0x30u, 0u);
    dispatch_record_message(game, channel, message);
    object->f98 = channel;
    return 1u;
}

// Passes four values to 0x08AD9CD4 and stores its result in *a2 (after writing 0x10 to *a1). They come from the record
// 0x08ADBE98 finds for object a0 (id at +0x12), else from the two halves of its word at +0x14.
GT_FUNCTION(0x08AE29E4u, resolve_slot_descriptor_values, Word, (Game &game, Ptr<Object_08AE29E4> object, Ptr<u32> size_out, Ptr<Object_08AE29E4_2> result_out, u32, u32, u32, u32, u32)) {
    u32 returned = 0u;
    GT_FRAME(0x10u);
    *size_out = 0x10u;
    const s32 id = object->f12;
    Ptr<Object_08ADCF48> record = 0u;
    if (id >= 0) record = get_slot_descriptor(game, static_cast<u32>(id), object->f14, 0u);
    u32 result;
    if (record != 0u) {
        const u32 fourth = record->f14;
        const u32 first = static_cast<u32>(record->f8);
        const u32 second = static_cast<u32>(record->f9);
        const u32 third = record->f10;
        result = (returned = compute_record_scaled_value(game, first, second, third, fourth));
    } else {
        const u32 packed = object->f14;
        result = (returned = compute_record_scaled_value(game, static_cast<u32>(signed_of(packed) >> 16), packed & 0xFFFFu, 0u, 0u));
    }
    result_out->f0 = result;
    return returned;
}

// Initializes the manager at 0x08D40930 from the configuration a0: reads two counts, allocates both pools and sets up
// their free lists (0x08AD8C18). Returns 1, or 0 after freeing what it had when an allocation fails.
GT_FUNCTION(0x08AE2D38u, initialize_manager_pools, Word, (Game &game, Ptr<s8> config)) {
    const Ptr<Object_08AE2D38_manager> manager = pointer_cast<Object_08AE2D38_manager>(&g_voice_system);
    GT_FRAME(0x20u);
    gt_libc_memset(game, pointer_cast<u8>(manager), 0u, 0x48u);
    get_string_or_default_3(game, config, text_08C91484, address_of(manager->first_string), 0x20u);
    get_string_or_default_3(game, config, text_08C91494, address_of(manager->second_string), 0x20u);
    const u32 records = allocate_aligned_block_2(game, manager->first_string.count * 36u, 1u);
    manager->records = records;
    if (records != 0u) {
        const u32 record_count = manager->first_string.count;
        manager->f10 = 0u;
        manager->f8 = manager + 4u;
        manager->fC = 0xFFFFFFFFu;
        manager->f14.tail = address_of(manager->f14);
        manager->f14.f8 = 0xFFFFFFFFu;
        manager->f14.fC = 0u;
        manager->f4 = manager + 4u;
        manager->f14.f0 = address_of(manager->f14);
        append_nodes_to_list(game, address_of(manager->f14), records, record_count, 0x24u);
        const u32 voices = allocate_aligned_block_2(game, manager->second_string.count * 0x8Cu, 1u);
        manager->voices = voices;
        if (voices != 0u) {
            const u32 voice_count = manager->second_string.count;
            manager->f2C.f8 = 0xFFFFFFFFu;
            manager->f2C.tail = address_of(manager->f2C);
            manager->f2C.fC = 0u;
            manager->f2C.f0 = address_of(manager->f2C);
            append_nodes_to_list(game, address_of(manager->f2C), voices, voice_count, 0x8Cu);
            manager->f0 = 1u;
            return 1u;
        }
    }
    const u32 voices = manager->voices;
    if (voices != 0u) call_hook_if_non_null(game, voices);
    const u32 allocated_records = manager->records;
    if (allocated_records != 0u) call_hook_if_non_null(game, allocated_records);
    return 0u;
}

// Marks (+0x55) every voice whose group header or own fields match object a0's id and the keys a1, a2. Mode a3: 0 and 1
// first send the voice message 11 or 8; any other mode only marks it.
GT_FUNCTION(0x08AE430Cu, mark_matching_voices, Void, (Game &game, Ptr<Object_08AE3678> object, u32 first_key, u32 second_key, s32 mode)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08AE4568_1, local_0, 0u);
    const u32 head = g_voice_list;
    const Ptr<s16> info = object->id_pointer;
    Ptr<Object_08AE430C_group> group = live_node_111(game.rt, game.ctx, head);
    const s32 id = *info;
    while (group != 0u) {
        const Ptr<Object_08AE430C_header> header = group->header;
        const bool group_matches = header != 0u && header->id == id && header->first_key == first_key &&
                                   header->second_key == second_key;
        Ptr<Object_08AE430C_voice> voice = live_node_111(game.rt, game.ctx, group->first_voice);
        while (voice != 0u) {
            if (group_matches || (voice->id == id && static_cast<u32>(voice->first_key) == first_key &&
                                  static_cast<u32>(voice->second_key) == second_key)) {
                if (mode == 1 || mode == 0) {
                    local_0.kind = mode == 1 ? 8u : 0xBu;
                    dispatch_record_message(game, static_cast<u32>(voice->record_id), &local_0);
                }
                voice->f55 = 1u;
            }
            voice = live_node_111(game.rt, game.ctx, voice->next);
        }
        group = live_node_111(game.rt, game.ctx, group->next);
    }
}

// Sends the message a1 (through 0x08AE85E8) to every voice of each group whose header has the same id (+0x12) as the
// header of object a0.
GT_FUNCTION(0x08AE4568u, send_to_same_id_voices, Void, (Game &game, Ptr<Object_08AE3678> object, Ptr<Object_08AE4568_1> message)) {
    GT_FRAME(0x20u);
    const u32 head = g_voice_list;
    const Ptr<Object_08AE3708_current_entry> parent = object->current_entry;
    Ptr<Object_08AE4568_group> group = live_node_111(game.rt, game.ctx, head);
    const Ptr<Object_08AE3708_slots> header = parent->slots;
    const s32 id = header->id;
    while (group != 0u) {
        if (group->f10->f12 == id) {
            Ptr<Object_08AE4568_voice> voice = live_node_111(game.rt, game.ctx, group->first_voice);
            while (voice != 0u) {
                dispatch_record_message(game, static_cast<u32>(voice->record_id), message);
                voice = live_node_111(game.rt, game.ctx, voice->next);
            }
        }
        group = live_node_111(game.rt, game.ctx, group->next);
    }
}

} // namespace gt::game

