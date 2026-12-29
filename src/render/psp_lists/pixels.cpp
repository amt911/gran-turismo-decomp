// What decides whether a point is drawn and how it is mixed: scissor, alpha, stencil, depth, blending. And clearing the picture.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/platform/screen.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vfpu.hpp"

#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// Sine and cosine of `degrees` on the vector unit, after reducing the angle modulo one turn: leaves sine in S000, cosine in S001.
void rotate_degrees(Game &game, float degrees) {
    vfpu::move_to(game.ctx, bits_of(degrees), 0x00u);
    vfpu::move_to(game.ctx, 0x3C360B61u, 0x20u);  // 1 / 90
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x40u, 0x00u, 0x20u, 1u);
    vfpu::load_half(game.ctx, 0x00u, 0x3400u);  // 0.25
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x40u, 0x00u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x20u, 0x20u, 0u, 1u);
    vfpu::int_to_float(game.ctx, 0x20u, 0x20u, 0u, 1u);
    vfpu::load_half(game.ctx, 0x00u, 0x4400u);  // 4
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x20u, 0x20u, 0x00u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x40u, 0x40u, 0x20u, 1u);
    vfpu::rotation(game.ctx, 0x00u, 0x40u, 2u, 1u);
}

u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}

void append(u32 first) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = first;
    render_state->list = list + 4u;
}

void append(u32 first, u32 second) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = first;
    list->word[1] = second;
    render_state->list = list + 8u;
}

} // namespace

// PspLists_sin_cos(f12 = angle, s_out, c_out): the angle times 0x3C360B61 (2 / pi) reduced by a multiple of 4 (vf2iz of a
// quarter, times 4) and turned into sin and cos by vrot.p [S, C]; S000 to s_out, S001 to c_out.
GT_FUNCTION(0x08B580F0u, PspLists_sin_cos, Void, (Game &game, u32 sine, u32 cosine, float angle)) {
    u32 angle_bits = 0u;
    angle_bits = std::bit_cast<u32>(angle);
    vfpu::move_to(game.ctx, angle_bits, 0x00u);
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
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, sine);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, cosine);
}

// Sine of an angle in degrees, as the vector unit gives it.
GT_FUNCTION(0x08B58134u, func_08B58134, Float, (Game &game, float degrees)) {
    rotate_degrees(game, degrees);
    GT_FRAME(0x10u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, frame.at(0u));
    return float_at(game, frame.at(0u));
}

// Cosine of an angle in degrees, as the vector unit gives it.
GT_FUNCTION(0x08B58178u, func_08B58178, Float, (Game &game, float degrees)) {
    rotate_degrees(game, degrees);
    GT_FRAME(0x10u);
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, frame.at(0u));
    return float_at(game, frame.at(0u));
}

// PspLists_set_clear_depth(x): the float at +0xC4 of the state = x clamped to [0, K], K the float at 0x08CB61D0.
GT_FUNCTION(0x08B581BCu, PspLists_set_clear_depth, Void, (Game &game, float depth)) {
    float bound = 0.0f;
    if (depth < bound) {
        depth = bound;
    } else {
        bound = g_08CB61D0;
        if (bound < depth) depth = bound;
    }
    render_state->clear_depth = depth;
}

GT_FUNCTION(0x08B581F4u, PspLists_set_clear_colour, Void, (Game &game, float red, float green, float blue, float alpha)) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = func_08B57E40(game, red, green, blue, alpha);
    render_state->clear_colour = answer;
}

