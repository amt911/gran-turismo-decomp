// Functions that share the helpers of this file.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

namespace {

// 0x088AA504 (a0 = object, a1 = flag): stores the flag in the word +0xC. Flag 0: clears the four 0x1C-byte entries from +0xA0 (words +8, +0xC, +0x14,
// +0x18, +0x1C) and the four 0xC-byte links from +0x114 (words +4, +8); v0 = 0x08CC2790. Flag set: the bytes +0x14..+0x17 become 0, 1, 2, 3 (the
// entries' own indices), each entry gets (index, owner) in its words +8 / +0x14 and +0xC / +0x18 and its link (index, owner), the four 0x18-byte records
// from +0x30 are cleared (words +0xC, +0x10, +0x14, +0x1C, bytes +0x18, +0x20), the word +0xA0 gets 0x123456 and the byte +0x9C 0; v0 = 0x123456.
// The original also builds the two vtable-tagged temporaries on its stack frame (dead, below the caller's sp).
void reset_entry_tables(Game &game, u32 self, u32 flag) {
    put(game, self + 0xCu, flag);
    if (flag == 0u) {
        for (u32 i = 0; i < 4u; ++i) {
            const u32 entry = self + 0xA0u + 0x1Cu * i;
            put(game, entry + 0x8u, 0u);
            put(game, entry + 0xCu, 0u);
            put(game, entry + 0x14u, 0u);
            put(game, entry + 0x18u, 0u);
            put(game, entry + 0x1Cu, 0u);
            const u32 link = self + 0x114u + 0xCu * i;
            put(game, link + 0x4u, 0u);
            put(game, link + 0x8u, 0u);
        }
        return;
    }
    put8(game, self + 0x15u, 1u);
    put8(game, self + 0x16u, 2u);
    put8(game, self + 0x17u, 3u);
    put8(game, self + 0x14u, 0u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 entry = self + 0xA0u + 0x1Cu * i;
        const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (self + 0x14u + i)))));
        put(game, entry + 0xCu, self);
        put(game, entry + 0x8u, index);
        put(game, entry + 0x14u, index);
        put(game, entry + 0x18u, self);
        put(game, entry + 0x1Cu, 0u);
        const u32 link = self + 0x114u + 0xCu * i;
        put(game, link + 0x4u, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (self + 0x14u + i))))));
        put(game, link + 0x8u, self);
    }
    for (u32 i = 0; i < 4u; ++i) {
        const u32 record = self + 0x30u + 0x18u * i;
        put(game, record + 0xCu, 0u);
        put(game, record + 0x10u, 0u);
        put(game, record + 0x14u, 0u);
        put8(game, record + 0x18u, 0u);
        put8(game, record + 0x20u, 0u);
        put(game, record + 0x1Cu, 0u);
    }
    put(game, self + 0xA0u, 0x00123456u);
    put8(game, self + 0x9Cu, 0u);
}

