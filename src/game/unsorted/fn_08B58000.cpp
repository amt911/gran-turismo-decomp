// Functions from 08B58000 on, in address order.
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6D.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/commands.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;

// func_08B580F0(f12 = angle, s_out, c_out): the angle times 0x3C360B61 (2 / pi) reduced by a multiple of 4 (vf2iz of a
// quarter, times 4) and turned into sin and cos by vrot.p [S, C]; S000 to s_out, S001 to c_out.
GT_FUNCTION(0x08B580F0u, func_08B580F0, Void, (Game &game, u32 a0, u32 a1, float f0)) {
    u32 kept_v1 = 0u;
    kept_v1 = std::bit_cast<u32>(f0);
    vfpu::move_to(game.ctx, kept_v1, 0x00u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x20u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x40u, 0x00u, 0x20u, 1u);  // vmul.s S002, S000, S001
    vfpu::load_half(game.ctx, 0x00u, 0x3400u);                                // vfim.s S000, 0.25
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x40u, 0x00u, 1u);  // vmul.s S001, S002, S000
    vfpu::float_to_int(game.ctx, 17u, 0x20u, 0x20u, 0u, 1u);                  // vf2iz.s S001, S001, 0
    vfpu::int_to_float(game.ctx, 0x20u, 0x20u, 0u, 1u);                       // vi2f.s S001, S001, 0
    vfpu::load_half(game.ctx, 0x00u, 0x4400u);                                // vfim.s S000, 4
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x20u, 0x00u, 1u);  // vmul.s S001, S001, S000
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x40u, 0x40u, 0x20u, 1u);  // vsub.s S002, S002, S001
    vfpu::rotation(game.ctx, 0u, 0x40u, 2u, 1u);                              // vrot.p C000, S002, [S, C]
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, a0);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, a1);
}

// func_08B581BC(x): the float at +0xC4 of the state = x clamped to [0, K], K the float at 0x08CB61D0.
GT_FUNCTION(0x08B581BCu, func_08B581BC, Void, (Game &game, float value)) {
    float bound = 0.0f;
    if (value < bound) {
        value = bound;
    } else {
        bound = g_08CB61D0;
        if (bound < value) value = bound;
    }
    g_08D6CEC4 = value;
}

GT_FUNCTION(0x08B581F4u, func_08B581F4, Void, (Game &game, float f0, float f1, float f2, float f3)) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08B57E40(game, f0, f1, f2, f3);
    g_08D6CEA4 = answer;
}

// func_08B58218(mask = a0): pushes a six-word command block on the graphics display list (state = 0x08D6CE00, list pointer state[0x5C], the block pointer state[0x60] moves down 0x18). func_08B59118(state, 0x3C) is called first. t7 = 0 and t8 = 1; mask & 2: t7 = state[0xA4] with its top byte cleared and t8 = 0x101; mask & 0x10: t8 |= 0x200, t7 |= state[0xDC] << 24;
// mask & 4: t8 |= 0x400 and s0 = trunc(state[0xC4] * state[0xC8]) & 0xFFFF (when the product is >= the float at 0x08CB61D4 the constant is subtracted first and bit 31 is set in the integer: the unsigned conversion), otherwise s0 = 0.
// The block at a0 = state[0x60] - 0x18 gets halfwords 0 at +4 / +6 and s0 at +8, and the block at a2 = state[0x60] - 0xC halfwords state[0xB0] / state[0xB2] / s0 at +4 / +6 / +8; t7 is stored at a0[0] and a2[0]. The list gets 0xD3000000 | t8 & 0xFFFFFF, 0x10000000 | (a0 >> 24) << 16, 0x01000000 | a0 & 0xFFFFFF, 0x1280011C, 0x04060002, 0xD3000000 and the pointer moves on 0x18; v0 = the old list pointer.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (limit <= product) {`.
GT_FUNCTION(0x08B58218u, func_08B58218, Word, (Game &game, u32 mask)) {
    GT_FRAME(0x10u);
    func_08B59118(game, hot::kGuState, 0x3Cu);
    u32 t7 = 0u;
    u32 t8 = 1u;
    if ((mask & 2u) != 0u) {
        t7 = word(game, hot::kGuState + 0xA4u) & 0x00FFFFFFu;
        t8 = 0x101u;
    }
    if ((mask & 0x10u) != 0u) {
        t8 |= 0x200u;
        t7 |= word(game, hot::kGuState + 0xDCu) << 24;
    }
    u32 s0 = 0u;
    if ((mask & 4u) != 0u) {
        float product = hot::psp_mul(float_at(game, hot::kGuState + 0xC4u), float_at(game, hot::kGuState + 0xC8u));
        const float limit = g_08CB61D4;
        t8 |= 0x400u;
        u32 converted;
        if (limit <= product) {
            product = product - limit;
            converted = truncated_word(product) | 0x80000000u;
        } else {
            converted = truncated_word(product);
        }
        s0 = converted & 0xFFFFu;
    }
    const u32 third = word(game, hot::kGuState + 0x60u);
    const u32 half_b0 = u16_at(game, hot::kGuState + 0xB0u);
    const u32 half_b2 = u16_at(game, hot::kGuState + 0xB2u);
    const Ptr<Object_08B58218_a0> a0 = third - 0x18u;
    const Ptr<Object_08B58218_a2> a2 = third - 0xCu;
    put(game, hot::kGuState + 0x60u, a0);
    a0->f4 = 0u;
    a0->f6 = 0u;
    a0->f8 = s0;
    put(game, third - 0xCu, t7);
    a2->f4 = half_b0;
    a2->f6 = half_b2;
    a2->f8 = s0;
    put(game, third - 0x18u, t7);
    const Ptr<Object_08B58218_result> list = word(game, hot::kGuState + 0x5Cu);
    list->f0 = render::command(Command::Clear, t8);
    list->f4 = render::base_of(a0);
    list->f8 = render::command(Command::Vertices, a0);
    list->fC = render::command(Command::VertexFormat, 0x80011Cu);
    list->f10 = render::draw(6u, 2u);
    list->f14 = render::command(Command::Clear);
    put(game, hot::kGuState + 0x5Cu, list + 0x18u);
    return list;
}

// func_08B583FC(r, g, b): state +0x108 = b << 16 | g << 8 | r; bit 11 of the flags only when +0xFC is 778.
GT_FUNCTION(0x08B583FCu, func_08B583FC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 answer = 0u;
    const u32 colour = ((a2 & 0xFFu) << 16) | ((a1 & 0xFFu) << 8) | (a0 & 0xFFu);
    const u32 mode = word(game, hot::kGuState + 252u);
    put(game, hot::kGuState + 264u, colour);
    if (mode == 778u) {
        answer = word(game, hot::kGuFlags) | 2048u;
        put(game, hot::kGuFlags, answer);
    }
}

// func_08B58444(a, b): state +0xF8 = a, +0xFC = b; bit 11 of the flags.
GT_FUNCTION(0x08B58444u, func_08B58444, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuState + 248u, a0);
    put(game, hot::kGuFlags, flags | 2048u);
    put(game, hot::kGuState + 252u, a1);
}

// Calls func_08B57E40 and stores its answer at the state block (+0x108 and +0x104). When the state's word at +0xF8 or
// +0xFC is 0x30A, the flag word at +0x6C gains bit 0x800; the answer is that flag word, else the +0xFC word.
GT_FUNCTION(0x08B58464u, func_08B58464, Word, (Game &game, float f0, float f1, float f2, float f3)) {
    GT_FRAME(0x10u);
    const u32 answer = func_08B57E40(game, f0, f1, f2, f3);
    put(game, hot::kGuState + 0x108u, answer);
    put(game, hot::kGuState + 0x104u, answer);
    const u32 f8 = word(game, hot::kGuState + 0xF8u);
    const u32 fc = word(game, hot::kGuState + 0xFCu);
    if (f8 == 0x30Au || fc == 0x30Au) {
        const u32 flags = word(game, hot::kGuFlags) | 0x800u;
        put(game, hot::kGuFlags, flags);
        return flags;
    } else {
        return fc;
    }
}

GT_FUNCTION(0x08B584B4u, func_08B584B4, Void, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Ptr<Object_08B584B4_kept_v1> kept_v1 = 0u;
    kept_v1 = pointer_cast<Object_08B584B4_kept_v1>(&g_08D6CE00);
    answer = kept_v1->f6C;
    kept_v1->f100 = a0;
    answer_2 = answer | (0x800u);
    kept_v1->f6C = answer_2;
}

// func_08B584D0(a, b, c): state +0x100 = a, +0xF8 = b, +0xFC = c; bit 11 of the flags.
GT_FUNCTION(0x08B584D0u, func_08B584D0, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuState + 256u, a0);
    put(game, hot::kGuFlags, flags | 2048u);
    put(game, hot::kGuState + 248u, a1);
    put(game, hot::kGuState + 252u, a2);
}

// Leaf: packs the low bytes of a0, a1, a2 into the word at 0x08D6CE00+0x104 (a2:a1:a0); if the word at +0xF8 is 0x30A, sets 0x800 in the word at +0x6C. v0 is 0x30A, or the new +0x6C word when set.
GT_FUNCTION(0x08B584F4u, func_08B584F4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const Ptr<Object_08B584F4_base> base = pointer_cast<Object_08B584F4_base>(&g_08D6CE00);
    const u32 packed = ((a2 & 0xFFu) << 16) | ((a1 & 0xFFu) << 8) | (a0 & 0xFFu);
    const u32 state = base->fF8;
    base->f104 = packed;
    if (state != 0x30Au) return;
    const u32 flags = base->f6C | 0x800u;
    base->f6C = flags;
}