// PspLists_clear(mask = top_left_vertex): pushes a six-word command block on the graphics display list (state = 0x08D6CE00, list pointer state[0x5C], the block pointer state[0x60] moves down 0x18). func_08B59118(state, 0x3C) is called first. clear_colour = 0 and clear_flags = 1; mask & 2: clear_colour = state[0xA4] with its top byte cleared and clear_flags = 0x101; mask & 0x10: clear_flags |= 0x200, clear_colour |= state[0xDC] << 24;
// mask & 4: clear_flags |= 0x400 and depth_value = trunc(state[0xC4] * state[0xC8]) & 0xFFFF (when the product is >= the float at 0x08CB61D4 the constant is subtracted first and bit 31 is set in the integer: the unsigned conversion), otherwise depth_value = 0.
// The block at top_left_vertex = state[0x60] - 0x18 gets halfwords 0 at +4 / +6 and depth_value at +8, and the block at bottom_right_vertex = state[0x60] - 0xC halfwords state[0xB0] / state[0xB2] / depth_value at +4 / +6 / +8; clear_colour is stored at top_left_vertex[0] and bottom_right_vertex[0]. The list gets 0xD3000000 | clear_flags & 0xFFFFFF, 0x10000000 | (top_left_vertex >> 24) << 16, 0x01000000 | top_left_vertex & 0xFFFFFF, 0x1280011C, 0x04060002, 0xD3000000 and the pointer moves on 0x18; v0 = the old list pointer.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (limit <= product) {`.
GT_FUNCTION(0x08B58218u, PspLists_clear, Word, (Game &game, u32 what)) {
    GT_FRAME(0x10u);
    func_08B59118(game, &render_state, Pending::ScreenOffset | Pending::Scissor | Pending::ScreenScale | Pending::DepthRange);
    u32 clear_colour = 0u;
    u32 clear_flags = 1u;
    if ((what & 2u) != 0u) {
        clear_colour = render_state->clear_colour & 0x00FFFFFFu;
        clear_flags = 0x101u;
    }
    if ((what & 0x10u) != 0u) {
        clear_flags |= 0x200u;
        clear_colour |= render_state->clear_stencil << 24;
    }
    u32 depth_value = 0u;
    if ((what & 4u) != 0u) {
        float product = hot::psp_mul(render_state->clear_depth, render_state->depth_units);
        const float limit = g_08CB61D4;
        clear_flags |= 0x400u;
        u32 converted;
        if (limit <= product) {
            product = product - limit;
            converted = truncated_word(product) | 0x80000000u;
        } else {
            converted = truncated_word(product);
        }
        depth_value = converted & 0xFFFFu;
    }
    const u32 third = render_state->vertices_top;
    const u32 half_b0 = render_state->picture_width;
    const u32 half_b2 = render_state->picture_height;
    const Ptr<Object_08B58218_a0> top_left_vertex = third - 0x18u;
    const Ptr<Object_08B58218_a2> bottom_right_vertex = third - 0xCu;
    render_state->vertices_top = top_left_vertex;
    top_left_vertex->f4 = 0u;
    top_left_vertex->f6 = 0u;
    top_left_vertex->f8 = depth_value;
    put(game, third - 0xCu, clear_colour);
    bottom_right_vertex->f4 = half_b0;
    bottom_right_vertex->f6 = half_b2;
    bottom_right_vertex->f8 = depth_value;
    put(game, third - 0x18u, clear_colour);
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::command(Command::Clear, clear_flags);
    list->word[1] = render::base_of(top_left_vertex);
    list->word[2] = render::command(Command::Vertices, top_left_vertex);
    list->word[3] = render::command(Command::VertexFormat, 0x80011Cu);
    list->word[4] = render::draw(6u, 2u);
    list->word[5] = render::command(Command::Clear);
    render_state->list = list + 0x18u;
    return list;
}

// PspLists_set_stencil_action(a, b, c): appends 0xDD000000 | f(c) << 16 | f(b) << 8 | f(a), f(x) = x ? (x >> 4) & 7 : 1.
GT_FUNCTION(0x08B58388u, PspLists_set_stencil_action, Void, (Game &game, u32 fails, u32 depth_fails, u32 passes)) {
    const auto field = [](u32 x) { return x == 0u ? 1u : (x >> 4) & 7u; };
    append(render::command(Command::StencilAction, (field(passes) << 16) | (field(depth_fails) << 8) | field(fails)));
}

// PspLists_set_stencil_test(a, b, c): appends 0xDC000000 | c << 16 | b << 8 | a & 7.
GT_FUNCTION(0x08B583D0u, PspLists_set_stencil_test, Void, (Game &game, u32 comparison, u32 value, u32 mask)) {
      // the command stays in v0
    append(render::command(Command::StencilTest, ((mask & 0xFFu) << 16) | ((value & 0xFFu) << 8) | (comparison & 7u)));
}

