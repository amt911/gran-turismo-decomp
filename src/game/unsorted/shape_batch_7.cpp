// shape_batch_7: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_7 {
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
// The FPU's multiply with fs first: of two NaNs the first operand's stays, whichever way the compiler orders `a * b`.
[[maybe_unused]] float mul_keeping_nan(float a, float b) {
    return std::isnan(a) ? std::bit_cast<float>(std::bit_cast<u32>(a) | 0x00400000u) : psp_mul(a, b);
}
} // namespace

// Float forwarder through the object at +8; 0.0 without one.
void func_088A98FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.fpr[0] = 0.0f;
    if (object != 0u) {
        const u32 index = word(rt, self + 0x4u);
        ctx.fpr[12] = float_at(rt, object + 0x34u);
        gt::tail_call(ctx, 0x08955D4Cu, {word(rt, object + 0xCu), index});
    }
}
// func_088A98FC with other constants:
void func_088A9920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.fpr[0] = 0.0f;
    if (object != 0u) {
        const u32 index = word(rt, self + 0x4u);
        ctx.fpr[12] = float_at(rt, object + 0x34u);
        gt::tail_call(ctx, 0x08955DD0u, {word(rt, object + 0xCu), index});
    }
}
void func_088A99E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.fpr[0] = 0.0f;
    if (object != 0u) {
        const u32 index = word(rt, self + 0x4u);
        ctx.fpr[12] = float_at(rt, object + 0x34u);
        gt::tail_call(ctx, 0x08955140u, {word(rt, object + 0xCu), index});
    }
}

// Forwards to the object at +8 with the id at +4; -1 without one.
void func_088E70C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    if (object != 0u) gt::tail_call(ctx, 0x088DB6E4u, {object, word(rt, self + 0x4u)});
}
// func_088E70C0 with other constants:
void func_088E7154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    if (object != 0u) gt::tail_call(ctx, 0x088DA1C8u, {object, word(rt, self + 0x4u)});
}
void func_088E7544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    if (object != 0u) gt::tail_call(ctx, 0x088DC858u, {object, word(rt, self + 0x4u)});
}

// Forwards to the object at +8 with the id at +4; 0 without one.
void func_088E7260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    if (object != 0u) gt::tail_call(ctx, 0x088DF160u, {object, word(rt, self + 0x4u)});
}

// Stores two fields and caches the word at +8 of the object a2 points to.
void func_088EF9F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[6];
    u32 value = 0u;
    put(rt, self + 0xC4u, ctx.gpr[7]);
    put(rt, self + 0x10u, ctx.gpr[5]);
    if (holder != 0u) {
        const u32 object = word(rt, holder);
        if (object != 0u) value = word(rt, object + 0x8u);
    }
    put(rt, self + 0x20u, value);
    ctx.gpr[2] = value;
}

// Static initialiser: constructs the global when asked to.
void func_08944A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08946698u, {0x08CF2BECu});
}
// func_08944A7C with other constants:
void func_0895F128(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x0895F0C8u, {0x08CF35F0u});
}
void func_08964124(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08963D84u, {0x08CF3668u});
}
void func_08ACFF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08ACFF00u, {0x08D00440u});
}
void func_08B1E00C(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08B1DD50u, {0x08D68AC4u});
}
void func_08B49504(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08B494D8u, {0x08D6950Cu});
}
void func_08B495F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08B495C8u, {0x08D69524u});
}
void func_08B53814(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u && priority == 0xFFFFu) gt::tail_call(ctx, 0x08B54F34u, {0x08D695C8u});
}

// Sets the vtable and releases the member at +4 if there is one.
void func_0894CEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    ctx.gpr[3] = 0x08CC6818u;
    ctx.gpr[5] = member;
    put(rt, self, 0x08CC6818u);
    if (member != 0u) gt::tail_call(ctx, 0x0894CE2Cu, {self, member});
}
// func_0894CEF8 with other constants:
void func_0894CF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    ctx.gpr[3] = 0x08CC6818u;
    ctx.gpr[5] = member;
    put(rt, self, 0x08CC6818u);
    if (member != 0u) gt::tail_call(ctx, 0x0894CE2Cu, {self, member});
}

// A value of the object at +8, offset and scaled by two globals.
void func_08954E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    ctx.gpr[2] = 0x08CF334Cu;
    ctx.gpr[3] = object;
    const float value = float_at(rt, object + 0x77Cu);
    const float origin = float_at(rt, 0x08CF334Cu + 0xB8u);
    const float scale = float_at(rt, 0x08CF334Cu + 0xB4u);
    ctx.fpr[0] = psp_mul(value - origin, scale);
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
void func_089C1AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = rt.memory().load8(self + 0xC8u);
    float factor = 1.0f;
    u32 vector = self + 0x80u;
    ctx.gpr[2] = flag;
    if (flag == 0u) {
        factor = float_at(rt, self + 0xA0u);
        vector = self + 0x90u;
    }
    ctx.fpr[12] = factor;
    gt::tail_call(ctx, 0x089C1A1Cu, {self, vector});
}

// Picks one of two vectors (and its factor) by the flag at +0xC8 and applies it.
void func_089C1A88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = rt.memory().load8(self + 0xC8u);
    float factor = 1.0f;
    u32 vector = self + 0x80u;
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        factor = float_at(rt, self + 0xA0u);
        vector = self + 0x90u;
    }
    ctx.fpr[12] = factor;
    gt::tail_call(ctx, 0x089C1A1Cu, {self, vector});
}

