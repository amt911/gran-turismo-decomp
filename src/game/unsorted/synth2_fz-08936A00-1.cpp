// Main-session batch 3579: functions no game route reaches, drafted from tools.disasm to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3579_s2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The empty string representation: a string whose header (data - 12) is this one is never released.
constexpr u32 kEmptyRep = 0x08D74FD0u;

// Drops one reference of the string whose characters are at `data`; the last one frees it (`scratch` is an unused local).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 12u;
    if (rep != kEmptyRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
}


// A debug dump of `count` records of 0x70 bytes: the pairwise sums for matching ids, then one value per record.

// Reads up to nine values from a stream and stores them, transposed, into the 3x3 matrix at *(self + 0xC).

} // namespace
} // namespace new_batch_main_3579_s2
} // namespace gt::game

#define NEWMAIN3579(address, name) GT_DECOMP(address, gt::game::new_batch_main_3579_s2::name, gt::ReturnKind::Word)