// func_08B5853C(selector = a0 - 0x42, value = a1): a dispatch table at 0x08C957AC of 0x68 entries (0x08B58590 when the
// selector is 0x68 or more), each choosing the three codes handed to func_08B584D0 and the two colours handed to
// func_08B584F4(a, a, a) and the tail jump to func_08B583FC(b, b, b); some entries take their colours from the low byte of
// value (one of them its complement).
GT_FUNCTION(0x08B5853Cu, func_08B5853C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 selector = a0 - 0x42u;
    const u32 value = a1 & 0xFFu;
    GT_FRAME(0x10u);
    // 0: 0x08B58590, 1: 0x08B58578, 2: 0x08B585A8, 3: 0x08B585C0, 4: 0x08B585DC, 5: 0x08B585F4, 6: 0x08B5860C,
    // 7: 0x08B58624, 8: 0x08B5863C, 9: 0x08B58654, 10: 0x08B5866C, 11: 0x08B58684, 12: 0x08B5869C, 13: 0x08B586B4,
    // 14: 0x08B586CC.
    static constexpr u8 kHandler[0x68] = {
        7,  0,  0,  0,  0,  0,  4,  0,  0,  0,  0,  0,  0,  0,  0,  0,  8,  0,  2,  0,  0,  0,  5,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  9,  0,  3,  0,  0,  0,  6,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0,  0,  0,  12, 0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  13, 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  14, 0,  0,  0,  10, 11,
    };
    const unsigned handler = selector < 0x68u ? kHandler[selector] : 0u;
    u32 first = 0x400u;
    u32 second = 0x302u;
    u32 third = 0x303u;
    u32 left = 0xFFu;
    u32 right = 0xFFu;
    switch (handler) {
    case 1u:
        first = 0x401u;
        second = 0x302u;
        third = 0x302u;
        break;
    case 2u:
        second = 0x304u;
        third = 0x305u;
        break;
    case 3u:
        left = value;
        right = (~value) & 0xFFu;
        second = 0x30Au;
        third = 0x30Au;
        break;
    case 4u:
        second = 0x302u;
        third = 0x30Au;
        break;
    case 5u:
        second = 0x304u;
        third = 0x30Au;
        break;
    case 6u:
        left = value;
        second = 0x30Au;
        third = 0x30Au;
        break;
    case 7u:
        first = 0x402u;
        second = 0x30Au;
        third = 0x302u;
        break;
    case 8u:
        first = 0x402u;
        second = 0x30Au;
        third = 0x304u;
        break;
    case 9u:
        first = 0x402u;
        second = 0x30Au;
        third = 0x30Au;
        right = value;
        break;
    case 10u:
        left = value;
        second = 0x30Au;
        third = 0x30Au;
        right = 0u;
        break;
    case 11u:
        second = 0x30Au;
        third = 0x30Au;
        left = 0u;
        right = value;
        break;
    case 12u:
        second = 0x30Au;
        third = 0x302u;
        left = 0u;
        break;
    case 13u:
        second = 0x30Au;
        third = 0x304u;
        left = 0u;
        break;
    case 14u:
        first = 0x401u;
        second = 0x30Au;
        third = 0x30Au;
        left = value;
        right = value;
        break;
    default:
        break;
    }
    func_08B584D0(game, first, second, third);
    func_08B584F4(game, left, left, left);
    frame.close();
    func_08B583FC(game, right, right, right);
}

// func_08B58718(x): func_08B5853C(a0, clamp(trunc(x * K), 0, 255)), K the float at 0x08CB61D8 (tail call).
GT_FUNCTION(0x08B58718u, func_08B58718, Void, (Game &game, u32 a0, float f0)) {
    const float scaled = hot::psp_mul(f0, g_08CB61D8);
    const auto truncated = static_cast<s32>(truncated_word(scaled));
    const s32 clamped = truncated > 0 ? (truncated < 255 ? truncated : 255) : 0;
    func_08B5853C(game, a0, static_cast<u32>(clamped) & 255u);
}

// func_08B58744(a, b, c): records them (+0xF0 word, +0xF4 and +0xF5 bytes) and appends the command 0xDB000000 | c << 16 | b << 8 | a & 7.
GT_FUNCTION(0x08B58744u, func_08B58744, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const Ptr<Object_08B58744_list> list = word(game, hot::kGuListPointer);
    const u32 command = render::command(Command::AlphaTest, ((a2 & 0xFFu) << 16) | ((a1 & 0xFFu) << 8) | (a0 & 7u));
    put(game, hot::kGuState + 240u, a0);
    put8(game, hot::kGuState + 244u, static_cast<u8>(a1));
    put8(game, hot::kGuState + 245u, static_cast<u8>(a2));
    list->f0 = command;
    put(game, hot::kGuListPointer, list + 4u);
}

// func_08B5877C(x): func_08B58744(a0, clamp(trunc(x * K), 0, 255), 255), K the float at 0x08CB61DC (tail call).
GT_FUNCTION(0x08B5877Cu, func_08B5877C, Void, (Game &game, u32 a0, float f0)) {
    const float scaled = hot::psp_mul(f0, g_08CB61DC);
    const auto truncated = static_cast<s32>(truncated_word(scaled));
    const s32 clamped = truncated > 0 ? (truncated < 255 ? truncated : 255) : 0;
    func_08B58744(game, a0, static_cast<u32>(clamped), 255u);
}

// func_08B587A8(n): state +0xC0 = n; appends 0xDE000000 | n & 7.
GT_FUNCTION(0x08B587A8u, func_08B587A8, Void, (Game &game, u32 a0)) {
    const Ptr<u32> list = word(game, hot::kGuListPointer);
    put(game, hot::kGuState + 192u, a0);
    *list = render::command(Command::DepthTest, a0 & 7u);
    put(game, hot::kGuListPointer, list + 4u);
}

// func_08B587D0(x): state +0x78 = x; bit 8 of the flags.
GT_FUNCTION(0x08B587D0u, func_08B587D0, Void, (Game &game, u32 a0)) {
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuState + 120u, a0);
    put(game, hot::kGuFlags, flags | 256u);
}

GT_FUNCTION(0x08B587ECu, func_08B587EC, Word, (Game &game)) {
    return g_08D6CE78;
}

// func_08B587F8(x): state +0x74 = x; bit 8 of the flags.
GT_FUNCTION(0x08B587F8u, func_08B587F8, Void, (Game &game, u32 a0)) {
    const u32 flags = word(game, hot::kGuFlags);
    put(game, hot::kGuState + 116u, a0);
    put(game, hot::kGuFlags, flags | 256u);
}

// Sets bits of the mask at +0x48 (new ones are recorded at +0x44) and of +0x70; marks dirty. Returns the old +0x70.
GT_FUNCTION(0x08B58814u, func_08B58814, Word, (Game &game, Ptr<Object_08B58814> self, u32 bits)) {
    const u32 mask = self->f48;
    const u32 previous = self->f70;
    const u32 present = bits & mask;
    const u32 next = previous | bits;
    if (bits != present) {
        const u32 changed = self->f44;
        const u32 dirty = self->f6C;
        self->f48 = bits | mask;
        self->f6C = dirty | 1u;
        self->f44 = changed | (bits ^ present);
        self->f70 = next;
    } else if (previous != next) {
        const u32 dirty = self->f6C;
        self->f70 = next;
        self->f6C = dirty | 1u;
    }
    return previous;
}

// func_08B5894C(x): float +0xCC of the state = x, then func_08B58B5C(state) (tail call).
GT_FUNCTION(0x08B5894Cu, func_08B5894C, Void, (Game &game, float f0)) {
    put_float(game, hot::kGuState + 204u, f0);
    func_08B58B5C(game, hot::kGuState);
}

// func_08B58960(x, y): floats +0x138 and +0x13C of the state = x, y, then func_08B58B5C(state) (tail call).
GT_FUNCTION(0x08B58960u, func_08B58960, Void, (Game &game, float f0, float f1)) {
    put_float(game, hot::kGuState + 312u, f0);
    put_float(game, hot::kGuState + 316u, f1);
      // v0 holds the state address when the tail call starts
    func_08B58B5C(game, hot::kGuState);
}

// func_08B58978(a, b, c, d): halfwords +0x140..+0x146 of the state = a..d; bit 3 of the flags.
GT_FUNCTION(0x08B58978u, func_08B58978, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 flags = word(game, hot::kGuFlags);
    put16(game, hot::kGuState + 320u, static_cast<u16>(a0));
    put(game, hot::kGuFlags, flags | 8u);
    put16(game, hot::kGuState + 322u, static_cast<u16>(a1));
    put16(game, hot::kGuState + 324u, static_cast<u16>(a2));
    put16(game, hot::kGuState + 326u, static_cast<u16>(a3));
}

// func_08B58A54(a, b, c, d): halfwords +0x130..+0x136 of the state = a..d, then func_08B589A0(state) (tail call).
GT_FUNCTION(0x08B58A54u, func_08B58A54, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put16(game, hot::kGuState + 304u, static_cast<u16>(a0));
    put16(game, hot::kGuState + 306u, static_cast<u16>(a1));
    put16(game, hot::kGuState + 308u, static_cast<u16>(a2));
    put16(game, hot::kGuState + 310u, static_cast<u16>(a3));
    func_08B589A0(game, hot::kGuState);
}

