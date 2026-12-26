// Big function 0x08C3308C (a1 = the Adhoc byte source whose word +4 is the reader, a2 = a pointer to the result Ref): reads a
// serialized dictionary. A count (four big-endian bytes, 0x08C319D8 -> 0x08AA91F8 -> 0x08C3134C through the reader's vtable
// slot 0x110) is read from the source; a fresh container object is built into the local Ref at sp+0x14 (0x08A813F4); then
// for each of the `count` entries a name string (0x08C313B4) and a value object (0x08C32AD4, a class id looked up in the type
// registry) are read, the name is wrapped into a string object (0x08A69654, a 0x18-byte object with the vtable 0x08CB6B88
// holding the string at +0x14) and the container's vtable slot 0xA0 stores (name, value). The std::string of the name is
// released after each entry (copy-on-write rep: the shared empty rep 0x08D74FD0 is left alone, a count that the decrement
// keeps positive too, otherwise 0x08B8542C frees it). Finally the container Ref is assigned to the result Ref (0x08A5BAD8)
// unless the result Ref is the local one, and the local one is released. A null reader reports an error through 0x08A5BB7C
// (0x08CB30B0) and carries on, as does a null container (0x08CB3148). Returns the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C3308C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;    // the shared empty std::string rep
constexpr u32 kEmptyStringChars = 0x08D74FDCu;  // its characters (rep + 0xC)
constexpr u32 kReaderMessage = 0x08CB30B0u;
constexpr u32 kContainerMessage = 0x08CB3148u;
constexpr u32 kNameObjectVtable = 0x08CB6B88u;

// A guest `jal`: argument registers in order, v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

}  // namespace
}  // namespace big_08C3308C
}  // namespace gt::game

