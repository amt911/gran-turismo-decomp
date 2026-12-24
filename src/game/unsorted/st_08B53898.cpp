// Structured rewrites of functions from 08B53898 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B53898 {

using namespace gt::game::structured;

namespace {

namespace v = gt::vfpu;

constexpr u32 kGraphicsState_r185 = 0x08D6CE00u;
constexpr u32 kDisplayList_r185 = 0x08D6CE00u + 0x5Cu;
constexpr u32 kVertexCursor_r185 = 0x08D6CE00u + 0x60u;

enum Vector_r185 : u32 {
    C000 = 0x00u, C010 = 0x01u, C020 = 0x02u, C030 = 0x03u, C100 = 0x04u,
    C400 = 0x10u, C410 = 0x11u, C420 = 0x12u, C430 = 0x13u
};
constexpr u32 lane_r185(u32 column, u32 index) { return column + index * 0x20u; }

// Sets the four lanes of a vector from float bits.
void set_vector_r185(AllegrexContext &ctx, u32 vector, const u32 (&bits)[4]) {
    for (u32 i = 0u; i < 4u; ++i) v::move_to(ctx, bits[i], lane_r185(vector, i));
}

} // namespace

// Draws `count` (a2) 2D points (a3, 8 bytes each) through the 3x3 matrix a1 as the primitive a0: takes count 16-byte vertices
// from the top of the graphics state's vertex area, puts the commands that draw them in the display list and returns the
// advanced list pointer (0 when count is 0).
void func_08B53898(Runtime &rt, AllegrexContext &ctx) {
    const u32 primitive = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 points = argument(ctx, 3);
    if (count == 0u) return;
    const u32 vertices = word(rt, kVertexCursor_r185) - count * 16u;
    put(rt, kVertexCursor_r185, vertices);

    v::unary(ctx, 0u, C010, C000, 4u);                                   // vmov.q C010, C000
    v::load_scalar(rt, ctx, C020, kGraphicsState_r185 + 0x2C4u);         // lv.s S020, 0x2C4
    v::load_scalar(rt, ctx, C000, matrix);
    v::load_scalar(rt, ctx, lane_r185(C000, 1u), matrix + 0xCu);
    v::load_scalar(rt, ctx, lane_r185(C000, 2u), matrix + 0x18u);
    v::vector_init(ctx, lane_r185(C020, 3u), 1u, false);                 // vzero.s S023
    v::load_scalar(rt, ctx, lane_r185(C010, 0u), matrix + 4u);
    v::vector_init(ctx, lane_r185(C030, 2u), 1u, true);                  // vone.s S032
    v::load_scalar(rt, ctx, lane_r185(C010, 1u), matrix + 0x10u);
    v::load_scalar(rt, ctx, lane_r185(C010, 2u), matrix + 0x1Cu);
    v::unary(ctx, 0u, C100, C000, 4u);                                   // vmov.q C100, C000
    if (signed_of(count) > 0) {
        u32 vertex = vertices;
        for (u32 i = 0u; i < count; ++i, vertex += 0x10u) {
            v::unary(ctx, 0u, C000, C030, 4u);                           // vmov.q C000, C030
            v::load_scalar(rt, ctx, lane_r185(C000, 0u), points);
            v::load_scalar(rt, ctx, lane_r185(C000, 1u), points + 4u);
            points += 8u;
            v::unary(ctx, 0u, C030, C000, 4u);                           // vmov.q C030, C000
            v::dot(ctx, lane_r185(C020, 1u), C100, C030, 3u);
            v::dot(ctx, lane_r185(C020, 2u), C010, C030, 3u);
            v::store_quad_left(rt, ctx, C020, vertex + 0xCu);
            v::store_quad_right(rt, ctx, C020, vertex);
        }
    }
    const u32 list = word(rt, kDisplayList_r185);
    const u32 base = 0x10000000u | (vertices >> 24) << 16;
    const u32 address = 0x01000000u | (vertices & 0x00FFFFFFu);
    const u32 vertex_type = 0x12000000u | 0x19Cu;
    const u32 prim = 0x04000000u | (primitive & 7u) << 16 | (count & 0xFFFFu);
    put(rt, list, base);
    put(rt, list + 4u, address);
    put(rt, list + 8u, vertex_type);
    put(rt, list + 0xCu, prim);
    put(rt, kDisplayList_r185, list + 0x10u);
    give(ctx, list + 0x10u);
}