// func_08B58A74(flag): appends 0xE7000000 | (flag & 0xFF == 0).
GT_FUNCTION(0x08B58A74u, func_08B58A74, Void, (Game &game, u32 a0)) {
    const Ptr<Object_08B58A74_list> list = word(game, hot::kGuListPointer);
    const u32 command = render::command(Command::DepthKept, (a0 & 0xFFu) == 0u ? 1u : 0u);
    list->f0 = command;
    put(game, hot::kGuListPointer, list + 4u);
      // left in v0, and hot_leaves' wrapper passes it on
}

// 0x08B58AA0: appends the one-word command 0xE8 (~a0) to the display list at 0x08D6CE00 + 0x5C and stores a0
// at +0xA8; v0 = the value that was at +0xA8.
GT_FUNCTION(0x08B58AA0u, func_08B58AA0, Void, (Game &game, u32 a0)) {
    const Ptr<Object_08B58AA0_pointer> pointer = word(game, hot::kGuState + 0x5Cu);
    const u32 command = render::command(Command::ColourKept, ~a0);
    put(game, hot::kGuState + 0xA8u, a0);
    pointer->f0 = command;
    put(game, hot::kGuState + 0x5Cu, pointer + 4u);
}

// func_08B58AD0(r, g, b, a): func_08B58AA0 with the colour of the four nonzero flags: 0xFF in the byte of each one set.
GT_FUNCTION(0x08B58AD0u, func_08B58AD0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 colour = ((a0 & 0xFFu) != 0u ? 0xFFu : 0u) | ((a1 & 0xFFu) != 0u ? 0xFF00u : 0u) |
                                 ((a2 & 0xFFu) != 0u ? 0x00FF0000u : 0u) | ((a3 & 0xFFu) != 0u ? 0xFF000000u : 0u);
    func_08B58AA0(game, colour);
}

// 0x08B58B10 (a0 = a selector byte): platform::display_set_frame_buf(0, 0, 0, 1) for 0; for 1 the three fields at 0x08D6CE00 + 0x80 / 0x98 / 0x84
// (word, halfword, word) go to it as (a0, a1, a2) with a3 = 1; any other selector returns with v0 = 1.
GT_FUNCTION(0x08B58B10u, func_08B58B10, Void, (Game &game, u32 a0)) {
    const u32 selector = a0 & 0xFFu;
    constexpr u32 kBlock = &g_08D6CE00;
    if (selector == 0u) {
        platform::display_set_frame_buf(game, 0u, 0, 0, 1);
    } else if (selector == 1u) {
        platform::display_set_frame_buf(game, word(game, kBlock + 0x80u), u16_at(game, kBlock + 0x98u), word(game, kBlock + 0x84u), 1);
    }
}

// func_08B58C9C(a0, a1, a2, a3): records a draw's parameters in the state (+0xB8 a0, +0xBC a1, +0xC8 the float at 0x08CB61FC, +0xCC 0, halfwords +0xD0
// a2, +0xD2 a3, +0xD4 (a2 + 63) & ~63), appends two commands (0x9E000000 | a0, 0x9F000000 | a0's top byte << 16 | the low 11 bits of the rounded a2) and
// tail calls func_08B58B5C(state, the new write pointer, a2, a3, the second command, the rounded a2, the first command, the old write pointer).
GT_FUNCTION(0x08B58C9Cu, func_08B58C9C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const Ptr<Object_08B58C9C_list> list = word(game, hot::kGuListPointer);
    const float value = g_08CB61FC;
    const u32 rounded = (a2 + 0x3Fu) & ~0x3Fu;
    const u32 second = render::command(Command::DepthWidth, ((a0 >> 24) << 16) | (rounded & 0x7FFu));
    const u32 first = render::command(Command::Depth, a0);
    put(game, hot::kGuState + 0xBCu, a1);
    put_float(game, hot::kGuState + 0xC8u, value);
    put16(game, hot::kGuState + 0xD0u, static_cast<u16>(a2));
    put16(game, hot::kGuState + 0xD2u, static_cast<u16>(a3));
    put(game, hot::kGuState + 0xB8u, a0);
    put(game, hot::kGuState + 0xCCu, 0u);
    put16(game, hot::kGuState + 0xD4u, static_cast<u16>(rounded));
    list->f0 = first;
    list->f4 = second;
    put(game, hot::kGuListPointer, list + 8u);
    func_08B58B5C(game, hot::kGuState);
}

// func_08B58D08(a0, a1, a2, a3): the graphics library records a draw buffer / region: it appends five command words to the display list (pointer kGuState + 0x5C: 0x9C000000 | a0 & 0xFFFFFF, 0x9D000000 | a0 >> 24 << 16 |
// (a2 + 0x3F) & ~0x3F & 0x7FF, 0xD2000000 | a1 & 3, 0x15000000, 0x16000000 | (a3 - 1) << 10 | (a2 - 1), each field masked as the `ins` instructions do), keeps a0 / a1 / a2 / a3 / the rounded width
// in the state block (+0x9C, +0xA0, +0xB0, +0xB2, +0xB4), the scaled offsets (+0xAC, +0xAE), the viewport fields (+0x134, +0x136, +0x130, +0x132 and the floats at +0x14C..+0x160, the two constants at 0x08CB6200 /
// 0x08CB6204), sets bit 2 of the flag word (+0x6C) and ends with the tail call func_08B589A0(kGuState, flags). v0 = v1 = 0x08CB0000 (the `lui`s of the constant loads).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B58D08u, func_08B58D08, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 s2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(a2)));
    const u32 s1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(a3)));
    const Ptr<Object_08B58D08_list> list = word(game, hot::kGuState + 0x5Cu);
    u32 v1 = render::command(Command::PictureWidth, (a0 >> 24) << 16);
    u32 t6 = a2 + 0x3Fu;
    u32 t1 = render::command(Command::RegionEnd, ((a3 - 1u) & 0x3FFu) << 10);
    t6 &= ~0x3Fu;
    const u32 scaled_height = (0x1000u - s1) << 3;
    const u32 scaled_width = (0x1000u - s2) << 3;
    const u32 t2 = render::command(Command::Picture, a0);
    v1 = (v1 & ~0x7FFu) | (t6 & 0x7FFu);
    const u32 t4 = render::command(Command::PictureFormat, a1 & 3u);
    t1 = (t1 & ~0x3FFu) | ((a2 - 1u) & 0x3FFu);
    const u32 t5 = render::command(Command::RegionStart);
    put16(game, hot::kGuState + 0xACu, scaled_width);
    put16(game, hot::kGuState + 0xAEu, scaled_height);
    put(game, hot::kGuState + 0xA0u, a1);
    put(game, hot::kGuState + 0x9Cu, a0);
    put16(game, hot::kGuState + 0xB0u, a2);
    put16(game, hot::kGuState + 0xB2u, a3);
    put16(game, hot::kGuState + 0xB4u, t6);
    list->f4 = v1;
    list->f0 = t2;
    list->f8 = t4;
    list->fC = t5;
    list->f10 = t1;
    const u32 flags = word(game, hot::kGuFlags) | 4u;
    const float f0 = g_08CB6200, f1 = g_08CB6204;
    put(game, hot::kGuListPointer, list + 0x14u);
    put_float(game, hot::kGuState + 0x150u, f0);
    put_float(game, hot::kGuState + 0x160u, f1);
    put(game, hot::kGuFlags, flags);
    put16(game, hot::kGuState + 0x134u, s2);
    put16(game, hot::kGuState + 0x136u, s1);
    put_float(game, hot::kGuState + 0x14Cu, f0);
    put(game, hot::kGuState + 0x154u, 0u);
    put(game, hot::kGuState + 0x158u, 0u);
    put_float(game, hot::kGuState + 0x15Cu, f1);
    put16(game, hot::kGuState + 0x130u, 0u);
    put16(game, hot::kGuState + 0x132u, 0u);
    func_08B589A0(game, hot::kGuState);
}

GT_FUNCTION(0x08B58E1Cu, func_08B58E1C, Word, (Game &game)) {
    return g_08D6CE9C;
}

// func_08B58E28(a0, a1, a2, a3): records a0 / a1 / (a2 + 63) & ~63 / a3 in the state (+0x80 / +0x84 / halfwords +0x98, +0x94 = a2, +0x96 = a3) and tail
// calls the import func_08C7AC08(a0, rounded, a1, changed) where changed is 0 only when a1 and the rounded a2 equal the previous +0x84 / +0x98.
GT_FUNCTION(0x08B58E28u, func_08B58E28, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 rounded = (a2 + 0x3Fu) & ~0x3Fu;
    u32 changed = 1u;
    if (word(game, hot::kGuState + 0x84u) == a1 && rounded == u16_at(game, hot::kGuState + 0x98u)) changed = 0u;
    put16(game, hot::kGuState + 0x94u, static_cast<u16>(a2));
    put16(game, hot::kGuState + 0x96u, static_cast<u16>(a3));
    put16(game, hot::kGuState + 0x98u, static_cast<u16>(rounded));
    put(game, hot::kGuState + 0x80u, a0);
    put(game, hot::kGuState + 0x84u, a1);
    platform::display_set_frame_buf(game, a0, rounded, a1, changed);
}

