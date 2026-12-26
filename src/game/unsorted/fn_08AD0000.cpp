// Functions from 08AD0000 on, in address order.
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08AD0018(this): +0x60 = 0, then func_08AC0030(this) (tail call).
GT_FUNCTION(0x08AD0018u, func_08AD0018, Void, (Game &game, u32 a0)) {
    put(game, a0 + 96u, 0u);
    func_08AC0030(game, a0);
}

GT_FUNCTION(0x08AD0020u, func_08AD0020, Void, (Game &)) {
}

// Virtual call through slot +0x54 with the word at a1+4.
GT_FUNCTION(0x08AD0038u, func_08AD0038, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x54u);
    const u32 argument_value = word(game, a1 + 0x4u);
    low_word_before(game, vtable);
    return call_address(game, method, {a0, argument_value}).v0;
}

GT_FUNCTION(0x08AD0048u, func_08AD0048, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0050u, func_08AD0050, Void, (Game &)) {
}

// func_08AD0058(this): counts a request (+0x60, under func_08B34888 / func_08B34B24 on this + 4); the first
// two go to func_08ABFAB8(this), from the fifth on to func_08ABFB14(this).
GT_FUNCTION(0x08AD0058u, func_08AD0058, Void, (Game &game, u32 self)) {
    u32 count;
    bool late = false;
    {
        Frame frame(game, 0x10u);
        (void)func_08B34888(game, self + 0x4u);
        count = word(game, self + 0x60u);
        if (count != 0u) {
            late = static_cast<s32>(count + 1u) >= 5;
            put(game, self + 0x60u, count + 1u);
        }
        func_08B34B24(game, self + 0x4u);
    }
    if (static_cast<s32>(count) < 2) func_08ABFAB8(game, self);
    else if (late) func_08ABFB14(game, self);
}

// func_08AD023C(this): constructor — base func_08ABFD0C(this, 0x08D77204, 0x08D771D0), vtable 0x08CD6B88,
// +0x60 = 0.
GT_FUNCTION(0x08AD023Cu, func_08AD023C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08ABFD0C(game, self, 0x08D77204u, 0x08D771D0u);
    }
    put(game, self, 0x08CD6B88u);
    put(game, self + 96u, 0u);
}

// func_08AD0280(this): func_08B34888(this + 4), the word +0x60 = 1 when it was 0, then func_08B34B24(this + 4)
// (tail call).
GT_FUNCTION(0x08AD0280u, func_08AD0280, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B34888(game, self + 4u);
        if (word(game, self + 96u) == 0u) put(game, self + 96u, 1u);
    }
    func_08B34B24(game, self + 4u);
}

// func_08AD02C8(this, t): unless a request is pending (+0x60, read under the lock at +0x4), virtual +0x48,
// +0x44 and then +0x0 (when +0x5D is set) or +0x28, with t.
GT_FUNCTION(0x08AD02C8u, func_08AD02C8, Void, (Game &game, u32 self, float t)) {
    {
        Frame frame(game, 0x20u);
        (void)func_08B34888(game, self + 0x4u);
        const u32 pending = word(game, self + 96u);
        (void)func_08B34B24(game, self + 0x4u);
        call_pointer(game, word(game, word(game, self) + 0x48u), {self});
        if (pending != 0u) return;
        call_address(game, word(game, word(game, self) + 0x44u), {self});
    }
    call_address(game, word(game, word(game, self) + (u8_at(game, self + 93u) != 0u ? 0x0u : 0x28u)), {self}, {t});
}

// func_08AD039C(this) -> the virtual +0x50 (this, &{the table at 0x08CD6BE8, func_08AFAA04(),
// func_08AFAA1C()}).
GT_FUNCTION(0x08AD039Cu, func_08AD039C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0x08CD6BE8u);
    put(game, frame.at(4u), func_08AFAA04(game));
    put(game, frame.at(8u), func_08AFAA1C(game));
    return call_pointer(game, word(game, word(game, self) + 0x50u), {self, frame.at(0u)}).v0;
}

// 0x08AD03EC (a0 = this): the object's fields are set (-2 at +0, flags at +4..+F, 4.0f at +0x42C, zeros in between),
// 0x08B2DE38(sp, 0x20, 1) and 0x08B37640(this+0x11, 0x08CB49E0, sp) run, then 0x08CB4A00..+4 is copied to this+0x211
// and the byte at 0x08CB4A04 to this+0x215; v0 = the word at 0x08CB4A00.
GT_FUNCTION(0x08AD03ECu, func_08AD03EC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0xFFFFFFFEu);
    put(game, self + 0x428u, 1u);
    put(game, self + 0x420u, 1u);
    put(game, self + 0x424u, 1u);
    put8(game, self + 0x10u, 1u);
    put(game, self + 0x42Cu, 0x40800000u);
    put8(game, self + 0xCu, 1u);
    put(game, self + 0x8u, 0x20u);
    put8(game, self + 0x4u, 0u);
    put8(game, self + 0x6u, 0u);
    put8(game, self + 0xDu, 0u);
    put8(game, self + 0xEu, 0u);
    put8(game, self + 0xFu, 0u);
    put(game, self + 0x414u, 0u);
    put(game, self + 0x418u, 0u);
    put(game, self + 0x41Cu, 0u);
    put(game, self + 0x430u, 0u);
    func_08B2DE38(game, frame.at(0u), 0x20u);
    gt_libc_sprintf(game, self + 0x11u, 0x08CB49E0u, frame.at(0u));
    for (u32 i = 0; i < 4u; ++i) put8(game, self + 0x211u + i, u8_at(game, 0x08CB4A00u + i));
    put8(game, self + 0x215u, u8_at(game, 0x08CB4A04u));
    return word(game, 0x08CB4A00u);
}

GT_FUNCTION(0x08AD056Cu, func_08AD056C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0574u, func_08AD0574, Void, (Game &)) {
}

GT_FUNCTION(0x08AD057Cu, func_08AD057C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0584u, func_08AD0584, Void, (Game &)) {
}

// Advances the cursor of a sprite-sheet animation.
GT_FUNCTION(0x08AD058Cu, func_08AD058C, Void, (Game &game, u32 self)) {
    const u32 ticks = word(game, self) + 1u;
    const bool waiting = static_cast<s32>(ticks) < static_cast<s32>(word(game, self + 0x8u));
    put(game, self, ticks);
    if (waiting) return;
    const u32 columns = word(game, self + 0x420u);
    const u32 column = word(game, self + 0x418u);
    put(game, self, 0xFFFFFFFEu);
    if (static_cast<s32>(column) < static_cast<s32>(columns - 1u)) {
        put(game, self + 0x418u, column + 1u);
        return;
    }
    const u32 rows = word(game, self + 0x424u);
    const u32 row = word(game, self + 0x41Cu);
    if (static_cast<s32>(row) < static_cast<s32>(rows - 1u)) {
        put(game, self + 0x41Cu, row + 1u);
        put(game, self + 0x418u, 0u);
        return;
    }
    put8(game, self + 0x4u, 0u);
    put(game, self + 0x41Cu, 0u);
    put(game, self + 0x418u, 0u);
}

// Progress ratio: count / total when the flag is set, else 1 (0 for a negative count with the flag).
GT_FUNCTION(0x08AD0608u, func_08AD0608, Float, (Game &game, u32 self)) {
    const s32 count = static_cast<s32>(word(game, self));
    float result = 0.0f;
    if (count < 0) {
        if (u8_at(game, self + 0xCu) == 0u) result = 1.0f;
    } else {
        result = 1.0f;
        if (u8_at(game, self + 0xCu) != 0u)
            result = static_cast<float>(count) / static_cast<float>(static_cast<s32>(word(game, self + 8u)));
    }
    return result;
}

// func_0889362C with other constants:
GT_FUNCTION(0x08AD0660u, func_08AD0660, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x0u, 4294967294u);
    return 4294967294u;
}

GT_FUNCTION(0x08AD066Cu, func_08AD066C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B7BB6C(game, a0 + 0x11u, a1);
}

GT_FUNCTION(0x08AD0674u, func_08AD0674, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B7BB6C(game, a0 + 0x211u, a1);
}

GT_FUNCTION(0x08AD067Cu, func_08AD067C, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 1060u, first);
    put(game, self + 1056u, second);
}

GT_FUNCTION(0x08AD0688u, func_08AD0688, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0690u, func_08AD0690, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0698u, func_08AD0698, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06A0u, func_08AD06A0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06A8u, func_08AD06A8, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08AD06B0u, func_08AD06B0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06B8u, func_08AD06B8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06C0u, func_08AD06C0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06C8u, func_08AD06C8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06D0u, func_08AD06D0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06D8u, func_08AD06D8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06E0u, func_08AD06E0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06E8u, func_08AD06E8, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06F0u, func_08AD06F0, Void, (Game &)) {
}

GT_FUNCTION(0x08AD06F8u, func_08AD06F8, Void, (Game &)) {
}

// 0x08AD07EC: func_08B0CC04(this + 0x248), clears +0x360/+0x364, tail func_08B1A5B4(this + 0x368).
GT_FUNCTION(0x08AD07ECu, func_08AD07EC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0CC04(game, self + 0x248u);
    put(game, self + 0x360u, 0u);
    put(game, self + 0x364u, 0u);
    frame.close();
    func_08B1A5B4(game, self + 0x368u);
}

