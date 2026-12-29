// Functions from 08AD0000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/shapes.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08AD0018(this): +0x60 = 0, then func_08AC0030(this) (tail call).
GT_FUNCTION(0x08AD0018u, func_08AD0018, Void, (Game &game, Ptr<Object_08A1AA24> a0)) {
    put(game, a0 + 96u, 0u);
    func_08AC0030(game, a0);
}

GT_FUNCTION(0x08AD0020u, func_08AD0020, Void, (Game &)) {
}

// Virtual call through slot +0x54 with the word at a1+4.
GT_FUNCTION(0x08AD0038u, func_08AD0038, Word, (Game &game, Ptr<Object_08AD0038> a0, Ptr<Object_08AD0038_1> a1)) {
    const Ptr<Object_08AD0038_vtable> vtable = a0->f0;
    const u32 method = vtable->f54;
    const u32 argument_value = a1->f4;
    low_word_before(game, vtable);
    return call_address(game, method, {a0, argument_value}).v0;
}

GT_FUNCTION(0x08AD0048u, func_08AD0048, Void, (Game &)) {
}

GT_FUNCTION(0x08AD0050u, func_08AD0050, Void, (Game &)) {
}

// func_08AD0058(this): counts a request (+0x60, under func_08B34888 / func_08B34B24 on this + 4); the first
// two go to func_08ABFAB8(this), from the fifth on to func_08ABFB14(this).
GT_FUNCTION(0x08AD0058u, func_08AD0058, Void, (Game &game, Ptr<Object_08ABFAB8> self)) {
    u32 count;
    bool late = false;
    {
        GT_FRAME(0x10u);
        (void)func_08B34888(game, address_of(self->f4));
        count = word(game, self + 0x60u);
        if (count != 0u) {
            late = static_cast<s32>(count + 1u) >= 5;
            put(game, self + 0x60u, count + 1u);
        }
        func_08B34B24(game, address_of(self->f4));
    }
    if (static_cast<s32>(count) < 2) func_08ABFAB8(game, self);
    else if (late) func_08ABFB14(game, self);
}

// func_08AD023C(this): constructor — base func_08ABFD0C(this, 0x08D77204, 0x08D771D0), vtable 0x08CD6B88,
// +0x60 = 0.
GT_FUNCTION(0x08AD023Cu, func_08AD023C, Void, (Game &game, Ptr<Object_08ACFF80> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08ABFD0C(game, pointer_cast<Object_08A1AA24>(self), table_08D77204, &g_08D771D0);
    }
    self->f0 = methods_08CD6B88;
    self->f60 = 0u;
}

// func_08AD0280(this): func_08B34888(this + 4), the word +0x60 = 1 when it was 0, then func_08B34B24(this + 4)
// (tail call).
GT_FUNCTION(0x08AD0280u, func_08AD0280, Void, (Game &game, Ptr<Object_08AD0280> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B34888(game, address_of(self->f4));
        if (word(game, self + 96u) == 0u) put(game, self + 96u, 1u);
    }
    func_08B34B24(game, address_of(self->f4));
}

// func_08AD02C8(this, t): unless a request is pending (+0x60, read under the lock at +0x4), virtual +0x48,
// +0x44 and then +0x0 (when +0x5D is set) or +0x28, with t.
GT_FUNCTION(0x08AD02C8u, func_08AD02C8, Void, (Game &game, Ptr<Object_08AD02C8> self, float t)) {
    {
        GT_FRAME(0x20u);
        (void)func_08B34888(game, address_of(self->f4));
        const u32 pending = word(game, self + 96u);
        (void)func_08B34B24(game, address_of(self->f4));
        call_pointer(game, self->f0->f48, {self});
        if (pending != 0u) return;
        call_slot(game, self, 0x44u, {self});
    }
    call_address(game, word(game, self->f0 + (u8_at(game, self + 93u) != 0u ? 0x0u : 0x28u)), {self}, {t});
}

// func_08AD039C(this) -> the virtual +0x50 (this, &{the table at 0x08CD6BE8, func_08AFAA04(),
// func_08AFAA1C()}).
GT_FUNCTION(0x08AD039Cu, func_08AD039C, Word, (Game &game, Ptr<Object_08AD039C> self)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), methods_08CD6BE8);
    put(game, frame.at(4u), func_08AFAA04(game));
    put(game, frame.at(8u), func_08AFAA1C(game));
    return call_pointer(game, self->f0->f50, {self, frame.at(0u)}).v0;
}

// 0x08AD03EC (a0 = this): the object's fields are set (-2 at +0, flags at +4..+F, 4.0f at +0x42C, zeros in between),
// 0x08B2DE38(sp, 0x20, 1) and 0x08B37640(this+0x11, 0x08CB49E0, sp) run, then 0x08CB4A00..+4 is copied to this+0x211
// and the byte at 0x08CB4A04 to this+0x215; v0 = the word at 0x08CB4A00.
GT_FUNCTION(0x08AD03ECu, func_08AD03EC, Word, (Game &game, Ptr<Object_08AD03EC> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    self->f0 = 0xFFFFFFFEu;
    self->f428 = 1u;
    self->f420 = 1u;
    self->f424 = 1u;
    self->f10 = 1u;
    self->f42C = 0x40800000u;
    self->fC = 1u;
    self->f8 = 0x20u;
    self->f4 = 0u;
    self->f6 = 0u;
    self->fD = 0u;
    self->fE = 0u;
    self->fF = 0u;
    self->f414 = 0u;
    self->f418 = 0u;
    self->f41C = 0u;
    self->f430 = 0u;
    func_08B2DE38(game, &local_0, 0x20u);
    gt_libc_sprintf(game, self + 0x11u, text_08CB49E0, address_of(local_0));
    for (u32 i = 0; i < 4u; ++i) self->f211[i] = table_08CB4A00[i];
    self->f215 = g_08CB4A04;
    return word(game, table_08CB4A00);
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
GT_FUNCTION(0x08AD058Cu, func_08AD058C, Void, (Game &game, Ptr<Object_08AD058C> self)) {
    const u32 ticks = self->f0 + 1u;
    const bool waiting = static_cast<s32>(ticks) < static_cast<s32>(self->f8);
    self->f0 = ticks;
    if (waiting) return;
    const u32 columns = self->f420;
    const u32 column = self->f418;
    self->f0 = 0xFFFFFFFEu;
    if (static_cast<s32>(column) < static_cast<s32>(columns - 1u)) {
        self->f418 = column + 1u;
        return;
    }
    const u32 rows = self->f424;
    const u32 row = self->f41C;
    if (static_cast<s32>(row) < static_cast<s32>(rows - 1u)) {
        self->f41C = row + 1u;
        self->f418 = 0u;
        return;
    }
    self->f4 = 0u;
    self->f41C = 0u;
    self->f418 = 0u;
}

// Progress ratio: count / total when the flag is set, else 1 (0 for a negative count with the flag).
GT_FUNCTION(0x08AD0608u, func_08AD0608, Float, (Game &game, Ptr<Object_08AD0608> self)) {
    const s32 count = static_cast<s32>(self->f0);
    float result = 0.0f;
    if (count < 0) {
        if (self->fC == 0u) result = 1.0f;
    } else {
        result = 1.0f;
        if (self->fC != 0u)
            result = static_cast<float>(count) / static_cast<float>(static_cast<s32>(self->f8));
    }
    return result;
}

// func_0889362C with other constants:
GT_FUNCTION(0x08AD0660u, func_08AD0660, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 4294967294u;
    return 4294967294u;
}

GT_FUNCTION(0x08AD066Cu, func_08AD066C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B7BB6C(game, a0 + 0x11u, a1);
}

GT_FUNCTION(0x08AD0674u, func_08AD0674, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B7BB6C(game, a0 + 0x211u, a1);
}

GT_FUNCTION(0x08AD067Cu, func_08AD067C, Void, (Game &game, Ptr<Object_08AD067C> self, u32 second, u32 first)) {
    self->f424 = first;
    self->f420 = second;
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
GT_FUNCTION(0x08AD07ECu, func_08AD07EC, Void, (Game &game, Ptr<Object_08AD07EC> self)) {
    GT_FRAME(0x10u);
    func_08B0CC04(game, address_of(self->f248));
    self->f248.f20.fF8.f0 = 0u;
    self->f248.f20.fF8.f4 = 0u;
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
    func_08B3252C(game, &g_08D69170);
}

GT_FUNCTION(0x08AD08A4u, func_08AD08A4, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        func_08B2F060(game);
    }
    const Ptr<Object_08AD08A4_object> object = g_08CFFAAC;
    const Ptr<Object_08AD08A4_table> table = object->f0;
    call_address(game, table->f20, {object});
}

GT_FUNCTION(0x08AD08D0u, func_08AD08D0, Void, (Game &)) {
}

// 0x08AD08D8: func_08B1A8D4(a0) and then func_08B1AB08(a0) run under a 0x10 frame; v0 = 0.
GT_FUNCTION(0x08AD08D8u, func_08AD08D8, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        func_08B1A8D4(game);
        func_08B1AB08(game);
    }
    return 0u;
}

// ---- 0x08AD0900: 0x08B1A8BC(0x08AD093C); 0x08B2ECAC(0x08CB4A18, 0x08AD08D8, 0); tail platform::register_exit_callback(that). ----
GT_FUNCTION(0x08AD0900u, func_08AD0900, Void, (Game &game)) {
    u32 handle;
    {
        GT_FRAME(0x10u);
        func_08B1A8BC(game, 0x08AD093Cu);
        handle = func_08B2ECAC(game, text_08CB4A18, 0x08AD08D8u, 0u);
    }
    platform::register_exit_callback(game, handle);
}

// ---- 0x08AD093C ---- Final shutdown: tears things down, then keeps calling platform::exit_game for ever.
GT_FUNCTION(0x08AD093Cu, func_08AD093C, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08B2E0B0(game);
    const u32 handle = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, handle);
    for (;;) platform::exit_game(game);
}

