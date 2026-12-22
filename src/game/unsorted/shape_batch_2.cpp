// shape_batch_2: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_2 {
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
} // namespace

// Passes the two words of the pair at a0 on to 08BD311C.
void func_08BD3190(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = ctx.gpr[4];
    const u32 third = word(rt, pair + 0x8u);
    const u32 first = word(rt, pair + 0x4u);
    gt::tail_call(ctx, 0x08BD311Cu, {first, ctx.gpr[5], third});
}

// Bit field of the word at a0+0xE0.
void func_08BE8C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0xE0u);
    ctx.gpr[2] = (flags >> 12u) & 0x1u;
}

// Bit field of the word at a0+0xE0.
void func_08BE8C68(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0xE0u);
    ctx.gpr[2] = (flags >> 13u) & 0x1u;
}

// Bit field of the word at a0+0xE0.
void func_08BE8C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0xE0u);
    ctx.gpr[2] = (flags >> 19u) & 0x1u;
}

// Bit field of the word at a0+0xE0.
void func_08BE8CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0xE0u);
    ctx.gpr[2] = (flags >> 18u) & 0x1u;
}

// Bit field of the word at a0+0xE0.
void func_08BE8CF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0xE0u);
    ctx.gpr[2] = (flags >> 23u) & 0x1u;
}

// Bit field of the word at a0+0x138.
void func_08BF59E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x138u);
    ctx.gpr[2] = (flags >> 4u) & 0x1u;
}
// func_08BF59E4 with other constants:
void func_08C023B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x14Cu);
    ctx.gpr[2] = (flags >> 4u) & 0x1u;
}
void func_08C063F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x140u);
    ctx.gpr[2] = (flags >> 4u) & 0x1u;
}

// Bit field of the word at a0+0x138.
void func_08BF5A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x138u);
    ctx.gpr[2] = (flags >> 5u) & 0x1u;
}
// func_08BF5A04 with other constants:
void func_08C023D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x14Cu);
    ctx.gpr[2] = (flags >> 5u) & 0x1u;
}

// Bit field of the word at a0+0x138.
void func_08BF5A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x138u);
    ctx.gpr[2] = (flags >> 6u) & 0x1u;
}

// Bit field of the word at a0+0x138.
void func_08BF5A44(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x138u);
    ctx.gpr[2] = (flags >> 7u) & 0x1u;
}

// Bit field of the word at a0+0x138.
void func_08BF5A7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x138u);
    ctx.gpr[2] = (flags >> 8u) & 0x1u;
}

// Jumps to the handler stored at a0+0x14 with a1 as its argument.
void func_08BFD414(Runtime &rt, AllegrexContext &ctx) {
    const u32 handler = word(rt, ctx.gpr[4] + 0x14u);
    gt::tail_call(ctx, handler, {ctx.gpr[5]});
}

// Bit field of the word at a0+0x60.
void func_08BFE67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x60u);
    ctx.gpr[2] = (flags >> 2u) & 0x1u;
}
// func_08BFE67C with other constants:
void func_08C02370(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x14Cu);
    ctx.gpr[2] = (flags >> 2u) & 0x1u;
}
void func_08C09618(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x150u);
    ctx.gpr[2] = (flags >> 2u) & 0x1u;
}

// Sets both floats at a0+0x90 and a0+0x94.
void func_08C0B554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    put_float(rt, object + 0x90u, ctx.fpr[12]);
    put_float(rt, object + 0x94u, ctx.fpr[12]);
}

// Low bit of the halfword at a0+0x62.
void func_08C147EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = rt.memory().load16(ctx.gpr[4] + 0x62u);
    ctx.gpr[2] = flags & 0x1u;
}

// Bit field of the word at a0+0x60.
void func_08C1480C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x60u);
    ctx.gpr[2] = (flags >> 17u) & 0x1u;
}

