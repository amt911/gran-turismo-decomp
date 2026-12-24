// Big function 0x08860C80 (a0 = the engine object, a1 = slot index, a2 = optional source, a3 = mode, -1 for the
// default one): rebuilds the slot's record (0x50 bytes at engine + 0x4120 + index * 0x50) from a freshly built request
// and registers it with the engine's two managers.
//
// A request object (0x08A79AC) and two 0x30-byte parts (0x08897B8C) live on the stack; 0x08866510 fills the request from
// the record's resource pair (+0x44, +0x48), a given source is merged in (0x088A6C18). Two bytes of the request (+0x38,
// +0x39) become the record's name bytes (+4, +5) together with a selector word (+0x24): taken from the request when the
// record's flag byte (+0x18) is set, else from the table entry (0x188 bytes each, table at engine+0x3F50) the record's
// halfword +0x1E picks (then 0x0885DD1C registers that entry and clears its +0x15). The default mode rebuilds the request
// (0x088661B8), records whether the slot is usable in byte +0x1B and, with the second manager (+0x5AC)'s
// answer, may set +0x1C; other modes clear +0x1B. The request is then given its state and flag, looked up in the first
// manager (+0x5B0) and, when found, handed to the second manager (0x088D7B04): a refusal drops the lookup (0x088A23EC),
// a success stores the request's pair at +0x30/+0x34, marks +0x1A, informs the third list (0x0888A9B8, when
// 0x088DA0BC allows it) and finishes with 0x0885FAA4. v0 is 0 or the second manager's answer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08860C80 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kRequestInit = 0x088A79ACu;
constexpr u32 kRequestExit = 0x088A7548u;
constexpr u32 kPartInit = 0x08897B8Cu;
constexpr u32 kPartExit = 0x088978B4u;
constexpr u32 kFill = 0x08866510u;
constexpr u32 kMerge = 0x088A6C18u;
constexpr u32 kRegister = 0x0885DD1Cu;
constexpr u32 kRebuild = 0x088661B8u;
constexpr u32 kUsable = 0x0885F77Cu;
constexpr u32 kRequestOk = 0x088A5928u;
constexpr u32 kSetState = 0x088A5974u;
constexpr u32 kSetFlag = 0x088A5990u;
constexpr u32 kLookup = 0x088A26E0u;
constexpr u32 kDrop = 0x088A23ECu;
constexpr u32 kHand = 0x088D7B04u;
constexpr u32 kRefused = 0x088DC858u;
constexpr u32 kPair = 0x088A5EE0u;
constexpr u32 kAllows = 0x088DA0BCu;
constexpr u32 kInform = 0x0888A9B8u;
constexpr u32 kFinish = 0x0885FAA4u;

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

u32 sign8(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(value & 0xFFu))); }

} // namespace
} // namespace big_08860C80
} // namespace gt::game

#define BIG08860C80(address, name, kind) GT_DECOMP(address, gt::game::big_08860C80::name, gt::ReturnKind::kind)
