// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0, table = a1, index = index (8-byte entries), argument_value = a3: copies entry words +0xC and +0x10 to self+0x28
// and self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
GT_FUNCTION(0x08AD8334u, Class_08CD6FC8_load_table_entry, Word, (Game &game, Ptr<Object_08AD7CC0> self, Ptr<Object_08AD5CE8_1> table, u32 index, u32 argument_value)) {
    {
        GT_FRAME(0x20u);
        self->f28 = table->entries[index].f0;
        self->f24 = table->entries[index].f4;
        // Only the first call has the table, the entry and a3 set; the second takes what the first one left.
        reset_cd6fc8_subobject(game, address_of(self->records[0u]));
        reset_cd6fc8_subobject(game, address_of(self->records[1u]));
    }
    return initialize_fields(game, pointer_cast<Object_08AD8308>(self), argument_value);
}

// Looks up the entry 0x08AD9E74 gives for (index, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C),
// stores a1, a2, t0 and a3 clamped to [0, the entry's word +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
GT_FUNCTION(0x08ADAFACu, set_threshold_callback, Word, (Game &game, u32 index, u32 key, u32 second, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADB03C> entry = get_active_entry(game, index, text_08C90D1C);
    if (entry == 0u) return entry;
    const s32 limit = signed_of(entry->size);
    const s32 clamped = limit < static_cast<s32>(third) ? limit : static_cast<s32>(third);
    const u32 count = clamped > 0 ? static_cast<u32>(clamped) : 0u;
    call_enter_hook(game);
    entry->key = key;
    entry->context = second;
    entry->f4C = fourth;
    entry->count = count;
    call_leave_hook(game);
    return run_callback_when_reached(game, entry);
}

// Registers the record block of `self` (16-byte aligned, accepted by 0x08ADB314): takes the block at 0x08D40648 when its word
// +8 is not negative, fills it with the records 0x08ADB33C returns, links it at the head of 0x08D40634. v0 = block[8], or -1.
GT_FUNCTION(0x08ADB508u, register_sgxd_bank, Word, (Game &game, Ptr<Object_08ADB33C> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08ADB33C_2, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    constexpr u32 kFile = text_08C90D44;
    constexpr u32 kList = &g_listed_record_list;
    constexpr u32 kLogFile = text_08C90DB0;
    constexpr u32 kLogAccept = text_08C90D94;
    constexpr u32 kLogBlock = text_08C90D7C;
    // The list at kList is circular through +0 and +4.
    const auto unlink = [&](Ptr<Object_08ADD2C4_1> node) {
        const Ptr<Object_08ADD2C4_1> next = node->next;
        if (next == node) return;
        next->prev = node->prev;
        const Ptr<Object_08ADD2C4_1> previous = node->prev;
        node->prev = node;
        previous->next = next;
        node->next = node;
    };
    if ((self & 0xFu) != 0u) {
        if ((g_log_flags->flags & 1u) != 0u)
            log_formatted_message(game, g_logger->log_handle, kFile, 0x12Eu, kLogFile, self);
        return 0xFFFFFFFFu;
    }
    if (check_sgxd_tag(game, address_of(self->sgxd_tag)) == 0u) {
        if ((g_log_flags->flags & 1u) != 0u)
            log_formatted_message(game, g_logger->log_handle, kFile, 0x136u, kLogAccept, self);
        return 0xFFFFFFFFu;
    }
    call_enter_hook(game);
    const Ptr<Object_08ADD2C4_1> head = g_sgxd_bank_list_head;
    const Ptr<Object_08ADD2C4_1> block = signed_of(head->f8) >= 0 ? head : nullptr;
    if (block != 0u) unlink(block);
    call_leave_hook(game);
    if (block == 0u) {
        if ((g_log_flags->flags & 2u) != 0u)
            log_formatted_message(game, g_log_target, kFile, 0x147u, kLogBlock);
        return 0xFFFFFFFFu;
    }
    block->fC = 1u;
    block->f10 = 0u;
    block->bank = self;
    const u32 base = self->base_address;
    block->name = base != 0u ? self + base : 0u;
    const auto lookup = [&](u32 tag, Ptr<Object_08ADB33C_2> out) { return lookup_sized_entry_by_key(game, self, tag, out); };
    // The record at record_offset and a copy of its word +4 at value_offset.
    const auto lookup_pair = [&](u32 record_offset, u32 value_offset, u32 tag) {
        const Ptr<Object_08ADB508_record> record = lookup(tag, 0u);
        put(game, block + record_offset, record);
        put(game, block + value_offset, record != 0u ? u32(record->f4) : 0u);
    };
    lookup_pair(0x1Cu, 0x20u, 0x444E4752u);  // "RNGD"
    block->wave = lookup(0x45564157u, 0u);  // "WAVE": its +4 copy is made after the next two lookups
    block->f2C = lookup(0x52555357u, 0u);  // "WSUR"
    const u32 marker = lookup(0x4B524D57u, 0u);       // "WMRK"
    const Ptr<Object_08ADB508_wave> wave = block->wave;
    block->marker = marker;
    block->f30 = wave != 0u ? u32(wave->f4) : 0u;
    lookup_pair(0x34u, 0x38u, 0x44514553u);  // "SEQD"
    const Ptr<Object_08ADB508_found_name> found_name = lookup(0x454D414Eu, &local_0);  // "NAME", size written to the stack
    block->found_name = found_name;
    const u32 field = found_name != 0u ? u32(found_name->f4) : 0u;
    const Ptr<Object_08ADB508_found_name> name = block->found_name;
    block->f40 = field;
    block->name_flag = name != 0u ? (name->name_flag & 1u) : 0u;
    block->name_table = name != 0u && (name->name_flag & 2u) != 0u ? name + field * 8u + 8u : 0u;
    block->f4C = name + local_0.offset;
    // The "ADSR" lookup still has the name record in a3.
    const Ptr<Object_08ADB508_adsr> adsr = lookup_sized_entry_by_key(game, self, 0x52534441u, 0u);
    block->adsr = adsr;
    block->f54 = adsr != 0u ? u32(adsr->f4) : 0u;
    lookup_pair(0x58u, 0x5Cu, 0x53535542u);  // "BUSS"
    lookup_pair(0x60u, 0x64u, 0x50535542u);  // "BUSP"
    lookup_pair(0x68u, 0x6Cu, 0x464E4F43u);  // "CONF"
    lookup_pair(0x70u, 0x74u, 0x454E5554u);  // "TUNE"
    for (u32 offset = 0x78u; offset <= 0x88u; offset += 4u) put(game, block + offset, 0u);
    gt_libc_memset(game, address_of(block->f8C), 0u, 0x10Cu);
    block->f198 = 0u;
    for (u32 i = 0u; i < 4u; ++i) block->f19C[i] = u16_at(game, block + 8u);
    block->f12 = 0xFFFFu;
    block->f1A4 = 0u;
    call_enter_hook(game);
    unlink(block);
    const Ptr<Object_08ADD2C4_1> first = word(game, kList);
    block->prev = kList;
    first->prev = block;
    const Ptr<Object_08ADD2C4_1> link = block->prev;
    block->next = first;
    link->next = block;
    process_pending_matches(game, block);
    call_leave_hook(game);
    const Ptr<u8> found = get_sgxd_data_pointer(game, address_of(self->sgxd_tag));
    if (found != 0u) mark_sgxd_record_active(game, block->f8, found);
    if (block->answer != 0u) update_all_chain_entries(game, 1u);
    return block->f8;
}

} // namespace gt::game