// func_08B58EE4: closes the graphics library's display list. func_08B59ED0(0x08D6DE70), then at the state block
// (0x08D6CE00): +0x2D4 = +0x2D0; the GE commands FINISH (0x0F) and END (0x0C) are written at the write pointer, which moves
// past them; +0x2D0 = the next entry of the list it points to ((+0x2D0)->+4), and when there is one, its +0xC
// object gets the two words that point the GE at the new write pointer (0x10 with the high byte, 0x08 with the low 24
// bits). When +0x64 is 0 it tail-calls the import at platform::dcache_writeback_all (after vflush / sync, which a host does not need).
GT_FUNCTION(0x08B58EE4u, func_08B58EE4, Void, (Game &game)) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    func_08B59ED0(game, hot::kGuBlock2);
    const Ptr<Object_08B58EE4_state> state = hot::kGuState;
    const Ptr<Object_08B58EE4_list> list = state->f5C;
    state->f2D4 = state->f2D0;
    const Ptr<Object_08B58EE4_list> next = list + 8u;
    list->f0 = render::command(Command::Finish);
    list->f4 = render::command(Command::End);
    const u32 next_a4 = render::base_of(next);
    const Ptr<Object_08B58EE4_entry> next_a3 = render::command(Command::Jump, next);
    Ptr<Object_08B58EE4_entry> entry = state->f2D0->f4;
    state->f2D0 = entry;
    if (entry != 0u) {
        const Ptr<Object_08B58EE4_entry> target = entry->fC;
        target->f4 = next_a3;
        target->f0 = next_a4;
        entry = target;
    }
    answer = state->f64;
    state->f5C = next;
    if (answer != 0u) return;
    frame.close();
    platform::dcache_writeback_all(game);
}

// func_08B58F84(): the graphics library starts a new display-list node: when a previous node (state + 0x2D0) exists its word +0xC gets the list pointer and the list pointer moves on by 8; then a 16-byte node
// {0, previous, next, 0} is taken from the list (pointer += 0x10) and becomes the current node, the list gets the command words 0x13000000, 0x10000000, 0x3C000000 and the block of twelve words of 0x3D...
// (0x3D3F8000 in three of them), the flag word (+0x6C) becomes 0xFFF, bits 0-2 of the halfword at +0xFF8 are set, +0x44 / +0x48 = 0x3FFFF and the words +0x38, +0x3C, +0x12D0..+0x12DC are cleared.
// v0 = the new node, v1 = the new halfword.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a previous node (the word at state + 0x2D0 non-zero: its +0xC gets the list pointer, which moves on by 8).
GT_FUNCTION(0x08B58F84u, func_08B58F84, Void, (Game &game)) {
    constexpr u32 t3 = render::command(Command::ViewMatrix, 1.0f);
    if (word(game, hot::kGuState + 0x2D0u) != 0u) {
        const u32 list = word(game, hot::kGuListPointer);
        put(game, word(game, hot::kGuState + 0x2D0u) + 0xCu, list);
        put(game, hot::kGuListPointer, list + 8u);
    }
    const Ptr<Object_08B58F84_node> node = word(game, hot::kGuListPointer);
    const u32 after = node + 0x10u;
    put(game, hot::kGuListPointer, after);
    node->f0 = 0u;
    const u32 previous = word(game, hot::kGuState + 0x2D0u);
    node->f8 = after;
    node->f4 = previous;
    node->fC = 0u;
    const Ptr<Object_08B58F84_block> block = word(game, hot::kGuListPointer);
    put(game, hot::kGuState + 0x2D0u, node);
    const Ptr<Object_08B58F84_words> words = address_of(block->f8);
    block->f0 = render::command(Command::Offset);
    block->f4 = render::command(Command::Base);
    put(game, hot::kGuState + 0x38u, 0u);
    put(game, hot::kGuState + 0x3Cu, 0u);
    block->f8.f0 = render::command(Command::ViewMatrixRow);
    for (const u32 offset : {8u, 0x10u, 0x18u, 0x20u, 0x28u}) put(game, words + offset, render::command(Command::ViewMatrix));
    words->f30 = render::command(Command::ViewMatrix);
    words->f4 = t3;
    words->fC = render::command(Command::ViewMatrix);
    words->f14 = t3;
    words->f1C = render::command(Command::ViewMatrix);
    words->f24 = t3;
    words->f2C = render::command(Command::ViewMatrix);
    put(game, hot::kGuFlags, 0xFFFu);
    const u32 halfword = u16_at(game, hot::kGuState + 0xFF8u) | 7u;
    put(game, hot::kGuListPointer, block + 0x3Cu);
    put(game, hot::kGuState + 0x44u, 0x3FFFFu);
    put(game, hot::kGuState + 0x48u, 0x3FFFFu);
    put16(game, hot::kGuState + 0xFF8u, halfword);
    put(game, hot::kGuState + 0x12DCu, 0u);
    put(game, hot::kGuState + 0x12D0u, 0u);
    put(game, hot::kGuState + 0x12D4u, 0u);
    put(game, hot::kGuState + 0x12D8u, 0u);
}

// func_08B5908C(a, b): the graphics state takes +84 = +92 = a, +88 = b, +96 = a + b, +720 = 0; when the word +100 is nonzero, a memory barrier and
// func_08C7AAD8(a, b) (tail call); else v0 = the state's address.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word +100 zero (returns; v0 stays the state's address, which
// the function leaves in r2).
GT_FUNCTION(0x08B5908Cu, func_08B5908C, Void, (Game &game, u32 a, u32 b)) {
    const u32 enabled = word(game, hot::kGuState + 100u);
    put(game, hot::kGuState + 96u, a + b);
    put(game, hot::kGuState + 84u, a);
    put(game, hot::kGuState + 88u, b);
    put(game, hot::kGuState + 92u, a);
    put(game, hot::kGuState + 720u, 0u);
    if (enabled == 0u) return;
    game.rt.memory().memory_barrier();
    platform::dcache_writeback_all(game);
}

// ---- 0x08B590D0: resets the graphics library's state — platform::ge_draw_sync(0), then platform::ge_list_sync(word(0x08D6CE00 + 0x34), 0)
// when that word is set, and the word is cleared. v0 is that call's result, or 0. ----
GT_FUNCTION(0x08B590D0u, func_08B590D0, Void, (Game &game)) {
    GT_FRAME(0x10u);
    platform::ge_draw_sync(game, 0u);
    const u32 handle = word(game, hot::kGuState + 0x34u);
    if (handle != 0u) platform::ge_list_sync(game, handle, 0u);
    put(game, hot::kGuState + 0x34u, 0u);
}

// Writes a1 << 24 at the buffer pointer of the object at a0 (word +0x5C), then copies four 16-byte records from a2 into it as
// 12-byte records, each word shifted right 8 and ORed with (a1 + 1) << 24; stores the new pointer back at +0x5C. v0 = the last first word.
GT_FUNCTION(0x08B59210u, func_08B59210, Word, (Game &game, Ptr<Object_08B59194> self, u32 a1, Ptr<Object_08B59210_2> src)) {
    const Ptr<Object_08B59194_out> base = self->f5C;
    base->f0 = render::command(Command(a1));
    const u32 mask = render::command(Command(a1 + 1u));
    Ptr<Object_08B59194_out> dst = base + 4u;
    u32 first = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        first = (src->f0 >> 8) | mask;
        const u32 second = (src->f4 >> 8) | mask;
        const u32 third = (src->f8 >> 8) | mask;
        dst->f0 = first;
        dst->f4 = second;
        dst->f8 = third;
        ++src;
        ++dst;
    }
    self->f5C = dst;
    return first;
}

// Writes a three-word GE texture-function command group into the list at +0x5C.
GT_FUNCTION(0x08B5927Cu, func_08B5927C, Word, (Game &game, Ptr<Object_08B5927C> self)) {
    const u32 first = self->fF8;
    const u32 second = self->fFC;
    const u32 third = self->f100;
    u32 firstColour = self->f104;
    u32 secondColour = self->f108;
    u32 firstMode = first & 0xFu;
    if (first == 0u) {
        firstMode = 0xAu;
        firstColour = 0u;
    } else if (first == 1u) {
        firstColour = 0x00FFFFFFu;
        firstMode = 0xAu;
    }
    u32 secondMode = second & 0xFu;
    if (second == 0u) {
        secondMode = 0xAu;
        secondColour = 0u;
    } else if (second == 1u) {
        secondColour = 0x00FFFFFFu;
        secondMode = 0xAu;
    }
    const Ptr<Object_08B5927C_list> list = self->f5C;
    const u32 header = render::command(Command::Blend, ((third & 0x7u) << 8u) | (secondMode << 4u));
    list->f0 = (header & ~0xFu) | (firstMode & 0xFu);
    u32 next = list + 4u;
    if (firstMode == 0xAu) {
        list->f4 = render::command(Command::BlendColourA, firstColour);
        next = list + 8u;
    }
    u32 result = render::command(Command::BlendColourB);
    if (secondMode == 0xAu) {
        result = render::command(Command::BlendColourB, secondColour);
        put(game, next, result);
        next += 4u;
    }
    self->f5C = next;
    return result;
}

// Appends GE command 0x53 (low 3 bits of +0x23C when enabled) to the list at +0x5C.
GT_FUNCTION(0x08B59334u, func_08B59334, Word, (Game &game, Ptr<Object_08B59334> self)) {
    u32 material = 0u;
    if (self->f240 != 0u) material = self->f23C;
    const Ptr<Object_08B59334_result> list = self->f5C;
    const u32 command = render::command(Command::MaterialFromVertex, material & 7u);
    list->f0 = command;
    self->f5C = list + 4u;
    return list;
}

// Appends the GE command 0x9B with the face culling bit to the display list.
GT_FUNCTION(0x08B59360u, func_08B59360, Word, (Game &game, Ptr<Object_08B59360> self)) {
    u32 face = self->f74;
    const u32 flip = self->f78;
    const Ptr<Object_08B59360_result> list = self->f5C;
    if (flip == 1u) face ^= 1u;
    self->f7C = face;
    list->f0 = render::command(Command::FrontFace, face & 1u);
    self->f5C = list + 0x4u;
    return list + 0x4u;
}

