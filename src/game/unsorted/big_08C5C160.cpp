// 0x08C5C160: a bounded decimal-field reader of the C++ library's time parsing (std::time_get's number extractor): reads up
// to `digits` decimal characters through a stream-buffer iterator pair (a1 = {streambuf, cached char}, a2 = the end pair),
// accumulating the value in the frame; the locale facet at stream + 0x6C (0x08B64C80) widens a character through its
// virtual slot 0x20 and caches the answer in its table at +0x11D. A short or overflowing run sets error bit 4 through the
// pointer at the caller's sp+0; a full run stores the value through a3. Returns the begin iterator in v0 / v1.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C5C160 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// A nested call that leaves v0 / v1 / f0 as the callee does.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace
} // namespace big_08C5C160
} // namespace gt::game

#define BIG08C5C160(address, name, kind) GT_DECOMP(address, gt::game::big_08C5C160::name, gt::ReturnKind::kind)
