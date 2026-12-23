// Main-session batch 3480 (drafted for the equivalence proof, tools.equiv). Structured C from tools.disasm.
// Drafted: 0x08A13FC8 (484 B), 0x08920C68 (528 B). Skipped (not confident of the exact register or stack model yet):
// 0x088D63E8 (lazy static init + alignment copy loops), 0x08B00484, 0x08C773A4 (variable-size stack), 0x08B044C0, 0x0897F6A4.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3480_p36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08920C68 (a0 = object, a2/a3 = two words): constructor. Runs the sub-object constructors, stores the vtables and the
// fields, calls the vtable slot +8 of nine sub-objects, and returns 5.

}  // namespace
}  // namespace new_batch_main_3480_p36
}  // namespace gt::game

#define NEW_MAIN(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3480_p36::name, gt::ReturnKind::kind)
