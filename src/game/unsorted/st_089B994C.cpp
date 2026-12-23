// Structured rewrites of functions from 089B994C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B994C {

using namespace gt::game::structured;

// Installs the vtables 0x08CCA7C8 at self and 0x08CCA978 at self+0x38, calls 0x089B8884(self+0x64), then tail-calls 0x089BBAC8 with self.
void func_089B994C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCA7C8u);
        put(rt, self + 0x38u, 0x08CCA978u);
        call(rt, ctx, 0x089B8884u, {self + 0x64u});
    }
    tail_call(ctx, 0x089BBAC8u, {self});
}

// // a0 = 1 and a1 = 0xFFFF registers a static object: two setup calls, then six 8-byte table entries copied to
// the frame and each registered with 0x08BFE6E0. Otherwise v0 is the tested argument's 1 or 0xFFFF.
void func_089BA75C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    if (first != 1u) {
        give(ctx, 1u);
        return;
    }
    if (second != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    call(rt, ctx, 0x08A92114u, {0x08CF4CD0u, 0x08CA5C28u, 0x64u, 0x089BA3F0u, 0x089BE7E4u, 0x089BA414u});
    call(rt, ctx, 0x0897D534u, {0x08CF4CC0u, 0x08CA5C28u, 0x089BCE00u, 0x089BCC98u});
    struct Entry {
        u32 table, slot, name, offset;
    };
    const Entry entries[6] = {
        {0x08C8CA30u, 0x08CF4D3Cu, 0x08CA5C30u, 0x28u}, {0x08C8CA28u, 0x08CF4D2Cu, 0x08CA5C38u, 0x20u},
        {0x08C8CA20u, 0x08CF4D1Cu, 0x08CA5C44u, 0x18u}, {0x08C8CA18u, 0x08CF4D0Cu, 0x08CA5C50u, 0x10u},
        {0x08C8CA10u, 0x08CF4CFCu, 0x08CA5C60u, 0x08u}, {0x08C8CA08u, 0x08CF4CECu, 0x08CA5C70u, 0x00u},
    };
    for (const Entry &entry : entries) {
        const u32 low = word(rt, entry.table);
        const u32 high = word(rt, entry.table + 4u);
        put(rt, frame.at(entry.offset), low);
        put(rt, frame.at(entry.offset) + 4u, high);
        call(rt, ctx, 0x08BFE6E0u, {entry.slot, entry.name, frame.at(entry.offset), 0x08CF4CC0u});
    }
}

// // a0 = self, a1 = 0x08CF6FDC: builds the subobject 0x08A7E88C(self, 0x08CF6FDC), installs vtables at +0 and
// +0x38, clears +0x3C..+0x54, initializes +0x58 via 0x08A696E4, clears +0x5C and the low ten bits of the word at
// +0x60 (v0 = that word).
void func_089BB87C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A7E88Cu, {self, 0x08CF6FDCu});
    put(rt, self, 0x08CB8F58u);
    put(rt, self + 0x38u, 0x08CB90F4u);
    put(rt, self + 0x3Cu, 0u);
    put(rt, self + 0x40u, 0u);
    put(rt, self + 0x44u, 0u);
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    call(rt, ctx, 0x08A696E4u, {self + 0x58u});
    put(rt, self + 0x5Cu, 0u);
    const u32 flags = word(rt, self + 0x60u) & ~((1u << 10) - 1u);
    put(rt, self + 0x60u, flags);
    give(ctx, flags);
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases the objects at +0x40 and
// +0x3C (0x08A5B930), calls 0x0897D548(self+0x38), then tail-calls 0x08A7D4E4(self).
void func_089BBB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8F58u);
        put(rt, self + 0x38u, 0x08CB90F4u);
        call(rt, ctx, 0x08A69D68u, {self + 0x58u});
        const u32 first = word(rt, self + 0x40u);
        if (first != 0u) call(rt, ctx, 0x08A5B930u, {first});
        const u32 second = word(rt, self + 0x3Cu);
        if (second != 0u) call(rt, ctx, 0x08A5B930u, {second});
        call(rt, ctx, 0x0897D548u, {self + 0x38u});
    }
    tail_call(ctx, 0x08A7D4E4u, {self});
}

// // a0 = self: installs vtables at +0 and +0x38, calls 0x08A69D68(self+0x58), releases +0x40 and +0x3C
// (0x08A5B930), calls 0x0897D548(self+0x38) and 0x08A7D4E4(self), then tail-calls 0x08A5BC54(self, 100, 4).
void func_089BBBB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CB8F58u);
        put(rt, self + 0x38u, 0x08CB90F4u);
        call(rt, ctx, 0x08A69D68u, {self + 0x58u});
        const u32 first = word(rt, self + 0x40u);
        if (first != 0u) call(rt, ctx, 0x08A5B930u, {first});
        const u32 second = word(rt, self + 0x3Cu);
        if (second != 0u) call(rt, ctx, 0x08A5B930u, {second});
        call(rt, ctx, 0x0897D548u, {self + 0x38u});
        call(rt, ctx, 0x08A7D4E4u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x64u, 4u});
}