GT_FUNCTION(0x08AD0820u, func_08AD0820, Void, (Game &game)) {
    func_08B2ECE0(game);
}

GT_FUNCTION(0x08AD0828u, func_08AD0828, Void, (Game &game)) {
    func_08B2ECE8(game);
}

// 0x08AD0830: lui a0, 0x9; j 0x08B3252C; addiu a0, a0, -0x3390 -> a0 = 0x08D69170.
GT_FUNCTION(0x08AD0830u, func_08AD0830, Void, (Game &game)) {
    func_08B3252C(game, 0x08D69170u);
}

GT_FUNCTION(0x08AD08A4u, func_08AD08A4, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08B2F060(game);
    }
    const u32 object = word(game, 0x08CFFAACu);
    const u32 table = word(game, object);
    call_address(game, word(game, table + 0x20u), {object});
}

GT_FUNCTION(0x08AD08D0u, func_08AD08D0, Void, (Game &)) {
}

// 0x08AD08D8: func_08B1A8D4(a0) and then func_08B1AB08(a0) run under a 0x10 frame; v0 = 0.
GT_FUNCTION(0x08AD08D8u, func_08AD08D8, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08B1A8D4(game);
        func_08B1AB08(game);
    }
    return 0u;
}

// ---- 0x08AD0900: 0x08B1A8BC(0x08AD093C); 0x08B2ECAC(0x08CB4A18, 0x08AD08D8, 0); tail 0x08C7A8C0(that). ----
GT_FUNCTION(0x08AD0900u, func_08AD0900, Void, (Game &game)) {
    u32 handle;
    {
        Frame frame(game, 0x10u);
        func_08B1A8BC(game, 0x08AD093Cu);
        handle = func_08B2ECAC(game, 0x08CB4A18u, 0x08AD08D8u, 0u);
    }
    call_address(game, 0x08C7A8C0u, {handle});
}

// ---- 0x08AD093C ---- Final shutdown: tears things down, then keeps calling 0x08C7A8B8 for ever.
GT_FUNCTION(0x08AD093Cu, func_08AD093C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B2E0B0(game);
    const u32 handle = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, handle);
    for (;;) (void)call_address(game, 0x08C7A8B8u, {});
}

// 0x08AD096C: j 0x08B2E9F8; nop
GT_FUNCTION(0x08AD096Cu, func_08AD096C, Void, (Game &game)) {
    func_08B2E9F8(game);
}

GT_FUNCTION(0x08AD0974u, func_08AD0974, Void, (Game &game)) {
    func_08B2E98C(game);
}

GT_FUNCTION(0x08AD097Cu, func_08AD097C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD40BC(game, self);
    put(game, self, 0x08CD6BF8u);
    return 0x08CD6BF8u;
}

GT_FUNCTION(0x08AD09ACu, func_08AD09AC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD40BC(game, self);
    put(game, self, 0x08CD6BF8u);
}

GT_FUNCTION(0x08AD09DCu, func_08AD09DC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6BF8u);
    func_08AD414C(game, self);
}

GT_FUNCTION(0x08AD09ECu, func_08AD09EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6BF8u);
    func_08AD414C(game, self);
}

GT_FUNCTION(0x08AD09FCu, func_08AD09FC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6BF8u);
    {
        Frame frame(game, 0x10u);
        func_08AD414C(game, self);
    }
    func_08B64654(game, self);
}

// Draws the highlight of the entry selected by the object's index: a tinted quad over its picture.
GT_FUNCTION(0x08AD0A30u, func_08AD0A30, Void, (Game &game, u32 self)) {
    const Frame frame(game, 0x10u);
    func_08B581F4(game, 0.0f, 0.0f, 0.0f, 1.0f);
    func_08B58218(game, 2u);
    const u32 index = word(game, self + 0x68u);
    if (index >= 8u) return;
    const u32 entry = word(game, (index << 2u) + self + 0x74u);
    if (entry == 0u) return;
    if (func_08AF6CE8(game, entry) == 0u) return;
    func_08AF6CE0(game, word(game, entry + 0x18u));
    func_08B56A00(game, 1u);
    func_08B569A0(game);
    func_08B56510(game);
    func_08B55EF4(game, -240.0f, 240.0f, -136.0f, 136.0f, -1.0f, 1.0f);
    func_08B56A00(game, 0u);
    func_08B569A0(game);
    func_08B56510(game);
    func_08B54FB8(game, 0x6Au);
    func_08B54FB8(game, 0x70u);
    func_08B54FB8(game, 0x6Fu);
    func_08B54FB8(game, 0x6Cu);
    func_08B58874(game, 0x8002u);
    func_08B58874(game, 2u);
    func_08B58444(game, 0x302u, 0x303u);
    if (s8_at(game, 0x08D404A0u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D404A0u)) != 0u) {
            put_float(game, 0x08CDFB10u + 0x1Cu, -136.0f);
            put_float(game, 0x08CDFB10u + 0x8u, -240.0f);
            put_float(game, 0x08CDFB10u + 0xCu, -136.0f);
            put_float(game, 0x08CDFB10u, -240.0f);
            func_08B64494(game, 0x08D404A0u);
        }
    }
    func_08B59838(game);
    func_08B53978(game, 4u, 0x08C907B0u, 4u, 0x08CDFB10u, 0x08C90790u, 0x08C90750u, float_at(game, self + 0x6Cu));
    func_08B56A00(game, 1u);
    func_08B56940(game);
    func_08B56A00(game, 0u);
    func_08B56940(game);
}

// func_08AD0C10(this): under the lock +0x4, the eight slots +0x74.. are emptied, each object closed
// (func_08AF75A0) and freed (func_08B35254).
GT_FUNCTION(0x08AD0C10u, func_08AD0C10, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        (void)func_08B34888(game, self + 4u);
        for (u32 k = 0u; k < 8u; ++k) {
            const u32 slot = self + 116u + 4u * k;
            const u32 object = word(game, slot);
            put(game, slot, 0u);
            if (object == 0u) continue;
            (void)func_08AF75A0(game, object);
            (void)gt_libc_free(game, object);
        }
    }
    func_08B34B24(game, self + 4u);
}

// func_08AD0FAC with other constants:
GT_FUNCTION(0x08AD0F80u, func_08AD0F80, Void, (Game &game, u32 self)) {
    const u32 one = bits_of(1.0f);
    put(game, self + 0x1Cu, one);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, one);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, one);
    put(game, self + 0x14u, one);
    put(game, self + 0x18u, one);
}

// 0x08AD0FAC: write 1.0f at +0x1C/+0x08/+0x10/+0x14/+0x18 and 0 at +0x00/+0x04/+0x0C.
GT_FUNCTION(0x08AD0FACu, func_08AD0FAC, Void, (Game &game, u32 self)) {
    const u32 one = bits_of(1.0f);
    put(game, self + 0x1Cu, one);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, one);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, one);
    put(game, self + 0x14u, one);
    put(game, self + 0x18u, one);
}

// 0x08AD0FD8 (a0 = a vector of three floats, a1 = three signed bytes): the bytes become floats at +0 / +4 / +8, the
// magnitude 0x08B4A720 answers (a1 is the third byte by then) is square-rooted, and the function ends in 0x08B4A5E8 with
// f12 = 1 / sqrt and a0 = the vector.
GT_FUNCTION(0x08AD0FD8u, func_08AD0FD8, Void, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const s32 x = s8_at(game, source);
    const s32 y = s8_at(game, source + 1u);
    const s32 z = s8_at(game, source + 2u);
    put_float(game, out, static_cast<float>(x));
    put_float(game, out + 4u, static_cast<float>(y));
    put_float(game, out + 8u, static_cast<float>(z));
    const float result = func_08B4A720(game, out);
    const float next_f0 = 1.0f / std::sqrt(result);
    frame.close();
    func_08B4A5E8(game, out, next_f0);
}

// func_08AD10F4(this, x): func_08B4BA68(x, this + 0x4C, &{0, 0, -1}) and (x, this + 0x58, &{0, 1, 0}).
GT_FUNCTION(0x08AD10F4u, func_08AD10F4, Void, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0x8u), std::bit_cast<u32>(-1.0f));
    put(game, frame.at(0x10u), std::bit_cast<u32>(1.0f));
    for (const u32 offset : {0x0u, 0x4u, 0xCu, 0x14u}) put(game, frame.at(offset), 0u);
    (void)func_08B4BA68(game, x, self + 0x4Cu, frame.at(0u));
    func_08B4BA68(game, x, self + 0x58u, frame.at(0xCu));
}

GT_FUNCTION(0x08AD11C4u, func_08AD11C4, Void, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = float_at(game, a0 + 4u);
    kept_f1 = float_at(game, a0 + 0x18u);
    if (!(kept_f0 < kept_f1)) kept_f0 = kept_f1;
    put(game, a0 + 4u, bits_of(kept_f0));
}

GT_FUNCTION(0x08AD1518u, func_08AD1518, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08B4ACE0(game, a1, (a0), a2);
}

// func_08AD1528(this): func_08B4E648(this + 0x40), then func_08B4E734(this, entry i (80 bytes) at
// +0x80), i the word at +0x1C0.
GT_FUNCTION(0x08AD1528u, func_08AD1528, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B4E648(game, self + 0x40u);
    }
    const u32 i = word(game, self + 0x1C0u);
    func_08B4E734(game, self, self + i * 80u + 0x80u);
}

