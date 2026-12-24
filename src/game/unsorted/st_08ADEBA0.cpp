// Structured rewrites of functions from 08ADEBA0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADEBA0 {

using namespace gt::game::structured;

namespace {

// Stack size of the entry list that 0x08ADE2B4 / 0x08ADE328 fill: one pointer per entry, rounded up to 16 bytes.
static u32 entry_list_bytes_r403(Runtime &rt) {
    return (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
}

// Unlinks the node from its intrusive list (object+0, +4); a node that is its own neighbour (not linked) is left alone.
static void unlink_node_r403(Runtime &rt, u32 node) {
    const u32 prev = word(rt, node);
    if (prev == node) return;
    const u32 next = word(rt, node + 4u);
    put(rt, prev + 4u, next);
    put(rt, word(rt, node + 4u), prev);
    put(rt, node + 4u, node);
    put(rt, node, node);
}

// The first node of the list whose +8 word is negative (the list head at list+0 is skipped), or 0.
static u32 live_node_r403(Runtime &rt, u32 head) {
    u32 node = head;
    if (signed_of(word(rt, node + 8u)) < 0) return node;
    for (node = word(rt, node + 4u); node != 0u; node = word(rt, node + 4u)) {
        if (signed_of(word(rt, node + 8u)) < 0) return node;
    }
    return 0u;
}

} // namespace

// Lists entries through 0x08ADE2B4 (mode 1) into a stack array and passes it to 0x08ADF794 with a0 and the float in f12.
void func_08ADFB98(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AEB808u);
    const u32 list_bytes = entry_list_bytes_r403(rt);
    GuestVarFrame list(ctx, list_bytes);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {entries, 1u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADF794u, {entries, count, value}, {amount});
}

// Sets the level of every entry matching a0: a1 is clamped to +-0x80, converted by 0x08ADFC5C and applied over f12.
void func_08AE10E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    s32 level = signed_of(argument(ctx, 1));
    const float duration = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u);
    const u32 list_bytes = entry_list_bytes_r403(rt);
    GuestVarFrame list(ctx, list_bytes);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE328u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    if (level < -0x80) level = -0x80;
    else if (level > 0x80) level = 0x80;
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(level)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {duration});
}

// Builds a 3-word block {kind, a1, 0} (kind 9 when a2 is zero, else 6) at the bottom of the frame: a nonzero a3 sends it to
// 0x08AE4568(object, block, a1, a3), otherwise to 0x08AE85E8(signed half at object+0x1A, block, a1).
void func_08AE4634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 kind = argument(ctx, 2) == 0u ? 9u : 6u;
    const u32 direct = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 block = frame.at(0u);
    put(rt, block, kind);
    put(rt, block + 4u, value);
    put(rt, block + 8u, 0u);
    if (direct != 0u) {
        call(rt, ctx, 0x08AE4568u, {object, block, value, direct});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), block, value, direct});
    }
}

} // namespace st_08ADEBA0
} // namespace gt::game

GT_DECOMP(0x08ADFB98u, gt::game::st_08ADEBA0::func_08ADFB98, gt::ReturnKind::Word);
GT_DECOMP(0x08AE10E8u, gt::game::st_08ADEBA0::func_08AE10E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4634u, gt::game::st_08ADEBA0::func_08AE4634, gt::ReturnKind::Word);
