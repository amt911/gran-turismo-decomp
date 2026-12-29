// Vertices, draws and rectangles, the switches, and the texture's options.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

namespace {

// Appends the command with the size of a texture: the powers of two of its width and height.
u32 count_leading_zeros(u32 value) { return value == 0u ? 32u : static_cast<u32>(__builtin_clz(value)); }

void pack_bit_widths(u32 object, u32 first_count, u32 second_count) {
    const Ptr<render::List> list = render_state->list;
    const u32 second_width = 0x20u - count_leading_zeros(second_count - 1u);
    const u32 first_width = 0x20u - count_leading_zeros(first_count - 1u);
    u32 packed = (object + 0xB8u) << 24;
    packed = (packed & ~0xFF00u) | ((second_width & 0xFFu) << 8);
    packed = (packed & ~0xFFu) | (first_width & 0xFFu);
    list->word[0] = packed;
    render_state->list = list + 4u;
}

// The bits of one VFPU lane (`mfv`), passed through a spare stack word that keeps its old value.
u32 lane_bits(Game &game, u32 lane, u32 scratch) {
    const u32 kept = word(game, scratch);
    vfpu::store_scalar(game.rt, game.ctx, lane, scratch);
    const u32 bits = word(game, scratch);
    put(game, scratch, kept);
    return bits;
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

// Appends to the list the four commands that draw the vertices at `vertices` (BASE, VADDR, the
// vertex type and the primitive), moves the write pointer past them and returns where they were written.
static u32 append_draw_644(Ptr<render::State> state, u32 vertices, u32 vertex_type, u32 primitive) {
    const Ptr<render::List> list = state->list;
    list->word[0] = render::base_of(vertices);
    list->word[1] = render::command(render::Command::Vertices, vertices);
    list->word[2] = vertex_type;
    list->word[3] = primitive;
    state->list = list + 0x10u;
    return list;
}

} // namespace

// Clears bits of +0x70 (and records new bits of the mask at +0x48); marks dirty. Returns the old +0x70.
GT_FUNCTION(0x08B54F54u, func_08B54F54, Word, (Game &game, Ptr<render::State> self, u32 bits)) {
    const u32 mask = self->switches_ours;
    const u32 previous = self->switches;
    const u32 present = bits & mask;
    const u32 next = previous & ~bits;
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

// The graphics library's enable / disable table: a state number maps to a bit of the state block, which func_08B54F54 sets.
// 0x77 and 0x78 clear a byte (+0x148 / +0x240) and set a flag of the flag word (+0x6C) themselves; other states touch nothing.
GT_FUNCTION(0x08B54FB8u, func_08B54FB8, Word, (Game &game, u32 state)) {
    constexpr Ptr<render::State> gu_state = &render_state;
    const auto set_bit = [&](u32 bit) { return func_08B54F54(game, gu_state, 1u << (bit & 31u)); };
    const auto set_state_flag = [&](Ptr<u8> byte, u32 flag) {
        const u32 flags = gu_state->pending | flag;
        *byte = 0u;
        gu_state->pending = flags;
        return flags;
    };
    const u32 index = state - 0x64u;
    if (state < 0x6Eu) {
        if (state >= 0x6Cu) return set_bit(index);
        if (state == 2u) return set_bit(7u);
        if (state >= 2u && index < 7u) return set_bit(index);
        return 0u;
    }
    if (state == 0x77u) return set_state_flag(address_of(gu_state->scissor_on), render::Pending::Scissor);
    if (state < 0x78u) {
        if (state - 0x6Fu < 7u) return set_bit(index);
        return 0u;
    }
    if (state == 0x78u) return set_state_flag(address_of(gu_state->material_from_vertex_on), render::Pending::Material);
    if (state == 0x8002u) return set_bit(0xAu);
    return 0x8002u;
}

GT_FUNCTION(0x08B55088u, func_08B55088, Void, (Game &)) {
}

GT_FUNCTION(0x08B55090u, func_08B55090, Void, (Game &)) {
}

GT_FUNCTION(0x08B55098u, func_08B55098, Void, (Game &)) {
}

GT_FUNCTION(0x08B550A0u, func_08B550A0, Void, (Game &)) {
}

// func_08B550A8(x) -> the new list pointer: appends 0x10000000 | (x >> 24) << 16 and 0x0A000000 | x & 0xFFFFFF.
GT_FUNCTION(0x08B550A8u, func_08B550A8, Void, (Game &game, u32 x)) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::base_of(x);
    list->word[1] = render::command(Command::Call, x);
    render_state->list = list + 8u;
}

// func_08B550E0(n): state +0x60 -= (n + 3) & ~3.
GT_FUNCTION(0x08B550E0u, func_08B550E0, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = render_state->vertices_top - ((a0 + 3u) & ~3u); result = answer;  // the new value stays in v0
    render_state->vertices_top = answer;
    return result;
}

GT_FUNCTION(0x08B55100u, func_08B55100, Word, (Game &)) {
    return 480u;
}

GT_FUNCTION(0x08B55108u, func_08B55108, Word, (Game &)) {
    return 272u;
}

// Writes the screen size (480x272) to the non-null outputs.
GT_FUNCTION(0x08B55110u, func_08B55110, Word, (Game &game, Ptr<u32> width, Ptr<u32> height)) {
    if (width != 0u) *width = 0x1E0u;
    if (height != 0u) *height = 0x110u;
    return 0x110u;
}

GT_FUNCTION(0x08B55130u, func_08B55130, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B55138u, func_08B55138, Word, (Game &)) {
    return 2u;
}

// func_08B55140(light, 13, out): the place of a light as the game gave it, and 1 as the fourth number when it is somewhere (0: as far as the sun).
// Another number instead of 13, or no place to write to, does nothing.
GT_FUNCTION(0x08B55140u, func_08B55140, Void, (Game &game, u32 a0, u32 a1, Ptr<Object_08B55140_2> out)) {
    const Ptr<render::Light> light = address_of(render_state->lights[a0 - 101u]);
    if (out == 0u) return;
    if (a1 != 13u) return;
    out->f0 = bits(light->given.x);
    out->f4 = bits(light->given.y);
    out->f8 = bits(light->given.z);
    out->fC = light->near != 0u ? u32(g_08CB61A0) : 0u;
}

GT_FUNCTION(0x08B551A8u, func_08B551A8, Void, (Game &game, Ptr<u32> a0, Ptr<u32> a1)) {
    float kept_f0 = 0.0f;
    if (a0 != 0u) { kept_f0 = render_state->depth_near; *a0 = bits_of(kept_f0); }
    if (a1 == 0u) return;
    kept_f0 = render_state->depth_far;
    *a1 = bits_of(kept_f0);
}

// Each non-null pointer receives the halfword +0x130 / +0x132 / +0x134 / +0x136 of the state (sign-extended).
GT_FUNCTION(0x08B551D0u, func_08B551D0, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth)) {
    const u32 outputs[] = {first, second, third, fourth};
    Ptr<s16> source = address_of(render_state->view_x);
    for (const u32 out : outputs) {
        if (out != 0u) put(game, out, static_cast<u32>(*source));
        ++source;
    }
}