// 0x08AD156C (a0 = the object): the object holds at most four records of 80 bytes from +0x80. When the count at
// +0x1C0 is below four it is incremented (the store sits in the call's delay slot), 0x08B4E734(new, previous) runs on
// the two records and the three floats at +0x40 / +0x44 / +0x48 are copied to the new one; v0 = the new record + 0x40.
// A full object changes nothing and answers the new record's offset instead (the `addiu` the test leaves in v0).
GT_FUNCTION(0x08AD156Cu, func_08AD156C, Word, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x10u);
    const s32 count = static_cast<s32>(word(game, self + 0x1C0u));
    const u32 next_offset = static_cast<u32>(count + 1) * 80u + 0x80u;
    const u32 next = self + next_offset;
    const u32 previous = self + static_cast<u32>(count) * 80u + 0x80u;
    if (count >= 4) return next_offset;
    put(game, self + 0x1C0u, static_cast<u32>(count + 1));
    func_08B4E734(game, next, previous);
    const u32 source_fields = previous + 0x40u;
    const u32 target_fields = next + 0x40u;
    put_float(game, target_fields, float_at(game, source_fields));
    put_float(game, target_fields + 0x4u, float_at(game, source_fields + 0x4u));
    put_float(game, target_fields + 0x8u, float_at(game, source_fields + 0x8u));
    return target_fields;
}

// func_08AD1660(this): entry i (80 bytes) at +0x80: func_08B4E648, clears its +0x40 triple, then
// func_08B4E734(this, this + 0x40).
GT_FUNCTION(0x08AD1660u, func_08AD1660, Void, (Game &game, u32 self)) {
    const u32 entry = self + word(game, self + 0x1C0u) * 80u + 0x80u;
    {
        Frame frame(game, 0x10u);
        (void)func_08B4E648(game, entry);
    }
    put(game, entry + 0x40u, 0u);
    put(game, entry + 0x48u, 0u);
    put(game, entry + 0x44u, 0u);
    func_08B4E734(game, self, self + 0x40u);
}

GT_FUNCTION(0x08AD16C0u, func_08AD16C0, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object + 0x1C0u, 0u);
        func_08AD1528(game, object);
    }
    func_08AD1660(game, object);
}

// func_08AD1740(this, x, y, z): transforms (x, y, z) by the current entry (func_08B4A774), then
// func_08B4AA34(its +0x40, its +0x40, &result).
GT_FUNCTION(0x08AD1740u, func_08AD1740, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    const u32 entry = self + word(game, self + 0x1C0u) * 80u + 0x80u;
    Frame frame(game, 0x30u);
    put(game, frame.at(12u), std::bit_cast<u32>(f0));
    put(game, frame.at(16u), std::bit_cast<u32>(f1));
    put(game, frame.at(20u), std::bit_cast<u32>(f2));
    put(game, frame.at(24u), 0u);
      // what the original has in v0; both callees can leave it alone
    func_08B4A774(game, frame.at(12u), entry, frame.at(12u));
    for (u32 i = 0; i < 3u; ++i) put(game, frame.at(4u * i), word(game, frame.at(12u + 4u * i)));
    func_08B4AA34(game, entry + 0x40u, entry + 0x40u, frame.at(0u));
}

// Drops one entry of the 80-byte record list and passes the freed slot on.
GT_FUNCTION(0x08AD1960u, func_08AD1960, Void, (Game &game, u32 self)) {
    s32 count = static_cast<s32>(word(game, self + 0x1C0u));
    if (count > 0) {
        --count;
        put(game, self + 0x1C0u, static_cast<u32>(count));
    }
    const u32 index = static_cast<u32>(count);
    func_08B4E994(game, self, self + 0x40u, self + (index << 4) + (index << 6) + 0x80u);
}

// func_08AD1990(this, x, y, z): the current entry's matrix (80-byte entries at +0x80, index +0x1C0) set
// to the translation (x, y, z), then func_08B4E994(this, this + 0x40, that matrix).
GT_FUNCTION(0x08AD1990u, func_08AD1990, Void, (Game &game, u32 self, float x, float y, float z)) {
    Frame frame(game, 0x50u);
    {
        u32 object = self + word(game, self + 0x1C0u) * 80u + 0x80u;
        u32 at_given = frame.at(0u);
        for (u32 i = 0; i < 16u; ++i) put(game, at_given + 4u * i, 0u);
        const u32 one = std::bit_cast<u32>(1.0f);
        put(game, at_given + 0x0u, one);
        put(game, at_given + 0x14u, one);
        put(game, at_given + 0x28u, one);
        put(game, at_given + 0x3Cu, one);
        put(game, at_given + 0x30u, std::bit_cast<u32>(x));
        put(game, at_given + 0x34u, std::bit_cast<u32>(y));
        put(game, at_given + 0x38u, std::bit_cast<u32>(z));
        (void)func_08B4E9D4(game, object, at_given);
    }
    func_08B4E994(game, self, self + 0x40u, self + word(game, self + 0x1C0u) * 80u + 0x80u);
}

// func_08AD1A3C(this, x): func_08B4B114(x, &local, 0, 0, 0), func_08B4E9D4(current entry, &local), then
// func_08B4E994(this, this + 0x40, current entry) (80-byte entries at +0x80, index +0x1C0); that last
// callee leaves v0 alone, so the original returns index << 6.
GT_FUNCTION(0x08AD1A3Cu, func_08AD1A3C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x50u);
    (void)func_08B4B114(game, a1, frame.at(0u), 0.0f, 0.0f, 0.0f);
    (void)func_08B4E9D4(game, self + word(game, self + 0x1C0u) * 80u + 0x80u, frame.at(0u));
      // the index scaling the original leaves in v0
    func_08B4E994(game, self, self + 0x40u, self + word(game, self + 0x1C0u) * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1AB8u, func_08AD1AB8, Void, (Game &game, u32 self, float f0)) {
    {
        Frame frame(game, 0x10u);
        func_08B4F2E4(game, self + word(game, self + 0x1C0u) * 80u + 0x80u, f0);
    }
    const u32 index = word(game, self + 0x1C0u);
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    func_08B4E994(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B14u, func_08AD1B14, Void, (Game &game, u32 self, float f0)) {
    {
        Frame frame(game, 0x10u);
        func_08B4F3B0(game, self + word(game, self + 0x1C0u) * 80u + 0x80u, f0);
    }
    const u32 index = word(game, self + 0x1C0u);
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    func_08B4E994(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B70u, func_08AD1B70, Void, (Game &game, u32 self, float f0)) {
    {
        Frame frame(game, 0x10u);
        func_08B4F47C(game, self + word(game, self + 0x1C0u) * 80u + 0x80u, f0);
    }
    const u32 index = word(game, self + 0x1C0u);
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    func_08B4E994(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1BCCu, func_08AD1BCC, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1BD4u, func_08AD1BD4, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1BDCu, func_08AD1BDC, Void, (Game &)) {
}

// Sets bit 0 of +0x58, clears bit 0 of +0x59 and zeroes +0x5A.
GT_FUNCTION(0x08AD1BE4u, func_08AD1BE4, Word, (Game &game, u32 self)) {
    const u32 set = u8_at(game, self + 0x58u) | 1u;
    const u32 cleared = u8_at(game, self + 0x59u) & ~1u;
    put8(game, self + 0x5Au, 0u);
    put8(game, self + 0x59u, static_cast<u8>(cleared));
    put8(game, self + 0x58u, static_cast<u8>(set));
    return cleared;
}

GT_FUNCTION(0x08AD1C04u, func_08AD1C04, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1C0Cu, func_08AD1C0C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 92u, value);
}

GT_FUNCTION(0x08AD1C14u, func_08AD1C14, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000074u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AD1C1Cu, func_08AD1C1C, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000070u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08AD1C24u, func_08AD1C24, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000064u, std::bit_cast<u32>(f0));
}

// Stores the angle pi - 0.0087 * f12, clamped to [0, pi].
GT_FUNCTION(0x08AD1C2Cu, func_08AD1C2C, Void, (Game &game, u32 a0, float f0)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(f0, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    put_float(game, a0 + 0x68u, angle);
}

GT_FUNCTION(0x08AD1C80u, func_08AD1C80, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000060u, std::bit_cast<u32>(f0));
}

// func_08AD1C88(this, arg) -> the virtual +0x40 (this, &query) after func_08AD15FC(this->source
// (+0x78), &query, arg) fills a local query.
GT_FUNCTION(0x08AD1C88u, func_08AD1C88, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08AD15FC(game, word(game, self + 0x78u), frame.at(0u), a1);
    return call_pointer(game, word(game, word(game, self) + 0x40u), {self, frame.at(0u)}).v0;
}

// Stores f12 at +0x54 when the flag byte is clear.
GT_FUNCTION(0x08AD1CCCu, func_08AD1CCC, Void, (Game &game, u32 a0, u32 a1, float f0)) {
    if ((a1 & 0xFFu) == 0u) put_float(game, a0 + 0x54u, f0);
}

// 0x08AD1CE0 (a0 = object): with the member +0x1C set, 1 when its virtual +0x24 answers non-zero; otherwise 0.
GT_FUNCTION(0x08AD1CE0u, func_08AD1CE0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 inner = word(game, a0 + 0x1Cu);
    u32 value = 0u;
    if (inner != 0u) {
        const u32 vtable = word(game, inner);
        if (call_pointer(game, word(game, vtable + 0x24u), {inner}).v0 != 0u) value = 1u;
    }
    return value;
}

GT_FUNCTION(0x08AD1D2Cu, func_08AD1D2C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 668u) + static_cast<std::uint32_t>(0));
}

