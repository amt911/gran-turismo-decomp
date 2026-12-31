// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 wsbw(u32 value) {
    return ((value & 0xFFu) << 24) | ((value & 0xFF00u) << 8) | ((value & 0xFF0000u) >> 8) | (value >> 24);
}

bool decrement_reaches_zero(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_holder(Game &game, u32 holder) {
    if (!decrement_reaches_zero(game, holder + 4u)) return;
    call_virtual(game, holder, 8u, {holder});
    if (!decrement_reaches_zero(game, holder + 8u)) return;
    call_virtual(game, holder, 0xCu, {holder});
}

// 0x08B764AC (a0 = the target, a1 = the first node, a2 = the limit): walks the linked records the same way as 0x08B7634C (relative links, the word +4 the distance back to the
// owner entry, a word 0 at +0 ending the list); for every record with an owner the type code and selector (0x08B75F68 / 0x08B75EDC, re-asked when the owner changes and flag 4 of the
// word +0x10 of a0 is set) read the record's value and extent (0x08B75DA0 into sp and sp + 4; without a type code the words +8 / +0xC); a non-zero value
// whose offset from the limit is within the extent (a2 - value < extent, unsigned) returns the record. v0 = that record, 0 when none.
u32 find_node_covering(Game &game, u32 target, u32 node, u32 limit) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    u32 code = (word(game, target + 0x10u) >> 3) & 0xFFu;
    u32 selector = func_08B75EDC(game, code, target);
    if (word(game, node) == 0u) {
        return 0u;
    }
    u32 previous_owner = 0u;
    for (;;) {
        const u32 back = word(game, node + 4u);
        if (back != 0u) {
            if ((word(game, target + 0x10u) & 4u) != 0u) {
                const u32 owner = node + 4u - back;
                if (previous_owner != owner) {
                    const u32 type = get_augmentation_encoding(game, owner);
                    selector = func_08B75EDC(game, type & 0xFFu, target);
                    code = type;
                    previous_owner = owner;
                }
            }
            u32 value;
            u32 extent;
            bool candidate;
            if (code == 0u) {
                value = word(game, node + 8u);
                extent = word(game, node + 0xCu);
                local_0 = value;
                local_4 = extent;
                candidate = value != 0u;
            } else {
                const u32 kind = code & 0xFFu;
                const u32 fetched = read_encoded_value_3(game, kind, selector, node + 8u, address_of(local_0));
                read_encoded_value_3(game, kind & 0xFu, 0u, fetched, address_of(local_4));
                const u32 width = get_encoded_value_size(game, kind);
                u32 mask = 0xFFFFFFFFu;
                if (width < 4u) mask = (1u << ((width << 3) & 31u)) - 1u;
                value = local_0;
                extent = local_4;
                candidate = (mask & value) != 0u;
            }
            if (candidate && (limit - value) < extent) {
                return node;
            }
        }
        const u32 following = word(game, node) + node;
        if (word(game, following + 4u) == 0u) {
            return 0u;
        }
        node = following + 4u;
    }
}

struct PackedFloat {
    u32 bits;
    u32 mantissa;
};

PackedFloat pack_soft_float(u32 kind, u32 sign, s32 exponent, u32 mantissa) {
    u32 field = 0u;
    u32 exponent_field = 0u;
    if (kind < 2u) {
        field = (mantissa | 0x000FFFFFu) & 0x7FFFFFu;
        exponent_field = 0xFFu;
    } else if (kind == 4u) {
        exponent_field = 0xFFu;
    } else if (kind == 2u || mantissa == 0u) {
        field = 0u;
    } else if (exponent < -126) {
        const u32 shift = static_cast<u32>(-126 - exponent);
        u32 value = 0u;
        u32 low = 0u;
        if (static_cast<s32>(shift) < 26) {
            const u32 sticky = (mantissa & ((1u << (shift & 31u)) - 1u)) != 0u ? 1u : 0u;
            value = (mantissa >> (shift & 31u)) | sticky;
            low = value & 0x7Fu;
        }
        if (low == 0x40u) {
            if ((value & 0x80u) != 0u) value += 0x40u;
        } else {
            value += 0x3Fu;
        }
        exponent_field = 0x3FFFFFFFu < value ? 1u : 0u;
        field = (value >> 7) & 0x7FFFFFu;
    } else if (exponent >= 128) {
        exponent_field = 0xFFu;
    } else {
        u32 biased = static_cast<u32>(exponent) + 0x7Fu;
        if ((mantissa & 0x7Fu) == 0x40u) {
            if ((mantissa & 0x80u) != 0u) mantissa += 0x40u;
        } else {
            mantissa += 0x3Fu;
        }
        if (static_cast<s32>(mantissa) < 0) {
            mantissa >>= 1;
            biased = static_cast<u32>(exponent) + 0x80u;
        }
        field = (mantissa >> 7) & 0x7FFFFFu;
        exponent_field = biased & 0xFFu;
    }
    return {field | (exponent_field << 23) | ((sign & 1u) << 31), field};
}

