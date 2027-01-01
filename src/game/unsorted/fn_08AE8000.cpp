// Functions from 08AE8000 on, in address order.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"
#include "gt/sound/channels.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// Calls 08AE753C with the value at a1+4 and size 0x18, or 0 when the type at a1 is 9.
GT_FUNCTION(0x08AE8018u, release_voice_groups_for_entry, Word, (Game &game, Ptr<Object_08AE753C> object, Ptr<Object_08AE8018_1> entry)) {
    GT_FRAME(0x10u);
    const u32 type = entry->type;
    const u32 value = entry->f4;
    u32 size = 0x18u;
    if ((type ^ 0x9u) == 0u) size = 0u;
    return release_matching_voice_groups(game, object, value, size);
}

GT_FUNCTION(0x08AE8044u, release_all_voices, DoubleWord, (Game &game, Ptr<Object_08AE74F4> self)) {
    GT_FRAME(0x10u);
    return release_all_voice_groups(game, self);
}

// start_fade_on_matching_nodes(this, const request *r): start_parameter_fade(node + 0x14, node + 0x5C, r's +0x8..+0x14) for each
// node of the ring at +0x1C (next +0x4, a negative +0x8 ends it) whose id +0x8 is r's +0x4.
GT_FUNCTION(0x08AE8060u, start_fade_on_matching_nodes, Void, (Game &game, Ptr<Object_08AE8060> self, Ptr<Object_08AE8060_1> request)) {
    const Ptr<Object_08AE8060_head> head = self->head;
    const u32 id = request->id;
    const u32 a = request->f8;
    const u32 b = request->fC;
    const u32 c = request->f10;
    const u32 d = request->f14;
    Ptr<Object_08AE8060_head> node = static_cast<s32>(head->f8) < 0 ? nullptr : head;
    GT_FRAME(0x20u);
    while (node != 0u) {
        if (node->f8 == id) (void)start_parameter_fade(game, address_of(node->f14), address_of(node->f5C), a, b, c, d);
        const Ptr<Object_08AE8060_head> next = node->f4;
        node = static_cast<s32>(next->f8) < 0 ? nullptr : next;
    }
}

// Stores a clamped or flagged byte into a 6-wide table, the rule chosen by the request kind.
GT_FUNCTION(0x08AE8118u, store_value_by_kind, Word, (Game &game, Ptr<Object_08AE8118> self, Ptr<Object_08AE8118_1> request)) {
    const u32 kind = request->kind;
    u32 value = request->fC;
    const u32 row = request->row;
    switch (kind) {
    case 0u:
        value = static_cast<s32>(value) < 0 ? 0u : static_cast<u32>(std::min(static_cast<s32>(value), 3));
        break;
    case 1u:
        value = static_cast<u32>(std::max(static_cast<s32>(value), 0));
        break;
    case 2u:
    case 3u:
    case 4u:
        self->bitmask_first |= (1u << (row & 31u));
        if (value == 0x7Fu) value = 0x80u;
        break;
    case 5u:
        self->bitmask_second |= (1u << (row & 31u));
        if (value == 0x7Fu) value = 0x80u;
        break;
    default:
        break;
    }
    const Ptr<Object_08AE8118_result> slot = row * 6u + self + kind;
    slot->f38 = static_cast<u8>(value);
    return slot;
}

// Calls 08AE65FC on element (object+4) (6 bytes) of the array at +0x38.
GT_FUNCTION(0x08AE81D4u, init_indexed_element, Word, (Game &game, Ptr<Object_08AE81D4> self, Ptr<Object_08AE81D4_1> object)) {
    const u32 index = object->index;
    GT_FRAME(0x10u);
    return init_default_bytes(game, address_of(self->elements[index]));
}