// func_08AD1D38(this, a, b) -> func_08AD6600(the word at +0x29C of the object at +0x78, this + 0x44, a, b),
// 0 without the object.
GT_FUNCTION(0x08AD1D38u, func_08AD1D38, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 object = word(game, self + 0x78u);
    u32 result = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        result = func_08AD6600(game, word(game, object + 0x29Cu), self + 0x44u, a1, a2);
    }
    return result;
}

// func_08AD1D70(this, a, b, c) -> func_08AD650C(the word at +0x29C of the object at +0x78, this + 0x44,
// a, b, c), 0 without the object (as func_08AD1D38).
GT_FUNCTION(0x08AD1D70u, func_08AD1D70, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 object = word(game, self + 0x78u);
    u32 result = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        result = func_08AD650C(game, word(game, object + 0x29Cu), self + 0x44u, a1, a2, a3);
    }
    return result;
}

GT_FUNCTION(0x08AD1DB0u, func_08AD1DB0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 active = u8_at(game, self + 0x5Cu);
    result = active;
    if (active == 0u) result = call_pointer(game, word(game, word(game, self) + 0x54u), {self}).v0;
    put(game, self + 0x44u, 0u);
    return result;
}

GT_FUNCTION(0x08AD1DECu, func_08AD1DEC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CD6C70u);
            func_08AD1DB0(game, self);
            func_08AB8888(game, self);
        }
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD1E28u, func_08AD1E28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6C70u);
    {
        Frame frame(game, 0x10u);
        func_08AD1DB0(game, self);
    }
    return func_08AB8888(game, self);
}

GT_FUNCTION(0x08AD1E5Cu, func_08AD1E5C, Word, (Game &game, u32 self)) {
    u32 argument_value;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6C70u);
        func_08AD1DB0(game, self);
        argument_value = false ? word(game, self + 4u) : self + 0u;
    }
    return func_08AB8888(game, argument_value);
}

GT_FUNCTION(0x08AD1E90u, func_08AD1E90, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x00000050u, std::bit_cast<u32>(f0));
}

// Stores the value at +0x4C and, when it is not zero, tells the child.
GT_FUNCTION(0x08AD1F14u, func_08AD1F14, Void, (Game &game, u32 self, float value)) {
    put_float(game, self + 0x4Cu, value);
    if (value == 0.0f) return;
    const u32 child = word(game, self + 0x78u);
    if (child == 0u) return;
    func_08AD1E98(game, child, self);
}

// Raises the pending flag once, then updates through +0x78 while the value at +0x4C is not zero.
GT_FUNCTION(0x08AD1F48u, func_08AD1F48, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 state = u8_at(game, self + 0x5Au);
    if (state == 0u) {
        const u32 bits = u8_at(game, self + 0x59u) | 1u;
        state = 1u;
        put8(game, self + 0x5Au, 1u);
        put8(game, self + 0x59u, static_cast<u8>(bits));
    }
    result = state;
    if (float_at(game, self + 0x4Cu) == 0.0f) return result;
    const u32 child = word(game, self + 0x78u);
    if (child == 0u) return child;
    return func_08AD1E98(game, child, self);
}

// 0x08AD1F9C (a0 = object, a1/a2/a3 = record): with the a0+0x29C registry check zero, release the
// old +0x1C member, create a new one from a2, store a1 at +4 and the flag byte at +0x23; v0 = 1 on
// success, 0 otherwise.
GT_FUNCTION(0x08AD1F9Cu, func_08AD1F9C, Void, (Game &game, u32 self, u32 first, u32 second, u32 flag)) {
    Frame frame(game, 0x20u);
    const u32 member = first + 0x14u;
    if (func_08AD5ED8(game, word(game, self + 0x29Cu), word(game, member + 8u), second) == 0u) {
        const u32 old = word(game, member + 8u);
        if (old != 0u) func_08AD6398(game, word(game, self + 0x29Cu), old);
        const u32 created = func_08AD6D8C(game, word(game, self + 0x29Cu), second);
        put(game, member + 8u, created);
        if (created == 0u) {
        } else {
            put8(game, created + 0x23u, static_cast<u8>(flag));
            put(game, created + 4u, first);
        }
    }
}

// 0x08AD5EC8(word(self + 0x29C)), then 0x08AD203C(self, a1, 0); the same member is reloaded and tail-called through
// 0x08AD5ED0.
GT_FUNCTION(0x08AD2060u, func_08AD2060, Void, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08AD5EC8(game);
        func_08AD203C(game, self, argument_value, 0u);
    }
    func_08AD5ED0(game);
}

// Copies the vector at a1 into the member at +0x38.
GT_FUNCTION(0x08AD20A8u, func_08AD20A8, Word, (Game &game, u32 self, u32 source)) {
    const u32 member = self + 0x38u;
    const u32 x = word(game, source);
    put(game, self + 0x38u, x);
    const u32 y = word(game, source + 0x4u);
    put(game, member + 0x4u, y);
    const u32 z = word(game, source + 0x8u);
    put(game, member + 0x8u, z);
    return member;
}

// func_08AD20A8 with other constants:
GT_FUNCTION(0x08AD20C8u, func_08AD20C8, Word, (Game &game, u32 self, u32 source)) {
    const u32 member = self + 0x20u;
    const u32 x = word(game, source);
    put(game, self + 0x20u, x);
    const u32 y = word(game, source + 0x4u);
    put(game, member + 0x4u, y);
    const u32 z = word(game, source + 0x8u);
    put(game, member + 0x8u, z);
    return member;
}

GT_FUNCTION(0x08AD20E8u, func_08AD20E8, Word, (Game &game, u32 self, u32 source)) {
    const u32 member = self + 0x2Cu;
    const u32 x = word(game, source);
    put(game, self + 0x2Cu, x);
    const u32 y = word(game, source + 0x4u);
    put(game, member + 0x4u, y);
    const u32 z = word(game, source + 0x8u);
    put(game, member + 0x8u, z);
    return member;
}

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table --------------------------------------
GT_FUNCTION(0x08AD2108u, func_08AD2108, Void, (Game &game, u32 a0)) {
    const u32 base = a0 + 0x2A4u;
    const s32 count = s16_at(game, base + 6u);
      // the `bltz` delay slot
    if (count < 0) return;
    u32 entry = base + static_cast<u32>(count) * 124u + 0x0Cu;
    for (;;) {
        if (entry == 0u) return;
        const s32 next = s16_at(game, entry + 0x0Eu);
        const u8 low = u8_at(game, entry + 0x58u);
        const u8 high = u8_at(game, entry + 0x59u);
        put8(game, entry + 0x58u, static_cast<u8>(low << 1));
        put8(game, entry + 0x59u, static_cast<u8>((high << 1) | (high & 1u)));
        entry = base + static_cast<u32>(next) * 124u + 0x0Cu;
        if (next < 0) return;
    }
}

// func_08AD2174(this, x): this+0x20 = the point func_08AD1518(owner +0x78, &p, x) gives; this+0x2C = the
// current entry's +0x40 point of the owner (80-byte entries at +0x80, index +0x1C0).
GT_FUNCTION(0x08AD2174u, func_08AD2174, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08AD1518(game, word(game, self + 0x78u), frame.at(0u), a1);
    put(game, self + 0x20u, word(game, frame.at(0u)));
    put(game, self + 0x28u, word(game, frame.at(8u)));
    put(game, self + 0x24u, word(game, frame.at(4u)));
    const u32 owner = word(game, self + 0x78u);
    const u32 point = owner + word(game, owner + 0x1C0u) * 80u + 0x80u + 0x40u;
    put(game, frame.at(0u), word(game, point));
    put(game, frame.at(4u), word(game, point + 0x4u));
    put(game, self + 0x2Cu, word(game, point));
    put(game, self + 0x34u, word(game, point + 0x8u));
    put(game, self + 0x30u, word(game, point + 0x4u));
}

// 0x08AD2204 (a0 = the owner): walks a list of 124-byte nodes that starts at owner + 0x2A4 (the head index is the signed
// halfword at +6, every node's next index the signed halfword at +0xE; a negative index ends the list). Per node: a counter
// byte at +0x5B (set to 1 first when the float at +0x4C is not 0.0) counts down and the walk goes on; at zero the node's
// link object at +0x1C gets bytes +0x1E, +0x1F cleared and 0x08C3DD14(list, node) answers the node to continue from (0 ends).
// v0 = the last index loaded (or the head index shifted by 7 for a negative head, the node base when the head node is 0,
// 0 when the helper answered 0).
GT_FUNCTION(0x08AD2204u, func_08AD2204, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    const u32 list = a0 + 0x2A4u;
    const s32 head = s16_at(game, list + 6u);
    if (head < 0) {
        return;
    }
    const u32 head_base = list + static_cast<u32>(head) * 124u;
    u32 node = head_base + 0xCu;
    if (node == 0u) return;
    for (;;) {
        if (float_at(game, node + 0x4Cu) != 0.0f) put8(game, node + 0x5Bu, 1u);  // the original's c.eq.s: NaN counts as different
        const u32 count = u8_at(game, node + 0x5Bu);
        u32 current = node;  // the node whose next index is read
        if (count != 0u) {
            put8(game, node + 0x5Bu, count - 1u);
        } else {
            const u32 link = word(game, node + 0x1Cu);
            if (link != 0u) {
                put8(game, link + 0x1Eu, 0u);
                put8(game, link + 0x1Fu, 0u);
            }
            current = func_08C3DD14(game, list, node);
            if (current == 0u) return;  // v0 = 0
        }
        const s32 next = s16_at(game, current + 0xEu);
        if (next < 0) return;
        node = list + static_cast<u32>(next) * 124u + 0xCu;
        if (node == 0u) return;
    }
}

