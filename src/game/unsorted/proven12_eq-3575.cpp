// Main-session batch 3575: structured C from tools.disasm, for formal proof (tools.equiv); no route reaches them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3575_p12 {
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
void func_08A50400(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 error = frame.at(0x00u);
    const u32 first_request = frame.at(0x04u);
    const u32 second_request = frame.at(0x30u);

    constexpr u32 kFirstTemplate = 0x08CDF72Cu;
    copy_blocks(rt, kFirstTemplate, first_request);
    const u32 tail8 = word(rt, kFirstTemplate + 0x28u);
    const u32 tail0 = word(rt, kFirstTemplate + 0x20u);
    const u32 tail4 = word(rt, kFirstTemplate + 0x24u);
    put(rt, first_request + 0x28u, tail8);
    put(rt, first_request + 0x20u, tail0);
    put(rt, first_request + 0x24u, tail4);
    put(rt, first_request, self);

    constexpr u32 kSecondTemplate = 0x08CDF700u;
    copy_blocks(rt, kSecondTemplate, second_request);
    const u32 last0 = word(rt, kSecondTemplate + 0x20u);
    const u32 last8 = word(rt, kSecondTemplate + 0x28u);
    const u32 last4 = word(rt, kSecondTemplate + 0x24u);
    put(rt, second_request + 0x20u, last0);
    put(rt, second_request + 0x28u, last8);
    put(rt, second_request + 0x24u, last4);
    put(rt, second_request, self);

    const u32 first_handle = call(rt, ctx, 0x08C7AC98u, {first_request, error});
    u32 status = word(rt, error);
    put(rt, self, first_handle);
    if (status != 0u) {
        ctx.gpr[3] = status;
        return;
    }
    const u32 second_handle = call(rt, ctx, 0x08C7AC98u, {second_request, error});
    status = word(rt, error);
    put(rt, self + 4u, second_handle);
    if (status != 0u) {
        ctx.gpr[3] = status;
        return;
    }
    call(rt, ctx, 0x08A4F4D8u);
    u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08A4FD08u, {object, 0x08CAF384u});
    put(rt, self + 8u, object);
    if (object != 0u) {
        if (call(rt, ctx, 0x08A4FB80u, {object, word(rt, self), 0u}) != 0u) {
            const u32 target = word(rt, self + 8u);
            const u32 handle = word(rt, self);
            call(rt, ctx, 0x08A4FA18u, {target, handle, 0u});
        }
    }
    object = call(rt, ctx, 0x08B62344u, {0x60u});
    call(rt, ctx, 0x08A50EC0u, {object});
    put(rt, self + 0xCu, object);
    if (object != 0u) call(rt, ctx, 0x08A511E0u, {object, word(rt, self + 4u)});
}

// Finds, under the object's lock, the first live entry whose names match the ones given; returns its id or -1.

// Walks a chain of records and appends the ones that qualify to the list at *a1.

} // namespace
} // namespace new_batch_main_3575_p12
} // namespace gt::game

#define NEW3575(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3575_p12::name, gt::ReturnKind::kind)
NEW3575(0x08A50400u, func_08A50400, Word);
