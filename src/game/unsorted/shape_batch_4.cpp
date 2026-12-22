// shape_batch_4: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_4 {
namespace {

using namespace gt::game::hot;
using gt::tail_call;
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

// Goes on in 0884CF78 when the count a2 is positive.
void func_0884D1C8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    if (static_cast<s32>(ctx.gpr[6]) > 0) tail_call(ctx, 0x0884CF78u, {});
}

// Clears the fields of a sub-state.
void func_08895EE4([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0xF0u, 0u);
    put(rt, self + 0x6Cu, 0u);
    rt.memory().store8(self + 0xA8u, 0u);
    rt.memory().store8(self + 0xA9u, 0u);
    put(rt, self + 0xECu, 0u);
}

// Virtual call (slot +0x10) on the object at +0xB04 of the one at +4.
void func_08899B20([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x4u);
    const u32 object = word(rt, owner + 0xB04u);
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x10u);
    ctx.gpr[2] = owner;
    ctx.gpr[3] = table;
    tail_call(ctx, method, {object});
}

// Address of element a1 (28 bytes each) of the array at +0x18.
void func_0889FDF0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = (index << 5u) - (index << 2u) + ctx.gpr[4] + 0x18u;
}
// func_0889FDF0 with other constants:
void func_088A8E90([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = (index << 5u) - (index << 2u) + ctx.gpr[4] + 0xA4u;
}

// Address of element a1 (20 bytes each) of the array at +0x88.
void func_0889FE08([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = (index << 2u) + (index << 4u) + ctx.gpr[4] + 0x88u;
    ctx.gpr[3] = index << 4u;
}

// The byte at +0x20 of the object at +0x50, or 0 without one.
void func_088A1420([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x50u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x20u) : 0u;
    ctx.gpr[3] = object;
}
// func_088A1420 with other constants:
void func_088CE240([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x24u) : 0u;
    ctx.gpr[3] = object;
}
void func_088CE258([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x25u) : 0u;
    ctx.gpr[3] = object;
}
void func_088CE270([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x26u) : 0u;
    ctx.gpr[3] = object;
}
void func_088CE288([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x27u) : 0u;
    ctx.gpr[3] = object;
}
void func_088CE2C0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.gpr[2] = object != 0u ? rt.memory().load8(object + 0x34u) : 0u;
    ctx.gpr[3] = object;
}

// Clears two words of the object at +0x54 and goes on in 0894D6C0 with it.
void func_088A16A8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self + 0x54u);
    put(rt, first + 0x18u, 0u);
    const u32 second = word(rt, self + 0x54u);
    put(rt, second + 0x14u, 0u);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    tail_call(ctx, 0x0894D6C0u, {word(rt, self + 0x54u)});
}

// Stores the byte a1 at +0x20 of the object at +0x50, if there is one.
void func_088A205C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x50u);
    if (object != 0u) rt.memory().store8(object + 0x20u, static_cast<std::uint8_t>(ctx.gpr[5] & 0xFFu));
    ctx.gpr[2] = object;
}

// Address of element a1 (12 bytes each) of the array at +0x114.
void func_088A8EA8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    ctx.gpr[2] = (index << 4u) - (index << 2u) + ctx.gpr[4] + 0x114u;
}

// Word a1 of the array at +0x41C of the object at +8.
void func_088A9B3C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    const u32 items = word(rt, owner + 0x41Cu);
    ctx.gpr[2] = word(rt, (ctx.gpr[5] << 2u) + items);
    ctx.gpr[3] = items;
}

// Number of 32-byte elements of the vector at +0x32C of the object at +8.
void func_088AA05C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x8u);
    const u32 begin = word(rt, owner + 0x32Cu);
    const u32 end = word(rt, owner + 0x330u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - begin) >> 5);
    ctx.gpr[3] = owner;
}

// Sets word a1 of the array at +8 to 1.
void func_088AF2B0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 items = word(rt, ctx.gpr[4] + 0x8u);
    put(rt, (ctx.gpr[5] << 2u) + items, 1u);
    ctx.gpr[2] = items;
    ctx.gpr[3] = 1u;
}

// The float at +0x14 truncated to a signed byte.
void func_08A8786C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 whole = ctx.fpu_float_to_word_ct<1u>(float_at(rt, ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = std::bit_cast<float>(whole);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(whole)));
}