// Walks a list of nodes and updates every valid id of the nodes of one kind.
GT_FUNCTION(0x08AE832Cu, send_params_to_group_voices, Word, (Game &game, Ptr<Object_08AE832C> owner, Ptr<Object_08AE832C_1> options, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AE832C_head> head = owner->head;
    const u32 fourth = options->fC;
    const u32 kind = options->kind;
    u32 flag = static_cast<s32>(head->f8) < 0 ? 1u : 0u;
    Ptr<Object_08AE832C_head> node = flag == 0u ? head : nullptr;
    const Ptr<Object_08AEDBF8_1> third = options->f8;
    while (node != 0u) {
        if (node->f8 == kind) {
            u32 count = node->f36;
            if (static_cast<s8>(count) > 0) {
                s32 index = 0;
                Ptr<s16> slot = address_of(node->f38);
                do {
                    const s32 id = *slot;
                    ++index;
                    ++slot;
                    if (id >= 0) {
                        dispatch_channel_event(game, static_cast<u32>(id), 7u, third, fourth);
                        count = node->f36;
                    }
                } while (index < static_cast<s8>(count));
            }
        }
        const Ptr<Object_08AE832C_head> next = node->next;
        flag = static_cast<s32>(next->f8) < 0 ? 1u : 0u;
        node = flag != 0u ? nullptr : next;
    }
    return flag;
}

// Sets the two bytes at +0x52 / +0x53 of every node whose id is the one in the request.
GT_FUNCTION(0x08AE840Cu, set_byte_pair_by_id, Word, (Game &game, Ptr<Object_08AE840C> self, Ptr<Object_08AE840C_1> request)) {
    const Ptr<Object_08AE840C_head> head = self->head;
    const u32 second = request->fC;
    const u32 key = head->key;
    const u32 id = request->id;
    u32 ended = static_cast<s32>(key) < 0 ? 1u : 0u;
    Ptr<Object_08AE840C_head> node = ended != 0u ? nullptr : head;
    const u32 first = request->f8;
    while (node != 0u) {
        if (node->key == id) {
            node->f52 = static_cast<u8>(first);
            node->f53 = static_cast<u8>(second);
        }
        const Ptr<Object_08AE840C_head> next = node->next;
        ended = static_cast<s32>(next->key) < 0 ? 1u : 0u;
        node = ended != 0u ? nullptr : next;
    }
    return ended;
}

// Walks the list from +0x1C up to the first node with a negative id; answers 0.
GT_FUNCTION(0x08AE8464u, walk_node_list, Word, (Game &game, Ptr<Object_08AE8464> self)) {
    Ptr<Object_08AE8464_node> node = self->head;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->next;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

// walk_node_list with other constants:
GT_FUNCTION(0x08AE849Cu, walk_node_list_2, Word, (Game &game, Ptr<Object_08AE849C> self)) {
    Ptr<Object_08AE849C_node> node = self->head;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->next;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

GT_FUNCTION(0x08AE84D4u, walk_node_list_3, Word, (Game &game, Ptr<Object_08AE84D4> self)) {
    Ptr<Object_08AE84D4_node> node = self->head;
    if (static_cast<s32>(node->f8) < 0) node = 0u;
    while (node != 0u) {
        node = node->next;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
    }
    return 0u;
}

// get_active_record_word(key) -> the word at +0xC of the record found for `key`, or 0.
GT_FUNCTION(0x08AE8658u, get_active_record_word, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE8658_record> record = get_active_record_2(game, index, 0u);
    return record != 0u ? u32(record->fC) : 0u;
}

// 0x08AE8684: looks the key (a1) up in the list that 0x08AE655C(index, 0) finds: the node's +0x1C word, then the links at +4 while each
// node's +8 word is non-negative. Returns 3 when a node's key matches, 0 when none does, -1 when 0x08AE655C finds nothing.
GT_FUNCTION(0x08AE8684u, find_key_status, Word, (Game &game, u32 index, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE8684_owner> owner = get_active_record_2(game, index, 0u);
    s32 answer = -1;
    if (owner != 0u) {
        Ptr<Object_08AE8684_next> node = owner->head;
        if (static_cast<s32>(node->f8) < 0) node = 0u;
        answer = 0;
        while (node != 0u) {
            if (node->f8 == key) {
                answer = 3;
                break;
            }
            const Ptr<Object_08AE8684_next> next = node->next;
            node = static_cast<s32>(next->f8) < 0 ? nullptr : next;
        }
    }
    return static_cast<u32>(answer);
}

// Scans four signed 16-bit fields starting at record+0x20 (stride 0xC); returns 1 on the first non-zero
// field, else 0.
GT_FUNCTION(0x08AE87C4u, has_nonzero_value, Word, (Game &game, Ptr<Object_08AE87C4> record)) {
    Ptr<Object_08AE87C4_address> address = record + 0x20u;
    u32 count = 0u;
    s32 value = static_cast<s32>(static_cast<u32>(address->f0));
    for (;;) {
        ++count;
        ++address;
        if (value != 0) {
            return 1u;
        }
        if (count >= 4u) {
            return 0u;
        }
        value = static_cast<s32>(static_cast<u32>(address->f0));
    }
}

// 0x08AE8874(self = a0, records = a1 (four 12-byte records), values = a2 (four floats)): for each of the four records
// whose signed halfword +0x20 is not zero, the value at values[i] times the scale 0x08CB6148 (read again for each record) is truncated and added to
// the signed halfword +0x1E; the entry of the 129-column table 0x08CE02A0 at row +0x1C, column (that sum) >> 5 is
// interpolated by (sum & 0x1F) / 32 and the result scaled by the halfword +0x20 (>> 12); that is 0x08AE69A0(self, +0x1A)
// times a per-kind factor: kind 2/3/4/6/7/16/22/28/34 take ((amount + 0x1000) >> 1 - weight + 0x1000) >> 12, kinds 5/8/11
// add 0x08AE69A0's answer, kinds 9/10/17/23/29/35 run 0x08AD986C((amount * 3 << 10) >> 12) first. The result goes to
// 0x08AE6920(self, +0x1A, result); the other kinds call nothing. v0 = 0.
GT_FUNCTION(0x08AE8874u, apply_curve_modulations, Void, (Game &game, Ptr<u16> self, Ptr<Object_08AE87C4> records, Ptr<float> values)) {
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 record = records + index * 12u;
        const Ptr<Object_08AE87F8_record> fields = record + 0x1Au;  // the record's four signed halfwords: key, row, sum, weight
        const s32 weight = fields->weight;
        if (weight == 0) continue;
        const float scaled = hot::psp_mul(values[index], g_curve_modulation_scale);
        const s32 key = fields->key;
        const s32 sum = signed_of(static_cast<u32>(fields->sum) + truncated_word(scaled));
        const s32 row = fields->row;
        const Ptr<Object_08AE8874_entry> entry = data_curve_modulation_table + static_cast<u32>((row * 129 + (sum >> 5)) * 2);
        const s32 low = entry->low;
        const s32 high = entry->high;
        const s32 fraction = sum & 0x1F;
        const s32 slope = signed_of(static_cast<u32>(high - low) * static_cast<u32>(fraction)) >> 5;
        s32 amount = low + slope;
        amount = signed_of(static_cast<u32>(static_cast<s64>(amount) * static_cast<s64>(weight))) >> 12;
        const u32 product = get_table_value_or_default(game, self, static_cast<u32>(key));
        u32 argument_value;
        switch (key) {
        case 2: case 3: case 4: case 6: case 7: case 16: case 22: case 28: case 34:
            // ((amount + 0x1000) >> 1) - weight + 0x1000, then the product with 0x08AE69A0's answer
            amount = ((amount + 0x1000) >> 1) - weight + 0x1000;
            argument_value = static_cast<u32>(signed_of(static_cast<u32>(static_cast<s64>(signed_of(product)) * static_cast<s64>(amount))) >> 12);
            break;
        case 5: case 8: case 11:
            argument_value = product + static_cast<u32>(amount);
            break;
        case 9: case 10: case 17: case 23: case 29: case 35: {
            const s32 step = signed_of(static_cast<u32>(amount) * 3u << 10u) >> 12;
            const u32 factor = compute_fixed_point_sine(game, static_cast<u32>(step));
            argument_value = static_cast<u32>(signed_of(product * factor) >> 12);
            break;
        }
        default:
            continue;
        }
        set_table_value(game, pointer_cast<s16>(self), static_cast<u32>(key), argument_value);
    }
      // the last `slti` of the loop
}

GT_FUNCTION(0x08AE8FACu, update_voice_groups, Void, (Game &game, Ptr<Object_08AE8FAC> owner, float scale)) {
    constexpr u32 kTimeScale = &g_voice_group_time_scale;
    GT_FRAME(0x70u);
    const Ptr<Object_08AE8EAC> head = owner->head;
    const Ptr<Object_08AE8FAC_table> table = address_of(owner->source->f70);
    const u32 mask_a = owner->mask;
    Ptr<Object_08AE8EAC> node = static_cast<s32>(head->f8) < 0 ? nullptr : head;
    put(game, frame.at(0x20u), owner->f9C);
    if (node == 0u) return;
    const float time_unit = std::bit_cast<float>(word(game, kTimeScale));
    for (;;) {
        const Ptr<Object_08AE8EAC> next_raw = node->next;
        const Ptr<Object_08AE8EAC> next = static_cast<s32>(next_raw->f8) < 0 ? nullptr : next_raw;
        const Ptr<Object_08AE87C4> record = address_of(node->record);
        const u32 flags = update_voices_and_collect_flags(game, node);
        if ((flags & 0x11u) != 1u) {
            release_voice_group(game, pointer_cast<Object_08AE740C>(node));
        } else {
            owner->flags |= (flags & 0x160u);
            float time = scale;
            if ((u16_at(game, record + 2u) & 0x400u) != 0u) {
                const float steps = static_cast<float>(s16_at(game, record + 0x14u));
                time = scale * (steps * time_unit);
            }
            const Ptr<float> extra = address_of(node->fA8);
            advance_fade_nodes(game, address_of(node->fade_node), time);
            accumulate_fractional_steps(game, record, extra, time);
            const s32 slot = s8_at(game, node + 0xBu);
            const u32 bit = static_cast<u32>(slot) & 31u;
            const bool in_a = ((mask_a >> bit) & 1u) != 0u;
            bool build = true;
            if (u16_at(game, table) == 0u && u16_at(game, record) == 0u && !in_a &&
                ((word(game, frame.at(0x20u)) >> bit) & 1u) == 0u) {
                build = has_nonzero_value(game, record) != 0u;
            }
            if (build) {
                put(game, frame.at(0u), 0u);
                merge_masked_fields(game, frame.at(0u), pointer_cast<s16>(table));
                combine_sound_parameters(game, frame.at(0u), pointer_cast<u16>(record));
                apply_curve_modulations(game, frame.at(0u), record, extra);
                const u32 changed = u16_at(game, frame.at(0u));
                if ((changed & 0x10FCu) != 0u || in_a) dispatch_scaled_voice_channel_events(game, pointer_cast<Object_08AE8A1C>(node), frame.at(0u));
                if ((changed & 0xB00u) != 0u || ((word(game, frame.at(0x20u)) >> bit) & 1u) != 0u)
                    apply_event_to_slots_2(game, pointer_cast<Object_08AE8D50>(node), frame.at(0u));
                put16(game, record, 0u);
            }
        }
        node = next;
        if (node == 0u) break;
    }
}

// update_live_voice_volumes(volume): every live voice of the ring at 0x08D40980 loses bits 5, 6 and 8 of +0xC; paused
// ones (bit 2) go to merge_voice_group_flags, the rest get the volume (times their sound's factor +0x14 by
// 0x08CB6150 when flagged +0x2 bit 10) through update_voice_groups, their +0x98 / +0x9C cleared and bit 1
// dropped when no live next sound follows.
GT_FUNCTION(0x08AE9250u, update_live_voice_volumes, Void, (Game &game, float volume)) {
    auto live = [&](Ptr<Object_08AE9250_node_live> node) { return static_cast<s32>(node->f8) < 0 ? 0u : node.address; };
    const Ptr<Object_08AE8FAC> head = live(g_live_voice_list_head);
    if (head == 0u) return;
    const float factor = g_live_voice_volume_factor;
    GT_FRAME(0x20u);
    for (Ptr<Object_08AE8FAC> node = head; node != 0u; node = live(node->f4)) {
        const u32 flags = node->flags;
        const Ptr<Object_08AE9250_sound> sound = node->source + 112u;
        node->flags = flags & 0xFFFFFE9Fu;
        if ((flags & 4u) != 0u) {
            (void)merge_voice_group_flags(game, node);
            continue;
        }
        float level = volume;
        if ((sound->flags & 1024u) != 0u)
            level = hot::psp_mul(volume, hot::psp_mul(static_cast<float>(sound->f14), factor));
        (void)update_voice_groups(game, node, level);
        const Ptr<Object_08AE8EAC> next_sound = node->head;
        node->mask = 0u;
        node->f9C = 0u;
        if (live(pointer_cast<Object_08AE9250_node_live>(next_sound)) == 0u) node->flags &= ~2u;
    }
}

GT_FUNCTION(0x08AE9354u, func_08AE9354, Word, (Game &game)) {
    return g_08D409A0;
}

GT_FUNCTION(0x08AE9360u, func_08AE9360, Word, (Game &game)) {
    return g_08D409B8;
}

GT_FUNCTION(0x08AE936Cu, func_08AE936C, Word, (Game &game)) {
    return g_08D409D0;
}

GT_FUNCTION(0x08AE9378u, func_08AE9378, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_slot_pool), 0u);
    call_leave_hook(game);
    return result;
}

GT_FUNCTION(0x08AE93B4u, func_08AE93B4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, pointer_cast<Object_08AD8C5C>(&g_voice_group_ring), 0u);
    call_leave_hook(game);
    return result;
}