// Copies the word at a0+4 to a1+0x30.
void func_08C1F664(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x4u);
    put(rt, ctx.gpr[5] + 0x30u, value);
    ctx.gpr[2] = value;
}
// func_08C1F664 with other constants:
void func_08C1FB04(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x8u);
    put(rt, ctx.gpr[5] + 0x14u, value);
    ctx.gpr[2] = value;
}

// Calls 088612C0 with (a1's word at +8, a0, a1).
void func_08861528(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    gt::tail_call(ctx, 0x088612C0u, {word(rt, second + 0x8u), first, second});
}
// func_08861528 with other constants:
void func_088627E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    gt::tail_call(ctx, 0x08862438u, {word(rt, second + 0x4u), first, second});
}

// Whether the word at a0+0x68 equals a1.
void func_08895F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x68u);
    ctx.gpr[2] = value == ctx.gpr[5] ? 1u : 0u;
}
// func_08895F44 with other constants:
void func_08AD406C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = value == ctx.gpr[5] ? 1u : 0u;
}

// The member at a0+0x3698, or null when its word at +8 is zero.
void func_0889DD7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x3698u;
    const u32 content = word(rt, member + 0x8u);
    ctx.gpr[2] = content != 0u ? member : 0u;
}

// Forwards to 0889DC3C on the member at a0+4, with the last two arguments cut to bytes.
void func_0889DDA4(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x0889DC3Cu, {ctx.gpr[4] + 0x4u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7] & 0xFFu, ctx.gpr[8] & 0xFFu});
}

// Bit field of a word in the object at a0+0x8.
void func_0889FD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0x48u);
    ctx.gpr[2] = (flags >> 2u) & 0x1u;
}
// func_0889FD38 with other constants:
void func_088A03B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 2u) & 0x1u;
}

// Bit field of a word in the object at a0+0x8.
void func_0889FD48(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0x48u);
    ctx.gpr[2] = (flags >> 3u) & 0x1u;
}

// Bit field of a word in the object at a0+0x8.
void func_0889FD58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0x48u);
    ctx.gpr[2] = (flags >> 4u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
void func_0889FDB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 22u) & 0xfu;
}

// Bit field of a word in the object at a0+0x8.
void func_0889FDE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 13u) & 0x7u;
}

// Bit field of a word in the object at a0+0x8.
void func_0889FF7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 3u) & 0x7u;
}

// Bit field of a word in the object at a0+0x8.
void func_0889FFCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 26u) & 0x7u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A00B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 25u) & 0x1u;
}

// Low 10 bits of a word in the object at a0+0xC.
void func_088A00C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = word(rt, object + 0xAB8u) & 0x3FFu;
}
// func_088A00C0 with other constants:
void func_088A02D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = word(rt, object + 0xABCu) & 0x1u;
}

// Bit field of a word in the object at a0+0x8.
void func_088A0104(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 6u) & 0x7u;
}

// Bit field of a word in the object at a0+0x8.
void func_088A01E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 9u) & 0xfu;
}

// Bit field of a word in the object at a0+0xC.
void func_088A0238(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 10u) & 0xfu;
}

// Bit field of a word in the object at a0+0xC.
void func_088A0248(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 14u) & 0x7fu;
}

// Bit field of a word in the object at a0+0xC.
void func_088A0274(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 26u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A0284(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 27u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A0294(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 28u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A02A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 29u) & 0x1u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A02B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xAB8u);
    ctx.gpr[2] = (flags >> 30u) & 0x1u;
}

// Top bit of a word in the object at a0+0xC.
void func_088A02C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    ctx.gpr[2] = word(rt, object + 0xAB8u) >> 31u;
}

// Bit field of a word in the object at a0+0xC.
void func_088A02E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = word(rt, object + 0xABCu);
    ctx.gpr[2] = (flags >> 1u) & 0x1u;
}
// func_088A02E4 with other constants:
void func_0892965C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    const u32 flags = word(rt, object + 0x2134u);
    ctx.gpr[2] = (flags >> 1u) & 0x1u;
}

