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

GT_DECOMP(0x089CDFC4u, gt::game::st_089C5148::func_089CDFC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A413B0u, gt::game::st_089C5148::func_08A413B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A41414u, gt::game::st_089C5148::func_08A41414, gt::ReturnKind::Word);
