// Big function 0x0885CCDC (a0 = the owner, a1 = slot index, a2 = the source object, a3 = third, a4 = payload).
//
// The owner holds the record table at +0 (records of 392 bytes, the used count at table+4, and per slot index a
// record number at table + 4 * index + 0x1C), the service at +4 and a lock at +8. Under the lock (0x08B344E0 /
// 0x08B3457C) the slot's record number is claimed: when it is -1 and fewer than 4 records are used, the next
// record is initialised (0x0885D480 with 0x08C9F574, 0x0885DB04) and the slot stores its number; a slot still at -1
// answers 0. A record whose word +0x1C is not -1 is first released (0x08861C2C) and waited on until its state
// (0x0885E4C4) is 3 (0x2710 sleeps through 0x08B2E2B8, at most 0x16 tries). 0x0888EBE0(second, 0) and
// 0x0888EBF4(second, 0, 0) must both answer, then 0x0885DB58(record, first, made) and 0x08862150(service, slot)
// must too; a second wait (0x3EA tries) until the record's state is not 3 ends with 0x0885E68C(service, state,
// third, payload). v0 = 1 when that call was made, 0 on every other exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0885CCDC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;
constexpr u32 kRecordInit = 0x0885D480u;
constexpr u32 kRecordSetup = 0x0885DB04u;
constexpr u32 kRelease = 0x08861C2Cu;
constexpr u32 kState = 0x0885E4C4u;
constexpr u32 kSleep = 0x08B2E2B8u;
constexpr u32 kSourceFirst = 0x0888EBE0u;
constexpr u32 kSourceSecond = 0x0888EBF4u;
constexpr u32 kRecordBind = 0x0885DB58u;
constexpr u32 kSubmit = 0x08862150u;
constexpr u32 kFinish = 0x0885E68Cu;
constexpr u32 kRecordTag = 0x08C9F574u;
constexpr u32 kRecordSize = 392u;

// A guest `jal` with its argument registers set as the original sets them before it; v0 is the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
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

} // namespace
} // namespace big_0885CCDC
} // namespace gt::game

#define BIG0885CCDC(address, name, kind) GT_DECOMP(address, gt::game::big_0885CCDC::name, gt::ReturnKind::kind)
