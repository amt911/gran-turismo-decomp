// 0x08A54B50 (a0 = result holder, a1 = object, a2 = description): builds the Ref answered in a0. When the flag byte
// +0x58 of the object is set, a Buffer object (0x08A950D0) is made from the bytes at the description's data pointer
// (+0x1C, or ((+0x18)+0xC) when that is zero) and the length of the virtual method +0x120 of the description's object
// (+0x14); its virtual methods +0xDC and +0xD8 give the pieces of a new record (0x08A56018) that goes with the
// object into a wrapper (0x08A57B54) whose 0x08A56974 call runs. When the flag is clear, a new Dictionary
// (0x08A813F4) receives one entry per node of the tree at object+0x3C: a key Ref made from the node's first word,
// and a wrapper built from the node's member object, answered through the wrapper's virtual method +0xF0 and stored
// through the Dictionary's +0xA0. The 0x08A5BB7C error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call
// goes through call_keep. Returns the result holder (a0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A54B50 {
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

} // namespace
} // namespace big_08A54B50
} // namespace gt::game