// Draws a textured rectangle: f12-f15 = its corners (x, y, x, y), scaled and moved by the 2D transform of the graphics state,
// f16-f19 = the texture coordinates of the corners. Both go on as pairs of 16-bit integers.
void func_08B55218(Runtime &rt, AllegrexContext &ctx) {
    const u32 corners[4] = {bits_of(float_argument(ctx, 0)), bits_of(float_argument(ctx, 1)),
                            bits_of(float_argument(ctx, 2)), bits_of(float_argument(ctx, 3))};
    const u32 texture[4] = {bits_of(float_argument(ctx, 4)), bits_of(float_argument(ctx, 5)),
                            bits_of(float_argument(ctx, 6)), bits_of(float_argument(ctx, 7))};
    u32 first_corner, second_corner, first_texture, second_texture;
    {
        GuestFrame frame(ctx, 0x50u);
        set_vector_r185(ctx, C010, corners);
        v::store_quad(rt, ctx, C430, frame.at(0x40u));                   // sv.q C430
        v::store_quad(rt, ctx, C420, frame.at(0x30u));                   // sv.q C420
        v::store_quad(rt, ctx, C410, frame.at(0x20u));                   // sv.q C410
        v::store_quad(rt, ctx, C400, frame.at(0x10u));                   // sv.q C400
        v::load_quad(rt, ctx, C400, kGraphicsState_r185 + 0x170u);
        v::load_quad(rt, ctx, C000, kGraphicsState_r185 + 0x180u);
        v::prefix(ctx, 1u, 0x44u);                                       // vpfxt X, Y, X, Y
        v::binary(ctx, v::Binary::Mul, C400, C010, C400, 4u);
        set_vector_r185(ctx, C010, texture);
        v::prefix(ctx, 1u, 0x44u);                                       // vpfxt X, Y, X, Y
        v::binary(ctx, v::Binary::Add, C400, C400, C000, 4u);
        v::float_to_int(ctx, 16u, C410, C010, 16u, 4u);                  // vf2in.q C410, C010, 16 (the jal's delay slot)
        call(rt, ctx, 0x08B59118u, {kGraphicsState_r185, 0xBFDu});
        v::pack_ints(ctx, 3u, C410, C410, 4u);                           // vi2s.q C410, C410
        v::float_to_int(ctx, 16u, C400, C400, 16u, 4u);                  // vf2in.q C400, C400, 16
        v::unary(ctx, 0u, C430, C410, 4u);                               // vmov.q C430, C410
        first_texture = ctx.vfpu_scalar_bits(lane_r185(C410, 0u));       // mfv a3, S410
        second_texture = ctx.vfpu_scalar_bits(lane_r185(C430, 1u));      // mfv t0, S431
        v::pack_ints(ctx, 3u, C400, C400, 4u);                           // vi2s.q C400, C400
        v::load_quad(rt, ctx, C430, frame.at(0x40u));
        v::load_quad(rt, ctx, C410, frame.at(0x20u));
        v::unary(ctx, 0u, C420, C400, 4u);                               // vmov.q C420, C400
        first_corner = ctx.vfpu_scalar_bits(lane_r185(C400, 0u));        // mfv a1, S400
        v::load_quad(rt, ctx, C400, frame.at(0x10u));
        second_corner = ctx.vfpu_scalar_bits(lane_r185(C420, 1u));       // mfv a2, S421
        v::load_quad(rt, ctx, C420, frame.at(0x30u));
    }
    tail_call(ctx, 0x08B552ECu, {kGraphicsState_r185, first_corner, second_corner, first_texture, second_texture});
}

// object (a0), mask (a1): clears the mask's bits in word(object + 0x6C); for each bit that was set, from the highest down,
// calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with (object, handler). Returns the leading-zero
// count of the last bits (32 after the last bit); nothing to clear leaves v0 untouched.
void func_08B59118(Runtime &rt, AllegrexContext &ctx) {
    const auto clz = [](u32 x) { return x == 0u ? 32u : static_cast<u32>(__builtin_clz(x)); };
    const u32 object = argument(ctx, 0);
    const u32 mask = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, object + 0x6Cu);
    u32 bits = flags & mask;
    if (bits == 0u) return;
    put(rt, object + 0x6Cu, ~mask & flags);
    u32 entry = 0x08CE0E54u;
    u32 shift = clz(bits);
    do {
        entry -= shift * 4u + 4u;  // one entry back per bit, the clear ones above included
        const u32 handler = word(rt, entry);
        bits = (bits << shift) << 1;
        call(rt, ctx, handler, {object, handler});
        shift = clz(bits);
    } while (bits != 0u);
    give(ctx, shift);
}

