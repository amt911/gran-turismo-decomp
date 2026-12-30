// Structured rewrites of functions from 08ADDD88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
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
namespace st_08ADDD88 {

using namespace gt::game::structured;

namespace {

// A list node, or 0 when its key at +8 is negative (the end of the list). v0 is left at that test's result.
static u32 live_node_615(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

// Takes `node` out of the ring it links itself into (a node that links to itself is alone).
static void unlink_node_615(Runtime &rt, u32 node) {
    const u32 first = word(rt, node);
    if (first == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, first + 4u, next);
    const u32 previous = word(rt, node + 4u);
    put(rt, node + 4u, node);
    put(rt, previous, first);
    put(rt, node, node);
}

// Links the (already unlinked) `node` in before the sentinel `ring`.
static void link_front_615(Runtime &rt, u32 ring, u32 node) {
    const u32 head = word(rt, ring);
    put(rt, node + 4u, ring);
    put(rt, head + 4u, node);
    const u32 back = word(rt, node + 4u);
    put(rt, node, head);
    put(rt, back, node);
}

} // namespace

} // namespace st_08ADDD88
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADDD88;

// Initialises the pool at 0x08D40674 for `self` (a0): clears it, asks 0x08AD8960 for the block count of the table
// 0x08C9100C, fills 32 size-range slots, allocates a count*0x100 buffer, sets up the two list heads and fills the free
// list. Answers 1, or 0 when the buffer allocation fails.
GT_FUNCTION(0x08ADDE30u, initialize_block_pool_2, Word, (Game &game, Ptr<s8> self)) {
    constexpr u32 kPool = &g_settings_pool;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AD8960_2, local_0, 0u);
    gt_libc_memset(game, kPool, 0u, 0x2BCu);
    get_string_or_default_3(game, self, text_08C9100C, &local_0, 0x20u);
    const u32 count = local_0.count;
    put(game, kPool + 0x30u, 0x1000u);
    put(game, kPool + 0x2Cu, 0x1000u);
    for (u32 slot = 0u; slot < 32u; ++slot) {
        put(game, kPool + slot * 8u + 0x34u, 0x1000u);
        put(game, kPool + slot * 8u + 0x38u, 0x1000u);
        put(game, kPool + slot * 8u + 0x134u, 0u);
        put(game, kPool + slot * 8u + 0x138u, count - 1u);
    }
    put(game, kPool + 0x28u, count);
    const u32 buffer = allocate_aligned_block_2(game, count << 8, 1u);
    put(game, kPool + 0x24u, buffer);
    if (buffer == 0u) {
        return 0u;
    }
    const Ptr<Object_08ADDE30_head_a> head_a = kPool + 4u;
    const Ptr<Object_08AD8C18> head_b = kPool + 0x14u;
    head_a->f0 = head_a;
    head_a->f4 = head_a;
    head_a->f8 = 0xFFFFFFFFu;
    head_a->fC = 0u;
    head_b->head = head_b;
    head_b->tail = head_b;
    head_b->f8 = 0xFFFFFFFFu;
    head_b->fC = 0u;
    append_nodes_to_list(game, head_b, buffer, word(game, kPool + 0x28u), 0x100u);
    put(game, kPool, 1u);
    return 1u;
}

// 0x08ADFDE0 (index = table index, a1 = value): 0x08ADDCD4(index, 0x08C91144) names the record; 0x08ADFCEC(record, a1)
// when set. v0 = that answer (0 when the name is not found).
GT_FUNCTION(0x08ADFDE0u, set_flag_on_record, Word, (Game &game, u32 index, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C91144);
    if (found != 0u) {
        return set_node_flag(game, found, value);
    }
    return found;
}

// Looks up the record that 0x08ADDCD4 finds (key 0x08C9121C). When it exists, the record's byte (signed), halfword (signed),
// word, word and byte (unsigned) go to the pointers a1..t1 that are set; returns 1 when found, else 0.
GT_FUNCTION(0x08AE0BACu, get_entry_fields, Void,
            (Game &game, u32 index, Ptr<u32> out_byte, Ptr<u32> out_half, Ptr<Object_08AE0BAC_3> out_word, Ptr<Object_08AE0BAC_4> out_word2, Ptr<u32> out_byte2, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, index, text_08C9121C);
    if (record == 0u) {
        return;
    }
    if (out_byte != 0u) *out_byte = static_cast<u32>(record->kind);
    if (out_half != 0u) *out_half = static_cast<u32>(record->id);
    if (out_word != 0u) out_word->f0 = record->key;
    if (out_word2 != 0u) out_word2->f0 = record->f18;
    if (out_byte2 != 0u) *out_byte2 = record->entry_flags;
}

// 0x08AE0CD8 (a0 = the object, a1 = an argument): calls 0x08ADDCD4(object, 0). A zero result returns 0. Otherwise the word at +0xD0 of
// that result is the next object: a zero one returns 0, a nonzero one calls 0x08AD9A04(0, 0, it, object, argument) and
// returns its v0.
GT_FUNCTION(0x08AE0CD8u, push_entry_queue_item, Void, (Game &game, u32 object, u32 arg)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> record = get_available_entry(game, object, 0u);
    if (record == 0u) return;
    const u32 inner = record->entry_word;
    if (inner == 0u) {
        return;
    }
    push_queue_entry(game, 0u, 0u, inner, object, arg);
}

// 0x08AE1CBC (index = table index, a1 = 16-bit value): 0x08ADDCD4(index, 0x08C913AC) names the record; its half +0xEA = a1.
GT_FUNCTION(0x08AE1CBCu, set_entry_halfword, Word, (Game &game, u32 index, u32 value, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADDF88> found = get_available_entry(game, index, text_08C913AC);
    if (found != 0u) found->entry_kind = value;
    return found;
}

} // namespace gt::game