// 0x08AD230C (a0 = self, a1 = a value): sets the floats and words of a 0x60-byte object (f0 = 5 at +0x70, 1 at +0x60 / +0x64 / +0x74,
// zero bytes at +0x58..+0x5C, the value at +0x78) and calls 0x08AD5EBC(frame + 0x24), whose two words at frame + 0x24 / + 0x28 are
// stored at +0x44 / +0x48. The rest of the object's floats are set to the constants the asm uses (0.0, 0x4C088344 and 1.0).
// v0 = self + 0x2C and v1 = self + 0x38 as the asm leaves them.
GT_FUNCTION(0x08AD230Cu, func_08AD230C, Void, (Game &game, u32 self, u32 value)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    float kept_f20 = 0.0f;
    Frame frame(game, 0x60u);
    kept_f0 = 5.0f;
    kept_f20 = 1.0f;
    const u32 region = self + 0x20u;
    put(game, self + 0x78u, value);
    put_float(game, self + 0x70u, kept_f0);
    put_float(game, self + 0x60u, kept_f20);
    put_float(game, self + 0x64u, kept_f20);
    put_float(game, self + 0x74u, kept_f20);
    put8(game, self + 0x5Au, 0u);
    put8(game, self + 0x5Bu, 0u);
    put8(game, self + 0x5Cu, 0u);
    put(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    func_08AD5EBC(game, frame.at(0x24u));
    kept_f1 = 0.0f;
    const u32 stored_a = word(game, frame.at(0x24u));
    const u32 stored_b = word(game, frame.at(0x28u));
    const float constant = std::bit_cast<float>(0x4C088344u);
    kept_f0 = constant;
    put_float(game, self + 0x20u, kept_f1);
    put_float(game, region + 4u, kept_f0);
    put_float(game, region + 8u, kept_f1);
    put_float(game, self + 0x2Cu, kept_f1);
    put_float(game, self + 0x34u, kept_f1);
    put_float(game, self + 0x30u, kept_f1);
    put_float(game, self + 0x38u, kept_f1);
    put_float(game, self + 0x40u, kept_f1);
    put_float(game, self + 0x38u + 4u, kept_f1);
    put_float(game, region + 0x34u, kept_f1);
    put(game, region + 0x24u, stored_a);
    put(game, region + 0x28u, stored_b);
    put_float(game, region + 0x30u, kept_f20);
    put_float(game, region + 0x2Cu, kept_f1);
    put(game, self + 0x14u, 0u);
    put8(game, self + 0x58u, 0u);
    put8(game, self + 0x59u, 0u);
}

// Per-frame update of the node list at self+0x2A4: dt, clamped to [0, 1] and scaled by pi/2, gives a strength through 08B49CC8.
// At or below 0 the nodes' child objects are cleared; above it the nodes are brought up to date and their children get flags and values.
GT_FUNCTION(0x08AD2438u, func_08AD2438, Void, (Game &game, u32 self, u32 flag, float, float dt)) {
    Frame frame(game, 0x50u);
    float delta = dt;
    if (delta < 0.0f) delta = 0.0f;
    const float quarter_turn = float_of(0x3FC90FDBu);
    const float turn = delta < 1.0f ? psp_mul(delta, quarter_turn) : quarter_turn;
    const float strength = func_08B49CC8(game, turn);
    const u32 list = self + 0x2A4u;
    // The nodes are 0x7C bytes; a level is the index of the next one, negative at the end.
    const auto node_at = [list](s32 level) { return list + static_cast<u32>(level) * 0x7Cu + 0x0Cu; };
    s32 level = s16_at(game, list + 0x06u);
    if (strength <= 0.0f) {
        while (level >= 0) {
            const u32 node = node_at(level);
            if (node == 0u) break;
            const u32 child = word(game, node + 0x1Cu);
            if (child != 0u) {
                put8(game, child + 0x1Fu, 0u);
                put(game, child + 0x08u, 0u);
                put(game, child + 0x0Cu, 0u);
            }
            level = s16_at(game, node + 0x0Eu);
        }
        return;
    }
    const auto update_child = [&](u32 child, u32 node) {
        const u32 high = u8_at(game, node + 0x59u);
        const u32 low = u8_at(game, node + 0x58u);
        const u32 shared = u8_at(game, node + 0x5Cu);
        const u32 combined = high & (low | ~(high >> 1u));
        u32 second = high & 1u;
        if (shared != 0u) second = (combined & 1u) | (u8_at(game, child + 0x1Fu) != 0u ? 1u : 0u);
        put8(game, child + 0x1Eu, low & 1u);
        put8(game, child + 0x1Fu, second);
        const float momentum = psp_mul(strength, float_at(game, node + 0x4Cu));
        if (momentum == 0.0f) {
            put_float(game, child + 0x0Cu, momentum);
            put_float(game, child + 0x08u, 0.0f);
            return;
        }
        func_08B4AA68(game, frame.at(0u), node + 0x20u, self + 0x210u);
        float length = std::sqrt(func_08B4A720(game, frame.at(0u)));
        const float limit = float_at(game, node + 0x70u);
        if (length < limit) length = limit;
        const float scaled = psp_mul(momentum, limit / length);
        const float magnitude = std::fabs(psp_mul(scaled, float_at(game, node + 0x74u)));
        put_float(game, child + 0x0Cu, scaled);
        put_float(game, child + 0x08u, magnitude);
    };
    while (level >= 0) {
        const u32 node = node_at(level);
        if (node == 0u) break;
        const u32 target = word(game, node + 0x44u);
        const bool same = word(game, node + 0x14u) == target && word(game, node + 0x18u) == word(game, node + 0x48u);
        if (!same) {
            if (target != 0u) {
                func_08AD1F9C(game, self, node, node + 0x44u, flag);
            } else {
                func_08AD203C(game, self, node, flag);
            }
            const u32 filled = word(game, node + 0x44u);
            const u32 paired = word(game, node + 0x48u);
            const u32 created = word(game, node + 0x1Cu);
            put(game, node + 0x14u, filled);
            put(game, node + 0x18u, paired);
            if (created != 0u) put8(game, created + 0x21u, u8_at(game, node + 0x5Cu) != 0u ? 1u : 0u);
            if (created == 0u) {
                level = s16_at(game, node + 0x0Eu);
                continue;
            }
        }
        const u32 child = word(game, node + 0x1Cu);
        if (child != 0u) update_child(child, node);
        level = s16_at(game, node + 0x0Eu);
    }
}

// func_08AD1C2C with other constants:
GT_FUNCTION(0x08AD26D8u, func_08AD26D8, Void, (Game &game, u32 a0, float f0)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(f0, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    put_float(game, a0 + 0x6Cu, angle);
}

GT_FUNCTION(0x08AD272Cu, func_08AD272C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const u32 sync = self + 0x29Cu;
    const u32 pool = self + 0x2A4u;
    Frame frame(game, 0x20u);
    (void)frame;

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        u32 node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            func_08AD22D4(game, self, node);
            const s32 next = s16_at(game, node + 6u);
            node = pool + static_cast<u32>(next) * kNodeSize + 0xCu;
            if (next < 0) break;
        }
    }
    func_08AD5ED0(game);
    gt_libc_page_heap_heap_unlock(game, lock);
    result = func_08B28DC4(game, lock);

    // The pool's objects (`pool + 0xC` is never null or the end mark), the last one first.
    u32 object = pool + 0x3E0Cu - kNodeSize;
    for (u32 left = kPoolObjects; left != 0u; --left) {
        // `lw v0, 0(s0); lw v1, 0(v0); jalr v1`: v0 holds the vptr and v1 the target, so a callee that never writes
        // v0 (an empty virtual) leaves the vptr in v0.
        const u32 vptr = word(game, object);
        low_word_before(game, vptr); result = call_address(game, word(game, vptr), {object}).v0;
        object -= kNodeSize;
    }
    const u32 listener = word(game, sync + 4u);
    if (listener != 0u) {
        result = call_pointer(game, word(game, word(game, listener)), {listener, word(game, sync)}).v0;
        put(game, sync, 0u);
        put(game, sync + 4u, 0u);
    }
    return result;
}