GT_FUNCTION(0x08AE93F0u, func_08AE93F0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    const u32 result = collect_node_values(game, &g_fade_node_list, 0u);
    call_leave_hook(game);
    return result;
}

// 0x08AE942C (a0 = an index): clears the 0x08D40A38 record's table (0x108C bytes at 0x08D40A38 through 0x08B36018), stores the index at +8,
// allocates index * 0x38 bytes (0x08AD84B4) into +4 and, when that worked and the count at +8 is positive, writes 0, 1, 2... at the
// entries' +0 (stride 0x38), then sets the record's word to 1. v0 is 1 when the allocation worked, else 0.
GT_FUNCTION(0x08AE942Cu, allocate_numbered_entry_table, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE942C_record> record = pointer_cast<Object_08AE942C_record>(&g_numbered_entry_table);
    gt_libc_memset(game, pointer_cast<u8>(record), 0u, 0x108Cu);
    record->index = index;
    const u32 block = allocate_aligned_block_2(game, index * 0x38u, 1u);
    record->f4 = block;
    u32 answer = 0u;
    if (block != 0u) {
        if (static_cast<s32>(record->index) > 0) {
            u32 number = 0u;
            u32 offset = 0u;
            do {
                put(game, record->f4 + offset, number);
                number += 1u;
                offset += 0x38u;
            } while (static_cast<s32>(number) < static_cast<s32>(record->index));
        }
        record->allocated = 1u;
        answer = 1u;
    }
    return answer;
}

