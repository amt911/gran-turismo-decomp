// Structured rewrites of functions from 089E4F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E4F44 {

using namespace gt::game::structured;

// func_089E4F44(self, unused, event): if func_0896EFAC(self) is non-zero returns it; else reads the key at event+0x28 and for
// the keys 0xFEE4-0xFEE7/0xFF51/0xFF53/0xFF96/0xFF98 stores self[0x1AC] = func_089E4EA0(self), and for
// 0xFEE4-0xFEE7/0xFF52/0xFF54/0xFF97/0xFF99 stores self[0x1B0] = func_089E4EC8(self); returns 1 if either was stored, else 0.
void func_089E4F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 event = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 busy = call(rt, ctx, 0x0896EFACu, {self});
    if (busy != 0u) {
        give(ctx, busy);
        return;
    }
    const u32 key = word(rt, event + 0x28u);
    u32 stored = 0u;
    bool first = false;
    switch (key) {
    case 0xFEE4u: case 0xFEE5u: case 0xFEE6u: case 0xFEE7u:
    case 0xFF51u: case 0xFF53u: case 0xFF96u: case 0xFF98u:
        first = true;
        break;
    default:
        break;
    }
    if (first) {
        put(rt, self + 0x1ACu, call(rt, ctx, 0x089E4EA0u, {self}));
        stored = 1u;
    }
    bool second = false;
    switch (key) {
    case 0xFEE4u: case 0xFEE5u: case 0xFEE6u: case 0xFEE7u:
    case 0xFF52u: case 0xFF54u: case 0xFF97u: case 0xFF99u:
        second = true;
        break;
    default:
        break;
    }
    if (second) {
        put(rt, self + 0x1B0u, call(rt, ctx, 0x089E4EC8u, {self}));
        stored = 1u;
    }
    give(ctx, stored);
}

// func_089E56D4(self): calls func_0896A35C(self, 0, 0, out, 0) to fill the float out, then returns out minus the integer
// sum of the two signed halves at self+0x120 and self+0x122 (v0 = the sum, v1 = the +0x122 half).
void func_089E56D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float out = 0.0f;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0u), 0u});
        out = float_at(rt, frame.at(0u));
    }
    const s32 hi = s16_at(rt, self + 0x122u);
    const s32 lo = s16_at(rt, self + 0x120u);
    const u32 sum = static_cast<u32>(lo + hi);
    const float whole = static_cast<float>(static_cast<s32>(sum));
    give(ctx, sum);
    give_float(ctx, out - whole);
}

// func_089E6520(self): constructor body: func_08A02218(self); resets the fields at 0x19C..0x1D4 (handles -1, flags 0);
// m = func_089BD4DC(self); if m, func_08B855E0(self+0x1E0, m+0x128); then three string lookups with
// func_08A69B3C(tmp, name), func_08A7BFD0(self, self+0x184/0x188/0x18C, tmp), func_08A69D68(tmp).
void func_089E6520(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A02218u, {self});
    put(rt, self + 0x1D4u, 0xFFFFFFFFu);
    put(rt, self + 0x19Cu, 0xFFFFFFFFu);
    put(rt, self + 0x1A0u, 0xFFFFFFFFu);
    put(rt, self + 0x1ACu, 0xFFFFFFFFu);
    put(rt, self + 0x1B0u, 0xFFFFFFFFu);
    put(rt, self + 0x1B8u, 0u);
    put(rt, self + 0x1BCu, 0xFFFFFFFFu);
    put(rt, self + 0x1C8u, 0u);
    put(rt, self + 0x1CCu, 0xFFFFFFFFu);
    put(rt, self + 0x1C0u, 0u);
    put(rt, self + 0x1C4u, 0xFFFFFFFFu);
    put(rt, self + 0x1D0u, 0u);
    const u32 source = call(rt, ctx, 0x089BD4DCu, {self});
    if (source != 0u) call(rt, ctx, 0x08B855E0u, {self + 0x1E0u, source + 0x128u});
    static constexpr u32 kNames[3] = {0x08CA7A1Cu, 0x08CA7A2Cu, 0x08CA7A3Cu};
    static constexpr u32 kFields[3] = {0x184u, 0x188u, 0x18Cu};
    const u32 temps[3] = {frame.at(8u), frame.at(4u), frame.at(0u)};
    for (unsigned i = 0u; i < 3u; ++i) {
        call(rt, ctx, 0x08A69B3Cu, {temps[i], kNames[i]});
        call(rt, ctx, 0x08A7BFD0u, {self, self + kFields[i], temps[i]});
        call(rt, ctx, 0x08A69D68u, {temps[i]});
    }
}