// Appends one display-list word (0x50000000 | bit 0 of +0x4C) at the cursor +0x5C.
GT_FUNCTION(0x08B59394u, func_08B59394, Word, (Game &game, Ptr<Object_08B59394> self)) {
    const Ptr<Object_08B59394_cursor> cursor = self->f5C;
    const u32 flags = self->f4C;
    const u32 command = render::command(Command::SmoothShading, flags & 1u);
    cursor->f0 = command;
    self->f5C = cursor + 0x4u;
    return command;
}

// Appends the four buffer-setting GE commands to the display list at +0x5C.
GT_FUNCTION(0x08B593B4u, func_08B593B4, Word, (Game &game, Ptr<Object_08B593B4> self)) {
    const u32 second = self->f128;
    const u32 first = self->f118;
    const Ptr<Object_08B593B4_result> list = self->f5C;
    const u32 width = self->fD6;
    const u32 height = self->fD8;
    list->f0 = render::command(Command::ScreenScaleZ, first >> 8);
    list->f4 = render::command(Command::ScreenCentreZ, second >> 8);
    list->f8 = render::command(Command::DepthLowest, width);
    list->fC = render::command(Command::DepthHighest, height);
    self->f5C = list + 0x10u;
    return list + 0x10u;
}

// Appends four GE commands (0x42..0x46) built from the object's values to the list at +0x5C.
GT_FUNCTION(0x08B5940Cu, func_08B5940C, Word, (Game &game, Ptr<Object_08B5940C> self)) {
    const u32 second = self->f114;
    const u32 first = self->f110;
    const u32 third = self->f120;
    const u32 fourth = self->f124;
    const Ptr<Object_08B5940C_result> list = self->f5C;
    list->f0 = render::command(Command::ScreenScaleX, first >> 8);
    list->f4 = render::command(Command::ScreenScaleY, second >> 8);
    list->f8 = render::command(Command::ScreenCentreX, third >> 8);
    list->fC = render::command(Command::ScreenCentreY, fourth >> 8);
    self->f5C = list + 0x10u;
    return list + 0x10u;
}

// Sets fields of the graphics state and hands it to the update routine.
GT_FUNCTION(0x08B5946Cu, func_08B5946C, Void, (Game &game)) {
    const u32 flags = g_08D6DDF8 | 0x7u;
    g_08D6CE6C = 0xFFFu;
    g_08D6CE44 = 0x0003FFFFu;
    g_08D6DDF8 = static_cast<u16>(flags);
    func_08B59118(game, pointer_cast<Object_08B552EC>(&g_08D6CE00), 0xFFFu);
}

// Clears the graphics library's pending bits and re-sends three commands.
GT_FUNCTION(0x08B594A0u, func_08B594A0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B59194> state = pointer_cast<Object_08B59194>(&g_08D6CE00);
        const u32 dirty = state->f2E0.fD18 & ~0x7u;
        const u32 flags = state->f6C & ~0x2u;
        const Ptr<Object_08B59210_2> first = state->f2E0.fD00;
        state->f2E0.fD18 = static_cast<u16>(dirty);
        state->f6C = flags;
        func_08B59210(game, state, 0x3Au, first);
        func_08B59194(game, state, 0x3Eu, state->f2E0.fD04);
    }
    return func_08B59210(game, pointer_cast<Object_08B59194>(&g_08D6CE00), 0x40u, g_08D6DDE8);
}

// func_08B59508(this): the halfword this[0xFF8] holds three request bits; the low three bits are cleared first (the store comes before the calls), then bit 0 runs
// func_08B59210(this, 0x3A, this[0xFE0]), bit 1 func_08B59194(this, 0x3E, this[0xFE4]) and bit 2 the tail call func_08B59210(this, 0x40, this[0xFE8]).
// v0 = (flags & 4) | 0 and v1 = 0 as the instructions leave them.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): bit 0 clear (the `beqz` skips the first call); bits 1 and 2 are taken and not taken.
GT_FUNCTION(0x08B59508u, func_08B59508, Word, (Game &game, Ptr<Object_08B59194> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08B59508_block> block = address_of(self->f2E0);
        const u32 flags = block->fD18;
        block->fD18 = static_cast<u16>(flags & ~7u);
        if ((flags & 1u) != 0u) (void)func_08B59210(game, self, 0x3Au, block->fD00);
        if ((flags & 2u) != 0u) (void)func_08B59194(game, self, 0x3Eu, block->fD04);
        if ((flags & 4u) == 0u) return flags & 4u;
    }
    return func_08B59210(game, self, 0x40u, self->f2E0.fD08);
}

// Writes the GE scissor command pair: the intersection of two rectangles with the screen size.
GT_FUNCTION(0x08B5965Cu, func_08B5965C, Word, (Game &game, Ptr<Object_08B5965C> self)) {
    const auto half = [&](u32 offset) {
        return s16_at(game, self + offset);
    };
    s32 left = half(0x130u);
    s32 top = half(0x132u);
    const s32 width = half(0x134u);
    const s32 height = half(0x136u);
    const s32 screenWidth = static_cast<s32>(self->fB0);
    const s32 screenHeight = static_cast<s32>(self->fB2);
    const u32 nested = self->f148;
    s32 right = std::min(left + width, screenWidth);
    s32 clippedTop = std::max(top, 0);
    s32 bottom = std::min(top + height, screenHeight);
    s32 clippedLeft = std::max(left, 0);
    if (nested != 0u) {
        const s32 innerLeft = half(0x140u);
        const s32 innerTop = half(0x142u);
        const s32 innerWidth = half(0x144u);
        const s32 innerHeight = half(0x146u);
        clippedLeft = std::max(clippedLeft, innerLeft);
        clippedTop = std::max(clippedTop, innerTop);
        right = std::min(right, innerLeft + innerWidth);
        bottom = std::min(bottom, innerTop + innerHeight);
    }
    u32 x0 = 0u;
    u32 y0 = 0u;
    u32 x1 = 0xFFFFFFFFu;
    u32 y1 = 0xFFFFFFFFu;
    if (!(right < clippedLeft) && !(bottom < clippedTop)) {
        y0 = static_cast<u32>(clippedTop);
        x0 = static_cast<u32>(clippedLeft);
        y1 = static_cast<u32>(bottom) - 1u;
        x1 = static_cast<u32>(right) - 1u;
    }
    const Ptr<Object_08B5965C_list> list = self->f5C;
    const u32 start = render::command(Command::ScissorStart, ((y0 & 0x3FFu) << 10u) | (x0 & 0x3FFu));
    const u32 end = render::command(Command::ScissorEnd, ((y1 & 0x3FFu) << 10u) | (x1 & 0x3FFu));
    list->f0 = start;
    list->f4 = end;
    self->f5C = list + 8u;
    return start;
}

GT_FUNCTION(0x08B59728u, func_08B59728, Word, (Game &game, Ptr<Object_08B59728> self)) {
    // Encodes each pending bit of the object's state into a word of the output stream and marks it sent.
    u32 current = self->f70 & 0x3FFFFu;
    const u32 sent = self->f40;
    const u32 dirty = self->f44;
    const u32 mask = self->f48;
    const u32 changed = (current ^ sent) | dirty;
    u32 pending = changed & mask;
    if (pending == 0u) return changed;
    const u32 keep = ~pending;
    const u32 next_sent = (keep & sent) | (current & pending);
    Ptr<u32> out = self->f5C;
    const u32 next_dirty = dirty & keep;
    self->f44 = next_dirty;
    self->f40 = next_sent;
    u32 position = 0x37u;
    u32 packed = 0u;
    u32 last_bit = 0u;
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(pending));
        current <<= (skip & 31u);
        position = position - skip - 1u;
        last_bit = current >> 31;
        const u32 shifted = pending << (skip & 31u);
        packed = render::command(Command(position), last_bit);
        pending = shifted << 1;
        *out = packed;
        current <<= 1;
        ++out;
    } while (pending != 0u);
    self->f5C = out;
    return packed;
}

GT_FUNCTION(0x08B597B4u, func_08B597B4, Void, (Game &game, Ptr<Object_08B597B4> self)) {
    // Appends the pointer of every pending enabled event (bit 4 only in states 4..7) to the output list.
    const u32 pending = self->f27C;
    const u32 enabled = self->f278;
    u32 events = pending & enabled;
    if ((events & 0x10) != 0) {
        const u32 state = self->f254;
        if (!(((state - 4) & 0xFF) < 4)) events &= ~0x10u;
    }
    if (events == 0) return;
    Ptr<u32> output = self->f5C;
    self->f27C = pending & ~events;
    u32 remaining = 0;
    for (u32 bit = 0; bit < 32; ++bit) remaining |= ((events >> bit) & 1u) << (31 - bit);
    Ptr<u32> entry = address_of(self->f248);
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(remaining));
        const u32 slot = entry + (skip << 2);
        const u32 value = word(game, slot);
        const u32 shifted = remaining << (skip & 31);
        remaining = shifted << 1;
        *output = value;
        entry = slot + 0x4;
        ++output;
    } while (remaining != 0);
    self->f5C = output;
}

// func_08B59838(): the flag word +0x6C of the state; when nonzero, func_08B59118(state, flags) (tail call).
GT_FUNCTION(0x08B59838u, func_08B59838, Void, (Game &game)) {
    const u32 flags = word(game, hot::kGuFlags);
    if (flags == 0u) return;
    func_08B59118(game, hot::kGuState, flags);
}

