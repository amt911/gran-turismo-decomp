// 0x08830350: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`; no arguments read).
// It casts `self` (0x088297A8 -> 0x088296FC, class getter 0x088292D0) into a Ref at sp+4, takes the object at
// self+0x18 (0x088294D0), its record R = *(*object + 0x5AC) and the count at R+0x59C, builds a list Ref of that
// many slots at sp+8 (0x08A98C1C) and fills slot i with a new Int Ref wrapping the entry 0x088D6294(R+4, i)
// (a table of four byte-swapped halfwords at (*(R+4))+0x40 when the byte at +0x4E is set, else i itself). The
// list is assigned to the result slot. 0x08A5BB7C is the null-object error stub (`jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08830350 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08830350(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 result_slot = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 temp_ref = frame.at(0);
    const u32 self_ref = frame.at(4);
    const u32 list_ref = frame.at(8);
    call_keep(rt, ctx, 0x088297A8u, {self_ref, holder});  // cast of self into the Ref at sp+4
    const u32 self = word(rt, self_ref);
    if (self == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 object = call_keep(rt, ctx, 0x088294D0u, {self}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {self_ref});
    const u32 record = call_keep(rt, ctx, 0x0885EDF8u, {object}).v0;
    const u32 table_owner = record + 4u;
    const s32 count = static_cast<s32>(call_keep(rt, ctx, 0x0885EC1Cu, {object}).v0);
    call_keep(rt, ctx, 0x08A98C1Cu, {list_ref, static_cast<u32>(count)});
    if (count > 0) {
        s32 i = 0;
        do {
            const u32 entry = call_keep(rt, ctx, 0x088D6294u, {table_owner, static_cast<u32>(i)}).v0;
            const u32 slot = word(rt, word(rt, list_ref) + 0x14u) + static_cast<u32>(i) * 4u;
            ++i;
            call_keep(rt, ctx, 0x08A85B1Cu, {temp_ref, entry});
            if (slot != temp_ref) call_keep(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temp_ref)});
            call_keep(rt, ctx, 0x08A5B9ECu, {temp_ref});
        } while (count != i);
    }
    if (result_slot != list_ref) call_keep(rt, ctx, 0x08A5BAD8u, {result_slot, word(rt, list_ref)});
    call_keep(rt, ctx, 0x08A5B9ECu, {list_ref});
}

} // namespace
} // namespace big_08830350
} // namespace gt::game

GT_DECOMP(0x08830350u, gt::game::big_08830350::func_08830350, gt::ReturnKind::Word);