// func_089E68F8(self): destructor: sets vtables 0x08CC93B0/+0 and 0x08CC9608/+0x38; releases the reference-counted string at
// +0x1E0 (body at pointer-0xC, count at pointer-4, free when <= 0); destroys holders +0x190/+0x18C/+0x188/+0x184;
// clears the 12-byte entries between +0x168 and +0x180 (func_08C02614 then func_08A5BC54 if allocated); destroys +0x15C;
// then func_0899AFCC(self).
void func_089E68F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = word(rt, self + 0x1E0u);
    put(rt, self, 0x08CC93B0u);
    put(rt, self + 0x38u, 0x08CC9608u);
    const u32 body = text - 0xCu;
    if (body != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame.at(1u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x190u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x18Cu});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x188u});
    const u32 stop = self + 0x168u;
    call(rt, ctx, 0x08A5B9ECu, {self + 0x184u});
    u32 cursor = self + 0x180u;
    while (cursor != stop) {
        cursor -= 0xCu;
        call(rt, ctx, 0x08C02614u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(0u)});
        const u32 begin = word(rt, cursor);
        const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, cursor + 8u) - begin) >> 2) << 2;
        if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    }
    call(rt, ctx, 0x08A5B9ECu, {self + 0x15Cu});
    call(rt, ctx, 0x0899AFCCu, {self});
}

// func_089E8340(self, a1, a2): index = func_089E4DE0(self, a1, a2); if index is in [0, func_089E6B00(self)) returns the
// float at func_089E5A1C(self, index)+0x1C, otherwise self[0x164].
void func_089E8340(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 index = static_cast<s32>(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) {
        give_float(ctx, float_at(rt, self + 0x164u));
        return;
    }
    const s32 count = static_cast<s32>(call(rt, ctx, 0x089E6B00u, {self}));
    if (index >= count) {
        give_float(ctx, float_at(rt, self + 0x164u));
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E5A1Cu, {self, static_cast<u32>(index)});
    give_float(ctx, float_at(rt, entry + 0x1Cu));
}

// func_089E83A4(self, a1, a2): index = func_089E4DE0(self, a1, a2); if index is in [0, func_089E6B00(self)) returns the
// float at func_089E5A1C(self, index)+0x18, otherwise self[0x160].
void func_089E83A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 index = static_cast<s32>(call(rt, ctx, 0x089E4DE0u, {self, argument(ctx, 1), argument(ctx, 2)}));
    if (index < 0) {
        give_float(ctx, float_at(rt, self + 0x160u));
        return;
    }
    const s32 count = static_cast<s32>(call(rt, ctx, 0x089E6B00u, {self}));
    if (index >= count) {
        give_float(ctx, float_at(rt, self + 0x160u));
        return;
    }
    const u32 entry = call(rt, ctx, 0x089E5A1Cu, {self, static_cast<u32>(index)});
    give_float(ctx, float_at(rt, entry + 0x18u));
}