// func_08B583FC(r, g, b): state +0x108 = b << 16 | g << 8 | r; bit 11 of the flags only when +0xFC is 778.
GT_FUNCTION(0x08B583FCu, func_08B583FC, Void, (Game &game, u32 red, u32 green, u32 blue)) {
    u32 answer = 0u;
    const u32 colour = ((blue & 0xFFu) << 16) | ((green & 0xFFu) << 8) | (red & 0xFFu);
    const u32 mode = render_state->blend_target;
    render_state->blend_colour_b = colour;
    if (mode == 778u) {
        answer = render_state->pending | Pending::Blend;
        render_state->pending = answer;
    }
}

// PspLists_set_blend_factors(a, b): state +0xF8 = a, +0xFC = b; bit 11 of the flags.
GT_FUNCTION(0x08B58444u, PspLists_set_blend_factors, Void, (Game &game, u32 source, u32 target)) {
    const u32 flags = render_state->pending;
    render_state->blend_source = source;
    render_state->pending = flags | Pending::Blend;
    render_state->blend_target = target;
}

// Calls func_08B57E40 and stores its answer at the state block (+0x108 and +0x104). When the state's word at +0xF8 or
// +0xFC is 0x30A, the flag word at +0x6C gains bit 0x800; the answer is that flag word, else the +0xFC word.
GT_FUNCTION(0x08B58464u, func_08B58464, Word, (Game &game, float red, float green, float blue, float alpha)) {
    GT_FRAME(0x10u);
    const u32 answer = func_08B57E40(game, red, green, blue, alpha);
    render_state->blend_colour_b = answer;
    render_state->blend_colour_a = answer;
    const u32 source_factor = render_state->blend_source;
    const u32 fc = render_state->blend_target;
    if (source_factor == 0x30Au || fc == 0x30Au) {
        const u32 flags = render_state->pending | Pending::Blend;
        render_state->pending = flags;
        return flags;
    } else {
        return fc;
    }
}

GT_FUNCTION(0x08B584B4u, PspLists_set_blend_operation, Void, (Game &game, u32 operation)) {
    const u32 flags = render_state->pending;
    render_state->blend_operation = operation;
    render_state->pending = flags | Pending::Blend;
}

// PspLists_set_blend(a, b, c): state +0x100 = a, +0xF8 = b, +0xFC = c; bit 11 of the flags.
GT_FUNCTION(0x08B584D0u, PspLists_set_blend, Void, (Game &game, u32 operation, u32 source, u32 target)) {
    const u32 flags = render_state->pending;
    render_state->blend_operation = operation;
    render_state->pending = flags | Pending::Blend;
    render_state->blend_source = source;
    render_state->blend_target = target;
}

// Leaf: packs the low bytes of red, green, blue into the word at 0x08D6CE00+0x104 (blue:green:red); if the word at +0xF8 is 0x30A, sets 0x800 in the word at +0x6C. v0 is 0x30A, or the new +0x6C word when set.
GT_FUNCTION(0x08B584F4u, func_08B584F4, Void, (Game &game, u32 red, u32 green, u32 blue)) {
    const Ptr<render::State> base = &render_state;
    const u32 packed = ((blue & 0xFFu) << 16) | ((green & 0xFFu) << 8) | (red & 0xFFu);
    const u32 state = base->blend_source;
    base->blend_colour_a = packed;
    if (state != 0x30Au) return;
    const u32 flags = base->pending | Pending::Blend;
    base->pending = flags;
}

// func_08B5853C(selector = which - 0x42, value = value_word): a dispatch table at 0x08C957AC of 0x68 entries (0x08B58590 when the
// selector is 0x68 or more), each choosing the three codes handed to PspLists_set_blend and the two colours handed to
// func_08B584F4(a, a, a) and the tail jump to func_08B583FC(b, b, b); some entries take their colours from the low byte of
// value (one of them its complement).
GT_FUNCTION(0x08B5853Cu, func_08B5853C, Void, (Game &game, u32 which, u32 value_word)) {
    const u32 selector = which - 0x42u;
    const u32 value = value_word & 0xFFu;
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
    PspLists_set_blend(game, first, second, third);
    func_08B584F4(game, left, left, left);
    frame.close();
    func_08B583FC(game, right, right, right);
}

