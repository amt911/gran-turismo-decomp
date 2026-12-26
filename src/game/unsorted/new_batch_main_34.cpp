// New batch main 34 (draft): of the 80 addresses this batch was given, 21 are real two-instruction tail thunks and 59 are
// entries of `.sceStub.text`. All are written from `tools.disasm`; the thunks as structured C (one helper per shape).
//
// The 59 stubs (0x08C7A7F8 .. 0x08C7A9E0, 8 bytes apart) are NOT decompiled here. The ELF places them in `.sceStub.text`
// (section vaddr 0x4767F8, after `.text` ends at 0x4767DC), their words are `jr $ra; nop`, and
// recomp/generated/generated_registry.cpp registers every one of them as an HLE import (`import_142` .. `import_328`,
// `IoFileMgrForUser`, `ThreadManForUser`, ...). A decompiled body at those addresses would replace the import implementation
// instead of the two instructions, so it could never match the original run (which calls host code): the stubs stay out,
// like every other `sce*` stub.
//
// 0x08BB1534 is not written either: its whole code is `j 0x08BB1534; nop` (`tools.disasm 08BB1534:2`), a jump to itself, so
// a differential case could only hang. It stays recompiled and unregistered.
//
// The 20 thunks below end in one `j target` whose delay slot runs before the jump. Each has no frame, touches no
// callee-saved register and leaves v0 exactly as the original (the target's value), so nothing is written to it here.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_34 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// `j target; nop`: continue in the target with every argument register as it is.
void forward_all(Runtime &, AllegrexContext &ctx, u32 target) { tail_call(ctx, target, {}); }

// `j target; lw a0, offset(a0)`: the member at `offset` replaces `this` (the load is the delay slot, so it happens before
// the target runs); a1-a3 and t0-t3 are untouched.
void forward_member(Runtime &rt, AllegrexContext &ctx, u32 target, u32 offset) {
    tail_call(ctx, target, {word(rt, ctx.gpr[4] + offset)});
}

// `j target; addiu a0, a0, addend`: a0 gets the sub-object at `this + addend`, no load.
void forward_this_plus(Runtime &, AllegrexContext &ctx, u32 target, u32 addend) {
    tail_call(ctx, target, {ctx.gpr[4] + addend});
}

// `j target; addiu a0, zero, value`.
void forward_first_constant(Runtime &, AllegrexContext &ctx, u32 target, u32 value) {
    tail_call(ctx, target, {value});
}

// `j target; addu a1, zero, value` (a0 and a2-a3 as they came in).
void forward_second_constant(Runtime &, AllegrexContext &ctx, u32 target, u32 value) {
    tail_call(ctx, target, {ctx.gpr[4], value});
}

// `j target; addiu a2, zero, value` (a0-a1 as they came in).
void forward_third_constant(Runtime &, AllegrexContext &ctx, u32 target, u32 value) {
    tail_call(ctx, target, {ctx.gpr[4], ctx.gpr[5], value});
}

} // namespace
} // namespace new_batch_main_34
} // namespace gt::game

#define NEW34(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_34::name, gt::ReturnKind::kind)
