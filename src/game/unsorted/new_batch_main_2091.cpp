// Main-session batch 2091: structured C from tools.disasm (draft, unverified).
// Functions skipped as too hard for this batch: 0892FDA0 (jump table in .rodata), 08A09DD0 and 08A09648 (vector insert loops),
// 08873634 (float arguments in f12), 08B8F4B0 (guard-failure path leaves v1 from the callee).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2091 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// swl/swr pair: four bytes of `value`, little-endian, at an unaligned address.
void put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) {
        put8(rt, address + i, (value >> (8u * i)) & 0xFFu);
    }
}

// Byte copy of n bytes (the swl/swr copy loops and the memcpy of the same data, in effect).
void copy_bytes(Runtime &rt, u32 source, u32 destination, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        put8(rt, destination + i, rt.memory().load8(source + i));
    }
}

// ll/sc decrement: returns the old value.
u32 atomic_decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

} // namespace

// v0 = result of the list walk; a node with a vtable at +0x2C is cleared through its virtual, then the list at +0x18 and +0x10 is released.

// Releases two nodes (vtable +0x2C, then the ll/sc refcounts at +4 and +8 with their virtuals at +8 / +0xC), then tail-calls the destructor.

// Calls a vtable slot to produce a 0x2400 record, fills it, then the 8-entry table loop; a null callback takes the same record path.

} // namespace new_batch_main_2091
} // namespace gt::game

#define NEWMAIN2091(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2091::name, gt::ReturnKind::kind)
