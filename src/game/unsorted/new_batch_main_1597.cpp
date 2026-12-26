// New batch (main session 1597): drafts from tools.disasm, structured C. Not gate-verified yet.
// Every function keeps the input shapes listed in gt-ops/shapes/shapes_main1597.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1597 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s64 = std::int64_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void store16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// A `lw v1, 0(self); lw v0, slot(v1); jalr v0` call: v0 holds the target, v1 the vtable.
u32 call_vtable_slot(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot) {
    const u32 vtable = word(rt, self);
    return call_indirect(rt, ctx, word(rt, vtable + slot), {self});
}

// (value << 12) / 127 with the original's magic sequence: hi(x * 0x81020409) + x, >> 6, minus the sign.
s32 scaled_coord(u32 value) {
    const s32 shifted = static_cast<s32>(value << 12);
    const s64 product = static_cast<s64>(shifted) * static_cast<s64>(static_cast<s32>(0x81020409u));
    const s32 high = static_cast<s32>(product >> 32);
    const s32 sum = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(shifted));
    return (sum >> 6) - (shifted >> 31);
}

// 0x088845A0: destructor — three slots at +0x40, two arrays of subobjects, then the intrusive pointer at +0x50.

// 0x0890B7AC: destructor — one intrusive pointer at +0x100, five owned members at +0x28..+0x8, then +0x4.
void func_0890B7AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 result = call(rt, ctx, 0x0890B3D0u, {self});
    const u32 owner = word(rt, self + 0x100u);
    if (owner != 0u) {
        const u32 first = word(rt, owner + 4u);
        put(rt, owner + 4u, first - 1u);
        if (first != 1u) {
            result = 1u;
        } else {
            result = call_vtable_slot(rt, ctx, owner, 8u);
            const u32 second = word(rt, owner + 8u);
            put(rt, owner + 8u, second - 1u);
            result = (second != 1u) ? 1u : call_vtable_slot(rt, ctx, owner, 0xCu);
        }
    }
    // Each element is destroyed through vtable slot 0 with a1 = the member word it came from.
    const u32 offsets[] = {0x28u, 0x20u, 0x18u, 0x10u, 0x8u};
    for (const u32 offset : offsets) {
        const u32 element = word(rt, self + offset + 4u);
        if (element != 0u) {
            result = call_indirect(rt, ctx, word(rt, word(rt, element)), {element, word(rt, self + offset)});
            put(rt, self + offset + 4u, 0u);
            put(rt, self + offset, 0u);
        }
    }
    const u32 last = word(rt, self + 4u);
    if (last != 0u) {
        result = call_indirect(rt, ctx, word(rt, word(rt, last)), {last, word(rt, self)});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
    ctx.gpr[2] = result;
}

// 0x08A755B4: constructor — vtable, two temporary strings, the member at +0x14 and the tail object at +0x18.

// 0x089773D0: bump the four counters selected by the bit mask, decay the others, then hand a direction to 0x089AAA94.

// 0x089AA038: intersect two rectangles (the second one from 0x089A8B98), write the result through a1 and answer
// whether it has an area.

// 0x08987DC0 / 0x08988708 / 0x08988898: compare a temporary built from the member at +4 with one built from the
// second argument; when they match, parse the third and store it through word(self+0xC) (a byte, or a 64-bit value).
u32 parse_member(Runtime &rt, AllegrexContext &ctx, u32 self, u32 source, u32 parser, bool wide) {
    GuestFrame frame(ctx, 0x40u);
    u32 result = 0u;
    call(rt, ctx, 0x08B88F44u, {frame.at(8), self + 4u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4), 0x08CA3960u, frame.at(3)});
    const u32 left = word(rt, frame.at(8));
    const u32 right = word(rt, frame.at(4));
    const u32 left_length = word(rt, left - 0xCu);
    const u32 right_length = word(rt, right - 0xCu);
    put(rt, frame.at(0xCu), left_length);
    put(rt, frame.at(0x10u), right_length);
    const u32 shortest = (right_length < left_length) ? right_length : left_length;
    result = call(rt, ctx, 0x08B36170u, {left, right, shortest});
    u32 difference = left_length - right_length;
    if (result != 0u) difference = result;
    const u32 right_header = right - 0xCu;
    if (right_header != 0x08D74FD0u) {
        result = call(rt, ctx, 0x08B60804u, {right - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(result) <= 0) result = call(rt, ctx, 0x08B8542Cu, {right_header, frame.at(2)});
    }
    const u32 left_header = left - 0xCu;
    if (left_header != 0x08D74FD0u) {
        result = call(rt, ctx, 0x08B60804u, {left - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(result) <= 0) result = call(rt, ctx, 0x08B8542Cu, {left_header, frame.at(1)});
    }
    if (difference == 0u) {
        put(rt, frame.at(0x14u), 0x08D74FDCu);
        GuestResult stream = call_full(rt, ctx, 0x08987A74u, {source, frame.at(0x14u)});
        stream = call_full(rt, ctx, 0x08987A74u, {source, frame.at(0x14u)});
        if (stream.v0 == 0x101u) {
            const u32 target = word(rt, self + 0xCu);
            ctx.gpr[2] = stream.v0;
            ctx.gpr[3] = stream.v1;
            const GuestResult parsed = call_full(rt, ctx, parser, {word(rt, frame.at(0x14u))});
            if (wide) {
                put(rt, target, parsed.v0);
                put(rt, target + 4u, parsed.v1);
            } else {
                store8(rt, target, parsed.v0);
            }
        }
        result = call(rt, ctx, 0x0898682Cu, {source, 1u});
        const u32 block = word(rt, frame.at(0x14u));
        const u32 header = block - 0xCu;
        if (header != 0x08D74FD0u) {
            result = call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(result) <= 0) result = call(rt, ctx, 0x08B8542Cu, {header, frame.at(0)});
        }
    }
    ctx.gpr[2] = result;
    return result;
}

