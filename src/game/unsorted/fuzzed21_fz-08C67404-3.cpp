// New batch main 3583 (draft only): functions no route reaches, written from `tools.disasm` as structured C for the formal
// proof (`tools.equiv`). Calls propagate v0 / v1 / f0 as the original's `jal` leaves them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3583_f21 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
bool less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

// 0x08C51058: find in an ordered tree keyed by (flag byte, string {data, length}). a0 = tree (header at a0+4, root at
// a0+8), a1 = key {u8 flag; string at +4}; node {+8 left, +0xC right, +0x10 flag byte, +0x14 string}. v0 = the node found
// or the header. v1 is left as the last load / address the original put there.

// The comparison 0x08C28AC0 does twice: three locals constructed at sp, sp+0xC and sp+0x10, the two strings copied into the
// last two, the owner's comparator (+0x2C, virtual +0xCC) writes an object at sp, whose virtual +0x30 gives the answer.
u32 compare_strings(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 owner, u32 first, u32 second) {
    call(rt, ctx, 0x08A76AA0u, {stack});
    for (u32 slot = stack + 0x0Cu; slot != stack + 0x14u; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});
    if (stack + 0x0Cu != first) call(rt, ctx, 0x08A5BAD8u, {stack + 0x0Cu, word(rt, first)});
    if (stack + 0x10u != second) call(rt, ctx, 0x08A5BAD8u, {stack + 0x10u, word(rt, second)});
    const u32 comparator = word(rt, owner + 0x2Cu);
    if (comparator == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    call(rt, ctx, word(rt, word(rt, comparator) + 0xCCu), {comparator, stack, 2u, stack + 0x0Cu});
    const u32 answer = word(rt, stack);
    if (answer == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    const u32 result = call(rt, ctx, word(rt, word(rt, answer) + 0x30u), {answer});
    for (u32 slot = stack + 0x14u; slot != stack + 0x0Cu;) {
        slot -= 4u;
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
    call(rt, ctx, 0x08A5B9ECu, {stack});
    return result;
}

// 0x08C28AC0: unique insert in an ordered tree. a0 = tree {+0 owner of the comparator, +4 header, +8 root, +0xC leftmost},
// a1 = the key. v0/v1 = the pair {node, inserted byte} read back from the frame.

// 0x089B14F0: a0 = self, a1 = a vector of pointers, a2 = a word for 0x089AFA10. Copies the list under a lock, flags every
// object, then walks it backwards registering a per-object callback and calling its virtual +0x164.

}  // namespace
}  // namespace new_batch_main_3583_f21
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3583_f21::name, gt::ReturnKind::kind)