// The float at +0x14 truncated to a signed halfword.
void func_08A87880([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 whole = ctx.fpu_float_to_word_ct<1u>(float_at(rt, ctx.gpr[4] + 0x14u));
    ctx.fpr[0] = std::bit_cast<float>(whole);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(whole)));
}

// Reads the next word of the cursor at +0x24 and advances it.
void func_08A9E17C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = word(rt, self + 0x24u);
    put(rt, self + 0x24u, cursor + 0x4u);
    ctx.gpr[2] = word(rt, cursor);
    ctx.gpr[3] = cursor;
}

// Writes 0 and -1 to the two outputs; returns 0.
void func_08ABBD64([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[6], 0u);
    put(rt, ctx.gpr[7], 0xFFFFFFFFu);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0xFFFFFFFFu;
}

// Clears bit 1 of the flags at +0x20 and goes on in 08AC221C.
void func_08AC2540([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = word(rt, self + 0x20u) & ~0x2u;
    put(rt, self + 0x20u, flags);
    ctx.gpr[2] = flags;
    tail_call(ctx, 0x08AC221Cu, {self, 0u});
}

// Virtual call (slot +0x10) on the member at +8 of the object a1 refers to.
void func_08AC90BC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    const u32 table = word(rt, object + 0x8u);
    const u32 method = word(rt, table + 0x10u);
    ctx.gpr[2] = table;
    tail_call(ctx, method, {object + 0x8u});
}
// func_08AC90BC with other constants:
void func_08AC90F0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x4u);
    const u32 table = word(rt, object + 0x8u);
    const u32 method = word(rt, table + 0xCu);
    ctx.gpr[2] = table;
    tail_call(ctx, method, {object + 0x8u});
}

// Stores the two floats in the block that follows the header of a1's object.
void func_08AC911C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[5] + 0x4u) + 0x8u;
    put_float(rt, block + 0x34u, ctx.fpr[13]);
    put_float(rt, block + 0x30u, ctx.fpr[12]);
    ctx.gpr[2] = block;
}

// Stores f12 at +0x54 when the flag byte is clear.
void func_08AD1CCC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    if ((ctx.gpr[5] & 0xFFu) == 0u) put_float(rt, ctx.gpr[4] + 0x54u, ctx.fpr[12]);
}

// Resets the three words at +0x68.
void func_08AD41A0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x68u, 0xFFFFFFFFu);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x6Cu, 0u);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Reads the next byte of the cursor at +0x48 and advances it.
void func_08AE3094([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = word(rt, self + 0x48u);
    ctx.gpr[2] = rt.memory().load8(cursor);
    ctx.gpr[3] = cursor + 0x1u;
    put(rt, self + 0x48u, cursor + 0x1u);
}

// Clears the byte at +0xB when the one at +8 is not negative.
void func_08AF7290([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 state = static_cast<std::int8_t>(rt.memory().load8(self + 0x8u));
    if (state >= 0) rt.memory().store8(self + 0xBu, 0u);
    ctx.gpr[2] = static_cast<u32>(state);
}

// Forwards a2 to 08B537CC with the word at +0x30 of the object at +0x2C.
void func_08AF84B0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, ctx.gpr[4] + 0x2Cu);
    ctx.gpr[2] = owner;
    tail_call(ctx, 0x08B537CCu, {ctx.gpr[6], word(rt, owner + 0x30u), 0u});
}

// Writes 2 at a1+4 and returns -1 (both words).
void func_08B10638([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5] + 0x4u, 2u);
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = 0xFFFFFFFFu;
}

// Virtual call (slot +0x44) with the word the pointer at +0x50 refers to.
void func_08B10808([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = word(rt, self + 0x50u);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x44u);
    ctx.gpr[3] = holder;
    tail_call(ctx, method, {self, word(rt, holder), table});
}

// Loads the four floats of a0 and goes on in 08B513A0.
void func_08B507E8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    ctx.fpr[15] = float_at(rt, vector + 0xCu);
    ctx.fpr[12] = float_at(rt, vector);
    ctx.fpr[13] = float_at(rt, vector + 0x4u);
    ctx.fpr[14] = float_at(rt, vector + 0x8u);
    tail_call(ctx, 0x08B513A0u, {});
}

