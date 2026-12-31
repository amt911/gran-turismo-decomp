// Functions from 08C40000 on, in address order.
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08C40088 (a0 = output, a1 = begin, a2 = end, a3 = a {table, size, kind} range): for every 0x20-byte element of
// [begin, end) the entry at table + size/2 runs (a word from a table of tables when size is odd) with the kind byte;
// the range header is copied to the output. v0 = a0.
GT_FUNCTION(0x08C40088u, visit_entries_copy_range_header, Word, (Game &game, Ptr<Object_08C40088> out, u32 begin, u32 end, Ptr<Object_08C40088_3> range)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 flag = range->f8;
    local_0 = flag;  // spilled before the other two header words are read
    const u32 table = range->table;
    const u32 size = range->size;
    u32 source = begin;
    if (begin != end) {
        const u32 half = static_cast<u32>(static_cast<s32>(size) >> 1);
        const bool indirect = (size & 1u) != 0u;
        const u32 kind = flag & 0xFFu;
        do {
            const Ptr<Object_08C40088_element> element = source + half;
            const u32 target = indirect ? word(game, element->offset + table) : table;
            call_pointer(game, target, {element, kind});
            source += 0x20u;
        } while (end != source);
    }
    out->table = table;
    out->size = size;
    // The flag byte comes back from the stack slot (a callee may have changed it), and stays in v1.
    const u32 kept_flag = local_0;
    out->kept_flag = kept_flag;
    return out;
}