// 0x0889B1FC (a0 = the object, a1 = a pass-through argument): the block at self[0x58] -> [+0x10] holds up to min(self[+0x48], 16) groups of three 0x10-byte
// records (the array at block[+0x4C], 0x38 bytes per group), the output slots at self + 0x4A0 (0x40 bytes per group). For every record of a group: kind
// (the halfword +0xC) 0 copies its three floats to the group's scratch vector; otherwise, when the kind or the index (the halfword +0xE) differs from the
// previous record's, a kind-1 record calls 0x08B56510 then 0x0889AB88(a1, index, block) and any other kind calls 0x08B568DC on the slot
// of that index (self + 0x4A0 + index * 0x40); then 0x08BAC1E8(scratch vector, record) runs. The group's three scratch vectors (frame +0, +0x10, +0x20) go to
// 0x0889B0B0(slot, ...); the frame ends with 0x08B56940. v0 is the callee's (0x10 when the count is 0, the entry v0 when the block or its member is 0).
void emit_record_groups(Game &game, u32 self, u32 argument_value) {
    GT_FRAME(0x70u);
    GT_LOCAL(Vector3, local_10, 0x10u);
    put(game, frame.at(0x38u), argument_value);
    const u32 owner = word(game, self + 0x58u);
    if (owner == 0u) return;
    const u32 block = word(game, owner + 0x10u);
    if (block == 0u) return;
    const u32 raw_count = word(game, block + 0x48u);
    if (raw_count == 0u) return;
    const s32 count = std::min(static_cast<s32>(raw_count), 0x10);
    func_08B569A0(game);
    if (count > 0) {
        u32 slot = self + 0x4A0u;
        u32 group_offset = 0u;
        u32 done = 0u;
        put(game, frame.at(0x34u), 0u);
        put(game, frame.at(0x30u), 0u);
        do {
            u32 record = word(game, block + 0x4Cu) + group_offset;
            u32 mode = 0u;
            u32 last_index = 0u;
            for (u32 j = 0; j < 3u; ++j, record += 0x10u) {
                const u32 vector = frame.at(0x10u * j);
                const u32 kind = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 0xCu)))));
                if (kind == 0u) {
                    put(game, vector, word(game, record));
                    put(game, vector + 0x4u, word(game, record + 0x4u));
                    put(game, vector + 0x8u, word(game, record + 0x8u));
                    continue;
                }
                if (kind != mode || static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 0xEu))))) != last_index) {
                    mode = 1u;
                    if (kind != 1u) {
                        mode = 2u;
                        func_08B568DC(game, self + (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 0xEu))))) << 6) + 0x4A0u);
                    } else {
                        func_08B56510(game);
                        func_0889AB88(game, word(game, frame.at(0x38u)), static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 0xEu))))), block);
                    }
                    last_index = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 0xEu)))));
                }
                func_08BAC1E8(game, vector, record);
            }
            ++done;
            put(game, frame.at(0x34u), done);
            func_0889B0B0(game, slot, frame.at(0u), &local_10, frame.at(0x20u));
            slot += 0x40u;
            group_offset += 0x38u;
            put(game, frame.at(0x30u), group_offset);
        } while (static_cast<u32>(count) != done);
    }
    func_08B56940(game);
}