// Low 6 bits of a halfword in the object at a0+0xC.
void func_088A0394(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const u32 flags = rt.memory().load16(object + 0xABEu);
    ctx.gpr[2] = flags & 0x3Fu;
}

// A signed 24-bit value: the word without its low byte.
void func_088A03D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x8u);
    const s32 value = static_cast<s32>(word(rt, object + 0xAC0u));
    ctx.gpr[2] = static_cast<u32>(value >> 8);
}

// Copies a byte of the object at a0+0xC to *a1; v0 is left with the object.
void func_088A03F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0xCu);
    const std::uint8_t value = rt.memory().load8(object + 0xA78u);
    rt.memory().store8(ctx.gpr[5], value);
    ctx.gpr[2] = object;
}

// 4 when the word at a0+0x18 is set, else 0.
void func_088A3DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = value != 0u ? 4u : 0u;
}

// Element a1 of the float array at a0+0x20.
void func_088A8FD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 element = ctx.gpr[4] + (ctx.gpr[5] << 2u);
    ctx.fpr[0] = float_at(rt, element + 0x20u);
}
// func_088A8FD0 with other constants:
void func_0887C038(Runtime &rt, AllegrexContext &ctx) {
    const u32 element = ctx.gpr[4] + (ctx.gpr[5] << 2u);
    ctx.fpr[0] = float_at(rt, element + 0x0u);
}

// Follows a0+4, then +0x618, and reads +0x230.
void func_088CE8A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x4u);
    const u32 second = word(rt, first + 0x618u);
    ctx.gpr[2] = word(rt, second + 0x230u);
}
// func_088CE8A4 with other constants:
void func_08A75A44(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x4u);
    const u32 second = word(rt, first + 0xFFFFFFFCu);
    ctx.gpr[2] = word(rt, second + 0x4u);
}
// func_088CE8A4 with other constants:
void func_08B64178(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x0u);
    const u32 second = word(rt, first + 0xFFFFFFFCu);
    ctx.gpr[2] = word(rt, second + 0x4u);
}

// Increments the counter at a1+0x570.
void func_088EB1F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x570u) + 1u;
    put(rt, object + 0x570u, count);
    ctx.gpr[2] = count;
}
// func_088EB1F8 with other constants:
void func_088EB208(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x574u) + 1u;
    put(rt, object + 0x574u, count);
    ctx.gpr[2] = count;
}
void func_08B9B02C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x3FCu) + 1u;
    put(rt, object + 0x3FCu, count);
    ctx.gpr[2] = count;
}
void func_08B9B1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) + 1u;
    put(rt, object + 0x10u, count);
    ctx.gpr[2] = count;
}
void func_08B9B260(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x3ECu) + 1u;
    put(rt, object + 0x3ECu, count);
    ctx.gpr[2] = count;
}
void func_08B9B2E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) + 1u;
    put(rt, object + 0x10u, count);
    ctx.gpr[2] = count;
}
void func_08B9B344(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x74u) + 1u;
    put(rt, object + 0x74u, count);
    ctx.gpr[2] = count;
}
void func_08B9B3D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x1Cu) + 1u;
    put(rt, object + 0x1Cu, count);
    ctx.gpr[2] = count;
}
void func_08B9B448(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x1Cu) + 1u;
    put(rt, object + 0x1Cu, count);
    ctx.gpr[2] = count;
}
void func_08B9B4BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08B9B500(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08B9B55C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0xCu) + 1u;
    put(rt, object + 0xCu, count);
    ctx.gpr[2] = count;
}
void func_08B9B614(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08B9B658(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08B9B69C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BB940C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BB9450(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) + 1u;
    put(rt, object + 0x10u, count);
    ctx.gpr[2] = count;
}
void func_08BBC0E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) + 1u;
    put(rt, object + 0x8u, count);
    ctx.gpr[2] = count;
}
void func_08BBC130(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) + 1u;
    put(rt, object + 0x8u, count);
    ctx.gpr[2] = count;
}
void func_08BBC17C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC204(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC248(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC2D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC314(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC324(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC374(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4ACu) + 1u;
    put(rt, object + 0x4ACu, count);
    ctx.gpr[2] = count;
}
void func_08BBC564(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x4u) + 1u;
    put(rt, object + 0x4u, count);
    ctx.gpr[2] = count;
}
void func_08BBC574(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) + 1u;
    put(rt, object + 0x10u, count);
    ctx.gpr[2] = count;
}
void func_08BBC600(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x10u) + 1u;
    put(rt, object + 0x10u, count);
    ctx.gpr[2] = count;
}
void func_08BBC674(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x14u) + 1u;
    put(rt, object + 0x14u, count);
    ctx.gpr[2] = count;
}
void func_08BBC6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x28u) + 1u;
    put(rt, object + 0x28u, count);
    ctx.gpr[2] = count;
}
void func_08C4CB8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 count = word(rt, object + 0x8u) + 1u;
    put(rt, object + 0x8u, count);
    ctx.gpr[2] = count;
}