// Easing curve: ((t-1)^3 + 1) * f14 + f13.
void func_089D6A28(Runtime &rt, AllegrexContext &ctx) {
    const float shifted = ctx.fpr[12] - 1.0f;
    const float square = psp_mul(shifted, shifted);
    const float curve = psp_mul(shifted, square) + 1.0f;
    ctx.fpr[0] = psp_mul(curve, ctx.fpr[14]) + ctx.fpr[13];
}

// Easing curve: circular in.
void func_089D7824(Runtime &rt, AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    const float root = std::sqrt(1.0f - psp_mul(t, t));
    ctx.fpr[0] = ctx.fpr[13] - psp_mul(ctx.fpr[14], root - 1.0f);
}

// Easing curve: circular out.
void func_089D7848(Runtime &rt, AllegrexContext &ctx) {
    const float shifted = ctx.fpr[12] - 1.0f;
    const float root = std::sqrt(1.0f - psp_mul(shifted, shifted));
    ctx.fpr[0] = psp_mul(root, ctx.fpr[14]) + ctx.fpr[13];
}

// Forwards to the 64-byte element a1 of the array at +0xA8; negative indexes do nothing.
void func_089F9170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = self;
    ctx.gpr[3] = index << 6u;
    ctx.gpr[4] = self + 0xA8u;
    if (static_cast<s32>(index) >= 0) {
        gt::tail_call(ctx, 0x08C0CA90u, {self + 0xA8u, word(rt, self + 0xA8u) + (index << 6u)});
    }
}

// Calls the callback at +0x14, if set, with the remaining arguments.
void func_08A97260(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, ctx.gpr[4] + 0x14u);
    const u32 argument0 = ctx.gpr[5];
    const u32 argument1 = ctx.gpr[6];
    const u32 argument2 = ctx.gpr[7];
    ctx.gpr[4] = argument0;
    ctx.gpr[5] = argument1;
    ctx.gpr[6] = argument2;
    ctx.gpr[25] = callback;
    if (callback != 0u) gt::tail_call(ctx, callback, {argument0, argument1, argument2});
}

// Calls the callback at +0x14, if set, with the remaining arguments.
void func_08A9718C(Runtime &rt, AllegrexContext &ctx) {
    const u32 callback = word(rt, ctx.gpr[4] + 0x14u);
    const u32 argument0 = ctx.gpr[5];
    const u32 argument1 = ctx.gpr[6];
    const u32 argument2 = ctx.gpr[7];
    const u32 argument3 = ctx.gpr[8];
    ctx.gpr[4] = argument0;
    ctx.gpr[5] = argument1;
    ctx.gpr[6] = argument2;
    ctx.gpr[7] = argument3;
    ctx.gpr[25] = callback;
    if (callback != 0u) gt::tail_call(ctx, callback, {argument0, argument1, argument2, argument3});
}

// 16.16 fixed-point distance from a1 (integer) to the field at +0x24.
void func_08AC243C(Runtime &rt, AllegrexContext &ctx) {
    const u32 difference = word(rt, ctx.gpr[4] + 0x24u) - (ctx.gpr[5] << 16u);
    ctx.gpr[2] = difference;
    ctx.fpr[0] = psp_mul(static_cast<float>(static_cast<s32>(difference)), std::bit_cast<float>(0x37800000u));
}

// Dispatches on the flag byte of a1's object: direct handler or the virtual at +0x70.
void func_08AC960C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    const u32 flag = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0x35u))));
    ctx.gpr[3] = object;
    if (flag == 0u) {
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x70u);
        ctx.gpr[2] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {});
    } else {
        ctx.gpr[2] = flag;
        gt::tail_call(ctx, 0x08AD57F8u, {object});
    }
}

// Sets or clears bit 5 of the flag byte at +8.
void func_08AF7374(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = ctx.gpr[5] & 0xFFu;
    u32 flags = rt.memory().load8(self + 0x8u);
    if (enable != 0u) {
        flags |= 0x20u;
    } else {
        flags &= ~0x20u;
    }
    rt.memory().store8(self + 0x8u, static_cast<std::uint8_t>(flags));
    ctx.gpr[2] = flags;
}

// Constructor of an empty container.
void func_08B1DD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08C93340u;
    put(rt, self + 0x4u, 0x08C93340u);
    put(rt, self + 0x14u, 0u);
    put(rt, self, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
}
// func_08B1DD50 with other constants:
void func_08B1DD2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08C93340u;
    put(rt, self + 0x4u, 0x08C93340u);
    put(rt, self + 0x14u, 0u);
    put(rt, self, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
}

// Type 0x48 has its own handler; the rest take the general one.
void func_08B32A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 type = ctx.gpr[4];
    ctx.gpr[2] = 0x48u;
    if (type == 0x48u) {
        gt::tail_call(ctx, 0x08B7C830u, {ctx.gpr[5], 0x08CB54B8u});
    } else {
        gt::tail_call(ctx, 0x08B219A0u, {});
    }
}

// Calls func_08B41954 with its two arguments swapped.
void func_08B41AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const gt::GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = first;
    call(rt, ctx, 0x08B41954u, {second, first});
}
// func_08B41AD0 with other constants:
void func_08B447B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const gt::GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = first;
    call(rt, ctx, 0x08B44698u, {second, first});
}