// 0x088FDDF8 (a0 = a big-endian object with the magic 0x47636966): rebases its pointers by the distance of the object from the base offset in +4 (itself then stored as the address): the
// table at +0x14 (count +0x10; each non-zero entry plus the delta, then 0x088FD9F0(entry, delta) is called with the entry), and the tables at +0x1C and +0x24 (count +0x18, entries rebased the
// same way). v0 = the magic for another object, else 0.
void rebase_big_endian_object(Game &game, u32 self) {
    GT_FRAME(0x10u);
    constexpr u32 kMagic = 0x47636966u;
    if (wsbw(word(game, self)) != kMagic) return;
    const u32 delta = self - wsbw(word(game, self + 4u));
    put(game, self + 4u, (((self & 0xFFu) << 24) | ((self & 0xFF00u) << 8) | ((self & 0xFF0000u) >> 8) | (self >> 24)));
    put(game, self + 0x14u, wsbw(wsbw(word(game, self + 0x14u)) + delta));
    const auto rebase_entry = [&](u32 entry_address) {
        const u32 value = wsbw(word(game, entry_address));
        if (value != 0u) put(game, entry_address, wsbw(delta + value));
    };
    const u32 first_count = wsbw(word(game, self + 0x10u));
    for (u32 index = 0u; index < first_count; ++index) {
        const u32 entry_address = wsbw(word(game, self + 0x14u)) + index * 4u;
        rebase_entry(entry_address);
        rebase_big_endian_offsets(game, wsbw(word(game, wsbw(word(game, self + 0x14u)) + index * 4u)), delta);
    }
    put(game, self + 0x1Cu, wsbw(delta + wsbw(word(game, self + 0x1Cu))));
    for (u32 index = 0u; index < wsbw(word(game, self + 0x18u)); ++index) rebase_entry(wsbw(word(game, self + 0x1Cu)) + index * 4u);
    put(game, self + 0x24u, wsbw(delta + wsbw(word(game, self + 0x24u))));
    for (u32 index = 0u; index < wsbw(word(game, self + 0x18u)); ++index) rebase_entry(wsbw(word(game, self + 0x24u)) + index * 4u);
}