// PspLists_set_blend_preset(x): func_08B5853C(a0, clamp(trunc(x * K), 0, 255)), K the float at 0x08CB61D8 (tail call).
GT_FUNCTION(0x08B58718u, PspLists_set_blend_preset, Void, (Game &game, u32 which, float amount)) {
    const float scaled = hot::psp_mul(amount, g_08CB61D8);
    const auto truncated = static_cast<s32>(truncated_word(scaled));
    const s32 clamped = truncated > 0 ? (truncated < 255 ? truncated : 255) : 0;
    func_08B5853C(game, which, static_cast<u32>(clamped) & 255u);
}

// PspLists_set_alpha_test(a, b, c): records them (+0xF0 word, +0xF4 and +0xF5 bytes) and appends the command 0xDB000000 | c << 16 | b << 8 | a & 7.
GT_FUNCTION(0x08B58744u, PspLists_set_alpha_test, Void, (Game &game, u32 comparison, u32 value, u32 mask)) {
    const Ptr<render::List> list = render_state->list;
    const u32 command = render::command(Command::AlphaTest, ((mask & 0xFFu) << 16) | ((value & 0xFFu) << 8) | (comparison & 7u));
    render_state->alpha_test = comparison;
    render_state->alpha_value = static_cast<u8>(value);
    render_state->alpha_mask = static_cast<u8>(mask);
    list->word[0] = command;
    render_state->list = list + 4u;
}

// PspLists_set_alpha_test_scaled(x): PspLists_set_alpha_test(a0, clamp(trunc(x * K), 0, 255), 255), K the float at 0x08CB61DC (tail call).
GT_FUNCTION(0x08B5877Cu, PspLists_set_alpha_test_scaled, Void, (Game &game, u32 comparison, float value)) {
    const float scaled = hot::psp_mul(value, g_08CB61DC);
    const auto truncated = static_cast<s32>(truncated_word(scaled));
    const s32 clamped = truncated > 0 ? (truncated < 255 ? truncated : 255) : 0;
    PspLists_set_alpha_test(game, comparison, static_cast<u32>(clamped), 255u);
}

// PspLists_set_depth_test(n): state +0xC0 = n; appends 0xDE000000 | n & 7.
GT_FUNCTION(0x08B587A8u, PspLists_set_depth_test, Void, (Game &game, u32 comparison)) {
    const Ptr<render::List> list = render_state->list;
    render_state->depth_test = comparison;
    list->word[0] = render::command(Command::DepthTest, comparison & 7u);
    render_state->list = list + 4u;
}

// PspLists_set_culled_side(x): state +0x78 = x; bit 8 of the flags.
GT_FUNCTION(0x08B587D0u, PspLists_set_culled_side, Void, (Game &game, u32 side)) {
    const u32 flags = render_state->pending;
    render_state->culled_side = side;
    render_state->pending = flags | Pending::FrontFace;
}

GT_FUNCTION(0x08B587ECu, PspLists_culled_side, Word, (Game &game)) {
    return render_state->culled_side;
}

// PspLists_set_front_face(x): state +0x74 = x; bit 8 of the flags.
GT_FUNCTION(0x08B587F8u, PspLists_set_front_face, Void, (Game &game, u32 which)) {
    const u32 flags = render_state->pending;
    render_state->front_face = which;
    render_state->pending = flags | Pending::FrontFace;
}

// Sets bits of the mask at +0x48 (new ones are recorded at +0x44) and of +0x70; marks dirty. Returns the old +0x70.
GT_FUNCTION(0x08B58814u, func_08B58814, Word, (Game &game, Ptr<render::State> self, u32 bits)) {
    const u32 mask = self->switches_ours;
    const u32 previous = self->switches;
    const u32 present = bits & mask;
    const u32 next = previous | bits;
    if (bits != present) {
        const u32 changed = self->switches_forced;
        const u32 dirty = self->pending;
        self->switches_ours = bits | mask;
        self->pending = dirty | Pending::Switches;
        self->switches_forced = changed | (bits ^ present);
        self->switches = next;
    } else if (previous != next) {
        const u32 dirty = self->pending;
        self->switches = next;
        self->pending = dirty | Pending::Switches;
    }
    return previous;
}