// func_XXXXXXXX (relocation loop): see relocation_loop (relocate, element, stride).
GT_FUNCTION(0x08C403CCu, rebase_counter_record_array, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C40364_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF7460u` routines are empty (0x08AFCE4C) and hand it back as it came.
    clamp_slot_for_advance_counter(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            rebase_and_advance_counter(game, base + offset, delta);
            offset += 152u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C404C4u, rebase_flag_record_array, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C4022C_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF7618u` routines are empty (0x08AFCE4C) and hand it back as it came.
    clamp_slot_for_clear_flag(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            rebase_and_clear_flag(game, base + offset, delta);
            offset += 12u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C40724u, rebase_entry_array, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C4015C_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF76F8u` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C4015C(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            func_08AF76F8(game, base + offset, delta);
            offset += 28u;
        } while (count != index);
    }
}

// Copies 0xC-byte records from a2 into [a0, a1); v0 = the source's first word (constant across the copy).
GT_FUNCTION(0x08C40904u, fill_twelve_byte_records, Void, (Game &game, u32 dst, u32 end, Ptr<Object_08C40904_2> src)) {
    if (dst == end) return;
    const u32 first = src->f0;
    for (;;) {
        put(game, dst, first);
        put(game, dst + 4u, src->f4);
        put(game, dst + 8u, src->f8);
        dst += 0xCu;
        if (end == dst) break;
    }
}

// 0x08C40938: the first pointer in [first, last) whose target has the halfword `wanted` at +4.
GT_FUNCTION(0x08C40938u, find_by_halfword_id, Word, (Game &game, Ptr<u32> first, Ptr<u32> last, u32 wanted)) {
    const s32 blocks = static_cast<s32>(last - first) >> 4;
    Ptr<u32> cursor = first;
    for (s32 block = 0; block < blocks; ++block) {
        for (u32 lane = 0u; lane < 4u; ++lane) {
            if (u16_at(game, *cursor + 4u) == wanted) return cursor;
            ++cursor;
        }
    }
    const s32 remaining = static_cast<s32>(last - cursor) >> 2;
    for (s32 index = 0; index < remaining && index < 3; ++index) {
        if (u16_at(game, *cursor + 4u) == wanted) return cursor;
        ++cursor;
    }
    return last;
}

// clamp_array_and_words(a0, array, count): clamp_array_holder_relocation(a0) runs; with *array zero v0 = 0. Otherwise clamp_array_word_relocation(a0, *array + 4 * i) is called for i = 0 .. count - 1 (the pointer is read again
// after each call). v0 as the last call leaves it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): everything past the first test: every compared case has *array == 0 (v0 = 0, the `bnez` not taken). The loop clamp_array_word_relocation(a0, *array + 4 * i) is read from the asm only (an empty count returns the array pointer; the pointer is reloaded by the `bnel` delay slot only when the loop goes on, so the last iteration's v0 is the call's answer).
GT_FUNCTION(0x08C40EBCu, clamp_array_and_words, Void, (Game &game, Ptr<Object_08AF7460_1> first, Ptr<Object_08C40E54_1> array, u32 count)) {
    GT_FRAME(0x20u);
    clamp_array_holder_relocation(game, first, array);
    u32 base = array->f0;
    if (base == 0u || count == 0u) return;
    for (u32 i = 0;;) {
        clamp_array_word_relocation(game, first, base + 4u * i);
        ++i;
        if (i == count) break;
        base = array->f0;  // the delay slot of the `bnel` reloads it only when the loop goes on
    }
}

GT_FUNCTION(0x08C41144u, clamp_array_and_entries, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C410DC_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF8840u` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C410DC(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            func_08AF8840(game, base + offset, delta);
            offset += 20u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C41514u, clamp_array_and_walk_entries, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C414AC_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AFCE4Cu` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C414AC(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            ++index;
            func_08AFCE4C(game);
            offset += 24u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C416DCu, advance_array_and_walk_entries, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C41674_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AFCE84u` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C41674(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            ++index;
            func_08AFCE84(game);
            offset += 40u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C418A4u, rebase_clamped_record_array, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C4160C_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF9744u` routines are empty (0x08AFCE4C) and hand it back as it came.
    advance_two_step_array_base(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            clamp_two_step_values(game, base + offset, delta);
            offset += 48u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C41A6Cu, relocate_entry_array, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C415A4_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF9818u` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C415A4(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            relocate_members(game, base + offset, delta);
            offset += 48u;
        } while (count != index);
    }
}

GT_FUNCTION(0x08C41D00u, advance_array_and_entries, Void, (Game &game, Ptr<Object_08AF7460_1> delta, Ptr<Object_08C41374_1> slot, u32 count)) {
    // v0 goes through every call: some `0x08AF98E0u` routines are empty (0x08AFCE4C) and hand it back as it came.
    func_08C41374(game, delta, slot);
    const u32 first = slot->f0;
    if (first != 0u && count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 base = index == 0u ? first : u32(slot->f0);
            ++index;
            func_08AF98E0(game, base + offset, delta);
            offset += 72u;
        } while (count != index);
    }
}

// Binary search over the pointer table from `first` to `end` (4 bytes an entry, the halfword at +4 of each entry is the key): returns
// the first entry whose key is not below the wanted word (signed compare). `spare` is stored at byte 0 of the frame.
GT_FUNCTION(0x08C422ACu, find_lower_bound_by_halfword_2, Word, (Game &game, Ptr<Object_08C422AC> first, Ptr<u32> end, Ptr<u32> wanted, u32 spare)) {
    const u32 length = end - first;
    GT_FRAME(0x10u);
    GT_LOCAL(u8, stored_byte, 0u);
    u32 count = static_cast<u32>(static_cast<s32>((length)) >> 2u);
    Ptr<Object_08C422AC> low = first;
    stored_byte = spare;
    if (static_cast<s32>(count) > 0) {
        const s32 key = static_cast<s32>(*wanted);
        u32 half = static_cast<u32>(static_cast<s32>(count) >> 1u);
        do {
            const u32 probe = low + (half << 2);
            const Ptr<Object_08C422AC_entry> entry = word(game, probe);
            count -= half;
            const bool below = static_cast<s32>(entry->key) < key;
            count -= 1u;
            if (below) low = probe + 4u;
            else count = half;
            half = static_cast<u32>(static_cast<s32>(count) >> 1u);
        } while (static_cast<s32>(count) > 0);
    }
    return low;
}

} // namespace gt::game
