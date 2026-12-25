// Structured rewrites of functions from 08866510 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08866510 {

using namespace gt::game::structured;

namespace {

// The register $s0 itself: a function that keeps a value there across its calls passes on whatever a callee leaves in it.
static u32 &kept_register_r2141(AllegrexContext &ctx) { return ctx.gpr[16]; }

} // namespace

// (a, -, record, source, outputs): under the lock 0x08CE2DCC resolves `a` in `record`; with the flag +8 the source's value is
// refined into both outputs (48 bytes apart) when +9 is set; with only +9 a fresh local resolves it, and each output takes the chained result.
void func_08866510(Runtime &rt, AllegrexContext &ctx) {
    const u32 a = argument(ctx, 0);
    const u32 record = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 outputs = argument(ctx, 4);
    constexpr u32 kLock = 0x08CE2DCCu;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {kLock});
    const u32 lock = call(rt, ctx, 0x088666E8u, {kLock});
    const u32 resolved = call(rt, ctx, 0x088666F0u, {record, a, lock});
    if (s8_at(rt, record + 8u) != 0) {
        u32 value = call(rt, ctx, 0x088A7308u, {source, resolved});
        if (s8_at(rt, record + 9u) != 0) {
            const u64 id = call_wide(rt, ctx, 0x088A5EE0u, {source});
            for (u32 i = 0u; i < 2u; ++i) {
                value = call(rt, ctx, 0x08897F60u, {outputs + i * 0x30u, value, static_cast<u32>(id), static_cast<u32>(id >> 32)});
            }
        }
    } else if (s8_at(rt, record + 9u) != 0) {
        call(rt, ctx, 0x088A79ACu, {frame.at(0u), 0u});
        u32 value = call(rt, ctx, 0x088A7308u, {frame.at(0u), resolved});
        for (u32 i = 0u; i < 2u; ++i) {
            value = call(rt, ctx, 0x088972BCu, {outputs + i * 0x30u, value});
        }
        call(rt, ctx, 0x088A7548u, {frame.at(0u)});
    }
    call(rt, ctx, guest::heap_unlock, {kLock});
}

// Builds a temporary text, converts it to a float and a string, and when the frame count at +0xC is positive looks up an
// entry (0x088756F0 with 0x08CA0088), takes its part 2 and calls 0x08881A5C with the float; then releases the text.
void func_0887871C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {text});
    const u32 value = call(rt, ctx, 0x08AB856Cu, {text});
    const u32 low = call(rt, ctx, 0x08B77BF4u, {value});
    const float number = call_float(rt, ctx, 0x08B71EC8u, {low, given_high(ctx)});
    const u32 string = call(rt, ctx, 0x08AB856Cu, {text});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 entry = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, string});
        if (entry != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {entry, 2u});
            if (part != 0u) call(rt, ctx, 0x08881A5Cu, {part}, {number});
        }
    }
    const u32 data = word(rt, frame.at(4u));
    const u32 block = data - 0xCu;
    const u32 sentinel = 0x08D75298u;
    give(ctx, sentinel);
    if (block != sentinel) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B93554u, {block, frame.at(0u)});
        }
    }
}

// Sets the (handle, value) pair at +0xC / +0x10 of the record at +0x4C0 of the object a0 points to (value in a2), releasing the
// previous handle through 08B35254 and acquiring the new one through 08B2B5E0.
void func_088E5C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 2);
    const u32 record = word(rt, argument(ctx, 0)) + 0x4C0u;
    GuestFrame frame(ctx, 0x10u);
    const u32 current = word(rt, record + 0x10u);
    give(ctx, current);
    if (current == value) return;
    const u32 old = word(rt, record + 0xCu);
    give(ctx, old);
    if (old != 0u) {
        call(rt, ctx, 0x08B35254u, {old});
        put(rt, record + 0xCu, 0u);
        put(rt, record + 0x10u, 0u);
    }
    if (value == 0u) return;
    const u32 handle = call(rt, ctx, 0x08B2B5E0u, {value});
    put(rt, record + 0xCu, handle);
    put(rt, record + 0x10u, value);
}

} // namespace st_08866510
} // namespace gt::game

GT_DECOMP(0x08866510u, gt::game::st_08866510::func_08866510, gt::ReturnKind::Void);
GT_DECOMP(0x0887871Cu, gt::game::st_08866510::func_0887871C, gt::ReturnKind::Word);
GT_DECOMP(0x088E5C1Cu, gt::game::st_08866510::func_088E5C1C, gt::ReturnKind::Word);
