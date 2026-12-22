// Big function 0x088E29DC (a0 = the object to construct, a1 = its owner/argument): the constructor of the 0x784-byte
// engine object whose members are the sub-objects at +4 / +0xC (0x088D65DC), +0xC8 / +0xF0 / +0x5E8 (empty
// 0x08B28DCC), +0x158 (0x08AD04AC), +0x668.. (0x08B8ED84 string-like members), +0x6CC (0x08B28D34) and +0x718
// (0x08B1A5B4), the allocated parts at +0x14, +0x18, +0xC0 (a four-element array of 0x2F8-byte items), +0x12C /
// +0x130, +0x138..+0x140, +0x154, +0x598, +0x61C, +0x620, +0x62C, +0x634, +0x644, +0x77C and +0x780, and the
// singleton at +0x63C (0x088E3FB8) it finally hands to 0x088E537C together with a1. Every other word is zeroed
// or set to the constants the asm stores. Returns the last call's v0 (the epilogue leaves it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E29DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal` (a0 in order); v0 / v1 /
// f0 are afterwards the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

constexpr u32 kNew = 0x08B62344u;          // operator new(size)
constexpr u32 kNewArray = 0x08B6461Cu;     // operator new[](size)
constexpr u32 kMemset = 0x08B36018u;
constexpr u32 kEmptyCtor = 0x08B28DCCu;    // `j 0x08B344B0` (a member constructor that does nothing here)
constexpr u32 kStringCtor = 0x08B8ED84u;   // zeroes four words at a0

// Allocate `size` bytes and construct them with `constructor(object)`; returns the object.
u32 make(Runtime &rt, AllegrexContext &ctx, u32 size, u32 constructor) {
    const u32 object = call_set(rt, ctx, kNew, {size}).v0;
    (void)call_set(rt, ctx, constructor, {object});
    return object;
}