GT_FUNCTION(0x08AE9528u, func_08AE9528, Word, (Game &game)) {
    return g_level_record_table;
}

GT_FUNCTION(0x08AE9534u, func_08AE9534, Word, (Game &game)) {
    return g_08D40A40;
}

// Fills the run of 0x08D40A38 entries for `index` (< 8) with (base, end, count, base) at slot index*16 and at the 32 records from
// index*512+0x80; answers `count`, or 0 when index >= 8 or end < base (end = base + count - 1).
GT_FUNCTION(0x08AE9540u, set_range_entries, Word, (Game &game, u32 index, u32 base, u32 count)) {
    const u32 end = base + count - 1u;
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (index >= 8u || static_cast<s32>(end) < static_cast<s32>(base)) return 0u;
    const Ptr<Object_08AE9540_table> table = &g_numbered_entry_table;
    const u32 length = end - base + 1u;
    table->entries[index].fC = base;
    table->entries[index].f0 = base;
    table->entries[index].f4 = end;
    table->entries[index].f8 = length;
    local_4 = end;
    local_8 = length;
    local_C = base;
    local_0 = base;
    u32 record = table + index * 512u + 0x80u;
    for (u32 i = 0; i < 32u; ++i, record += 0x10u) {
        put(game, record + 0xCu, base);
        put(game, record + 0x10u, end);
        put(game, record + 0x14u, length);
        put(game, record + 0x18u, base);
    }
    return count;
}