// func_08AD2848(self): under the lock at o + 0x40B0 (o = self->+0x78): func_08AD5EC8(o->+0x29C), func_08AD22D4(o, self),
// func_08AD5ED0(o->+0x29C).
GT_FUNCTION(0x08AD2848u, func_08AD2848, Word, (Game &game, u32 self)) {
    const u32 owner = word(game, self + 0x78u);
    const u32 lock = owner + 0x40B0u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    func_08AD22D4(game, owner, self);
    func_08AD5ED0(game);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// 0x08AD28A8 (a0 = object, a1 = entry): refreshes the entry's geometry from the object's field at +4 and hands three
// numbers to the entry's virtual slot 0xC. The object's virtual slot 8 runs first (a1 = 0, f12 = field[0x54]); the
// entry's +0x10 receives field[0x50] and its +0x14 the float 0x08AD11E4(object + 0x210, object + 0x234, field + 0x20,
// field + 0x2C) answers. 0x08B4AA68(frame, field + 0x20, object + 0x210) fills the frame's vector, whose
// (frame[0xC], frame[0x14]) is turned into an angle in quarter turns (0x08B4A430 with the sign of the negated second
// component, flipped to its absolute value when byte object[0x27A] is zero, times 0x3F22F983) into the entry's +0x18.
// The first slot 0xC call gets field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C] when it is below
// that limit; then the value 0x08AD23E4(object, f12 = max(that ramp with field[0x70] as answer, f13 = object[0x260]),
// scaled by object[0x244], goes to slot 0xC with a1 = 1.
GT_FUNCTION(0x08AD28A8u, func_08AD28A8, Void, (Game &game, u32 self, u32 entry)) {
    const u32 field = word(game, entry + 4u);
    const u32 base = field + 0x20u;
    const u32 state_block = self + 0x1D0u;
    Frame frame(game, 0x90u);
    const float one = 1.0f;
    // The object's virtual slot 8, then field[0x50] into the entry.
    const u32 slot8 = word(game, word(game, entry) + 8u);
    const float amount = float_at(game, base + 0x34u);
    call_pointer(game, slot8, {entry, 0u}, {amount});
    const float direct = float_at(game, base + 0x30u);
    const u32 scratch = self + 0x210u;
    put_float(game, entry + 0x10u, direct);
    const float geometry = func_08AD11E4(game, scratch, self + 0x234u, base, field + 0x2Cu);
    put_float(game, entry + 0x14u, geometry);
    // The frame's vector and the object's axis length.
    func_08B4AA68(game, frame.at(0u), base, scratch);
    const float length = func_08B4A720(game, frame.at(0u));
    const float inverse = 1.0f / std::sqrt(length);
    float magnitude = hot::psp_mul(length, inverse);  // the jal's delay slot: f21 = length x (1 / sqrt(length))
    func_08B4A5E8(game, frame.at(0u), inverse);
    func_08B4E734(game, frame.at(0x20u), state_block);
    func_08B4ACE0(game, frame.at(0xCu), frame.at(0x20u), base);
    // The angle: sqrt(y^2 + z^2) / object[0x254] below 1 takes sqrt(1 - (y / scale)^2) with the sign of -z, else -z.
    const float y = float_at(game, frame.at(0xCu));
    const float z = float_at(game, frame.at(0x14u));
    const float scale = float_at(game, self + 0x254u);
    float angle_x = y;
    float angle_z = -z;
    if (std::sqrt(y * y + z * z) / scale < one) {
        angle_x = y / scale;
        angle_z = std::copysign(std::fabs(std::sqrt(one - angle_x * angle_x)), angle_z);
    }
    if (u8_at(game, self + 0x27Au) == 0u) angle_z = std::fabs(angle_z);
    const float ratio = func_08B4A430(game, angle_x, angle_z);
    put_float(game, entry + 0x18u, hot::psp_mul(ratio, std::bit_cast<float>(0x3F22F983u)));
    // The entry's gain: field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C].
    float gain = float_at(game, field + 0x60u);
    if (float_at(game, field + 0x64u) < one) {
        const u32 ramp = field + 0x38u;  // the asm's $v0
        put_float(game, frame.at(0xCu), float_at(game, ramp));
        put_float(game, frame.at(0x10u), float_at(game, ramp + 4u));
        put_float(game, frame.at(0x14u), float_at(game, ramp + 8u));
        const float moved = func_08B4A9A0(game, frame.at(0u), frame.at(0xCu));
        const float projected = func_08B49F3C(game, moved);
        const float limit = float_at(game, field + 0x6Cu);
        if (projected < limit) {
            const float lower = float_at(game, field + 0x68u);
            const float upper = float_at(game, field + 0x64u);
            float scaled = upper;
            if (lower < projected) {
                float weight = (projected - lower) / (limit - lower);
                if (weight < 0.0f) {
                    weight = 0.0f;
                } else if (!(weight < one)) {
                    weight = one;
                }
                scaled = upper + hot::psp_mul(weight, one - upper);
            }
            gain = hot::psp_mul(gain, scaled);
        }
    }
    {
        const u32 slot = word(game, word(game, entry) + 0xCu);
        call_pointer(game, slot, {entry, 0u}, {gain});
    }
    const float ceiling = float_at(game, field + 0x70u);
    if (magnitude < ceiling) magnitude = ceiling;
    const u32 table = word(game, entry);  // read in the jal's delay slot, before the call
    const float answer = func_08AD23E4(game, self, magnitude, float_at(game, self + 0x260u));
    const u32 slot = word(game, table + 0xCu);
    call_pointer(game, slot, {entry, 1u}, {hot::psp_mul(answer, float_at(game, state_block + 0x74u))});
}

// func_08AD2B50(self, f12 = dt): under the lock self + 0x40B0 (func_08B344E0, released by the tail call func_08B3457C). With the byte self[0x279] set it is cleared and the chain of 124-byte records starting at index (signed halfword) self[0x2A4 + 6] (record k at self + 0x2A4 + 0xC + 124 * k, the next index is the signed halfword at +0xE, the chain ends at a negative one) runs the virtual slot 0x58 of every record.
// Then p = self + 0x1D0: func_08AD1040(p), s5 = the byte p[0x79] (cleared before func_08AD2204(self)), func_08AD2438(self, 0; f12 = dt, f13 = (self[0x278] ? 1.0f : 0.0f) * p[0x70]); the bit set s4 = func_08AD6EBC(self[0x29C]) and func_08AD5EC8(self[0x29C]); for every index s1 >= 0 of s4 (func_08B2A868(s4, 0), then (s4, s1 + 1)): q = func_08C3DCC4(self[0x29C] + 8, s1), func_08AD28A8(self, q) and, when the byte q[0x21] is zero, the virtual slot 0x10 of q answers a float (f0) added squared to f20.
// self[0x26C] = sqrt(f20); with s5 non-zero func_08AD11C4(self + 0x27C); self[0x27C] = self[0x26C]; func_08AD1374(self + 0x27C; f12 = dt); func_08AD665C(self[0x29C]; f12 = self[0x280] * self[0x264]), func_08AD5ED0(self[0x29C]), func_08AD2108(self) and the unlock.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (index >= 0) {`; `while (record != 0u) {`; `if (index < 0) break;`; `if (byte_u(rt, q + 0x21u) == 0u) {`
GT_FUNCTION(0x08AD2B50u, func_08AD2B50, Void, (Game &game, u32 self, float dt)) {
    const Frame original_frame(game, 0x30u);
    const u32 lock = self + 0x40B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 base = self + 0x2A4u, current_record = self + 0x1D0u;
    if (u8_at(game, self + 0x279u) != 0u) {
        put8(game, self + 0x279u, 0u);
        s32 index = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, base + 6u)))));
        if (index >= 0) {
            u32 record = base + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
            while (record != 0u) {
                call_address(game, word(game, word(game, record) + 0x58u), {record});
                index = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, record + 0xEu)))));
                record = base + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
                if (index < 0) break;
            }
        }
    }
    const u32 p = current_record;
    func_08AD1040(game, p);
    const u32 s5 = u8_at(game, p + 0x79u);
    put8(game, p + 0x79u, 0u);
    func_08AD2204(game, self);
    const float scale = u8_at(game, self + 0x278u) != 0u ? 1.0f : 0.0f;
    func_08AD2438(game, self, 0u, dt, hot::psp_mul(scale, float_at(game, p + 0x70u)));
    float sum = 0.0f;
    const u32 set = func_08AD6EBC(game, word(game, self + 0x29Cu));
    func_08AD5EC8(game);
    s32 s1 = signed_of(func_08B2A868(game, set, 0u));
    while (s1 >= 0) {
        const u32 q = func_08C3DCC4(game, word(game, self + 0x29Cu) + 8u, static_cast<u32>(s1));
        func_08AD28A8(game, self, q);
        if (u8_at(game, q + 0x21u) == 0u) {
            const float r = call_address(game, word(game, word(game, q) + 0x10u), {q}).f0;
            sum = sum + hot::psp_mul(r, r);
        }
        s1 = signed_of(func_08B2A868(game, set, static_cast<u32>(s1) + 1u));
    }
    const float root = std::sqrt(sum);
    put_float(game, self + 0x26Cu, root);
    const u32 velocity = self + 0x27Cu;
    if (s5 != 0u) (void)func_08AD11C4(game, velocity);
    put(game, velocity, word(game, self + 0x26Cu));
    func_08AD1374(game, velocity, dt);
    const float f0 = float_at(game, velocity + 4u);
    func_08AD665C(game, word(game, self + 0x29Cu), hot::psp_mul(f0, float_at(game, self + 0x264u)));
    func_08AD5ED0(game);
    func_08AD2108(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08AD2D48(shared_ptr *out, x) -> out: a shared pointer to x's object at +0x2A4 (func_08C3DB68),
// prepared by func_08AD230C, with a 20-byte control block (vtable 0x08CD6CD8, counts 1 / 1, deleter
// 0x08AD2848) registered by func_08B8E380; empty without it.
GT_FUNCTION(0x08AD2D48u, func_08AD2D48, Void, (Game &game, u32 out, u32 x)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08C3DB68(game, x + 676u);
    if (object == 0u) {
        put(game, out, 0u);
        put(game, out + 0x4u, 0u);
        return;
    }
    (void)func_08AD230C(game, object, x);
    put(game, out, object);
    const u32 control = static_cast<u32>(func_08B62344(game, 20u));
    put(game, control + 0x0u, 0x08CD6CD8u);
    put(game, control + 0x4u, 1u);
    put(game, control + 0x10u, 0x08AD2848u);
    put(game, control + 0x8u, 1u);
    put(game, control + 0xCu, object);
    put(game, out + 0x4u, control);
    (void)func_08B8E380(game, out + 0x4u, object, object, 1u);
}

GT_FUNCTION(0x08AD2E04u, func_08AD2E04, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const u32 sync = self + 0x29Cu;
    const u32 pool = self + 0x2A4u;
    Frame frame(game, 0x20u);
    (void)frame;

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        u32 node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            func_08AD22D4(game, self, node);
            const s32 next = s16_at(game, node + 6u);
            node = pool + static_cast<u32>(next) * kNodeSize + 0xCu;
            if (next < 0) break;
        }
    }
    func_08AD5ED0(game);
    gt_libc_page_heap_heap_unlock(game, lock);
    result = func_08B28DC4(game, lock);

    // The pool's objects (`pool + 0xC` is never null or the end mark), the last one first.
    u32 object = pool + 0x3E0Cu - kNodeSize;
    for (u32 left = kPoolObjects; left != 0u; --left) {
        // `lw v0, 0(s0); lw v1, 0(v0); jalr v1`: v0 holds the vptr and v1 the target, so a callee that never writes
        // v0 (an empty virtual) leaves the vptr in v0.
        const u32 vptr = word(game, object);
        low_word_before(game, vptr); result = call_address(game, word(game, vptr), {object}).v0;
        object -= kNodeSize;
    }
    const u32 listener = word(game, sync + 4u);
    if (listener != 0u) {
        result = call_pointer(game, word(game, word(game, listener)), {listener, word(game, sync)}).v0;
        put(game, sync, 0u);
        put(game, sync + 4u, 0u);
    }
    return result;
}