// Draws a textured rectangle: the first four floats are its corners (x, y, x, y), scaled and moved by the 2D transform of the
// graphics state, the last four the texture coordinates of the corners. Both go on as pairs of 16-bit integers.
GT_FUNCTION(0x08B55218u, func_08B55218, Void, (Game &game, float left, float top, float right, float bottom,
                                             float start_u, float start_v, float end_u, float end_v)) {
    constexpr Ptr<render::State> state = &render_state;
    // VFPU registers; a lane is its column plus 0x20 per row.
    constexpr u32 c000 = 0x00u;
    constexpr u32 c010 = 0x01u;
    constexpr u32 c400 = 0x10u;
    constexpr u32 c410 = 0x11u;
    constexpr u32 c420 = 0x12u;
    constexpr u32 c430 = 0x13u;
    u32 first_corner;
    u32 second_corner;
    u32 first_texture;
    u32 second_texture;
    {
        GT_FRAME(0x50u);
        vfpu::move_to(game.ctx, bits_of(left), c010);
        vfpu::move_to(game.ctx, bits_of(top), c010 + 0x20u);
        vfpu::move_to(game.ctx, bits_of(right), c010 + 0x40u);
        vfpu::move_to(game.ctx, bits_of(bottom), c010 + 0x60u);
        vfpu::store_quad(game.rt, game.ctx, c430, frame.at(0x40u));
        vfpu::store_quad(game.rt, game.ctx, c420, frame.at(0x30u));
        vfpu::store_quad(game.rt, game.ctx, c410, frame.at(0x20u));
        vfpu::store_quad(game.rt, game.ctx, c400, frame.at(0x10u));
        vfpu::load_quad(game.rt, game.ctx, c400, address_of(state->flat_scale));
        vfpu::load_quad(game.rt, game.ctx, c000, address_of(state->flat_offset));
        vfpu::prefix(game.ctx, 1u, 0x44u);  // vpfxt X, Y, X, Y
        vfpu::binary(game.ctx, vfpu::Binary::Mul, c400, c010, c400, 4u);
        vfpu::move_to(game.ctx, bits_of(start_u), c010);
        vfpu::move_to(game.ctx, bits_of(start_v), c010 + 0x20u);
        vfpu::move_to(game.ctx, bits_of(end_u), c010 + 0x40u);
        vfpu::move_to(game.ctx, bits_of(end_v), c010 + 0x60u);
        vfpu::prefix(game.ctx, 1u, 0x44u);  // vpfxt X, Y, X, Y
        vfpu::binary(game.ctx, vfpu::Binary::Add, c400, c400, c000, 4u);
        vfpu::float_to_int(game.ctx, 16u, c410, c010, 16u, 4u);
        func_08B59118(game, state, render::Pending::All & ~(render::Pending::Matrices | render::Pending::Lights));
        vfpu::pack_ints(game.ctx, 3u, c410, c410, 4u);
        vfpu::float_to_int(game.ctx, 16u, c400, c400, 16u, 4u);
        vfpu::unary(game.ctx, 0u, c430, c410, 4u);
        first_texture = lane_bits(game, c410, frame.at(8u));
        second_texture = lane_bits(game, c430 + 0x20u, frame.at(8u));
        vfpu::pack_ints(game.ctx, 3u, c400, c400, 4u);
        vfpu::load_quad(game.rt, game.ctx, c430, frame.at(0x40u));
        vfpu::load_quad(game.rt, game.ctx, c410, frame.at(0x20u));
        vfpu::unary(game.ctx, 0u, c420, c400, 4u);
        first_corner = lane_bits(game, c400, frame.at(8u));
        vfpu::load_quad(game.rt, game.ctx, c400, frame.at(0x10u));
        second_corner = lane_bits(game, c420 + 0x20u, frame.at(8u));
        vfpu::load_quad(game.rt, game.ctx, c420, frame.at(0x30u));
    }
    func_08B552EC(game, state, first_corner, second_corner, first_texture, second_texture);
}