// 0x08B46FB0 (a0 = the object, a1 / a2 / flags_word = the arguments passed on): with a non-zero byte +0x8C, platform::net_adhoc_pdp_create(object + 0x70, 0, 0x2000, 0) opens a handle (negative gives v0 = 0), the object's virtual
// +0xA0 gives a slot whose word +0 keeps it, the slot's block (+4) is set up from object + 0x70 (0x08B3F8C0), its bytes +0x30 / +0x32 set and the packet at sp + 6 assembled (0x08B36018, 0x08B3FA98,
// 0x08B3F8C0, 0x08B3FA3C, 0x08B3F8A0, 0x08B3FA54) and handed to platform::net_adhoc_pdp_send(handle, size, length, a1, a2, 1000000, 1); the slot is passed to the virtual +0xA8, marked -1 first when it failed. v0 = 1 on success.
u32 start_transfer(Game &game, u32 object, u32 first, u32 second, u32 flags_word) {
    u32 answer = 0u;
    const u32 flags = flags_word & 0xFFFFu;
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 stream = object + 0x70u;
    answer = u8_at(game, object + 0x8Cu);
    if (answer == 0u) {
        return 0u;
    }
    const s32 handle = platform::net_adhoc_pdp_create(game, stream, 0, 0x2000, 0u);
    GT_LOCAL(Object_08B3F7CC, packet, 6u);
    if (handle < 0) {
        return 0u;
    }
    const u32 slot = call_pointer(game, word(game, word(game, object) + 0xA0u), {object, 0u}).v0;
    put(game, slot, handle);
    set_six_byte_key(game, slot + 4u, stream);
    put8(game, slot + 0x30u, 1u);
    put8(game, slot + 0x32u, 1u);
    gt_libc_memset(game, &local_0, 0xFFu, 6u);
    reset_record_2(game, &packet);
    set_six_byte_key(game, &packet, pointer_cast<Object_08838DA8_1>(&local_0));
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(&packet), flags);
    const u32 stored = word(game, slot);
    const u32 size = func_08B3F8A0(game, address_of(packet));
    const u32 length = func_08B3FA54(game, pointer_cast<Object_08B3FA54>(&packet));
    const s32 result = platform::net_adhoc_pdp_send(game, stored, size, length & 0xFFFFu, first, second, 0x000F4240, 1);
    if (result >= 0) {
        call_pointer(game, word(game, word(game, object) + 0xA8u), {object, slot});
        return 1u;
    }
    put(game, slot, 0xFFFFFFFFu);
    call_pointer(game, word(game, word(game, object) + 0xA8u), {object, slot});
    return 0u;
}

// 0x08B43E44 (a0 = the object, a1 = a kind, a2 = an argument, a3 = a halfword, t0 = the payload, t1 = its length): when the object's virtual +0xA4 allows it and the kind is 0 or 2 with a payload of at most 0x400 bytes, a
// message record (halfwords a3 and the length, then the payload, 0x08B79A88) is built at sp + 0x10 and under the lock at +0x12C (0x08B344E0 / 0x08B3457C) delivered: kind 0 through 0x08B42A90(object, 0x4E2C, record, length + 0x14,
// 1, 1, 0, 0), kind 2 through the record found by 0x08B3EE8C(object + 0x8DC) and 0x08B40950(object, record, 0x4E2C, sp, length + 0x14, 1). v0 = 1 when delivered or the kind is not 0 / 2, else 0.
u32 send_message_record(Game &game, u32 object, u32 kind, u32 argument_value, u32 halfword, u32 payload, u32 length) {
    GT_FRAME(0x450u);
    GT_LOCAL(Object_0880D054_2, local_14, 0x14u);
    if (call_pointer(game, word(game, word(game, object) + 0xA4u), {object}).v0 == 0u) {
        return 0u;
    }
    gt_libc_memset(game, frame.at(0u), 0u, 0x414u);
    if (kind != 2u && kind != 0u) {
        return 0u;
    }
    if (!(length < 0x401u)) {
        return 0u;
    }
    const u32 lock = object + 0x12Cu;
    const u32 total = length + 0x14u;
    call_pointer(game, word(game, word(game, object) + 0x90u), {object});
    put16(game, frame.at(0x10u), static_cast<u16>(halfword));
    put16(game, frame.at(0x12u), static_cast<u16>(length));
    gt_libc_memcpy(game, &local_14, payload, length);
    gt_libc_page_heap_heap_lock(game, lock);
    bool delivered = true;
    if (kind == 0u) {
        delivered = send_command_to_entries(game, object, 0x4E2Cu, frame.at(0u), total, 1u, 1u, 0u, 0u) != 0u;
    } else if (kind == 2u) {
        const u32 record = func_08B3EE8C(game, object + 0x8DCu, argument_value);
        delivered = false;
        if (record != 0u) delivered = send_to_entry(game, object, record, 0x4E2Cu, frame.at(0u), total, 1u) != 0u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return delivered ? 1u : 0u;
}

// 0x08AE9798 (a0 = {+0 first record, +4 last record, +8 count, +0xC cursor}, a1 = a key): the records are 0x38 bytes in the table whose address is the word 0x08D40A3C. The first loop takes up to `count`
// records from the cursor (wrapping to the first after the last) and returns the word +0 of the first one whose flag bit 0 (+4) is clear. When all are set: a key >= 0 picks, among the records from first to last
// whose signed halfword +6 is >= the key, the one with the smallest value (ties: the larger word +0xC); a key < 0 the one with the largest value above the key. v0 = its word +0, -1 when none.
u32 pick_record_by_priority(Game &game, u32 self, s32 key) {
    u32 result = 0u;
    const u32 first = word(game, self);
    const s32 last = static_cast<s32>(word(game, self + 4u));
    const s32 count = static_cast<s32>(word(game, self + 8u));
    s32 cursor = static_cast<s32>(word(game, self + 0xCu));
    if (count > 0) {
        const u32 table = g_level_record_table;
        for (s32 taken = 0; taken < count;) {
            const u32 record = table + static_cast<u32>(cursor) * 0x38u;
            const u32 flags = u8_at(game, record + 4u) & 1u;
            ++cursor;
            ++taken;
            if (last < cursor) cursor = static_cast<s32>(first);
            if (flags == 0u) {
                return word(game, record);
            }
        }
    }
    s32 best_value = -1;
    u32 best_word = 0xFFFFFFFFu;
    s32 best_second = -1;
    if (last < static_cast<s32>(first)) {
        return 0xFFFFFFFFu;
    }
    const u32 table = g_level_record_table;
    for (s32 index = static_cast<s32>(first); index <= last; ++index) {
        const u32 record = table + static_cast<u32>(index) * 0x38u;
        const s32 value = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 6u))))));
        if (key >= 0) {
            if (value < key) continue;
            const s32 second = static_cast<s32>(word(game, record + 0xCu));
            const bool better = static_cast<s32>(best_word) < 0 || value < best_value || (value == best_value && best_second < second);
            if (!better) continue;
            best_word = word(game, record);
            best_value = value;
            best_second = second;
        } else {
            if (!(key < value)) continue;
            if (static_cast<s32>(best_word) >= 0 && !(best_value < value)) continue;
            best_word = word(game, record);
            best_value = value;
        }
    }
    result = best_word;
    if (static_cast<s32>(best_word) < 0) return 0xFFFFFFFFu;
    return result;
}