// Copies the global word at 08CE9F2C to *a0.
void func_08905964(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[4], word(rt, 0x08CE9F2Cu));
}

// Copies the global float at 08CE9F28 to *a0.
void func_08905974(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_at(rt, 0x08CE9F28u);
    put_float(rt, ctx.gpr[4], value);
    ctx.fpr[0] = value;
}

// Stores a1 at a0+4 and passes the word at a0+8 on to 08927304.
void func_089178C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 next = word(rt, object + 0x8u);
    put(rt, object + 0x4u, value);
    ctx.gpr[2] = object;
    gt::tail_call(ctx, 0x08927304u, {next, value});
}

// Whether the word at a0+0x30 has any bit of a1.
void func_08925BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x30u);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}
// func_08925BAC with other constants:
void func_08925BBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x38u);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}
void func_08925BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x10u);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}
void func_08925BFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x24u);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}
void func_08925C0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}
void func_08925C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = word(rt, ctx.gpr[4] + 0x2Cu);
    ctx.gpr[2] = (flags & ctx.gpr[5]) != 0u ? 1u : 0u;
}

// Zeroes the three words at a1.
void func_089293E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    put(rt, out + 0x8u, 0u);
    put(rt, out + 0x0u, 0u);
    put(rt, out + 0x4u, 0u);
}
// func_089293E4 with other constants:
void func_08AF212C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    put(rt, out + 0x8u, 0u);
    put(rt, out + 0x0u, 0u);
    put(rt, out + 0x4u, 0u);
}
void func_08BD2DF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    put(rt, out + 0x0u, 0u);
    put(rt, out + 0x8u, 0u);
    put(rt, out + 0x4u, 0u);
}
void func_08BD343C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    put(rt, out + 0x0u, 0u);
    put(rt, out + 0x8u, 0u);
    put(rt, out + 0x4u, 0u);
}