// 0x08B59A24 (a0 = a count, a1 = a base, a2 = a flag byte): with a positive count, wait until the graphics state's
// counter at 0x08D6CE20 has moved a0 (minus one when the flag is zero) past a1, polling func_08C7AC18; a zero flag
// polls once more. v0 = the counter.
GT_FUNCTION(0x08B59A24u, func_08B59A24, Word, (Game &game, u32 count, u32 base, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        const u32 wanted = count - (flag < 1u ? 1u : 0u);
        if ((word(game, hot::kGuState + 0x20u) - base) < wanted) {
            do {
                platform::display_wait_vblank_start_cb(game);
            } while ((word(game, hot::kGuState + 0x20u) - base) < wanted);
        }
    }
    if (flag == 0u) platform::display_wait_vblank_start_cb(game);
    return word(game, hot::kGuState + 0x20u);
}

GT_FUNCTION(0x08B59AC8u, func_08B59AC8, Word, (Game &game, u32 a0)) {
    return func_08B5A270(game, hot::kGuBlock2, static_cast<u32>(static_cast<s32>(a0 + 8191u) >> 13));
}

// func_08B59ADC(x): func_08B59F6C(block2, x); func_08B59AC8(n): func_08B5A270(block2, (n + 8191) >> 13).
GT_FUNCTION(0x08B59ADCu, func_08B59ADC, Word, (Game &game, u32 a0)) {
    return func_08B59F6C(game, hot::kGuBlock2, a0);
}

// Size of the global block in units of 8 KiB, shifted up.
GT_FUNCTION(0x08B59AECu, func_08B59AEC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = func_08B59F44(game, &g_08D6DE70);
    return count << 13;
}

GT_FUNCTION(0x08B59B10u, func_08B59B10, Void, (Game &)) {
}

GT_FUNCTION(0x08B59B18u, func_08B59B18, Word, (Game &game, u32 a0)) {
    return func_08B59AC8(game, a0);
}

GT_FUNCTION(0x08B59B20u, func_08B59B20, Word, (Game &game)) {
    return func_08B59ED0(game, &g_08D6DE70);
}

GT_FUNCTION(0x08B59B2Cu, func_08B59B2C, Word, (Game &game)) {
    return func_08B59ED0(game, &g_08D6DE70);
}

// The record r = a0 + 16*a2 holds two link bytes, first = r[2] and second = r[3] (0xFF = none). second goes to a1 (+0) when
// first is 0xFF, else to +3 of record `first`; first goes to a1+1 when second is 0xFF, else to +2 of record `second`; then
// r[0] = 0. v0 = r, v1 = second << 4.
GT_FUNCTION(0x08B59BC0u, func_08B59BC0, Void, (Game &game, Ptr<Object_08B59B38> table, Ptr<Object_08B59B38_1> out, u32 a2)) {
    const Ptr<Object_08B59B38_1> record = address_of(table->f0[a2]);
    const u32 first = record->f2;
    const u32 second = record->f3[0u];
    if (first == 0xFFu) out->f0 = second;
    else table->f0[first].f3[0u] = second;
    if (second == 0xFFu) out->f1 = first;
    else table->f0[second].f2 = first;
    record->f0 = 0u;
}

GT_FUNCTION(0x08B59C90u, func_08B59C90, Void, (Game &game, Ptr<Object_08B59C14> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    first->f210 = third;
    first->f20C = second;
    func_08B59C14(game, first);
}

GT_FUNCTION(0x08B59C9Cu, func_08B59C9C, Void, (Game &)) {
}

// func_08B59CA4 (200 bytes): walks the 16-byte record chain at +0x0..+0x205 of the object (a0) for key a1.
// Returns the record's word at +8 when found at the current index or after the chain; else 0.
// When the match is a different index than the current one, two helpers reconcile it first.
GT_FUNCTION(0x08B59CA4u, func_08B59CA4, Word, (Game &game, Ptr<Object_08B59B38> base, u32 key)) {
    GT_FRAME(0x20u);
    const u32 cur = base->f0[32u].f5;
    if (cur == 0xFFu) {
        return 0u;
    }
    const Ptr<Object_08B59B38_1> first = address_of(base->f0[cur]);
    if (first->fC == key) {
        return first->f8;
    }
    u32 index = first->f2;
    for (;;) {
        if (index == 0xFFu) {
            return 0u;
        }
        const Ptr<Object_08B59B38_1> node = address_of(base->f0[index]);
        if (node->fC == key) break;
        index = node->f2;
    }
    if (cur == index) {
        return base->f0[index].f8;
    }
    const Ptr<Object_08B59B38_1> table = base + 0x204u;
    func_08B59BC0(game, base, table, index);
    func_08B59B7C(game, base, table, 3u, index);
    return base->f0[index].f8;
}

// 0x08B59D6C (a0 = table, a1 = record index; 16-byte records at table + 16 * index: byte +4 = next index, +5 = previous index, 0xFF = none;
// the list head index at table + 0x206, a 16-bit maximum at table + 0x208): moves record a1 to the head, adds its 16-bit count (+6) into its
// neighbour's, calls 0x08B59BC0 or 0x08B59B7C where the asm does, and v0 = the larger of the table maximum and the moved neighbour's count.
GT_FUNCTION(0x08B59D6Cu, func_08B59D6C, Word, (Game &game, Ptr<Object_08B59B38> self, u32 k)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B59B38_1> record = address_of(self->f0[k]);
    u32 a3 = k << 4u;
    u32 s2 = k;
    u32 next = record->f3[1u];
    const u32 prev = record->f5;
    if (next != 0xFFu) {
        const Ptr<Object_08B59B38_1> other = address_of(self->f0[next]);
        if (other->f0 == 1u) {
            other->f6 += record->f6;
            other->f5 = prev;
            if (prev != 0xFFu) self->f0[prev].f3[1u] = next;
            const u32 head = u8_at(game, self + 0x206u);
            record->f3[0u] = head;
            put8(game, self + 0x206u, s2);
            s2 = next;
            a3 = next << 4u;
            next = other->f3[1u];
        }
    }
    if (prev != 0xFFu) {
        const Ptr<Object_08B59B38_1> prev_record = address_of(self->f0[prev]);
        if (prev_record->f0 == 1u) {
            const Ptr<Object_08B59D6C_q> q = self + a3;
            prev_record->f6 += q->f6;
            prev_record->f8 = q->f8;
            prev_record->f3[1u] = next;
            if (next != 0xFFu) self->f0[next].f5 = prev;
            if (q->f0 == 1u) func_08B59BC0(game, self, address_of(self->f0[32u]), s2);
            const u32 head = u8_at(game, self + 0x206u);
            a3 = prev << 4u;
            q->f3 = head;
            put8(game, self + 0x206u, s2);
            s2 = prev;
        }
    }
    const Ptr<Object_08B59D6C_x> x = self + a3;
    if (x->f0 != 1u) func_08B59B7C(game, self, address_of(self->f0[32u]), 1u, s2);
    const u32 current = u16_at(game, self + 0x208u);
    const u32 neighbour = x->f6;
    const u32 merged = current > neighbour ? current : neighbour;
    put16(game, self + 0x208u, merged);
    return merged;
}

GT_FUNCTION(0x08B59F44u, func_08B59F44, Word, (Game &game, Ptr<Object_08B59B38> self)) {
    GT_FRAME(0x10u);
    func_08B59ED0(game, self);
    return u16_at(game, self + 0x208u);
}

// 0x08B59F6C (a0 = a table, a1 = the wanted word): a hash probe. The index at +0x202 (0xFF ends it) picks a
// 0x10-byte slot; its word at +8 is compared with the wanted one and the next index is the slot's byte at +3. A match
// runs func_08B59BC0(a0, +0x202, index) and func_08B59D6C(a0, index), and answers 1; no match (or a null wanted
// word) answers 0.
GT_FUNCTION(0x08B59F6Cu, func_08B59F6C, Word, (Game &game, Ptr<Object_08B59B38> self, u32 wanted)) {
    GT_FRAME(0x10u);
    if (wanted == 0u) {
        return 1u;
    }
    u32 index = self->f0[32u].f2;
    while (index != 0xFFu) {
        const Ptr<Object_08B59B38_1> slot = address_of(self->f0[index]);
        if (slot->f8 == wanted) {
            func_08B59BC0(game, self, self + 0x202u, index);
            func_08B59D6C(game, self, index);
            return 1u;
        }
        index = slot->f3[0u];
    }
    return 0u;
}

// func_08B5A2D4(): the import platform::lock_lw_mutex_cb(state, 1, 0) (tail call).
GT_FUNCTION(0x08B5A2D4u, func_08B5A2D4, Void, (Game &game)) {
    platform::lock_lw_mutex_cb(game, hot::kGuState, 1, 0u);
}

// Runs the helper on the graphics state with 1.
GT_FUNCTION(0x08B5A2E8u, func_08B5A2E8, Word, (Game &game)) {
    static_cast<void>(game.rt);
    return platform::unlock_lw_mutex(game, &g_08D6CE00, 0x1);
}

// Increments the counter at a1+0x20.
GT_FUNCTION(0x08B5A330u, func_08B5A330, Word, (Game &game, u32, Ptr<Object_08B5A330_1> target)) {
    const u32 count = target->f20 + 0x1u;
    target->f20 = count;
    return count;
}

GT_FUNCTION(0x08B5A548u, func_08B5A548, Void, (Game &)) {
}

GT_FUNCTION(0x08B5A550u, func_08B5A550, Void, (Game &)) {
}

// func_08B5A668(a0, out, v, transpose, t0 = flag): out = M x v for the 4x4 matrix func_08B56FAC(0x08D6D0E0, a0,
// (t0 & 0xFF) != 0) returns, M taken as stored (vtfm4.q C010, M100, C000, in the bnez's delay slot, so always) and,
// when the low byte of `transpose` is 0, transposed after it (E100), as the asm does.
GT_FUNCTION(0x08B5A668u, func_08B5A668, Void, (Game &game, u32 first, u32 out, u32 v, u32 a3, u32 a4)) {
    const u32 transpose = a3 & 0xFFu;
    GT_FRAME(0x10u);
    const u32 next_a4 = a4 & (0xFFu);
    const u32 matrix = func_08B56FAC(game, hot::kGuCommandBlock, first, next_a4 != 0u ? 1u : 0u);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, v + 4u * row);
    vfpu::transform(game.ctx, 1u, 0x04u, 0u, 4u, 4u);
    if (transpose == 0u) vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, out + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, out);
}

