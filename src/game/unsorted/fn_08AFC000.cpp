// Functions from 08AFC000 on, in address order.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <array>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08AFC230 (a0 = n, a1 = a value passed on, a2 = p, a3 = q): a triple search over i < j < k < n. The indices equal to q are skipped and
// those equal to p are skipped too (a j equal to p also moves on past it); each triple goes to func_08AFBFEC with (a1, p, i, j, k, q) and the
// first accepted triple answers 1, otherwise 0.
GT_FUNCTION(0x08AFC230u, func_08AFC230, Word, (Game &game, s32 count, u32 test_arg, s32 p, s32 q)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x0u), test_arg);
    for (s32 i = 0; i < count;) {
        if (i == q) {
            ++i;
            continue;
        }
        const s32 next = i + 1;
        if (i == p || !(next < count)) {
            i = next;
            continue;
        }
        for (s32 j = next; j < count;) {
            if (j == q) {
                ++j;
                continue;
            }
            const s32 after = j + 1;
            if (j == p || !(after < count)) {
                j = after;
                continue;
            }
            for (s32 k = after; k != count; ++k) {
                if (k == q || k == p) continue;
                const u32 hit = func_08AFBFEC(game, test_arg, static_cast<u32>(p), static_cast<u32>(i), static_cast<u32>(j), static_cast<u32>(k), static_cast<u32>(q));
                if (hit != 0u) {
                    return 1u;
                }
            }
            j = after;
        }
        i = next;
    }
    return 0u;
}

GT_FUNCTION(0x08AFC458u, func_08AFC458, Void, (Game &)) {
}

// 0x08AFC460: 0x08AFC360(a local 0x50-byte block at sp, caller's a0, caller's a1); a2 receives a1 and a1 receives a0
// before the delay slot hands sp over as a0.
GT_FUNCTION(0x08AFC460u, func_08AFC460, Void, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x50u);
    func_08AFC360(game, frame.at(0u), first, second);
}

// 0x08AFC484 (a0 = object, f12..f19): 0x08AFBF3C(f12, f13), the virtual slot 0x18 of the object, then
// 0x08B5A838(f12 = f16, f13 = f17, f14 = f18, f15 = f19). The signed words at +0x18 / +0x1C are converted to floats (w, h)
// and the tail 0x08B557B0 gets f12 = w x f12, f13 = h x f13, f14 = w x f12 + w x f14, f15 = h x f13 + h x f15.
GT_FUNCTION(0x08AFC484u, func_08AFC484, Word,
            (Game &game, u32 self, float f21, float f20, float f26, float f27, float f22, float f23, float f24, float f25)) {
    Frame frame(game, 0x30u);
    func_08AFBF3C(game);
    const u32 vtable = word(game, self);
    call_pointer(game, word(game, vtable + 0x18u), {self});
    func_08B5A838(game, f22, f23, f24, f25);
    const float w = static_cast<float>(static_cast<s32>(word(game, self + 0x18u)));
    const float h = static_cast<float>(static_cast<s32>(word(game, self + 0x1Cu)));
    const float x = hot::psp_mul(w, f21);
    const float y = hot::psp_mul(h, f20);
    const float x_end = x + hot::psp_mul(w, f26);
    const float y_end = y + hot::psp_mul(h, f27);
    frame.close();
    return func_08B557B0(game, x, y, x_end, y_end);
}

// Reverses the bytes of each word of an array.
GT_FUNCTION(0x08AFC784u, func_08AFC784, Void, (Game &game, u32 at, u32 count)) {
    if (count == 0u) return;
    for (u32 i = 0; i != count; ++i, at += 0x4u) {
        const u8 b0 = u8_at(game, at);
        const u8 b3 = u8_at(game, at + 0x3u);
        const u8 b1 = u8_at(game, at + 0x1u);
        const u8 b2 = u8_at(game, at + 0x2u);
        put8(game, at, b3);
        put8(game, at + 0x3u, b0);
        put8(game, at + 0x1u, b2);
        put8(game, at + 0x2u, b1);
    }
}

// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// 0x08AFC7C8 (a0 = the object, a1 = a byte, a2 = an optional name): walk the table at +0x1C (0x16 = its count as an
// unsigned half, entries of 0xC bytes, the count re-read every pass). With a name, an entry whose first word 0x08B35FD8
// matches is skipped; otherwise 0x08AFC8C8(self, its signed half at +0xA) and 0x08AFC8B8(that, 0x47) run, and a non-null
// answer gets the byte stored at +0xD.
GT_FUNCTION(0x08AFC7C8u, func_08AFC7C8, Void, (Game &game, u32 self, u32 byte, u32 name)) {
    Frame frame(game, 0x20u);
    u32 offset = 0;
    u32 index = 0;
    for (; index < u16_at(game, self + 0x16u); ++index, offset += 0xCu) {
        const u32 entry = word(game, self + 0x1Cu) + offset;
        if (name != 0u && gt_libc_strcmp(game, word(game, entry), name) != 0u) continue;
        func_08AFC8C8(game);
        const u32 target = func_08AFC8B8(game);
        if (target != 0u) put8(game, target + 0xDu, static_cast<u8>(byte));
    }
    if (index != 0u) {} // the failed loop test
}

GT_FUNCTION(0x08AFC8A8u, func_08AFC8A8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8B0u, func_08AFC8B0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8B8u, func_08AFC8B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8C0u, func_08AFC8C0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC8C8u, func_08AFC8C8, Word, (Game &)) {
    return 0u;
}

// 0x08AFC8D0: equal when [a0+4] == [a1+4]. Then p = [a0], q = [a1]: p == 0 gives (q == 0), p != 0 gives
// (q != 0 and 0x08B35FD8(p, q) == 0). Returns 0 or 1.
GT_FUNCTION(0x08AFC8D0u, func_08AFC8D0, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    if (word(game, a0 + 0x4u) != word(game, a1 + 0x4u)) {
        return 0u;
    }
    const u32 p = word(game, a0);
    const u32 q = word(game, a1);
    if (p == 0u) {
        return (q != 0u) ? 0u : 1u;
    }
    if (q == 0u) {
        return 0u;
    }
    const u32 r = gt_libc_strcmp(game, p, q);
    return (r == 0u) ? 1u : 0u;
}