// A word of an 8-entry table, zero outside it.
GT_FUNCTION(0x08AE95E0u, get_range_start, Word, (Game &game, u32 index)) {
    u32 value = 0u;
    if (index < 0x8u) value = word(game, &g_numbered_entry_table + (index << 4) + 0xCu);
    return value;
}

// get_range_start with other constants:
GT_FUNCTION(0x08AE9608u, get_range_end, Word, (Game &game, u32 index)) {
    u32 value = 0u;
    if (index < 0x8u) value = word(game, &g_numbered_entry_table + (index << 4) + 0x10u);
    return value;
}

// Word +0x8C of the entry (id, kind) of the global table; only kinds below 3 have one.
GT_FUNCTION(0x08AE9728u, get_entry_range_start, Word, (Game &game, u32 id, u32 kind)) {
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        if (kind < 3u) result = word(game, offset + data_table_entry_base);
    }
    return result;
}

// get_entry_range_start with other constants:
GT_FUNCTION(0x08AE9760u, get_entry_range_end, Word, (Game &game, u32 id, u32 kind)) {
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        if (kind < 3u) result = word(game, offset + data_entry_range_end_offset);
    }
    return result;
}

// 0x08AE9EFC: 64-bit difference (v1:v0) = (word(entry + 0x2C):word(entry + 0x28)) minus
// (word(entry + 0x34):word(entry + 0x30)), where entry = word(0x08D40A3C) + index * 56.
GT_FUNCTION(0x08AE9EFCu, get_record_value_difference, Word, (Game &game, u32 index)) {
    const Ptr<Object_08AE9EFC_base> base = g_level_record_table;
    const u32 low_minuend = base->minuends[(index << 3) - index].f0;
    const u32 low_subtrahend = base->subtrahends[(index << 3) - index].f0;
    return low_minuend - low_subtrahend;
}

// Word +0x18 of record index (56 bytes each) in the global table.
GT_FUNCTION(0x08AE9F38u, get_record_first_word, Word, (Game &game, u32 index)) {
    const Ptr<Object_08AE9F38_record> table = g_level_record_table;
    const Ptr<Object_08AE9F38_record> record = index * 56u + table;
    return record->f18;
}

// Word at +0x1C of element a0 (56 bytes each) of the table at 0x08D40A3C.
GT_FUNCTION(0x08AE9F58u, get_record_second_word, Word, (Game &game, u32 index)) {
    const u32 table = g_level_record_table;
    const u32 offset = ((index << 3u) - index) << 3u;
    return word(game, offset + table + 0x1Cu);
}

// compare_string_keys(const word *a, const word *b) -> gt_libc_strcmp(*a, *b).
GT_FUNCTION(0x08AE9F78u, compare_string_keys, Word, (Game &game, Ptr<Object_08AE9F78> self, Ptr<Object_08AE9F78_1> object)) {
    const Ptr<u8> a = self->key_string;
    const Ptr<u8> b = object->key_string;
    GT_FRAME(0x10u);
    return gt_libc_strcmp(game, a, b);
}