// 0x089C5E4C (a0 = the destination object): reads a handle through 0x08A9DD14 (the string 0x08CA6398 reports a missing one), converts it with
// 0x08A9BC30 into a name, builds three temporaries on the frame with 0x08A69B3C / 0x08A7DE18 / 0x08A69D68, and assigns the results (0x08A7C0E0 /
// 0x08977AE4 fill a temporary from the constant 0x08CF6ED8; 0x08A5BAD8 copies it over the member at +0x3C / +0x40 / +0x38 unless it is the same
// address; 0x08A5B9EC releases it). v0 = the last callee's.
void rebuild_name_members(Game &game, u32 self) {
    GT_FRAME(0x40u);
    constexpr u32 kSource = &g_08CF6ED8;
    GT_LOCAL(u32, handle_slot, 0x14u);
    GT_LOCAL(u32, name_slot, 0x18u);
    func_08A9DD14(game, address_of(handle_slot));
    const u32 handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 name = func_08A9BC30(game, handle);
    func_08A7C0F0(game, &name_slot, name);
    gt_core_holder_destroy(game, &handle_slot);
    // Two temporaries built from the name and a constant string each.
    for (const auto &[slot, text] : {std::pair<u32, u32>{frame.at(0x10u), text_08CA63AC}, std::pair<u32, u32>{frame.at(0xCu), text_08CA63BC}}) {
        const u32 name_object = name_slot;
        if (name_object == 0u) gt_core_null_object_check(game);
        func_08A69B3C(game, slot, text);
        func_08A7DE18(game, name_object, slot);
        func_08A69D68(game, slot);
    }
    const auto assign_member = [&](u32 member, u32 temporary, u32 builder) {
        call_address(game, builder, {temporary, kSource});
        if (member != temporary) gt_core_holder_reset(game, member, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    };
    assign_member(self + 0x3Cu, frame.at(0x8u), 0x08A7C0E0u);
    assign_member(self + 0x40u, frame.at(0x4u), 0x08A7C0E0u);
    assign_member(self + 0x38u, frame.at(0x0u), 0x08977AE4u);
    func_08A5BC6C(game);
    gt_core_holder_destroy(game, &name_slot);
}

// 0x088BB780 (a0 = a curve object, f12 = x, result f0, v0 = 0x08CE0000): three one-time setups (a flag byte at 0x08CE3088 / 0x08CE3080 / 0x08CE3078 that
// is clear and answers 0x08B6441C(flag) with a nonzero value: 0x08CE30A0 = 0, 0x08CE309C = 0x41DE38E4, 0x08CE3098 = 0x425E38E4, each followed by
// 0x08B64494(flag)), then a piecewise-linear ramp over the thresholds t1 = 0x08CE30A0 < t2 = 0x08CE309C < t3 = 0x08CE3098 with the curve's values
// a = [+0x88], b = [+0x8C], c = [+0x90]: x <= t1 gives a, up to t2 a ramp to b, up to 125.0004 (0x42FA0001) a ramp to c, above that c.
float ramp_between_values(Game &game, u32 curve, float x) {
    GT_FRAME(0x20u);
    const float c = float_at(game, curve + 0x90u);
    float result = float_at(game, curve + 0x88u);
    const float b = float_at(game, curve + 0x8Cu);
    const auto setup = [&](u32 flag, u32 target, u32 bits) {
        if (static_cast<u32>(s8_at(game, flag)) != 0u) return;
        if (static_cast<u32>(func_08B6441C(game, flag)) == 0u) return;
        put(game, target, bits);
        func_08B64494(game, flag);
    };
    setup(data_08CE3088, &g_08CE30A0, 0u);
    setup(data_08CE3080, &g_08CE309C, 0x41DE38E4u);
    setup(data_08CE3078, &g_08CE3098, 0x425E38E4u);
    const float t1 = g_08CE30A0;
    if (!(x <= t1)) {
        const float t2 = g_08CE309C;
        if (x <= t2) {
            result += hot::psp_mul(hot::psp_mul(x - t1, b - result), 1.0f / (t2 - t1));
        } else {
            result = c;
            if (x <= std::bit_cast<float>(0x42FA0001u)) {
                const float t3 = g_08CE3098;
                result = b + hot::psp_mul(hot::psp_mul(x - t2, c - b), 1.0f / (t3 - t2));
            }
        }
    }
    return result;
}

// 0x088B723C (a0 = the owner, f12 = a value): the owner keeps a heap of up to three 0x48-byte entries from +0xA4 (their pointers in the table at +0x17C, the
// count at +0x188). With room (count < 3) the entry for the count gets f12 in its word +0x44, its pointer is appended and the count grows; when that makes 3
// the pointer table is heapified with 0x08BB1A00(table, 0, 3, table[0], 0x088B5D38). Full: the top pointer is tested with the comparator 0x088B5D38(frame
// record {0, f12} at +0x40 / +0x44, top); when it answers nonzero the last slot (+0x184) takes the top, the table is sifted with 0x08BB1A00(table, 0, 2,
// old last, comparator), the new top gets f12 in its +0x44 and 0x08BB191C(table, 2, 0, last, comparator) settles it. v0 = the entry that took the value, or 0.
u32 push_value_into_heap(Game &game, u32 self, float value) {
    GT_FRAME(0x80u);
    constexpr u32 kComparator = 0x088B5D38u;
    const u32 table = self + 0x17Cu;
    u32 entry = 0u;
    const u32 count = word(game, self + 0x188u);
    if (count < 3u) {
        entry = self + 0xA4u + count * 0x48u;
        put_float(game, entry + 0x44u, value);
        put(game, table + (word(game, self + 0x188u) << 2), entry);
        const u32 grown = word(game, self + 0x188u) + 1u;
        put(game, self + 0x188u, grown);
        if (grown == 3u) {
            // (self + 0x188 - table) / 4 = 3 slots; the first parent is (3 - 2) / 2 = 0.
            const u32 size = 3u;
            const u32 parent = (size - 2u) / 2u;
            u32 node = table + (parent << 2);
            for (u32 i = 0;; ++i) {
                func_08BB1A00(game, table, parent - i, size, word(game, node), kComparator);
                node -= 4u;
                if (parent == i) break;
            }
        }
    } else {
        const u32 top = word(game, table);
        put(game, frame.at(0x40u), 0u);
        put_float(game, frame.at(0x44u), value);
        if (call_address(game, kComparator, {frame.at(0u), top}).v0 != 0u) {
            const u32 last = word(game, self + 0x184u);
            put(game, self + 0x184u, top);
            func_08BB1A00(game, table, 0u, (self + 0x184u - table) >> 2, last, kComparator);
            entry = word(game, table + 8u);
            put_float(game, entry + 0x44u, value);
            func_08BB191C(game, table, ((self + 0x188u - table) >> 2) - 1u, 0u, word(game, self + 0x184u), kComparator);
        }
    }
    return entry;
}

// 0x0893CA3C (a0 = the object; a1.. unused): for each of the four slots i (0-3) with the object's records s6 = [+8], s7 = [+0xC] and the flag 0x089557BC(object):
// when the flag is set 0x08955300(object, i) gives a record whose float +0xC8 becomes 3.0; otherwise with P = 0x08955300(object, i) and r = 0x0893C91C(object, i)'s
// float, the record's +0xBC + +0xC4 grows by 0x0893C80C(object, i, 2, f12 = r) and the corrections (s6[+0x6C] * 0, s5[+0x318] * 0x08B499B8(s6[+0x700]),
// minus s5[+0x318] * s6[+0x3C], with s5 = s7 + (i / 2) * 4) give P[+0xC8] = ((f - sum) * s6[+0x6C] / P[+0xD0] - s5[+0x318] + s7[(i / 2) * 29 + 0xDB]) - r,
// f being 0x0893C80C's float result. v0 = 4.
void update_slot_records(Game &game, u32 object) {
    GT_FRAME(0x50u);
    const float zero = 0.0f;
    const float three = 3.0f;
    const u32 block6 = word(game, object + 0x8u);
    const u32 block7 = word(game, object + 0xCu);
    const u32 flag = func_089557BC(game, object);
    for (u32 i = 0; i != 4u; ) {
        const u32 pair_value = i >> 1;
        const u32 pair_offset = pair_value << 2;
        const u32 row = pair_offset + block7;
        if (flag != 0u) {
            const u32 record = func_08955300(game, object, i);
            ++i;
            put_float(game, record + 0xC8u, three);
            continue;
        }
        const u32 record = func_08955300(game, object, i);
        const float measured = func_0893C91C(game, object, i);
        float sum = float_at(game, record + 0xBCu);
        sum = sum + float_at(game, record + 0xC4u);
        const float adjusted = func_0893C80C(game, object, i, 2u, measured);
        float target = adjusted;
        float scale = float_at(game, row + 0x318u);
        const float curve = func_08B499B8(game, float_at(game, block6 + 0x700u));
        const float rate = float_at(game, block6 + 0x6Cu);
        const float scaled_curve = hot::psp_mul(scale, curve);
        const float limit = float_at(game, block6 + 0x3Cu);
        const float rate_zero = hot::psp_mul(rate, zero);
        const float divisor = float_at(game, record + 0xD0u);
        const float scaled_limit = hot::psp_mul(scale, limit);
        sum = sum + rate_zero;
        const float again = float_at(game, row + 0x318u);
        const u32 index = (((pair_value << 5) - pair_offset) + pair_value) << 2;
        sum = sum + scaled_curve;
        const float table_value = float_at(game, index + block7 + 0x36Cu);
        sum = sum - scaled_limit;
        target = target - sum;
        target = hot::psp_mul(target, rate);
        target = target / divisor;
        target = target - again;
        target = target + table_value;
        target = target - measured;
        put_float(game, record + 0xC8u, target);
        ++i;
    }
}

void emit_color_words(Runtime &rt, u32 low24_source, u32 high8_source) {
    const u32 list = word(rt, hot::kGuListPointer);
    put(rt, list, 0x5C000000u | (low24_source & 0x00FFFFFFu));
    put(rt, list + 4u, 0x5D000000u | (high8_source & 0xFFu));
    put(rt, hot::kGuListPointer, list + 8u);
}

void write_record_state(Game &game, u32 self) {
    GT_FRAME(0x10u);
    func_08B59838(game);
    const u32 flags = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x16u))))) & 0xFFFFu;
    const bool colored = (flags & 0x14u) != 0u;
    if (colored) {
        const u32 color = word(game, (flags & 0x10u) != 0u ? (&g_08CE0DCC).address : (&g_08CE0DC8).address);
        emit_color_words(game, color, color >> 24);
    }
    if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x16u)))))) >= 0) {
        const u32 found = func_08B54D28(game, &g_08D695C8, self);
        func_08B550A8(game, found);
    } else {
        func_08B550A8(game, word(game, self));
    }
    if (colored) {
        // The byte +0x247 is read after the first word is stored (the list may overlap the state block).
        const u32 low = word(game, hot::kGuState + 0x244u);
        const u32 list = word(game, hot::kGuListPointer);
        put(game, list, 0x5C000000u | (low & 0x00FFFFFFu));
        put(game, list + 4u, 0x5D000000u | static_cast<u32>(u8_at(game, hot::kGuState + 0x247u)));
        put(game, hot::kGuListPointer, list + 8u);
    }
    u32 bits = word(game, self + 0x1Cu);
    if ((bits & 0xFu) != 0u) {
        for (const u32 bit : {1u, 2u, 4u, 8u}) {
            if ((bits & bit) == 0u) continue;
            func_08B57154(game, 0x64u + (bit == 1u ? 1u : bit == 2u ? 2u : bit == 4u ? 3u : 4u));
            bits = word(game, self + 0x1Cu);
        }
    }
    const u32 enabled = word(game, self + 0x18u) & 0x1Eu;
    if (enabled != 0u) func_08B571AC(game, enabled);
    func_08B5711C(game, 0x1DC0u);
}