void func_08987DC0(Runtime &rt, AllegrexContext &ctx) { parse_member(rt, ctx, ctx.gpr[4], ctx.gpr[5], 0x08985D14u, false); }
void func_08988708(Runtime &rt, AllegrexContext &ctx) { parse_member(rt, ctx, ctx.gpr[4], ctx.gpr[5], 0x08985DBCu, true); }
void func_08988898(Runtime &rt, AllegrexContext &ctx) { parse_member(rt, ctx, ctx.gpr[4], ctx.gpr[5], 0x08985DC8u, true); }

// 0x08A8EA78: destructor — two temporary strings, the pointer at +0x74, and the members at +0x54..+0x14.

// 0x089313D0: look the record up (id 0x29), copy its five floats and six fields through a1, answer 1 on success.
void func_089313D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const GuestResult opened = call_full(rt, ctx, 0x08930074u, {0x29u, argument});
    u32 result = 0u;
    if (opened.v0 != 0xFFFFFFFFu || opened.v1 != 0xFFFFFFFFu) {
        const u32 context = call(rt, ctx, 0x089363FCu, {});
        const u32 found = call(rt, ctx, 0x08936584u,
                               {context, opened.a1, opened.v0, opened.v1, frame.at(0)});
        if (found != 0u) {
            const u32 record = word(rt, frame.at(0));
            put_float(rt, out + 4u, float_at(rt, frame.at(4)));
            put_float(rt, out + 8u, float_at(rt, frame.at(8)));
            put_float(rt, out + 0xCu, float_at(rt, frame.at(0xCu)));
            put_float(rt, out + 0x10u, float_at(rt, frame.at(0x10u)));
            put_float(rt, out + 0x14u, float_at(rt, frame.at(0x14u)));
            put(rt, out, record);
            for (u32 i = 0; i < 6u; ++i) {
                const u32 current = call(rt, ctx, 0x089363FCu, {});
                const u32 converted = call(rt, ctx, 0x08937D90u,
                                           {word(rt, current + 0x1ECu), word(rt, frame.at(0x18u + 4u * i))});
                call(rt, ctx, 0x08B7BB6Cu, {out + 0x18u + 8u * i, converted});
            }
            const u32 half = rt.memory().load16(frame.at(0x34u));
            const u32 byte36 = rt.memory().load8(frame.at(0x36u));
            const u32 byte37 = rt.memory().load8(frame.at(0x37u));
            const u32 byte38 = rt.memory().load8(frame.at(0x38u));
            const u32 byte39 = rt.memory().load8(frame.at(0x39u));
            const u32 byte3A = rt.memory().load8(frame.at(0x3Au));
            store16(rt, out + 0x4Eu, half);
            store8(rt, out + 0x48u, byte36);
            store8(rt, out + 0x49u, byte37);
            store8(rt, out + 0x4Au, byte38);
            store8(rt, out + 0x4Bu, byte39);
            store8(rt, out + 0x4Cu, byte3A);
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

// 0x089614D8: reset the shared pointer chain and re-init; always ends by handing the member at +0x18 to 0x08B3457C.

} // namespace
} // namespace new_batch_main_1597
} // namespace gt::game

#define NEW1597(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1597::name, gt::ReturnKind::kind)
NEW1597(0x0890B7ACu, func_0890B7AC, Word);
NEW1597(0x08987DC0u, func_08987DC0, Word);
NEW1597(0x08988708u, func_08988708, Word);
NEW1597(0x08988898u, func_08988898, Word);
NEW1597(0x089313D0u, func_089313D0, Word);