// 0x08B5A6F0: a1 -> (x, y, z, 1) transformed by the matrix 0x08B56EC0 gives for the shared block (transposed, vtfm4 E100) and
// written to the unaligned buffer a0.
GT_FUNCTION(0x08B5A6F0u, func_08B5A6F0, Void, (Game &game, u32 target, u32 point)) {
    GT_FRAME(0x10u);
    const u32 matrix = func_08B56EC0(game, hot::kGuCommandBlock, g_08D6DDF0);
    for (unsigned column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 16u * column);
    vfpu::load_scalar(game.rt, game.ctx, 0x00u, point);
    vfpu::load_scalar(game.rt, game.ctx, 0x20u, point + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x40u, point + 8u);
    vfpu::vector_init(game.ctx, 0x60u, 1u, true);
    vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 4u);
    vfpu::store_quad_left(game.rt, game.ctx, 1u, target + 0xCu);
    vfpu::store_quad_right(game.rt, game.ctx, 1u, target);
}

GT_FUNCTION(0x08B5B3DCu, func_08B5B3DC, Word, (Game &game, Ptr<Object_08B5B3DC> self)) {
    return self->f4;
}

GT_FUNCTION(0x08B5B48Cu, func_08B5B48C, Word, (Game &game, Ptr<Object_08B5B3DC> self, u32 a1)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CDAE40;
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5B4F4u, func_08B5B4F4, Word, (Game &game, Ptr<Object_08B5B3DC> self, u32 a1)) {
    GT_FRAME(0x10u);
    self->f0 = methods_08CDAE40;
    return func_08C7464C(game, self + 4u, a1);
}

GT_FUNCTION(0x08B5B55Cu, func_08B5B55C, Word, (Game &game, Ptr<Object_08B5B3DC> a0)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5B3DC> self = a0;
        const u32 characters = self->f4;
        const u32 rep = characters - 0xCu;
        self->f0 = methods_08CDAE40;
        if (rep != &g_08D77498) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->f0));
    }
}

GT_FUNCTION(0x08B5B5FCu, func_08B5B5FC, Word, (Game &game, Ptr<Object_08B5B3DC> a0)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5B3DC> self = a0;
        const u32 characters = self->f4;
        const u32 rep = characters - 0xCu;
        self->f0 = methods_08CDAE40;
        if (rep != &g_08D77498) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->f0));
    }
}

// 0x08B5B69C: drops the count at 0x08D72B90 by one (0x08B60804(0x08D72B90, -1)); when the count it returns is 2 the
// three records 0x08D72A70, 0x08D729E4 and 0x08D72958 are released with 0x08C70238 in that order.
GT_FUNCTION(0x08B5B69Cu, func_08B5B69C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = func_08B60804(game, &g_08D72B90, 0xFFFFFFFFu);
    if (count != 2u) return count;
    func_08C70238(game, &g_08D72A70);
    func_08C70238(game, &g_08D729E4);
    return func_08C70238(game, &g_08D72958);
}

// 0x08B5B714: the same release as 0x08B5B69C without a tail call — 0x08B60804(0x08D72B90, -1) drops the count and,
// when it returns 2, 0x08C70238 releases 0x08D72A70, 0x08D729E4 and 0x08D72958 in that order.
GT_FUNCTION(0x08B5B714u, func_08B5B714, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 count = func_08B60804(game, &g_08D72B90, 0xFFFFFFFFu);
    if (count != 2u) return count;
    func_08C70238(game, &g_08D72A70);
    func_08C70238(game, &g_08D729E4);
    return func_08C70238(game, &g_08D72958);
}

// --- 0x08B5B78C: the module initializer ----------------------------------------------------------------------------
//
// The guard call counts one; when it was already done the function returns its non-zero answer. Otherwise it installs
// five objects in the runtime's global block: each gets its constructor called, a vtable word, six zero words, two
// members read out of the runtime's tables (0x08B796C4 answers them), and a state block cleared at +0x70. Four of them
// get their view table (0x08C54A7C) and their table word (0x08D72A70, 0x08D72B04, 0x08D729E4). Ends in a tail call of
// the same guard routine that started it (0x08B6085C -> 0x08B60804).
GT_FUNCTION(0x08B5B78Cu, func_08B5B78C, Word, (Game &game)) {
    u32 result = 0u;
    const u32 module = g_08CB625C;
    {
        GT_FRAME(0x30u);
        if ((result = func_08B60804(game, module, 1u)) != 0u) return result;

        g_08CE0E0C = 1u;  // the "initializing" flag (the first table read's delay slot)
        const Ptr<Object_08B5B78C_table_a> table_a = func_08B796C4(game);
        const Ptr<Object_08B6197C_1> member_a = table_a->f8;

        // The three objects whose constructor is 0x08B5E0EC and that get two member words at +0x20/+0x24.
        const Ptr<Object_08C6F458> member_object_a = pointer_cast<Object_08C6F458>(&g_08D72930);  // constructor argument 0x08D7294C
        const Ptr<Object_08C6F458> member_object_b = pointer_cast<Object_08C6F458>(&g_08D72908);  // constructor argument 0x08D72924
        const Ptr<Object_08C6F458> member_object_c = pointer_cast<Object_08C6F458>(&g_08D728E0);  // constructor argument 0x08D728FC
        // The four objects whose constructor is 0x08B65660 and that get a view table (0x08C54A7C) and a zero block.
        const Ptr<Object_08C709A4> view_object_a = &g_08D72A74;
        const Ptr<Object_08C55D38> view_object_b = pointer_cast<Object_08C55D38>(&g_08D72B04);
        const Ptr<Object_08C709A4> view_object_c = &g_08D729E8;
        const Ptr<Object_08C709A4> view_object_d = &g_08D7295C;

        // 0x08D72930: six zero words, vtable 0x08CDBDF0 while the constructor runs, then the members and 0x08CDBD28.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_a + at, 0u);
        member_object_a->f0[0u] = methods_08CDBDF0;
        func_08B5E0EC(game, &g_08D7294C);
        member_object_a->f20 = member_a;
        member_object_a->f24 = 0xFFFFFFFFu;
        member_object_a->f0[0u] = methods_08CDBD28;
        const Ptr<Object_08B5B78C_table_b> table_b = func_08B796C4(game);
        const Ptr<Object_08B6197C_1> member_b = table_b->f4;

        // 0x08D72908, the same install with 0x08D72924 as its constructor argument.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_b + at, 0u);
        member_object_b->f0[0u] = methods_08CDBDF0;
        func_08B5E0EC(game, &g_08D72924);
        member_object_b->f20 = member_b;
        member_object_b->f24 = 0xFFFFFFFFu;
        member_object_b->f0[0u] = methods_08CDBD28;
        const Ptr<Object_08B5B78C_table_c> table_c = func_08B796C4(game);
        const Ptr<Object_08B6197C_1> member_c = table_c->fC;

        // 0x08D728E0, constructor argument 0x08D728FC: -1 is stored before the member word here.
        for (u32 at = 4u; at <= 0x18u; at += 4u) put(game, member_object_c + at, 0u);
        member_object_c->f0[0u] = methods_08CDBDF0;
        func_08B5E0EC(game, &g_08D728FC);
        member_object_c->f24 = 0xFFFFFFFFu;
        member_object_c->f20 = member_c;
        member_object_c->f0[0u] = methods_08CDBD28;

        // 0x08D72A74: constructor 0x08B65660, vtable 0x08CDBDA8, view table paired with the 0x08D72930 object, and the
        // separate table word at 0x08D72A70 (0x08CDBD94, the same value 0x08D729E4 and 0x08D72958 hold).
        func_08B65660(game, pointer_cast<Object_08B6534C>(view_object_a));
        g_08D72A70 = methods_08CDBD94;
        view_object_a->f70 = 0u;
        view_object_a->f74 = 0u;
        view_object_a->f75 = 0u;
        view_object_a->f78 = 0u;
        view_object_a->f7C = 0u;
        view_object_a->f80 = 0u;
        view_object_a->f84 = 0u;
        view_object_a->f0 = methods_08CDBDA8;
        func_08C54A7C(game, pointer_cast<Object_08B658FC>(view_object_a), member_object_a);

        // 0x08D72B04 (vtable 0x08CDB188, view table paired with 0x08D72908) and its neighbour 0x08D72AFC (0x08CDB174,
        // a zero word at +4). The constructor runs before the vtable word here, as the original's order has it.
        func_08B65660(game, pointer_cast<Object_08B6534C>(view_object_b));
        view_object_b->f0 = methods_08CDB188;
        g_08D72AFC = methods_08CDB174;
        g_08D72B00 = 0u;
        view_object_b->f70 = 0u;
        view_object_b->f74 = 0u;
        view_object_b->f75 = 0u;
        view_object_b->f78 = 0u;
        view_object_b->f7C = 0u;
        view_object_b->f80 = 0u;
        view_object_b->f84 = 0u;
        func_08C54A7C(game, pointer_cast<Object_08B658FC>(view_object_b), member_object_b);

        // 0x08D729E8 (vtable 0x08CDBDA8, view table paired with 0x08D728E0) and its neighbour 0x08D729E4.
        func_08B65660(game, pointer_cast<Object_08B6534C>(view_object_c));
        view_object_c->f0 = methods_08CDBDA8;
        g_08D729E4 = methods_08CDBD94;
        view_object_c->f70 = 0u;
        view_object_c->f74 = 0u;
        view_object_c->f75 = 0u;
        view_object_c->f78 = 0u;
        view_object_c->f7C = 0u;
        view_object_c->f80 = 0u;
        view_object_c->f84 = 0u;
        func_08C54A7C(game, pointer_cast<Object_08B658FC>(view_object_c), member_object_c);

        // 0x08D7295C (vtable 0x08CDBDA8 in the view-table call's delay slot, view table paired with 0x08D728E0) and
        // its neighbour 0x08D72958.
        func_08B65660(game, pointer_cast<Object_08B6534C>(view_object_d));
        g_08D72958 = methods_08CDBD94;
        view_object_d->f70 = 0u;
        view_object_d->f74 = 0u;
        view_object_d->f75 = 0u;
        view_object_d->f78 = 0u;
        view_object_d->f7C = 0u;
        view_object_d->f80 = 0u;
        view_object_d->f84 = 0u;
        view_object_d->f0 = methods_08CDBDA8;
        func_08C54A7C(game, pointer_cast<Object_08B658FC>(view_object_d), member_object_c);

        // The last two state words: 0x08D72AFC's +0x78 gets the 0x08D72A70 table word, and the 0x08D729E8 object's
        // +0xC gets 0x2000 (0x08D729E4's +0x10).
        g_08D72B74 = &g_08D72A70;
        g_08D729F4 = 0x2000u;
    }
    // The tail call hands the freshly read module word and the two table words on, as the original's a0-a3 do.
    return func_08B6085C(game, g_08CB625C, 1u);
}