// Forwards the handle of a1 to one of two routines by the flag at +0x32.
void func_08B467DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 flag = rt.memory().load8(object + 0x32u);
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        gt::tail_call(ctx, 0x08C7AE20u, {word(rt, object), 0u});
    } else {
        gt::tail_call(ctx, 0x08C7AE00u, {word(rt, object), 0u});
    }
}

// Runs func_08B7807C when both bits 0 and 3 of the halfword at +0xC are set.
void func_08B7B0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = rt.memory().load16(self + 0xCu) & 0x9u;
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = bits;
    ctx.gpr[5] = 0x9u;
    if (bits == 0x9u) gt::tail_call(ctx, 0x08B7807Cu, {self, 0x9u});
}

// The object at +0x20 when it has something at +4, else null.
void func_08B88858(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x20u);
    u32 result = 0u;
    if (object != 0u && word(rt, object + 0x4u) != 0u) result = object;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Calls the function pointer at +4 with the other two arguments.
void func_08B8A600(Runtime &rt, AllegrexContext &ctx) {
    const u32 function = word(rt, ctx.gpr[4] + 0x4u);
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const gt::GuestFrame frame(ctx, 0x10u);
    call_indirect(rt, ctx, function, {first, second});
}

// Copies four words from a2 to a1.
void func_08B9B320(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 fourth = word(rt, source + 0xCu);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4u);
    const u32 third = word(rt, source + 0x8u);
    put(rt, destination + 0xCu, fourth);
    put(rt, destination, first);
    put(rt, destination + 0x4u, second);
    put(rt, destination + 0x8u, third);
    ctx.gpr[2] = fourth;
    ctx.gpr[3] = first;
}
// func_08B9B320 with other constants:
void func_08BB9488(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 fourth = word(rt, source + 0xCu);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4u);
    const u32 third = word(rt, source + 0x8u);
    put(rt, destination + 0xCu, fourth);
    put(rt, destination, first);
    put(rt, destination + 0x4u, second);
    put(rt, destination + 0x8u, third);
    ctx.gpr[2] = fourth;
    ctx.gpr[3] = first;
}
void func_08BBC638(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 fourth = word(rt, source + 0xCu);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4u);
    const u32 third = word(rt, source + 0x8u);
    put(rt, destination + 0xCu, fourth);
    put(rt, destination, first);
    put(rt, destination + 0x4u, second);
    put(rt, destination + 0x8u, third);
    ctx.gpr[2] = fourth;
    ctx.gpr[3] = first;
}

// Thunk for the base at -4: sets its two vtables.
void func_08BA57B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = self;
    ctx.gpr[2] = 0x08CBF428u;
    ctx.gpr[3] = 0x08CC16A0u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC16A0u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BA57AC(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BA57B4u, {ctx.gpr[4] - 0x4u});
}
// func_08BA57AC with other constants:
void func_08BA58F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[4] = self;
    ctx.gpr[2] = 0x08CBF428u;
    ctx.gpr[3] = 0x08CC16A0u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC16A0u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BA58EC(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BA58F4u, {ctx.gpr[4] - 0x4u});
}

// Thunk for the base at -4: sets its two vtables and goes on with func_08B64654.
void func_08BA57D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC16A0u);
    gt::tail_call(ctx, 0x08B64654u, {self, 0x08CC16A0u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BA57D0(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BA57D8u, {ctx.gpr[4] - 0x4u});
}
// func_08BA57D0 with other constants:
void func_08BA5918(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CBF428u;
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0x4u, 0x08CC16A0u);
    gt::tail_call(ctx, 0x08B64654u, {self, 0x08CC16A0u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BA5910(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BA5918u, {ctx.gpr[4] - 0x4u});
}
void func_08BBB630(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[3] = 0x08CC1730u;
    put(rt, self, 0x08CC1730u);
    put(rt, self + 0x4u, 0x08CC4020u);
    gt::tail_call(ctx, 0x08AF20E8u, {self, 0x08CC4020u});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBB628(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBB630u, {ctx.gpr[4] - 0x4u});
}

// Halfword entry a1 of the table, 0xFFFF when out of range.
void func_08BB8EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 count = word(rt, self + 0x404u);
    u32 result = 0xFFFFu;
    if (index < count) result = rt.memory().load16((index << 2u) + self + 0x6u);
    ctx.gpr[2] = result;
    ctx.gpr[3] = index < count ? 1u : 0u;
}

// Constructor: sets the vtables, then func_08925F98.
void func_08BDCCCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CC5CA0u;
    put(rt, self + 0x2Cu, 0x08CC6130u);
    put(rt, self, 0x08CC5CA0u);
    put(rt, self + 0x84u, 0x08CC6130u);
    put(rt, self + 0x58u, 0x08CC6130u);
    gt::tail_call(ctx, 0x08925F98u, {self, 0x08CC6130u});
}

// Element count of the vector at +0xA8 (40-byte elements).
void func_08BE63AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    ctx.gpr[2] = units * 0xCCCCCCCDu;
    ctx.gpr[3] = units;
}

// Element count of the vector at +0xA8 (48-byte elements).
void func_08BE63D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    ctx.gpr[2] = units * 0xAAAAAAABu;
    ctx.gpr[3] = units;
}

// Element count of the vector at +0xA8 (96-byte elements).
void func_08BE63F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 begin = word(rt, self + 0xA8u);
    const u32 end = word(rt, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 5);
    ctx.gpr[2] = units * 0xAAAAAAABu;
    ctx.gpr[3] = units;
}