// 0x08AD2F20 (a0 = self): sixteen-bit fields -1 at +4, +6, +8, +0xC, +0xE and 0 at +0xA, the vtable at +0, two
// 0x08AD5EBC sub-constructors at +0x14 and +0x44, 1.0f at +0x50 and 0x4C088344 at +0x24, zeros to +0x78; v0 = self+0x2C.
GT_FUNCTION(0x08AD2F20u, func_08AD2F20, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put16(game, self + 0xEu, 0xFFFFu);
    put16(game, self + 0x6u, 0xFFFFu);
    put16(game, self + 0x8u, 0xFFFFu);
    put16(game, self + 0xAu, 0u);
    put16(game, self + 0xCu, 0xFFFFu);
    put16(game, self + 0x4u, 0xFFFFu);
    put(game, self, 0x08CD6C70u);
    func_08AD5EBC(game, self + 0x14u);
    put(game, self + 0x1Cu, 0u);
    func_08AD5EBC(game, self + 0x44u);
    put_float(game, self + 0x50u, 1.0f);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x54u, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0x4C088344u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x78u, 0u);
    return self + 0x2Cu;
}

// func_08AD2FE8(this): constructor — vtable 0x08CD6C70, the ids +0x4..+0xE (-1, slot +0xA = 0), two
// func_08AD5EBC members (+0x14, +0x44), scale +0x50 = 1, the range +0x24 = 3.58e7, the rest cleared.
GT_FUNCTION(0x08AD2FE8u, func_08AD2FE8, Void, (Game &game, u32 self)) {
    for (const u32 at : {14u, 6u, 8u}) put16(game, self + at, 0xFFFFu);
    put16(game, self + 10u, 0u);
    put16(game, self + 12u, 0xFFFFu);
    put16(game, self + 4u, 0xFFFFu);
    put(game, self, 0x08CD6C70u);
    Frame frame(game, 0x10u);
    (void)func_08AD5EBC(game, self + 20u);
    put(game, self + 28u, 0u);
    (void)func_08AD5EBC(game, self + 68u);
    put(game, self + 80u, std::bit_cast<u32>(1.0f));
    put(game, self + 76u, 0u);
    put(game, self + 84u, 0u);
    put(game, self + 32u, 0u);
    put(game, self + 36u, 0x4C088344u);
    for (const u32 at : {40u, 44u, 52u, 48u, 56u, 64u, 60u, 120u}) put(game, self + at, 0u);
}

// 08AD30B0: init of the object at a0: sub-initialisers, the float/flag fields, a 0xA0 buffer into +0x29C via 08AD6AB8,
// one-time init of 0x08D77260/0x08D77268, then 08C3DECC and 08B28DCC.
GT_FUNCTION(0x08AD30B0u, func_08AD30B0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x20u);
        func_08AD16C0(game, self);
        func_08AD1098(game, self + 0x1D0u);
        put(game, self + 0x260u, 0x42480000u);
        put(game, self + 0x268u, 0x3F800000u);
        put(game, self + 0x250u, 0x3F800000u);
        put(game, self + 0x254u, 0x3F800000u);
        put(game, self + 0x258u, 0x3F800000u);
        put(game, self + 0x25Cu, 0x3F800000u);
        put(game, self + 0x264u, 0x3F800000u);
        put8(game, self + 0x27Au, 1u);
        put(game, self + 0x26Cu, 0u);
        put16(game, self + 0x270u, 0u);
        put16(game, self + 0x272u, 0u);
        put16(game, self + 0x274u, 0u);
        put16(game, self + 0x276u, 0u);
        put8(game, self + 0x278u, 0u);
        put8(game, self + 0x279u, 0u);
        func_08AD0FAC(game, self + 0x27Cu);
        const u32 buffer = static_cast<u32>(func_08B62344(game, 0xA0u));
        func_08AD6AB8(game, buffer, 0x80u, 0x18u);
        put(game, self + 0x29Cu, buffer);
        if (s8_at(game, 0x08D77260u) == 0) {
            if (static_cast<u32>(func_08B6441C(game, 0x08D77260u)) != 0u) {
                put(game, 0x08D77268u, 0x08CD6CF0u);
                func_08B64494(game, 0x08D77260u);
            }
        }
        put(game, self + 0x2A0u, 0x08D77268u);
        func_08C3DECC(game, self + 0x2A4u);
        result = func_08B28DCC(game, self + 0x40B0u);
        put(game, self + 0x240u, 0x3F800000u);
    }
    return result;
}

// func_08AD3310(const vector *v, name) -> the first 32-byte entry whose name (+0x10) is name
// (func_08B35FD8), else 0.
GT_FUNCTION(0x08AD3310u, func_08AD3310, Word, (Game &game, u32 vector, u32 name)) {
    const auto count = static_cast<s32>(word(game, vector + 0x4u));
    Frame frame(game, 0x20u);
    u32 entry = word(game, vector);
    for (s32 i = 0; i < count; ++i, entry += 32u) {
        if (gt_libc_strcmp(game, entry + 16u, name) == 0u) {
            return entry;
        }
    }
    return 0u;
}

// func_08AD337C(table = a0, name = a1): table[0] points at count = table[4] entries of 0x20 bytes whose name byte is at +0x10. When func_08AD3310(table, name) answers non-zero v0 = 0. Otherwise the first entry with an empty name byte gets the name
// (func_08B7C830(entry + 0x10, name, 0xF), byte +0x1F = 0) and v0 = the entry; no free entry (or a count <= 0) gives 0.
// Branches the routes do not take (checked against the asm by hand): func_08AD3310 answering non-zero, a count <= 0 and a table without a free entry.
GT_FUNCTION(0x08AD337Cu, func_08AD337C, Word, (Game &game, u32 table, u32 name)) {
    const Frame original_frame(game, 0x10u);
    const u32 known = func_08AD3310(game, table, name);
      // the delay slot of the bnez: both paths
    if (known != 0u) return 0u;
    const s32 count = signed_of(word(game, table + 4u));
    if (count <= 0) return 0u;
    const u32 base = word(game, table);
    for (s32 i = 0; i < count; ++i) {
        const u32 offset = 0x20u * static_cast<u32>(i);
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, base + offset + 0x10u)))) != 0u) continue;
        func_08B7C830(game, base + offset + 0x10u, name, 0xFu);
        put8(game, word(game, table) + offset + 0x1Fu, 0u);
        return offset + word(game, table);
    }
    return 0u;
}