// 0x088F360C (a0 passed on, a1 = the array of 16-byte records, a2 = the first index, a3 = the last): a quicksort by the float at +8 of each record (pivot = the middle one, records swapped as four words); the
// left part is sorted by a recursive call, the loop goes on with the right part. v0 = first + last of the final range, v1 = the last scan count (or the callee's), f0 the last float read.
void sort_records_by_float(Game &game, u32 object, u32 base, s32 low, s32 high) {
    float scanned_key = 0.0f;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (high < 0) return;
    const auto record = [&](s32 index) { return base + static_cast<u32>(index) * 16u; };
    do {
        const float pivot = float_at(game, record((low + high) >> 1) + 8u);
        s32 i = low;
        s32 j = high;
        for (;;) {
            scanned_key = float_at(game, record(i) + 8u);
            while (scanned_key < pivot) {
                ++i;
                scanned_key = float_at(game, record(i) + 8u);
            }
            scanned_key = float_at(game, record(j) + 8u);
            u32 passes = 0u;
            if (pivot < scanned_key) {
                u32 address = record(j) - 8u;
                bool again;
                do {
                    scanned_key = float_at(game, address);
                    ++passes;
                    again = pivot < scanned_key;
                    address -= 16u;
                } while (again);
            }
            j -= static_cast<s32>(passes);
            if (!(i < j)) break;
            const u32 left = record(i);
            const u32 right = record(j);
            const u32 w0 = word(game, left);
            const u32 w4 = word(game, left + 4u);
            const u32 w8 = word(game, left + 8u);
            const u32 wc = word(game, left + 0xCu);
            local_4 = w4;
            local_C = wc;
            local_0 = w0;
            local_8 = w8;
            put(game, left + 4u, word(game, right + 4u));
            put(game, left + 0xCu, word(game, right + 0xCu));
            put(game, left + 8u, word(game, right + 8u));
            const u32 right_head_word = word(game, right);
            put(game, left, right_head_word);
            put(game, right + 0xCu, wc);
            put(game, right, w0);
            put(game, right + 4u, w4);
            put(game, right + 8u, w8);
            ++i;
            --j;
        }
        if (low < i - 1) sort_records_by_float_2(game, object, base, static_cast<u32>(low), static_cast<u32>(i - 1));
        low = j + 1;
    } while (low < high);
}