// Passes the float argument by address to func_08966E24.
void func_08BE8E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    const gt::GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0x0u), value);
    call(rt, ctx, 0x08966E24u, {self, frame.at(0x0u), 0u});
}

// Weighted sum of one field of the two objects at +8 and +0xC.
void func_0889FD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x44u);
    const float rightValue = float_at(rt, right + 0x44u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
// func_0889FD68 with other constants:
void func_088A8574(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x48u);
    const float rightValue = float_at(rt, right + 0x48u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A859C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x4Cu);
    const float rightValue = float_at(rt, right + 0x4Cu);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A85C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x50u);
    const float rightValue = float_at(rt, right + 0x50u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A85EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0xB0u);
    const float rightValue = float_at(rt, right + 0xB0u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A8614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0xB4u);
    const float rightValue = float_at(rt, right + 0xB4u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088CE598(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0xCu);
    const float rightValue = float_at(rt, right + 0xCu);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088CE5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x4u);
    const float rightValue = float_at(rt, right + 0x4u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088CE5E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x8u);
    const float rightValue = float_at(rt, right + 0x8u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088CE610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x4u);
    const u32 right = word(rt, self + 0x8u);
    const float rightWeight = float_at(rt, self + 0x10u);
    const float leftValue = float_at(rt, left + 0x10u);
    const float rightValue = float_at(rt, right + 0x10u);
    const float leftWeight = float_at(rt, self + 0xCu);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightValue, rightWeight);
    const float leftTerm = psp_mul(leftValue, leftWeight);
    ctx.fpr[0] = leftTerm + rightTerm;
}

// Weighted sum of one field of the two objects at +8 and +0xC.
void func_0889FE30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x58u);
    const float rightValue = float_at(rt, right + 0x58u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
// func_0889FE30 with other constants:
void func_0889FE58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x5Cu);
    const float rightValue = float_at(rt, right + 0x5Cu);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_0889FE80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x60u);
    const float rightValue = float_at(rt, right + 0x60u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_0889FEA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x64u);
    const float rightValue = float_at(rt, right + 0x64u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_0889FED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x68u);
    const float rightValue = float_at(rt, right + 0x68u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_0889FEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x6Cu);
    const float rightValue = float_at(rt, right + 0x6Cu);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = mul_keeping_nan(rightWeight, rightValue);
    const float leftTerm = mul_keeping_nan(leftWeight, leftValue);
    ctx.fpr[0] = std::isnan(leftTerm) ? leftTerm : leftTerm + rightTerm;
}
void func_0889FF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x70u);
    const float rightValue = float_at(rt, right + 0x70u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_0889FF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x74u);
    const float rightValue = float_at(rt, right + 0x74u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A0088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x78u);
    const float rightValue = float_at(rt, right + 0x78u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A02F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x7Cu);
    const float rightValue = float_at(rt, right + 0x7Cu);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A031C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x80u);
    const float rightValue = float_at(rt, right + 0x80u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A0344(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x84u);
    const float rightValue = float_at(rt, right + 0x84u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}
void func_088A036C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 left = word(rt, self + 0x8u);
    const u32 right = word(rt, self + 0xCu);
    const float rightWeight = float_at(rt, self + 0x14u);
    const float leftValue = float_at(rt, left + 0x88u);
    const float rightValue = float_at(rt, right + 0x88u);
    const float leftWeight = float_at(rt, self + 0x10u);
    ctx.gpr[2] = left;
    ctx.gpr[3] = right;
    const float rightTerm = psp_mul(rightWeight, rightValue);
    const float leftTerm = psp_mul(leftWeight, leftValue);
    ctx.fpr[0] = leftTerm + rightTerm;
}

// Copies four words at +0x9C of the object at +8 to a1.
void func_088A8644(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 fourth = word(rt, object + 0xA8u);
    const u32 first = word(rt, object + 0x9Cu);
    const u32 second = word(rt, object + 0xA0u);
    const u32 third = word(rt, object + 0xA4u);
    put(rt, destination + 0xCu, fourth);
    put(rt, destination, first);
    put(rt, destination + 0x4u, second);
    put(rt, destination + 0x8u, third);
    ctx.gpr[2] = object;
    ctx.gpr[3] = fourth;
}

// Float forwarder for entry a1 through the object at +0xC; 0.0 without one.
void func_088A908C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry = ctx.gpr[5] + self;
    const u32 object = word(rt, self + 0xCu);
    ctx.gpr[2] = object;
    ctx.gpr[3] = self;
    if (object != 0u) {
        const u32 id = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(entry + 0x14u))));
        ctx.fpr[12] = float_at(rt, self + 0x34u);
        gt::tail_call(ctx, 0x08955A3Cu, {object, id});
    } else {
        ctx.fpr[0] = 0.0f;
    }
}

// Float forwarder through the object at +8; 1.0 without one.
void func_088A9688(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.gpr[3] = self;
    ctx.fpr[0] = 1.0f;
    if (object != 0u) gt::tail_call(ctx, 0x08956E84u, {word(rt, object + 0xCu), word(rt, self + 0x4u)});
}
// func_088A9688 with other constants:
void func_088A96B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.gpr[3] = self;
    ctx.fpr[0] = 1.0f;
    if (object != 0u) gt::tail_call(ctx, 0x08956E6Cu, {word(rt, object + 0xCu), word(rt, self + 0x4u)});
}