// func_08B5BB0C(): one-time initialisation of five static record groups, a no-op (v0 = its answer) when func_08B60804([0x08CB6260], 1) is non-zero. Otherwise [0x08CE0E0C] = 1 and, for the records A = 0x08D72930, B = 0x08D72908, C = 0x08D728E0 (words +4 .. +0x18 zeroed, +0x20 = the word func_08B796C4() answers at +8 / +4 / +0xC, +0x24 = -1, vtable words 0x08CDBDF0 then 0x08CDBD28 around func_08B5E0EC(0x08D7294C / 0x08D72924 / 0x08D728FC)) and the buffers D = 0x08D72A74 (vtable 0x08CDBDA8, [0x08D72A70] = 0x08CDBD94), E = 0x08D72B04 (0x08CDB188), F = 0x08D72AFC (0x08CDB174), G = 0x08D729E8 (0x08CDBDA8, [0x08D729E4] = 0x08CDBD94) and H = 0x08D7295C (0x08CDBDA8, [0x08D72958] = 0x08CDBD94): func_08B65660(buffer), its seven zeroed words (+0x70 .. +0x84, the two at +0x74 / +0x75 bytes) and func_08C54A7C(buffer, its owner record). Last, [0x08D72B74] = 0x08D72A70, [0x08D729F4] = 0x2000 and the tail call func_08B6085C([0x08CB6260], 1).
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x08B5BB0Cu, func_08B5BB0C, Word, (Game &game)) {
    GT_FRAME(0x30u);
    constexpr u32 kLock = &g_08CB6260;
    const u32 answer = func_08B60804(game, word(game, kLock), 1u);
    if (answer != 0u) return answer;
    g_08CE0E0C = 1u;
    const Ptr<Object_08B5BB0C_s7> s7 = &g_08D72930;
    const Ptr<Object_08B5BB0C_s0> s0 = &g_08D72908;
    const Ptr<Object_08B5BB0C_s1> s1 = &g_08D728E0;
    const Ptr<Object_08C709A4> fp = &g_08D72A74;
    const u32 s4 = methods_08CDBDF0;
    const u32 s2 = methods_08CDBD28;
    const u32 ind = 0xFFFFFFFFu;
    const Ptr<Object_08B5BB0C_g0> g0 = func_08B796C4(game);
    const u32 s6 = g0->f8;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, s7 + offset, 0u);
    s7->f0 = s4;
    func_08B5E0EC(game, &g_08D7294C);
    s7->f20 = s6;
    s7->f24 = ind;
    s7->f0 = s2;
    const u32 s3 = Ptr<Object_08B5BB0C_given_v3>(func_08B796C4(game))->f4;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, s0 + offset, 0u);
    s0->f0 = s4;
    func_08B5E0EC(game, &g_08D72924);
    s0->f20 = s3;
    s0->f24 = ind;
    s0->f0 = s2;
    const u32 last = Ptr<Object_08B5BB0C_given>(func_08B796C4(game))->fC;
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, s1 + offset, 0u);
    s1->f0 = s4;
    func_08B5E0EC(game, &g_08D728FC);
    s1->f24 = ind;
    s1->f20 = last;
    s1->f0 = s2;
    func_08B65660(game, pointer_cast<Object_08B6534C>(fp));
    const auto clear = [&](Ptr<Object_08C709A4> buffer) {
        buffer->f70 = 0u;
        buffer->f74 = 0u;
        buffer->f75 = 0u;
        buffer->f78 = 0u;
        buffer->f7C = 0u;
        buffer->f80 = 0u;
        buffer->f84 = 0u;
    };
    g_08D72A70 = methods_08CDBD94;
    clear(fp);
    fp->f0 = methods_08CDBDA8;
    func_08C54A7C(game, pointer_cast<Object_08B658FC>(fp), s7);
    constexpr u32 kE = &g_08D72B04;
    func_08B65660(game, kE);
    put(game, kE, methods_08CDB188);
    g_08D72AFC = methods_08CDB174;
    g_08D72B00 = 0u;
    clear(kE);
    func_08C54A7C(game, kE, s0);
    constexpr u32 kG = &g_08D729E8;
    func_08B65660(game, kG);
    put(game, kG, methods_08CDBDA8);
    g_08D729E4 = methods_08CDBD94;
    clear(kG);
    func_08C54A7C(game, kG, s1);
    constexpr u32 kH = &g_08D7295C;
    func_08B65660(game, kH);
    g_08D72958 = methods_08CDBD94;
    clear(kH);
    put(game, kH, methods_08CDBDA8);
    func_08C54A7C(game, kH, s1);
    g_08D72B74 = &g_08D72A70;
    g_08D729F4 = 0x2000u;
    return func_08B6085C(game, word(game, kLock), 1u);
}

// 0x08B5BE8C (a0 = a force flag): the byte at 0x08CE0E0C says the three streams are still to be set up; a set flag or a clear
// byte answers the byte. Otherwise 0x08B5BB0C(frame) runs, the byte is cleared, three vtable words at 0x08D72930 / 0x08D72908 /
// 0x08D728E0 are set to 0x08CDBDF0 and the members at +0x1C are initialised with 0x08B5D34C, three buffers are filled from the
// words 8 / 4 / 0xC of the object 0x08B796C4 answers (0x08C54438), four stream pairs are joined with 0x08C54D44 and
// 0x08B5B714(frame) closes. v0 = the byte.
GT_FUNCTION(0x08B5BE8Cu, func_08B5BE8C, Word, (Game &game, u32 a0)) {
    const u32 force = a0 & 0xFFu;
    GT_FRAME(0x30u);
    const u32 pending = g_08CE0E0C;
    if (force != 0u || pending == 0u) {
        return pending;
    }
    func_08B5BB0C(game);
    g_08D72930->f0 = methods_08CDBDF0;
    g_08CE0E0C = 0u;
    func_08B5D34C(game, &g_08D7294C);
    g_08D72908->f0 = methods_08CDBDF0;
    func_08B5D34C(game, &g_08D72924);
    g_08D728E0->f0 = methods_08CDBDF0;
    func_08B5D34C(game, &g_08D728FC);
    u32 object = func_08B796C4(game);
    func_08C54438(game, &g_08D7283C, Ptr<Object_08B5BE8C_object>(object)->f8, 0x10u, 0x400u);
    object = func_08B796C4(game);
    func_08C54438(game, &g_08D72798, Ptr<Object_08B5BE8C_object_v2>(object)->f4, 8u, 0x400u);
    object = func_08B796C4(game);
    func_08C54438(game, &g_08D726F4, Ptr<Object_08B5BE8C_object_v3>(object)->fC, 0x10u, 0x400u);
    func_08C54D44(game, pointer_cast<Object_08C54D44>(&g_08D72A74), &g_08D7283C);
    func_08C54D44(game, pointer_cast<Object_08C54D44>(&g_08D72B04), &g_08D72798);
    func_08C54D44(game, pointer_cast<Object_08C54D44>(&g_08D729E8), &g_08D726F4);
    func_08C54D44(game, pointer_cast<Object_08C54D44>(&g_08D7295C), &g_08D726F4);
    func_08B5B714(game);
    return pending;
}

} // namespace gt::game
