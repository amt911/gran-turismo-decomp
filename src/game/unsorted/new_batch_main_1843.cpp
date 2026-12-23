// New batch main 1843 (functions the extra seeds made emittable). Phase A functions, structured C from tools.disasm.
// Comparable by synthetic cases (likely): the lookup getters (a0 + a name constant, one load) and the destructor-shaped functions whose
// callees only read the object; to verify: B5A-style "call then tail call" shapes read through a0 only.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1843 {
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
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

enum class Load { Word, Half, Byte, UnsignedByte };

} // namespace
} // namespace new_batch_main_1843
} // namespace gt::game

#define NEW1843(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1843::name, gt::ReturnKind::kind)