// Maps a graphics mode to one bit of the library's dirty set (func_08B58814 marks it). Modes 0x77 and 0x78 set a byte and a flag
// bit and return the state address; the other modes without a bit return 0 (0x8002 above 0x78, except 0x8002 itself).
GT_FUNCTION(0x08B58874u, PspLists_enable, Word, (Game &game, u32 what)) {
    const auto set_bit = [&](u32 shift, u32 result) {
        low_word_before(game, result);
        return func_08B58814(game, &render_state, 1u << (shift & 31u));
    };
    if (what < 0x6Eu) {
        if (what >= 0x6Cu) return set_bit(what - 0x64u, 0u);
        if (what == 2u) return set_bit(7u, 0u);
        const u32 shift = what - 0x64u;
        if (what >= 2u && shift < 7u) return set_bit(shift, 1u);
        return 0u;
    }
    if (what == 0x77u) {
        const u32 flags = render_state->pending;
        render_state->scissor_on = 1u;
        render_state->pending = flags | render::Pending::Scissor;
        return &render_state;
    }
    if (what < 0x78u) {
        if (what - 0x6Fu < 7u) return set_bit(what - 0x64u, 1u);
        return 0u;
    }
    if (what == 0x78u) {
        const u32 flags = render_state->pending;
        render_state->material_from_vertex_on = 1u;
        render_state->pending = flags | render::Pending::Material;
        return &render_state;
    }
    if (what == 0x8002u) return set_bit(10u, 0x8002u);
    return 0x8002u;
}

// PspLists_set_depth_offset(x): float +0xCC of the state = x, then func_08B58B5C(state) (tail call).
GT_FUNCTION(0x08B5894Cu, PspLists_set_depth_offset, Void, (Game &game, float offset)) {
    render_state->depth_offset = offset;
    func_08B58B5C(game, &render_state);
}

// PspLists_set_depth_range(x, y): floats +0x138 and +0x13C of the state = x, y, then func_08B58B5C(state) (tail call).
GT_FUNCTION(0x08B58960u, PspLists_set_depth_range, Void, (Game &game, float nearest, float farthest)) {
    render_state->depth_near = nearest;
    render_state->depth_far = farthest;
      // v0 holds the state address when the tail call starts
    func_08B58B5C(game, &render_state);
}

// PspLists_set_scissor(a, b, c, d): halfwords +0x140..+0x146 of the state = a..d; bit 3 of the flags.
GT_FUNCTION(0x08B58978u, PspLists_set_scissor, Void, (Game &game, u32 x, u32 y, u32 width, u32 height)) {
    const u32 flags = render_state->pending;
    render_state->scissor_x = static_cast<u16>(x);
    render_state->pending = flags | Pending::Scissor;
    render_state->scissor_y = static_cast<u16>(y);
    render_state->scissor_width = static_cast<u16>(width);
    render_state->scissor_height = static_cast<u16>(height);
}

// Transform setup of the object at a0: the four 16-bit fields +0x130/+0x132 (scaled by 16 and added to the words at
// +0xAC/+0xAE) and +0x134/+0x136 become floats at +0x110..+0x124 through the constants at 0x08CB61E0..EC; flags |= 0x18
// at +0x6C; +0x180/+0x184 cleared. Exit: v0 = 0x08CB0000, v1 = the flags, f0 = the last constant (as the original).
GT_FUNCTION(0x08B589A0u, func_08B589A0, Void, (Game &game, Ptr<render::State> self)) {
    const float f136 = static_cast<float>(static_cast<s32>(sext(self->view_height, 16)));
    const float f134 = static_cast<float>(static_cast<s32>(sext(self->view_width, 16)));
    const u32 x = u32(self->screen_offset_x) + (sext(self->view_x, 16) << 4);
    const u32 y = u32(self->screen_offset_y) + (sext(self->view_y, 16) << 4);
    const float fx = static_cast<float>(static_cast<s32>(x));
    const float fy = static_cast<float>(static_cast<s32>(y));
    const float position_scale = g_08CB61E0;
    const float half_scale = g_08CB61E4;
    const float height_scale = g_08CB61E8;
    const float flat_scale_factor = g_08CB61EC;
    const u32 flags = self->pending | render::Pending::Scissor | render::Pending::ScreenScale;
    const float f110 = hot::psp_mul(f134, half_scale);
    self->pending = flags;
    self->screen_scale_y = hot::psp_mul(f136, height_scale);
    self->screen_centre_x = hot::psp_mul(fx, position_scale) + f110;
    self->screen_centre_y = hot::psp_mul(fy, position_scale) + hot::psp_mul(f136, half_scale);
    self->flat_scale.y = flat_scale_factor;
    self->screen_scale_x = f110;
    self->flat_scale.x = flat_scale_factor;
    bits(self->flat_offset.x) = 0u;
    bits(self->flat_offset.y) = 0u;
}