// Calls 0x08B62884(self, first, second, third); when it answers zero the object at *(self + 8) runs its slot 0x18 with
// the same arguments. Returns 1 or that slot's answer (both in v0 and v1).
void func_08B628BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 handled = call(rt, ctx, 0x08B62884u, {self, first, second, third});
    if (handled == 0u) {
        const u32 object = word(rt, self + 8u);
        const u32 answer = call_virtual(rt, ctx, object, 0x18u, {object, first, second, third});
        give_pair(ctx, answer, answer);
    } else {
        give_pair(ctx, 1u, 1u);
    }
}

// Compares the keys (a0[4], a3[4]): equal records t0, a2 and a category in t3; otherwise, when t0 == t2 and t1[4] ==
// a0[4], records a2 in t3[8]; else calls the virtual +0x1C of the object in a0[8]. Answers 0 or that call's result.
void func_08B62934(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    const u32 sixth = argument(ctx, 6);
    const u32 record = argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 4u) == word(rt, third + 4u)) {
        const u32 category = sixth == fourth + first ? 6u : 1u;
        put(rt, record + 4u, second);
        put(rt, record + 0u, fourth);
        if (signed_of(first) >= 0) {
            put(rt, record + 0xCu, category);
        } else if (first == 0xFFFFFFFEu) {
            put(rt, record + 0xCu, 1u);
        }
        give(ctx, 0u);
        return;
    }
    if (fourth == sixth && word(rt, fifth + 4u) == word(rt, self + 4u)) {
        put(rt, record + 8u, second);
        give(ctx, 0u);
        return;
    }
    const u32 holder = word(rt, self + 8u);
    give(ctx, call_virtual(rt, ctx, holder, 0x1Cu, {holder}));
}