// 0x08B441C4 (a0 = the object, a2 = a key for the list at +0x8DC, a3 = a record, t0 = the kind (0xC, otherwise v0 = 0xC), t2 / t3 = two words): a node of the list (0x08B3F144) gets the two words (+0x38 / +0x3C),
// state 4 (+0x28) and the halfword +8 of the record (or its own first halfword) as its second; the virtual +0x98 gives the halfword kept at object + 0xBD0; the node is sent to the others (0x08B40950 / 0x08B42A90
// with the 0x58-byte block at sp + 0x10) and every other owner in the list gets the same notice. v0 = the last call's result.
void announce_list_node(Game &game, u32 object, u32 key, u32 record, u32 kind, u32 low, u32 high) {
    u32 answer = 0u;
    GT_FRAME(0x90u);
    if (kind != 0xCu) return;
    const u32 list = object + 0x8DCu;
    const u32 node = find_record_by_key_2(game, list, key);
    if (node == 0u) return;
    put(game, node + 0x38u, low);
    put(game, node + 0x3Cu, high);
    put(game, node + 0x28u, 4u);
    const u32 half = u16_at(game, record + 8u);
    put16(game, node + 2u, static_cast<u16>(half == 0u ? u16_at(game, node) : half));
    GT_LOCAL(Object_08B3E788, handle_slot, 0x18u);
    GT_LOCAL(u8, block, 0x10u);
    const u32 halfword = call_virtual(game, object, 0x98u, {object}).v0;
    put16(game, object + 0xBD0u, static_cast<u16>(halfword));
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0xCu), 0u);
    send_to_entry(game, object, node, 0x4E22u, frame.at(0u), 0x10u, 1u);
    reset_both_records(game, &handle_slot);
    gt_libc_memset(game, &block, 0u, 0x58u);
    copy_record_fields(game, &handle_slot, node);
    send_command_to_entries(game, object, 0x4E24u, &block, 0x58u, 0u, 1u, 0u, 0u);
    u32 cursor = func_08B3F3C8(game, list);
    if (cursor == 0u) return;
    answer = word(game, cursor);
    for (;;) {
        const u32 owner = answer;
        if (owner != 0u && owner != node) {
            copy_record_fields(game, &handle_slot, owner);
            send_to_entry(game, object, node, 0x4E24u, address_of(block), 0x58u, 1u);
        }
        cursor = word(game, cursor + 8u);
        if (cursor == 0u) return;
        answer = word(game, cursor);
    }
}

// 0x08915E94 (a0 = the object, a1 = a source, flag_word = a flag byte): f0 = 1.0 for a zero flag, else 0.0, stored at +0xC (+0x1C and +0x2C cleared); with the flag set 0x088FBA1C(source, object + 0x10 / + 0x20, sp) is read twice into
// {non-zero flag byte, float} records at sp + 8 / sp + 0x10; when both are non-zero the two floats (sp + 0xC, sp + 0x14) are ordered so the distance between them is
// at most half of 0x088FB028(source): the lower goes to +0x1C and the higher to +0x2C, or the other way round when the span is shorter than that half.
void init_float_pair(Game &game, u32 object, u32 source, u32 flag_word) {
    float answer_5 = 0.0f;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x50u);
    put_float(game, object + 0xCu, (flag != 0u ? 0.0f : 1.0f));
    put(game, object + 0x1Cu, 0u);
    put(game, object + 0x2Cu, 0u);
    if (flag == 0u) return;
    for (u32 index = 0; index < 2u; ++index) {
        put(game, frame.at(0u), 0u);
        const float answer_3 = get_distance_along_track_3(game, source, object + 0x10u + 0x10u * index, frame.at(0u));
        const u32 record = frame.at(8u) + 8u * index;
        put8(game, record, static_cast<u8>(answer_3 != 0.0f ? 1u : 0u));
        put_float(game, record + 4u, answer_3);
    }
    answer = u8_at(game, frame.at(8u));
    if (answer == 0u) return;
    answer_2 = u8_at(game, frame.at(0x10u));
    if (answer_2 == 0u) return;
    const float first = float_at(game, frame.at(0xCu));
    const float second = float_at(game, frame.at(0x14u));
    if (first <= second && second <= first) {
        put_float(game, object + 0x2Cu, second);
        put_float(game, object + 0x1Cu, first);
        return;
    }
    const float answer_4 = get_first_header_float(game, source);
    answer_5 = hot::psp_mul(answer_4, 0.5f);
    const bool shorter = first <= second ? answer_5 < second - first : first - second < answer_5;
    if (!shorter) {
        put_float(game, object + 0x2Cu, second);
        put_float(game, object + 0x1Cu, first);
    } else {
        put_float(game, object + 0x2Cu, first);
        put_float(game, object + 0x1Cu, second);
    }
}