// Increments the counter at a1+0x20.
void func_08B5A330([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[5];
    const u32 count = word(rt, target + 0x20u) + 0x1u;
    put(rt, target + 0x20u, count);
    ctx.gpr[2] = count;
}

// 1 when a2 differs from t0, else 6.
void func_08B62778([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = (ctx.gpr[8] ^ ctx.gpr[6]) != 0u ? 0x1u : 0x6u;
}

// Whether the words at +4 of both objects are equal.
void func_08B6278C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4] + 0x4u);
    const u32 right = word(rt, ctx.gpr[5] + 0x4u);
    ctx.gpr[2] = left == right ? 1u : 0u;
    ctx.gpr[3] = right;
}
// func_08B6278C with other constants:
void func_08C73730([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4] + 0x0u);
    const u32 right = word(rt, ctx.gpr[5] + 0x0u);
    ctx.gpr[2] = left == right ? 1u : 0u;
    ctx.gpr[3] = right;
}
void func_08C73744([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4] + 0x0u);
    const u32 right = word(rt, ctx.gpr[5] + 0x0u);
    ctx.gpr[2] = left == right ? 1u : 0u;
    ctx.gpr[3] = right;
}
// func_08B6278C with other constants:
void func_08C4F068([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 left = word(rt, ctx.gpr[4] + 0x8u);
    const u32 right = word(rt, ctx.gpr[5] + 0x8u);
    ctx.gpr[2] = left == right ? 1u : 0u;
    ctx.gpr[3] = right;
}

// Sets the pair at +0x10C: the float and a -1 index.
void func_08B88710([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x100u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0xCu, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// func_08B88710 with other constants:
void func_08BE5768([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x100u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0xCu, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08BE5CA4([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x140u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0xCu, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08C10214([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x20u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0xCu, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08C10238([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x20u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0x4u, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
void func_08C1024C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 member = ctx.gpr[4] + 0x20u;
    put(rt, member + 0x10u, 0xFFFFFFFFu);
    put_float(rt, member + 0x8u, ctx.fpr[12]);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Whether the first bytes are equal.
void func_08B8D5C4([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const s32 left = static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[4]));
    const s32 right = static_cast<std::int8_t>(rt.memory().load8(ctx.gpr[5]));
    ctx.gpr[2] = left == right ? 1u : 0u;
    ctx.gpr[3] = static_cast<u32>(right);
}

// a1 plus the halfword of entry a1 of the table at a0+4.
void func_08BB8EE0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 entry = (index << 2u) + ctx.gpr[4];
    ctx.gpr[2] = index + rt.memory().load16(entry + 0x4u);
    ctx.gpr[3] = entry;
}

// Thunk for the base at -4: the address of the object at 08CA0C50.
void func_08BBA540([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = 0x08CA0C50u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBA538(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBA540u, {ctx.gpr[4] - 0x4u});
}

// Thunk for the base at -4: clears the byte at +0x14 and the word at +8.
void func_08BBA564([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0x14u, 0u);
    put(rt, self + 0x8u, 0u);
    ctx.gpr[4] = self;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BBA55C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BBA564u, {ctx.gpr[4] - 0x4u});
}

// Sets bit 15 of the halfword at +2.
void func_08BBB694([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = rt.memory().load16(self + 0x2u) | 0xFFFF8000u;
    rt.memory().store16(self + 0x2u, static_cast<std::uint16_t>(flags));
    ctx.gpr[2] = flags;
    ctx.gpr[3] = 0xFFFF8000u;
}

// Copies the pair of words at a2 to a1.
void func_08BBC11C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[6];
    const u32 target = ctx.gpr[5];
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 0x4u);
    put(rt, target, low);
    put(rt, target + 0x4u, high);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
// func_08BBC11C with other constants:
void func_08BBC168([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[6];
    const u32 target = ctx.gpr[5];
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 0x4u);
    put(rt, target, low);
    put(rt, target + 0x4u, high);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}
void func_08C4CBC4([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[6];
    const u32 target = ctx.gpr[5];
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 0x4u);
    put(rt, target, low);
    put(rt, target + 0x4u, high);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// 12 when the word at +0x400 is set, else 3.
void func_08BDCBEC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = word(rt, ctx.gpr[4] + 0x400u) != 0u ? 0xCu : 0x3u;
}

// Points both table slots at 08CC6130.
void func_08BDD700([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC6130u);
    put(rt, self + 0x2Cu, 0x08CC6130u);
    ctx.gpr[2] = 0x08CC6130u;
}

// Points both table slots at 08CC6130 and goes on in 08B64654.
void func_08BDD714([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CC6130u);
    put(rt, self + 0x2Cu, 0x08CC6130u);
    ctx.gpr[2] = 0x08CC6130u;
    tail_call(ctx, 0x08B64654u, {});
}

// Calls the function pointer at +0x14 with (a1, 0, 0).
void func_08BE4C90([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 method = word(rt, ctx.gpr[4] + 0x14u);
    tail_call(ctx, method, {ctx.gpr[5], 0u, 0u});
}
// func_08BE4C90 with other constants:
void func_08C307C8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 method = word(rt, ctx.gpr[4] + 0x14u);
    tail_call(ctx, method, {ctx.gpr[5], 0u, 0u});
}

// Number of 64-byte elements between +0xA8 and +0xAC.
void func_08BE6418([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = word(rt, ctx.gpr[4] + 0xA8u);
    const u32 end = word(rt, ctx.gpr[4] + 0xACu);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - begin) >> 6);
    ctx.gpr[3] = begin;
}

// Sets flag bit 12 of the word at +0xE0 from a1.
void func_08BE8C54([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 12u)) | ((ctx.gpr[5] & 1u) << 12u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 13 of the word at +0xE0 from a1.
void func_08BE8C74([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 13u)) | ((ctx.gpr[5] & 1u) << 13u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 19 of the word at +0xE0 from a1.
void func_08BE8C94([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 19u)) | ((ctx.gpr[5] & 1u) << 19u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 14 of the word at +0xE0 from a1.
void func_08BE8CA8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 14u)) | ((ctx.gpr[5] & 1u) << 14u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 17 of the word at +0xE0 from a1.
void func_08BE8CBC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 17u)) | ((ctx.gpr[5] & 1u) << 17u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}
// func_08BE8CBC with other constants:
void func_08C14818([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x60u) & ~(1u << 17u)) | ((ctx.gpr[5] & 1u) << 17u);
    put(rt, self + 0x60u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 18 of the word at +0xE0 from a1.
void func_08BE8CDC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 18u)) | ((ctx.gpr[5] & 1u) << 18u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 23 of the word at +0xE0 from a1.
void func_08BE8CFC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0xE0u) & ~(1u << 23u)) | ((ctx.gpr[5] & 1u) << 23u);
    put(rt, self + 0xE0u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 3 of the word at +0x138 from a1.
void func_08BF59D0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x138u) & ~(1u << 3u)) | ((ctx.gpr[5] & 1u) << 3u);
    put(rt, self + 0x138u, flags);
    ctx.gpr[2] = flags;
}
// func_08BF59D0 with other constants:
void func_08BFE6A8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x60u) & ~(1u << 3u)) | ((ctx.gpr[5] & 1u) << 3u);
    put(rt, self + 0x60u, flags);
    ctx.gpr[2] = flags;
}
void func_08C0239C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x14Cu) & ~(1u << 3u)) | ((ctx.gpr[5] & 1u) << 3u);
    put(rt, self + 0x14Cu, flags);
    ctx.gpr[2] = flags;
}
void func_08C063E4([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x140u) & ~(1u << 3u)) | ((ctx.gpr[5] & 1u) << 3u);
    put(rt, self + 0x140u, flags);
    ctx.gpr[2] = flags;
}
void func_08C09644([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x150u) & ~(1u << 3u)) | ((ctx.gpr[5] & 1u) << 3u);
    put(rt, self + 0x150u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 5 of the word at +0x138 from a1.
void func_08BF5A10([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x138u) & ~(1u << 5u)) | ((ctx.gpr[5] & 1u) << 5u);
    put(rt, self + 0x138u, flags);
    ctx.gpr[2] = flags;
}
// func_08BF5A10 with other constants:
void func_08C023DC([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x14Cu) & ~(1u << 5u)) | ((ctx.gpr[5] & 1u) << 5u);
    put(rt, self + 0x14Cu, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 6 of the word at +0x138 from a1.
void func_08BF5A30([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x138u) & ~(1u << 6u)) | ((ctx.gpr[5] & 1u) << 6u);
    put(rt, self + 0x138u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 7 of the word at +0x138 from a1.
void func_08BF5A50([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x138u) & ~(1u << 7u)) | ((ctx.gpr[5] & 1u) << 7u);
    put(rt, self + 0x138u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 2 of the word at +0x60 from a1.
void func_08BFE688([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x60u) & ~(1u << 2u)) | ((ctx.gpr[5] & 1u) << 2u);
    put(rt, self + 0x60u, flags);
    ctx.gpr[2] = flags;
}
// func_08BFE688 with other constants:
void func_08C0237C([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x14Cu) & ~(1u << 2u)) | ((ctx.gpr[5] & 1u) << 2u);
    put(rt, self + 0x14Cu, flags);
    ctx.gpr[2] = flags;
}
void func_08C09624([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x150u) & ~(1u << 2u)) | ((ctx.gpr[5] & 1u) << 2u);
    put(rt, self + 0x150u, flags);
    ctx.gpr[2] = flags;
}