// 0x08A04570 (a0 = the destination string, a2 = mode, a3 = a pointer to a pointer): after 0x08A03E58 fills the handle on the frame (+0x10; the string
// 0x08CA8D40 reports a missing one) and mode 0, 0x08A0AD70(temporary, handle + 0x20) and 0x08A6D2D4(temporary 2, temporary) build a string that is copied over the destination
// (0x08A5BAD8, unless it is the destination itself) and released (0x08A5B9EC); mode 1 takes *a3 (0x08CA8D38 when missing), asks its virtual +0xC for a value, builds the
// second temporary with 0x08A0B0CC and copies it over the handle's +0x20 (0x089641C4 and the word +0x10). Each temporary's buffer is then released (a count test with
// 0x08B60804, the block freed with 0x08B8542C when the count reaches zero) and the handle is released. v0 = the last call's.
u32 convert_with_handle(Game &game, u32 destination, u32 a1, u32 mode, u32 indirect) {
    u32 kept_v1 = 0u;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(Object_08A0B050, local_20, 0x20u);
    GT_LOCAL(u32, handle_slot, 0x10u);
    func_08A03E58(game, &handle_slot, a1);  // a1 is passed through untouched
    const auto release_buffer = [&](u32 slot, u32 scratch) {
        const u32 buffer = word(game, slot);
        const u32 header = buffer - 0xCu;
        if (header == &g_08D74FD0) return;
        if (static_cast<s32>(func_08B60804(game, buffer - 4u, 0xFFFFFFFFu)) > 0) return;
        func_08B8542C(game, header);
    };
    if (mode == 0u) {
        const u32 handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        func_08A0AD70(game, address_of(local_8), handle + 0x20u);
        func_08A6D2D4(game, &local_C, &local_8);
        if (destination != address_of(local_C)) gt_core_holder_reset(game, destination, local_C);
        gt_core_holder_destroy(game, &local_C);
        release_buffer(address_of(local_8), frame.at(1u));
    } else if (mode == 1u) {
        const u32 handle = handle_slot;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 source = word(game, indirect);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, source);
        low_word_before(game, vtable);
        kept_v1 = word(game, vtable + 0xCu);
        call_address(game, kept_v1, {address_of(local_4), source});
        const u32 member = handle + 0x20u;
        func_08A0B0CC(game, &local_20, address_of(local_4));
        if (member != address_of(local_20)) {
            func_089641C4(game, member, address_of(local_20));
            put(game, member + 0x10u, local_20.f10);
        }
        release_buffer(address_of(local_4), frame.at(0u));
    }
    return gt_core_holder_destroy(game, &handle_slot);
}