// ---- 0x08AFC92C: compare a0->+4 with a1->+4; different -> sltu; equal -> when a0->+0 is set,
// 0x08B35FD8(a0->+0, a1->+0) >> 31 (unsigned), else 0. v0 = that. ----
GT_FUNCTION(0x08AFC92Cu, func_08AFC92C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 left = word(game, a0 + 4u);
    const u32 right = word(game, a1 + 4u);
    u32 result = 0u;
    if (left != right) {
        result = left < right ? 1u : 0u;
    } else {
        const u32 object = word(game, a0);
        const u32 other = word(game, a1);
        if (object != 0u) result = gt_libc_strcmp(game, object, other) >> 31u;
    }
    return result;
}

GT_FUNCTION(0x08AFC99Cu, func_08AFC99C, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0x8CB7BBADu == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFC9B4u, func_08AFC9B4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9BCu, func_08AFC9BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9C4u, func_08AFC9C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9CCu, func_08AFC9CC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9D4u, func_08AFC9D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9DCu, func_08AFC9DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFC9E4u, func_08AFC9E4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9ECu, func_08AFC9EC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFC9F4u, func_08AFC9F4, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x73484453u);
}

GT_FUNCTION(0x08AFCA04u, func_08AFCA04, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x53484453u);
}

GT_FUNCTION(0x08AFCA14u, func_08AFCA14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA1Cu, func_08AFCA1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA24u, func_08AFCA24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA2Cu, func_08AFCA2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA34u, func_08AFCA34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCA3Cu, func_08AFCA3C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCA44u, func_08AFCA44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA4Cu, func_08AFCA4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA54u, func_08AFCA54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA5Cu, func_08AFCA5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA64u, func_08AFCA64, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA6Cu, func_08AFCA6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA74u, func_08AFCA74, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA7Cu, func_08AFCA7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA84u, func_08AFCA84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA8Cu, func_08AFCA8C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA94u, func_08AFCA94, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCA9Cu, func_08AFCA9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAA4u, func_08AFCAA4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAACu, func_08AFCAAC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAB4u, func_08AFCAB4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCABCu, func_08AFCABC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCAC4u, func_08AFCAC4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCACCu, func_08AFCACC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAD4u, func_08AFCAD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCADCu, func_08AFCADC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAE4u, func_08AFCAE4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAECu, func_08AFCAEC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAF4u, func_08AFCAF4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCAFCu, func_08AFCAFC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB04u, func_08AFCB04, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB0Cu, func_08AFCB0C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB14u, func_08AFCB14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB1Cu, func_08AFCB1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB24u, func_08AFCB24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB2Cu, func_08AFCB2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB34u, func_08AFCB34, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB3Cu, func_08AFCB3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB44u, func_08AFCB44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB4Cu, func_08AFCB4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB54u, func_08AFCB54, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCB5Cu, func_08AFCB5C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AFCB64u, func_08AFCB64, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB6Cu, func_08AFCB6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB74u, func_08AFCB74, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB7Cu, func_08AFCB7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB84u, func_08AFCB84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB8Cu, func_08AFCB8C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCB94u, func_08AFCB94, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08AFCB9Cu, func_08AFCB9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBA4u, func_08AFCBA4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBACu, func_08AFCBAC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBB4u, func_08AFCBB4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBBCu, func_08AFCBBC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBC4u, func_08AFCBC4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBCCu, func_08AFCBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBD4u, func_08AFCBD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBDCu, func_08AFCBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBE4u, func_08AFCBE4, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCBECu, func_08AFCBEC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCBF4u, func_08AFCBF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCBFCu, func_08AFCBFC, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC04u, func_08AFCC04, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC0Cu, func_08AFCC0C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC14u, func_08AFCC14, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC1Cu, func_08AFCC1C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC24u, func_08AFCC24, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC2Cu, func_08AFCC2C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC34u, func_08AFCC34, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC3Cu, func_08AFCC3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC44u, func_08AFCC44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC4Cu, func_08AFCC4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC54u, func_08AFCC54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC5Cu, func_08AFCC5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC64u, func_08AFCC64, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AFCC6Cu, func_08AFCC6C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCC74u, func_08AFCC74, Void, (Game &)) {
}