// Sets flag bit 16 of the word at +0x60 from a1.
void func_08C147F8([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flags = (word(rt, self + 0x60u) & ~(1u << 16u)) | ((ctx.gpr[5] & 1u) << 16u);
    put(rt, self + 0x60u, flags);
    ctx.gpr[2] = flags;
}

// Whether the words at +0x10 and +0x14 differ.
void func_08C1D198([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x10u);
    const u32 second = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = first != second ? 1u : 0u;
    ctx.gpr[3] = first;
}
// func_08C1D198 with other constants:
void func_08C27D08([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x28u);
    const u32 second = word(rt, ctx.gpr[4] + 0x24u);
    ctx.gpr[2] = first != second ? 1u : 0u;
    ctx.gpr[3] = first;
}
void func_08C28634([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[4] + 0x10u);
    const u32 second = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = first != second ? 1u : 0u;
    ctx.gpr[3] = first;
}

// Clears the two words and the byte of a0 and returns it.
void func_08C4D044([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    rt.memory().store8(self + 0x8u, 0u);
    ctx.gpr[2] = self;
}
// func_08C4D044 with other constants:
void func_08C4D058([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    rt.memory().store8(self + 0x8u, 0u);
    ctx.gpr[2] = self;
}

// Returns a0 unless bit 0 or 2 of the word at +0x14 is set.
void func_08C54DC0([[maybe_unused]] Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 busy = word(rt, self + 0x14u) & 0x5u;
    ctx.gpr[2] = busy != 0u ? 0u : self;
    ctx.gpr[3] = busy;
}

} // namespace shape_batch_4
} // namespace gt::game

#define SHAPE4(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_4::name, gt::ReturnKind::kind)

SHAPE4(0x0884D1C8u, func_0884D1C8, Word);
SHAPE4(0x08895EE4u, func_08895EE4, Void);
SHAPE4(0x08899B20u, func_08899B20, Word);
SHAPE4(0x0889FDF0u, func_0889FDF0, Word);
SHAPE4(0x088A8E90u, func_088A8E90, Word);
SHAPE4(0x0889FE08u, func_0889FE08, Word);
SHAPE4(0x088A1420u, func_088A1420, Word);
SHAPE4(0x088CE240u, func_088CE240, Word);
SHAPE4(0x088CE258u, func_088CE258, Word);
SHAPE4(0x088CE270u, func_088CE270, Word);
SHAPE4(0x088CE288u, func_088CE288, Word);
SHAPE4(0x088CE2C0u, func_088CE2C0, Word);
SHAPE4(0x088A16A8u, func_088A16A8, Word);
SHAPE4(0x088A205Cu, func_088A205C, Word);
SHAPE4(0x088A8EA8u, func_088A8EA8, Word);
SHAPE4(0x088A9B3Cu, func_088A9B3C, Word);
SHAPE4(0x088AA05Cu, func_088AA05C, Word);
SHAPE4(0x088AF2B0u, func_088AF2B0, Word);
SHAPE4(0x08A8786Cu, func_08A8786C, Word);
SHAPE4(0x08A87880u, func_08A87880, Word);
SHAPE4(0x08A9E17Cu, func_08A9E17C, Word);
SHAPE4(0x08ABBD64u, func_08ABBD64, Word);
SHAPE4(0x08AC2540u, func_08AC2540, Word);
SHAPE4(0x08AC90BCu, func_08AC90BC, Word);
SHAPE4(0x08AC90F0u, func_08AC90F0, Word);
SHAPE4(0x08AC911Cu, func_08AC911C, Word);
SHAPE4(0x08AD1CCCu, func_08AD1CCC, Void);
SHAPE4(0x08AD41A0u, func_08AD41A0, Word);
SHAPE4(0x08AE3094u, func_08AE3094, Word);
SHAPE4(0x08AF7290u, func_08AF7290, Word);
SHAPE4(0x08AF84B0u, func_08AF84B0, Word);
SHAPE4(0x08B10638u, func_08B10638, DoubleWord);
SHAPE4(0x08B10808u, func_08B10808, Word);
SHAPE4(0x08B507E8u, func_08B507E8, Float);
SHAPE4(0x08B5A330u, func_08B5A330, Word);
SHAPE4(0x08B62778u, func_08B62778, Word);
SHAPE4(0x08B6278Cu, func_08B6278C, Word);
SHAPE4(0x08C73730u, func_08C73730, Word);
SHAPE4(0x08C73744u, func_08C73744, Word);
SHAPE4(0x08C4F068u, func_08C4F068, Word);
SHAPE4(0x08B88710u, func_08B88710, Word);
SHAPE4(0x08BE5768u, func_08BE5768, Word);
SHAPE4(0x08BE5CA4u, func_08BE5CA4, Word);
SHAPE4(0x08C10214u, func_08C10214, Word);
SHAPE4(0x08C10238u, func_08C10238, Word);
SHAPE4(0x08C1024Cu, func_08C1024C, Word);
SHAPE4(0x08B8D5C4u, func_08B8D5C4, Word);
SHAPE4(0x08BB8EE0u, func_08BB8EE0, Word);
SHAPE4(0x08BBA540u, func_08BBA540, Word);
SHAPE4(0x08BBA538u, func_08BBA538, Word);
SHAPE4(0x08BBA564u, func_08BBA564, Void);
SHAPE4(0x08BBA55Cu, func_08BBA55C, Void);
SHAPE4(0x08BBB694u, func_08BBB694, Word);
SHAPE4(0x08BBC11Cu, func_08BBC11C, DoubleWord);
SHAPE4(0x08BBC168u, func_08BBC168, DoubleWord);
SHAPE4(0x08C4CBC4u, func_08C4CBC4, DoubleWord);
SHAPE4(0x08BDCBECu, func_08BDCBEC, Word);
SHAPE4(0x08BDD700u, func_08BDD700, Word);
SHAPE4(0x08BDD714u, func_08BDD714, Word);
SHAPE4(0x08BE4C90u, func_08BE4C90, Word);
SHAPE4(0x08C307C8u, func_08C307C8, Word);
SHAPE4(0x08BE6418u, func_08BE6418, Word);
SHAPE4(0x08BE8C54u, func_08BE8C54, Word);
SHAPE4(0x08BE8C74u, func_08BE8C74, Word);
SHAPE4(0x08BE8C94u, func_08BE8C94, Word);
SHAPE4(0x08BE8CA8u, func_08BE8CA8, Word);
SHAPE4(0x08BE8CBCu, func_08BE8CBC, Word);
SHAPE4(0x08C14818u, func_08C14818, Word);
SHAPE4(0x08BE8CDCu, func_08BE8CDC, Word);
SHAPE4(0x08BE8CFCu, func_08BE8CFC, Word);
SHAPE4(0x08BF59D0u, func_08BF59D0, Word);
SHAPE4(0x08BFE6A8u, func_08BFE6A8, Word);
SHAPE4(0x08C0239Cu, func_08C0239C, Word);
SHAPE4(0x08C063E4u, func_08C063E4, Word);
SHAPE4(0x08C09644u, func_08C09644, Word);
SHAPE4(0x08BF5A10u, func_08BF5A10, Word);
SHAPE4(0x08C023DCu, func_08C023DC, Word);
SHAPE4(0x08BF5A30u, func_08BF5A30, Word);
SHAPE4(0x08BF5A50u, func_08BF5A50, Word);
SHAPE4(0x08BFE688u, func_08BFE688, Word);
SHAPE4(0x08C0237Cu, func_08C0237C, Word);
SHAPE4(0x08C09624u, func_08C09624, Word);
SHAPE4(0x08C147F8u, func_08C147F8, Word);
SHAPE4(0x08C1D198u, func_08C1D198, Word);
SHAPE4(0x08C27D08u, func_08C27D08, Word);
SHAPE4(0x08C28634u, func_08C28634, Word);
SHAPE4(0x08C4D044u, func_08C4D044, Word);
SHAPE4(0x08C4D058u, func_08C4D058, Word);
SHAPE4(0x08C54DC0u, func_08C54DC0, Word);