void construct(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const auto w = [&](u32 offset, u32 value) { put(rt, self + offset, value); };
    const auto b = [&](u32 offset, u32 value) { put_byte(rt, self + offset, value); };

    w(0x0u, owner);
    (void)call_set(rt, ctx, 0x088D65DCu, {self + 0x4u, owner});
    (void)call_set(rt, ctx, 0x088D65DCu, {self + 0xCu});
    w(0x30u, 3u);
    w(0x80u, 0u);
    w(0x88u, 0u);
    w(0x84u, 0u);
    w(0x8Cu, 0u);
    w(0x34u, 0xFFFFFFFFu);
    w(0x90u, 0u);
    w(0x94u, 0u);
    w(0xA8u, 0u);
    w(0xACu, 0u);
    w(0xA0u, 0x1Eu);
    w(0xA4u, 0u);
    w(0xB8u, 0u);
    w(0xBCu, 0u);
    b(0x25u, 1u);
    b(0x27u, 1u);
    w(0x14u, 0u);
    w(0x18u, 0u);
    for (const u32 offset : {0x1Cu, 0x1Du, 0x1Eu, 0x1Fu, 0x20u, 0x21u, 0x22u, 0x23u, 0x24u, 0x26u, 0x28u}) b(offset, 0u);
    for (const u32 offset : {0x38u, 0x3Cu, 0x40u}) w(offset, 0u);
    b(0x44u, 0u);
    b(0x45u, 0u);
    for (const u32 offset : {0x48u, 0x4Cu, 0x98u, 0xB0u, 0xC0u}) w(offset, 0u);
    w(0xC4u, 0u);
    (void)call_set(rt, ctx, kEmptyCtor, {self + 0xC8u});
    (void)call_set(rt, ctx, kEmptyCtor, {self + 0xF0u});
    for (const u32 offset : {0x118u, 0x11Cu, 0x124u, 0x128u, 0x12Cu, 0x130u, 0x134u, 0x138u, 0x13Cu, 0x140u, 0x144u,
                             0x148u, 0x14Cu, 0x150u})
        w(offset, 0u);
    w(0x154u, 0u);
    (void)call_set(rt, ctx, 0x08AD04ACu, {self + 0x158u});
    w(0x5E0u, 0x08CC4160u);
    b(0x58Cu, 1u);
    w(0x5D8u, 0x08CC4140u);
    for (const u32 offset : {0x590u, 0x594u, 0x598u, 0x59Cu, 0x5A0u, 0x5A4u, 0x5A8u, 0x5ACu, 0x5B0u}) w(offset, 0u);
    for (u32 offset = 0x5B4u; offset <= 0x5C1u; ++offset) b(offset, 0u);
    for (const u32 offset : {0x5C4u, 0x5C8u, 0x5CCu, 0x5D0u, 0x5D4u, 0x5DCu}) w(offset, 0u);
    w(0x5E4u, 0u);
    (void)call_set(rt, ctx, kEmptyCtor, {self + 0x5E8u});

    // The 0x314-byte member (0x088D29B0) at +0x610.
    const u32 member = call_set(rt, ctx, kNew, {0x314u}).v0;
    (void)call_set(rt, ctx, 0x088D29B0u, {member});
    w(0x610u, member);

    // The function-local static at 0x08D75FF0 (guard byte 0x08D75FE8): its vtable word is set once.
    constexpr u32 kGuard = 0x08D75FE8u;
    constexpr u32 kStatic = 0x08D75FF0u;
    if (static_cast<std::int8_t>(rt.memory().load8(kGuard)) == 0) {
        if (call_set(rt, ctx, 0x08B6441Cu, {kGuard}).v0 != 0u) {
            put(rt, kStatic, 0x08CC3748u);
            (void)call_set(rt, ctx, 0x08B64494u, {kGuard});
        }
    }
    w(0x614u, kStatic);
    w(0x618u, word(rt, self + 0x610u));
    w(0x648u, 0x1770u);
    w(0x61Cu, 0u);
    w(0x620u, 0u);
    b(0x624u, 0u);
    for (const u32 offset : {0x628u, 0x62Cu, 0x630u, 0x634u, 0x63Cu, 0x640u, 0x644u, 0x64Cu, 0x650u, 0x654u, 0x65Cu}) w(offset, 0u);
    w(0x664u, 0u);
    w(0x660u, 0u);
    (void)call_set(rt, ctx, kStringCtor, {self + 0x668u});
    (void)call_set(rt, ctx, kStringCtor, {self + 0x678u});
    (void)call_set(rt, ctx, kStringCtor, {self + 0x688u});
    w(0x6A0u, 0u);
    w(0x69Cu, 0u);
    w(0x698u, 0u);
    (void)call_set(rt, ctx, kStringCtor, {self + 0x6A4u});
    w(0x6C0u, 0xFFFFFFFFu);
    w(0x6C4u, 0xFFFFFFFFu);
    w(0x6B4u, 0u);
    w(0x6B8u, 0u);
    w(0x6C8u, 0u);
    (void)call_set(rt, ctx, 0x08B28D34u, {self + 0x6CCu});
    b(0x6F8u, 1u);
    for (const u32 offset : {0x704u, 0x70Cu, 0x714u, 0x700u, 0x708u, 0x710u}) w(offset, 0u);
    (void)call_set(rt, ctx, 0x08B1A5B4u, {self + 0x718u});
    w(0x77Cu, 0u);
    w(0x780u, 0u);
    w(0x14u, make(rt, ctx, 0x38u, 0x088FEA94u));
    w(0x18u, make(rt, ctx, 0x8u, 0x088FDF8Cu));

    // Four 0x2F8-byte items behind an 8-byte header holding their count.
    const u32 items_block = call_set(rt, ctx, kNewArray, {0xBE8u}).v0;
    const u32 items = items_block + 8u;
    put(rt, items_block + 4u, 4u);
    for (u32 index = 0; index < 4u; ++index) (void)call_set(rt, ctx, 0x088E90F0u, {items + index * 0x2F8u});
    w(0xC0u, items);

    const u32 block = call_set(rt, ctx, kNewArray, {0x10u}).v0;
    w(0x12Cu, block);
    const u32 table = call_set(rt, ctx, kNew, {0x120u}).v0;
    w(0x130u, table);
    (void)call_set(rt, ctx, kMemset, {table, 0u, 0x120u});

    // Three 8-byte halfword records, then the 0x20-byte one cleared with memset.
    for (const u32 offset : {0x138u, 0x140u, 0x13Cu}) {
        const u32 record = call_set(rt, ctx, kNewArray, {8u}).v0;
        w(offset, record);
        put_half(rt, record + 6u, 0u);
        put_half(rt, record + 0u, 0u);
        put_half(rt, record + 2u, 0u);
        put_half(rt, record + 4u, 0u);
    }
    const u32 flags = call_set(rt, ctx, kNewArray, {0x20u}).v0;
    w(0x598u, flags);
    (void)call_set(rt, ctx, kMemset, {flags, 0u, 0x20u});

    w(0x154u, make(rt, ctx, 0x8u, 0x088F5670u));
    {
        const u32 object = call_set(rt, ctx, kNew, {4u}).v0;
        (void)call_set(rt, ctx, 0x088D2BC0u, {object, self});
        w(0x61Cu, object);
    }
    {
        const u32 object = call_set(rt, ctx, kNew, {8u}).v0;
        (void)call_set(rt, ctx, 0x088D2A68u, {object, self, word(rt, self + 0x18u)});
        w(0x620u, object);
    }
    w(0x62Cu, make(rt, ctx, 0x15Cu, 0x088CEE6Cu));
    {
        const u32 object = call_set(rt, ctx, kNew, {0x80u}).v0;
        (void)call_set(rt, ctx, 0x088E7730u, {object});
        w(0x634u, object);
    }
    const u32 buffer = call_set(rt, ctx, kNewArray, {0x340u}).v0;
    w(0x644u, buffer);
    (void)call_set(rt, ctx, kMemset, {buffer, 0u, 0x340u});

    const u32 slots = call_set(rt, ctx, kNewArray, {0xE0u}).v0;
    w(0x77Cu, slots);
    const u32 words = call_set(rt, ctx, kNewArray, {0x20u}).v0;
    w(0x780u, words);
    for (u32 index = 0; index < 4u; ++index) {
        put(rt, word(rt, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(rt, word(rt, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }

    (void)call_set(rt, ctx, 0x08B2E314u, {2u, 0u});
    const u32 handle = call_set(rt, ctx, 0x08B2E134u, {ctx.gpr[2]}).v0;
    put(rt, frame.at(0x4u), 0x3000u);
    put(rt, frame.at(0x0u), 0u);
    (void)call_set(rt, ctx, 0x08B19F10u, {self + 0x718u, frame.at(0u), handle});
    const u32 singleton = call_set(rt, ctx, 0x088E3FB8u).v0;
    w(0x63Cu, singleton);
    (void)call_set(rt, ctx, 0x088E537Cu, {singleton, owner});
}

} // namespace

void func_088E29DC(Runtime &rt, AllegrexContext &ctx) { construct(rt, ctx); }
// func_088E29DC with other constants:
void func_088E2438(Runtime &rt, AllegrexContext &ctx) { construct(rt, ctx); }

} // namespace big_088E29DC
} // namespace gt::game

GT_DECOMP(0x088E29DCu, gt::game::big_088E29DC::func_088E29DC, gt::ReturnKind::Word);
GT_DECOMP(0x088E2438u, gt::game::big_088E29DC::func_088E2438, gt::ReturnKind::Word);