// Render state a0: pushes the words a1, a2, a3, t0 and the state's two words at +0x2C0 as vertex data below the pointer
// at +0x60, then appends the draw commands for them. Returns the address of the commands.
GT_FUNCTION(0x08B552ECu, func_08B552EC, Void, (Game &game, Ptr<render::State> state, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const Ptr<Object_08B552EC_end> vertices = end - 0x20u;
    const u32 first_color = state->flat_depth;
    const u32 second_color = state->colour;
    state->vertices_top = vertices;
    put(game, end - 0x20u, a3);
    put(game, end - 0x18u, a1);
    put(game, end - 4u, first_color);
    put(game, end - 0x10u, a4);
    put(game, end - 0xCu, second_color);
    put(game, end - 8u, a2);
    put(game, end - 0x1Cu, second_color);
    put(game, end - 0x14u, first_color);
    (void)(append_draw_644(state, vertices, render::command(Command::VertexFormat, 0x80011Eu), render::draw(6u, 2u)));
}

// Packs four pairs of 16-bit arguments (low, high) into words, asks 0x08B59118 for command 0xBFD on the graphics state and
// passes the four words to 0x08B552EC.
GT_FUNCTION(0x08B55378u, func_08B55378, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 first = (a0 & 0xFFFFu) | (a1 << 16);
    const u32 second = (a2 & 0xFFFFu) | (a3 << 16);
    const u32 third = (a4 & 0xFFFFu) | (a5 << 16);
    const u32 fourth = (a6 & 0xFFFFu) | (a7 << 16);
    {
        GT_FRAME(0x20u);
        func_08B59118(game, &render_state, Pending::All & ~(Pending::Matrices | Pending::Lights));
    }
    func_08B552EC(game, &render_state, first, second, third, fourth);
}

// 0x08B553F8 (a0 = self, a1/a2 = two words): reserves 0x18 bytes at the object's +0x60 list, writing a1 at -0x14, a2 at
// -8 and the words at +0x2C0/+0x2C4 at -0x18/-0x10 and -0x4/-0xC, then appends the four commands (0x10000000|size,
// 0x01000000|start, 0x1280011C, 0x04010002) to the list at +0x5C. v0 = 2.
GT_FUNCTION(0x08B553F8u, func_08B553F8, Void, (Game &game, Ptr<render::State> self, u32 argument1, u32 argument2)) {
    const u32 first = self->flat_depth;
    const u32 second = self->colour;
    const u32 list = self->vertices_top;
    const u32 new_list = list - 0x18u;
    self->vertices_top = new_list;
    put(game, list - 0x14u, argument1);
    put(game, list - 8u, argument2);
    put(game, list - 4u, first);
    put(game, list - 0xCu, second);
    put(game, list - 0x18u, second);
    put(game, list - 0x10u, first);
    const Ptr<render::List> commands = self->list;
    commands->word[0] = render::base_of(new_list);
    commands->word[1] = render::command(Command::Vertices, new_list);
    commands->word[2] = render::command(Command::VertexFormat, 0x80011Cu);
    commands->word[3] = render::draw(1u, 2u);
    self->list = commands + 0x10u;
}

// func_08B5547C(a0, a1, a2, a3): two packed words p = (a0 & 0xFFFF) | (a1 << 16) and q = (a2 & 0xFFFF) | (a3 << 16); what is pending is written, but for the matrices and the lights, and then the tail call func_08B553F8(state, p, q).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08B5547Cu, func_08B5547C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 first = (a0 & 0xFFFFu) | (a1 << 16);
    const u32 second = (a2 & 0xFFFFu) | (a3 << 16);
    {
        GT_FRAME(0x10u);
        func_08B59118(game, &render_state, Pending::All & ~(Pending::Matrices | Pending::Lights));
    }
    func_08B553F8(game, &render_state, first, second);
}