// Whether the object at +4 exists and has bit 0 of its first word set.
void func_088CDF68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(rt, object) & 0x1u) != 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// func_088CDF68 with other constants:
void func_088CE1A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(rt, object + 0xA0u) & 0x1u) != 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
void func_088FA314(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(rt, object) & 0x1u) != 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Next value of a global 64-bit id whose high word is zero.
void func_088CE978(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame frame(ctx, 0x10u);
    const u32 id = word(rt, 0x08CE9BC8u);
    put(rt, frame.at(0x4u), 0u);
    ctx.gpr[2] = id;
    ctx.gpr[3] = word(rt, frame.at(0x4u));
    put(rt, 0x08CE9BC8u, id + 1u);
}

// Static initialiser: sets a global float to 400.
void func_088F9548(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u) {
        ctx.gpr[2] = 0x08CF0000u;
        if (priority == 0xFFFFu) put_float(rt, 0x08CE9ECCu, 400.0f);
    }
}

// Static initialiser: seeds a global with 0x12345678.
void func_08926454(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u) {
        ctx.gpr[2] = 0x12340000u;
        if (priority == 0xFFFFu) {
            ctx.gpr[2] = 0x12345678u;
            ctx.gpr[3] = 0x08CF0000u;
            put(rt, 0x08CF28A8u, 0x12345678u);
        }
    }
}
// func_08926454 with other constants:
void func_08B1ED2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    ctx.gpr[2] = 0xFFFFu;
    if (initialise == 1u) {
        ctx.gpr[2] = 0x12340000u;
        if (priority == 0xFFFFu) {
            ctx.gpr[2] = 0x12345678u;
            ctx.gpr[3] = 0x08D70000u;
            put(rt, 0x08D68B2Cu, 0x12345678u);
        }
    }
}

// Copies four floats into the vector at +0x1E4.
void func_0892675C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4] + 0x1E4u;
    const u32 source = ctx.gpr[5];
    put(rt, destination, word(rt, source));
    put(rt, destination + 0x4u, word(rt, source + 0x4u));
    put(rt, destination + 0x8u, word(rt, source + 0x8u));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    ctx.gpr[2] = destination;
}
// func_0892675C with other constants:
void func_0891A98C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4] + 0x60u;
    const u32 source = ctx.gpr[5];
    put(rt, destination, word(rt, source));
    put(rt, destination + 0x4u, word(rt, source + 0x4u));
    put(rt, destination + 0x8u, word(rt, source + 0x8u));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    ctx.gpr[2] = destination;
}
void func_0891AA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4] + 0x1E4u;
    const u32 source = ctx.gpr[5];
    put(rt, destination, word(rt, source));
    put(rt, destination + 0x4u, word(rt, source + 0x4u));
    put(rt, destination + 0x8u, word(rt, source + 0x8u));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    ctx.gpr[2] = destination;
}

// Whether both counts of the block at +0x188 are positive.
void func_089C5120(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4] + 0x188u;
    u32 result = 0u;
    if (static_cast<s32>(word(rt, block + 0x4u)) > 0 && static_cast<s32>(word(rt, block + 0x8u)) > 0) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Easing curve: back, with overshoot f15.
void func_089D66D8(Runtime &rt, AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    const float overshoot = ctx.fpr[15];
    const float factor = overshoot + 1.0f;
    const float square = psp_mul(t, t);
    const float term = psp_mul(t, factor) - overshoot;
    ctx.fpr[0] = psp_mul(psp_mul(square, term), ctx.fpr[14]) + ctx.fpr[13];
}

// Easing curve: quartic out.
void func_089D6F88(Runtime &rt, AllegrexContext &ctx) {
    const float shifted = ctx.fpr[12] - 1.0f;
    const float square = psp_mul(shifted, shifted);
    const float cube = psp_mul(shifted, square);
    const float curve = psp_mul(shifted, cube) - 1.0f;
    ctx.fpr[0] = ctx.fpr[13] - psp_mul(ctx.fpr[14], curve);
}

// Virtual call (+0x40) on the object held through a1's node.
void func_08ABA964(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, ctx.gpr[5] + 0x8u);
    ctx.gpr[2] = node;
    ctx.gpr[5] = node;
    if (node != 0u) {
        const u32 object = word(rt, node);
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x40u);
        ctx.gpr[2] = object;
        ctx.gpr[3] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {object, node});
    }
}
// func_08ABA964 with other constants:
void func_08ABA9D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = word(rt, ctx.gpr[5] + 0x8u);
    ctx.gpr[2] = node;
    ctx.gpr[5] = node;
    if (node != 0u) {
        const u32 object = word(rt, node);
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x3Cu);
        ctx.gpr[2] = object;
        ctx.gpr[3] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {object, node});
    }
}

// Whether field +8 of the 44-byte entry a1 of the array at +0x38 is zero.
void func_08AC1A8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = (((index << 4u) - (index << 2u) - index) << 2u) + word(rt, ctx.gpr[4] + 0x38u);
    ctx.gpr[2] = word(rt, entry + 0x8u) == 0u ? 1u : 0u;
    ctx.gpr[3] = entry;
}

// Whether func_08B7B8C4 finds a1 equal to the constant string.
void func_08AC4690(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = ctx.gpr[5];
    const gt::GuestFrame frame(ctx, 0x10u);
    const u32 difference = call(rt, ctx, 0x08B7B8C4u, {text, 0x08CB4708u});
    ctx.gpr[2] = difference == 0u ? 1u : 0u;
}