// Splits a path-like string piece by piece until nothing is left; logs when the pool is missing.
GT_FUNCTION(0x08AEA91Cu, execute_script_commands, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(s8, sp, 0u);
    Ptr<s8> current = get_indexed_string(game, first, second);
    if (current != 0u) {
        for (;;) {
            const Ptr<s8> next = copy_token_bounded(game, current, &sp, 2u, table_08C91DA4, text_08C91DA8, table_script_default_token);
            if (*next == 0 && sp == 0) break;
            execute_script_command(game, current);
            current = next;
        }
        return 1u;
    }
    if ((g_log_flags->flags & 1u) != 0u)
        log_formatted_message(game, g_logger->log_handle, text_08C91D20, 0x2C3u, text_08C91DAC, first, second);
    return 0u;
}

GT_FUNCTION(0x08AEAB0Cu, func_08AEAB0C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AEAB14u, func_08AEAB14, Void, (Game &)) {
}

GT_FUNCTION(0x08AEAB1Cu, func_08AEAB1C, Void, (Game &)) {
}

// Prints the message when the debug flag is on.
GT_FUNCTION(0x08AEACF8u, print_debug_message, Void, (Game &game, u32 message, u32, u32 print_argument, u32 extra_argument, u32, u32, u32, u32)) {
    const u32 enabled = g_log_flags->flags & 0x4u;
    GT_FRAME(0x10u);
    if (enabled != 0u) print_formatted_message(game, text_08C91DE8, message, print_argument, extra_argument);
}

GT_FUNCTION(0x08AEB320u, wait_until_entries_inactive, Void, (Game &game)) {
    const Ptr<Object_08AEB320_table> table = pointer_cast<Object_08AEB320_table>(&g_08D41AD0);
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(table->count);
    if (count > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AEB320_entry> entry = table->entries + offset;
            while (entry->is_active != 0u) platform::delay_thread(game, 0x2710u);
            ++index;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(table->count));
    }
}

// The per-frame step of the 0x38-byte records at G[0x9C] (G = 0x08D41AD0, count G[0xA0], signed).
// Three words on the frame say which kinds of record (r[0x18]) run: kind 0 never, kind 1 when G[0x498] != 0 and G[0x4C0] >= G[0x4B8] (signed),
// kind 2 when G[0x468] != 0. Every record first copies r[0x28] / r[0x2C] to r[0x30] / r[0x34].
// A running record with the signed byte r[5] above 0 only counts it down. Otherwise kind 1 rebuilds the flags byte r[4] and adds the 64-bit
// difference G[0x4C8] - G[0x4D0] to r[0x28], kind 2 takes the flags and the 64-bit value from two calls, and the word r[0xC] goes up by one.
// After the loop, when G[0x498] != 0 and kind 1 ran: G[0x4B8] = apply_pending_record_changes().
// Not registered (see its HOT97 line).
GT_FUNCTION(0x08AEB4CCu, update_record_timers, Void, (Game &game)) {
    constexpr Ptr<Object_08AEB4CC_G> G = pointer_cast<Object_08AEB4CC_G>(&g_08D41AD0);
    GT_FRAME(0x440u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    u32 kind1_runs = 0u;
    if (G->kind1_enabled != 0u) kind1_runs = signed_of(G->kind1_value) < signed_of(G->kind1_threshold) ? 0u : 1u;
    put(game, frame.at(8u), 0u);
    const u32 start_low = G->start_low;
    const u32 start_high = G->start_high;
    const u32 end_low = G->f4C8;
    const u32 end_high = G->f4CC;
    const u32 count = G->record_count;
    put(game, frame.at(4u), kind1_runs);
    const u32 kind2_runs = G->kind2_enabled != 0u ? 1u : 0u;
    const u32 borrow = end_low < start_low ? 1u : 0u;
    const u32 delta_high = end_high - start_high - borrow;
    const u32 delta_low = end_low - start_low;
    put(game, frame.at(8u), kind2_runs);
    if (signed_of(count) > 0) {
        u32 offset = 0u;
        for (u32 i = 0u;; ++i, offset += 0x38u) {
            const Ptr<Object_08AEB4CC_r> record = G->records + offset;
            const u32 previous_low = record->f28;
            const u32 previous_high = record->f2C;
            const u32 kind = record->kind;
            record->saved_low = previous_low;
            record->saved_high = previous_high;
            if (word(game, frame.at(kind << 2u)) != 0u) {
                const u32 countdown = record->countdown;
                if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(countdown)))) > 0) {
                    record->countdown = countdown - 1u;
                } else {
                    if (kind == 1u) {
                        const u32 old_flags = record->flags;
                        u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s8>((old_flags & ~2u))));
                        const Ptr<Object_08AEB4CC_entry> entry = G->entries + record->entry_index * 0x6Cu;
                        const u32 entry_byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(entry->f0)));
                        flags |= 0x20u;
                        if (entry_byte != 0u) flags |= 2u;
                        if ((old_flags & 1u) != 0u && (flags & 6u) == 0u) flags |= 0x10u;
                        const u32 sum_low = previous_low + delta_low;
                        const u32 sum_high = previous_high + delta_high + (sum_low < delta_low ? 1u : 0u);
                        record->flags = flags;
                        record->f28 = sum_low;
                        record->f2C = sum_high;
                    } else if (kind == 2u) {
                        const u32 old_flags = record->flags;  // read before the first call
                        const u32 new_flags = get_record_state_flags(game, record->entry_index);
                        record->flags = (old_flags & 1u) | (new_flags & ~1u);
                        const u64 value = get_record_long_value_2(game, record->entry_index);
                        record->f28 = static_cast<u32>(value);
                        record->f2C = static_cast<u32>(value >> 32);
                    }
                    record->counter += 1u;
                }
            }
            if (!(signed_of(i + 1u) < signed_of(G->record_count))) break;
        }
    }
    if (G->kind1_enabled == 0u) return;
    if (word(game, frame.at(4u)) == 0u) return;
    G->kind1_threshold = apply_pending_record_changes(game);
}

