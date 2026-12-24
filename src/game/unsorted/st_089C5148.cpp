// Structured rewrites of functions from 089C5148 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C5148 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_zr455(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_zr455(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

} // namespace

// Builds a transform (0x089A8B20(self, a1, count)), dropping its offset path unless it is the identity. Fills a block of count 0x1C-byte
// records from the pairs at t0 and a3 (a3's moved by the transform), submits it and returns 0x08B55588(a1, count).
void func_089C5148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 count_in = argument(ctx, 2);
    const u32 first_pairs = argument(ctx, 3);
    const u32 second_pairs = argument(ctx, 4);
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x1Cu), argument1);
    put(rt, frame.at(0x20u), count_in);
    const u32 transform = call(rt, ctx, 0x089A8B20u, {self, argument1, count_in});
    put(rt, frame.at(0x14u), transform);
    put(rt, frame.at(0x18u), transform);
    const float one = 1.0f;
    if (!(float_at(rt, transform) == one && float_at(rt, transform + 4u) == 0.0f
          && float_at(rt, transform + 8u) == 0.0f && float_at(rt, transform + 0xCu) == 0.0f
          && float_at(rt, transform + 0x10u) == one && float_at(rt, transform + 0x14u) == 0.0f
          && float_at(rt, transform + 0x20u) == one)) {
        put(rt, frame.at(0x18u), 0u);
    }
    call(rt, ctx, 0x089A8BF4u, {self});
    const u32 records = call(rt, ctx, 0x08B550E0u, {word(rt, frame.at(0x20u)) * 0x1Cu});
    u32 block = records;
    if (s32_at(rt, frame.at(0x20u)) > 0) {
        put(rt, frame.at(0x10u), 0u);
        for (u32 index = 0u;; ++index) {
            const u32 input = second_pairs + 8u * index;
            const u32 record = records + 0x1Cu * index;
            put_float(rt, record, float_at(rt, input));
            put_float(rt, record + 4u, float_at(rt, input + 4u));
            put(rt, record + 8u, 0xFFFFFFFFu);
            put8(rt, record + 0xCu, 0u);
            put8(rt, record + 0xDu, 0u);
            put8(rt, record + 0xEu, 0x7Fu);
            put8(rt, record + 0xFu, 0u);
            const u32 offset_source = word(rt, frame.at(0x18u));
            if (offset_source != 0u) {
                put_float(rt, frame.at(0u), add_zr455(float_at(rt, first_pairs + 8u * index), float_at(rt, offset_source + 0x18u)));
                put_float(rt, frame.at(4u), add_zr455(float_at(rt, first_pairs + 8u * index + 4u), float_at(rt, offset_source + 0x1Cu)));
            } else {
                put(rt, frame.at(0x30u), block);
                call(rt, ctx, 0x08B4AD64u, {frame.at(0u), word(rt, frame.at(0x14u)), first_pairs + 8u * index});
                block = word(rt, frame.at(0x30u));
            }
            const u32 next = word(rt, frame.at(0x10u)) + 1u;
            put(rt, frame.at(0x10u), next);
            put_float(rt, record + 0x10u, float_at(rt, frame.at(0u)));
            put_float(rt, record + 0x14u, float_at(rt, frame.at(4u)));
            put(rt, record + 0x18u, 0u);
            if (word(rt, frame.at(0x20u)) == next) break;
        }
    }
    call(rt, ctx, 0x08B555F8u, {block});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0x101u, 3u, 0x103u});
    call(rt, ctx, 0x08B55588u, {word(rt, frame.at(0x1Cu)), word(rt, frame.at(0x20u))});
}

// Eases from f13 towards f12: when bit 0x20 at object+0x14C is set and the gap is within |f14|, by |f14| * f15, snapping to f12 once
// that close. Otherwise by the gap times f15, returning f12 when that step is under 0x3C23D70A.
void func_089CD7EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float target = float_argument(ctx, 0);
    const float previous = float_argument(ctx, 1);
    const float limit = std::fabs(float_argument(ctx, 2));
    const float factor = float_argument(ctx, 3);
    const u32 flag = word(rt, object + 0x14Cu) & 0x20u;
    give(ctx, flag);
    const float gap = target - previous;
    float value;
    if (flag != 0u && !(limit < std::fabs(gap))) {
        const float rate = mul_zr455(limit, factor);
        value = 0.0f < gap ? add_zr455(previous, rate) : previous - rate;
        if (std::fabs(target - value) <= rate) value = target;
    } else {
        const float step = mul_zr455(gap, factor);
        value = std::fabs(step) < float_of(0x3C23D70Au) ? target : add_zr455(previous, step);
    }
    give_float(ctx, value);
}

// Returns the element count of the vector at object+0x160+0xC*index, where index is the word at object+0x178.
void func_089CDFC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = word(rt, object + 0x178u);
    const u32 vector = object + index * 0xCu + 0x160u;
    const u32 begin = word(rt, vector);
    const u32 end = word(rt, vector + 4u);
    give(ctx, static_cast<u32>(signed_of(end - begin) >> 2));
}

// (owner, value): pushes value into the vector at owner + 0x14. A full vector (end == limit) goes to 0x08C1ABE0(list, end, value);
// otherwise 0x08A40C24 builds the element at a non-null end and the end advances by 4.
void func_08A413B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 list = owner + 0x14u;
    u32 end;
    {
        GuestFrame frame(ctx, 0x10u);
        end = word(rt, list + 4u);
        const u32 limit = word(rt, list + 8u);
        give(ctx, limit);
        if (end != limit) {
            if (end != 0u) {
                call(rt, ctx, 0x08A40C24u, {end, value, value});
                end = word(rt, list + 4u);
            }
            put(rt, list + 4u, end + 4u);
            return;
        }
    }
    tail_call(ctx, 0x08C1ABE0u, {list, end, value});
}

// (-, source, a2, other): builds two holders on the frame (0x08A40E90 from other, 0x08A40CF8 from source), checks the second's
// object for null, pushes the first into that object's vector with 0x08A413B0 and destroys both holders.
void func_08A41414(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(0u);
    call(rt, ctx, 0x08A40E90u, {first_holder, other, third});
    call(rt, ctx, 0x08A40CF8u, {second_holder, source});
    const u32 object = word(rt, second_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBCCu});
    call(rt, ctx, 0x08A413B0u, {object, first_holder});
    call(rt, ctx, guest::holder_destroy, {second_holder});
    call(rt, ctx, guest::holder_destroy, {first_holder});
}

} // namespace st_089C5148
} // namespace gt::game

GT_DECOMP(0x089C5148u, gt::game::st_089C5148::func_089C5148, gt::ReturnKind::Word);
GT_DECOMP(0x089CD7ECu, gt::game::st_089C5148::func_089CD7EC, gt::ReturnKind::Float);
GT_DECOMP(0x089CDFC4u, gt::game::st_089C5148::func_089CDFC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A413B0u, gt::game::st_089C5148::func_08A413B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A41414u, gt::game::st_089C5148::func_08A41414, gt::ReturnKind::Word);