// 0x08AD096C: j 0x08B2E9F8; nop
GT_FUNCTION(0x08AD096Cu, func_08AD096C, Void, (Game &game)) {
    func_08B2E9F8(game);
}

GT_FUNCTION(0x08AD0974u, func_08AD0974, Void, (Game &game)) {
    func_08B2E98C(game);
}

GT_FUNCTION(0x08AD097Cu, func_08AD097C, Word, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    func_08AD40BC(game, pointer_cast<Object_08AD40BC>(self));
    self->f0 = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    return methods_08CD6BF8;
}

GT_FUNCTION(0x08AD09ACu, func_08AD09AC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    func_08AD40BC(game, pointer_cast<Object_08AD40BC>(self));
    self->f0 = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
}

GT_FUNCTION(0x08AD09DCu, func_08AD09DC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->f0 = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
}

GT_FUNCTION(0x08AD09ECu, func_08AD09EC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->f0 = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
}

GT_FUNCTION(0x08AD09FCu, func_08AD09FC, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    self->f0 = pointer_cast<Object_08AD0C9C_vtable>(methods_08CD6BF8);
    {
        GT_FRAME(0x10u);
        func_08AD414C(game, pointer_cast<Object_08AD40BC>(self));
    }
    func_08B64654(game, self);
}

// Draws the highlight of the entry selected by the object's index: a tinted quad over its picture.
GT_FUNCTION(0x08AD0A30u, func_08AD0A30, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    GT_FRAME(0x10u);
    render::set_clear_colour(game, 0.0f, 0.0f, 0.0f, 1.0f);
    render::clear(game, 2u);
    const u32 index = word(game, self + 0x68u);
    if (index >= 8u) return;
    const Ptr<Object_08AD0A30_entry> entry = word(game, (index << 2u) + self + 0x74u);
    if (entry == 0u) return;
    if (func_08AF6CE8(game, pointer_cast<Object_08AF6CE8>(entry)) == 0u) return;
    func_08AF6CE0(game, entry->f18);
    render::select_matrices(game, 1u);
    render::push_matrix(game);
    render::load_identity(game);
    render::orthographic(game, -240.0f, 240.0f, -136.0f, 136.0f, -1.0f, 1.0f);
    render::select_matrices(game, 0u);
    render::push_matrix(game);
    render::load_identity(game);
    render::disable(game, 0x6Au);
    render::disable(game, 0x70u);
    render::disable(game, 0x6Fu);
    render::disable(game, 0x6Cu);
    render::enable(game, 0x8002u);
    render::enable(game, 2u);
    render::set_blend_factors(game, 0x302u, 0x303u);
    if (g_08D404A0 == 0) {
        if (static_cast<u32>(func_08B6441C(game, &g_08D404A0)) != 0u) {
            g_08CDFB2C = -136.0f;
            g_08CDFB18 = -240.0f;
            g_08CDFB1C = -136.0f;
            g_08CDFB10->f0 = -240.0f;
            func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D404A0));
        }
    }
    render::send_pending(game);
    render::draw_textured_points(game, 4u, data_08C907B0, 4u, &g_08CDFB10, &g_08C90790, data_08C90750, float_at(game, self + 0x6Cu));
    render::select_matrices(game, 1u);
    render::pop_matrix(game);
    render::select_matrices(game, 0u);
    render::pop_matrix(game);
}

// func_08AD0C10(this): under the lock +0x4, the eight slots +0x74.. are emptied, each object closed
// (func_08AF75A0) and freed (func_08B35254).
GT_FUNCTION(0x08AD0C10u, func_08AD0C10, Void, (Game &game, Ptr<Object_08AD097C> self)) {
    {
        GT_FRAME(0x20u);
        (void)func_08B34888(game, address_of(self->f4));
        for (u32 k = 0u; k < 8u; ++k) {
            const Ptr<Object_08AD0C10_slot> slot = self + 116u + 4u * k;
            const Ptr<Object_0890153C> object = slot->f0;
            slot->f0 = 0u;
            if (object == 0u) continue;
            (void)func_08AF75A0(game, object);
            (void)gt_libc_free(game, object);
        }
    }
    func_08B34B24(game, address_of(self->f4));
}

// func_08AD0FAC with other constants:
GT_FUNCTION(0x08AD0F80u, func_08AD0F80, Void, (Game &game, Ptr<Object_08AD0F80> self)) {
    const u32 one = bits_of(1.0f);
    self->f1C = one;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = one;
    self->fC = 0u;
    self->f10 = one;
    self->f14 = one;
    self->f18 = one;
}

// 0x08AD0FAC: write 1.0f at +0x1C/+0x08/+0x10/+0x14/+0x18 and 0 at +0x00/+0x04/+0x0C.
GT_FUNCTION(0x08AD0FACu, func_08AD0FAC, Void, (Game &game, Ptr<Object_08AD0FAC> self)) {
    const u32 one = bits_of(1.0f);
    self->f1C = one;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = one;
    self->fC = 0u;
    self->f10 = one;
    self->f14 = one;
    self->f18 = one;
}

// 0x08AD0FD8 (a0 = a vector of three floats, a1 = three signed bytes): the bytes become floats at +0 / +4 / +8, the
// magnitude 0x08B4A720 answers (a1 is the third byte by then) is square-rooted, and the function ends in 0x08B4A5E8 with
// f12 = 1 / sqrt and a0 = the vector.
GT_FUNCTION(0x08AD0FD8u, func_08AD0FD8, Void, (Game &game, Ptr<Vector3> out, Ptr<Object_08AD0FD8_1> source)) {
    GT_FRAME(0x10u);
    const s32 x = source->f0;
    const s32 y = source->f1;
    const s32 z = source->f2;
    out->x = static_cast<float>(x);
    out->y = static_cast<float>(y);
    out->z = static_cast<float>(z);
    const float result = func_08B4A720(game, out);
    const float next_f0 = 1.0f / std::sqrt(result);
    frame.close();
    func_08B4A5E8(game, address_of(out->x), next_f0);
}