// Clamps the depth offset, converts it to an integer and stores it at the graphics state's +0x2C0.
GT_FUNCTION(0x08B554D4u, func_08B554D4, Word, (Game &game, float amount)) {
    u32 returned = 0u;
    const float scale = render_state->flat_scale.z;
    if (amount < 0.0f) {
        amount = 0.0f;
    } else {
        const float limit = g_08CB61A4;
        if (limit < amount) amount = limit;
    }
    float value = hot::psp_mul(amount, scale);
    value = value + render_state->flat_offset.z;
    const float wrap = g_08CB61A8;
    u32 result = 0u;
    if (wrap <= value) {
        value = value - wrap;
        result = truncated_word(value) | 0x80000000u;
        returned = 0x80000000u;
    } else {
        result = truncated_word(value);
        returned = 0x08CB0000u;
    }
    render_state->flat_depth = result;
    return returned;
}

// Scales an integer to float and forwards it.
GT_FUNCTION(0x08B55558u, func_08B55558, Word, (Game &game, u32 a0)) {
    float kept_f0 = 0.0f;
    const float value = static_cast<float>(static_cast<s32>(a0));
    kept_f0 = g_08CB61AC;
    const float next_f0 = hot::psp_mul(value, kept_f0);
    return func_08B554D4(game, next_f0);
}