// 0x08BE0238 (a0 = the object): destructor of an object with three shared holders: the vtable word +0 goes to 0x08CC6850, the holder at +0x44 is released, the vtable word to 0x08CC6838, 0x08B28DC4(object + 0x18) runs, then
// the holders at +0x10 and +8 are released; the object is then handed to 0x08B64654 as a tail call.
void release_shared_members(Game &game, u32 self) {
    {
        GT_FRAME(0x10u);
        u32 holder = word(game, self + 0x44u);
        put(game, self, methods_08CC6850);
        if (holder != 0u) release_holder(game, holder);
        put(game, self, methods_08CC6838);
        LightMutex_delete_mutex(game, self + 0x18u);
        holder = word(game, self + 0x10u);
        if (holder != 0u) release_holder(game, holder);
        holder = word(game, self + 8u);
        if (holder != 0u) release_holder(game, holder);
    }
    operator_delete(game, self);
}

} // namespace

GT_FUNCTION(0x088F360Cu, sort_records_by_float_2, Void, (Game &game, Ptr<Object_088F2BA8> object, Ptr<Object_088F360C_1> base, s32 low, s32 high)) {
    sort_records_by_float(game, object, base, low, high);
}

GT_FUNCTION(0x088FDDF8u, rebase_big_endian_object_2, Void, (Game &game, Ptr<Object_088FDA54> self)) {
    rebase_big_endian_object(game, self);
}

GT_FUNCTION(0x08915E94u, init_float_pair_2, Void, (Game &game, Ptr<Object_08915E94> object, Ptr<Object_08898918_1> source, u32 flag)) {
    init_float_pair(game, object, source, flag);
}

GT_FUNCTION(0x08AE9798u, pick_record_by_priority_2, Word, (Game &game, Ptr<Object_08AE9798> self, s32 key)) {
    return pick_record_by_priority(game, self, key);
}

GT_FUNCTION(0x08B43E44u, Class_08CDA9A0_send_message, Word, (Game &game, Ptr<Object_08B08450> object, u32 kind, u32 argument_value, u32 halfword, Ptr<u8> payload, u32 length)) {
    return send_message_record(game, object, kind, argument_value, halfword, payload, length);
}

GT_FUNCTION(0x08B441C4u, forward_list_node_announcement, Void, (Game &game, Ptr<Object_08B08450> object, u32, u32 key, Ptr<Object_08B441C4_3> record, u32 kind, u32, u32 low, u32 high)) {
    announce_list_node(game, object, key, record, kind, low, high);
}

GT_FUNCTION(0x08B46FB0u, Class_08CDAAB8_start_transfer, Word, (Game &game, Ptr<Object_08B46270> object, u32 first, u32 second, u32 flags_word)) {
    return start_transfer(game, object, first, second, flags_word);
}

GT_FUNCTION(0x08B72564u, pack_float, Float, (Game &game, Ptr<Object_08B72564> self)) {
    const PackedFloat packed = pack_soft_float(self->first_part, self->second_part, static_cast<s32>(self->third_part), self->fourth_part);
    const float result = std::bit_cast<float>(packed.bits);
    return result;
}

GT_FUNCTION(0x08B764ACu, find_covering_node, Word, (Game &game, Ptr<Object_08B76150> target, Ptr<Object_08B7634C_1> node, u32 limit)) {
    return find_node_covering(game, target, node, limit);
}

GT_FUNCTION(0x08BE0238u, Class_08CC6850_destroy_and_free, Void, (Game &game, Ptr<Object_0896147C> self)) {
    release_shared_members(game, self);
}

} // namespace gt::game
