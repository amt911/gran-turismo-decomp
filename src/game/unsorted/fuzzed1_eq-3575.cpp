// Main-session batch 3575: structured C from tools.disasm, for formal proof (tools.equiv); no route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3575_f1 {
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

// Opens two resources named by templates on the stack, then builds the two objects that use them.

// Finds, under the object's lock, the first live entry whose names match the ones given; returns its id or -1.

// Walks a chain of records and appends the ones that qualify to the list at *a1.
void func_08B76638(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 list_slot = ctx.gpr[5];
    u32 record = ctx.gpr[6];
    u32 encoding = (word(rt, self + 0x10u) >> 3) & 0xFFu;
    u32 base = call(rt, ctx, 0x08B75EDCu, {encoding, self});
    if (word(rt, record) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 previous_owner = 0u;
    for (;;) {
        const u32 offset = word(rt, record + 4u);
        if (offset != 0u) {
            if ((word(rt, self + 0x10u) & 4u) != 0u) {
                const u32 owner = record + 4u - offset;
                if (previous_owner != owner) {
                    encoding = call(rt, ctx, 0x08B75F68u, {owner});
                    base = call(rt, ctx, 0x08B75EDCu, {encoding & 0xFFu, self});
                    previous_owner = owner;
                }
            }
            bool take;
            if (encoding == 0u) {
                take = word(rt, record + 8u) != 0u;
            } else {
                const u32 kind = encoding & 0xFFu;
                const u32 decoded = frame.at(0x00u);
                call(rt, ctx, 0x08B75DA0u, {kind, base, record + 8u, decoded});
                const u32 size = call(rt, ctx, 0x08B75C8Cu, {kind});
                const u32 mask = size < 4u ? (1u << ((size << 3) & 31u)) - 1u : 0xFFFFFFFFu;
                take = (word(rt, decoded) & mask) != 0u;
            }
            if (take) {
                const u32 list = word(rt, list_slot);
                if (list != 0u) {
                    const u32 count = word(rt, list + 4u);
                    const u32 at = (count << 2) + list;
                    put(rt, list + 4u, count + 1u);
                    put(rt, at + 8u, record);
                }
            }
        }
        const u32 next = word(rt, record) + record;
        const u32 more = word(rt, next + 4u);
        record = next + 4u;
        if (more == 0u) {
            ctx.gpr[2] = next;
            ctx.gpr[3] = 0u;
            return;
        }
    }
}

} // namespace
} // namespace new_batch_main_3575_f1
} // namespace gt::game

#define NEW3575(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3575_f1::name, gt::ReturnKind::kind)
NEW3575(0x08B76638u, func_08B76638, Word);
