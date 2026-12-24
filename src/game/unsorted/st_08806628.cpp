// Structured rewrites of functions from 08806628 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08806628 {

using namespace gt::game::structured;

// For a positive count, adds it to the record (+8, capped at 10000) that the object held at *holder leads to for `key`,
// and stores a new integer object with the total in *out. Arguments: out holder, key, count, holder pointer.
void func_08806628(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const u32 answer = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 found = frame.at(4u);
    call(rt, ctx, 0x08A57854u, {found, key});
    const u32 block = word(rt, found);
    if (block == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DD8u});
    u32 record = word(rt, block + 0x1Cu);
    give(ctx, record);
    if (record == 0u) {
        const u32 inner = word(rt, block + 0x18u);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DBCu});
        record = word(rt, inner + 0xCu);
    }
    call(rt, ctx, guest::holder_destroy, {found});
    s32 total = signed_of(answer + word(rt, record + 8u));
    const bool within_cap = total < 10001;
    give(ctx, within_cap ? 1u : 0u);
    put(rt, record + 8u, static_cast<u32>(total));
    if (!within_cap) {
        total = 10000;
        put(rt, record + 8u, static_cast<u32>(total));
    }
    const u32 number = frame.at(0u);
    call(rt, ctx, guest::new_integer_object, {number, static_cast<u32>(total)});
    const u32 value = word(rt, number);
    if (out != number) call(rt, ctx, guest::holder_reset, {out, value});
    call(rt, ctx, guest::holder_destroy, {number});
}

// Forwards to 0x0880855C with the constant arguments 1 and 0xFFFF.
void func_088085AC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880855Cu, {1u, 0xFFFFu});
}

// Forwards to 0x08808D54 with the object held in the global at 0x08CE28FC.
void func_08808E54(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x08808D54u, {word(rt, 0x08CE28FCu)});
}

// Forwards to 0x08809B30 with the constant arguments 1 and 0xFFFF.
void func_08809B80(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08809B30u, {1u, 0xFFFFu});
}

// Forwards to 0x0880A130 with the object held in the global at 0x08CE2940.
void func_0880A240(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0880A130u, {word(rt, 0x08CE2940u)});
}

// Forwards to 0x0880A5B0 with the constant arguments 1 and 0xFFFF.
void func_0880A600(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880A5B0u, {1u, 0xFFFFu});
}

// Forwards to 0x0880A924 with the object held in the global at 0x08CE295C.
void func_0880AA04(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0880A924u, {word(rt, 0x08CE295Cu)});
}

// Forwards to 0x0880AAB8 with the constant arguments 1 and 0xFFFF.
void func_0880AB08(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880AAB8u, {1u, 0xFFFFu});
}

// Forwards to 0x0880AFAC with the object held in the global at 0x08CE2978.
void func_0880B0EC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CE0000u);
    tail_call(ctx, 0x0880AFACu, {word(rt, 0x08CE2978u)});
}

// Forwards to 0x0880B678 with the constant arguments 1 and 0xFFFF.
void func_0880B714(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880B678u, {1u, 0xFFFFu});
}

// Forwards to 0x0880B678 with the constant arguments 0 and 0xFFFF.
void func_0880B720(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0880B678u, {0u, 0xFFFFu});
}

// Calls 0x088693C4 on the member at object+0x30 with the low byte of `flag`, holding the object's lock (at its start).
void func_0880BBF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {object});
        call(rt, ctx, 0x088693C4u, {object + 0x30u, flag});
    }
    tail_call(ctx, guest::heap_unlock, {object});
}

} // namespace st_08806628
} // namespace gt::game

GT_DECOMP(0x08806628u, gt::game::st_08806628::func_08806628, gt::ReturnKind::Word);
GT_DECOMP(0x088085ACu, gt::game::st_08806628::func_088085AC, gt::ReturnKind::Word);
GT_DECOMP(0x08808E54u, gt::game::st_08806628::func_08808E54, gt::ReturnKind::Word);
GT_DECOMP(0x08809B80u, gt::game::st_08806628::func_08809B80, gt::ReturnKind::Word);
GT_DECOMP(0x0880A240u, gt::game::st_08806628::func_0880A240, gt::ReturnKind::Word);
GT_DECOMP(0x0880A600u, gt::game::st_08806628::func_0880A600, gt::ReturnKind::Word);
GT_DECOMP(0x0880AA04u, gt::game::st_08806628::func_0880AA04, gt::ReturnKind::Word);
GT_DECOMP(0x0880AB08u, gt::game::st_08806628::func_0880AB08, gt::ReturnKind::Word);
GT_DECOMP(0x0880B0ECu, gt::game::st_08806628::func_0880B0EC, gt::ReturnKind::Word);
GT_DECOMP(0x0880B714u, gt::game::st_08806628::func_0880B714, gt::ReturnKind::Word);
GT_DECOMP(0x0880B720u, gt::game::st_08806628::func_0880B720, gt::ReturnKind::Word);
GT_DECOMP(0x0880BBF4u, gt::game::st_08806628::func_0880BBF4, gt::ReturnKind::Word);
