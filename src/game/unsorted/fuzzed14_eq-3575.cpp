// Main-session batch 3575: structured C from tools.disasm, for formal proof (tools.equiv); no route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3575_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A direct `jal`: afterwards v0 / v1 / f0 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Copies 0x2C bytes: two 16-byte blocks, then the three words left, stored in the order given.
void copy_blocks(Runtime &rt, u32 source, u32 target) {
    for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, target + offset, first);
        put(rt, target + offset + 4u, second);
        put(rt, target + offset + 8u, third);
        put(rt, target + offset + 0xCu, fourth);
    }
}

// Builds a shared value from sp+0x18..0x24 floats into the four slots of a new object, then assigns it to a0.
void func_089795AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 out = ctx.gpr[4];
    const u32 source = frame.at(0x14u);
    call(rt, ctx, 0x08978000u, {source});
    const u32 holder = word(rt, source);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F94u});
    call(rt, ctx, 0x089772F4u, {holder, frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u), frame.at(0x24u)});
    const u32 list = frame.at(0x28u);
    call(rt, ctx, 0x08A98C1Cu, {list, 4u});

    u32 object = word(rt, list);
    const float first = float_at(rt, frame.at(0x18u));
    u32 slot = word(rt, object + 0x14u);
    const u32 first_value = frame.at(0x10u);
    call(rt, ctx, 0x08A87EECu, {first_value}, {first});
    const u32 first_data = word(rt, first_value);
    if (slot != first_value) call(rt, ctx, 0x08A5BAD8u, {slot, first_data});
    call(rt, ctx, 0x08A5B9ECu, {first_value});

    for (u32 index = 1u; index < 4u; ++index) {
        object = word(rt, list);
        const float number = float_at(rt, frame.at(0x18u + index * 4u));
        const u32 value = frame.at(0x10u - index * 4u);
        slot = word(rt, object + 0x14u) + index * 4u;
        call(rt, ctx, 0x08A87EECu, {value}, {number});
        const u32 data = word(rt, value);
        if (slot != value) call(rt, ctx, 0x08A5BAD8u, {slot, data});
        call(rt, ctx, 0x08A5B9ECu, {value});
    }

    const u32 result = frame.at(0x00u);
    call(rt, ctx, 0x08A983E8u, {result, list});
    const u32 result_data = word(rt, result);
    if (out != result) call(rt, ctx, 0x08A5BAD8u, {out, result_data});
    call(rt, ctx, 0x08A5B9ECu, {result});
    call(rt, ctx, 0x08A5B9ECu, {list});
    call(rt, ctx, 0x08A5B9ECu, {source});
}

// Opens two resources named by templates on the stack, then builds the two objects that use them.

// Finds, under the object's lock, the first live entry whose names match the ones given; returns its id or -1.

// Walks a chain of records and appends the ones that qualify to the list at *a1.

} // namespace
} // namespace new_batch_main_3575_f14
} // namespace gt::game

#define NEW3575(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3575_f14::name, gt::ReturnKind::kind)
NEW3575(0x089795ACu, func_089795AC, Word);