// Calls 08BE9B60 on the global object at 08D76A34 with the word at a0+8.
void func_0896BA28(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76A34u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76A34u, argument});
}
// func_0896BA28 with other constants:
void func_089751AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76A68u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76A68u, argument});
}
void func_089751BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76A80u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76A80u, argument});
}
void func_0897D65C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76AA0u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76AA0u, argument});
}
void func_0897FC38(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76AC4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76AC4u, argument});
}
void func_089842C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76AECu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76AECu, argument});
}
void func_0898AA7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76B14u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76B14u, argument});
}
void func_0898FF78(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76B3Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76B3Cu, argument});
}
void func_089941E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76B64u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76B64u, argument});
}
void func_089959C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76B8Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76B8Cu, argument});
}
void func_089978B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76BB4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76BB4u, argument});
}
void func_0899A784(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76BDCu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76BDCu, argument});
}
void func_0899B170(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76C04u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76C04u, argument});
}
void func_0899E198(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76C2Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76C2Cu, argument});
}
void func_089A1564(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76C78u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76C78u, argument});
}
void func_089A1574(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76C60u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76C60u, argument});
}
void func_089A4C08(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76C9Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76C9Cu, argument});
}
void func_089B3A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76CC4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76CC4u, argument});
}
void func_089B72E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76CECu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76CECu, argument});
}
void func_089B9C6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76D14u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76D14u, argument});
}
void func_089BCC48(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76D3Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76D3Cu, argument});
}
void func_089C062C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76D64u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76D64u, argument});
}
void func_089C2C98(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76D8Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76D8Cu, argument});
}
void func_089CB0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76DB4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76DB4u, argument});
}
void func_089D0348(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76DDCu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76DDCu, argument});
}
void func_089D7D04(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76E04u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76E04u, argument});
}
void func_089D8EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76E2Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76E2Cu, argument});
}
void func_089DB73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76E54u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76E54u, argument});
}
void func_089E2ED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76E7Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76E7Cu, argument});
}
void func_089E6748(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76EA4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76EA4u, argument});
}
void func_089EF1E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76ECCu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76ECCu, argument});
}
void func_089F4630(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76EF4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76EF4u, argument});
}
void func_089F6EE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76F1Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76F1Cu, argument});
}
void func_089F89C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76F50u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76F50u, argument});
}
void func_089F89D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76F68u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76F68u, argument});
}
void func_089F9E44(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08CF5B2Cu + 0x8u);
    gt::tail_call(ctx, 0x08C0DD50u, {0x08CF5B2Cu, argument});
}
void func_089FD3E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76F8Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76F8Cu, argument});
}
void func_089FEC08(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76FB4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76FB4u, argument});
}
void func_089FFF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D76FDCu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D76FDCu, argument});
}
void func_08A027B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D77004u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D77004u, argument});
}
void func_08A05BD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D77038u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D77038u, argument});
}
void func_08A05BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D77050u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D77050u, argument});
}
void func_08A08EE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D77074u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D77074u, argument});
}
void func_08A0E040(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D7709Cu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D7709Cu, argument});
}
void func_08A10144(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D770C4u + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D770C4u, argument});
}
void func_08A19ED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = word(rt, 0x08D770ECu + 0x8u);
    gt::tail_call(ctx, 0x08BE9B60u, {0x08D770ECu, argument});
}

// f14 * f12 * f12 + f13.
void func_089D6E9C(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const float square_term = psp_mul(psp_mul(ctx.fpr[14], x), x);
    ctx.fpr[0] = square_term + ctx.fpr[13];
}

// Jumps to the virtual method at slot +0x17C of the object in a1.
void func_089F527C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    const u32 vtable = word(rt, object + 0x0u);
    const u32 method = word(rt, vtable + 0x17Cu);
    ctx.gpr[2] = vtable;
    gt::tail_call(ctx, method, {object});
}

// Calls 08A22CF0 with the table at 08CAAAC0 and its 16 entries.
void func_08A22E08(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A22CF0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], 0x08CAAAC0u, 0x10u});
}
// func_08A22E08 with other constants:
void func_08A22E18(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A22CF0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], 0x08CAAAC0u, 0xCu});
}
void func_08A22E28(Runtime &rt, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08A22CF0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], 0x08CAAAC0u, 0x4u});
}

// The signed halfword at a0+0x14, sign-extended to 64 bits.
void func_08A72E80(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = static_cast<std::int16_t>(rt.memory().load16(ctx.gpr[4] + 0x14u));
    ctx.gpr[2] = static_cast<u32>(value);
    ctx.gpr[3] = static_cast<u32>(value >> 31);
}

// The halfword at a0+0x14, zero-extended to 64 bits.
void func_08A72EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = rt.memory().load16(ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = value & 0xFFFFu;
    ctx.gpr[3] = 0u;
}

// The signed halfword at a0+0x14 as a float.
void func_08A72EB8(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = static_cast<std::int16_t>(rt.memory().load16(ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = static_cast<float>(value);
}

} // namespace shape_batch_2
} // namespace gt::game

