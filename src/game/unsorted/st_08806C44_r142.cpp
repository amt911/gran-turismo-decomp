// Structured rewrites of functions from 08806C44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08806C44_r142 {

using namespace gt::game::structured;

namespace {

// The one-time set-up of a static holder: when the guard byte is clear and the guard is acquired, the holder gets its
// vtable and the guard is released. v0 is left as the original leaves it; `refused` is v0 when the guard is not acquired.
static void init_static_holder_142(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 holder, u32 vtable, u32 refused) {
    if (s8_at(rt, guard) != 0) {
        give(ctx, 0x08D70000u);
    } else if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, holder, vtable);
        give(ctx, vtable);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, refused);
    }
}
// The digit's record (four floats, 16 bytes each) in the table whose pointer is at `table`; the float at +8 of the table, less one,
// is the digit of the record at +0x300.
static u32 digit_record_142(Runtime &rt, u32 table, s32 digit) {
    const u32 base = word(rt, table);
    const u32 first = static_cast<u32>(gt::trunc_word(float_at(rt, base + 8u))) - 1u;
    return base + 0x300u + (static_cast<u32>(digit) - first) * 16u;
}
// Hands the record's four floats to 0x089DB078 for one slot of the object; v0 holds the record's address when it starts.
static void draw_record_142(Runtime &rt, AllegrexContext &ctx, u32 target, u32 slot, u32 record) {
    give(ctx, record);
    call(rt, ctx, 0x089DB078u, {target, slot},
         {float_at(rt, record), float_at(rt, record + 4u), float_at(rt, record + 8u), float_at(rt, record + 0xCu)});
}

} // namespace

// Creates the 0x210-byte object for `self` and makes it the current one (+0xE8, with its holder at +0xEC), dropping the
// old one, then passes the current one and `value` to 0x0880B5E8.
void func_0880D478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x20u);
        // 0x0880BF70 leads to a callee that keeps its callers' s-registers: they hold here what the original keeps in them.
        VisibleRegisters visible(ctx);
        visible.set(2u, self);
        visible.set(3u, value);
        call(rt, ctx, 0x0896B0E4u, {self, value});
        const u32 source = call(rt, ctx, 0x089BD4DCu, {self});
        visible.set(0u, source);
        const u32 block = call(rt, ctx, 0x08B62344u, {0x210u});
        visible.set(1u, block);
        call(rt, ctx, 0x0880BF70u, {block, source});
        const u32 current = word(rt, self + 0xE8u);
        visible.set(0u, self + 0xE8u);
        if (block != current) {
            const u32 holder = word(rt, self + 0xECu);
            if (holder != 0u) {
                call_virtual(rt, ctx, holder, 0u, {holder, current});
                put(rt, self + 0xECu, 0u);
                put(rt, self + 0xE8u, 0u);
            }
            put(rt, self + 0xE8u, block);
            visible.set(1u, 0x08D750F8u);
            init_static_holder_142(rt, ctx, 0x08D750F8u, 0x08D75100u, 0x08CBCD90u, 0x08D70000u);
            put(rt, self + 0xECu, 0x08D75100u);
        }
    }
    tail_call(ctx, 0x0880B5E8u, {word(rt, self + 0xE8u), value});
}

} // namespace st_08806C44_r142
} // namespace gt::game

GT_DECOMP(0x0880D478u, gt::game::st_08806C44_r142::func_0880D478, gt::ReturnKind::Word);
