// shape_batch_9: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// Allegrex `trunc.w.s`: NaN and anything at or above 2^31 give 0x7FFFFFFF, anything at or below -2^31 gives 0x80000000.
[[maybe_unused]] u32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFFu;
    if (value <= -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

// A word at any alignment (the original's lwl/lwr and swl/swr).
u32 unaligned_word(Runtime &rt, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
void put_unaligned_word(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
} // namespace

// Asks the object (vtable slot 0x44) for a value and hands it to the target object at +4.
void func_088CE870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target_object = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x44u);
        target_object = word(rt, self + 0x4u);
        ctx.gpr[3] = table;
        value = call_indirect(rt, ctx, method, {self});
    }
    gt::tail_call(ctx, 0x088DAE00u, {target_object, value});
}

// Forwards to the inner object's vtable slot 0x8C, when there is one.
void func_088E9804(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 owner = ctx.gpr[6];
    ctx.gpr[3] = second;
    if (owner == 0u) return;
    const u32 inner = word(rt, owner + 0x134u);
    ctx.gpr[2] = inner;
    if (inner == 0u) return;
    const u32 table = word(rt, inner);
    ctx.gpr[2] = table;
    gt::tail_call(ctx, word(rt, table + 0x8Cu), {inner, first, second});
}

// Virtual call (slot 0xF4) on the device with the mode picked from the argument.
void func_088ECD98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 device = word(rt, self + 0x538u);
    const u32 table = word(rt, device);
    const u32 mode = ~value == 0u ? 0u : 2u;
    const u32 method = word(rt, table + 0xF4u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {device, mode, value, 1u, self + 0x128u, 0x50u});
}

// Copies a counted reference and adds one to its count.
void func_088FC5FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    put(rt, out, word(rt, source + 0x10u));
    const u32 control = word(rt, source + 0x14u);
    put(rt, out + 0x4u, control);
    if (control != 0u) put(rt, control + 0x4u, word(rt, control + 0x4u) + 1u);
    ctx.gpr[2] = out;
}

// The inner object's vtable slot 0x54, or 10000.0 without one.
void func_089175C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 inner = word(rt, ctx.gpr[4] + 0x4u);
    ctx.fpr[0] = 10000.0f;
    ctx.gpr[2] = inner;
    if (inner == 0u) return;
    const u32 table = word(rt, inner);
    const u32 method = word(rt, table + 0x54u);
    ctx.gpr[2] = table;
    ctx.gpr[3] = method;
    gt::tail_call(ctx, method, {inner});
}

// Runs the base step, then vtable slot 0x230 with 1.
void func_089F177C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089E0288u, {self});
    }
    const u32 table = word(rt, self);
    ctx.gpr[2] = table;
    gt::tail_call(ctx, word(rt, table + 0x230u), {self, 1u});
}

// Distance of the value from zero over the range (1.0 when the range is not positive), stored at +0x88.
void func_089F663C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float range = ctx.fpr[12];
    const float value = float_at(rt, self + 0x84u);
    if (range <= 0.0f) range = 1.0f;
    const float ratio = std::fabs(value - float_at(rt, self + 0x80u)) / range;
    put_float(rt, self + 0x88u, ratio);
    ctx.fpr[0] = ratio;
}

// Static init/fini entry: registers only for (1, 0xFFFF).
void func_08A4D3E0(Runtime &, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    gt::tail_call(ctx, 0x08B2EDD4u, {0x08CF68F0u, 0x08CAF140u});
}

// Stores the value at +0x4C and, when it is not zero, tells the child.
void func_08AD1F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    put_float(rt, self + 0x4Cu, value);
    if (value == 0.0f) return;
    const u32 child = word(rt, self + 0x78u);
    ctx.gpr[2] = child;
    if (child == 0u) return;
    gt::tail_call(ctx, 0x08AD1E98u, {child, self});
}

// Takes the entry's pending id (leaving -1) and releases it when it was one.
void func_08AD5B4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = ctx.gpr[4] + (ctx.gpr[5] << 4);
    const u32 holder = word(rt, entry + 0x4u);
    const u32 id = word(rt, holder + 0x4u);
    put(rt, holder + 0x4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = holder;
    if (static_cast<s32>(id) < 0) return;
    gt::tail_call(ctx, 0x08ADF7F8u, {id, 1u, id});
}

// The pair (id, state) of a request: (-1, -1) when it has data (marked state 2), else (its owner's id, 0).
void func_08B11FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = ctx.gpr[5];
    u32 id = 0xFFFFFFFFu;
    u32 state = 0xFFFFFFFFu;
    if (word(rt, request + 0xCu) != 0u) {
        put(rt, request + 0x4u, 2u);
    } else {
        state = 0u;
        id = word(rt, word(rt, request + 0x10u) + 0x8u);
    }
    ctx.gpr[2] = id;
    ctx.gpr[3] = state;
}

// Calls with the three fields and keeps the result in the first word.
void func_08B2E930(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 second = word(rt, self + 0x8u);
    const u32 third = word(rt, self + 0xCu);
    put(rt, self, call(rt, ctx, 0x08C7A9A8u, {word(rt, self + 0x4u), second, third}));
}

// Appends the GE command 0x9B with the face culling bit to the display list.
void func_08B59360(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 face = word(rt, self + 0x74u);
    const u32 flip = word(rt, self + 0x78u);
    const u32 list = word(rt, self + 0x5Cu);
    if (flip == 1u) face ^= 1u;
    put(rt, self + 0x7Cu, face);
    put(rt, list, 0x9B000000u | (face & 1u));
    put(rt, self + 0x5Cu, list + 0x4u);
    ctx.gpr[2] = list + 0x4u;
}

// Constructor: clears the fields and sets 50.0 at +0x18.
void func_08BAE088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x10u, 0u);
    put_float(rt, self + 0x18u, 50.0f);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = self;
}

// Thunk (this - 0x18): the number of 32-byte elements in the current bucket.
void func_08BBB14C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bucket = self + word(rt, self + 0x48u) * 12u + 0x10u;
    const u32 begin = word(rt, bucket + 0xCu);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(word(rt, bucket + 0x10u) - begin) >> 5);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBB144(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBB14Cu, {ctx.gpr[4] - 0x18u});
}