// PspLists_set_viewport(a, b, c, d): halfwords +0x130..+0x136 of the state = a..d, then func_08B589A0(state) (tail call).
GT_FUNCTION(0x08B58A54u, PspLists_set_viewport, Void, (Game &game, u32 x, u32 y, u32 width, u32 height)) {
    render_state->view_x = static_cast<u16>(x);
    render_state->view_y = static_cast<u16>(y);
    render_state->view_width = static_cast<u16>(width);
    render_state->view_height = static_cast<u16>(height);
    func_08B589A0(game, &render_state);
}

// PspLists_set_depth_written(flag): appends 0xE7000000 | (flag & 0xFF == 0).
GT_FUNCTION(0x08B58A74u, PspLists_set_depth_written, Void, (Game &game, u32 written)) {
    const Ptr<render::List> list = render_state->list;
    const u32 command = render::command(Command::DepthKept, (written & 0xFFu) == 0u ? 1u : 0u);
    list->word[0] = command;
    render_state->list = list + 4u;
      // left in v0, and hot_leaves' wrapper passes it on
}

// 0x08B58AA0: appends the one-word command 0xE8 (~colour_written) to the display list at 0x08D6CE00 + 0x5C and stores colour_written
// at +0xA8; v0 = the value that was at +0xA8.
GT_FUNCTION(0x08B58AA0u, func_08B58AA0, Void, (Game &game, u32 colour_written)) {
    const Ptr<render::List> pointer = render_state->list;
    const u32 command = render::command(Command::ColourKept, ~colour_written);
    render_state->colour_written = colour_written;
    pointer->word[0] = command;
    render_state->list = pointer + 4u;
}

// PspLists_set_colour_written(r, g, b, a): func_08B58AA0 with the colour of the four nonzero flags: 0xFF in the byte of each one set.
GT_FUNCTION(0x08B58AD0u, PspLists_set_colour_written, Void, (Game &game, u32 red, u32 green, u32 blue, u32 alpha)) {
    const u32 colour = ((red & 0xFFu) != 0u ? 0xFFu : 0u) | ((green & 0xFFu) != 0u ? 0xFF00u : 0u) |
                                 ((blue & 0xFFu) != 0u ? 0x00FF0000u : 0u) | ((alpha & 0xFFu) != 0u ? 0xFF000000u : 0u);
    func_08B58AA0(game, colour);
}

// 0x08B58B10 (a0 = a selector byte): platform::display_set_frame_buf(0, 0, 0, 1) for 0; for 1 the three fields at 0x08D6CE00 + 0x80 / 0x98 / 0x84
// (word, halfword, word) go to it as (a0, a1, a2) with a3 = 1; any other selector returns with v0 = 1.
GT_FUNCTION(0x08B58B10u, PspLists_show_screen, Void, (Game &game, u32 on)) {
    const u32 selector = on & 0xFFu;
    constexpr u32 kBlock = &render_state;
    if (selector == 0u) {
        platform::display_set_frame_buf(game, 0u, 0, 0, 1);
    } else if (selector == 1u) {
        platform::display_set_frame_buf(game, render_state->shown, render_state->shown_row, render_state->shown_format, 1);
    }
}