// func_089E8ADC(self): constructor: builds the base func_0899A930(self), sets vtables +0/+0x38, initialises the fields
// 0x12C..0x158 (scales 1.0/0.5/0.2, sizes 16.0, handles -1), builds the members at +0x15C and +0x190 with 0x08CF6ED8 and
// the holders +0x184..+0x18C, then tail-calls func_089689C8(self, 1).
void func_089E8ADC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0899A930u, {self});
        const u32 flags = (word(rt, self + 0x150u) | 0x1u) & ~0x1Eu;
        put(rt, self + 0x0u, 0x08CC93B0u);
        put(rt, self + 0x38u, 0x08CC9608u);
        put_float(rt, self + 0x134u, float_of(0x3E4CCCCDu));
        put(rt, self + 0x150u, flags);
        put(rt, self + 0x130u, 1u);
        put_float(rt, self + 0x13Cu, 1.0f);
        put_float(rt, self + 0x144u, 0.5f);
        put(rt, self + 0x12Cu, 1u);
        put_float(rt, self + 0x138u, 1.0f);
        put_float(rt, self + 0x140u, 0.5f);
        put(rt, self + 0x148u, 0u);
        put(rt, self + 0x14Cu, 0u);
        put(rt, self + 0x154u, 0u);
        put(rt, self + 0x158u, 0u);
        call(rt, ctx, 0x08969188u, {self + 0x15Cu, 0x08CF6ED8u, 1u});
        put_float(rt, self + 0x164u, 16.0f);
        put_float(rt, self + 0x160u, 16.0f);
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 at = self + 0x168u + 0xCu * i;
            put(rt, at + 0x0u, 0u);
            put(rt, at + 0x4u, 0u);
            put(rt, at + 0x8u, 0u);
        }
        put(rt, self + 0x180u, 0u);
        call(rt, ctx, 0x08A76AA0u, {self + 0x184u});
        call(rt, ctx, 0x08A76AA0u, {self + 0x188u});
        call(rt, ctx, 0x08A76AA0u, {self + 0x18Cu});
        call(rt, ctx, 0x08969188u, {self + 0x190u, 0x08CF6ED8u});
        const u32 bits = word(rt, self + 0xE0u) & ~0x1000000u;
        put(rt, self + 0x1D4u, 0xFFFFFFFFu);
        put(rt, self + 0x1E0u, 0x08D74FDCu);
        put(rt, self + 0xE0u, bits);
        put(rt, self + 0x194u, 0u);
        put(rt, self + 0x198u, 0u);
        for (u32 at = 0x19Cu; at <= 0x1B0u; at += 4u) put(rt, self + at, 0xFFFFFFFFu);
        put(rt, self + 0x1B8u, 0u);
        put(rt, self + 0x1BCu, 0xFFFFFFFFu);
        put(rt, self + 0x1C0u, 0u);
        put(rt, self + 0x1C4u, 0xFFFFFFFFu);
        put(rt, self + 0x1C8u, 0u);
        put(rt, self + 0x1CCu, 0xFFFFFFFFu);
        put(rt, self + 0x1D0u, 0u);
        put(rt, self + 0x1D8u, 0u);
        put8(rt, self + 0x1DCu, 0u);
    }
    tail_call(ctx, 0x089689C8u, {self, 1u});
}

// func_089ED504(self): calls the base func_089FE458(self, 0), then sets the vtable words at +0x38 (0x08CC89B0) and +0
// (0x08CC8758).
void func_089ED504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089FE458u, {self, 0u});
    put(rt, self + 0x38u, 0x08CC89B0u);
    put(rt, self, 0x08CC8758u);
    give(ctx, 0x08CC89B0u);
}

// func_089EF8A8(self): sets vtables 0x08CBF080/+0 and 0x08CBF2BC/+0x38; destroys holders +0x244 and +0x240; releases the
// strings at +0x23C and +0x238 (shared empty body 0x08D74FD0 is skipped; count func_08B60804(body-4, -1) <= 0 frees with
// func_08B8542C(body, scratch)); func_089E2430(self); then func_08A5BC54(self, 0xE70, 4).
void func_089EF8A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBF080u);
    put(rt, self + 0x38u, 0x08CBF2BCu);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x244u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x240u});
    const u32 first = word(rt, self + 0x23Cu);
    if (first - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
    }
    const u32 second = word(rt, self + 0x238u);
    if (second - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
    }
    call(rt, ctx, 0x089E2430u, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0xE70u, 4u});
}

