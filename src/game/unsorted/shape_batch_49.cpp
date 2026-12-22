// shape_batch_49: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_49 {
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

// Resets a small record: links a1 as both head and tail, count 0 and flag 0.
void func_08B1CB6C([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    put(rt, self + 0x4u, a1);
    put(rt, self + 0xCu, 0u);
    put(rt, self, a1);
    rt.memory().store8(self + 0x8u, 0u);
}

// Fills a tagged pair record with tag 2 and the two values a2, a3.
void func_08B1D51C([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 2u);
    ctx.gpr[2] = 2u;
}

// Fills a tagged pair record with tag 3 and the two values a2, a3.
void func_08B1D530([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 3u);
    ctx.gpr[2] = 3u;
}

// Fills a tagged pair record with tag 3 and the two values a2, a3.
void func_08B1D544([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 3u);
    ctx.gpr[2] = 3u;
}

// Fills a tagged pair record with tag 5 and the two values a2, a3.
void func_08B1D578([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 5u);
    ctx.gpr[2] = 5u;
}

// Fills a tagged pair record with tag 5 and the two values a2, a3.
void func_08B1D58C([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x8u, ctx.gpr[6]);
    put(rt, self + 0xCu, ctx.gpr[7]);
    put(rt, self, 5u);
    ctx.gpr[2] = 5u;
}

// Flips a global toggle at 0x08CE6DE0 between 0 and 1; returns the new value.
void func_088C978C([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 old = word(rt, 0x08CE6DE0u);
    const u32 next = 1u - old;
    put(rt, 0x08CE6DE0u, next);
    ctx.gpr[2] = next;
}

// Wraps a2 as the head of a two-word record at a0 and tail-calls the handler with (a1, record).
void func_08AA3088([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    put(rt, self, a2);
    put(rt, self + 0x4u, 0u);
    ctx.gpr[2] = self;
    tail_call(ctx, 0x08AA2FE4u, {a1, self});
}

// Stores a1 at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
void func_08C5564C([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 table = word(rt, self);
    const u32 base = self + word(rt, table + 0xFFFFFFF4u);
    put(rt, base + 0x8u, a1);
    ctx.gpr[2] = self;
}

// Copies the two words at +10/+14 of the object at *(a0+8) into a1.
void func_08C59EFC([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 a1 = ctx.gpr[5];
    const u32 obj = word(rt, ctx.gpr[4] + 0x8u);
    const u32 first = word(rt, obj + 0x10u);
    put(rt, a1, first);
    const u32 second = word(rt, obj + 0x14u);
    put(rt, a1 + 0x4u, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Copies the two words at +18/+1C of the object at *(a0+8) into a1.
void func_08C59F14([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 a1 = ctx.gpr[5];
    const u32 obj = word(rt, ctx.gpr[4] + 0x8u);
    const u32 first = word(rt, obj + 0x18u);
    put(rt, a1, first);
    const u32 second = word(rt, obj + 0x1Cu);
    put(rt, a1 + 0x4u, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Copies the two words at +20/+24 of the object at *(a0+8) into a1.
void func_08C59F34([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 a1 = ctx.gpr[5];
    const u32 obj = word(rt, ctx.gpr[4] + 0x8u);
    const u32 first = word(rt, obj + 0x20u);
    put(rt, a1, first);
    const u32 second = word(rt, obj + 0x24u);
    put(rt, a1 + 0x4u, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
void func_08C5D218([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDBA20u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDBA20u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDBA20 and stores a flag (argument is nonzero) at +4.
void func_08C5D230([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDBA20u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDBA20u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB900 and stores a flag (argument is nonzero) at +4.
void func_08C5D810([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB900u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB900u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
void func_08C5D828([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB918u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB918u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB918 and stores a flag (argument is nonzero) at +4.
void func_08C5D840([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB918u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB918u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
void func_08C5DAF8([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB958u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB958u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB958 and stores a flag (argument is nonzero) at +4.
void func_08C5DB10([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB958u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB958u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
void func_08C5DB28([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB998u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB998u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB998 and stores a flag (argument is nonzero) at +4.
void func_08C5DB40([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB998u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB998u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
void func_08C5E068([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB9C8u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB9C8u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB9C8 and stores a flag (argument is nonzero) at +4.
void func_08C5E080([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB9C8u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB9C8u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
void func_08C5E098([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB9F8u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB9F8u;
    ctx.gpr[3] = flag;
}

// Sets the vtable pointer to 0x08CDB9F8 and stores a flag (argument is nonzero) at +4.
void func_08C5E0B0([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self, 0x08CDB9F8u);
    put(rt, self + 0x4u, flag);
    ctx.gpr[2] = 0x08CDB9F8u;
    ctx.gpr[3] = flag;
}

// Stores a1 at +4 of the base at a0 plus the vtable offset -0xC; returns a0.
void func_08C6FF50([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 table = word(rt, self);
    const u32 base = self + word(rt, table + 0xFFFFFFF4u);
    put(rt, base + 0x4u, a1);
    ctx.gpr[2] = self;
}

// Stores a1 at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
void func_08C6FF68([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 table = word(rt, self);
    const u32 base = self + word(rt, table + 0xFFFFFFF4u);
    put(rt, base + 0x8u, a1);
    ctx.gpr[2] = self;
}

// Links the node a0 into the list head at 0x08D025BC (a1 at +0, a2 at +4, old head at +8).
void func_08ABD1B4([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x4u, ctx.gpr[6]);
    const u32 old = word(rt, 0x08D025BCu);
    put(rt, self + 0x8u, old);
    put(rt, 0x08D025BCu, self);
    ctx.gpr[2] = old;
}

// Links the node a0 into the list head at 0x08D025B8 (a1 at +0, a2 at +4, old head at +8).
void func_08ABD1D0([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x4u, ctx.gpr[6]);
    const u32 old = word(rt, 0x08D025B8u);
    put(rt, self + 0x8u, old);
    put(rt, 0x08D025B8u, self);
    ctx.gpr[2] = old;
}

// Links the node a0 into the list head at 0x08D025B8 (a1 at +0, a2 at +4, old head at +8).
void func_08ABD1EC([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, ctx.gpr[5]);
    put(rt, self + 0x4u, ctx.gpr[6]);
    const u32 old = word(rt, 0x08D025B8u);
    put(rt, self + 0x8u, old);
    put(rt, 0x08D025B8u, self);
    ctx.gpr[2] = old;
}

// Clears the record fields and tail-calls func_08B1EB50.
void func_08B1EC74([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0xDu, 1u);
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    rt.memory().store8(self + 0xCu, 0u);
    tail_call(ctx, 0x08B1EB50u, {self});
}

// Clears the record fields and tail-calls func_08B1EB50.
void func_08B1EC90([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0xDu, 1u);
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    rt.memory().store8(self + 0xCu, 0u);
    tail_call(ctx, 0x08B1EB50u, {self});
}

// Clears the record fields and tail-calls func_08B1EB50.
void func_08B1ECAC([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0xDu, 1u);
    put(rt, self, 0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    rt.memory().store8(self + 0xCu, 0u);
    tail_call(ctx, 0x08B1EB50u, {self});
}

// Initialises the record: -1 at +0x10 and +0xC, zeroed +0, byte +4 and +8.
void func_08B2ED98([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x10u, 0xFFFFFFFFu);
    put(rt, self, 0u);
    rt.memory().store8(self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// Copies the byte at a1 to a0 when a2 == 1, else tail-calls func_08B79BAC.
void func_08C73774([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    if (a2 == 1u) {
        const u32 value = rt.memory().load8(a1);
        rt.memory().store8(self, value);
        ctx.gpr[2] = value;
        return;
    }
    tail_call(ctx, 0x08B79BACu, {self, a1, a2});
}

// Marks +4 as 1, clears +0 and tail-calls func_08A68FE4 on the sub-object at +8.
void func_08A76A74([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = self;
    rt.memory().store8(self + 0x4u, 1u);
    put(rt, self, 0u);
    tail_call(ctx, 0x08A68FE4u, {self + 0x8u, 0x08CF6ED8u});
}

// Copies the pair from a1 into a0 and tail-calls func_08C3C040 on the sub-object at +8 with a0.
void func_08AB9A74([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 first = word(rt, a1 + 0x4u);
    const u32 second = word(rt, a1);
    ctx.gpr[2] = self;
    put(rt, self + 0x4u, first);
    put(rt, self, second);
    tail_call(ctx, 0x08C3C040u, {self + 0x8u, self});
}

// Word at +0x1C of element a0 (56 bytes each) of the table at 0x08D40A3C.
void func_08AE9F58([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 table = word(rt, 0x08D40A3Cu);
    const u32 offset = ((index << 3u) - index) << 3u;
    ctx.gpr[2] = word(rt, offset + table + 0x1Cu);
    ctx.gpr[3] = offset + table;
}

// Sum of the four floats at +0, +0x14, +0x28, +0x3C.
void func_08B4DE94([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float a = float_at(rt, self);
    const float b = float_at(rt, self + 0x14u);
    const float c = float_at(rt, self + 0x28u);
    const float d = float_at(rt, self + 0x3Cu);
    ctx.fpr[0] = (a + b) + (c + d);
}

// Ors a1 into the flags at +0xC of the base at a0 plus the vtable offset -0xC; returns a0.
void func_08C70034([[maybe_unused]] Runtime &rt, [[maybe_unused]] AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 table = word(rt, self);
    const u32 base = self + word(rt, table + 0xFFFFFFF4u);
    const u32 flags = word(rt, base + 0xCu) | a1;
    put(rt, base + 0xCu, flags);
    ctx.gpr[2] = self;
    ctx.gpr[3] = flags;
}

} // namespace shape_batch_49
} // namespace gt::game

#define SHAPE49(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_49::name, gt::ReturnKind::kind)

SHAPE49(0x08B1CB6Cu, func_08B1CB6C, Word);
SHAPE49(0x08B1D51Cu, func_08B1D51C, Word);
SHAPE49(0x08B1D530u, func_08B1D530, Word);
SHAPE49(0x08B1D544u, func_08B1D544, Word);
SHAPE49(0x08B1D578u, func_08B1D578, Word);
SHAPE49(0x08B1D58Cu, func_08B1D58C, Word);
SHAPE49(0x088C978Cu, func_088C978C, Word);
SHAPE49(0x08AA3088u, func_08AA3088, Word);
SHAPE49(0x08C5564Cu, func_08C5564C, Word);
SHAPE49(0x08C59EFCu, func_08C59EFC, Word);
SHAPE49(0x08C59F14u, func_08C59F14, Word);
SHAPE49(0x08C59F34u, func_08C59F34, Word);
SHAPE49(0x08C5D218u, func_08C5D218, Word);
SHAPE49(0x08C5D230u, func_08C5D230, Word);
SHAPE49(0x08C5D810u, func_08C5D810, Word);
SHAPE49(0x08C5D828u, func_08C5D828, Word);
SHAPE49(0x08C5D840u, func_08C5D840, Word);
SHAPE49(0x08C5DAF8u, func_08C5DAF8, Word);
SHAPE49(0x08C5DB10u, func_08C5DB10, Word);
SHAPE49(0x08C5DB28u, func_08C5DB28, Word);
SHAPE49(0x08C5DB40u, func_08C5DB40, Word);
SHAPE49(0x08C5E068u, func_08C5E068, Word);
SHAPE49(0x08C5E080u, func_08C5E080, Word);
SHAPE49(0x08C5E098u, func_08C5E098, Word);
SHAPE49(0x08C5E0B0u, func_08C5E0B0, Word);
SHAPE49(0x08C6FF50u, func_08C6FF50, Word);
SHAPE49(0x08C6FF68u, func_08C6FF68, Word);
SHAPE49(0x08ABD1B4u, func_08ABD1B4, Word);
SHAPE49(0x08ABD1D0u, func_08ABD1D0, Word);
SHAPE49(0x08ABD1ECu, func_08ABD1EC, Word);
SHAPE49(0x08B1EC74u, func_08B1EC74, Word);
SHAPE49(0x08B1EC90u, func_08B1EC90, Word);
SHAPE49(0x08B1ECACu, func_08B1ECAC, Word);
SHAPE49(0x08B2ED98u, func_08B2ED98, Word);
SHAPE49(0x08C73774u, func_08C73774, Word);
SHAPE49(0x08A76A74u, func_08A76A74, Word);
SHAPE49(0x08AB9A74u, func_08AB9A74, Word);
SHAPE49(0x08AE9F58u, func_08AE9F58, Word);
SHAPE49(0x08B4DE94u, func_08B4DE94, Float);
SHAPE49(0x08C70034u, func_08C70034, Word);
