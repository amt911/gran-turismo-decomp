// Structured rewrites of functions from 08AC4E60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC4E60 {

using namespace gt::game::structured;

// Sets up the timer state of self (a0): locks self+8, clears +0x25A0 and +0x25AC, and stores at +0x25A8 the period
// 1/limit when limit (f12) is above 1/64, else 64.0; then unlocks self+8.
void func_08AC4E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float limit = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {self + 8u});
    const float scale = (float_of(0x3C800000u) < limit) ? 1.0f / limit : 64.0f;
    put(rt, self + 0x25A0u, 0u);
    put_float(rt, self + 0x25A8u, scale);
    put(rt, self + 0x25ACu, 0u);
    tail_call(ctx, guest::heap_unlock, {self + 8u});
}

// Tail-calls 0x08AC4ED4 with a0 = a1 when a1 is non-zero; otherwise returns immediately.
void func_08AC4F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    if (value == 0u) return;
    tail_call(ctx, 0x08AC4ED4u, {value});
}

// If a1 (v0) is non-zero, tail-calls 0x08AC4F98(a1, low byte of a2).
void func_08AC4FF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08AC4F98u, {object, argument(ctx, 2) & 0xFFu});
}

// When a1 is non-zero: calls 0x08AC5014(a1), heap_lock(0x08CFFCCC), 0x08AC653C(a1), 0x08B2B800(0x08CFFCF4, a1),
// then unlocks 0x08CFFCCC; a zero a1 returns at once.
void func_08AC6590(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (value == 0u) return;
    call(rt, ctx, 0x08AC5014u, {value});
    call(rt, ctx, guest::heap_lock, {0x08CFFCCCu});
    call(rt, ctx, 0x08AC653Cu, {value});
    call(rt, ctx, 0x08B2B800u, {0x08CFFCF4u, value});
    tail_call(ctx, guest::heap_unlock, {0x08CFFCCCu});
}

// Stores at self+0x5A4 (a0) the integer part of f12 multiplied by 11250.0.
void func_08AC69F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scaled = float_argument(ctx, 0) * float_of(0x472C4400u);
    put(rt, self + 0x5A4u, static_cast<u32>(gt::trunc_word(scaled)));
}

// Tail-calls the virtual slot +0x2C of the object at a0 with (object, a1, low byte of a2, 0) and f14 = 0.0.
void func_08AC6C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = word(rt, word(rt, object) + 0x2Cu);
    tail_call(ctx, target, {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu, 0u});
}

// Tail-calls 0x08AC6C60(1, 0xFFFF).
void func_08AC6D20(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC6C60u, {1u, 0xFFFFu});
}

// Tail-calls 0x08AC6C60(0, 0xFFFF).
void func_08AC6D2C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AC6C60u, {0u, 0xFFFFu});
}

// Sets up the timer state of self (a0): locks self+8, clears +0x558 and +0x560, and stores at +0x55C the period
// 1/limit when limit (f12) is above 1/64, else 64.0; then unlocks self+8.
void func_08AC75F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float limit = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34888u, {self + 8u});
    const float scale = (float_of(0x3C800000u) < limit) ? 1.0f / limit : 64.0f;
    put(rt, self + 0x558u, 0u);
    put_float(rt, self + 0x55Cu, scale);
    put(rt, self + 0x560u, 0u);
    tail_call(ctx, 0x08B34B24u, {self + 8u});
}

// If a1 (v0) is non-zero, tail-calls 0x08AC766C(a1, low byte of a2).
void func_08AC76C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    give(ctx, object);
    if (object == 0u) return;
    tail_call(ctx, 0x08AC766Cu, {object, argument(ctx, 2) & 0xFFu});
}

// Tail-calls 0x08AC76E8 with a0 = a1 when a1 is non-zero; otherwise returns immediately.
void func_08AC7798(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    if (value == 0u) return;
    tail_call(ctx, 0x08AC76E8u, {value});
}

// Takes the first free one of six 0x1C-byte slots at 0x08CFFD90, fills it from request (a0) and extra (a1), starts
// it through 0x08B28C74 and returns its first word; when all are busy, calls 0x08B1B92C(request, &{0, 0x3000}, extra, 0).
void func_08AC79B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 index = 0u; index != 6u; ++index) {
        const u32 slot = 0x08CFFD90u + index * 0x1Cu;
        const u32 lock = word(rt, slot + 8u);
        call(rt, ctx, 0x08B34888u, {lock});
        if (u8_at(rt, slot + 0x0Du) != 0u) {
            call(rt, ctx, 0x08B34B24u, {lock});
            continue;
        }
        put8(rt, slot + 0x0Du, 1u);
        const u32 first = word(rt, request);
        const u32 second = word(rt, request + 4u);
        const u32 target = word(rt, slot + 4u);
        put(rt, slot + 0x10u, first);
        put(rt, slot + 0x14u, second);
        put(rt, slot + 0x18u, extra);
        call(rt, ctx, 0x08B28C74u, {target});
        call(rt, ctx, 0x08B34B24u, {lock});
        give(ctx, word(rt, slot));
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0x3000u);
    give(ctx, 0x3000u);
    call(rt, ctx, 0x08B1B92Cu, {request, frame.at(0u), extra, 0u});
}

} // namespace st_08AC4E60
} // namespace gt::game

GT_DECOMP(0x08AC4E60u, gt::game::st_08AC4E60::func_08AC4E60, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4F80u, gt::game::st_08AC4E60::func_08AC4F80, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4FF4u, gt::game::st_08AC4E60::func_08AC4FF4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6590u, gt::game::st_08AC4E60::func_08AC6590, gt::ReturnKind::Word);
GT_DECOMP(0x08AC69F4u, gt::game::st_08AC4E60::func_08AC69F4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6C48u, gt::game::st_08AC4E60::func_08AC6C48, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6D20u, gt::game::st_08AC4E60::func_08AC6D20, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6D2Cu, gt::game::st_08AC4E60::func_08AC6D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC75F8u, gt::game::st_08AC4E60::func_08AC75F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC76C8u, gt::game::st_08AC4E60::func_08AC76C8, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7798u, gt::game::st_08AC4E60::func_08AC7798, gt::ReturnKind::Word);
GT_DECOMP(0x08AC79B0u, gt::game::st_08AC4E60::func_08AC79B0, gt::ReturnKind::Word);