// func_089F0054(object): func_08B855E0(object+0x23C); builds a scratch holder at sp with func_089E4C14(sp, 0x08CF6ED8);
// unless object+0x244 is that scratch, assigns it with func_08A5BAD8(object+0x244, *sp); destroys the scratch; clears
// bit 7 of object[0x60] and returns that word.
void func_089F0054(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(0u);
    call(rt, ctx, 0x08B855E0u, {object + 0x23Cu});
    const u32 entry = object + 0x244u;
    call(rt, ctx, 0x089E4C14u, {slot, 0x08CF6ED8u});
    if (entry != slot) call(rt, ctx, 0x08A5BAD8u, {entry, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
    const u32 flags = with_bit_field(word(rt, object + 0x60u), 0u, 7u, 1u);
    put(rt, object + 0x60u, flags);
    give(ctx, flags);
}

// func_089F3B58(object): constructor: func_089E20D0(object); sets vtables 0x08CC8288/+0 and 0x08CC84C4/+0x38; fills the
// words +0x22C..+0x248 with 0x08D74FDC; func_089E4C14(object+off, 0x08CF6ED8) for off 0x24C..0x268; +0x26C and +0x270 get
// 16.0f, +0x274 gets 0.
void func_089F3B58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089E20D0u, {object});
    put(rt, object, 0x08CC8288u);
    put(rt, object + 0x38u, 0x08CC84C4u);
    for (u32 off = 0x22Cu; off <= 0x248u; off += 4u) put(rt, object + off, 0x08D74FDCu);
    for (u32 off = 0x24Cu; off <= 0x268u; off += 4u) {
        call(rt, ctx, 0x089E4C14u, {object + off, 0x08CF6ED8u});
    }
    put_float(rt, object + 0x270u, 16.0f);
    put(rt, object + 0x274u, 0u);
    put_float(rt, object + 0x26Cu, 16.0f);
}

// func_089F531C(self, source): calls the base func_089E4AEC(self), sets vtable 0x08CCFB80 at +0 and copies the word at
// source+0x14C to self+0x20.
void func_089F531C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x089E4AECu, {self});
    put(rt, self, 0x08CCFB80u);
    put(rt, self + 0x20u, word(rt, source + 0x14Cu));
    give(ctx, 0x08CCFB80u);
}

} // namespace st_089E4F44
} // namespace gt::game

GT_DECOMP(0x089E4F44u, gt::game::st_089E4F44::func_089E4F44, gt::ReturnKind::Word);
GT_DECOMP(0x089E56D4u, gt::game::st_089E4F44::func_089E56D4, gt::ReturnKind::Float);
GT_DECOMP(0x089E6520u, gt::game::st_089E4F44::func_089E6520, gt::ReturnKind::Word);
GT_DECOMP(0x089E68F8u, gt::game::st_089E4F44::func_089E68F8, gt::ReturnKind::Word);
GT_DECOMP(0x089E8340u, gt::game::st_089E4F44::func_089E8340, gt::ReturnKind::Float);
GT_DECOMP(0x089E83A4u, gt::game::st_089E4F44::func_089E83A4, gt::ReturnKind::Float);
GT_DECOMP(0x089E8ADCu, gt::game::st_089E4F44::func_089E8ADC, gt::ReturnKind::Word);
GT_DECOMP(0x089ED504u, gt::game::st_089E4F44::func_089ED504, gt::ReturnKind::Word);
GT_DECOMP(0x089EF8A8u, gt::game::st_089E4F44::func_089EF8A8, gt::ReturnKind::Word);
GT_DECOMP(0x089F0054u, gt::game::st_089E4F44::func_089F0054, gt::ReturnKind::Word);
GT_DECOMP(0x089F3B58u, gt::game::st_089E4F44::func_089F3B58, gt::ReturnKind::Word);
GT_DECOMP(0x089F531Cu, gt::game::st_089E4F44::func_089F531C, gt::ReturnKind::Word);