// func_08AD10F4(this, x): func_08B4BA68(x, this + 0x4C, &{0, 0, -1}) and (x, this + 0x58, &{0, 1, 0}).
GT_FUNCTION(0x08AD10F4u, func_08AD10F4, Void, (Game &game, Ptr<Object_08AD1040> self, Ptr<Vector4> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    put(game, frame.at(0x8u), std::bit_cast<u32>(-1.0f));
    bits(local_C.y) = std::bit_cast<u32>(1.0f);
    for (const u32 offset : {0x0u, 0x4u, 0xCu, 0x14u}) put(game, frame.at(offset), 0u);
    (void)func_08B4BA68(game, x, address_of(self->f4C), frame.at(0u));
    func_08B4BA68(game, x, address_of(self->f58), &local_C);
}

GT_FUNCTION(0x08AD11C4u, func_08AD11C4, Void, (Game &game, Ptr<Object_08AD11C4> a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = a0->f4;
    kept_f1 = a0->f18;
    if (!(kept_f0 < kept_f1)) kept_f0 = kept_f1;
    bits(a0->f4) = bits_of(kept_f0);
}

GT_FUNCTION(0x08AD1518u, func_08AD1518, Void, (Game &game, Ptr<Object_08AD1518> a0, u32 a1, u32 a2)) {
    func_08B4ACE0(game, a1, a0, a2);
}

// func_08AD1528(this): func_08B4E648(this + 0x40), then func_08B4E734(this, entry i (80 bytes) at
// +0x80), i the word at +0x1C0.
GT_FUNCTION(0x08AD1528u, func_08AD1528, Void, (Game &game, Ptr<Object_08AD1528> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B4E648(game, self + 0x40u);
    }
    const u32 i = self->f1C0;
    func_08B4E734(game, self, self + i * 80u + 0x80u);
}

// 0x08AD156C (a0 = the object): the object holds at most four records of 80 bytes from +0x80. When the count at
// +0x1C0 is below four it is incremented (the store sits in the call's delay slot), 0x08B4E734(new, previous) runs on
// the two records and the three floats at +0x40 / +0x44 / +0x48 are copied to the new one; v0 = the new record + 0x40.
// A full object changes nothing and answers the new record's offset instead (the `addiu` the test leaves in v0).
GT_FUNCTION(0x08AD156Cu, func_08AD156C, Word, (Game &game, Ptr<Object_08AD156C> self)) {
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(self->f1C0);
    const u32 next_offset = static_cast<u32>(count + 1) * 80u + 0x80u;
    const Ptr<Object_08AD156C_next> next = self + next_offset;
    const Ptr<Object_08AD156C_previous> previous = address_of(self->f80[count]);
    if (count >= 4) return next_offset;
    self->f1C0 = static_cast<u32>(count + 1);
    func_08B4E734(game, next, previous);
    const Ptr<Vector3> source_fields = address_of(previous->f40);
    const Ptr<Vector3> target_fields = address_of(next->f40);
    target_fields->x = source_fields->x;
    target_fields->y = source_fields->y;
    target_fields->z = source_fields->z;
    return target_fields;
}

// func_08AD1660(this): entry i (80 bytes) at +0x80: func_08B4E648, clears its +0x40 triple, then
// func_08B4E734(this, this + 0x40).
GT_FUNCTION(0x08AD1660u, func_08AD1660, Void, (Game &game, Ptr<Object_08AD1528> self)) {
    const Ptr<Object_08AD1660_entry> entry = address_of(self->f80[self->f1C0]);
    {
        GT_FRAME(0x10u);
        (void)func_08B4E648(game, entry);
    }
    entry->f40 = 0u;
    entry->f48 = 0u;
    entry->f44 = 0u;
    func_08B4E734(game, self, self + 0x40u);
}

GT_FUNCTION(0x08AD16C0u, func_08AD16C0, Void, (Game &game, Ptr<Object_08AD1528> object)) {
    {
        GT_FRAME(0x10u);
        object->f1C0 = 0u;
        func_08AD1528(game, object);
    }
    func_08AD1660(game, object);
}

// func_08AD1740(this, x, y, z): transforms (x, y, z) by the current entry (func_08B4A774), then
// func_08B4AA34(its +0x40, its +0x40, &result).
GT_FUNCTION(0x08AD1740u, func_08AD1740, Void, (Game &game, Ptr<Object_08AD1740> self, float f0, float f1, float f2)) {
    const Ptr<Object_08AD1740_entry> entry = address_of(self->f80[self->f1C0]);
    GT_FRAME(0x30u);
    put(game, frame.at(12u), std::bit_cast<u32>(f0));
    put(game, frame.at(16u), std::bit_cast<u32>(f1));
    put(game, frame.at(20u), std::bit_cast<u32>(f2));
    put(game, frame.at(24u), 0u);
      // what the original has in v0; both callees can leave it alone
    func_08B4A774(game, frame.at(12u), entry, frame.at(12u));
    for (u32 i = 0; i < 3u; ++i) put(game, frame.at(4u * i), word(game, frame.at(12u + 4u * i)));
    func_08B4AA34(game, address_of(entry->f40), address_of(entry->f40), frame.at(0u));
}

// Drops one entry of the 80-byte record list and passes the freed slot on.
GT_FUNCTION(0x08AD1960u, func_08AD1960, Void, (Game &game, Ptr<Object_08AD1960> self)) {
    s32 count = static_cast<s32>(self->f1C0);
    if (count > 0) {
        --count;
        self->f1C0 = static_cast<u32>(count);
    }
    const u32 index = static_cast<u32>(count);
    func_08B4E994(game, self, self + 0x40u, self + (index << 4) + (index << 6) + 0x80u);
}

// func_08AD1990(this, x, y, z): the current entry's matrix (80-byte entries at +0x80, index +0x1C0) set
// to the translation (x, y, z), then func_08B4E994(this, this + 0x40, that matrix).
GT_FUNCTION(0x08AD1990u, func_08AD1990, Void, (Game &game, Ptr<Object_08AD1990> self, float x, float y, float z)) {
    GT_FRAME(0x50u);
    {
        u32 object = self + self->f1C0 * 80u + 0x80u;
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
    func_08B4E994(game, self, self + 0x40u, self + self->f1C0 * 80u + 0x80u);
}

// func_08AD1A3C(this, x): func_08B4B114(x, &local, 0, 0, 0), func_08B4E9D4(current entry, &local), then
// func_08B4E994(this, this + 0x40, current entry) (80-byte entries at +0x80, index +0x1C0); that last
// callee leaves v0 alone, so the original returns index << 6.
GT_FUNCTION(0x08AD1A3Cu, func_08AD1A3C, Void, (Game &game, Ptr<Object_08AD1A3C> self, Ptr<Object_08AD1A3C_1> a1)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B4B114_1, local_0, 0u);
    (void)func_08B4B114(game, address_of(a1->f0), &local_0, 0.0f, 0.0f, 0.0f);
    (void)func_08B4E9D4(game, self + self->f1C0 * 80u + 0x80u, address_of(local_0));
      // the index scaling the original leaves in v0
    func_08B4E994(game, self, self + 0x40u, self + self->f1C0 * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1AB8u, func_08AD1AB8, Void, (Game &game, Ptr<Object_08AD1AB8> self, float f0)) {
    {
        GT_FRAME(0x10u);
        func_08B4F2E4(game, self + self->f1C0 * 80u + 0x80u, f0);
    }
    const u32 index = self->f1C0;
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    func_08B4E994(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B14u, func_08AD1B14, Void, (Game &game, Ptr<Object_08AD1B14> self, float f0)) {
    {
        GT_FRAME(0x10u);
        func_08B4F3B0(game, self + self->f1C0 * 80u + 0x80u, f0);
    }
    const u32 index = self->f1C0;
      // `sll v0, index, 6`: v0 still holds it when the tail call starts
    func_08B4E994(game, self, self + 0x40u, self + index * 80u + 0x80u);
}

GT_FUNCTION(0x08AD1B70u, func_08AD1B70, Void, (Game &game, Ptr<Object_08AD1B70> self, float f0)) {
    {
        GT_FRAME(0x10u);
        func_08B4F47C(game, self + self->f1C0 * 80u + 0x80u, f0);
    }
    const u32 index = self->f1C0;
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
GT_FUNCTION(0x08AD1BE4u, func_08AD1BE4, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    const u32 set = self->f58 | 1u;
    const u32 cleared = self->f59 & ~1u;
    self->f5A = 0u;
    self->f59 = static_cast<u8>(cleared);
    self->f58 = static_cast<u8>(set);
    return cleared;
}

GT_FUNCTION(0x08AD1C04u, func_08AD1C04, Void, (Game &)) {
}

GT_FUNCTION(0x08AD1C0Cu, func_08AD1C0C, Void, (Game &game, Ptr<Object_08AD1BE4> self, u32 value)) {
    self->f5C = value;
}

GT_FUNCTION(0x08AD1C14u, func_08AD1C14, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    a0->f74 = f0;
}

GT_FUNCTION(0x08AD1C1Cu, func_08AD1C1C, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    a0->f70 = f0;
}

GT_FUNCTION(0x08AD1C24u, func_08AD1C24, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    a0->f64 = std::bit_cast<u32>(f0);
}

// Stores the angle pi - 0.0087 * f12, clamped to [0, pi].
GT_FUNCTION(0x08AD1C2Cu, func_08AD1C2C, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(f0, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    a0->f68 = angle;
}

GT_FUNCTION(0x08AD1C80u, func_08AD1C80, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    a0->f60 = std::bit_cast<u32>(f0);
}

// func_08AD1C88(this, arg) -> the virtual +0x40 (this, &query) after func_08AD15FC(this->source
// (+0x78), &query, arg) fills a local query.
GT_FUNCTION(0x08AD1C88u, func_08AD1C88, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Vector3> a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local_0, 0u);
    (void)func_08AD15FC(game, self->f78, &local_0, a1);
    return call_pointer(game, self->f0->f40, {self, address_of(local_0)}).v0;
}

// Stores f12 at +0x54 when the flag byte is clear.
GT_FUNCTION(0x08AD1CCCu, func_08AD1CCC, Void, (Game &game, Ptr<Object_08AD1BE4> a0, u32 a1, float f0)) {
    if ((a1 & 0xFFu) == 0u) a0->f54 = f0;
}

// 0x08AD1CE0 (a0 = object): with the member +0x1C set, 1 when its virtual +0x24 answers non-zero; otherwise 0.
GT_FUNCTION(0x08AD1CE0u, func_08AD1CE0, Word, (Game &game, Ptr<Object_08AD1CE0> a0)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD1CE0_inner> inner = a0->f1C;
    u32 value = 0u;
    if (inner != 0u) {
        const Ptr<Object_08AD1CE0_vtable> vtable = inner->f0;
        if (call_pointer(game, vtable->f24, {inner}).v0 != 0u) value = 1u;
    }
    return value;
}

GT_FUNCTION(0x08AD1D2Cu, func_08AD1D2C, Float, (Game &game, Ptr<Object_08AD1D2C> self)) {
    return *self->f29C;
}

// func_08AD1D38(this, a, b) -> func_08AD6600(the word at +0x29C of the object at +0x78, this + 0x44, a, b),
// 0 without the object.
GT_FUNCTION(0x08AD1D38u, func_08AD1D38, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD1D38_1> a1, u32 a2)) {
    const Ptr<Object_08AD1518> object = self->f78;
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = func_08AD6600(game, object->f29C.f0, address_of(self->f44), a1, a2);
    }
    return result;
}

// func_08AD1D70(this, a, b, c) -> func_08AD650C(the word at +0x29C of the object at +0x78, this + 0x44,
// a, b, c), 0 without the object (as func_08AD1D38).
GT_FUNCTION(0x08AD1D70u, func_08AD1D70, Word, (Game &game, Ptr<Object_08AD1BE4> self, u32 a1, u32 a2, u32 a3)) {
    const Ptr<Object_08AD1518> object = self->f78;
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = func_08AD650C(game, object->f29C.f0, address_of(self->f44), a1, a2, a3);
    }
    return result;
}

GT_FUNCTION(0x08AD1DB0u, func_08AD1DB0, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 active = self->f5C;
    result = active;
    if (active == 0u) result = call_slot(game, self, 0x54u, {self}).v0;
    self->f44.f0 = 0u;
    return result;
}

GT_FUNCTION(0x08AD1DECu, func_08AD1DEC, Void, (Game &game, Ptr<Object_08AD1BE4> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->f0 = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
            func_08AD1DB0(game, self);
            func_08AB8888(game, pointer_cast<u32>(self));
        }
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD1E28u, func_08AD1E28, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    self->f0 = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    {
        GT_FRAME(0x10u);
        func_08AD1DB0(game, self);
    }
    return func_08AB8888(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08AD1E5Cu, func_08AD1E5C, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    u32 argument_value;
    {
        GT_FRAME(0x10u);
        self->f0 = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
        func_08AD1DB0(game, self);
        argument_value = false ? word(game, self + 4u) : self + 0u;
    }
    return func_08AB8888(game, pointer_cast<u32>(Ptr<Object_08AD1BE4>(argument_value)));
}

GT_FUNCTION(0x08AD1E90u, func_08AD1E90, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    a0->f50 = f0;
}

// Stores the value at +0x4C and, when it is not zero, tells the child.
GT_FUNCTION(0x08AD1F14u, func_08AD1F14, Void, (Game &game, Ptr<Object_08AD1BE4> self, float value)) {
    self->f44.f8 = value;
    if (value == 0.0f) return;
    const Ptr<Object_08AD1518> child = self->f78;
    if (child == 0u) return;
    func_08AD1E98(game, child, self);
}

// Raises the pending flag once, then updates through +0x78 while the value at +0x4C is not zero.
GT_FUNCTION(0x08AD1F48u, func_08AD1F48, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    u32 result = 0u;
    u32 state = self->f5A;
    if (state == 0u) {
        const u32 bits = self->f59 | 1u;
        state = 1u;
        self->f5A = 1u;
        self->f59 = static_cast<u8>(bits);
    }
    result = state;
    if (self->f44.f8 == 0.0f) return result;
    const Ptr<Object_08AD1518> child = self->f78;
    if (child == 0u) return child;
    return func_08AD1E98(game, child, self);
}

// 0x08AD1F9C (a0 = object, a1/a2/a3 = record): with the a0+0x29C registry check zero, release the
// old +0x1C member, create a new one from a2, store a1 at +4 and the flag byte at +0x23; v0 = 1 on
// success, 0 otherwise.
GT_FUNCTION(0x08AD1F9Cu, func_08AD1F9C, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> first, Ptr<Object_08AD1F9C_2> second, u32 flag)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD1F9C_2> member = address_of(first->f14);
    if (func_08AD5ED8(game, self->f29C.f0, bits(member->f8), second) == 0u) {
        const Ptr<Object_08AD5ED8_1> old = bits(member->f8);
        if (old != 0u) func_08AD6398(game, self->f29C.f0, pointer_cast<Object_08AD6334_1>(old));
        const Ptr<Object_08AD5ED8_1> created = func_08AD6D8C(game, self->f29C.f0, second);
        bits(member->f8) = created;
        if (created == 0u) {
        } else {
            created->f23 = static_cast<u8>(flag);
            created->f4 = first;
        }
    }
}

// 0x08AD5EC8(word(self + 0x29C)), then 0x08AD203C(self, a1, 0); the same member is reloaded and tail-called through
// 0x08AD5ED0.
GT_FUNCTION(0x08AD2060u, func_08AD2060, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD1BE4> argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08AD5EC8(game);
        func_08AD203C(game, self, argument_value, 0u);
    }
    func_08AD5ED0(game);
}

// Copies the vector at a1 into the member at +0x38.
GT_FUNCTION(0x08AD20A8u, func_08AD20A8, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20A8_1> source)) {
    const Ptr<Object_08AD20A8_result> member = address_of(self->f38);
    const u32 x = source->f0;
    self->f38.f0 = x;
    const u32 y = source->f4;
    member->f4 = y;
    const u32 z = source->f8;
    member->f8 = z;
    return member;
}

