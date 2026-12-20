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

void func_08839A44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 result = ctx.gpr[4];
    const u32 cast = frame.at(0x20u);
    call_keep(rt, ctx, 0x08838FBCu, {cast, ctx.gpr[5]});
    const u32 self = word(rt, cast);
    if (self == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C9BBF8u});
    const u32 record = call_keep(rt, ctx, 0x08838DC4u, {self}).v0;
    call_keep(rt, ctx, 0x08A5B9ECu, {cast});
    const u32 outer = frame.at(0x24u);  // the Array of four
    const u32 inner = frame.at(0x28u);  // the Array of two, rebuilt for every pair
    call_keep(rt, ctx, 0x08A98C1Cu, {outer, 4u});
    static constexpr u32 kFirst[4] = {0x08931724u, 0x08931730u, 0x0893173Cu, 0x08931748u};
    static constexpr u32 kSecond[4] = {0x08931754u, 0x08931760u, 0x0893176Cu, 0x08931778u};
    static constexpr u32 kFirstTemp[4] = {0x1Cu, 0x14u, 0x0Cu, 0x04u};
    static constexpr u32 kSecondTemp[4] = {0x18u, 0x10u, 0x08u, 0x00u};
    for (u32 pair = 0; pair < 4u; ++pair) {
        call_keep(rt, ctx, 0x08A98C1Cu, {inner, 2u});
        store_flag(rt, ctx, word(rt, word(rt, inner) + 0x14u), frame.at(kFirstTemp[pair]), kFirst[pair], record);
        store_flag(rt, ctx, word(rt, word(rt, inner) + 0x14u) + 4u, frame.at(kSecondTemp[pair]), kSecond[pair], record);
        const u32 slot = word(rt, word(rt, outer) + 0x14u) + pair * 4u;
        if (slot != inner) call_keep(rt, ctx, 0x08A5BAD8u, {slot, word(rt, inner)});
        call_keep(rt, ctx, 0x08A5B9ECu, {inner});
    }
    if (result != outer) call_keep(rt, ctx, 0x08A5BAD8u, {result, word(rt, outer)});
    call_keep(rt, ctx, 0x08A5B9ECu, {outer});
}

} // namespace
} // namespace big_08839A44
} // namespace gt::game

GT_DECOMP(0x08839A44u, gt::game::big_08839A44::func_08839A44, gt::ReturnKind::Word);
