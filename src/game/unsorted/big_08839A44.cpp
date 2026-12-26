// 0x08839A44 (a0 = result holder, a1 = pointer to the Ref holding `self`): an Adhoc native that answers an Array of four
// Arrays of two Booleans. `self` is cast to its class (0x08838FBC -> 0x08838F10: the class getter 0x08838D64, a
// failed cast leaves the null Ref and sends the error 0x08A5BB7C), its object at +0x14 gives eight flag bytes through
// the accessors 0x08931724..0x08931778 (the byte at +0x95..+0x9C of the record at +4 of that object), and every flag
// becomes a Boolean value object (0x08A85B1C) stored into the slot of the new Array (0x08A98C1C). The 0x08A5BB7C
// error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08839A44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Builds a Boolean from the flag `accessor` reads off `record`, assigns it to `element` (unless that is the temporary
// itself) and releases the temporary.
void store_flag(Runtime &rt, AllegrexContext &ctx, u32 element, u32 temporary, u32 accessor, u32 record) {
    const u32 flag = call_keep(rt, ctx, accessor, {record}).v0;
    call_keep(rt, ctx, 0x08A85B1Cu, {temporary, flag});
    if (element != temporary) call_keep(rt, ctx, 0x08A5BAD8u, {element, word(rt, temporary)});
    call_keep(rt, ctx, 0x08A5B9ECu, {temporary});
}

} // namespace
} // namespace big_08839A44
} // namespace gt::game