// func_08AD20A8 with other constants:
GT_FUNCTION(0x08AD20C8u, func_08AD20C8, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20C8_1> source)) {
    const Ptr<Object_08AD20C8_result> member = address_of(self->f20);
    const u32 x = source->f0;
    bits(self->f20.f0) = x;
    const u32 y = source->f4;
    member->f4 = y;
    const u32 z = source->f8;
    member->f8 = z;
    return member;
}

GT_FUNCTION(0x08AD20E8u, func_08AD20E8, Word, (Game &game, Ptr<Object_08AD1BE4> self, Ptr<Object_08AD20E8_1> source)) {
    const Ptr<Object_08AD20E8_result> member = address_of(self->f2C);
    const u32 x = source->f0;
    self->f2C.f0 = x;
    const u32 y = source->f4;
    member->f4 = y;
    const u32 z = source->f8;
    member->f8 = z;
    return member;
}

// --- 0x08AD2108: rotates two bytes of every entry of a 124-byte-strided chain of a table --------------------------------------
GT_FUNCTION(0x08AD2108u, func_08AD2108, Void, (Game &game, Ptr<Object_08AD1518> a0)) {
    const Ptr<Object_08C3DAA0> base = address_of(a0->f2A4);
    const s32 count = s16_at(game, base + 6u);
      // the `bltz` delay slot
    if (count < 0) return;
    Ptr<Object_08AD1BE4> entry = base + static_cast<u32>(count) * 124u + 0x0Cu;
    for (;;) {
        if (entry == 0u) return;
        const s32 next = entry->fE;
        const u8 low = entry->f58;
        const u8 high = entry->f59;
        entry->f58 = static_cast<u8>(low << 1);
        entry->f59 = static_cast<u8>((high << 1) | (high & 1u));
        entry = base + static_cast<u32>(next) * 124u + 0x0Cu;
        if (next < 0) return;
    }
}

// func_08AD2174(this, x): this+0x20 = the point func_08AD1518(owner +0x78, &p, x) gives; this+0x2C = the
// current entry's +0x40 point of the owner (80-byte entries at +0x80, index +0x1C0).
GT_FUNCTION(0x08AD2174u, func_08AD2174, Void, (Game &game, Ptr<Object_08AD1BE4> self, u32 a1)) {
    GT_FRAME(0x20u);
    (void)func_08AD1518(game, self->f78, frame.at(0u), a1);
    bits(self->f20.f0) = word(game, frame.at(0u));
    self->f20.f8 = word(game, frame.at(8u));
    self->f20.f4 = word(game, frame.at(4u));
    const Ptr<Object_08AD1518> owner = self->f78;
    const Ptr<Object_08AD2174_point> point = address_of(owner->fC0[owner->f1C0]);
    put(game, frame.at(0u), point->f0);
    put(game, frame.at(4u), point->f4);
    self->f2C.f0 = point->f0;
    self->f2C.f8 = point->f8;
    self->f2C.f4 = point->f4;
}