// // a0 = self, a1 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x7C of the object at self+0x264 with
// value when present, unlocks self+0x2B0 (0x08B3457C).
void func_089BEA14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) call_virtual(rt, ctx, object, 0x7Cu, {object, value});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}

// // a0 = self: calls 0x089E20D0(self), installs vtables at +0 and +0x38, calls 0x08A19CC0(self+0x22C) and
// 0x089C15FC(self+0x264, 0x08CF6ED8), sets +0x2A8 to -1 and byte +0x2AC to 0, calls 0x08B28DCC(self+0x2B0),
// clears byte +0x268 and words +0x2D8/+0x2DC.
void func_089BEC50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089E20D0u, {self});
    put(rt, self, 0x08CCA568u);
    put(rt, self + 0x38u, 0x08CCA7A8u);
    call(rt, ctx, 0x08A19CC0u, {self + 0x22Cu});
    call(rt, ctx, 0x089C15FCu, {self + 0x264u, 0x08CF6ED8u});
    put(rt, self + 0x2A8u, 0xFFFFFFFFu);
    put8(rt, self + 0x2ACu, 0u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x2B0u});
    put8(rt, self + 0x268u, 0u);
    put(rt, self + 0x2D8u, 0u);
    put(rt, self + 0x2DCu, 0u);
}

// a0 = self: locks and unlocks self+0x2B0 (0x08B344E0, 0x08B3457C); returns self+0x264 in v0.
void func_089BF170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 0x2B0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {member});
    call(rt, ctx, 0x08B3457Cu, {member});
    give(ctx, self + 0x264u);
}

// // a0 = self, a1 = value (low byte kept): locks self+0x2B0 (0x08B344E0), calls virtual +0x60 of the object at
// self+0x264 with value when present, unlocks self+0x2B0 (0x08B3457C).
void func_089BF39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) call_virtual(rt, ctx, object, 0x60u, {object, value});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}

// // a0 = self, f12 = scale: locks self+0x2B0 (0x08B344E0), stores scale at self+0x244, calls virtual +0x6C of
// the object at self+0x264 with f12 = scale when present, unlocks self+0x2B0 (0x08B3457C).
void func_089BF568(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B344E0u, {base});
        put_float(rt, self + 0x244u, scale);
        const u32 held = word(rt, self + 0x264u);
        if (held != 0u) call_virtual(rt, ctx, held, 0x6Cu, {held}, {scale});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}

// // a0 = self, f12 = value: locks self+0x2B0 (0x08B344E0), calls virtual +0x70 of the object at self+0x264 with
// f12 = value when present, unlocks self+0x2B0 (0x08B3457C).
void func_089BF5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    const u32 base = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B344E0u, {base});
        const u32 object = word(rt, self + 0x264u);
        if (object != 0u) call_virtual(rt, ctx, object, 0x70u, {object}, {value});
    }
    tail_call(ctx, 0x08B3457Cu, {base});
}

// // a0 = self: calls 0x089E0288(self), locks self+0x2B0 (0x08B344E0); when self+0x264 is zero, moves the record
// at self+0x22C to the stack (0x089C5680), updates self+0x264 via 0x08A5BAD8 when it is not the temporary,
// releases the temporary (0x08A5B9EC); then unlocks self+0x2B0 (0x08B3457C).
void func_089BFB70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = self + 0x2B0u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089E0288u, {self});
    call(rt, ctx, 0x08B344E0u, {base});
    if (word(rt, self + 0x264u) == 0u) {
        call(rt, ctx, 0x089C5680u, {frame.at(0u), self + 0x22Cu});
        const u32 slot = self + 0x264u;
        if (slot != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    call(rt, ctx, 0x08B3457Cu, {base});
}

} // namespace st_089B994C
} // namespace gt::game

GT_DECOMP(0x089B994Cu, gt::game::st_089B994C::func_089B994C, gt::ReturnKind::Word);
GT_DECOMP(0x089BA75Cu, gt::game::st_089B994C::func_089BA75C, gt::ReturnKind::Word);
GT_DECOMP(0x089BB87Cu, gt::game::st_089B994C::func_089BB87C, gt::ReturnKind::Word);
GT_DECOMP(0x089BBB3Cu, gt::game::st_089B994C::func_089BBB3C, gt::ReturnKind::Word);
GT_DECOMP(0x089BBBB0u, gt::game::st_089B994C::func_089BBBB0, gt::ReturnKind::Word);
GT_DECOMP(0x089BEA14u, gt::game::st_089B994C::func_089BEA14, gt::ReturnKind::Word);
GT_DECOMP(0x089BEC50u, gt::game::st_089B994C::func_089BEC50, gt::ReturnKind::Word);
GT_DECOMP(0x089BF170u, gt::game::st_089B994C::func_089BF170, gt::ReturnKind::Word);
GT_DECOMP(0x089BF39Cu, gt::game::st_089B994C::func_089BF39C, gt::ReturnKind::Word);
GT_DECOMP(0x089BF568u, gt::game::st_089B994C::func_089BF568, gt::ReturnKind::Word);
GT_DECOMP(0x089BF5D0u, gt::game::st_089B994C::func_089BF5D0, gt::ReturnKind::Word);
GT_DECOMP(0x089BFB70u, gt::game::st_089B994C::func_089BFB70, gt::ReturnKind::Word);
