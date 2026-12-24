// Structured rewrites of functions from 0889E01C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889E01C {

using namespace gt::game::structured;

namespace {

// Holds the callee-saved registers the original keeps across its calls: callees spill them, and later stale stack reads carry those
// values into memory. The caller's values come back at the end of the scope.
struct HeldRegisters_zr442 {
    AllegrexContext &context;
    u32 saved[8];
    u32 frame_pointer;
    explicit HeldRegisters_zr442(AllegrexContext &ctx) : context(ctx), saved{}, frame_pointer(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters_zr442() {
        for (unsigned i = 0u; i < 8u; ++i) context.gpr[16u + i] = saved[i];
        context.gpr[30] = frame_pointer;
    }
    void s(unsigned n, u32 value) { context.gpr[16u + n] = value; }
    void fp(u32 value) { context.gpr[30] = value; }
};

} // namespace

// self, second, b (a2), c (a3), flag (t0): checks the virtual +0x20 on self, +0x60/+0x5C on c and +0x30 on b;
// unless the direct path is taken, builds an identity transform and calls 0x0889DEE4(b, ...); ends with 0x0889A968.
void func_0889E01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    HeldRegisters_zr442 held(ctx);
    held.s(0u, c);
    held.s(1u, b);
    held.s(2u, flag);
    held.s(6u, self);
    held.s(7u, second);
    if (call_virtual(rt, ctx, self, 0x20u, {self}) == 0u) return;
    const u32 kind_code = call_virtual(rt, ctx, c, 0x60u, {c});
    held.fp(kind_code);
    const u32 flags = call_virtual(rt, ctx, c, 0x5Cu, {c});
    held.s(4u, flags);
    const u32 mode_word = call_virtual(rt, ctx, b, 0x30u, {b});
    held.s(3u, mode_word);
    if (mode_word != 0u && (flags & 0x800u) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 pass_flag = 1u;
    if (flag != 0u) pass_flag = flags & 1u;
    held.s(5u, pass_flag);
    u32 flag_out = 0u;
    if ((flags & 0x400u) != 0u && flag != 0u) {
        give(ctx, 1u);
        if (kind_code == 1u && call_virtual(rt, ctx, b, 0xFCu, {b}) != 0u) flag_out = 1u;
    } else {
        call_virtual(rt, ctx, c, 0x10u, {c, frame.at(0x18u)});
        bool bright = false;
        if (kind_code == 1u) bright = mode_word != 0u || call_virtual(rt, ctx, b, 0x34u, {b}) == 0u;
        float near_value, mid_value, low_value;
        if (bright) {
            near_value = float_of(0x40200000u);
            mid_value = float_of(0x3D4CCCCDu);
            low_value = 1.0f;
        } else {
            near_value = mid_value = low_value = float_of(0x3E4CCCCDu);
        }
        float floor_value = 0.0f;
        if (flag == 0u) floor_value = float_of(0x3DCCCCCDu);
        put(rt, frame.at(0xCu), word(rt, frame.at(0x18u)));
        put(rt, frame.at(0x14u), word(rt, frame.at(0x20u)));
        put(rt, frame.at(0x10u), word(rt, frame.at(0x1Cu)));
        const float x = low_value < floor_value ? floor_value : low_value;
        const float y = mid_value < floor_value ? floor_value : mid_value;
        if (!(near_value < floor_value)) floor_value = near_value;
        put_float(rt, frame.at(0u), x);
        put_float(rt, frame.at(4u), y);
        put_float(rt, frame.at(8u), floor_value);
        const u32 result = call(rt, ctx, 0x0889DEE4u, {b, frame.at(0xCu), frame.at(0u)});
        pass_flag = (result ^ 1u) & pass_flag;
        held.s(5u, pass_flag);
        give(ctx, flag != 0u ? 1u : result ^ 1u);
        if (flag != 0u && kind_code == 1u && call_virtual(rt, ctx, b, 0xFCu, {b}) != 0u) flag_out = 1u;
    }
    call(rt, ctx, 0x0889A968u, {self + 0x28u, second, c, flag_out, flag, (flags >> 4u) & 1u, pass_flag});
}

// Takes the first free slot of the pool of `self` for `key` and sets up its 1072-byte object from `args`.
// Returns the object (v0), or 0 when no slot is free.
void func_088A26E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    HeldRegisters_zr442 held(ctx);
    held.s(2u, self);
    held.s(3u, args);
    held.s(5u, key);
    const u32 first = word(rt, args);
    if (first != 0u) call(rt, ctx, 0x088A258Cu, {word(rt, self + 0x3Cu), key, first});
    const s32 count = s32_at(rt, self + 0x14u);
    if (count <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 flags = word(rt, self + 0xCu);
    s32 index = 0;
    while (u8_at(rt, flags + static_cast<u32>(index)) != 0u) {
        ++index;
        if (index == count) {
            give(ctx, 0u);
            return;
        }
    }
    const u32 slot = static_cast<u32>(index);
    const u32 pool = word(rt, self + 8u);
    put8(rt, flags + slot, 1u);
    const u32 object = pool + slot * 1072u;
    const u32 indices = word(rt, self + 0x10u);
    put16(rt, indices + key * 2u, slot);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    held.s(0u, slot);
    held.s(1u, object);
    const u32 extra = word(rt, args + 4u);
    const u32 wide_slot = static_cast<u32>(static_cast<s16>(slot));
    if (extra != 0u) {
        give_pair(ctx, indices, indices + key * 2u);
        call(rt, ctx, 0x088A403Cu, {object, extra, slot * 1072u, wide_slot});
    }
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x30u);
    give_pair(ctx, table, method);
    held.s(4u, slot * 16u);
    if (extra != 0u) {
        call(rt, ctx, method, {object, 0u});  // a2 and a3 as the call above left them
    } else {
        call(rt, ctx, method, {object, 0u, slot * 1072u, wide_slot});
    }
    const u32 elements = word(rt, self + 0x4Cu);
    give_pair(ctx, slot * 112u, elements);
    call(rt, ctx, 0x088A6068u, {object + 8u, elements + slot * 1680u});
    if (u8_at(rt, args + 9u) == 0u) {
        const u32 entries = word(rt, self + 0x60u);
        give(ctx, entries);
        call(rt, ctx, 0x088A3710u, {object, entries + slot * 20u});
    }
    const u32 notify = u8_at(rt, self + 0x18u);
    if (notify != 0u) {
        give(ctx, notify);
        call(rt, ctx, 0x088A2364u, {word(rt, self + 0x3Cu), key});
    }
    const u32 next = word(rt, self + 0x1Cu) + 1u;
    put(rt, self + 0x1Cu, next);
    give(ctx, object);
}