// 0x0889AB88 (a0 = an object, a1 = a side index, a2 = an optional table of limits at +0x58 / +0x5C): a pair of virtuals gives a holder (+0x44) and a part
// (+0x40 with the index); both must exist. The holder's virtual +0x18 fills three floats on the frame; with a table the first limit (+0x58, or +0x5C for
// an index of 2 and up) when nonzero lowers the second float to limit - the part's virtual +0x2C if that is smaller. The three floats go to 0x08B56364;
// then the holder's virtuals +0x14 and +0x10 (times 57.2958) feed 0x08B5606C and 0x08B55FB0 (the second one signed by the index parity), the part's virtual
// +0x28 (on the part, times 0.5, signed likewise) feeds 0x08B56364 again with two zeros. v0 = the last call's (the part's, when either object is missing).
void aim_through_virtuals(Game &game, u32 object, u32 index, u32 table) {
    GT_FRAME(0x40u);
    const bool odd = (index & 1u) != 0u;
    const u32 holder = call_pointer(game, word(game, word(game, object) + 0x44u), {object}).v0;
    const u32 part = call_pointer(game, word(game, word(game, object) + 0x40u), {object, index}).v0;
    if (holder == 0u || part == 0u) return;
    call_pointer(game, word(game, word(game, holder) + 0x18u), {holder, frame.at(0u)});
    if (table != 0u) {
        const float limit = float_at(game, table + 0x58u + (static_cast<s32>(index) >= 2 ? 4u : 0u));
        if (limit != 0.0f) {
            const float reading = call_pointer(game, word(game, word(game, part) + 0x2Cu), {part}).f0;
            const float margin = limit - reading;
            if (margin < float_at(game, frame.at(4u))) put_float(game, frame.at(4u), margin);
        }
    }
    const float degrees = std::bit_cast<float>(0x42652EE0u);
    const float second = float_at(game, frame.at(4u));
    const float third = float_at(game, frame.at(8u));
    func_08B56364(game, float_at(game, frame.at(0u)), second, third);
    const float first_angle = call_pointer(game, word(game, word(game, holder) + 0x14u), {holder}).f0;
    func_08B5606C(game, hot::psp_mul(first_angle, degrees));
    const float second_angle = hot::psp_mul(call_pointer(game, word(game, word(game, holder) + 0x10u), {holder}).f0, degrees);
    func_08B55FB0(game, hot::psp_mul(odd ? -1.0f : 1.0f, second_angle));
    const float spin = call_pointer(game, word(game, word(game, part) + 0x28u), {part}).f0;
    func_08B56364(game, hot::psp_mul(odd ? 0.5f : -0.5f, spin), 0.0f, 0.0f);
}