// Passes two words, copied to the stack, to the worker.
void func_08BFFBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8CAECu + 0x4u);
    const u32 first = word(rt, 0x08C8CAECu);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8CAECu;
    call(rt, ctx, 0x08BFFAFCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
// func_08BFFBCC with other constants:
void func_08BFFCB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8CB04u + 0x4u);
    const u32 first = word(rt, 0x08C8CB04u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8CB04u;
    call(rt, ctx, 0x08BFFC10u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0ABB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D840u + 0x4u);
    const u32 first = word(rt, 0x08C8D840u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D840u;
    call(rt, ctx, 0x08C0AAE0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0ABE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D848u + 0x4u);
    const u32 first = word(rt, 0x08C8D848u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D848u;
    call(rt, ctx, 0x08C0AAE0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D850u + 0x4u);
    const u32 first = word(rt, 0x08C8D850u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D850u;
    call(rt, ctx, 0x08C0AAE0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AD1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D858u + 0x4u);
    const u32 first = word(rt, 0x08C8D858u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D858u;
    call(rt, ctx, 0x08C0AC4Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D860u + 0x4u);
    const u32 first = word(rt, 0x08C8D860u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D860u;
    call(rt, ctx, 0x08C0AC4Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AD84(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D868u + 0x4u);
    const u32 first = word(rt, 0x08C8D868u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D868u;
    call(rt, ctx, 0x08C0AC4Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0ADB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D870u + 0x4u);
    const u32 first = word(rt, 0x08C8D870u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D870u;
    call(rt, ctx, 0x08C0AC4Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0ADEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D878u + 0x4u);
    const u32 first = word(rt, 0x08C8D878u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D878u;
    call(rt, ctx, 0x08C0AC4Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AEF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D880u + 0x4u);
    const u32 first = word(rt, 0x08C8D880u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D880u;
    call(rt, ctx, 0x08C0AE20u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AFC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8A0u + 0x4u);
    const u32 first = word(rt, 0x08C8D8A0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8A0u;
    call(rt, ctx, 0x08C0AF24u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0AFF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8A8u + 0x4u);
    const u32 first = word(rt, 0x08C8D8A8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8A8u;
    call(rt, ctx, 0x08C0AF24u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B02C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8B0u + 0x4u);
    const u32 first = word(rt, 0x08C8D8B0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8B0u;
    call(rt, ctx, 0x08C0AF24u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B100(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8B8u + 0x4u);
    const u32 first = word(rt, 0x08C8D8B8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8B8u;
    call(rt, ctx, 0x08C0B060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B134(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8C0u + 0x4u);
    const u32 first = word(rt, 0x08C8D8C0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8C0u;
    call(rt, ctx, 0x08C0B060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B168(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8C8u + 0x4u);
    const u32 first = word(rt, 0x08C8D8C8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8C8u;
    call(rt, ctx, 0x08C0B060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B19C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8D0u + 0x4u);
    const u32 first = word(rt, 0x08C8D8D0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8D0u;
    call(rt, ctx, 0x08C0B060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8D8u + 0x4u);
    const u32 first = word(rt, 0x08C8D8D8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8D8u;
    call(rt, ctx, 0x08C0B060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C0B2A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8D8E0u + 0x4u);
    const u32 first = word(rt, 0x08C8D8E0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8D8E0u;
    call(rt, ctx, 0x08C0B204u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19588(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E580u + 0x4u);
    const u32 first = word(rt, 0x08C8E580u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E580u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C195BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E588u + 0x4u);
    const u32 first = word(rt, 0x08C8E588u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E588u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C195F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E590u + 0x4u);
    const u32 first = word(rt, 0x08C8E590u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E590u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19624(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E598u + 0x4u);
    const u32 first = word(rt, 0x08C8E598u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E598u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19658(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5A0u + 0x4u);
    const u32 first = word(rt, 0x08C8E5A0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5A0u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1968C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5A8u + 0x4u);
    const u32 first = word(rt, 0x08C8E5A8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5A8u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C196C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5B0u + 0x4u);
    const u32 first = word(rt, 0x08C8E5B0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5B0u;
    call(rt, ctx, 0x08C194B8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C197C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5B8u + 0x4u);
    const u32 first = word(rt, 0x08C8E5B8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5B8u;
    call(rt, ctx, 0x08C196F4u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C197F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5C0u + 0x4u);
    const u32 first = word(rt, 0x08C8E5C0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5C0u;
    call(rt, ctx, 0x08C196F4u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C198EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5D8u + 0x4u);
    const u32 first = word(rt, 0x08C8E5D8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5D8u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19920(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5E0u + 0x4u);
    const u32 first = word(rt, 0x08C8E5E0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5E0u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19954(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5E8u + 0x4u);
    const u32 first = word(rt, 0x08C8E5E8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5E8u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19988(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5F0u + 0x4u);
    const u32 first = word(rt, 0x08C8E5F0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5F0u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C199BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E5F8u + 0x4u);
    const u32 first = word(rt, 0x08C8E5F8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E5F8u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C199F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E600u + 0x4u);
    const u32 first = word(rt, 0x08C8E600u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E600u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E608u + 0x4u);
    const u32 first = word(rt, 0x08C8E608u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E608u;
    call(rt, ctx, 0x08C1984Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E610u + 0x4u);
    const u32 first = word(rt, 0x08C8E610u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E610u;
    call(rt, ctx, 0x08C19A58u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C19B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E618u + 0x4u);
    const u32 first = word(rt, 0x08C8E618u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E618u;
    call(rt, ctx, 0x08C19A58u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6A0u + 0x4u);
    const u32 first = word(rt, 0x08C8E6A0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6A0u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AF04(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6A8u + 0x4u);
    const u32 first = word(rt, 0x08C8E6A8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6A8u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AF38(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6B0u + 0x4u);
    const u32 first = word(rt, 0x08C8E6B0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6B0u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AF6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6B8u + 0x4u);
    const u32 first = word(rt, 0x08C8E6B8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6B8u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AFA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6C0u + 0x4u);
    const u32 first = word(rt, 0x08C8E6C0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6C0u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1AFD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6C8u + 0x4u);
    const u32 first = word(rt, 0x08C8E6C8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6C8u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B008(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6D0u + 0x4u);
    const u32 first = word(rt, 0x08C8E6D0u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6D0u;
    call(rt, ctx, 0x08C1AE00u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B11C(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E6F8u + 0x4u);
    const u32 first = word(rt, 0x08C8E6F8u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E6F8u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B150(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E700u + 0x4u);
    const u32 first = word(rt, 0x08C8E700u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E700u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B184(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E708u + 0x4u);
    const u32 first = word(rt, 0x08C8E708u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E708u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E710u + 0x4u);
    const u32 first = word(rt, 0x08C8E710u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E710u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E718u + 0x4u);
    const u32 first = word(rt, 0x08C8E718u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E718u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B220(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E720u + 0x4u);
    const u32 first = word(rt, 0x08C8E720u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E720u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B254(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E728u + 0x4u);
    const u32 first = word(rt, 0x08C8E728u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E728u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}
void func_08C1B288(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = word(rt, 0x08C8E730u + 0x4u);
    const u32 first = word(rt, 0x08C8E730u);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), second);
    put(rt, frame.at(0x0u), first);
    ctx.gpr[2] = 0x08C8E730u;
    call(rt, ctx, 0x08C1B07Cu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], frame.at(0x0u), second, first});
}

// The number of 8-byte elements in bucket `a0+0x54` (0 for a negative one).
void func_08888280(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = word(rt, self + 0x54u);
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 bucket = self + index * 12u + 0x20u;
        const u32 begin = word(rt, bucket + 0x8u);
        count = static_cast<u32>(static_cast<s32>(word(rt, bucket + 0xCu) - begin) >> 3);
    }
    ctx.gpr[2] = count;
}
// func_08888280 with other constants:
void func_08889994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = word(rt, self + 0x48u);
    u32 count = 0u;
    if (static_cast<s32>(index) >= 0) {
        const u32 bucket = self + index * 12u + 0x10u;
        const u32 begin = word(rt, bucket + 0xCu);
        count = static_cast<u32>(static_cast<s32>(word(rt, bucket + 0x10u) - begin) >> 3);
    }
    ctx.gpr[2] = count;
}

// Clears the array of +0x14 words at +0x20.
void func_088A12C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = word(rt, self + 0x14u);
    if (static_cast<s32>(result) > 0) {
        s32 index = 0;
        do {
            const u32 array = word(rt, self + 0x20u);
            put(rt, array + static_cast<u32>(index) * 4u, 0u);
            ++index;
        } while (index < static_cast<s32>(word(rt, self + 0x14u)));
        result = 0u;
    }
    ctx.gpr[2] = result;
}

// Counts the request, then the device's vtable slot 0xF4.
void func_088ECDCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    const u32 count = word(rt, request + 0x80u);
    rt.memory().store8(request + 0x88u, 0u);
    put(rt, request + 0x80u, count + 1u);
    const u32 device = word(rt, self + 0x538u);
    const u32 table = word(rt, device);
    const u32 method = word(rt, table + 0xF4u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {device, 0u, 0xFFFFFFFFu, 2u, request, 0x90u});
}

// Copies the counted reference at +0x2C and adds one to its count.
void func_088FC6C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = word(rt, ctx.gpr[5] + 0x2Cu);
    put(rt, out, word(rt, source));
    const u32 control = word(rt, source + 0x4u);
    put(rt, out + 0x4u, control);
    if (control != 0u) put(rt, control + 0x4u, word(rt, control + 0x4u) + 1u);
    ctx.gpr[2] = out;
}

// Keeps the current values as previous ones, then vtable slot 0x10C.
void func_08977320(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x90u, word(rt, self + 0x8Cu));
    for (u32 i = 0u; i < 22u; ++i) put(rt, self + 0xECu + i * 4u, word(rt, self + 0x94u + i * 4u));
    const u32 table = word(rt, self);
    ctx.gpr[2] = table;
    ctx.gpr[3] = self + 22u * 4u;
    gt::tail_call(ctx, word(rt, table + 0x10Cu), {self, 22u});
}

// The float at +0x14 as an unsigned byte.
void func_08A878C0(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[4] + 0x14u);
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    ctx.gpr[3] = number;
    ctx.gpr[2] = number & 0xFFu;
}
// func_08A878C0 with other constants:
void func_08A878F8(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[4] + 0x14u);
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    ctx.gpr[3] = number;
    ctx.gpr[2] = number & 0xFFFFu;
}

// The float at +0x14 as an unsigned word.
void func_08A87930(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[4] + 0x14u);
    const u32 number = 2147483648.0f <= value ? trunc_w_s(value - 2147483648.0f) | 0x80000000u : trunc_w_s(value);
    ctx.gpr[3] = number;
    ctx.gpr[2] = number;
}

// Static init/fini entry: registers only for (1, 0xFFFF).
void func_08ABB5AC(Runtime &, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    gt::tail_call(ctx, 0x08AB9688u, {0x08CFFA94u, 0x08ABBC64u, 0u});
}
// func_08ABB5AC with other constants:
void func_08B34158(Runtime &, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[3] = priority;
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    gt::tail_call(ctx, 0x08B2DC78u, {0x08D69260u, 0x08B3419Cu, 0u});
}

// Copies five words of the global block into the output and answers 1.
void func_08AC8964(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 fifth = word(rt, 0x08CFFE40u + 0x98u);
    const u32 first = word(rt, 0x08CFFE40u + 0x88u);
    const u32 second = word(rt, 0x08CFFE40u + 0x8Cu);
    const u32 third = word(rt, 0x08CFFE40u + 0x90u);
    const u32 fourth = word(rt, 0x08CFFE40u + 0x94u);
    put(rt, out + 0x10u, fifth);
    put(rt, out, first);
    put(rt, out + 0x4u, second);
    put(rt, out + 0x8u, third);
    put(rt, out + 0xCu, fourth);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = fifth;
}

// Whether two slots hold the same byte (same index: yes; a negative one: no).
void func_08AD59AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    u32 same = 1u;
    if (first != second) {
        same = 0u;
        if (static_cast<s32>(first) >= 0 && static_cast<s32>(second) >= 0) {
            const std::uint8_t a = rt.memory().load8(first + self + 0x64u);
            const std::uint8_t b = rt.memory().load8(second + self + 0x64u);
            same = a == b ? 1u : 0u;
        }
    }
    ctx.gpr[2] = same;
}

// Whether the pair matches the one kept at +0x28/+0x2C (only when +0x24 is set).
void func_08AD610C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    if (word(rt, self + 0x24u) != 0u && word(rt, self + 0x28u) == word(rt, key) &&
        word(rt, self + 0x2Cu) == word(rt, key + 0x4u)) {
        found = 1u;
    }
    ctx.gpr[2] = found;
}

// Whether the key matches the entry at +0x2C/+0x24 (only when +0x28 is set).
void func_08AD62F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    u32 found = 0u;
    if (word(rt, self + 0x28u) != 0u && word(rt, self + 0x2Cu) == word(rt, key)) {
        const u32 number = (word(rt, key + 0x4u) >> 1) & 0xFFFFu;
        if (rt.memory().load16(self + 0x24u) == number) found = 1u;
    }
    ctx.gpr[2] = found;
}

// Walks the list from +0x1C up to the first node with a negative id; answers 0.
void func_08AE8464(Runtime &rt, AllegrexContext &ctx) {
    u32 node = word(rt, ctx.gpr[4] + 0x1Cu);
    if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    while (node != 0u) {
        node = word(rt, node + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}
// func_08AE8464 with other constants:
void func_08AE849C(Runtime &rt, AllegrexContext &ctx) {
    u32 node = word(rt, ctx.gpr[4] + 0x1Cu);
    if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    while (node != 0u) {
        node = word(rt, node + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}
void func_08AE84D4(Runtime &rt, AllegrexContext &ctx) {
    u32 node = word(rt, ctx.gpr[4] + 0x1Cu);
    if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    while (node != 0u) {
        node = word(rt, node + 0x4u);
        if (static_cast<s32>(word(rt, node + 0x8u)) < 0) node = 0u;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}

// Runs the step and reports its error; 0 on success.
void func_08B14EF4(Runtime &rt, AllegrexContext &ctx) {
    u32 status = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        status = call(rt, ctx, 0x08C7A838u, {ctx.gpr[5], ctx.gpr[6], ctx.gpr[6]});
    }
    if (static_cast<s32>(status) < 0) {
        gt::tail_call(ctx, 0x08B1830Cu, {status});
        return;
    }
    ctx.gpr[2] = 0u;
}

// Runs the call with 0x1ED and reports its error; 0 on success.
void func_08B14F2C(Runtime &rt, AllegrexContext &ctx) {
    u32 status = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        status = call(rt, ctx, 0x08C7A810u, {ctx.gpr[5], 0x1EDu});
    }
    if (static_cast<s32>(status) < 0) {
        gt::tail_call(ctx, 0x08B1830Cu, {status});
        return;
    }
    ctx.gpr[2] = 0u;
}

// Constructor with all options zero; answers the object.
void func_08B219F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B215B8u, {self, 0u, 0u, 0u, 0u});
    ctx.gpr[2] = self;
}

// Sets the status fields from the error code and the mode; answers 2.
void func_08B32394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 error = ctx.gpr[6];
    if (error != 0u) {
        if (error == 0x80410B03u) put(rt, self + 0x4u, 0u);
        put(rt, self + 0x8u, error);
        put(rt, self + 0x4u, 0u);
    }
    if (mode == 3u) put(rt, self + 0x4u, 2u);
    ctx.gpr[2] = 2u;
}

// Packs the top bits of four channels (negative as 0) into one colour word.
void func_08B57EDC(Runtime &, AllegrexContext &ctx) {
    auto channel = [](u32 value) { return static_cast<s32>(value) > 0 ? value >> 23 : 0u; };
    const u32 low = (channel(ctx.gpr[4]) & 0xFFFF00FFu) | ((channel(ctx.gpr[5]) & 0xFFu) << 8);
    const u32 high = (channel(ctx.gpr[6]) & 0xFFFF00FFu) | ((channel(ctx.gpr[7]) & 0xFFu) << 8);
    ctx.gpr[2] = (high << 16) | low;
    ctx.gpr[3] = 0u;
}

// Answers 6 for the same owner; otherwise the inner object's vtable slot 0x20.
void func_08B62804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[6];
    const u32 other = ctx.gpr[7];
    const u32 wanted = ctx.gpr[8];
    if (wanted == kind) {
        const u32 theirs = word(rt, other + 0x4u);
        ctx.gpr[2] = 6u;
        if (word(rt, self + 0x4u) == theirs) return;
    }
    const u32 inner = word(rt, self + 0x8u);
    const u32 table = word(rt, inner);
    const u32 method = word(rt, table + 0x20u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {inner, ctx.gpr[5], kind, other, wanted, self});
}

// Thunk (this - 0xC): sets the three vtable pointers.
void func_08BBD588(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    put(rt, self, 0x08CBF518u);
    put(rt, self + 0xCu, 0x08CBF560u);
    put(rt, self + 0x8u, 0x08CBF548u);
    ctx.gpr[2] = 0x08CBF548u;
    ctx.gpr[3] = 0x08CBF560u;
}

// Thunk (this - 0xC): sets the three vtable pointers, then the base destructor.
void func_08BBD5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4] - 0xCu;
    put(rt, self, 0x08CBF518u);
    put(rt, self + 0xCu, 0x08CBF560u);
    put(rt, self + 0x8u, 0x08CBF548u);
    ctx.gpr[2] = 0x08CBF548u;
    ctx.gpr[3] = 0x08CBF560u;
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Static init: links the static node into the global list for (1, 0xFFFF).
void func_08804FA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 head = word(rt, 0x08D74F44u);
    put(rt, 0x08D74F44u, 0x08CE1F18u);
    put(rt, 0x08CE1F18u, head);
    put(rt, 0x08CE1F18u + 0x4u, 0x08D6918Cu);
    ctx.gpr[2] = 0x08D6918Cu;
    ctx.gpr[3] = head;
}

// Advances the ring of 12-byte slots while fewer than 24 are used.
void func_0887C2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const s32 used = static_cast<std::int16_t>(rt.memory().load16(self + 0x364u));
    u32 result = 0u;
    if (used < 0x18) {
        const u32 slot = self + static_cast<u32>(used) * 12u;
        put(rt, slot + 0xCu, word(rt, value));
        result = rt.memory().load16(self + 0x364u) + 1u;
        rt.memory().store16(self + 0x364u, static_cast<std::uint16_t>(result));
    }
    ctx.gpr[2] = result;
}

// Looks the object up and forwards to its vtable slot 8.
void func_088CE734(Runtime &rt, AllegrexContext &ctx) {
    u32 found = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        found = call(rt, ctx, 0x088DCD90u, {word(rt, ctx.gpr[4] + 0x4u)});
    }
    if (found == 0u) return;
    const u32 table = word(rt, found);
    const u32 method = word(rt, table + 0x8u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {found});
}

// Calls a C++ member function pointer {this adjustment and virtual bit, target or slot} with one argument.
void func_08965DA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
// func_08965DA0 with other constants:
void func_08974310(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_0897434C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_0897E4F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08983468(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08988FBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_0898DA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08993278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089950FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08995EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08999708(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_0899AA2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_0899D5D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089A0738(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089A0774(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089A2BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089B3448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089B5994(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089B9370(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089BA54C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089BE884(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089C1778(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089CA724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089CCA5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089D6614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089D83B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089DA950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089DFA40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089E5084(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089EDBFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089F17B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089F6300(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089F78CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089F7908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089FC908(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089FE4F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_089FF214(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A0048C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A04C3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A04C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A06E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A0D090(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A0F080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}
void func_08A197F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    const u32 packed = word(rt, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(rt, pointer + 0x4u);
        const u32 slot = word(rt, object) + offset;
        method = word(rt, slot);
        ctx.gpr[2] = slot;
        ctx.gpr[3] = offset;
    } else {
        method = word(rt, pointer + 0x4u);
        ctx.gpr[2] = adjustment;
        ctx.gpr[3] = 0u;
    }
    gt::tail_call(ctx, method, {object, argument, argument, self});
}

// Replaces the string handle with the converted one.
void func_08A528C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 source = call(rt, ctx, 0x08A7BCC0u, {ctx.gpr[4], handle});
    const u32 holder = word(rt, source);
    const u32 current = word(rt, handle);
    const u32 text = word(rt, holder + 0x4u);
    put(rt, handle, call(rt, ctx, 0x08B29E00u, {current, text, word(rt, text - 0xCu)}));
}

// Constructs the base part, then the member at +0x14.
void func_08A61780(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        // 08A75F54 saves s0/s1 where the tail call's stream read can find them (an empty stream reads nothing).
        const u32 s0 = ctx.gpr[16], s1 = ctx.gpr[17];
        ctx.gpr[16] = other;
        ctx.gpr[17] = self;
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
    gt::tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}
// func_08A61780 with other constants:
void func_08A617C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        // 08A75F54 saves s0/s1 where the tail call's stream read can find them (an empty stream reads nothing).
        const u32 s0 = ctx.gpr[16], s1 = ctx.gpr[17];
        ctx.gpr[16] = other;
        ctx.gpr[17] = self;
        call(rt, ctx, 0x08A75F54u, {self + 0x8u, other});
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
    gt::tail_call(ctx, 0x08AA6404u, {other, self + 0x14u});
}

// Builds a temporary on the stack, assigns it to +0x18 and destroys it.
void func_08A7BCD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A69654u, {frame.at(0x0u)});
    call(rt, ctx, 0x08A6A23Cu, {self + 0x18u, frame.at(0x0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0x0u)});
}

// Destructor: restores the vtable, clears the singleton and runs the base destructor.
void func_08ABCF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD62B8u);
        put(rt, 0x08CFFAACu, 0u);
        call(rt, ctx, 0x08ABD254u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}
// func_08ABCF5C with other constants:
void func_08AD4460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD6E20u);
        put(rt, 0x08D404DCu, 0u);
        call(rt, ctx, 0x08ACFFC4u, {self});
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Picks the handler by the counter at +0x10 and the float at +0x1C.
void func_08AD57F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x10u);
    ctx.gpr[2] = count;
    u32 handler = 0x08AD572Cu;
    if (static_cast<s32>(count) >= 0) {
        handler = float_at(rt, self + 0x1Cu) == 0.0f ? 0x08AD5658u : 0x08AD56ACu;
    }
    gt::tail_call(ctx, handler, {self, 1u});
}

// When the flag is clear, stores the float as an unsigned halfword at +0x34.
void func_08AD6144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    if (ctx.gpr[5] != 0u) return;
    const float value = ctx.fpr[12];
    u32 number = 0u;
    if (2147483648.0f <= value) {
        number = trunc_w_s(value - 2147483648.0f) | 0x80000000u;
        ctx.gpr[2] = 0x80000000u;
    } else {
        number = trunc_w_s(value);
    }
    ctx.gpr[3] = number;
    rt.memory().store16(self + 0x34u, static_cast<std::uint16_t>(number));
}

// Drops a reference to the module; the last one unloads it.
void func_08AEB734(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08D42038u) - 1u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, 0x08D42038u, count);
    ctx.gpr[2] = count;
    if (count != 0u) return;
    ctx.gpr[2] = 0x08D40000u;  // the address's high half: the import returns nothing, so the original's v0 keeps it
    ctx.gpr[2] = call(rt, ctx, 0x08C7A8A8u, {word(rt, 0x08D4203Cu)});
}

// Copies a 13-byte record that need not be aligned.
void func_08B9B224(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 first = unaligned_word(rt, source);
    const u32 second = unaligned_word(rt, source + 0x4u);
    const u32 third = unaligned_word(rt, source + 0x8u);
    put_unaligned_word(rt, out, first);
    put_unaligned_word(rt, out + 0x4u, second);
    put_unaligned_word(rt, out + 0x8u, third);
    const std::uint8_t last = rt.memory().load8(source + 0xCu);
    rt.memory().store8(out + 0xCu, last);
    ctx.gpr[2] = last;
    ctx.gpr[3] = second;
}
// func_08B9B224 with other constants:
void func_08BBC5AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 first = unaligned_word(rt, source);
    const u32 second = unaligned_word(rt, source + 0x4u);
    const u32 third = unaligned_word(rt, source + 0x8u);
    put_unaligned_word(rt, out, first);
    put_unaligned_word(rt, out + 0x4u, second);
    put_unaligned_word(rt, out + 0x8u, third);
    const std::uint8_t last = rt.memory().load8(source + 0xCu);
    rt.memory().store8(out + 0xCu, last);
    ctx.gpr[2] = last;
    ctx.gpr[3] = second;
}

// Copies a 7-word record.
void func_08B9B40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 last = word(rt, source + 0x18u);
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = word(rt, source + i * 4u);
    put(rt, out + 0x18u, last);
    for (u32 i = 0u; i < 6u; ++i) put(rt, out + i * 4u, fields[i]);
    ctx.gpr[2] = last;
    ctx.gpr[3] = fields[0];
}
// func_08B9B40C with other constants:
void func_08B9B480(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 last = word(rt, source + 0x18u);
    u32 fields[6];
    for (u32 i = 0u; i < 6u; ++i) fields[i] = word(rt, source + i * 4u);
    put(rt, out + 0x18u, last);
    for (u32 i = 0u; i < 6u; ++i) put(rt, out + i * 4u, fields[i]);
    ctx.gpr[2] = last;
    ctx.gpr[3] = fields[0];
}

// Whether the other object's id (vtable slot 0x114) is the one kept at +0x1C.
void func_08C02440(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, other);
    ctx.gpr[3] = table;
    const u32 id = call_indirect(rt, ctx, word(rt, table + 0x114u), {other});
    const u32 kept = word(rt, self + 0x1Cu);
    ctx.gpr[2] = id == kept ? 1u : 0u;
    ctx.gpr[3] = kept;
}
// func_08C02440 with other constants:
void func_08C096B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, other);
    ctx.gpr[3] = table;
    const u32 id = call_indirect(rt, ctx, word(rt, table + 0x114u), {other});
    const u32 kept = word(rt, self + 0x1Cu);
    ctx.gpr[2] = id == kept ? 1u : 0u;
    ctx.gpr[3] = kept;
}

// Static init: links the static node into the global list for (1, 0xFFFF).
void func_08804FE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 1u;
    if (initialize != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    const u32 head = word(rt, 0x08D74F48u);
    put(rt, 0x08CE1F20u + 0x8u, 0x08929AD0u);
    put(rt, 0x08CE1F20u, head);
    put(rt, 0x08D74F48u, 0x08CE1F20u);
    put(rt, 0x08CE1F20u + 0x4u, 0x08CE1F20u);
    ctx.gpr[2] = 0x08929AD0u;
    ctx.gpr[3] = head;
}

// Releases the resource when there is one, then clears its fields.
void func_088916C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 resource = word(rt, self);
    ctx.gpr[2] = resource;
    if (resource != 0u) call(rt, ctx, 0x08891650u, {self});
    put(rt, self + 0x9Cu, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x94u, 0u);
    put(rt, self + 0x98u, 0u);
}

// Span of whole steps between the two positions, less one, times the step.
void func_08907A60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 origin = word(rt, self + 0x24u);
    const float step = float_at(rt, self + 0x14u);
    const float end = float_at(rt, self + 0x18u);
    const float begin = float_at(rt, origin + 0x4u);
    const u32 last = trunc_w_s(end / step);
    const u32 first = trunc_w_s(begin / step);
    const u32 count = last - first - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = last;
    ctx.fpr[0] = psp_mul(step, static_cast<float>(static_cast<s32>(count)));
}

// Whether the float at +0x14 is further than 2^-23 from zero.
void func_08A8782C(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = (value <= std::bit_cast<float>(0xB4000000u) || std::bit_cast<float>(0x34000000u) <= value) ? 1u : 0u;
}

// Starts the member at +0x164 and marks the object running.
void func_08ACE768(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = self + 0x164u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {member});
        rt.memory().store8(self + 0x304u, 1u);
        ctx.gpr[2] = 1u;
    }
    gt::tail_call(ctx, 0x08B3457Cu, {member});
}

// Forwards vtable slot 0x10 to the first of the two children; 1.0 without one.
void func_08AF40F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    u32 child = word(rt, self + 0x4u);
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = 1.0f;
        if (child == 0u) return;
    }
    const u32 table = word(rt, child);
    const u32 method = word(rt, table + 0x10u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {child});
}
// func_08AF40F0 with other constants:
void func_08AF4254(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    u32 child = word(rt, self + 0x4u);
    if (child == 0u) {
        child = word(rt, self + 0x8u);
        ctx.fpr[0] = 1.0f;
        if (child == 0u) return;
    }
    const u32 table = word(rt, child);
    const u32 method = word(rt, table + 0x24u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, method, {child});
}

// Under the lock at +0x48, keeps the current value as the previous one.
void func_08B0A9A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x48u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {lock});
        const u32 current = word(rt, self);
        put(rt, self + 0x4u, current);
        ctx.gpr[2] = current;
    }
    gt::tail_call(ctx, 0x08B3457Cu, {lock});
}

// The float of a 2x2 table picked by the parity of the two (incremented) indices.
void func_08B503AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = ctx.gpr[4];
    const s32 column = static_cast<s32>(ctx.gpr[5] + 1u);
    const s32 row = static_cast<s32>(ctx.gpr[6] + 1u);
    const s32 index = (row % 2) * 2 + column % 2;
    ctx.gpr[2] = static_cast<u32>(row) >> 31;
    ctx.gpr[3] = static_cast<u32>(column) >> 31;
    ctx.fpr[0] = float_at(rt, table + static_cast<u32>(index) * 4u);
}

} // namespace shape_batch_9
} // namespace gt::game

#define SHAPE9(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_9::name, gt::ReturnKind::kind)

SHAPE9(0x088CE870u, func_088CE870, Word);
SHAPE9(0x088E9804u, func_088E9804, Word);
SHAPE9(0x088ECD98u, func_088ECD98, Word);
SHAPE9(0x088FC5FCu, func_088FC5FC, Word);
SHAPE9(0x089175C0u, func_089175C0, Float);
SHAPE9(0x089F177Cu, func_089F177C, Word);
SHAPE9(0x089F663Cu, func_089F663C, Float);
SHAPE9(0x08A4D3E0u, func_08A4D3E0, Word);
SHAPE9(0x08AD1F14u, func_08AD1F14, Word);
SHAPE9(0x08AD5B4Cu, func_08AD5B4C, Word);
SHAPE9(0x08B11FF8u, func_08B11FF8, DoubleWord);
SHAPE9(0x08B2E930u, func_08B2E930, Word);
SHAPE9(0x08B59360u, func_08B59360, Word);
SHAPE9(0x08BAE088u, func_08BAE088, Word);
SHAPE9(0x08BBB14Cu, func_08BBB14C, Word);
SHAPE9(0x08BBB144u, func_08BBB144, Word);
SHAPE9(0x08BFFBCCu, func_08BFFBCC, Word);
SHAPE9(0x08BFFCB0u, func_08BFFCB0, Word);
SHAPE9(0x08C0ABB0u, func_08C0ABB0, Word);
SHAPE9(0x08C0ABE4u, func_08C0ABE4, Word);
SHAPE9(0x08C0AC18u, func_08C0AC18, Word);
SHAPE9(0x08C0AD1Cu, func_08C0AD1C, Word);
SHAPE9(0x08C0AD50u, func_08C0AD50, Word);
SHAPE9(0x08C0AD84u, func_08C0AD84, Word);
SHAPE9(0x08C0ADB8u, func_08C0ADB8, Word);
SHAPE9(0x08C0ADECu, func_08C0ADEC, Word);
SHAPE9(0x08C0AEF0u, func_08C0AEF0, Word);
SHAPE9(0x08C0AFC4u, func_08C0AFC4, Word);
SHAPE9(0x08C0AFF8u, func_08C0AFF8, Word);
SHAPE9(0x08C0B02Cu, func_08C0B02C, Word);
SHAPE9(0x08C0B100u, func_08C0B100, Word);
SHAPE9(0x08C0B134u, func_08C0B134, Word);
SHAPE9(0x08C0B168u, func_08C0B168, Word);
SHAPE9(0x08C0B19Cu, func_08C0B19C, Word);
SHAPE9(0x08C0B1D0u, func_08C0B1D0, Word);
SHAPE9(0x08C0B2A4u, func_08C0B2A4, Word);
SHAPE9(0x08C19588u, func_08C19588, Word);
SHAPE9(0x08C195BCu, func_08C195BC, Word);
SHAPE9(0x08C195F0u, func_08C195F0, Word);
SHAPE9(0x08C19624u, func_08C19624, Word);
SHAPE9(0x08C19658u, func_08C19658, Word);
SHAPE9(0x08C1968Cu, func_08C1968C, Word);
SHAPE9(0x08C196C0u, func_08C196C0, Word);
SHAPE9(0x08C197C4u, func_08C197C4, Word);
SHAPE9(0x08C197F8u, func_08C197F8, Word);
SHAPE9(0x08C198ECu, func_08C198EC, Word);
SHAPE9(0x08C19920u, func_08C19920, Word);
SHAPE9(0x08C19954u, func_08C19954, Word);
SHAPE9(0x08C19988u, func_08C19988, Word);
SHAPE9(0x08C199BCu, func_08C199BC, Word);
SHAPE9(0x08C199F0u, func_08C199F0, Word);
SHAPE9(0x08C19A24u, func_08C19A24, Word);
SHAPE9(0x08C19B40u, func_08C19B40, Word);
SHAPE9(0x08C19B74u, func_08C19B74, Word);
SHAPE9(0x08C1AED0u, func_08C1AED0, Word);
SHAPE9(0x08C1AF04u, func_08C1AF04, Word);
SHAPE9(0x08C1AF38u, func_08C1AF38, Word);
SHAPE9(0x08C1AF6Cu, func_08C1AF6C, Word);
SHAPE9(0x08C1AFA0u, func_08C1AFA0, Word);
SHAPE9(0x08C1AFD4u, func_08C1AFD4, Word);
SHAPE9(0x08C1B008u, func_08C1B008, Word);
SHAPE9(0x08C1B11Cu, func_08C1B11C, Word);
SHAPE9(0x08C1B150u, func_08C1B150, Word);
SHAPE9(0x08C1B184u, func_08C1B184, Word);
SHAPE9(0x08C1B1B8u, func_08C1B1B8, Word);
SHAPE9(0x08C1B1ECu, func_08C1B1EC, Word);
SHAPE9(0x08C1B220u, func_08C1B220, Word);
SHAPE9(0x08C1B254u, func_08C1B254, Word);
SHAPE9(0x08C1B288u, func_08C1B288, Word);
SHAPE9(0x08888280u, func_08888280, Word);
SHAPE9(0x08889994u, func_08889994, Word);
SHAPE9(0x088A12C8u, func_088A12C8, Word);
SHAPE9(0x088ECDCCu, func_088ECDCC, Word);
SHAPE9(0x088FC6C4u, func_088FC6C4, Word);
SHAPE9(0x08977320u, func_08977320, Word);
SHAPE9(0x08A878C0u, func_08A878C0, Word);
SHAPE9(0x08A878F8u, func_08A878F8, Word);
SHAPE9(0x08A87930u, func_08A87930, Word);
SHAPE9(0x08ABB5ACu, func_08ABB5AC, Word);
SHAPE9(0x08B34158u, func_08B34158, Word);
SHAPE9(0x08AC8964u, func_08AC8964, Word);
SHAPE9(0x08AD59ACu, func_08AD59AC, Word);
SHAPE9(0x08AD610Cu, func_08AD610C, Word);
SHAPE9(0x08AD62F8u, func_08AD62F8, Word);
SHAPE9(0x08AE8464u, func_08AE8464, Word);
SHAPE9(0x08AE849Cu, func_08AE849C, Word);
SHAPE9(0x08AE84D4u, func_08AE84D4, Word);
SHAPE9(0x08B14EF4u, func_08B14EF4, Word);
SHAPE9(0x08B14F2Cu, func_08B14F2C, Word);
SHAPE9(0x08B219F0u, func_08B219F0, Word);
SHAPE9(0x08B32394u, func_08B32394, Word);
SHAPE9(0x08B57EDCu, func_08B57EDC, Word);
SHAPE9(0x08B62804u, func_08B62804, Word);
SHAPE9(0x08BBD588u, func_08BBD588, Word);
SHAPE9(0x08BBD5C0u, func_08BBD5C0, Word);
SHAPE9(0x08804FA0u, func_08804FA0, Word);
SHAPE9(0x0887C2BCu, func_0887C2BC, Word);
SHAPE9(0x088CE734u, func_088CE734, Word);
SHAPE9(0x08965DA0u, func_08965DA0, Word);
SHAPE9(0x08974310u, func_08974310, Word);
SHAPE9(0x0897434Cu, func_0897434C, Word);
SHAPE9(0x0897E4F0u, func_0897E4F0, Word);
SHAPE9(0x08983468u, func_08983468, Word);
SHAPE9(0x08988FBCu, func_08988FBC, Word);
SHAPE9(0x0898DA18u, func_0898DA18, Word);
SHAPE9(0x08993278u, func_08993278, Word);
SHAPE9(0x089950FCu, func_089950FC, Word);
SHAPE9(0x08995EA0u, func_08995EA0, Word);
SHAPE9(0x08999708u, func_08999708, Word);
SHAPE9(0x0899AA2Cu, func_0899AA2C, Word);
SHAPE9(0x0899D5D4u, func_0899D5D4, Word);
SHAPE9(0x089A0738u, func_089A0738, Word);
SHAPE9(0x089A0774u, func_089A0774, Word);
SHAPE9(0x089A2BACu, func_089A2BAC, Word);
SHAPE9(0x089B3448u, func_089B3448, Word);
SHAPE9(0x089B5994u, func_089B5994, Word);
SHAPE9(0x089B9370u, func_089B9370, Word);
SHAPE9(0x089BA54Cu, func_089BA54C, Word);
SHAPE9(0x089BE884u, func_089BE884, Word);
SHAPE9(0x089C1778u, func_089C1778, Word);
SHAPE9(0x089CA724u, func_089CA724, Word);
SHAPE9(0x089CCA5Cu, func_089CCA5C, Word);
SHAPE9(0x089D6614u, func_089D6614, Word);
SHAPE9(0x089D83B8u, func_089D83B8, Word);
SHAPE9(0x089DA950u, func_089DA950, Word);
SHAPE9(0x089DFA40u, func_089DFA40, Word);
SHAPE9(0x089E5084u, func_089E5084, Word);
SHAPE9(0x089EDBFCu, func_089EDBFC, Word);
SHAPE9(0x089F17B0u, func_089F17B0, Word);
SHAPE9(0x089F6300u, func_089F6300, Word);
SHAPE9(0x089F78CCu, func_089F78CC, Word);
SHAPE9(0x089F7908u, func_089F7908, Word);
SHAPE9(0x089FC908u, func_089FC908, Word);
SHAPE9(0x089FE4F8u, func_089FE4F8, Word);
SHAPE9(0x089FF214u, func_089FF214, Word);
SHAPE9(0x08A0048Cu, func_08A0048C, Word);
SHAPE9(0x08A04C3Cu, func_08A04C3C, Word);
SHAPE9(0x08A04C78u, func_08A04C78, Word);
SHAPE9(0x08A06E58u, func_08A06E58, Word);
SHAPE9(0x08A0D090u, func_08A0D090, Word);
SHAPE9(0x08A0F080u, func_08A0F080, Word);
SHAPE9(0x08A197F8u, func_08A197F8, Word);
SHAPE9(0x08A528C4u, func_08A528C4, Word);
SHAPE9(0x08A61780u, func_08A61780, Word);
SHAPE9(0x08A617C4u, func_08A617C4, Word);
SHAPE9(0x08A7BCD0u, func_08A7BCD0, Word);
SHAPE9(0x08ABCF5Cu, func_08ABCF5C, Word);
SHAPE9(0x08AD4460u, func_08AD4460, Word);
SHAPE9(0x08AD57F8u, func_08AD57F8, Word);
SHAPE9(0x08AD6144u, func_08AD6144, Void);
SHAPE9(0x08AEB734u, func_08AEB734, Word);
SHAPE9(0x08B9B224u, func_08B9B224, Word);
SHAPE9(0x08BBC5ACu, func_08BBC5AC, Word);
SHAPE9(0x08B9B40Cu, func_08B9B40C, Word);
SHAPE9(0x08B9B480u, func_08B9B480, Word);
SHAPE9(0x08C02440u, func_08C02440, Word);
SHAPE9(0x08C096B0u, func_08C096B0, Word);
SHAPE9(0x08804FE8u, func_08804FE8, Word);
SHAPE9(0x088916C8u, func_088916C8, Word);
SHAPE9(0x08907A60u, func_08907A60, Float);
SHAPE9(0x08A8782Cu, func_08A8782C, Word);
SHAPE9(0x08ACE768u, func_08ACE768, Word);
SHAPE9(0x08AF40F0u, func_08AF40F0, Float);
SHAPE9(0x08AF4254u, func_08AF4254, Float);
SHAPE9(0x08B0A9A0u, func_08B0A9A0, Word);
SHAPE9(0x08B503ACu, func_08B503AC, Float);