// 0x08AD34E0 (a0 = a container): for each of the container's +0x4 entries, 0x08AB93B4 runs on the entry (32 bytes at
// +0 + 32 * index) and the entry's byte +0x10 is cleared; the count is re-read every round, and v0 ends as the last entry (the
// count when the loop never runs).
GT_FUNCTION(0x08AD34E0u, func_08AD34E0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = word(game, self + 4u);
    if (static_cast<s32>(result) > 0) {
        for (u32 index = 0u;;) {
            const u32 offset = index << 5;
            ++index;
            func_08AB93B4(game, word(game, self) + offset);
            const u32 entry = word(game, self) + offset;
            put8(game, entry + 0x10u, 0u);
            result = entry;
            if (static_cast<s32>(index) >= static_cast<s32>(word(game, self + 4u))) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08AD354Cu, func_08AD354C, Word, (Game &game)) {
    return func_08C1A0C4(game, 0x08D404ACu);
}

// func_088053D4 with other constants:
GT_FUNCTION(0x08AD3558u, func_08AD3558, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return func_08C3DF88(game, 0x08D404ACu, 0x08CB4A20u, 0x08CB4A30u);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08C3DFCC(game, 0x08D404ACu);
    return 0xFFFFu;
}

// 0x08AD3638: releases the three owned pointers of a0: the one at +0x1C (its vtable's slot +4 is called on it first, then it is cleared),
// then +0x20 and +0x24 through 0x08B61FC0 (each cleared). Every release stores 0 in its slot; v0 is the last value or callee result.
GT_FUNCTION(0x08AD3638u, func_08AD3638, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = word(game, self + 0x1Cu);
    put(game, self + 0x18u, 0u);
    if (first != 0u) {
        const u32 vtable = word(game, first);
        call_address(game, word(game, vtable + 4u), {first});
    }
    const u32 second = word(game, self + 0x20u);
    put(game, self + 0x1Cu, 0u);
    if (second != 0u) func_08B61FC0(game, second);
    const u32 third = word(game, self + 0x24u);
    put(game, self + 0x20u, 0u);
    if (third != 0u) func_08B61FC0(game, third);
    put(game, self + 0x24u, 0u);
}

// func_08AD36AC(this, n): when n differs from +0x18: func_08AD3638(this), +0x18 = n, +0x20 = func_08B6461C(n << 4), +0x1C = a new
// 56-byte object (func_08B62344) constructed by func_08B1CFC8(object, +0x20, n), +0x24 = func_08B6461C(n << 2).
GT_FUNCTION(0x08AD36ACu, func_08AD36AC, Void, (Game &game, u32 self, u32 n)) {
    if (word(game, self + 24u) == n) return;
    Frame frame(game, 0x10u);
    (void)func_08AD3638(game, self);
    put(game, self + 24u, n);
    put(game, self + 32u, static_cast<u32>(func_08B6461C(game, n << 4)));
    const u32 object = static_cast<u32>(func_08B62344(game, 56u));
    (void)func_08B1CFC8(game, object, word(game, self + 32u), n);
    put(game, self + 28u, object);
    put(game, self + 36u, static_cast<u32>(func_08B6461C(game, n << 2)));
}

// func_08AD372C(this, name, i, value): slot i of the +0x24 array = value, and the table +0x1C maps the 64-bit
// hash of name (func_08B1D1F4) to i (func_08B1D348).
GT_FUNCTION(0x08AD372Cu, func_08AD372C, Void, (Game &game, u32 self, u32 name, u32 i, u32 a3)) {
    put(game, word(game, self + 0x24u) + (i << 2), a3);
    const u32 table = word(game, self + 0x1Cu);
    Frame frame(game, 0x10u);
    const u64 hash = func_08B1D1F4(game, name);
    const auto sign = static_cast<u32>(static_cast<s32>(i) >> 31);
    func_08B1D348(game, table, name, static_cast<u32>(hash), static_cast<u32>(hash >> 32), i, sign);
}

// func_08AD3798(this, x) -> -1, or func_08B1D1BC(this[7], r) once r = func_08B1D080(this[7], x, func_08B1D1F4(x) as a 64-bit value) is not negative.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative func_08B1D080 result (answers -1).
GT_FUNCTION(0x08AD3798u, func_08AD3798, Word, (Game &game, u32 self, u32 x)) {
    const u32 target = word(game, self + 28u);
    Frame frame(game, 0x10u);
    const u64 pair = func_08B1D1F4(game, x);
    const u32 r = func_08B1D080(game, target, x, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    if (static_cast<s32>(r) < 0) {
        return 0xFFFFFFFFu;
    }
    return func_08B1D1BC(game, word(game, self + 28u), r);
}

// func_08AD37F8(this, i) -> the word table[i] (table at +0x24).
GT_FUNCTION(0x08AD37F8u, func_08AD37F8, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, (a1 << 2) + word(game, a0 + 0x24u));
}

GT_FUNCTION(0x08AD380Cu, func_08AD380C, Void, (Game &game, u32 self)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        func_08AD3638(game, self);
        member = word(game, self + 0x30u);
    }
    if (member == 0u) return;
    func_08B64654(game, member);
}

// 0x08AD388C (a0 = object): 0x08C3E064(this, this), then the block +0x10..+0x24 and +0x30..+0x38 is zeroed.
// v0 = the address of the second block (this + 0x30).
GT_FUNCTION(0x08AD388Cu, func_08AD388C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08C3E064(game, self, self);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x18u + 8u, 0u);
    put(game, self + 0x18u + 4u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x30u + 8u, 0u);
    put(game, self + 0x30u + 4u, 0u);
    return self + 0x30u;
}

// func_08AD38E4(this): func_08C3E064(this, this), then +0x10, +0x14, +0x18, +0x1C, +0x20, +0x24, +0x30, +0x38, +0x34 = 0.
GT_FUNCTION(0x08AD38E4u, func_08AD38E4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08C3E064(game, self, self);
    }
    for (const u32 offset : {16u, 20u, 24u, 28u, 32u, 36u, 48u, 56u, 52u}) put(game, self + offset, 0u);
}

// Returns the element at index*48 in the array at word(a0+0x14), or 0 when a1 is negative or outside the
// unsigned count at word(a0+0x10).
GT_FUNCTION(0x08AD393Cu, func_08AD393C, Word, (Game &game, u32 base, u32 index)) {
    if (static_cast<s32>(index) < 0 || index >= word(game, base + 0x10u)) {
        return 0u;
    }
    return word(game, base + 0x14u) + ((index << 6) - (index << 4));
}

// 0x08AD3970: scans the table at a0 (count at +0x10, base at +0x14, 0x30-byte records) and returns the index of the first record for which
// 0x08B35FD8(record, a1) returns 0; -1 when none does or the count is 0.
GT_FUNCTION(0x08AD3970u, func_08AD3970, Word, (Game &game, u32 table, u32 key)) {
    Frame frame(game, 0x20u);
    const u32 count = word(game, table + 0x10u);
    s32 answer = -1;
    if (count != 0u) {
        u32 record = word(game, table + 0x14u);
        for (u32 index = 0u; index != count; ++index) {
            const u32 status = gt_libc_strcmp(game, word(game, record), key);
            record += 0x30u;
            if (status == 0u) {
                answer = static_cast<s32>(index);
                break;
            }
        }
    }
    return static_cast<u32>(answer);
}

// func_08AD3BF8 with other constants:
GT_FUNCTION(0x08AD3B40u, func_08AD3B40, Word, (Game &game)) {
    const u32 object = word(game, 0x08D404CCu);
    return object != 0u ? word(game, object + 0x10u) : 0u;
}

GT_FUNCTION(0x08AD3BA4u, func_08AD3BA4, Word, (Game &game, u32 key)) {
    const u32 head = word(game, 0x08D404CCu);
    if (head == 0u) {
        return 0u;
    }
    u32 found;
    {
        Frame frame(game, 0x10u);
        found = func_08AD3970(game, head, key);
    }
    return func_08AD393C(game, head, found);
}

// Field 0x18 of the object in a global, or 0 without one.
GT_FUNCTION(0x08AD3BF8u, func_08AD3BF8, Word, (Game &game)) {
    const u32 object = word(game, 0x08D404CCu);
    return object != 0u ? word(game, object + 0x18u) : 0u;
}

GT_FUNCTION(0x08AD3CDCu, func_08AD3CDC, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    if (a1 == 0u) return;
    answer = word(game, a0);
    const u32 next_a1 = a1 + (answer);
    if (answer == 0u) return;
    put(game, a0, next_a1);
}

GT_FUNCTION(0x08AD3CFCu, func_08AD3CFC, Void, (Game &game, u32 a0, u32 a1)) {
    if (a1 == 0u) return;
    for (const u32 off : {0u, 8u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu}) { const u32 old = word(game, a0 + off);  if (old != 0u) put(game, a0 + off, (a1 + old)); }
}

// func_08AD3F40(): the word 0x08D404D4 = func_08B1D7F0(0x08CB4A50, 0x08CB4A5C) the first time.
GT_FUNCTION(0x08AD3F40u, func_08AD3F40, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08D404D4u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4A50u, 0x08CB4A5Cu); result = answer_2;
    put(game, 0x08D404D4u, answer_2);
    return result;
}

GT_FUNCTION(0x08AD3F84u, func_08AD3F84, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6D70u);
    func_08B64654(game, self);
}

// func_089518F4 with other constants:
GT_FUNCTION(0x08AD3F94u, func_08AD3F94, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + 6u, static_cast<u16>(a1));
}

GT_FUNCTION(0x08AD3F9Cu, func_08AD3F9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD3FA4u, func_08AD3FA4, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 8u, value);
}

GT_FUNCTION(0x08AD3FACu, func_08AD3FAC, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 16u, value);
}

GT_FUNCTION(0x08AD3FB4u, func_08AD3FB4, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 12u, value);
}

GT_FUNCTION(0x08AD3FF8u, func_08AD3FF8, Word, (Game &game, u32 self)) {
    return func_08ABEA40(game, word(game, self + 0x14u), self);
}

} // namespace gt::game