// Describes a buffer of 0x20000 bytes with its two ends.
void func_08ACFF00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08D00480u);
    put(rt, self + 0x4u, 0x08D20480u);
    put(rt, self + 0x8u, 0x20000u);
    put(rt, self + 0xCu, 0u);
    ctx.gpr[2] = 0x20000u;
    ctx.gpr[3] = 0x08D20480u;
}
// func_08ACFF00 with other constants:
void func_08ACFF28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08D00480u);
    put(rt, self + 0x4u, 0x08D20480u);
    put(rt, self + 0x8u, 0x20000u);
    put(rt, self + 0xCu, 0u);
    ctx.gpr[2] = 0x20000u;
    ctx.gpr[3] = 0x08D20480u;
}

// Calls func_08C7AA20 on a global handle.
void func_08AEB770(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7AA20u, {word(rt, 0x08D41ADCu), 1u, 0u});
}

// Virtual call (+0x30) on the object at +8, or keeps a1 at +4.
void func_08AF4060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 object = word(rt, self + 0x8u);
    ctx.gpr[2] = object;
    ctx.gpr[3] = self;
    ctx.gpr[4] = object;
    if (object != 0u) {
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x30u);
        ctx.gpr[2] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {object, value});
    } else {
        put(rt, self + 0x4u, value);
    }
}

// Takes the current pair of the table and hands it to func_08B28C74.
void func_08B1734C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry = (word(rt, self + 0x1874u) << 3u) + self;
    const u32 first = word(rt, entry + 0x1868u);
    const u32 second = word(rt, entry + 0x1864u);
    ctx.gpr[2] = entry;
    ctx.gpr[3] = self;
    put(rt, self + 0x19E8u, first);
    put(rt, self + 0x19E4u, second);
    gt::tail_call(ctx, 0x08B28C74u, {self + 0x192Cu, first, second});
}

// Unsigned three-way comparison of the keys at +8.
void func_08B76080(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[5] + 0x8u);
    const u32 right = word(rt, ctx.gpr[6] + 0x8u);
    u32 result = 0u;
    if (right < left) {
        result = 1u;
    } else if (left < right) {
        result = 0xFFFFFFFFu;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Without a cached value at +0x48, asks the virtual at +0x20.
void func_08B973E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cached = word(rt, self + 0x48u);
    ctx.gpr[2] = cached;
    if (cached == 0u) {
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x20u);
        ctx.gpr[2] = method;
        ctx.gpr[3] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {});
    }
}
// func_08B973E0 with other constants:
void func_08BA5EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cached = word(rt, self + 0x94u);
    ctx.gpr[2] = cached;
    if (cached == 0u) {
        const u32 table = word(rt, self);
        const u32 method = word(rt, table + 0x20u);
        ctx.gpr[2] = method;
        ctx.gpr[3] = table;
        ctx.gpr[25] = method;
        gt::tail_call(ctx, method, {});
    }
}

