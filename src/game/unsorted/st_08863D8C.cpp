// Structured rewrites of functions from 08863D8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08863D8C {

using namespace gt::game::structured;

namespace {

// The counted pair at `slot` (data) / `slot + 4` (count): data stored, the new count retained, the replaced one released, count stored.
static void counted_assign_511(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    retain_block(rt, ctx, counted);
    release_block(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}

// Copies one 0x10-byte element (two counted pairs) and retains both counts.
static void counted_pair_copy_511(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    put(rt, destination, word(rt, source));
    put(rt, destination + 4u, word(rt, source + 4u));
    retain_block(rt, ctx, word(rt, source + 4u));
    put(rt, destination + 8u, word(rt, source + 8u));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    retain_block(rt, ctx, word(rt, source + 0xCu));
}

} // namespace

// (self, a, b, c, d): stores the four words at self+4..+0x10 and resets the flags; v0 = 1.
void func_08865F04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self + 4u, argument(ctx, 1));
    put(rt, self + 8u, argument(ctx, 2));
    put(rt, self + 0xCu, argument(ctx, 3));
    put(rt, self + 0x10u, argument(ctx, 4));
    put8(rt, self + 0x19u, 1u);
    put8(rt, self + 0x24u, 0u);
    put8(rt, self + 0x18u, 1u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 1u);
}

// (out, size, record, source, n, outputs): clears `out`, then under the lock 0x08CE2DCC resolves it in `record`, takes
// the source's value and refines it twice through the outputs (the first n are 48 bytes apart) or a local holder.
void func_088661B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 4));
    u32 outputs = argument(ctx, 5);
    constexpr u32 kLock = 0x08CE2DCCu;
    GuestFrame frame(ctx, 0x50u);
    (void)call(rt, ctx, 0x08B36018u, {out, 0u, size});
    (void)call(rt, ctx, guest::heap_lock, {kLock});
    const u32 lock = call(rt, ctx, 0x088666E8u, {kLock});
    const u32 resolved = call(rt, ctx, 0x08866830u, {record, out, lock});
    u32 value = call(rt, ctx, 0x088A6AB4u, {source, resolved});
    (void)call(rt, ctx, 0x08897B8Cu, {frame.at(0u)});
    (void)call(rt, ctx, 0x08897574u, {frame.at(0u), 0xFFFFFFFFu});
    for (s32 i = 0; i < 2; ++i, outputs += 0x30u) {
        value = call(rt, ctx, 0x088975D0u, {i < count ? outputs : frame.at(0u), value});
    }
    (void)call(rt, ctx, guest::heap_unlock, {kLock});
    give(ctx, call(rt, ctx, 0x088978B4u, {frame.at(0u)}));
}

// (a, b, record, source, outs): under the lock 0x08CE2DCC resolves `a` in `record`; with the flag +8 the source's
// value is refined by both outputs (48 bytes apart) when +9 is set; with only +9 a fresh local is resolved into both.
void func_08866510(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0);
    const u32 record = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    u32 outputs = argument(ctx, 4);
    constexpr u32 kLock = 0x08CE2DCCu;
    GuestFrame frame(ctx, 0x30u);
    (void)call(rt, ctx, guest::heap_lock, {kLock});
    const u32 lock = call(rt, ctx, 0x088666E8u, {kLock});
    const u32 resolved = call(rt, ctx, 0x088666F0u, {record, a, lock});
    if (s8_at(rt, record + 8u) != 0) {
        u32 value = call(rt, ctx, 0x088A7308u, {source, resolved});
        if (s8_at(rt, record + 9u) != 0) {
            const u64 id = call_wide(rt, ctx, 0x088A5EE0u, {source});
            for (u32 i = 0u; i < 2u; ++i) {
                value = call(rt, ctx, 0x08897F60u, {outputs + i * 0x30u, value, static_cast<u32>(id), static_cast<u32>(id >> 32)});
            }
        }
    } else if (s8_at(rt, record + 9u) != 0) {
        (void)call(rt, ctx, 0x088A79ACu, {frame.at(0u), 0u});
        const u32 value = call(rt, ctx, 0x088A7308u, {frame.at(0u), resolved});
        for (u32 i = 0u; i < 2u; ++i) {
            (void)call(rt, ctx, 0x088972BCu, {outputs + i * 0x30u, value});
        }
        (void)call(rt, ctx, 0x088A7548u, {frame.at(0u)});
    }
    give(ctx, call(rt, ctx, guest::heap_unlock, {kLock}));
}

// Writes five floats of the table at 0x08CE2DF4 through the pointers a1..t1 (v0 = the first float, f0 = the fourth).
void func_08866980(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, word(rt, 0x08CE2DF4u));
    const float first = float_at(rt, 0x08CE2DF4u);
    put_float(rt, argument(ctx, 1), first);
    const float second = float_at(rt, 0x08CE2DF8u);
    put_float(rt, argument(ctx, 2), second);
    const float third = float_at(rt, 0x08CE2DFCu);
    put_float(rt, argument(ctx, 3), third);
    const float fourth = float_at(rt, 0x08CE2E00u);
    put_float(rt, argument(ctx, 4), fourth);
    put_float(rt, argument(ctx, 5), float_at(rt, 0x08CE2E04u));
    give_float(ctx, fourth);
}

// Sets the word +0x18 of the object pointed to by 0x08CFFAAC to 1 (v0 = 1).
void func_08866FA8(Runtime &rt, AllegrexContext &ctx) {
    put(rt, word(rt, 0x08CFFAACu) + 0x18u, 1u);
    give(ctx, 1u);
}

// v0 = 0x08867150(word at *a0, a1, a2, a3, t0).
void func_0886724C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give(ctx, call(rt, ctx, 0x08867150u, {word(rt, argument(ctx, 0)), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4)}));
}

} // namespace st_08863D8C
} // namespace gt::game

GT_DECOMP(0x08865F04u, gt::game::st_08863D8C::func_08865F04, gt::ReturnKind::Void);
GT_DECOMP(0x088661B8u, gt::game::st_08863D8C::func_088661B8, gt::ReturnKind::Void);
GT_DECOMP(0x08866510u, gt::game::st_08863D8C::func_08866510, gt::ReturnKind::Void);
GT_DECOMP(0x08866980u, gt::game::st_08863D8C::func_08866980, gt::ReturnKind::Void);
GT_DECOMP(0x08866FA8u, gt::game::st_08863D8C::func_08866FA8, gt::ReturnKind::Void);
GT_DECOMP(0x0886724Cu, gt::game::st_08863D8C::func_0886724C, gt::ReturnKind::Word);
