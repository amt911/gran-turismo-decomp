// Structured rewrites of functions from 08AD8754 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Repeatedly calls 0x08AD85F0(current, needle, 0x08C9089C, 0x08C908A0) while the byte at the result is non-zero and the byte
// at `needle` is zero; answers the last result, with the last byte tested in v1.
GT_FUNCTION(0x08AD8754u, read_next_nonempty_token, Word, (Game &game, Ptr<s8> current, Ptr<u8> needle)) {
    GT_FRAME(0x10u);
    for (;;) {
        current = copy_next_token(game, current, needle, text_08C9089C, text_08C908A0);
        u32 byte = static_cast<u32>(*current);
        if (byte == 0u) break;
        byte = static_cast<u32>(s8(*needle));
        if (byte != 0u) break;
    }
    return current;
}

// `record` is a pointer at +0 and a counter at +4: when the pointer and `out` are set, stores pointer + counter through `out`
// and clears `amount` bytes there (0x08B36018); then adds `amount` to the counter (v0 = counter).
GT_FUNCTION(0x08AD8F88u, allocate_zeroed_bytes, Word, (Game &game, Ptr<Object_08AD8F88> record, Ptr<Object_08AD8F88_1> out, u32 amount)) {
    GT_FRAME(0x10u);
    const u32 base = record->f0;
    if (base != 0u && out != 0u) {
        const Ptr<u8> value = base + record->f4;
        out->string_buffer = value;
        gt_libc_memset(game, value, 0u, amount);
    }
    const u32 counter = record->f4 + amount;
    record->f4 = counter;
    return counter;
}

// Looks up the holder for 0x08C90C74 with 0x08AD9E74; clamps `amount` (argument 1) to 0..0x08ADAA90(object) and, when
// positive, advances the holder's +0x38 cursor (wrapped by +0x2C) and +0x40 total between 0x08AEB808 and 0x08AEB82C.
GT_FUNCTION(0x08ADA778u, commit_written_bytes, Void, (Game &game, u32 object, s32 amount)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADA778_1> holder = get_active_entry(game, object, text_08C90C74);
    if (holder == 0u) return;
    const s32 limit = signed_of(get_free_size(game, object));
    bool not_negative;
    if (amount < limit) {
        not_negative = amount >= 0;
    } else {
        not_negative = signed_of(get_free_size(game, object)) >= 0;
    }
    if (!not_negative) {
        amount = 0;
    } else if (amount >= signed_of(get_free_size(game, object))) {
        amount = signed_of(get_free_size(game, object));
    }
    if (amount <= 0) return;
    call_enter_hook(game);
    u32 cursor = holder->f38;
    const u32 period = holder->period;
    cursor += static_cast<u32>(amount);
    if (signed_of(cursor) >= signed_of(period)) {
        do {
            cursor -= period;
        } while (signed_of(cursor) >= signed_of(period));
    }
    const u32 total = holder->total + static_cast<u32>(amount);
    holder->f38 = cursor;
    holder->total = total;
    call_leave_hook(game);
}

// Rebuilds the list header at 0x08D40628 for `object`: clears 0x4C bytes, runs 0x08AD8960(object, 0x08C90D6C, header + 8,
// 0x40), allocates count * 0x1A8 with 0x08AD84B4 and, when non-null, links both cells and calls 0x08AD8C18; v0 = 1 on link.
GT_FUNCTION(0x08ADB3E8u, initialize_node_pool, Word, (Game &game, Ptr<s8> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADB3E8_header> header = pointer_cast<Object_08ADB3E8_header>(&g_pending_match_table);
    gt_libc_memset(game, pointer_cast<u8>(header), 0u, 0x4Cu);
    get_string_or_default_3(game, object, text_08C90D6C, address_of(header->string_buffer), 0x40u);
    const u32 block = allocate_aligned_block_2(game, header->string_buffer.count * 0x1A8u, 1u);
    header->f4 = block;
    u32 linked = 0u;
    if (block != 0u) {
        const Ptr<Object_08AD8C18> first = address_of(header->f1C);
        const Ptr<Object_08ADB3E8_second> second = address_of(header->fC);
        const u32 count = header->string_buffer.count;
        second->f8 = 0xFFFFFFFFu;
        second->fC = 0u;
        first->tail = first;
        first->f8 = 0xFFFFFFFFu;
        first->fC = 0u;
        second->f4 = second;
        header->f1C.f0 = first;
        header->fC.f0 = second;
        append_nodes_to_list(game, first, block, count, 0x1A8u);
        header->f0 = 1u;
        linked = 1u;
    }
    return linked;
}

} // namespace gt::game
