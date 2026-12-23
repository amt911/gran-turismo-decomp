// Structured rewrites of functions from 089BA6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089BA6B0 {

using namespace gt::game::structured;

// Links `node` (a1) into the list headed by object+0x44 (a0): node->next = old head, old head->prev = node when non-null,
// head = node. v0 = the old head.
void func_089BA6B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 head = word(rt, object + 0x44u);
    put(rt, node + 0x18u, head);
    if (head != 0u) put(rt, head + 0x14u, node);
    put(rt, object + 0x44u, node);
    give(ctx, head);
}

// Tail call 0x089BA75C(1, 0xFFFF).
void func_089BA91C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089BA75Cu, {0x1u, 0xFFFFu});
}

// Whether object (a0) +0x58 differs from the word at 0x08CF6FDC.
void func_089BAF28(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stored = word(rt, 0x08CF6FDCu);
    const u32 field = word(rt, object + 0x58u);
    give(ctx, (field ^ stored) != 0u ? 1u : 0u);
}

// Maintains a map (a2) of nodes keyed by the text the model at self+0x3C names (a0 self, a1 context, a2 map, a3 list):
// with the list empty it inserts or replaces the model's entry; otherwise it compares the head's text against the literal
// and, when equal, calls the model's virtual +0x100 and appends a new node to the list.
void func_089BC7E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 map = argument(ctx, 2);
    const u32 list = argument(ctx, 3);
    GuestFrame frame(ctx, 0x70u);
    call(rt, ctx, 0x08A7F3D0u, {self, context, map, list});
    const u32 first = word(rt, list);
    if (first == list) {
        u32 model = word(rt, self + 0x3Cu);
        give(ctx, model);
        if (model == 0u) return;
        give(ctx, word(rt, model + 4u));
        if (word(rt, model + 4u) == 0u) return;
        const u32 key = frame.at(0x20u);
        call(rt, ctx, 0x08A6972Cu, {key, 0x08CF6F10u});
        const u32 found = call(rt, ctx, 0x08BFE7D0u, {map, key});
        u32 entry = found;
        bool insert = found == map + 4u;
        if (!insert) insert = word(rt, key) < word(rt, found + 0x10u);
        if (insert) {
            const u32 blank = frame.at(0x0Cu);
            const u32 copy = frame.at(0x2Cu);
            const u32 pair_value = frame.at(0x30u);
            call(rt, ctx, 0x08A5D438u, {blank});
            call(rt, ctx, 0x08A6972Cu, {copy, key});
            call(rt, ctx, 0x08A5D424u, {pair_value, blank});
            entry = call(rt, ctx, 0x08BFEBACu, {map, found, copy});
            call(rt, ctx, guest::holder_destroy, {pair_value});
            call(rt, ctx, 0x08A69D68u, {copy});
            call(rt, ctx, guest::holder_destroy, {blank});
        }
        const u32 value_slot = entry + 0x14u;
        model = word(rt, self + 0x3Cu);
        u32 valid = 0u;
        if (model != 0u && word(rt, model + 4u) != 0u) valid = model;
        put(rt, frame.at(0x14u), valid);
        call(rt, ctx, 0x08A7C0E0u, {frame.at(0x18u), frame.at(0x14u)});
        call(rt, ctx, 0x08A7B544u, {frame.at(0x1Cu), key, frame.at(0x18u)});
        if (value_slot != frame.at(0x1Cu)) call(rt, ctx, guest::holder_reset, {value_slot, word(rt, frame.at(0x1Cu))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x1Cu)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0x18u)});
        call(rt, ctx, 0x08A69D68u, {key});
        return;
    }

    // The first string of the list against the literal.
    const u32 literal = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {literal, 0x08CA5D44u, frame.at(3u)});
    const u32 ours = word(rt, literal);
    const u32 theirs = word(rt, first + 8u);
    const u32 their_length = word(rt, theirs - 0xCu);
    put(rt, frame.at(0x24u), their_length);
    const u32 our_length = word(rt, ours - 0xCu);
    put(rt, frame.at(0x28u), our_length);
    const u32 shortest = our_length < their_length ? frame.at(0x28u) : frame.at(0x24u);
    s32 order = static_cast<s32>(their_length - our_length);
    const u32 compared = call(rt, ctx, guest::memcmp, {theirs, ours, word(rt, shortest)});
    if (compared != 0u) order = static_cast<s32>(compared);
    const u32 string_block = ours - 0xCu;
    if (string_block != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {ours - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {string_block, frame.at(2u)});
    if (order != 0) return;

    u32 model = word(rt, self + 0x3Cu);
    give(ctx, model);
    if (model == 0u) return;
    give(ctx, word(rt, model + 4u));
    if (word(rt, model + 4u) == 0u) return;
    const u32 head = word(rt, list);
    call(rt, ctx, 0x08B5C094u, {head});
    const u32 head_string = word(rt, head + 8u);
    const u32 head_block = head_string - 0xCu;
    if (head_block != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {head_string - 4u, 0xFFFFFFFFu})) <= 0)
        call(rt, ctx, 0x08B8542Cu, {head_block, frame.at(1u)});
    call(rt, ctx, 0x08A5BC54u, {head, 0x0Cu, 4u});

    model = word(rt, self + 0x3Cu);
    u32 target = 0u;
    if (model != 0u && word(rt, model + 4u) != 0u) target = model;
    const u32 table = word(rt, target);
    const u32 method = word(rt, table + 0x100u);
    call_pointer(rt, ctx, method, {target, context, map, list});

    const u32 added = frame.at(0x10u);
    call(rt, ctx, 0x08B85EB8u, {added, 0x08CA5D44u, frame.at(4u)});
    const u32 position = word(rt, list);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x0Cu, 4u});
    if (node + 8u != 0u) call(rt, ctx, 0x08B88F44u, {node + 8u, added});
    call(rt, ctx, 0x08B5C078u, {node, position});
    const u32 added_string = word(rt, added);
    const u32 added_block = added_string - 0xCu;
    if (added_block == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {added_string - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {added_block, frame.at(0u)});
}