// 0x089CE23C (a0 = the object, a1 = a key): with the flag 0x10 in the word +0x14C the scale f20 = 0x089CD978 / 0x089CD19C and the offset f21 = 0x089CD910 * [+0x140] + [+0x124]
// apply when 0x089CD19C(object) is above 0 (else 1.0 and 0.0). When 0x089CE03C(object, key) accepts, the record 0x089CE1F4(object, key) names a target (its word +0xC, or
// the object's +0x154; none gives 0): its four floats (+0x10 shifted by f21, +0x14, +0x18, +0x1C, scaled by f20) go to 0x0896A9C4(target, frame ...) and the target's
// word +0xE0 gets bit 14 = (record flags +0x20 & 0x30000 == 0x30000), then 0x089687D8 / 0x08968850 get the flag bits 19 and 20. v0 = the target or 0.
u32 apply_record_to_target(Game &game, u32 self, u32 key) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    float scale = 1.0f;
    float offset = 0.0f;
    if ((word(game, self + 0x14Cu) & 0x10u) != 0u) {
        const float basis = func_089CD19C(game, self);
        if (!(basis <= 0.0f)) {
            scale = func_089CD978(game, self);
            const float divisor = func_089CD19C(game, self);
            scale = scale / divisor;
            const float gain = func_089CD910(game, self);
            offset = hot::psp_mul(gain, float_at(game, self + 0x140u)) + float_at(game, self + 0x124u);
        }
    }
    if (func_089CE03C(game, self, key) == 0u) {
        return 0u;
    }
    const u32 record = func_089CE1F4(game, self, key);
    u32 target = word(game, record + 0xCu);
    if (target == 0u) {
        target = word(game, self + 0x154u);
        if (target == 0u) {
            return 0u;
        }
    }
    float a = float_at(game, record + 0x10u);
    float b = float_at(game, record + 0x14u);
    float c = float_at(game, record + 0x18u);
    a = a - offset;
    b = hot::psp_mul(scale, b);
    float d = float_at(game, record + 0x1Cu);
    a = hot::psp_mul(scale, a);
    c = hot::psp_mul(scale, c);
    b = b + 0.0f;
    d = hot::psp_mul(scale, d);
    a = offset + a;
    local_C = a;
    local_8 = b;
    local_4 = c;
    local_0 = d;
    func_0896A9C4(game, target, &local_C, &local_8, &local_4, &local_0);
    const u32 flags = word(game, record + 0x20u);
    const u32 word_e0 = word(game, target + 0xE0u);
    put(game, target + 0xE0u, ((word_e0 & ~(1u << 14u)) | (((((flags & 0x30000u) - 0x30000u) < 1u ? 1u : 0u) & 1u) << 14u)));
    func_089687D8(game, target, (word(game, record + 0x20u) >> 19) & 1u);
    func_08968850(game, target, (word(game, record + 0x20u) >> 20) & 1u);
    return target;
}