// Clears 64 records of six entries, two groups of pairs and one last record.
GT_FUNCTION(0x08AFCC7Cu, func_08AFCC7C, Void, (Game &game, u32 self)) {
    const auto clear_entries = [&](u32 first) {
        for (u32 i = 0; i < 6u; ++i) put8(game, first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(game, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(game, record + 0xF8u, 0u);
    }
    put8(game, self + 0x7330u, 0u);
    u32 group = self + 0x7338u;
    for (u32 i = 0; i < 2u; ++i, group += 0x4C8u) {
        put(game, group + 0x30u, 0u);
        clear_entries(group + 0x38u);
        put(game, group + 0x30u + 0xF8u, 0u);
        put(game, group + 0x1F8u, 0u);
        clear_entries(group + 0x200u);
        put(game, group + 0x1F8u + 0xF8u, 0u);
    }
    put(game, self + 0x7CC8u + 0x8u, 0u);
    put(game, self + 0x7CC8u + 0x4u, 0u);
    put(game, self + 0x7CC8u, 0u);
    put(game, self + 0x7CD8u, 0u);
    clear_entries(self + 0x7CE0u);
    put(game, self + 0x7CD8u + 0xF8u, 0u);
}

// func_08AFCC7C with other constants:
GT_FUNCTION(0x08AFCD58u, func_08AFCD58, Void, (Game &game, u32 self)) {
    const auto clear_entries = [&](u32 first) {
        for (u32 i = 0; i < 6u; ++i) put8(game, first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(game, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(game, record + 0xF8u, 0u);
    }
    put8(game, self + 0x7330u, 0u);
    u32 group = self + 0x7338u;
    for (u32 i = 0; i < 2u; ++i, group += 0x4C8u) {
        put(game, group + 0x30u, 0u);
        clear_entries(group + 0x38u);
        put(game, group + 0x30u + 0xF8u, 0u);
        put(game, group + 0x1F8u, 0u);
        clear_entries(group + 0x200u);
        put(game, group + 0x1F8u + 0xF8u, 0u);
    }
    put(game, self + 0x7CC8u + 0x8u, 0u);
    put(game, self + 0x7CC8u + 0x4u, 0u);
    put(game, self + 0x7CC8u, 0u);
    put(game, self + 0x7CD8u, 0u);
    clear_entries(self + 0x7CE0u);
    put(game, self + 0x7CD8u + 0xF8u, 0u);
}

GT_FUNCTION(0x08AFCE34u, func_08AFCE34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCE3Cu, func_08AFCE3C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE44u, func_08AFCE44, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE4Cu, func_08AFCE4C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE54u, func_08AFCE54, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE5Cu, func_08AFCE5C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE64u, func_08AFCE64, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AFCE6Cu, func_08AFCE6C, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

GT_FUNCTION(0x08AFCE74u, func_08AFCE74, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08AFCE7Cu, func_08AFCE7C, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE84u, func_08AFCE84, Void, (Game &)) {
}

GT_FUNCTION(0x08AFCE8Cu, func_08AFCE8C, Void, (Game &)) {
}

// Points self at the source record: the pointer goes to word 0, then fields +4..+0x1C are copied (source +0x10..+0x1C land at +0xC..+0x18). Leaves v0/v1 as the last copied words.
GT_FUNCTION(0x08AFCE94u, func_08AFCE94, Void, (Game &game, u32 self, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    put(game, self, source);
    if (source == 0u) return;
    put(game, self + 4u, word(game, source + 4u));
    put(game, self + 8u, word(game, source + 8u));
    put(game, self + 0xCu, word(game, source + 0x10u));
    put(game, self + 0x10u, word(game, source + 0x14u));
    answer = word(game, source + 0x18u);
    put(game, self + 0x14u, answer);
    kept_v1 = word(game, source + 0x1Cu);
    put(game, self + 0x18u, kept_v1);
}

// func_08AFCE94 with other constants:
GT_FUNCTION(0x08AFCFACu, func_08AFCFAC, Void, (Game &game, u32 self, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    put(game, self, source);
    if (source == 0u) return;
    put(game, self + 4u, word(game, source + 4u));
    put(game, self + 8u, word(game, source + 8u));
    put(game, self + 0xCu, word(game, source + 0x10u));
    put(game, self + 0x10u, word(game, source + 0x14u));
    answer = word(game, source + 0x18u);
    put(game, self + 0x14u, answer);
    kept_v1 = word(game, source + 0x1Cu);
    put(game, self + 0x18u, kept_v1);
}

// func_08AFD06C(this): the object at +0x0 gets +0x4 / +0x8 and its virtual +0x34 twice — (0, 0, +0x4,
// +0x8) then (+0xC, +0x10, +0x14, +0x18).
GT_FUNCTION(0x08AFD06Cu, func_08AFD06C, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    const u32 object = word(game, self);
    if (object == 0u) return;
    put(game, object + 0x4u, word(game, self + 0x4u));
    put(game, object + 0x8u, word(game, self + 0x8u));
    {
        Frame frame(game, 0x10u);
        call_pointer(game, word(game, word(game, object) + 0x34u), {object, 0u, 0u, word(game, self + 0x4u), word(game, self + 0x8u)});
    }
    const u32 again = word(game, self);
    answer = word(game, again);
    call_address(game, word(game, answer + 0x34u), {again, word(game, self + 0xCu), word(game, self + 0x10u), word(game, self + 0x14u), word(game, self + 0x18u)});
}

// func_08AFD0EC(self, a1, a2, a3, t0; f12 = x, f13 = y, f14 = a, f15 = b, f16 = c, f17 = d): self[0] = 0 when x == 0, y == 0 and a, b, c, d are all 1.0f, else 1 (identity test). func_08AFCE94(self + 4, flag ? a1 : 0), then the same call for self + 0x20 / 0x3C / 0x58 with a2 / a3 / t0 (0 when the flag is 0).
// func_08AFCED4(self + 4 and self + 0x20; f12..f15 = x, y, a, b), func_08AFCF50(self + 0x3C; a * c, b * d) and the tail call func_08AFCF50(self + 0x58; a * c, b * d).
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08AFD0ECu, func_08AFD0EC, Void,
            (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 t0, float x, float y, float a, float b, float c, float d)) {
    const Frame original_frame(game, 0x50u);
    const float ac = hot::psp_mul(a, c);
    const float bd = hot::psp_mul(b, d);
    const bool identity = x == 0.0f && y == 0.0f && a == 1.0f && b == 1.0f && c == 1.0f && d == 1.0f;
    put8(game, self, identity ? 0u : 1u);
    const auto transforms = [&] { return u8_at(game, self) != 0u; };  // read again after each call
    func_08AFCE94(game, self + 4u, identity ? 0u : a1);
    func_08AFCE94(game, self + 0x20u, transforms() ? a2 : 0u);
    func_08AFCE94(game, self + 0x3Cu, transforms() ? a3 : 0u);
    func_08AFCE94(game, self + 0x58u, transforms() ? t0 : 0u);
    func_08AFCED4(game, self + 4u, x, y, a, b);
    func_08AFCED4(game, self + 0x20u, x, y, a, b);
    func_08AFCF50(game, self + 0x3Cu, ac, bd);
    func_08AFCF50(game, self + 0x58u, ac, bd);
}

// func_08AFD45C(grid, column, row) -> &cells[column + row × width]: cells of 28 bytes at +0x0, the u16
// width at +0x4.
GT_FUNCTION(0x08AFD45Cu, func_08AFD45C, Word, (Game &game, u32 grid, u32 a1, u32 a2)) {
    const u32 index = a1 + u16_at(game, grid + 0x4u) * a2;
    return word(game, grid) + index * 28u;
}

// func_08AFD484(this, x): func_08C45D0C(x, this), then func_08B52730 on each of the +0x4 x +0x6 28-byte cells
// at +0x0.
GT_FUNCTION(0x08AFD484u, func_08AFD484, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    (void)func_08C45D0C(game, a1, self);
    if (word(game, self) == 0u) return;
    for (s32 i = 0; i < static_cast<s32>(u16_at(game, self + 4u) * u16_at(game, self + 6u)); ++i)
        func_08B52730(game, word(game, self) + static_cast<u32>(i) * 28u);
}

// func_08AFD524(this, n): the half at +0xE6 = n + 1 when n + 1 is below it (signed); v0 = that comparison.
GT_FUNCTION(0x08AFD524u, func_08AFD524, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 limit = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, a0 + 0xE6u))));
    const u32 next_a1 = a1 + (1u);
    if ((signed_of(next_a1) < signed_of(limit) ? 1u : 0u) != 0u) put16(game, a0 + 0xE6u, next_a1);
}

// func_08AFD540(a, b) -> whether two bodies touch: their centres (+0x20, func_08BAC270 / func_08BAC428 /
// func_08BBBEC4) closer than the sum of their radii (+0x20 of +0xD8), then neither's box (+0x98 / +0xA4)
// separating them (func_08C45E80 / func_08C465EC / func_08C460A8).
GT_FUNCTION(0x08AFD540u, func_08AFD540, Word, (Game &game, u32 a, u32 b)) {
    Frame frame(game, 0x70u);
    const u32 shape_a = word(game, a + 216u), shape_b = word(game, b + 216u);
    const u64 offset = func_08BAC270(game, a + 32u, b + 32u);
    put(game, frame.at(48u), static_cast<u32>(offset));
    put(game, frame.at(52u), static_cast<u32>(offset >> 32));
    put(game, frame.at(16u), static_cast<u32>(offset));
    put(game, frame.at(20u), static_cast<u32>(offset >> 32));
    (void)func_08BAC428(game, frame.at(24u), static_cast<u32>(offset), static_cast<u32>(offset >> 32));
    const float reach = float_at(game, shape_a + 32u) + float_at(game, shape_b + 32u);
    const float distance = func_08BBBEC4(game, frame.at(24u), frame.at(24u));
    if (hot::psp_mul(reach, reach) < distance) return 0u;
    for (const auto [from, to, low, high] : {std::array<u32, 4>{b + 164u, a + 152u, 8u, 12u},
                                             std::array<u32, 4>{a + 164u, b + 152u, 0u, 4u}}) {
        const u64 gap = func_08C45E80(game, from, to);
        put(game, frame.at(52u), static_cast<u32>(gap >> 32));
        put(game, frame.at(48u), static_cast<u32>(gap));
        put(game, frame.at(low), static_cast<u32>(gap));
        put(game, frame.at(high), static_cast<u32>(gap >> 32));
        (void)func_08C465EC(game, frame.at(36u), static_cast<u32>(gap), static_cast<u32>(gap >> 32));
        if (func_08C460A8(game, frame.at(36u)) != 0u) return 0u;
    }
    return 1u;
}

// func_08AFD748(this, object): when bit 0 of +0xE2 is set, +0xD0 = object's virtual +0x8 (object, this +
// 0xB0, this + 0x20, &{0, -1.0, 0}, +0xD0).
GT_FUNCTION(0x08AFD748u, func_08AFD748, Void, (Game &game, u32 self, u32 object)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = u16_at(game, self + 0xE2u) & 1u;
    if (answer == 0u) return;
    Frame frame(game, 0x20u);
    put(game, frame.at(4u), std::bit_cast<u32>(-1.0f));
    put(game, frame.at(0u), 0u);
    put(game, frame.at(8u), 0u);
    answer_2 = call_pointer(game, word(game, word(game, object) + 0x8u), {object, self + 0xB0u, self + 0x20u, frame.at(0u), word(game, self + 0xD0u)}).v0;
    put(game, self + 0xD0u, answer_2);
}

// 0x08AFD7B0 (a0 = object, f12 / f13 = two scales): 0x08BAC230(object) and 0x08C46020(&object, object + 0x38) only
// hand back their arguments (v0 = the frame slot, v1 = object + 0x38); the first four floats of the object (the first
// three negated) become a rotation (0x08BAC284) whose scaled axis is accumulated into object + 0x80. The magnitude
// from the object's +0xD8 points and that rotation's three floats (0x08BBBEC4) becomes f22; a zero stops here and the
// exit v0 is the pointer loaded from object + 0xD8. The working path ends on 0x08C45E00's v0 (its a0, the frame slot).
GT_FUNCTION(0x08AFD7B0u, func_08AFD7B0, Void, (Game &game, u32 self, float first, float second)) {
    Frame frame(game, 0x90u);
    const u32 out = frame.at(0x1Cu);
    const u32 axis = frame.at(0x34u);
    const u32 point = frame.at(0x28u);
    const u32 slot = func_08BAC230(game, self);  // v0 = a0 = self
    put(game, frame.at(0u), slot);
    const u64 pair = func_08C46020(game, frame.at(0u), self + 0x38u);  // v0 = the frame slot, v1 = self + 0x38
    const u32 record = word(game, static_cast<u32>(pair));  // `lw v0, 0(v0)`: the value stored above (self)
    const float factor = hot::psp_mul(-first, second);
    put_float(game, axis, -float_at(game, record));
    put_float(game, axis + 4u, -float_at(game, record + 4u));
    put_float(game, axis + 8u, -float_at(game, record + 8u));
    put_float(game, axis + 0xCu, float_at(game, record + 0xCu));
    func_08BAC284(game, out, axis, static_cast<u32>(pair >> 32));
    const u32 points = word(game, self + 0xD8u);
      // `lw v0, 0xD8(s2)`: a zero magnitude exits with this pointer in v0
    const float x0 = float_at(game, points);
    const float y0 = float_at(game, points + 4u);
    const float z0 = float_at(game, points + 8u);
    const float dx = float_at(game, points + 0x10u) - x0;
    const float dy = float_at(game, points + 0x14u) - y0;
    const float dz = float_at(game, points + 0x18u) - z0;
    const float px = float_at(game, out);
    const float py = float_at(game, out + 4u);
    const float pz = float_at(game, out + 8u);
    const float f23 = (std::fabs(hot::psp_mul(hot::psp_mul(dx, dy), pz)) + std::fabs(hot::psp_mul(hot::psp_mul(dy, dz), px))) +
                      std::fabs(hot::psp_mul(hot::psp_mul(dx, dz), py));
    const float f22 = func_08BBBEC4(game, out, out);  // v0 of this call is the exit v0 when f22 == 0
    if (f22 == 0.0f) {
          // the original clears f0 before the compare (`mtc1 $zero, $f0`)
        return;
    }
    const float half = hot::psp_mul(factor, 0.5f);
    const u64 quaternion = func_08C45E40(game, self + 0x38u, hot::psp_mul(f22, hot::psp_mul(f23, half)));
    put(game, frame.at(4u), static_cast<u32>(quaternion));
    put(game, frame.at(8u), static_cast<u32>(quaternion >> 32));
    const u64 scale = func_08C45E00(game, frame.at(4u), 1.0f / std::sqrt(f22));
    put(game, frame.at(0x10u), static_cast<u32>(scale >> 32));
    func_08C46718(game, axis, static_cast<u32>(scale), word(game, static_cast<u32>(scale) + 4u));
    func_08BBBECC(game, point, axis, frame.at(0x10u));
    func_08C46508(game, self + 0x80u, point);
      // 0x08C45E00 answers its a0; the last three callees leave v0 alone
}

// For an enabled self (half +0xE2 bit 0, word +0xD0 not negative) whose plane (+0x20.., 1.0) lies at or below the float +0x20
// of self->+0xD8, builds a record (0x08BAC230, 0x08C45F58) whose negated plane goes into a frame vector and whose distance
// 0x08BBBEC4 adds to the fourth float. For each 16-byte item of each 0x200-byte group at owner +0x80 (owner +0x7E groups;
// count = word +0x1FC bits 8-11) whose 0x08C46364 distance from the plane vector is negative, 0x08B01D1C(a, &out, 0, b,
// group, item, record, -1) makes an object (+0x30 = -distance, +0x24/+0x28 = half sums of owner +0x68/+0x64 with self
// +0xC4/+0xC0, +0x2C = owner +0x6C x self +0xC8). A null object returns (out != 0); at the end out gets bit 0 on its half and
// 0x08B012D8(out, a) runs. Returns (out != 0).
GT_FUNCTION(0x08AFE0C4u, func_08AFE0C4, Word, (Game &game, u32 self, u32 first_argument, u32 second_argument)) {
    Frame frame(game, 0xD0u);
    put(game, frame.at(0x80u), first_argument);
    put(game, frame.at(0x84u), second_argument);
    if ((u16_at(game, self + 0xE2u) & 1u) == 0u || s32_at(game, self + 0xD0u) < 0) {
        return 0u;
    }
    const u32 bounds = self + 0x20u;
    const u32 origin = self + 0xB0u;
    put_float(game, frame.at(0x40u), float_at(game, bounds));
    put_float(game, frame.at(0x44u), float_at(game, bounds + 4u));
    put_float(game, frame.at(0x48u), float_at(game, bounds + 8u));
    put_float(game, frame.at(0x4Cu), 1.0f);
    const float plane_distance = func_08C46364(game, origin, frame.at(0x40u));
    if (float_at(game, word(game, self + 0xD8u) + 0x20u) < plane_distance) {
        return 0u;
    }
    const u32 source = func_08BAC230(game, self);
    put(game, frame.at(0x18u), source);
    const u64 record_pair = func_08C45F58(game, frame.at(0x18u), origin);
    const u32 record = static_cast<u32>(record_pair);
    const u32 record_extra = static_cast<u32>(record_pair >> 32);
    const u32 plane_vector = frame.at(0x50u);
    const u32 plane = frame.at(0x60u);
    put(game, frame.at(0x74u), record_extra);
    put(game, frame.at(0x30u), record_extra);
    put(game, frame.at(0x70u), record);
    put(game, frame.at(0x2Cu), record);
    const u32 normal = word(game, record);
    put_float(game, plane, -float_at(game, normal));
    put_float(game, plane + 4u, -float_at(game, normal + 4u));
    put_float(game, plane + 8u, -float_at(game, normal + 8u));
    put_float(game, plane + 0xCu, float_at(game, normal + 0xCu));
    func_08C4624C(game, plane_vector, plane, record_extra);
    put_float(game, plane, float_at(game, origin));
    put_float(game, plane + 4u, float_at(game, origin + 4u));
    put_float(game, plane + 8u, float_at(game, origin + 8u));
    put(game, frame.at(0x14u), origin);
    const float base_offset = float_at(game, frame.at(0x5Cu));
    const float box_distance = func_08BBBEC4(game, plane, bounds);
    const float offset = base_offset + box_distance;
    u32 owner = word(game, self + 0xD8u);
    put(game, frame.at(0x1Cu), 0u);
    put_float(game, frame.at(0x5Cu), offset);
    const u32 cursor = frame.at(0x20u);
    if (u16_at(game, owner + 0x7Eu) != 0u) {
        u32 group_index = 0u;
        u32 group_offset = 0x80u;
        do {
            const u32 group = owner + group_offset;
            const u32 end = group + bit_field(word(game, group + 0x1FCu), 8u, 4u) * 16u;
            put(game, cursor, group);
            if (end != group) {
                u32 item_index = 0u;
                do {
                    const u32 item = func_08C45D84(game, cursor);
                    const float distance = func_08C46364(game, item, plane_vector);
                    if (distance < 0.0f) {
                        const u32 entry = func_08C45D7C(game, cursor);
                        const u64 pair_result = func_08BAE278(game, self, entry);
                        const u32 pair_low = static_cast<u32>(pair_result);
                        const u32 pair_high = static_cast<u32>(pair_result >> 32);
                        put(game, frame.at(0x74u), pair_high);
                        put(game, frame.at(0x28u), pair_high);
                        put(game, frame.at(0x70u), pair_low);
                        put(game, frame.at(0x24u), pair_low);
                        func_08BAC284(game, plane, pair_low, pair_high);
                        put_float(game, frame.at(0x34u), float_at(game, origin));
                        put_float(game, frame.at(0x38u), float_at(game, origin + 4u));
                        put_float(game, frame.at(0x3Cu), float_at(game, origin + 8u));
                        put(game, frame.at(0xCu), frame.at(0x34u));
                        put(game, frame.at(0x10u), origin);
                        put(game, frame.at(0u), 0u);
                        put(game, frame.at(4u), 0u);
                        put(game, frame.at(8u), plane);
                        const u32 object = func_08B01D1C(
                            game, word(game, frame.at(0x80u)), frame.at(0x1Cu), 0u, word(game, frame.at(0x84u)),
                            group_index, item_index, plane, 0xFFFFFFFFu);
                        if (object == 0u) {
                            return word(game, frame.at(0x1Cu)) != 0u ? 1u : 0u;
                        }
                        put_float(game, object + 0x30u, -distance);
                        const u32 body = word(game, self + 0xD8u);
                        put_float(game, object + 0x24u,
                                  psp_mul(float_at(game, body + 0x68u) + float_at(game, self + 0xC4u), 0.5f));
                        put_float(game, object + 0x28u,
                                  psp_mul(float_at(game, body + 0x64u) + float_at(game, self + 0xC0u), 0.5f));
                        const u32 body_again = word(game, self + 0xD8u);
                        put_float(game, object + 0x2Cu,
                                  psp_mul(float_at(game, body_again + 0x6Cu), float_at(game, self + 0xC8u)));
                    }
                    ++item_index;
                    put(game, cursor, word(game, cursor) + 0x10u);
                } while (word(game, cursor) != end);
            }
            owner = word(game, self + 0xD8u);
            ++group_index;
            group_offset += 0x200u;
        } while (static_cast<s32>(group_index) < static_cast<s32>(u16_at(game, owner + 0x7Eu)));
    }
    const u32 out = word(game, frame.at(0x1Cu));
    if (out != 0u) {
        put16(game, out, u16_at(game, out) | 1u);
        func_08B012D8(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x80u)));
    }
    return word(game, frame.at(0x1Cu)) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08AFEA88u, func_08AFEA88, Void, (Game &game, u32 first)) {
    (void)first;
    func_08AFE3F8(game, first, first + 0x5Cu, first);
}