// Stores a0 clamped to at most 0xFFFF at 0x08D6D0C0 and returns it.
GT_FUNCTION(0x08B55570u, func_08B55570, Void, (Game &game, u32 requested)) {
    const u32 value = 0xFFFFu < requested ? 0xFFFFu : requested;
    render_state->flat_depth = value;
}

// func_08B55588(kind, value): flushes the graphics state when its flags are nonzero (func_08B59118(state, flags)), then appends
// 0x04000000 | (kind & 7) << 16 | value & 0xFFFF to the display list; v0 = the list pointer before.
GT_FUNCTION(0x08B55588u, func_08B55588, Word, (Game &game, u32 kind, u32 value)) {
    const u32 flags = render_state->pending;
    if (flags != 0u) {
        GT_FRAME(0x10u);
        (void)func_08B59118(game, &render_state, flags);
    }
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::draw(kind, value);
    render_state->list = list + 4u;
    return list;
}

// func_08B555F8(x): state +0x2D8 = x; appends 0x10000000 | (x >> 24) << 16 and 0x01000000 | x & 0xFFFFFF.
GT_FUNCTION(0x08B555F8u, func_08B555F8, Void, (Game &game, u32 x)) {
    render_state->vertices = x;
    append(render::base_of(x), render::command(Command::Vertices, x));
}

// Packs a0 (3 bits) and a1-a5 (2 bits each) into a word: a0 << 14 | a1 << 9 | a2 << 7 | a3 << 5 | (a4 | 4) << 2 | a5.
GT_FUNCTION(0x08B55630u, func_08B55630, Word, (Game &, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 first = (a0 & 7u) << 14;
    const u32 second = (a1 & 3u) << 9;
    const u32 third = (a2 & 3u) << 7;
    const u32 fourth = (a3 & 3u) << 5;
    const u32 fifth = ((a4 & 3u) | 4u) << 2;
    const u32 sixth = a5 & 3u;
    return first | second | third | fourth | fifth | sixth;
}

// Keeps a0 in the graphics state (+0x2DC) and appends the command 0x12 with its low 24 bits to the display list.
GT_FUNCTION(0x08B55678u, func_08B55678, Void, (Game &game, u32 value)) {
    constexpr u32 kState = &render_state;
    const Ptr<render::List> list = render_state->list;
    const u32 command = render::command(Command::VertexFormat, value);
    render_state->vertex_format = value;
    list->word[0] = command;
    render_state->list = list + 4u;
}

GT_FUNCTION(0x08B556A0u, func_08B556A0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    u32 made = 0u;
    {
        GT_FRAME(0x10u);
        made = func_08B55630(game, a0, a1, a2, a3, a4, a5);
    }
    func_08B55678(game, made);
}

// Draws the line from the 3-float point a0 to the point a1 with the current colour: two vertices below the pointer at
// state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B556C0u, func_08B556C0, Void, (Game &game, Ptr<Vector3> from, Ptr<Vector3> to)) {
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    const u32 dirty = state->pending;
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const u32 color = state->colour;
    const Ptr<Object_08B552EC_end> first = end - 0x20u;
    const Ptr<Object_08B556C0_second> second = end - 0x10u;
    state->vertices_top = first;
    first->f0 = color;
    first->f4 = from->x;
    first->f8 = from->y;
    const float from_z = from->z;
    second->f0 = color;
    first->fC = from_z;
    second->f4 = to->x;
    second->f8 = to->y;
    second->fC = to->z;
    (void)(append_draw_644(state, first, render::command(Command::VertexFormat, 0x00019Cu), render::draw(1u, 2u)));
}