// Lazily builds the holder's 0x1CB0-byte data block (kept at owner+0x4C8) unless the owner's byte +0x4CC is set. Argument: the holder.
// Returns that flag byte in v0 when already built, otherwise the last call's v0.
void func_088A61A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, holder);
    const u32 flag = u8_at(rt, owner + 0x4CCu);
    if (flag != 0u) {
        give(ctx, flag);
        return;
    }
    HeldRegisters_zr442 held(ctx);
    held.s(1u, owner);
    held.s(3u, holder);
    const u32 created = call(rt, ctx, 0x08B62344u, {0x1CB0u});
    held.s(0u, created);
    call(rt, ctx, guest::memset, {created, 0u, 0x1CB0u});
    put(rt, owner + 0x4C8u, created);
    const u32 base = word(rt, holder);
    const s32 selected = s8_at(rt, base + 8u);
    const u32 block = word(rt, base + 0x4C8u);  // read again: the clear may have reached the holder
    held.s(0u, block);
    give_pair(ctx, static_cast<u32>(selected) * 128u, base);
    call(rt, ctx, 0x0892E51Cu, {base + static_cast<u32>(selected) * 384u + 0x38u, block});
    const u32 middle = block + 0x690u;
    held.s(2u, middle);
    call(rt, ctx, 0x08944100u, {middle, block, word(rt, holder) + 0xCu, 0xFFFFFFFFu});
    const u32 last = block + 0x1B30u;
    held.s(1u, last);
    call(rt, ctx, 0x08951304u, {block, block + 0x1C30u, last, word(rt, holder) + 0xCu});
    put_float(rt, block + 0x1CACu, call_float(rt, ctx, 0x08948D04u, {middle, last}));
}

// `holder` (a0) points to the object: allocates a 0x318-byte object, constructs it with 0x0892EFB4, stores it at
// object+0x4C4 and tail-calls 0x0892F0A8(object, object+0x38+384*(s8)(object+8)).
void func_088A657C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 object = word(rt, holder);
    u32 current = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        HeldRegisters_zr442 held(ctx);
        held.s(1u, holder);
        held.s(2u, object);
        const u32 created = call(rt, ctx, 0x08B62344u, {0x318u});
        held.s(0u, created);
        call(rt, ctx, 0x0892EFB4u, {created});
        put(rt, object + 0x4C4u, created);
        current = word(rt, holder);
    }
    const s32 level = s8_at(rt, current + 8u);
    const u32 record = current + static_cast<u32>(level) * 384u + 0x38u;
    give_pair(ctx, static_cast<u32>(level) * 128u, current);
    tail_call(ctx, 0x0892F0A8u, {word(rt, current + 0x4C4u), record});
}

// `object` (a0) and `record` (a1): calls 0x088A6608(object, record) for the target and copies the non-negative words of
// record (+0, +4, +8, +0x10 as bytes at +0x161/+0x162/+0x163/+0x126) and the count at +0xC as a byte at +0x14E.
void func_088A6628(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    HeldRegisters_zr442 held(ctx);
    held.s(0u, record);
    const u32 target = call(rt, ctx, 0x088A6608u, {object, record});
    const s32 w0 = s32_at(rt, record);
    if (w0 >= 0) put8(rt, target + 0x161u, static_cast<u32>(w0));
    const s32 w1 = s32_at(rt, record + 4u);
    if (w1 >= 0) put8(rt, target + 0x162u, static_cast<u32>(w1));
    const s32 w2 = s32_at(rt, record + 8u);
    if (w2 >= 0) put8(rt, target + 0x163u, static_cast<u32>(w2));
    const s32 count = s32_at(rt, record + 0xCu);
    if (count >= 0) {
        const u32 mapped = count == 0 ? 0u : (0xBu - static_cast<u32>(count)) & 0xFFu;
        put8(rt, target + 0x14Eu, mapped);
        give(ctx, mapped);
    } else {
        give(ctx, static_cast<u32>(w2));
    }
    const s32 extra = s32_at(rt, record + 0x10u);
    if (extra >= 0) put8(rt, target + 0x126u, static_cast<u32>(extra));
}

} // namespace st_0889E01C
} // namespace gt::game

GT_DECOMP(0x0889E01Cu, gt::game::st_0889E01C::func_0889E01C, gt::ReturnKind::Word);
GT_DECOMP(0x088A26E0u, gt::game::st_0889E01C::func_088A26E0, gt::ReturnKind::Word);
GT_DECOMP(0x088A61A4u, gt::game::st_0889E01C::func_088A61A4, gt::ReturnKind::Word);
GT_DECOMP(0x088A657Cu, gt::game::st_0889E01C::func_088A657C, gt::ReturnKind::Void);
GT_DECOMP(0x088A6628u, gt::game::st_0889E01C::func_088A6628, gt::ReturnKind::Word);
