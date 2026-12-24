// Structured rewrites of functions from 0889F3A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889F3A8 {

using namespace gt::game::structured;

namespace {

// The original keeps values in s0-s6 while it calls; its callees save them on their frames, and what they leave in guest memory
// can depend on it. hold(n, value) puts `value` in s<n> until the end of the scope.
struct HeldRegisters_r209 {
    AllegrexContext &context;
    u32 before[7];
    explicit HeldRegisters_r209(AllegrexContext &ctx) : context(ctx) {
        for (unsigned n = 0u; n < 7u; ++n) before[n] = context.gpr[16u + n];
    }
    ~HeldRegisters_r209() {
        for (unsigned n = 0u; n < 7u; ++n) context.gpr[16u + n] = before[n];
    }
    void hold(unsigned n, u32 value) { context.gpr[16u + n] = value; }
};

} // namespace

// Looks up the elements of `first` and `second` (0x430 bytes each, through the id table at table + 0x10), calls the
// optional hook at table + 0x24 with them and the float, then ends with the optional hook at table + 0x2C.
void func_088A1444(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 table = argument(ctx, 2);
    const float amount = float_argument(ctx, 0);
    u32 hook, before, other = 0u, second_id, base;
    {
        GuestFrame frame(ctx, 0x20u);
        HeldRegisters_r209 held(ctx);
        held.hold(0u, table);
        held.hold(1u, second);
        held.hold(2u, first);
        const u32 ids = word(rt, table + 0x10u);
        base = word(rt, table + 8u);
        const u32 element = base + static_cast<u32>(s16_at(rt, first * 2u + ids)) * 0x430u;
        second_id = second * 2u + ids;
        if (second != 0xFFFFFFFFu) other = base + static_cast<u32>(s16_at(rt, second_id)) * 0x430u;
        before = word(rt, table + 0x24u);
        if (before != 0u) {
            const u32 user = word(rt, table + 0x28u);
            call_pointer(rt, ctx, before, {first, second, element, other, user, base}, {amount});
        } else {
            give(ctx, 0u);
        }
        hook = word(rt, table + 0x2Cu);
    }
    if (hook == 0u) return;
    const u32 data = word(rt, table + 0x30u);
    if (before != 0u) call(rt, ctx, hook, {first, second, data}, {amount});
    else call(rt, ctx, hook, {first, second, data, other, second_id, base}, {amount});
}

// Picks the record the s16 table (self+0x10) names for `index` (at least 0), gives it `value` (flag chooses the setter) and
// then its element of the table at self+0x4C. Returns the record.
void func_088A1A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), index = argument(ctx, 1), value = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 indices = word(rt, self + 0x10u);
    const u32 records = word(rt, self + 8u);
    const s32 entry = s16_at(rt, indices + index * 2u);
    const u32 number = entry > 0 ? static_cast<u32>(entry) : 0u;
    const u32 record = records + number * 0x430u + 8u;
    HeldRegisters_r209 held(ctx);
    held.hold(0u, number);
    held.hold(1u, record);
    held.hold(2u, self);
    // The callees see these registers, and what they leave on the stack reaches memory.
    give_pair(ctx, number * 0x430u, number * 64u);
    if (flag != 0u) {
        call(rt, ctx, 0x088A5814u, {record, value, value, flag, static_cast<u32>(entry)});
    } else {
        call(rt, ctx, guest::set_changeable_params, {record, value, value, flag, static_cast<u32>(entry)});
    }
    give_pair(ctx, number * 112u, number * 16u);
    call(rt, ctx, 0x088A6068u, {record, word(rt, self + 0x4Cu) + number * 0x690u});
    give(ctx, record);
}

} // namespace st_0889F3A8
} // namespace gt::game

GT_DECOMP(0x088A1444u, gt::game::st_0889F3A8::func_088A1444, gt::ReturnKind::Word);
GT_DECOMP(0x088A1A3Cu, gt::game::st_0889F3A8::func_088A1A3C, gt::ReturnKind::Word);