// 0x08AD2204 (a0 = the owner): walks a list of 124-byte nodes that starts at owner + 0x2A4 (the head index is the signed
// halfword at +6, every node's next index the signed halfword at +0xE; a negative index ends the list). Per node: a counter
// byte at +0x5B (set to 1 first when the float at +0x4C is not 0.0) counts down and the walk goes on; at zero the node's
// link object at +0x1C gets bytes +0x1E, +0x1F cleared and 0x08C3DD14(list, node) answers the node to continue from (0 ends).
// v0 = the last index loaded (or the head index shifted by 7 for a negative head, the node base when the head node is 0,
// 0 when the helper answered 0).
GT_FUNCTION(0x08AD2204u, func_08AD2204, Void, (Game &game, Ptr<Object_08AD1518> a0)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C3DAA0> list = address_of(a0->f2A4);
    const s32 head = s16_at(game, list + 6u);
    if (head < 0) {
        return;
    }
    const Ptr<Object_08AD2204_head_base> head_base = list + static_cast<u32>(head) * 124u;
    Ptr<Object_08AD1BE4> node = address_of(head_base->fC);
    if (node == 0u) return;
    for (;;) {
        if (node->f44.f8 != 0.0f) node->f5B = 1u;  // the original's c.eq.s: NaN counts as different
        const u32 count = node->f5B;
        Ptr<Object_08AD1BE4> current = node;  // the node whose next index is read
        if (count != 0u) {
            node->f5B = count - 1u;
        } else {
            const Ptr<Object_08AD2204_link> link = bits(node->f14.f8);
            if (link != 0u) {
                link->f1E = 0u;
                link->f1F = 0u;
            }
            current = func_08C3DD14(game, list, node);
            if (current == 0u) return;  // v0 = 0
        }
        const s32 next = current->fE;
        if (next < 0) return;
        node = list + static_cast<u32>(next) * 124u + 0xCu;
        if (node == 0u) return;
    }
}

// 0x08AD230C (a0 = self, a1 = a value): sets the floats and words of a 0x60-byte object (f0 = 5 at +0x70, 1 at +0x60 / +0x64 / +0x74,
// zero bytes at +0x58..+0x5C, the value at +0x78) and calls 0x08AD5EBC(frame + 0x24), whose two words at frame + 0x24 / + 0x28 are
// stored at +0x44 / +0x48. The rest of the object's floats are set to the constants the asm uses (0.0, 0x4C088344 and 1.0).
// v0 = self + 0x2C and v1 = self + 0x38 as the asm leaves them.
GT_FUNCTION(0x08AD230Cu, func_08AD230C, Void, (Game &game, Ptr<Object_08AD230C> self, Ptr<Object_08AD230C_1> value)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    float kept_f20 = 0.0f;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08AD1F9C_2, local_24, 0x24u);
    kept_f0 = 5.0f;
    kept_f20 = 1.0f;
    const Ptr<Object_08AD230C_region> region = address_of(self->f20);
    self->f78 = value;
    self->f70 = kept_f0;
    self->f60 = kept_f20;
    self->f64 = kept_f20;
    self->f74 = kept_f20;
    self->f5A = 0u;
    self->f5B = 0u;
    self->f5C = 0u;
    self->f68 = 0u;
    self->f6C = 0u;
    func_08AD5EBC(game, &local_24);
    kept_f1 = 0.0f;
    const u32 stored_a = local_24.f0;
    const u32 stored_b = local_24.f4;
    const float constant = std::bit_cast<float>(0x4C088344u);
    kept_f0 = constant;
    self->f20.f0 = kept_f1;
    region->f4 = kept_f0;
    region->f8 = kept_f1;
    self->f20.fC = kept_f1;
    self->f20.f14 = kept_f1;
    self->f20.f10 = kept_f1;
    self->f20.f18 = kept_f1;
    self->f20.f20 = kept_f1;
    self->f20.f1C = kept_f1;
    region->f34 = kept_f1;
    region->f24 = stored_a;
    region->f28 = stored_b;
    region->f30 = kept_f20;
    region->f2C = kept_f1;
    self->f14 = 0u;
    self->f58 = 0u;
    self->f59 = 0u;
}

// Per-frame update of the node list at self+0x2A4: dt, clamped to [0, 1] and scaled by pi/2, gives a strength through 08B49CC8.
// At or below 0 the nodes' child objects are cleared; above it the nodes are brought up to date and their children get flags and values.
GT_FUNCTION(0x08AD2438u, func_08AD2438, Void, (Game &game, Ptr<Object_08AD1518> self, u32 flag, float, float dt)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Vector3, local_0, 0u);
    float delta = dt;
    if (delta < 0.0f) delta = 0.0f;
    const float quarter_turn = float_of(0x3FC90FDBu);
    const float turn = delta < 1.0f ? psp_mul(delta, quarter_turn) : quarter_turn;
    const float strength = func_08B49CC8(game, turn);
    const Ptr<Object_08C3DAA0> list = address_of(self->f2A4);
    // The nodes are 0x7C bytes; a level is the index of the next one, negative at the end.
    const auto node_at = [list](s32 level) { return list + static_cast<u32>(level) * 0x7Cu + 0x0Cu; };
    s32 level = s16_at(game, list + 0x06u);
    if (strength <= 0.0f) {
        while (level >= 0) {
            const Ptr<Object_08AD1BE4> node = node_at(level);
            if (node == 0u) break;
            const Ptr<Object_08AD2204_link> child = bits(node->f14.f8);
            if (child != 0u) {
                child->f1F = 0u;
                child->f8 = 0.0f;
                child->fC = 0.0f;
            }
            level = node->fE;
        }
        return;
    }
    const auto update_child = [&](Ptr<Object_08AD2204_link> child, Ptr<Object_08AD1BE4> node) {
        const u32 high = node->f59;
        const u32 low = node->f58;
        const u32 shared = node->f5C;
        const u32 combined = high & (low | ~(high >> 1u));
        u32 second = high & 1u;
        if (shared != 0u) second = (combined & 1u) | (child->f1F != 0u ? 1u : 0u);
        child->f1E = low & 1u;
        child->f1F = second;
        const float momentum = psp_mul(strength, node->f44.f8);
        if (momentum == 0.0f) {
            child->fC = momentum;
            child->f8 = 0.0f;
            return;
        }
        func_08B4AA68(game, &local_0.x, address_of(node->f20.f0), address_of(self->f1D0.f40.x));
        float length = std::sqrt(func_08B4A720(game, &local_0));
        const float limit = node->f70;
        if (length < limit) length = limit;
        const float scaled = psp_mul(momentum, limit / length);
        const float magnitude = std::fabs(psp_mul(scaled, node->f74));
        child->fC = scaled;
        child->f8 = magnitude;
    };
    while (level >= 0) {
        const Ptr<Object_08AD1BE4> node = node_at(level);
        if (node == 0u) break;
        const u32 target = node->f44.f0;
        const bool same = node->f14.f0 == target && node->f14.f4 == node->f44.f4;
        if (!same) {
            if (target != 0u) {
                func_08AD1F9C(game, self, node, address_of(node->f44), flag);
            } else {
                func_08AD203C(game, self, node, flag);
            }
            const u32 filled = node->f44.f0;
            const u32 paired = node->f44.f4;
            const Ptr<Object_08AD2204_link> created = bits(node->f14.f8);
            node->f14.f0 = filled;
            node->f14.f4 = paired;
            if (created != 0u) created->f21 = node->f5C != 0u ? 1u : 0u;
            if (created == 0u) {
                level = node->fE;
                continue;
            }
        }
        const Ptr<Object_08AD2204_link> child = bits(node->f14.f8);
        if (child != 0u) update_child(child, node);
        level = node->fE;
    }
}

// func_08AD1C2C with other constants:
GT_FUNCTION(0x08AD26D8u, func_08AD26D8, Void, (Game &game, Ptr<Object_08AD1BE4> a0, float f0)) {
    const float pi = std::bit_cast<float>(0x40490FDBu);
    float angle = hot::psp_mul(f0, std::bit_cast<float>(0xBC0EFA35u)) + pi;
    if (angle < 0.0f) {
        angle = 0.0f;
    } else if (!(angle < pi)) {
        angle = pi;
    }
    a0->f6C = angle;
}

GT_FUNCTION(0x08AD272Cu, func_08AD272C, Word, (Game &game, Ptr<Object_08AD1518> self)) {
    u32 result = 0u;
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const Ptr<Object_08AD272C_sync> sync = address_of(self->f29C);
    const Ptr<Object_08C3DAA0> pool = address_of(self->f2A4);
    GT_FRAME(0x20u);

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        Ptr<Object_08AD1BE4> node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            func_08AD22D4(game, self, node);
            const s32 next = s16(node->f6);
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
        low_word_before(game, vptr); result = call_table(game, vptr, 0u, {object}).v0;
        object -= kNodeSize;
    }
    const Ptr<Object_08AD272C_listener> listener = sync->f4;
    if (listener != 0u) {
        result = call_pointer(game, *listener->f0, {listener, sync->f0}).v0;
        sync->f0 = 0u;
        sync->f4 = 0u;
    }
    return result;
}

