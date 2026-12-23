// 0x08A8D308 (620 bytes): an Adhoc native that inserts into the std::map at the container object's +0x24
// (its header at +0x28, node count at +0x3C). a0 = the result holder (returned as v0), a1 = the object that
// keeps the node-creation arguments (its +0x74 and +0x78 words), a2 = a Ref to the container, a3 = the key,
// t0 = the tag (8, 5, 1 or other).
//
// The original, step by step (tools/disasm, read in this order):
//   * the container is read from the Ref (null: error 0x08CB1D54); map find (0x08C2B010) on +0x24 with the
//     key gives an iterator, compared with the header (+0x28);
//   * a found entry (not the header): tag 8 goes on to the update; any other tag reads the node's value
//     (+0x14), its value's word +0x14 must be 8 (else the native returns the result holder after
//     0x08AAE214), then the update 0x08AAE5F0 runs;
//   * the absent case (and the update) copies the holder 0x08CF6ED8 to a local, then for tag 1 or 5 makes a
//     0x48-byte node (0x08A5BC20), initialises it by hand (vtable 0x08CD5618, the header's self links) and
//     inserts it through 0x08AAE204; other tags make a 0x24-byte object through 0x08AAEB30 and copy it through
//     the holder;
//   * the tail reads the container again and calls 0x08AAE678 (container, key, local), 0x08AAE214 (result,
//     local) and releases the local; v0 is the result holder.
//
// The jal delay slots run before their callees; each one that writes a register the callee reads is
// modelled before the call (the store of the node pointer into sp+4, the s1 value before 0x08AAEB30).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A8D308 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kErrorContainer = 0x08CB1D54u;  // the report text for a missing container
constexpr u32 kErrorNode = 0x08CB1D60u;       // the report text for a missing node value
constexpr u32 kReport = 0x08A5BB7Cu;          // error reporter (returns at once)
constexpr u32 kMapFind = 0x08C2B010u;         // (map, key) -> iterator
constexpr u32 kNewBlock = 0x08A5BC20u;        // (size, align) -> object
constexpr u32 kNodeInit = 0x08AAEBF0u;        // (node, container Ref, key, tag, t0, t1)
constexpr u32 kHelperInit = 0x08AAEB30u;      // (object, container Ref, key, tag, t0, t1)
constexpr u32 kInsert = 0x08AAE204u;          // (sp+0xC, sp+4)
constexpr u32 kUpdate = 0x08AAE5F0u;          // (container, key)
constexpr u32 kUpdateValue = 0x08AAE678u;     // (container, key, local)
constexpr u32 kResultPut = 0x08AAE214u;       // (result, local)
constexpr u32 kCopyHolder = 0x08A5BAB8u;      // (dest, holder value)
constexpr u32 kCopyValue = 0x08A5BAD8u;       // (dest, value)
constexpr u32 kRelease = 0x08A5B9ECu;         // (slot): releases its object
constexpr u32 kHolder = 0x08CF6ED8u;          // the Adhoc holder
constexpr u32 kNodeVtable = 0x08CD5618u;      // the new node's vtable

// A guest call the way the original makes it: the arguments go to a0-a3 / t0-t3, and v0, v1 and a1 are left as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

} // namespace

} // namespace big_08A8D308
} // namespace gt::game

#define MAIN_08A8D308(address, name, kind) GT_DECOMP(address, gt::game::big_08A8D308::name, gt::ReturnKind::kind)