// 0x08B58B5C (a0 = the object; v0 = the flag word after the update): mixes the floats +0xC8, +0xCC, +0x138 and +0x13C: with a = [+0xC8] * [+0x138], b = [+0xC8] * [+0x13C] and
// c = [+0xC8] * [+0xCC], the words +0x178 = b - a, +0x118 = (b - a) * k (k = the constant 0x08CB61F0), +0x128 = c + (a + b) * k and +0x188 = a + c. The limits [+0x138] and
// [+0x13C], clamped to [0, the constant 0x08CB61F4] and scaled by [+0xC8], are turned into fixed-point words (the constant 0x08CB61F8 or more is cut by it and sets bit 31
// of the word); the smaller goes to the halfword +0xD6 and the larger to +0xD8. The flag word +0x6C gets bit 0x20.
GT_FUNCTION(0x08B58B5Cu, func_08B58B5C, Void, (Game &game, Ptr<render::State> self)) {
    const float scale = self->depth_units;
    const float lower = self->depth_near;
    const float upper = self->depth_far;
    const float k = g_08CB61F0;
    const float a = hot::psp_mul(scale, lower);
    const float b = hot::psp_mul(scale, upper);
    const float c = hot::psp_mul(scale, self->depth_offset);
    const float difference = b - a;
    self->flat_scale.z = difference;
    self->screen_scale_z = hot::psp_mul(difference, k);
    self->screen_centre_z = c + hot::psp_mul(a + b, k);
    self->flat_offset.z = a + c;
    const float limit = g_08CB61F4;
    const float wrap = g_08CB61F8;
    const auto fixed_point = [&](float value) {
        float scaled = hot::psp_mul(value, scale);
        if (wrap <= scaled) return trunc_to_word(scaled - wrap) | 0x80000000u;
        return trunc_to_word(scaled);
    };
    float low = lower;
    if (lower < 0.0f) low = 0.0f;
    else if (limit < lower) low = limit;
    const u32 first = fixed_point(low);
    float high = 0.0f;
    if (!(upper < 0.0f)) high = (limit < upper) ? limit : upper;
    const u32 second = fixed_point(high);
    if (first < second) {
        self->depth_lowest = static_cast<u16>(first);
        self->depth_highest = static_cast<u16>(second);
    } else {
        self->depth_lowest = static_cast<u16>(second);
        self->depth_highest = static_cast<u16>(first);
    }
    const u32 flags = self->pending | render::Pending::DepthRange;
    self->pending = flags;
}

// func_08B58C9C(depth, depth_format, depth_width, depth_height): records a draw's parameters in the state (+0xB8 depth, +0xBC depth_format, +0xC8 the float at 0x08CB61FC, +0xCC 0, halfwords +0xD0
// depth_width, +0xD2 depth_height, +0xD4 (depth_width + 63) & ~63), appends two commands (0x9E000000 | depth, 0x9F000000 | depth's top byte << 16 | the low 11 bits of the rounded depth_width) and
// tail calls func_08B58B5C(state, the new write pointer, depth_width, depth_height, the second command, the rounded depth_width, the first command, the old write pointer).
GT_FUNCTION(0x08B58C9Cu, func_08B58C9C, Void, (Game &game, u32 depth, u32 depth_format, u32 depth_width, u32 depth_height)) {
    const Ptr<render::List> list = render_state->list;
    const float value = g_08CB61FC;
    const u32 rounded = (depth_width + 0x3Fu) & ~0x3Fu;
    const u32 second = render::command(Command::DepthWidth, ((depth >> 24) << 16) | (rounded & 0x7FFu));
    const u32 first = render::command(Command::Depth, depth);
    render_state->depth_format = depth_format;
    render_state->depth_units = value;
    render_state->depth_width = static_cast<u16>(depth_width);
    render_state->depth_height = static_cast<u16>(depth_height);
    render_state->depth = depth;
    bits(render_state->depth_offset) = 0u;
    render_state->depth_row = static_cast<u16>(rounded);
    list->word[0] = first;
    list->word[1] = second;
    render_state->list = list + 8u;
    func_08B58B5C(game, &render_state);
}

} // namespace gt::game