// Copy four words from source to dest, then tail-jump to func_08AFEA88 (all four loads happen before the stores).
GT_FUNCTION(0x08AFEA94u, func_08AFEA94, Void, (Game &game, u32 dest, u32 source)) {
    const u32 w0 = word(game, source);
    const u32 w1 = word(game, source + 4u);
    const u32 w2 = word(game, source + 8u);
    const u32 w3 = word(game, source + 0xCu);
    put(game, dest + 0xCu, w3);
    put(game, dest, w0);
    put(game, dest + 4u, w1);
    put(game, dest + 8u, w2);
    func_08AFEA88(game, dest);
}

// func_08AFEB98(this, vector): this[0x14..0x16] = the three words of `vector`; when the float at block + 0x60 (block = this[0x36]) is 0 the floats this[0x11], this[0x12], this[0x13] are zeroed (v0 = this + 0x44).
// Otherwise f = func_08C45F94(this + 0x5C, block) is stored in the frame, r = func_08C45E18(&frame, this + 0x50) (a pair v0 / v1) is stored too, func_08C464B4(&frame + 0xC, *r.v0) and
// func_08C468E4(this + 0x44, &frame + 0xC, frame[2] = r.v1) finish it. v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the float at block + 0x60 equal to 0 (the `bc1t` lands on the three zero stores, v0 = this + 0x44 from its delay slot).
GT_FUNCTION(0x08AFEB98u, func_08AFEB98, Void, (Game &game, u32 self, u32 vector)) {
    Frame frame(game, 0x50u);
    const u32 w0 = word(game, vector), w2 = word(game, vector + 8u), w1 = word(game, vector + 4u);
    const u32 block = word(game, self + 0xD8u);
    put(game, self + 0x50u, w0);
    put(game, self + 0x54u, w1);
    put(game, self + 0x58u, w2);
    if (float_at(game, block + 0x60u) == 0.0f) {
        put_float(game, self + 0x44u, 0.0f);
        put_float(game, self + 0x4Cu, 0.0f);
        put_float(game, self + 0x48u, 0.0f);
        return;
    }
    const u32 first = func_08C45F94(game, self + 0x5Cu);
    put(game, frame.at(0u), first);
    const u64 second = func_08C45E18(game, frame.at(0u), self + 0x50u);
    put(game, frame.at(8u), static_cast<u32>(second >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(second));
    put(game, frame.at(0x34u), static_cast<u32>(second >> 32));
    put(game, frame.at(4u), static_cast<u32>(second));
    func_08C464B4(game, frame.at(0xCu), word(game, static_cast<u32>(second)));
    func_08C468E4(game, self + 0x44u, frame.at(0xCu), word(game, frame.at(8u)));
}

// (object, rows, index, source, t0, position): composes the source's inverse rotation with the object's (a quaternion
// product), writes the transformed rows of block `index` (0x200 bytes each) to `rows`, and copies 3 words to `position` if not null.
GT_FUNCTION(0x08AFF7E0u, func_08AFF7E0, Void, (Game &game, u32 object, u32 rows, u32 index, u32 source, u32 field_t0, u32 position)) {
    Frame frame(game, 0xE0u);
    const u32 block_offset = (index << 9) + 0x80u;

    const u32 rotation = func_08BAC230(game, source);
    put(game, frame.at(0u), rotation);
    put_float(game, frame.at(0x3Cu), -float_at(game, rotation));
    put_float(game, frame.at(0x40u), -float_at(game, rotation + 4u));
    put_float(game, frame.at(0x44u), -float_at(game, rotation + 8u));
    put(game, frame.at(0x48u), word(game, rotation + 0xCu));

    const u64 offset = func_08BAC270(game, object + 0x20u, field_t0);
    const u32 offset_low = static_cast<u32>(offset);
    const u32 offset_high = static_cast<u32>(offset >> 32);
    put(game, frame.at(0x20u), offset_low);
    put(game, frame.at(0x24u), offset_high);
    put(game, frame.at(0xA0u), offset_low);
    put(game, frame.at(0xA4u), offset_high);

    const u64 turned = func_08BAC25C(game, frame.at(0x3Cu), frame.at(0x20u));
    const u32 turned_low = static_cast<u32>(turned);
    const u32 turned_high = static_cast<u32>(turned >> 32);
    put(game, frame.at(0x28u), turned_low);
    put(game, frame.at(0x2Cu), turned_high);
    put(game, frame.at(0xA0u), turned_low);
    put(game, frame.at(0xA4u), turned_high);

    func_08BAC428(game, frame.at(0x4Cu), word(game, turned_high), word(game, turned_high + 4u));
    func_08BAC284(game, frame.at(0x30u), word(game, frame.at(0x28u)), frame.at(0x4Cu));

    const u64 operands = func_08BAC248(game, frame.at(0x3Cu), object);
    const u32 operands_low = static_cast<u32>(operands);
    const u32 operands_high = static_cast<u32>(operands >> 32);
    put(game, frame.at(0x10u), operands_low);
    put(game, frame.at(0x14u), operands_high);
    put(game, frame.at(0xA0u), operands_low);
    put(game, frame.at(0xA4u), operands_high);

    const u64 factors = func_08C45E94(game, frame.at(0x10u), frame.at(0x30u));
    const u32 factors_low = static_cast<u32>(factors);
    const u32 factors_high = static_cast<u32>(factors >> 32);
    put(game, frame.at(0xA0u), factors_low);
    put(game, frame.at(0xA4u), factors_high);
    put(game, frame.at(0x18u), factors_low);
    put(game, frame.at(0x1Cu), factors_high);

    const u32 right = word(game, factors_low + 4u);
    const u32 left = word(game, factors_low);
    const float right_w = float_at(game, right + 0xCu), left_w = float_at(game, left + 0xCu);
    const float left_x = float_at(game, left), left_y = float_at(game, left + 4u), left_z = float_at(game, left + 8u);
    const float right_x = float_at(game, right), right_y = float_at(game, right + 4u), right_z = float_at(game, right + 8u);

    const float product_w = psp_mul(left_w, right_w) - psp_mul(left_x, right_x) - psp_mul(left_y, right_y) - psp_mul(left_z, right_z);
    const float product_x = psp_mul(left_y, right_z) - psp_mul(left_z, right_y) + psp_mul(left_x, right_w) + psp_mul(left_w, right_x);
    const float product_y = psp_mul(left_z, right_x) - psp_mul(left_x, right_z) + psp_mul(left_y, right_w) + psp_mul(left_w, right_y);
    const float product_z = psp_mul(left_x, right_y) - psp_mul(left_y, right_x) + psp_mul(left_z, right_w) + psp_mul(left_w, right_z);

    put_float(game, frame.at(0x4Cu), product_x);
    put_float(game, frame.at(0x58u), product_w);
    put_float(game, frame.at(0x50u), product_y);
    put_float(game, frame.at(0x54u), product_z);
    func_08C46184(game, frame.at(0x5Cu), frame.at(0x4Cu), factors_high);

    const u32 block = word(game, object + 0xD8u) + block_offset;
    const u32 size = word(game, block + 0x1FCu) & 0xF0u;
    const u32 end = block + size;
    if (end != block) {
        put(game, frame.at(4u), block);
        u32 last;
        do {
            const u32 entry = func_08C45D84(game, frame.at(4u));
            const u64 result = func_08C45F1C(game, frame.at(0x5Cu), entry);
            const u32 result_low = static_cast<u32>(result);
            const u32 result_high = static_cast<u32>(result >> 32);
            put(game, frame.at(8u), result_low);
            put(game, frame.at(0xCu), result_high);
            const u32 out = rows;
            rows += 0x10u;
            put(game, frame.at(0xA0u), result_low);
            put(game, frame.at(0xA4u), result_high);
            func_08C46A5C(game, out, word(game, frame.at(8u)), word(game, frame.at(0xCu)));
            last = word(game, frame.at(4u)) + 0x10u;
            put(game, frame.at(4u), last);
        } while (end != last);
    }
    if (position != 0u) {
        const u32 pos_y = word(game, frame.at(0x34u));
        const u32 pos_z = word(game, frame.at(0x38u));
        const u32 pos_x = word(game, frame.at(0x30u));
        put(game, position + 4u, pos_y);
        put(game, position, pos_x);
        put(game, position + 8u, pos_z);
    }
}

// 0x08AFFECC (a0 = the node): when bit 0 of the halfword at +0xE2 is clear, nothing happens and v0 is that zero bit.
// Otherwise:
//  - the quaternion at +0xB0 gives w = *(node + 0xB4). With w >= 1.0 the rotation vector is the identity (0, 0, 0, 1);
//    below 1.0 it is cos/sin of the half angle (sqrt of the (1±w)/2 halves) fed through 0x08BDCC84/0x08BDCC98/0x08BDCCA0:
//    the axis (0, 1, 0) rotated, passed through 0x08BAE2B0 (dest = frame + 0x74, source = *(*(*(result))) shuffled into
//    frame + 0x68, and *(*(result)) as the third argument), then 0x08BBBEF8 / 0x08BBBECC combine it with frame + 0x34 into
//    frame + 0x50; frame + 0x80 gets those three floats and the half-angle cosine at +0x8C.
//  - 0x08BAC248(frame + 0x80, node) hands back two quaternions; their Hamilton product (w last: +0xC) is stored at node
//    +0, +4, +8, +0xC. Each product component follows the asm's own mul/sub/add order — the sums are not reassociated.
//  - then every child of the object at *(node + 0xD8) (its halfword +0x7E of them, 0x200 apart from +0x80) goes through
//    0x08B03124, and the child with the smallest float at +4 is kept (v1 is the previous pick; the `bc1fl` keeps it when
//    the new +4 is not smaller).
//  - 0x08C45D7C(&pick) → 0x08BAE278(node, ·) → 0x08BAC284(frame + 0x44, ·) → 0x08BDCCB8(node + 0x20, frame + 0x44) →
//    0x08BAE2FC(frame + 0x68, ·, ·, ·, node + 0xB0 on the stack) → 0x08BBBEC4(frame + 0x68, frame + 0x74), and the
//    scalar ((dot + *(node + 0xBC)) / *(node + 0xB4)) is subtracted from +0x24 before 0x08AFFCF4(node), whose v0 is
//    returned.
GT_FUNCTION(0x08AFFECCu, func_08AFFECC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xD0u);
    const u32 flag = u16_at(game, self + 0xE2u) & 1u;
    if (flag == 0u) {
        return;
    }

    const u32 node = self + 0xB0u;
    const u32 s5 = frame.at(0x74u);
    const u32 s4 = frame.at(0x68u);
    const float one = 1.0f;
    const float half = 0.5f;
    float sin_half = 0.0f;
    float cos_half = float_at(game, node + 4u);
    if (one <= cos_half) {
        put_float(game, frame.at(0x8Cu), one);
        put(game, frame.at(0x88u), 0u);
        put(game, frame.at(0x84u), 0u);
        put(game, frame.at(0x80u), 0u);
    } else {
        sin_half = hot::psp_mul(one - cos_half, half);
        cos_half = hot::psp_mul(cos_half + one, half);
        put_float(game, frame.at(0x3Cu), one);
        put(game, frame.at(0x38u), 0u);
        put(game, frame.at(0x40u), 0u);
        sin_half = std::sqrt(sin_half);
        cos_half = std::sqrt(cos_half);

        put(game, frame.at(0x04u), node);
        const u64 axis = func_08BDCC84(game, frame.at(0x38u), frame.at(0x04u));
        put(game, frame.at(0x2Cu), static_cast<u32>(axis >> 32));
        put(game, frame.at(0x94u), static_cast<u32>(axis >> 32));
        put(game, frame.at(0x28u), static_cast<u32>(axis));
        put(game, frame.at(0x90u), static_cast<u32>(axis));
        const u32 turned = func_08BDCC98(game, frame.at(0x28u));
        put(game, frame.at(0x08u), turned);
        const u64 scaled = func_08BDCCA0(game, frame.at(0x08u), sin_half);

        const u32 holder = word(game, static_cast<u32>(scaled));
        const u32 vector = word(game, holder + 4u);
        const u32 source = word(game, vector);
        put(game, frame.at(0x34u), static_cast<u32>(scaled >> 32));
        put_float(game, frame.at(0x68u), float_at(game, source));
        put_float(game, frame.at(0x6Cu), float_at(game, source + 4u));
        put_float(game, frame.at(0x70u), float_at(game, source + 8u));
        func_08BAE2B0(game, s5, word(game, holder), s4);
        func_08BBBEF8(game, frame.at(0x5Cu), s5);
        func_08BBBECC(game, frame.at(0x50u), frame.at(0x5Cu), frame.at(0x34u));
        put_float(game, frame.at(0x8Cu), cos_half);
        put_float(game, frame.at(0x80u), float_at(game, frame.at(0x50u)));
        put_float(game, frame.at(0x84u), float_at(game, frame.at(0x54u)));
        put_float(game, frame.at(0x88u), float_at(game, frame.at(0x58u)));
    }

    const u64 combined = func_08BAC248(game, frame.at(0x80u), self);
    put(game, frame.at(0x90u), static_cast<u32>(combined));
    put(game, frame.at(0x94u), static_cast<u32>(combined >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(combined));
    put(game, frame.at(0x24u), static_cast<u32>(combined >> 32));

    // The Hamilton product of the two quaternions the engine returned, one temporary per `mul.s` / `add.s` / `sub.s`
    // of the asm and in its order: qx = +0, qy = +4, qz = +8, qw = +0xC.
    const u32 first = static_cast<u32>(combined);
    const u32 second = static_cast<u32>(combined >> 32);
    const float ax = float_at(game, first);
    const float ay = float_at(game, first + 4u);
    const float az = float_at(game, first + 8u);
    const float aw = float_at(game, first + 0xCu);
    const float bx = float_at(game, second);
    const float by = float_at(game, second + 4u);
    const float bz = float_at(game, second + 8u);
    const float bw = float_at(game, second + 0xCu);

    float qw = hot::psp_mul(aw, bw);        // f3
    float t15 = hot::psp_mul(ax, bx);
    float t14 = hot::psp_mul(az, by);
    float qy = hot::psp_mul(az, bx);        // f1
    float t10 = hot::psp_mul(ax, bz);
    float qz = hot::psp_mul(ax, by);        // f0
    float t11 = hot::psp_mul(ay, bx);
    float qx = hot::psp_mul(ay, bz);        // f2
    qy = qy - t10;
    float t4 = hot::psp_mul(ax, bw);
    t10 = hot::psp_mul(ay, by);
    qx = qx - t14;
    const float t5 = hot::psp_mul(ay, bw);
    qw = qw - t15;
    const float t6 = hot::psp_mul(az, bw);
    qz = qz - t11;
    const float t8 = hot::psp_mul(aw, bx);
    const float t9 = hot::psp_mul(aw, by);
    qw = qw - t10;
    qx = qx + t4;
    qy = qy + t5;
    qz = qz + t6;
    const float t7 = hot::psp_mul(az, bz);
    const float t13 = hot::psp_mul(aw, bz);
    qx = qx + t8;
    qy = qy + t9;
    qw = qw - t7;
    qz = qz + t13;

    put_float(game, self, qx);
    put_float(game, self + 4u, qy);
    put_float(game, self + 8u, qz);
    put_float(game, self + 0xCu, qw);

    // The children: 0x08B03124 returns one per 0x200 stride from *(self + 0xD8) + 0x80; the smallest float at +4 wins
    // (a `bc1fl`, so the previous pick survives exactly when the new one's +4 is not smaller). The pick is kept in the
    // frame's +0xC word because 0x08C45D7C is handed its address.
    put(game, frame.at(0x0Cu), 0u);
    u32 index = 0u;
    while (index < u16_at(game, word(game, self + 0xD8u) + 0x7Eu)) {
        const u32 entry = func_08B03124(game, word(game, self + 0xD8u) + 0x80u + 0x200u * index);
        const u32 previous = word(game, frame.at(0x0Cu));
        if (previous == 0u || float_at(game, entry + 4u) < float_at(game, previous + 4u)) {
            put(game, frame.at(0x0Cu), entry);
        }
        ++index;
    }

    const u32 ranked = func_08C45D7C(game, frame.at(0x0Cu));
    const u64 engine = func_08BAE278(game, self, ranked);
    put(game, frame.at(0x90u), static_cast<u32>(engine));
    put(game, frame.at(0x94u), static_cast<u32>(engine >> 32));
    put(game, frame.at(0x18u), static_cast<u32>(engine));
    put(game, frame.at(0x1Cu), static_cast<u32>(engine >> 32));
    func_08BAC284(game, frame.at(0x44u), static_cast<u32>(engine), static_cast<u32>(engine >> 32));
    const u64 placed = func_08BDCCB8(game, self + 0x20u, frame.at(0x44u));
    put(game, frame.at(0x90u), static_cast<u32>(placed));
    put(game, frame.at(0x94u), static_cast<u32>(placed >> 32));
    put(game, frame.at(0x10u), static_cast<u32>(placed));
    put(game, frame.at(0x14u), static_cast<u32>(placed >> 32));
    put(game, frame.at(0u), node);
    func_08BAE2FC(game, s4, static_cast<u32>(placed), static_cast<u32>(placed >> 32));

    const u32 target = word(game, frame.at(0u));
    put_float(game, frame.at(0x78u), float_at(game, target + 4u));
    put_float(game, frame.at(0x7Cu), float_at(game, target + 8u));
    put_float(game, frame.at(0x74u), float_at(game, target));
    const float dot = func_08BBBEC4(game, s4, s5);
    const float scale = dot + float_at(game, node + 0xCu);
    const float amount = scale / float_at(game, node + 4u);
    put_float(game, self + 0x24u, float_at(game, self + 0x24u) - amount);
    func_08AFFCF4(game, self);
}

} // namespace gt::game