// func_08AD2848(self): under the lock at o + 0x40B0 (o = self->+0x78): func_08AD5EC8(o->+0x29C), func_08AD22D4(o, self),
// func_08AD5ED0(o->+0x29C).
GT_FUNCTION(0x08AD2848u, func_08AD2848, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    const Ptr<Object_08AD1518> owner = self->f78;
    const u32 lock = owner + 0x40B0u;
    GT_FRAME(0x10u);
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
GT_FUNCTION(0x08AD28A8u, func_08AD28A8, Void, (Game &game, Ptr<Object_08AD1518> self, Ptr<Object_08AD28A8_1> entry)) {
    const Ptr<Object_08AD28A8_field> field = entry->f4;
    const Ptr<Object_08AD28A8_base> base = address_of(field->f20);
    const Ptr<Object_08AD1040> state_block = address_of(self->f1D0);
    GT_FRAME(0x90u);
    GT_LOCAL(Vector3, local_0, 0u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    const float one = 1.0f;
    // The object's virtual slot 8, then field[0x50] into the entry.
    const u32 slot8 = entry->f0->f8;
    const float amount = base->f34;
    call_pointer(game, slot8, {entry, 0u}, {amount});
    const float direct = base->f30;
    const Ptr<Vector3> scratch = address_of(self->f1D0.f40);
    entry->f10 = direct;
    const float geometry = func_08AD11E4(game, scratch, self + 0x234u, address_of(base->f0), field + 0x2Cu);
    entry->f14 = geometry;
    // The frame's vector and the object's axis length.
    func_08B4AA68(game, &local_0.x, address_of(base->f0), address_of(scratch->x));
    const float length = func_08B4A720(game, &local_0);
    const float inverse = 1.0f / std::sqrt(length);
    float magnitude = hot::psp_mul(length, inverse);  // the jal's delay slot: f21 = length x (1 / sqrt(length))
    func_08B4A5E8(game, &local_0.x, inverse);
    func_08B4E734(game, frame.at(0x20u), state_block);
    func_08B4ACE0(game, address_of(local_C), frame.at(0x20u), base);
    // The angle: sqrt(y^2 + z^2) / object[0x254] below 1 takes sqrt(1 - (y / scale)^2) with the sign of -z, else -z.
    const float y = local_C.x;
    const float z = local_C.z;
    const float scale = self->f254;
    float angle_x = y;
    float angle_z = -z;
    if (std::sqrt(y * y + z * z) / scale < one) {
        angle_x = y / scale;
        angle_z = std::copysign(std::fabs(std::sqrt(one - angle_x * angle_x)), angle_z);
    }
    if (self->f27A == 0u) angle_z = std::fabs(angle_z);
    const float ratio = func_08B4A430(game, angle_x, angle_z);
    entry->f18 = hot::psp_mul(ratio, std::bit_cast<float>(0x3F22F983u));
    // The entry's gain: field[0x60], ramped by field[0x64] between field[0x68] and field[0x6C].
    float gain = field->f60;
    if (field->f64 < one) {
        const Ptr<Vector3> ramp = field + 0x38u;  // the asm's $v0
        local_C.x = ramp->x;
        local_C.y = ramp->y;
        local_C.z = ramp->z;
        const float moved = func_08B4A9A0(game, &local_0, &local_C);
        const float projected = func_08B49F3C(game, moved);
        const float limit = field->f6C;
        if (projected < limit) {
            const float lower = field->f68;
            const float upper = field->f64;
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
        const u32 slot = entry->f0->fC;
        call_pointer(game, slot, {entry, 0u}, {gain});
    }
    const float ceiling = field->f70;
    if (magnitude < ceiling) magnitude = ceiling;
    const Ptr<Object_08AD28A8_table> table = entry->f0;  // read in the jal's delay slot, before the call
    const float answer = func_08AD23E4(game, self, magnitude, self->f260);
    const u32 slot = table->fC;
    call_pointer(game, slot, {entry, 1u}, {hot::psp_mul(answer, state_block->f74)});
}

// func_08AD2B50(self, f12 = dt): under the lock self + 0x40B0 (func_08B344E0, released by the tail call func_08B3457C). With the byte self[0x279] set it is cleared and the chain of 124-byte records starting at index (signed halfword) self[0x2A4 + 6] (record k at self + 0x2A4 + 0xC + 124 * k, the next index is the signed halfword at +0xE, the chain ends at a negative one) runs the virtual slot 0x58 of every record.
// Then p = self + 0x1D0: func_08AD1040(p), s5 = the byte p[0x79] (cleared before func_08AD2204(self)), func_08AD2438(self, 0; f12 = dt, f13 = (self[0x278] ? 1.0f : 0.0f) * p[0x70]); the bit set s4 = func_08AD6EBC(self[0x29C]) and func_08AD5EC8(self[0x29C]); for every index s1 >= 0 of s4 (func_08B2A868(s4, 0), then (s4, s1 + 1)): q = func_08C3DCC4(self[0x29C] + 8, s1), func_08AD28A8(self, q) and, when the byte q[0x21] is zero, the virtual slot 0x10 of q answers a float (f0) added squared to f20.
// self[0x26C] = sqrt(f20); with s5 non-zero func_08AD11C4(self + 0x27C); self[0x27C] = self[0x26C]; func_08AD1374(self + 0x27C; f12 = dt); func_08AD665C(self[0x29C]; f12 = self[0x280] * self[0x264]), func_08AD5ED0(self[0x29C]), func_08AD2108(self) and the unlock.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (index >= 0) {`; `while (record != 0u) {`; `if (index < 0) break;`; `if (byte_u(rt, q + 0x21u) == 0u) {`
GT_FUNCTION(0x08AD2B50u, func_08AD2B50, Void, (Game &game, Ptr<Object_08AD1518> self, float dt)) {
    GT_FRAME(0x30u);
    const u32 lock = self + 0x40B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08C3DAA0> base = address_of(self->f2A4);
    const Ptr<Object_08AD1040> current_record = address_of(self->f1D0);
    if (self->f279 != 0u) {
        self->f279 = 0u;
        s32 index = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, base + 6u)))));
        if (index >= 0) {
            Ptr<Object_08AD2B50_record> record = base + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
            while (record != 0u) {
                call_pointer(game, record->f0->f58, {record});
                index = signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(record->fE))));
                record = base + ((static_cast<u32>(index) << 7u) - (static_cast<u32>(index) << 2u)) + 0xCu;
                if (index < 0) break;
            }
        }
    }
    const Ptr<Object_08AD1040> p = current_record;
    func_08AD1040(game, p);
    const u32 s5 = p->f79;
    p->f79 = 0u;
    func_08AD2204(game, self);
    const float scale = self->f278 != 0u ? 1.0f : 0.0f;
    func_08AD2438(game, self, 0u, dt, hot::psp_mul(scale, p->f70));
    float sum = 0.0f;
    const u32 set = func_08AD6EBC(game, self->f29C.f0);
    func_08AD5EC8(game);
    s32 s1 = signed_of(func_08B2A868(game, set, 0u));
    while (s1 >= 0) {
        const Ptr<Object_08AD28A8_1> q = func_08C3DCC4(game, self->f29C.f0 + 8u, static_cast<u32>(s1));
        func_08AD28A8(game, self, q);
        if (q->f21 == 0u) {
            const float r = call_slot(game, q, 0x10u, {q}).f0;
            sum = sum + hot::psp_mul(r, r);
        }
        s1 = signed_of(func_08B2A868(game, set, static_cast<u32>(s1) + 1u));
    }
    const float root = std::sqrt(sum);
    self->f26C = root;
    const Ptr<Object_08AD11C4> velocity = address_of(self->f27C);
    if (s5 != 0u) (void)func_08AD11C4(game, velocity);
    velocity->f0 = bits(self->f26C);
    func_08AD1374(game, pointer_cast<Object_08AD1374>(velocity), dt);
    const float f0 = velocity->f4;
    func_08AD665C(game, self->f29C.f0, hot::psp_mul(f0, self->f264));
    func_08AD5ED0(game);
    func_08AD2108(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08AD2D48(shared_ptr *out, x) -> out: a shared pointer to x's object at +0x2A4 (func_08C3DB68),
// prepared by func_08AD230C, with a 20-byte control block (vtable 0x08CD6CD8, counts 1 / 1, deleter
// 0x08AD2848) registered by func_08B8E380; empty without it.
GT_FUNCTION(0x08AD2D48u, func_08AD2D48, Void, (Game &game, Ptr<Object_08AB86C0> out, Ptr<Object_08AD230C_1> x)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD230C> object = func_08C3DB68(game, address_of(x->f2A4));
    if (object == 0u) {
        out->f0 = 0u;
        out->f4 = 0u;
        return;
    }
    (void)func_08AD230C(game, object, x);
    out->f0 = object;
    const Ptr<Object_08C3DB14> control = static_cast<u32>(func_08B62344(game, 20u));
    control->f0 = methods_08CD6CD8;
    control->f4 = 1u;
    control->f10 = 0x08AD2848u;
    control->f8 = 1u;
    control->fC = object;
    out->f4 = control;
    (void)func_08B8E380(game, out + 0x4u, object, object, 1u);
}

GT_FUNCTION(0x08AD2E04u, func_08AD2E04, Word, (Game &game, Ptr<Object_08AD1518> self)) {
    u32 result = 0u;
    constexpr u32 kNodeSize = 0x7Cu;
    constexpr u32 kPoolObjects = 0x80u;
    const u32 lock = self + 0x40B0u;
    const Ptr<Object_08AD272C_sync> sync = address_of(self->f29C);
    const Ptr<Object_08C3DAA0> pool = address_of(self->f2A4);
    GT_FRAME(0x20u);

    gt_libc_page_heap_heap_lock(game, lock);
    func_08AD5EC8(game);
    const s32 head = s16_at(game, pool);
    if (head >= 0) {
        Ptr<Object_08AD1BE4> node = pool + static_cast<u32>(head) * kNodeSize + 0xCu;
        while (node != 0u) {
            func_08AD22D4(game, self, node);
            const s32 next = s16(node->f6);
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
        low_word_before(game, vptr); result = call_table(game, vptr, 0u, {object}).v0;
        object -= kNodeSize;
    }
    const Ptr<Object_08AD272C_listener> listener = sync->f4;
    if (listener != 0u) {
        result = call_pointer(game, *listener->f0, {listener, sync->f0}).v0;
        sync->f0 = 0u;
        sync->f4 = 0u;
    }
    return result;
}

// 0x08AD2F20 (a0 = self): sixteen-bit fields -1 at +4, +6, +8, +0xC, +0xE and 0 at +0xA, the vtable at +0, two
// 0x08AD5EBC sub-constructors at +0x14 and +0x44, 1.0f at +0x50 and 0x4C088344 at +0x24, zeros to +0x78; v0 = self+0x2C.
GT_FUNCTION(0x08AD2F20u, func_08AD2F20, Word, (Game &game, Ptr<Object_08AD1BE4> self)) {
    GT_FRAME(0x10u);
    self->fE = 0xFFFFu;
    self->f6 = 0xFFFFu;
    self->f8 = 0xFFFFu;
    self->fA = 0u;
    self->fC = 0xFFFFu;
    self->f4 = 0xFFFFu;
    self->f0 = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    func_08AD5EBC(game, address_of(self->f14));
    self->f14.f8 = 0.0f;
    func_08AD5EBC(game, address_of(self->f44));
    self->f50 = 1.0f;
    self->f44.f8 = 0.0f;
    self->f54 = 0.0f;
    self->f20.f0 = 0.0f;
    self->f20.f4 = 0x4C088344u;
    self->f20.f8 = 0u;
    self->f2C.f0 = 0u;
    self->f2C.f8 = 0u;
    self->f2C.f4 = 0u;
    self->f38.f0 = 0u;
    self->f38.f8 = 0u;
    self->f38.f4 = 0u;
    self->f78 = 0u;
    return self + 0x2Cu;
}

// func_08AD2FE8(this): constructor — vtable 0x08CD6C70, the ids +0x4..+0xE (-1, slot +0xA = 0), two
// func_08AD5EBC members (+0x14, +0x44), scale +0x50 = 1, the range +0x24 = 3.58e7, the rest cleared.
GT_FUNCTION(0x08AD2FE8u, func_08AD2FE8, Void, (Game &game, Ptr<Object_08AD1BE4> self)) {
    for (const u32 at : {14u, 6u, 8u}) put16(game, self + at, 0xFFFFu);
    self->fA = 0u;
    self->fC = 0xFFFFu;
    self->f4 = 0xFFFFu;
    self->f0 = pointer_cast<Object_08AD1BE4_0>(methods_08CD6C70);
    GT_FRAME(0x10u);
    (void)func_08AD5EBC(game, address_of(self->f14));
    self->f14.f8 = 0.0f;
    (void)func_08AD5EBC(game, address_of(self->f44));
    self->f50 = 1.0f;
    self->f44.f8 = 0.0f;
    self->f54 = 0.0f;
    self->f20.f0 = 0.0f;
    self->f20.f4 = 0x4C088344u;
    for (const u32 at : {40u, 44u, 52u, 48u, 56u, 64u, 60u, 120u}) put(game, self + at, 0u);
}

// 08AD30B0: init of the object at a0: sub-initialisers, the float/flag fields, a 0xA0 buffer into +0x29C via 08AD6AB8,
// one-time init of 0x08D77260/0x08D77268, then 08C3DECC and 08B28DCC.
GT_FUNCTION(0x08AD30B0u, func_08AD30B0, Word, (Game &game, Ptr<Object_08AD1528> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        func_08AD16C0(game, self);
        func_08AD1098(game, address_of(self->f1D0));
        self->f260 = float_of(0x42480000u);
        self->f268 = float_of(0x3F800000u);
        self->f250 = float_of(0x3F800000u);
        self->f254 = float_of(0x3F800000u);
        self->f258 = float_of(0x3F800000u);
        self->f25C = float_of(0x3F800000u);
        self->f264 = float_of(0x3F800000u);
        self->f27A = 1u;
        self->f26C = 0u;
        self->f270 = 0u;
        self->f272 = 0u;
        self->f274 = 0u;
        self->f276 = 0u;
        self->f278 = 0u;
        self->f279 = 0u;
        func_08AD0FAC(game, address_of(self->f27C));
        const Ptr<Object_08AD6AB8> buffer = static_cast<u32>(func_08B62344(game, 0xA0u));
        func_08AD6AB8(game, buffer, 0x80u, 0x18u);
        self->f29C.f0 = buffer;
        if (g_08D77260 == 0) {
            if (static_cast<u32>(func_08B6441C(game, &g_08D77260)) != 0u) {
                g_08D77268 = methods_08CD6CF0;
                func_08B64494(game, pointer_cast<Object_08B64494>(&g_08D77260));
            }
        }
        self->f29C.f4 = &g_08D77268;
        func_08C3DECC(game, address_of(self->f2A4));
        result = func_08B28DCC(game, address_of(self->f40B0));
        self->f1D0.f70 = 0x3F800000u;
    }
    return result;
}

// func_08AD3310(const vector *v, name) -> the first 32-byte entry whose name (+0x10) is name
// (func_08B35FD8), else 0.
GT_FUNCTION(0x08AD3310u, func_08AD3310, Word, (Game &game, Ptr<Object_08AD3310> vector, Ptr<u8> name)) {
    const auto count = static_cast<s32>(vector->f4);
    GT_FRAME(0x20u);
    Ptr<Object_08AD3310_result> entry = vector->f0;
    for (s32 i = 0; i < count; ++i, ++entry) {
        if (gt_libc_strcmp(game, address_of(entry->f10[0u]), name) == 0u) {
            return entry;
        }
    }
    return 0u;
}

// func_08AD337C(table = a0, name = a1): table[0] points at count = table[4] entries of 0x20 bytes whose name byte is at +0x10. When func_08AD3310(table, name) answers non-zero v0 = 0. Otherwise the first entry with an empty name byte gets the name
// (func_08B7C830(entry + 0x10, name, 0xF), byte +0x1F = 0) and v0 = the entry; no free entry (or a count <= 0) gives 0.
// Branches the routes do not take (checked against the asm by hand): func_08AD3310 answering non-zero, a count <= 0 and a table without a free entry.
GT_FUNCTION(0x08AD337Cu, func_08AD337C, Word, (Game &game, Ptr<Object_08AD3310> table, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    const u32 known = func_08AD3310(game, table, name);
      // the delay slot of the bnez: both paths
    if (known != 0u) return 0u;
    const s32 count = signed_of(table->f4);
    if (count <= 0) return 0u;
    const Ptr<Object_08AD3310_result> base = table->f0;
    for (s32 i = 0; i < count; ++i) {
        const u32 offset = 0x20u * static_cast<u32>(i);
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(base->f10[offset]))) != 0u) continue;
        func_08B7C830(game, address_of(base->f10[offset]), name, 0xFu);
        table->f0->f1F[offset] = 0u;
        return offset + table->f0;
    }
    return 0u;
}

