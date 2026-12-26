// 0x08A81C60 (a0 = this, a1 = pointer to a Ref holding a collection object): the Adhoc "add every entry" loop. When the
// collection answers vtable slot 0x90 with non-zero, slot 0xA8 fills the Ref at sp+8 with an iterator wrapper whose
// object at +0x14 has hasNext (vtable slot 8) and advance (slot 0xC). For each entry: the key Ref at that iterator's
// +4 is copied to sp+0xC (0x08A76ABC); the key object's slot 0x84 (flag 0) names it into sp+4; 0x08A818A0(this, name)
// looks it up into sp+0x10; when found, the key's slot 0x84 (flag 1) makes the value into sp and this's vtable
// slot 0xA0 is called with (found, value). 0x08A5BB7C is the null-object error stub (`jr ra`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A81C60 {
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

// A call through the vtable of `object`: lw v1, 0(object); lw v0, slot(v1); jalr v0.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                         std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    return call_keep(rt, ctx, method, arguments);
}

} // namespace
} // namespace big_08A81C60
} // namespace gt::game