// Counted initialisation: the first use stores what platform::cpu_suspend_intr returns, every use counts up.
GT_FUNCTION(0x08AEB6ECu, suspend_interrupts_nested, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 count = g_interrupt_suspend_count;
    if (count == 0u) {
        const u32 handle = platform::cpu_suspend_intr(game);
        g_interrupt_handle = handle;
        count = g_interrupt_suspend_count;
    }
    count += 1u;
    g_interrupt_suspend_count = count;
    return count;
}

// Drops a reference to the module; the last one unloads it.
GT_FUNCTION(0x08AEB734u, resume_interrupts_nested, Void, (Game &game)) {
    const u32 count = g_interrupt_suspend_count - 1u;
    GT_FRAME(0x10u);
    g_interrupt_suspend_count = count;
    if (count != 0u) return;
      // the address's high half: the import returns nothing, so the original's v0 keeps it
    platform::cpu_resume_intr(game, g_interrupt_handle);
}

// Calls func_08C7AA20 on a global handle.
GT_FUNCTION(0x08AEB770u, wait_global_semaphore, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::wait_semaphore(game, g_global_semaphore, 1, 0u);
}

// call_enter_hook() / call_leave_hook(): call the function pointers at 0x08D41B04 / 0x08D41B08 (the
// enter/leave pair around every change of a sound parameter block).
GT_FUNCTION(0x08AEB808u, call_enter_hook, Void, (Game &game)) {
    constexpr u32 kEnterHook = &g_enter_hook;
    GT_FRAME(0x10u);
    call_address(game, word(game, kEnterHook), {});
}

GT_FUNCTION(0x08AEB82Cu, call_leave_hook, Word, (Game &game)) {
    constexpr u32 kLeaveHook = &g_leave_hook;
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D40000u);
    return call_address(game, word(game, kLeaveHook), {}).v0;
}

// get_current_thread_id() -> the import at platform::get_thread_id (arguments passed through).
GT_FUNCTION(0x08AEB954u, get_current_thread_id, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::get_thread_id(game);
}

GT_FUNCTION(0x08AEB970u, set_thread_suspended, Void, (Game &game, u32 thread_id, u32 suspend)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(thread_id) < 0) return;
    if (suspend == 0u) platform::resume_thread(game, thread_id);
    else platform::suspend_thread(game, thread_id);
}

// Passes a0 to every record of two tables.
GT_FUNCTION(0x08AEB9A8u, set_all_threads_suspended, Void, (Game &game, u32 argument_value)) {
    GT_FRAME(0x20u);
    s32 index = 0;
    if (static_cast<s32>(g_record_count) > 0) {
        Ptr<Object_08AEB9A8_record> record = &g_thread_record;
        do {
            set_thread_suspended(game, record->thread_id, argument_value);
            ++index;
            ++record;
        } while (index < static_cast<s32>(g_record_count));
    }
    index = 0;
    if (static_cast<s32>(g_channel_entry_count) > 0) {
        u32 offset = 0;
        do {
            const u32 entry = word(game, offset + g_channel_entry_base + 0x14u);
            ++index;
            set_thread_suspended(game, entry, argument_value);
            offset += 0x60B0u;
        } while (index < static_cast<s32>(g_channel_entry_count));
    }
}

