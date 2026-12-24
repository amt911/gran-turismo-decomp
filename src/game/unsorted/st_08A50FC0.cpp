// Structured rewrites of functions from 08A50FC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A50FC0 {

using namespace gt::game::structured;

// Forwards to 0x08A50F70 with index 0 and priority 0xFFFF (the static ctor/dtor of one script binding).
void func_08A50FC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A50F70u, {0u, 0xFFFFu});
}

// Destroys the object at self: takes the heap mutex, releases the two holders at self+0 and self+4, then unlocks.
void func_08A50FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08CF6D34u});
        const u32 first = word(rt, self);
        if (first != 0u) call(rt, ctx, 0x08C7AC68u, {first});
        const u32 second = word(rt, self + 4u);
        if (second != 0u) call(rt, ctx, 0x08C7AC68u, {second});
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF6D34u});
}

// Forwards to 0x08A51CCC with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A51D1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A51CCCu, {1u, 0xFFFFu});
}

// Forwards to 0x08A51FD0 with the global pointer at 0x08CF6D78 (v0 is also loaded with 0x08CF0000 first).
void func_08A520B0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A51FD0u, {word(rt, 0x08CF6D78u)});
}

// Forwards to 0x08A5219C with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A521EC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5219Cu, {1u, 0xFFFFu});
}

// Forwards to 0x08A52494 with the global pointer at 0x08CF6D94 (v0 is also loaded with 0x08CF0000 first).
void func_08A52574(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A52494u, {word(rt, 0x08CF6D94u)});
}

// Forwards to 0x08A52868 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A528B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A52868u, {1u, 0xFFFFu});
}

// Forwards to 0x08A52C1C with the global pointer at 0x08CF6DB0 (v0 is also loaded with 0x08CF0000 first).
void func_08A52D30(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A52C1Cu, {word(rt, 0x08CF6DB0u)});
}

// Forwards to 0x08A530D8 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A53128(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A530D8u, {1u, 0xFFFFu});
}

// Forwards to 0x08A53D4C with the global pointer at 0x08CF6DCC (v0 is also loaded with 0x08CF0000 first).
void func_08A53EA4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A53D4Cu, {word(rt, 0x08CF6DCCu)});
}

// Forwards to 0x08A55184 with index 1 and priority 0xFFFF (the static ctor of one script binding).
void func_08A551D4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A55184u, {1u, 0xFFFFu});
}

} // namespace st_08A50FC0
} // namespace gt::game

GT_DECOMP(0x08A50FC0u, gt::game::st_08A50FC0::func_08A50FC0, gt::ReturnKind::Word);
GT_DECOMP(0x08A50FCCu, gt::game::st_08A50FC0::func_08A50FCC, gt::ReturnKind::Word);
GT_DECOMP(0x08A51D1Cu, gt::game::st_08A50FC0::func_08A51D1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A520B0u, gt::game::st_08A50FC0::func_08A520B0, gt::ReturnKind::Word);
GT_DECOMP(0x08A521ECu, gt::game::st_08A50FC0::func_08A521EC, gt::ReturnKind::Word);
GT_DECOMP(0x08A52574u, gt::game::st_08A50FC0::func_08A52574, gt::ReturnKind::Word);
GT_DECOMP(0x08A528B8u, gt::game::st_08A50FC0::func_08A528B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A52D30u, gt::game::st_08A50FC0::func_08A52D30, gt::ReturnKind::Word);
GT_DECOMP(0x08A53128u, gt::game::st_08A50FC0::func_08A53128, gt::ReturnKind::Word);
GT_DECOMP(0x08A53EA4u, gt::game::st_08A50FC0::func_08A53EA4, gt::ReturnKind::Word);
GT_DECOMP(0x08A551D4u, gt::game::st_08A50FC0::func_08A551D4, gt::ReturnKind::Word);
