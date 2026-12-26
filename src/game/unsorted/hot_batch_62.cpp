// Hot batch 62: more functions with branches or loops that the four pad routes reach (call probe as in batches 57-61). As in
// batches 60-61, each function's comment lists the branches the compared cases of the fast gate do not take (found with
// `tools.decomp_gate coverage`); those were compared against the asm by hand, reading the branch TARGET (a value set in a
// delay slot is the result only if the target does not overwrite it). Their classes aren't known yet, so they keep their
// addresses as names. Written from the asm; the generated code was only a reading aid.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_62 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kStreamFlag = 0x08D740F8u;   // word: nonzero once the object below is set up
constexpr std::uint32_t kStreamObject = 0x08D74100u; // the object whose methods 0x08C7B050 / 0x08C7B068 / 0x08C7B0A8 run

std::int32_t half_at(psprecomp::Runtime &rt, std::uint32_t address) {
    return static_cast<std::int16_t>(rt.memory().load16(address));
}

void put_half(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}

// *dest++ = *first++ for each 2-byte element of [first, last) (a null dest only advancing); v0 = dest after.
void copy_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t source = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t last = ctx.gpr[5];
    if (source != last) {
        do {
            if (destination != 0u) {
                rt.memory().store8(destination, static_cast<std::uint8_t>(rt.memory().load8(source)));
                rt.memory().store8(destination + 1u, static_cast<std::uint8_t>(rt.memory().load8(source + 1u)));
            }
            source += 2u;
            destination += 2u;
        } while (last != source);
    }
    ctx.gpr[2] = destination;
}

// The method at byte `slot` of the vtable of the object at `object`, tail-called with a0 = `argument`; v0 holds the vtable meanwhile.
void forward_to_method(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                       std::uint32_t argument) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t method = word(rt, table + slot);
    ctx.gpr[2] = table;
    ctx.gpr[25] = method;
    tail_call(ctx, method, {argument});
}

} // namespace

// func_08BD5ED8 / func_08BD5EFC / func_08BE0668 / func_08BE068C(this): the method at vtable offset 4 of the object this[3] (tail call, a0 = that
// object); returns 0 when this[3] is null.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[3] == 0 (returns 0).
void forward_member_12(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t child = word(rt, ctx.gpr[4] + 12u);
    ctx.gpr[2] = child;
    if (child == 0u) return;
    forward_to_method(rt, ctx, child, 4u, child);
}
// func_08B84270() -> 0 when the word at 0x08D740F8 is 0, else func_08C7B068(0x08D74100).
void func_08B84270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 0u;
    const std::uint32_t flag = word(rt, kStreamFlag);
    if (flag == 0u) return;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = call_guest(rt, ctx, 0x08C7B068u, {kStreamObject, flag});
}

} // namespace hot_batch_62
} // namespace gt::game

#define HOT62(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_62::name, gt::ReturnKind::kind)
// Written but not registered: every case reaches a sceSasCore import (0x08C7B050 / 0x08C7B068 / 0x08C7B0A8), which the harness cannot record
// ("not comparable" in all routes, compared 0), so the gate cannot verify them.
// HOT62(0x08B84270u, func_08B84270, Word);