// __vmi_class_type_info::__do_dyncast (libstdc++): a0 type, a1 src2dst, a2 access path, a3 dst type, t0 object, t1 src type,
// t2 src pointer, t3 result {+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 details}. Walks the bases, last
// first; returns "ambiguous".
void func_08B6300C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 src2dst = argument(ctx, 1);
    const u32 access_path = argument(ctx, 2);
    const u32 dst_type = argument(ctx, 3);
    const u32 object = argument(ctx, 4);
    const u32 src_type = argument(ctx, 5);
    const u32 src_ptr = argument(ctx, 6);
    const u32 result = argument(ctx, 7);
    GuestFrame frame(ctx, 0x70u);
    const u32 inner = frame.at(0u);  // the result record of one base

    if ((word(rt, result + 0x10u) & 0x10u) != 0u) put(rt, result + 0x10u, word(rt, self + 8u));

    if (object == src_ptr && word(rt, self + 4u) == word(rt, src_type + 4u)) {
        put(rt, result + 8u, access_path);
        give(ctx, 0u);
        return;
    }
    if (word(rt, self + 4u) == word(rt, dst_type + 4u)) {
        put(rt, result + 4u, access_path);
        put(rt, result, object);
        if (signed_of(src2dst) >= 0) {
            put(rt, result + 0xCu, src_ptr != object + src2dst ? 1u : 6u);
        } else if (src2dst == 0xFFFFFFFEu) {
            put(rt, result + 0xCu, 1u);
        }
        give(ctx, 0u);
        return;
    }

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (signed_of(other) >= 4 && !((other & 1u) != 0u && (word(rt, self + 8u) & 2u) != 0u)) return 1u;
        if (signed_of(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        return call_virtual(rt, ctx, dst_type, 0x20u, {dst_type, src2dst, candidate, src_type, src_ptr});
    };

    const u32 base_count = word(rt, self + 0xCu);
    u32 ambiguous = 0u;
    for (u32 done = 0u; done != base_count; ++done) {
        const u32 base = self + 0x10u + (base_count - 1u - done) * 8u;  // {+0 type, +4 offset and flags}
        const u32 offset_flags = word(rt, base + 4u);
        const u32 details = word(rt, result + 0x10u);
        put(rt, inner, 0u);
        put(rt, inner + 4u, 0u);
        put(rt, inner + 8u, 0u);
        put(rt, inner + 0xCu, 0u);
        put(rt, inner + 0x10u, details);
        u32 path = access_path;
        u32 offset = static_cast<u32>(signed_of(offset_flags) >> 8);
        if ((offset_flags & 1u) != 0u) {  // virtual base: the offset is in the vtable
            path |= 1u;
            offset = word(rt, word(rt, object) + offset);
        }
        const u32 base_ptr = object + offset;
        if ((offset_flags & 2u) == 0u) {  // not a public base
            if (src2dst == 0xFFFFFFFEu && (details & 3u) == 0u) continue;
            path &= ~2u;
        }

        const u32 base_type = word(rt, base);
        const u32 base_ambiguous = call_virtual(rt, ctx, base_type, 0x1Cu,
                                                {base_type, src2dst, path, dst_type, base_ptr, src_type, src_ptr, inner});
        const u32 whole2src = word(rt, result + 8u) | word(rt, inner + 8u);
        u32 new_kind = word(rt, inner + 0xCu);
        put(rt, result + 8u, whole2src);
        if (new_kind == 6u || new_kind == 2u) {
            const u32 found = word(rt, inner);
            const u32 whole2dst = word(rt, inner + 4u);
            put(rt, result + 0xCu, new_kind);
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            give(ctx, base_ambiguous);
            return;
        }

        const u32 dst = word(rt, result);
        const u32 found = word(rt, inner);
        if (ambiguous == 0u && dst == 0u) {  // the first candidate
            const u32 whole2dst = word(rt, inner + 4u);
            put(rt, result, found);
            put(rt, result + 4u, whole2dst);
            if (found != 0u && whole2src != 0u && (word(rt, self + 8u) & 1u) == 0u) {
                give(ctx, base_ambiguous);
                return;
            }
            ambiguous = base_ambiguous;
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        if (dst != 0u && found == dst) {  // the same destination again
            const u32 previous = word(rt, result + 4u);
            put(rt, result + 4u, previous | word(rt, inner + 4u));
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        const bool conflict = dst != 0u ? found != 0u || (base_ambiguous & 1u) != 0u : found != 0u && (ambiguous & 1u) != 0u;
        if (!conflict) {
            if (whole2src == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }

        u32 old_kind = word(rt, result + 0xCu);
        if (signed_of(whole2src) < 4 || ((whole2src & 1u) != 0u && (word(rt, result + 0x10u) & 2u) != 0u)) {
            if (signed_of(old_kind) <= 0) old_kind = settle(new_kind, dst);
            if (signed_of(new_kind) <= 0) new_kind = settle(old_kind, word(rt, inner));
        } else {
            if (old_kind == 0u) old_kind = 1u;
            if (new_kind == 0u) new_kind = 1u;
        }

        if (signed_of(old_kind ^ new_kind) < 4) {
            if (signed_of(old_kind & new_kind) >= 4) {
                put(rt, result + 0xCu, 2u);
                put(rt, result, 0u);
                give(ctx, 1u);
                return;
            }
            const u32 current = word(rt, result + 8u);
            ambiguous = 1u;
            put(rt, result + 0xCu, 1u);
            put(rt, result, 0u);
            if (current == 4u) {
                give(ctx, ambiguous);
                return;
            }
            continue;
        }
        if (signed_of(new_kind) >= 4) {
            old_kind = new_kind;
            put(rt, result, word(rt, inner));
            ambiguous = 0u;
            put(rt, result + 4u, word(rt, inner + 4u));
        }
        put(rt, result + 0xCu, old_kind);
        if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (word(rt, result + 8u) == 4u) {
            give(ctx, ambiguous);
            return;
        }
    }
    give(ctx, ambiguous);
}

} // namespace st_08B53898
} // namespace gt::game

GT_DECOMP(0x08B53898u, gt::game::st_08B53898::func_08B53898, gt::ReturnKind::Word);
GT_DECOMP(0x08B55218u, gt::game::st_08B53898::func_08B55218, gt::ReturnKind::Word);
GT_DECOMP(0x08B59118u, gt::game::st_08B53898::func_08B59118, gt::ReturnKind::Word);
GT_DECOMP(0x08B628BCu, gt::game::st_08B53898::func_08B628BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B62934u, gt::game::st_08B53898::func_08B62934, gt::ReturnKind::Word);
GT_DECOMP(0x08B6300Cu, gt::game::st_08B53898::func_08B6300C, gt::ReturnKind::Word);