// Gathers one word from each record of two tables into `out` (which may be null: then only counts).
GT_FUNCTION(0x08AEBA64u, collect_record_words, Word, (Game &game, Ptr<u32> out)) {
    u32 total = 0;
    if (static_cast<s32>(g_record_count) > 0) {
        Ptr<u32> destination = out;
        Ptr<Object_08AEBA64_source> source = pointer_cast<Object_08AEBA64_source>(&g_thread_record);
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) *destination = source->f0;
            ++destination;
            ++source;
        } while (index < static_cast<s32>(g_record_count));
    }
    if (static_cast<s32>(g_channel_entry_count) > 0) {
        Ptr<u32> destination = address_of(out[total]);
        u32 offset = 0;
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) *destination = word(game, offset + g_channel_entry_base + 0x14u);
            ++destination;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(g_channel_entry_count));
    }
    return total;
}

GT_FUNCTION(0x08AEBCB8u, stop_thread, Void, (Game &game, Ptr<Object_08AEBCB8> self)) {
    GT_FRAME(0x10u);
    const u32 answer = self->f0;
    if (answer != 0u) {
        platform::wait_thread_end(game, self->thread_id, 0u);
        platform::delete_thread(game, self->thread_id);
        self->thread_id = 0xFFFFFFFFu;
        call_hook_if_non_null(game, self->hook);
        self->hook = 0u;
        self->f24 = 0u;
    }
}

// Services one step of a streaming job: waits, decodes or clears a buffer and presents it; returns 0.
GT_FUNCTION(0x08AEBD10u, run_audio_output_thread, Word, (Game &game, u32, Ptr<Object_08AEBD10_1> job)) {
    GT_FRAME(0x20u);
    if (g_audio_output_thread_request == 1u) {
        const u32 status = platform::audio_output2_reserve(game, job->f10);
        if (status == 0u) {
            if ((g_log_flags->flags & 0x4u) != 0u) print_formatted_message(game, text_08C92044);
        } else {
            if ((g_log_flags->flags & 0x1u) != 0u) {
                const u32 log = g_logger->log_handle;
                log_formatted_message(game, log, text_08C91F50, 0x476u, text_08C92064, status);
            }
            g_audio_output_thread_request = 0u;
        }
    }
    if (g_audio_output_thread_request == 0u) {
        sound::set_channel_length(game, job->channel, job->f10);
        sound::set_channel_volume(game, job->channel, 0x8000u, 0x8000u);
        sound::set_channel_format(game, job->channel, 0u);
        if ((g_log_flags->flags & 0x4u) != 0u) print_formatted_message(game, text_08C9202C);
    }
    if (g_audio_output_loop_flag != 0u) {
        u32 side = 0u;
        do {
            const u32 size = job->f10;
            const Ptr<Object_08AEC210> buffer = job->buffer_base + ((size * side) << 2);
            u32 filled = 1u;
            if (job->f18 != 0u) {
                platform::display_wait_vblank(game);
                platform::delay_thread(game, job->delay);
            }
            u32 kind = job->kind;
            if (kind == 0u || kind == 2u) {
                if (g_mix_active_voices_flag != 0u) filled = mix_active_voices(game, buffer, job->f10, 1u);
                filled = mix_voices_into_buffer(game, buffer, job->f10, filled);
                kind = job->kind;
            }
            if (kind < 2u && g_audio_output_kind_flag != 0u) {
                update_voices_and_render(game, buffer, filled);
                filled = 0u;
            }
            if (filled != 0u) gt_libc_memset(game, pointer_cast<u8>(buffer), 0u, job->f10 << 2);
            const u32 callback = g_callback_slot->f0;
            if (callback != 0u) call_pointer(game, callback, {buffer, job->f10});
            platform::dcache_writeback_invalidate_all(game);
            if (g_audio_output_thread_request != 0u) {
                platform::audio_output2_output_blocking(game, 0x8000u, buffer);
            } else {
                sound::play_and_wait(game, job->channel, 0x8000u, 0x8000u, buffer);
            }
            side ^= 1u;
        } while (g_audio_output_loop_flag != 0u);
    }
    const u32 mode = g_audio_output_thread_request;
    if (mode == 0u) {
        sound::play_and_wait(game, job->channel, 0x8000u, 0x8000u, 0u);
    } else if (mode == 1u) {
        platform::audio_output2_output_blocking(game, 0x8000u, 0u);
        platform::audio_output2_release(game);
    }
    if ((g_log_flags->flags & 0x4u) != 0u) {
        const u32 now = platform::get_thread_stack_free_size(game, 0);
        print_formatted_message(game, text_08C92014, now, static_cast<u32>(g_08D41B64));
    }
    return 0u;
}

} // namespace gt::game