// 0x089A7C80 (a0 = the object, a1 = a value): waits until 0x089A717C(object) answers nonzero, then until 0x089A6EA4(object) does (each retry runs 0x08B1A844 and
// 0x089C4558(1)); 0x089A6EA4 must then answer 1 and 0x089A6F38 0 (else that answer is returned). With the member +0x2C set, a vector of three strings is built on the frame
// (0x08A76AA0 for each, the pairs 0x08A76AAC(value) / 0x08A76AAC(object) copied into the second and third with 0x08A5BAD8), the member's virtual +0xCC(member, slot 0, 2, slot 1)
// runs (0x08CA4F34 reports a missing member) and the strings are released (0x08A5B9EC). v0 = 0x089A6F84(object, 1) or the answer that stopped it.
void run_object_with_strings(Game &game, u32 self, u32 value) {
    u32 kept_v1 = 0u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A5BAD8, local_18, 0x18u);
    if (func_089A717C(game, self) == 0u) return;
    while (func_089A6EA4(game, self) == 0u) {
        func_08B1A844(game);
        func_089C4558(game, 1u);
    }
    if (func_089A6EA4(game, self) != 1u) return;
    if (func_089A6F38(game, self) != 0u) return;
    if (word(game, self + 0x2Cu) != 0u) {
        GT_LOCAL(u32, first, 0x10u);
        const u32 second = frame.at(0x14u);
        const u32 end = frame.at(0x1Cu);
        func_08A76AA0(game, address_of(first));
        for (u32 slot = second; slot != end; slot += 4u) func_08A76AA0(game, slot);
        GT_LOCAL(u32, scratch, 0xCu);
        local_8 = value;
        func_08A76AAC(game, address_of(scratch), address_of(local_8));
        if (second != address_of(scratch)) gt_core_holder_reset(game, second, scratch);
        gt_core_holder_destroy(game, &scratch);
        GT_LOCAL(u32, scratch2, 4u);
        local_0 = self;
        func_08A76AAC(game, address_of(scratch2), address_of(local_0));
        if (address_of(local_18) != address_of(scratch2)) gt_core_holder_reset(game, &local_18, scratch2);
        gt_core_holder_destroy(game, &scratch2);
        const u32 member = word(game, self + 0x2Cu);
        if (member == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, member);
        kept_v1 = word(game, vtable + 0xCCu);
        call_address(game, kept_v1, {member, address_of(first), 2u, second});
        for (u32 slot = end - 4u;; slot -= 4u) {
            gt_core_holder_destroy(game, slot);
            if (slot == second) break;
        }
        gt_core_holder_destroy(game, &first);
    }
    func_089A6F84(game, self, 1u);
}

} // namespace