// 0x08B557B0: the four float arguments are copied into a 0x20-byte frame and handed to 0x08B5A878 as two pointers
// (sp, sp+8); v0 = its result.
GT_FUNCTION(0x08B557B0u, func_08B557B0, Word, (Game &game, float f0, float f1, float f2, float f3)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B5A878, local_0, 0u);
    GT_LOCAL(Object_08B5A878_1, local_8, 8u);
    local_0.f0 = f0;
    local_0.f4 = f1;
    local_8.f0 = f2;
    local_8.f4 = f3;
    return func_08B5A878(game, &local_0, &local_8);
}

GT_FUNCTION(0x08B557E0u, func_08B557E0, Void, (Game &game, float f0, float f1)) {
    append(render::command(Command::TextureOffsetU, f0), render::command(Command::TextureOffsetV, f1));
}

// func_08B55820(x, y) / func_08B557E0(x, y): append two words, the top bytes 0x48 / 0x49 and 0x4A / 0x4B, each with the float's bits >> 8.
GT_FUNCTION(0x08B55820u, func_08B55820, Void, (Game &game, float f0, float f1)) {
    append(render::command(Command::TextureScaleU, f0), render::command(Command::TextureScaleV, f1));
}

// Appends the two GE commands for a color (argument 0) to the display list and updates the graphics state for drawing with
// `mode` (argument 1) and `count` items (argument 2). Returns the number of groups (8 per group for mode 3, else 16).
GT_FUNCTION(0x08B55860u, func_08B55860, Void, (Game &game, u32 color, u32 mode, u32 count)) {
    const Ptr<render::State> state = &render_state;
    const u32 group_size = mode == 3u ? 8u : 0x10u;
    const u32 group_shift = mode == 3u ? 3u : 4u;
    const u32 flags_27c = state->texture_changed;
    const u32 flags_278 = state->texture_given;
    const Ptr<render::List> list = state->list;
    const u32 field_25c = state->palette_form;
    const u32 flags_6c = state->pending;
    const u32 groups = static_cast<u32>(signed_of(count + group_size - 1u) >> group_shift) & 0x3Fu;
    state->palette_blocks = groups;
    state->palette_form = with_bit_field(field_25c, mode, 0u, 2u);
    state->texture_changed = flags_27c | 0x30u;
    state->texture_given = flags_278 | 0x30u;
    state->pending = flags_6c | Pending::Texture;
    list->word[0] = render::command(Command::Palette, color);
    list->word[1] = render::command(Command::PaletteTop, (color >> 24) << 16);
    state->list = list + 8u;
}

// func_08B558F8(a, b, c): appends (a + 184) << 24 | c << 8 | b.
GT_FUNCTION(0x08B558F8u, func_08B558F8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    append(render::command(Command::TextureSize0 + a0, ((a2 & 0xFFu) << 8) | (a1 & 0xFFu)));
}

// Packs the widths of two counts (a1, a2) for the object a0 and appends the word to the table cursor.
GT_FUNCTION(0x08B55924u, func_08B55924, Void, (Game &game, u32 object, u32 first_count, u32 second_count)) {
    pack_bit_widths(object, first_count, second_count);
}