// Tail call 0x089BE4BC(word at 0x08CF4CE4), with v0 = 0x08CF0000.
void func_089BE7E4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089BE4BCu, {word(rt, 0x08CF4CE4u)});
}

// Stores value (a1) at object+0x2A8 and tail-calls 0x08B7BB6C(object+0x268, a2).
void func_089BE874(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 next = argument(ctx, 2);
    put(rt, object + 0x2A8u, value);
    tail_call(ctx, 0x08B7BB6Cu, {object + 0x268u, next});
}

// Tail call 0x089BE978(1, 0xFFFF).
void func_089BEA08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089BE978u, {0x1u, 0xFFFFu});
}

// a0 = output string, a1 = source object, a2 = count, a3 = pointer to the held object: with a positive count the held
// object's virtual +0x3C is stored as a flag byte at +0x260 of the object 0x089BEE4C looks up (asserted non-null); with
// a count of at most 0 that flag goes into the output through 0x08A85B1C. v0 = the last release.
void func_089C0538(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = static_cast<s32>(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5E6Cu});
        const u32 result = call_pointer(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        const u32 flag = result != 0u ? 1u : 0u;
        call(rt, ctx, 0x089BEE4Cu, {frame.at(8u), source});
        const u32 looked_up = word(rt, frame.at(8u));
        if (looked_up == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
        put8(rt, looked_up + 0x260u, flag);
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        return;
    }
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0u), source});
    const u32 looked_up = word(rt, frame.at(0u));
    if (looked_up == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EB4u});
    const u32 flag = u8_at(rt, looked_up + 0x260u);
    const u32 text = frame.at(4u);
    call(rt, ctx, guest::new_integer_object, {text, flag != 0u ? 1u : 0u});
    const u32 text_word = word(rt, text);
    if (out != text) call(rt, ctx, guest::holder_reset, {out, text_word});
    call(rt, ctx, guest::holder_destroy, {text});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Tail call 0x089C09AC(word at 0x08CF4D74), with v0 = 0x08CF0000.
void func_089C0D9C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089C09ACu, {word(rt, 0x08CF4D74u)});
}

} // namespace st_089BA6B0
} // namespace gt::game

GT_DECOMP(0x089BA6B0u, gt::game::st_089BA6B0::func_089BA6B0, gt::ReturnKind::Word);
GT_DECOMP(0x089BA91Cu, gt::game::st_089BA6B0::func_089BA91C, gt::ReturnKind::Word);
GT_DECOMP(0x089BAF28u, gt::game::st_089BA6B0::func_089BAF28, gt::ReturnKind::Word);
GT_DECOMP(0x089BC7E4u, gt::game::st_089BA6B0::func_089BC7E4, gt::ReturnKind::Word);
GT_DECOMP(0x089BE7E4u, gt::game::st_089BA6B0::func_089BE7E4, gt::ReturnKind::Word);
GT_DECOMP(0x089BE874u, gt::game::st_089BA6B0::func_089BE874, gt::ReturnKind::Word);
GT_DECOMP(0x089BEA08u, gt::game::st_089BA6B0::func_089BEA08, gt::ReturnKind::Word);
GT_DECOMP(0x089C0538u, gt::game::st_089BA6B0::func_089C0538, gt::ReturnKind::Word);
GT_DECOMP(0x089C0D9Cu, gt::game::st_089BA6B0::func_089C0D9C, gt::ReturnKind::Word);