GT_FUNCTION(0x0889AB88u, func_0889AB88, Void, (Game &game, Ptr<Object_08899D84> object, u32 index, u32 table)) {
    aim_through_virtuals(game, object, index, table);
}

GT_FUNCTION(0x0889B1FCu, func_0889B1FC, Void, (Game &game, Ptr<Object_0889B1FC> self, Ptr<Object_08899D84> argument_value)) {
    emit_record_groups(game, self, argument_value);
}

GT_FUNCTION(0x088AA504u, func_088AA504, Void, (Game &game, Ptr<Object_08899D84> self, Ptr<Car> flag)) {
    reset_entry_tables(game, self, flag);
}

GT_FUNCTION(0x088B723Cu, func_088B723C, Word, (Game &game, Ptr<Object_088B723C> self, float value)) {
    return push_value_into_heap(game, self, value);
}

GT_FUNCTION(0x088BB780u, func_088BB780, Float, (Game &game, Ptr<Object_088BB664_1> curve, float x)) {
    return ramp_between_values(game, curve, x);
}

GT_FUNCTION(0x0893CA3Cu, func_0893CA3C, Void, (Game &game, Ptr<Car> object)) {
    update_slot_records(game, object);
}

GT_FUNCTION(0x089A7C80u, func_089A7C80, Void, (Game &game, Ptr<Object_089A6C20> self, Ptr<Object_08809BB0_1> value)) {
    run_object_with_strings(game, self, value);
}

GT_FUNCTION(0x089C5E4Cu, func_089C5E4C, Void, (Game &game, u32 self)) {
    rebuild_name_members(game, self);
}

GT_FUNCTION(0x089CE23Cu, func_089CE23C, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return apply_record_to_target(game, self, key);
}

GT_FUNCTION(0x08A04570u, func_08A04570, Word, (Game &game, u32 destination, u32 a1, u32 mode, Ptr<Object_08A04570_3> indirect)) {
    return convert_with_handle(game, destination, a1, mode, indirect);
}

GT_FUNCTION(0x08B5358Cu, func_08B5358C, Word, (Game &game, Ptr<Object_08B53258> a0, u32, u32, u32, float)) {
    write_record_state(game, a0);
    return func_08B57138(game, 0xFFFFu);
}

} // namespace gt::game