// Writes a1 into the object of the other slot (by the byte at +0x25).
void func_08B97510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 object = word(rt, ((1u - current) << 3u) + self + 0x14u);
    if (object != 0u) put(rt, object + 0x4u, ctx.gpr[5]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = current;
}
// func_08B97510 with other constants:
void func_08B97564(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 object = word(rt, ((1u - current) << 3u) + self + 0x14u);
    if (object != 0u) put(rt, object + 0x4u, ctx.gpr[5]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = current;
}
void func_08B994F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 object = word(rt, ((1u - current) << 3u) + self + 0x14u);
    if (object != 0u) put(rt, object + 0x4u, ctx.gpr[5]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = current;
}
void func_08BA3BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 object = word(rt, ((1u - current) << 3u) + self + 0x14u);
    if (object != 0u) put(rt, object + 0x4u, ctx.gpr[5]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = current;
}
void func_08BA6108(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 object = word(rt, ((1u - current) << 3u) + self + 0x14u);
    if (object != 0u) put(rt, object + 0x4u, ctx.gpr[5]);
    ctx.gpr[2] = object;
    ctx.gpr[3] = current;
}

// Drops a reference (+0x3FC) and destroys on the last one.
void func_08B9B03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x3FCu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x3FCu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
// func_08B9B03C with other constants:
void func_08B9B1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B270(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x3ECu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x3ECu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B2F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B354(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x74u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x74u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x1Cu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x1Cu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B458(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x1Cu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x1Cu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B4CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B510(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0xCu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0xCu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B624(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B668(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08B9B6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BB941C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BB9460(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC0F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC140(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC18C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC1D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC214(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC258(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC29C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC384(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4ACu) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x4ACu, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC584(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC610(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x10u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC684(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x14u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x14u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08BBC6E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x28u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x28u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}
void func_08C4CB9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) - 1u;
    ctx.gpr[2] = count;
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = object;
    put(rt, object + 0x8u, count);
    if (count == 0xFFFFFFFFu) gt::tail_call(ctx, 0x08B64654u, {object});
}

// Address (or, for a2 zero, the word) of a field of the 56-byte entry a1.
void func_0887ACDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = ctx.gpr[4] + ((index << 6u) - (index << 3u)) + 0x20u;
    u32 result = entry + 0x28u;
    if ((ctx.gpr[6] & 0xFFu) == 0u) result = word(rt, entry + 0x1Cu);
    ctx.gpr[2] = result;
}

// Whether the object at +0xC is of type 2 or has its flag at +0xE.
void func_088B460C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 type = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(object + 0x3u))));
    u32 result = 0u;
    if (type == 2u || rt.memory().load8(object + 0xEu) != 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = type;
}

} // namespace shape_batch_7
} // namespace gt::game

#define SHAPE7(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_7::name, gt::ReturnKind::kind)

SHAPE7(0x088A98FCu, func_088A98FC, Float);
SHAPE7(0x088A9920u, func_088A9920, Float);
SHAPE7(0x088A99E0u, func_088A99E0, Float);
SHAPE7(0x088E70C0u, func_088E70C0, Word);
SHAPE7(0x088E7154u, func_088E7154, Word);
SHAPE7(0x088E7544u, func_088E7544, Word);
SHAPE7(0x088E7260u, func_088E7260, Word);
SHAPE7(0x088EF9F8u, func_088EF9F8, Word);
SHAPE7(0x08944A7Cu, func_08944A7C, Word);
SHAPE7(0x0895F128u, func_0895F128, Word);
SHAPE7(0x08964124u, func_08964124, Word);
SHAPE7(0x08ACFF50u, func_08ACFF50, Word);
SHAPE7(0x08B1E00Cu, func_08B1E00C, Word);
SHAPE7(0x08B49504u, func_08B49504, Word);
SHAPE7(0x08B495F8u, func_08B495F8, Word);
SHAPE7(0x08B53814u, func_08B53814, Word);
SHAPE7(0x0894CEF8u, func_0894CEF8, Void);
SHAPE7(0x0894CF1Cu, func_0894CF1C, Void);
SHAPE7(0x08954E5Cu, func_08954E5C, Float);
SHAPE7(0x089C1AB0u, func_089C1AB0, Word);
SHAPE7(0x089C1A88u, func_089C1A88, Word);
SHAPE7(0x089D6A28u, func_089D6A28, Float);
SHAPE7(0x089D7824u, func_089D7824, Float);
SHAPE7(0x089D7848u, func_089D7848, Float);
SHAPE7(0x089F9170u, func_089F9170, Word);
SHAPE7(0x08A97260u, func_08A97260, Void);
SHAPE7(0x08A9718Cu, func_08A9718C, Void);
SHAPE7(0x08AC243Cu, func_08AC243C, Float);
SHAPE7(0x08AC960Cu, func_08AC960C, Word);
SHAPE7(0x08AF7374u, func_08AF7374, Word);
SHAPE7(0x08B1DD50u, func_08B1DD50, Word);
SHAPE7(0x08B1DD2Cu, func_08B1DD2C, Word);
SHAPE7(0x08B32A74u, func_08B32A74, Word);
SHAPE7(0x08B41AD0u, func_08B41AD0, Word);
SHAPE7(0x08B447B0u, func_08B447B0, Word);
SHAPE7(0x08B467DCu, func_08B467DC, Word);
SHAPE7(0x08B7B0A8u, func_08B7B0A8, Word);
SHAPE7(0x08B88858u, func_08B88858, Word);
SHAPE7(0x08B8A600u, func_08B8A600, Word);
SHAPE7(0x08B9B320u, func_08B9B320, Word);
SHAPE7(0x08BB9488u, func_08BB9488, Word);
SHAPE7(0x08BBC638u, func_08BBC638, Word);
SHAPE7(0x08BA57B4u, func_08BA57B4, Word);
SHAPE7(0x08BA57ACu, func_08BA57AC, Word);
SHAPE7(0x08BA58F4u, func_08BA58F4, Word);
SHAPE7(0x08BA58ECu, func_08BA58EC, Word);
SHAPE7(0x08BA57D8u, func_08BA57D8, Word);
SHAPE7(0x08BA57D0u, func_08BA57D0, Word);
SHAPE7(0x08BA5918u, func_08BA5918, Word);
SHAPE7(0x08BA5910u, func_08BA5910, Word);
SHAPE7(0x08BBB630u, func_08BBB630, Word);
SHAPE7(0x08BBB628u, func_08BBB628, Word);
SHAPE7(0x08BB8EACu, func_08BB8EAC, Word);
SHAPE7(0x08BDCCCCu, func_08BDCCCC, Word);
SHAPE7(0x08BE63ACu, func_08BE63AC, Word);
SHAPE7(0x08BE63D0u, func_08BE63D0, Word);
SHAPE7(0x08BE63F4u, func_08BE63F4, Word);
SHAPE7(0x08BE8E28u, func_08BE8E28, Word);
SHAPE7(0x0889FD68u, func_0889FD68, Float);
SHAPE7(0x088A8574u, func_088A8574, Float);
SHAPE7(0x088A859Cu, func_088A859C, Float);
SHAPE7(0x088A85C4u, func_088A85C4, Float);
SHAPE7(0x088A85ECu, func_088A85EC, Float);
SHAPE7(0x088A8614u, func_088A8614, Float);
SHAPE7(0x088CE598u, func_088CE598, Float);
SHAPE7(0x088CE5C0u, func_088CE5C0, Float);
SHAPE7(0x088CE5E8u, func_088CE5E8, Float);
SHAPE7(0x088CE610u, func_088CE610, Float);
SHAPE7(0x0889FE30u, func_0889FE30, Float);
SHAPE7(0x0889FE58u, func_0889FE58, Float);
SHAPE7(0x0889FE80u, func_0889FE80, Float);
SHAPE7(0x0889FEA8u, func_0889FEA8, Float);
SHAPE7(0x0889FED0u, func_0889FED0, Float);
SHAPE7(0x0889FEF8u, func_0889FEF8, Float);
SHAPE7(0x0889FF20u, func_0889FF20, Float);
SHAPE7(0x0889FF8Cu, func_0889FF8C, Float);
SHAPE7(0x088A0088u, func_088A0088, Float);
SHAPE7(0x088A02F4u, func_088A02F4, Float);
SHAPE7(0x088A031Cu, func_088A031C, Float);
SHAPE7(0x088A0344u, func_088A0344, Float);
SHAPE7(0x088A036Cu, func_088A036C, Float);
SHAPE7(0x088A8644u, func_088A8644, Word);
SHAPE7(0x088A908Cu, func_088A908C, Float);
SHAPE7(0x088A9688u, func_088A9688, Float);
SHAPE7(0x088A96B0u, func_088A96B0, Float);
SHAPE7(0x088CDF68u, func_088CDF68, Word);
SHAPE7(0x088CE1A8u, func_088CE1A8, Word);
SHAPE7(0x088FA314u, func_088FA314, Word);
SHAPE7(0x088CE978u, func_088CE978, DoubleWord);
SHAPE7(0x088F9548u, func_088F9548, Word);
SHAPE7(0x08926454u, func_08926454, Word);
SHAPE7(0x08B1ED2Cu, func_08B1ED2C, Word);
SHAPE7(0x0892675Cu, func_0892675C, Word);
SHAPE7(0x0891A98Cu, func_0891A98C, Word);
SHAPE7(0x0891AA0Cu, func_0891AA0C, Word);
SHAPE7(0x089C5120u, func_089C5120, Word);
SHAPE7(0x089D66D8u, func_089D66D8, Float);
SHAPE7(0x089D6F88u, func_089D6F88, Float);
SHAPE7(0x08ABA964u, func_08ABA964, Word);
SHAPE7(0x08ABA9D8u, func_08ABA9D8, Word);
SHAPE7(0x08AC1A8Cu, func_08AC1A8C, Word);
SHAPE7(0x08AC4690u, func_08AC4690, Word);
SHAPE7(0x08ACFF00u, func_08ACFF00, Word);
SHAPE7(0x08ACFF28u, func_08ACFF28, Word);
SHAPE7(0x08AEB770u, func_08AEB770, Word);
SHAPE7(0x08AF4060u, func_08AF4060, Word);
SHAPE7(0x08B1734Cu, func_08B1734C, Word);
SHAPE7(0x08B76080u, func_08B76080, Word);
SHAPE7(0x08B973E0u, func_08B973E0, Word);
SHAPE7(0x08BA5EECu, func_08BA5EEC, Word);
SHAPE7(0x08B97510u, func_08B97510, Word);
SHAPE7(0x08B97564u, func_08B97564, Word);
SHAPE7(0x08B994F4u, func_08B994F4, Word);
SHAPE7(0x08BA3BD8u, func_08BA3BD8, Word);
SHAPE7(0x08BA6108u, func_08BA6108, Word);
SHAPE7(0x08B9B03Cu, func_08B9B03C, Word);
SHAPE7(0x08B9B1FCu, func_08B9B1FC, Word);
SHAPE7(0x08B9B270u, func_08B9B270, Word);
SHAPE7(0x08B9B2F8u, func_08B9B2F8, Word);
SHAPE7(0x08B9B354u, func_08B9B354, Word);
SHAPE7(0x08B9B3E4u, func_08B9B3E4, Word);
SHAPE7(0x08B9B458u, func_08B9B458, Word);
SHAPE7(0x08B9B4CCu, func_08B9B4CC, Word);
SHAPE7(0x08B9B510u, func_08B9B510, Word);
SHAPE7(0x08B9B56Cu, func_08B9B56C, Word);
SHAPE7(0x08B9B624u, func_08B9B624, Word);
SHAPE7(0x08B9B668u, func_08B9B668, Word);
SHAPE7(0x08B9B6ACu, func_08B9B6AC, Word);
SHAPE7(0x08BB941Cu, func_08BB941C, Word);
SHAPE7(0x08BB9460u, func_08BB9460, Word);
SHAPE7(0x08BBC0F4u, func_08BBC0F4, Word);
SHAPE7(0x08BBC140u, func_08BBC140, Word);
SHAPE7(0x08BBC18Cu, func_08BBC18C, Word);
SHAPE7(0x08BBC1D0u, func_08BBC1D0, Word);
SHAPE7(0x08BBC214u, func_08BBC214, Word);
SHAPE7(0x08BBC258u, func_08BBC258, Word);
SHAPE7(0x08BBC29Cu, func_08BBC29C, Word);
SHAPE7(0x08BBC2E0u, func_08BBC2E0, Word);
SHAPE7(0x08BBC384u, func_08BBC384, Word);
SHAPE7(0x08BBC584u, func_08BBC584, Word);
SHAPE7(0x08BBC610u, func_08BBC610, Word);
SHAPE7(0x08BBC684u, func_08BBC684, Word);
SHAPE7(0x08BBC6E8u, func_08BBC6E8, Word);
SHAPE7(0x08C4CB9Cu, func_08C4CB9C, Word);
SHAPE7(0x0887ACDCu, func_0887ACDC, Word);
SHAPE7(0x088B460Cu, func_088B460C, Word);