#define SHAPE2(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_2::name, gt::ReturnKind::kind)

SHAPE2(0x08BD3190u, func_08BD3190, Word);
SHAPE2(0x08BE8C48u, func_08BE8C48, Word);
SHAPE2(0x08BE8C68u, func_08BE8C68, Word);
SHAPE2(0x08BE8C88u, func_08BE8C88, Word);
SHAPE2(0x08BE8CD0u, func_08BE8CD0, Word);
SHAPE2(0x08BE8CF0u, func_08BE8CF0, Word);
SHAPE2(0x08BF59E4u, func_08BF59E4, Word);
SHAPE2(0x08C023B0u, func_08C023B0, Word);
SHAPE2(0x08C063F8u, func_08C063F8, Word);
SHAPE2(0x08BF5A04u, func_08BF5A04, Word);
SHAPE2(0x08C023D0u, func_08C023D0, Word);
SHAPE2(0x08BF5A24u, func_08BF5A24, Word);
SHAPE2(0x08BF5A44u, func_08BF5A44, Word);
SHAPE2(0x08BF5A7Cu, func_08BF5A7C, Word);
SHAPE2(0x08BFD414u, func_08BFD414, Word);
SHAPE2(0x08BFE67Cu, func_08BFE67C, Word);
SHAPE2(0x08C02370u, func_08C02370, Word);
SHAPE2(0x08C09618u, func_08C09618, Word);
SHAPE2(0x08C0B554u, func_08C0B554, Void);
SHAPE2(0x08C147ECu, func_08C147EC, Word);
SHAPE2(0x08C1480Cu, func_08C1480C, Word);
SHAPE2(0x08C1F664u, func_08C1F664, Word);
SHAPE2(0x08C1FB04u, func_08C1FB04, Word);
SHAPE2(0x08861528u, func_08861528, Word);
SHAPE2(0x088627E4u, func_088627E4, Word);
SHAPE2(0x08895F44u, func_08895F44, Word);
SHAPE2(0x08AD406Cu, func_08AD406C, Word);
SHAPE2(0x0889DD7Cu, func_0889DD7C, Word);
SHAPE2(0x0889DDA4u, func_0889DDA4, Word);
SHAPE2(0x0889FD38u, func_0889FD38, Word);
SHAPE2(0x088A03B0u, func_088A03B0, Word);
SHAPE2(0x0889FD48u, func_0889FD48, Word);
SHAPE2(0x0889FD58u, func_0889FD58, Word);
SHAPE2(0x0889FDB4u, func_0889FDB4, Word);
SHAPE2(0x0889FDE0u, func_0889FDE0, Word);
SHAPE2(0x0889FF7Cu, func_0889FF7C, Word);
SHAPE2(0x0889FFCCu, func_0889FFCC, Word);
SHAPE2(0x088A00B0u, func_088A00B0, Word);
SHAPE2(0x088A00C0u, func_088A00C0, Word);
SHAPE2(0x088A02D4u, func_088A02D4, Word);
SHAPE2(0x088A0104u, func_088A0104, Word);
SHAPE2(0x088A01E0u, func_088A01E0, Word);
SHAPE2(0x088A0238u, func_088A0238, Word);
SHAPE2(0x088A0248u, func_088A0248, Word);
SHAPE2(0x088A0274u, func_088A0274, Word);
SHAPE2(0x088A0284u, func_088A0284, Word);
SHAPE2(0x088A0294u, func_088A0294, Word);
SHAPE2(0x088A02A4u, func_088A02A4, Word);
SHAPE2(0x088A02B4u, func_088A02B4, Word);
SHAPE2(0x088A02C4u, func_088A02C4, Word);
SHAPE2(0x088A02E4u, func_088A02E4, Word);
SHAPE2(0x0892965Cu, func_0892965C, Word);
SHAPE2(0x088A0394u, func_088A0394, Word);
SHAPE2(0x088A03D8u, func_088A03D8, Word);
SHAPE2(0x088A03F4u, func_088A03F4, Word);
SHAPE2(0x088A3DFCu, func_088A3DFC, Word);
SHAPE2(0x088A8FD0u, func_088A8FD0, Float);
SHAPE2(0x0887C038u, func_0887C038, Float);
SHAPE2(0x088CE8A4u, func_088CE8A4, Word);
SHAPE2(0x08A75A44u, func_08A75A44, Word);
SHAPE2(0x08B64178u, func_08B64178, Word);
SHAPE2(0x088EB1F8u, func_088EB1F8, Word);
SHAPE2(0x088EB208u, func_088EB208, Word);
SHAPE2(0x08B9B02Cu, func_08B9B02C, Word);
SHAPE2(0x08B9B1ECu, func_08B9B1EC, Word);
SHAPE2(0x08B9B260u, func_08B9B260, Word);
SHAPE2(0x08B9B2E8u, func_08B9B2E8, Word);
SHAPE2(0x08B9B344u, func_08B9B344, Word);
SHAPE2(0x08B9B3D4u, func_08B9B3D4, Word);
SHAPE2(0x08B9B448u, func_08B9B448, Word);
SHAPE2(0x08B9B4BCu, func_08B9B4BC, Word);
SHAPE2(0x08B9B500u, func_08B9B500, Word);
SHAPE2(0x08B9B55Cu, func_08B9B55C, Word);
SHAPE2(0x08B9B614u, func_08B9B614, Word);
SHAPE2(0x08B9B658u, func_08B9B658, Word);
SHAPE2(0x08B9B69Cu, func_08B9B69C, Word);
SHAPE2(0x08BB940Cu, func_08BB940C, Word);
SHAPE2(0x08BB9450u, func_08BB9450, Word);
SHAPE2(0x08BBC0E4u, func_08BBC0E4, Word);
SHAPE2(0x08BBC130u, func_08BBC130, Word);
SHAPE2(0x08BBC17Cu, func_08BBC17C, Word);
SHAPE2(0x08BBC1C0u, func_08BBC1C0, Word);
SHAPE2(0x08BBC204u, func_08BBC204, Word);
SHAPE2(0x08BBC248u, func_08BBC248, Word);
SHAPE2(0x08BBC28Cu, func_08BBC28C, Word);
SHAPE2(0x08BBC2D0u, func_08BBC2D0, Word);
SHAPE2(0x08BBC314u, func_08BBC314, Word);
SHAPE2(0x08BBC324u, func_08BBC324, Word);
SHAPE2(0x08BBC374u, func_08BBC374, Word);
SHAPE2(0x08BBC564u, func_08BBC564, Word);
SHAPE2(0x08BBC574u, func_08BBC574, Word);
SHAPE2(0x08BBC600u, func_08BBC600, Word);
SHAPE2(0x08BBC674u, func_08BBC674, Word);
SHAPE2(0x08BBC6D8u, func_08BBC6D8, Word);
SHAPE2(0x08C4CB8Cu, func_08C4CB8C, Word);
SHAPE2(0x08905964u, func_08905964, Void);
SHAPE2(0x08905974u, func_08905974, Float);
SHAPE2(0x089178C0u, func_089178C0, Word);
SHAPE2(0x08925BACu, func_08925BAC, Word);
SHAPE2(0x08925BBCu, func_08925BBC, Word);
SHAPE2(0x08925BECu, func_08925BEC, Word);
SHAPE2(0x08925BFCu, func_08925BFC, Word);
SHAPE2(0x08925C0Cu, func_08925C0C, Word);
SHAPE2(0x08925C1Cu, func_08925C1C, Word);
SHAPE2(0x089293E4u, func_089293E4, Void);
SHAPE2(0x08AF212Cu, func_08AF212C, Void);
SHAPE2(0x08BD2DF4u, func_08BD2DF4, Void);
SHAPE2(0x08BD343Cu, func_08BD343C, Void);
SHAPE2(0x0896BA28u, func_0896BA28, Word);
SHAPE2(0x089751ACu, func_089751AC, Word);
SHAPE2(0x089751BCu, func_089751BC, Word);
SHAPE2(0x0897D65Cu, func_0897D65C, Word);
SHAPE2(0x0897FC38u, func_0897FC38, Word);
SHAPE2(0x089842C4u, func_089842C4, Word);
SHAPE2(0x0898AA7Cu, func_0898AA7C, Word);
SHAPE2(0x0898FF78u, func_0898FF78, Word);
SHAPE2(0x089941E0u, func_089941E0, Word);
SHAPE2(0x089959C4u, func_089959C4, Word);
SHAPE2(0x089978B8u, func_089978B8, Word);
SHAPE2(0x0899A784u, func_0899A784, Word);
SHAPE2(0x0899B170u, func_0899B170, Word);
SHAPE2(0x0899E198u, func_0899E198, Word);
SHAPE2(0x089A1564u, func_089A1564, Word);
SHAPE2(0x089A1574u, func_089A1574, Word);
SHAPE2(0x089A4C08u, func_089A4C08, Word);
SHAPE2(0x089B3A08u, func_089B3A08, Word);
SHAPE2(0x089B72E4u, func_089B72E4, Word);
SHAPE2(0x089B9C6Cu, func_089B9C6C, Word);
SHAPE2(0x089BCC48u, func_089BCC48, Word);
SHAPE2(0x089C062Cu, func_089C062C, Word);
SHAPE2(0x089C2C98u, func_089C2C98, Word);
SHAPE2(0x089CB0B0u, func_089CB0B0, Word);
SHAPE2(0x089D0348u, func_089D0348, Word);
SHAPE2(0x089D7D04u, func_089D7D04, Word);
SHAPE2(0x089D8EA8u, func_089D8EA8, Word);
SHAPE2(0x089DB73Cu, func_089DB73C, Word);
SHAPE2(0x089E2ED4u, func_089E2ED4, Word);
SHAPE2(0x089E6748u, func_089E6748, Word);
SHAPE2(0x089EF1E4u, func_089EF1E4, Word);
SHAPE2(0x089F4630u, func_089F4630, Word);
SHAPE2(0x089F6EE0u, func_089F6EE0, Word);
SHAPE2(0x089F89C4u, func_089F89C4, Word);
SHAPE2(0x089F89D4u, func_089F89D4, Word);
SHAPE2(0x089F9E44u, func_089F9E44, Word);
SHAPE2(0x089FD3E4u, func_089FD3E4, Word);
SHAPE2(0x089FEC08u, func_089FEC08, Word);
SHAPE2(0x089FFF5Cu, func_089FFF5C, Word);
SHAPE2(0x08A027B8u, func_08A027B8, Word);
SHAPE2(0x08A05BD4u, func_08A05BD4, Word);
SHAPE2(0x08A05BE4u, func_08A05BE4, Word);
SHAPE2(0x08A08EE8u, func_08A08EE8, Word);
SHAPE2(0x08A0E040u, func_08A0E040, Word);
SHAPE2(0x08A10144u, func_08A10144, Word);
SHAPE2(0x08A19ED4u, func_08A19ED4, Word);
SHAPE2(0x089D6E9Cu, func_089D6E9C, Float);
SHAPE2(0x089F527Cu, func_089F527C, Word);
SHAPE2(0x08A22E08u, func_08A22E08, Word);
SHAPE2(0x08A22E18u, func_08A22E18, Word);
SHAPE2(0x08A22E28u, func_08A22E28, Word);
SHAPE2(0x08A72E80u, func_08A72E80, DoubleWord);
SHAPE2(0x08A72EA8u, func_08A72EA8, DoubleWord);
SHAPE2(0x08A72EB8u, func_08A72EB8, Float);