// 0x08AD34E0 (a0 = a container): for each of the container's +0x4 entries, 0x08AB93B4 runs on the entry (32 bytes at
// +0 + 32 * index) and the entry's byte +0x10 is cleared; the count is re-read every round, and v0 ends as the last entry (the
// count when the loop never runs).
GT_FUNCTION(0x08AD34E0u, func_08AD34E0, Word, (Game &game, Ptr<Object_08AD34E0> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AC8CF0_result> result = self->f4;
    if (static_cast<s32>(result) > 0) {
        for (u32 index = 0u;;) {
            const u32 offset = index << 5;
            ++index;
            func_08AB93B4(game, self->f0 + offset);
            const Ptr<Object_08AC8CF0_result> entry = self->f0 + offset;
            entry->f10 = 0u;
            result = entry;
            if (static_cast<s32>(index) >= static_cast<s32>(self->f4)) break;
        }
    }
    return result;
}

GT_FUNCTION(0x08AD354Cu, func_08AD354C, Word, (Game &game)) {
    return func_08C1A0C4(game, pointer_cast<Object_08C1A0C4>(&g_08D404AC));
}

// func_088053D4 with other constants:
GT_FUNCTION(0x08AD3558u, func_08AD3558, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return func_08C3DF88(game, &g_08D404AC, text_08CB4A20, text_08CB4A30);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08C3DFCC(game, &g_08D404AC);
    return 0xFFFFu;
}

// 0x08AD3638: releases the three owned pointers of a0: the one at +0x1C (its vtable's slot +4 is called on it first, then it is cleared),
// then +0x20 and +0x24 through 0x08B61FC0 (each cleared). Every release stores 0 in its slot; v0 is the last value or callee result.
GT_FUNCTION(0x08AD3638u, func_08AD3638, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B1CEF0> first = self->f1C;
    self->f18 = 0u;
    if (first != 0u) {
        const Ptr<Object_08AD3638_vtable> vtable = first->f0;
        call_address(game, vtable->f4, {first});
    }
    const Ptr<Object_08B1CF70_1> second = self->f20;
    self->f1C = 0u;
    if (second != 0u) func_08B61FC0(game, second);
    const Ptr<u32> third = self->f24;
    self->f20 = 0u;
    if (third != 0u) func_08B61FC0(game, third);
    self->f24 = 0u;
}

// func_08AD36AC(this, n): when n differs from +0x18: func_08AD3638(this), +0x18 = n, +0x20 = func_08B6461C(n << 4), +0x1C = a new
// 56-byte object (func_08B62344) constructed by func_08B1CFC8(object, +0x20, n), +0x24 = func_08B6461C(n << 2).
GT_FUNCTION(0x08AD36ACu, func_08AD36AC, Void, (Game &game, Ptr<Object_08AC9240> self, u32 n)) {
    if (self->f18 == n) return;
    GT_FRAME(0x10u);
    (void)func_08AD3638(game, self);
    self->f18 = n;
    self->f20 = static_cast<u32>(func_08B6461C(game, n << 4));
    const Ptr<Object_08B1CEF0> object = static_cast<u32>(func_08B62344(game, 56u));
    (void)func_08B1CFC8(game, object, self->f20, n);
    self->f1C = object;
    self->f24 = static_cast<u32>(func_08B6461C(game, n << 2));
}

// func_08AD372C(this, name, i, value): slot i of the +0x24 array = value, and the table +0x1C maps the 64-bit
// hash of name (func_08B1D1F4) to i (func_08B1D348).
GT_FUNCTION(0x08AD372Cu, func_08AD372C, Void, (Game &game, Ptr<Object_08AC9240> self, Ptr<u8> name, u32 i, u32 a3)) {
    self->f24[i] = a3;
    const Ptr<Object_08B1CEF0> table = self->f1C;
    GT_FRAME(0x10u);
    const u64 hash = func_08B1D1F4(game, name);
    const auto sign = static_cast<u32>(static_cast<s32>(i) >> 31);
    func_08B1D348(game, table, name, static_cast<u32>(hash), static_cast<u32>(hash >> 32), i, sign);
}

// func_08AD3798(this, x) -> -1, or func_08B1D1BC(this[7], r) once r = func_08B1D080(this[7], x, func_08B1D1F4(x) as a 64-bit value) is not negative.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a negative func_08B1D080 result (answers -1).
GT_FUNCTION(0x08AD3798u, func_08AD3798, Word, (Game &game, Ptr<Object_08AD3798> self, u32 x)) {
    const Ptr<Object_08B1CEF0> target = self->f1C;
    GT_FRAME(0x10u);
    const u64 pair = func_08B1D1F4(game, x);
    const u32 r = func_08B1D080(game, target, x, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    if (static_cast<s32>(r) < 0) {
        return 0xFFFFFFFFu;
    }
    return func_08B1D1BC(game, self->f1C, r);
}

// func_08AD37F8(this, i) -> the word table[i] (table at +0x24).
GT_FUNCTION(0x08AD37F8u, func_08AD37F8, Word, (Game &game, Ptr<Object_08AD37F8> a0, u32 a1)) {
    return a0->f24[a1];
}

GT_FUNCTION(0x08AD380Cu, func_08AD380C, Void, (Game &game, Ptr<Object_08AC9240> self)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        func_08AD3638(game, self);
        member = self->f30.f0;
    }
    if (member == 0u) return;
    func_08B64654(game, member);
}

// 0x08AD388C (a0 = object): 0x08C3E064(this, this), then the block +0x10..+0x24 and +0x30..+0x38 is zeroed.
// v0 = the address of the second block (this + 0x30).
GT_FUNCTION(0x08AD388Cu, func_08AD388C, Word, (Game &game, Ptr<Object_08AD388C> self)) {
    GT_FRAME(0x10u);
    func_08C3E064(game, pointer_cast<Object_0886B5A4>(self), self);
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f20 = 0u;
    self->f1C = 0u;
    self->f24 = 0u;
    self->f30 = 0u;
    self->f38 = 0u;
    self->f34 = 0u;
    return self + 0x30u;
}

// func_08AD38E4(this): func_08C3E064(this, this), then +0x10, +0x14, +0x18, +0x1C, +0x20, +0x24, +0x30, +0x38, +0x34 = 0.
GT_FUNCTION(0x08AD38E4u, func_08AD38E4, Void, (Game &game, Ptr<Object_0886B5A4> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08C3E064(game, self, self);
    }
    for (const u32 offset : {16u, 20u, 24u, 28u, 32u, 36u, 48u, 56u, 52u}) put(game, self + offset, 0u);
}

// Returns the element at index*48 in the array at word(a0+0x14), or 0 when a1 is negative or outside the
// unsigned count at word(a0+0x10).
GT_FUNCTION(0x08AD393Cu, func_08AD393C, Word, (Game &game, Ptr<Object_08AD393C> base, u32 index)) {
    if (static_cast<s32>(index) < 0 || index >= base->f10) {
        return 0u;
    }
    return base->f14 + ((index << 6) - (index << 4));
}

// 0x08AD3970: scans the table at a0 (count at +0x10, base at +0x14, 0x30-byte records) and returns the index of the first record for which
// 0x08B35FD8(record, a1) returns 0; -1 when none does or the count is 0.
GT_FUNCTION(0x08AD3970u, func_08AD3970, Word, (Game &game, Ptr<Object_08AD393C> table, Ptr<u8> key)) {
    GT_FRAME(0x20u);
    const u32 count = table->f10;
    s32 answer = -1;
    if (count != 0u) {
        Ptr<Object_08AD3970_record> record = table->f14;
        for (u32 index = 0u; index != count; ++index) {
            const u32 status = gt_libc_strcmp(game, record->f0, key);
            ++record;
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
    const Ptr<Object_08AD3B40_object> object = g_08D404CC;
    return object != 0u ? u32(object->f10) : 0u;
}

GT_FUNCTION(0x08AD3BA4u, func_08AD3BA4, Word, (Game &game, Ptr<u8> key)) {
    const Ptr<Object_08AD393C> head = g_08D404CC;
    if (head == 0u) {
        return 0u;
    }
    u32 found;
    {
        GT_FRAME(0x10u);
        found = func_08AD3970(game, head, key);
    }
    return func_08AD393C(game, head, found);
}

// Field 0x18 of the object in a global, or 0 without one.
GT_FUNCTION(0x08AD3BF8u, func_08AD3BF8, Word, (Game &game)) {
    const Ptr<Object_08AD3BF8_object> object = g_08D404CC;
    return object != 0u ? u32(object->f18) : 0u;
}

GT_FUNCTION(0x08AD3CDCu, func_08AD3CDC, Void, (Game &game, Ptr<Object_08AD3CDC> a0, u32 a1)) {
    u32 answer = 0u;
    if (a1 == 0u) return;
    answer = a0->f0;
    const u32 next_a1 = a1 + (answer);
    if (answer == 0u) return;
    a0->f0 = next_a1;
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
    answer = g_08D404D4; result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    answer_2 = func_08B1D7F0(game, text_08CB4A50, text_08CB4A5C); result = answer_2;
    g_08D404D4 = answer_2;
    return result;
}

GT_FUNCTION(0x08AD3F84u, func_08AD3F84, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    func_08B64654(game, self);
}

// func_089518F4 with other constants:
GT_FUNCTION(0x08AD3F94u, func_08AD3F94, Void, (Game &game, Ptr<Object_08AD3F94> a0, u32 a1)) {
    a0->f6 = static_cast<u16>(a1);
}

GT_FUNCTION(0x08AD3F9Cu, func_08AD3F9C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD3FA4u, func_08AD3FA4, Void, (Game &game, Ptr<Object_08AD3FA4> self, u32 value)) {
    self->f8 = value;
}

GT_FUNCTION(0x08AD3FACu, func_08AD3FAC, Void, (Game &game, Ptr<Object_08AD3FAC> self, u32 value)) {
    self->f10 = value;
}

GT_FUNCTION(0x08AD3FB4u, func_08AD3FB4, Void, (Game &game, Ptr<Object_08AD3FB4> self, u32 value)) {
    self->fC = value;
}

GT_FUNCTION(0x08AD3FF8u, func_08AD3FF8, Word, (Game &game, Ptr<Object_08ABEA40_1> self)) {
    return func_08ABEA40(game, self->f14, self);
}

} // namespace gt::game