// Sets field `index` (a0) of the block (a2) from `value` (a1) and returns the mask of the group changed, 0 for no field.
GT_FUNCTION(0x08B5596Cu, func_08B5596C, Word, (Game &game, u32 index, u32 value, Ptr<Object_08B5596C_2> block)) {
    u32 changed = 0u;
    switch (index) {
    case 0u: changed = 0x200u; block->f25 = value; break;
    case 1u: changed = 0x200u; block->f26 = value; break;
    case 2u: changed = 0x200u; block->f24 = value; break;
    case 3u: changed = 0x40u; block->f18 = value; break;
    case 4u: changed = 0x40u; block->f19 = value; break;
    case 5u: changed = 0x80u; block->f1C = value; break;
    case 6u: changed = 0x80u; block->f1D = value; break;
    case 8u: changed = 4u; put8(game, block + 0xAu, value); break;
    case 9u: changed = 4u; block->f8 = value; break;
    case 10u: changed = 0x100u; block->f20 = value; break;
    case 11u: changed = 0x100u; block->f22 = value; break;
    case 13u: changed = 4u; block->f9 = value; break;
    case 14u:
        changed = 0x20u;
        block->f14 = with_bit_field(block->f14, value, 2, 5);
        break;
    case 15u: changed = 0x20u; put8(game, block + 0x15u, value); break;
    case 16u: changed = 0x20u; put8(game, block + 0x16u, static_cast<u32>(signed_of(value) >> 4)); break;
    case 17u: changed = 1u; put8(game, block, value); break;
    case 18u: changed = 1u; put8(game, block + 1u, value); break;
    case 19u: changed = 2u; block->f4 = value; break;
    case 20u: changed = 2u; block->f5 = value; break;
    case 21u:
        changed = 0x400u;
        block->f2A = static_cast<u32>(signed_of(value) >> 16);
        block->f29 = static_cast<u32>(signed_of(value) >> 8);
        block->f28 = value;
        break;
    default: break;
    }
    return changed;
}

// func_08B55AAC(a0, a1): func_08B5596C(a0, a1, 0x08D6D048) returns a mask; it is or-ed into the words +0x27C and +0x278 of the state, and flag 0x80 is
// set in +0x6C. v0 = mask | the old +0x278, v1 = the state.
GT_FUNCTION(0x08B55AACu, func_08B55AAC, Void, (Game &game, u32 a0, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 mask = func_08B5596C(game, a0, a1, pointer_cast<Object_08B5596C_2>(address_of(render_state->texture_commands[0])));
    const u32 high = render_state->texture_changed;
    const u32 low = render_state->texture_given;
    const u32 flags = render_state->pending;
    render_state->pending = flags | Pending::Texture;
    render_state->texture_changed = mask | high;
    render_state->texture_given = mask | low;
}

// func_08B55AF8(a0, a1, a2, a3): appends two commands (((a0 + 0xA0) << 24 | a1's low 24 bits, ((a0 + 0xA8) << 24 | a1's top byte << 16 | a3's low
// 11 bits) and sets the pending flags: when flag 8 of state[0x278] is clear or the byte at +0x254 differs from a2, state[0x278] gets 8, [0x27C] gets 8
// and the byte is set to a2; then flags 0x800 are set in +0x278 / +0x27C and 0x80 in +0x6C.
GT_FUNCTION(0x08B55AF8u, func_08B55AF8, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 pending = render_state->texture_given;
    const u32 second = render::command(Command::TextureWidth0 + a0, ((a1 >> 24) << 16) | (a3 & 0x7FFu));
    const u32 first = render::command(Command::Texture0 + a0, a1);
    if ((pending & 8u) == 0u || a2 != render_state->texture_format) {
        const u32 other = render_state->texture_changed;
        render_state->texture_given = pending | 8u;
        render_state->texture_format = static_cast<u8>(a2);
        render_state->texture_changed = other | 8u;
    }
    const Ptr<render::List> list = render_state->list;
    list->word[0] = first;
    list->word[1] = second;
    const u32 other = render_state->texture_changed;
    const u32 low = render_state->texture_given;
    const u32 flags = render_state->pending;
    render_state->pending = flags | Pending::Texture;
    render_state->list = list + 8u;
    render_state->texture_changed = other | 0x800u;
    render_state->texture_given = low | 0x800u;
}

// func_08B55B90(): sets bit 11 in the words +0x278 and +0x27C and bit 7 in the flags.
GT_FUNCTION(0x08B55B90u, func_08B55B90, Void, (Game &game)) {
    const u32 second = render_state->texture_changed;
    const u32 first = render_state->texture_given;
    const u32 flags = render_state->pending;
    render_state->pending = flags | Pending::Texture;
    render_state->texture_changed = second | 2048u;
    render_state->texture_given = first | 2048u;
}

} // namespace gt::game
