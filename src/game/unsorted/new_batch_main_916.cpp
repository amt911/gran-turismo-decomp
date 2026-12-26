// New batch, main session 916: functions the extra seeds made emittable, written by hand as structured C from `tools.disasm`.
// Three real bodies (a tree walk that keeps two intrusive lists in step, the command-text tokeniser and a piecewise curve
// evaluator) and the two-instruction tail thunks around them. Draft only: the differential gate decides what lands.
// 0x08BB1534 is not here: its whole body is `j 0x08BB1534; nop` (a jump to itself), so a case could only hang.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_916 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A callee that takes its float in $f12 and answers in $f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }

// s0-s7 are callee-saved: the original keeps values in them and restores the caller's on every exit.
struct SavedCallee {
    AllegrexContext &ctx;
    std::array<u32, 8> saved;
    explicit SavedCallee(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCallee() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedCallee(const SavedCallee &) = delete;
    SavedCallee &operator=(const SavedCallee &) = delete;
};

// 0x089BB55C (a0 / a1 = two objects with a list at +0x44): for every pair of nodes (walked together through +0x18,
// then +0x54) recurses on the nodes' +0xC members; then takes the reference at 0x08CF6ED8 into the two local holders
// at sp+8 / sp+0xC and passes the second one to a1's virtual slot 0x10C (with the descriptor at 0x08CF6F30); the
// holder at sp+0xC, when non-null, has the caller (a0) copied into sp+4 (that copy's vtable slot 0x1C gets the object,
// the holder at sp+8 and the copy), and finally the holder at sp+8 is passed to another virtual slot 0xCC. Each holder
// is released (0x08A5B9EC) after use. v0 is the last release's.

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw a0, 4(a0)
// 0x0885F428: j 0x0885F3FC; lw a0, 0(a0)
// 0x08891560: j 0x088910E4; lw a0, 0(a0)
// 0x088A3710: j 0x088A5E5C; addiu a0, a0, 8
// 0x089F0AF4: j 0x08B0B8CC; addiu a0, a0, 0xC
// 0x08A8DB8C: j 0x08A8DAB4; addiu a2, zero, 5
// 0x08ACC0EC: j 0x08ACBC10; lw a0, 0(a0)
// 0x08AD096C: j 0x08B2E9F8; nop
// 0x08B19FEC: j 0x08B19FB0; lw a0, 0(a0)
// 0x08B2E2B8: j 0x08C7A988; nop  (0x08C7A988 is a `.sceStub.text` entry, ThreadManForUser import 0xCEADEB47)
// 0x08B2EFF0: j 0x08B599E0; addiu a0, zero, 1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j 0x08C7A928; nop  (0x08C7A928 is a `.sceStub.text` entry, SysMemUserForUser import 0xF919F628)
// 0x08BBFF7C: j 0x08BBFE68; addiu a0, a0, 0x98
// 0x08C501D8: j 0x08C50034; nop
// 0x0885E83C: lw v0, 0(a0); j 0x088D80D4; lw a0, 0x5AC(v0)
// 0x0886A020: lw a0, 4(a0); j 0x0886B9A4; addiu a0, a0, 0x4238
// 0x08892468: lw a0, 0(a0); j 0x088921E0; addiu t2, zero, 1
// 0x089B17AC: addiu a2, a0, 0x18; j 0x089B14F0; addiu a1, a0, 0x30
// 0x08ABFA0C: addu a1, a0, zero; j 0x08B1FA64; lw a0, 0xC(a0)
// 0x08ABFE64: addu a1, a0, zero; j 0x08ABFDD0; lw a0, 0xC(a0)
// 0x08AC0B5C: lui a0, 2; j 0x08B0E234; addiu a0, a0, 0x3680 (the relocated 0x08CFFB80)
// 0x08AD0830: lui a0, 9; j 0x08B3252C; addiu a0, a0, -0x3390 (the relocated 0x08D69170)
// 0x08B0DF0C: addu a1, a0, zero; j 0x08B10C74; lw a0, 0x38(a0)
// 0x08B2E224: lw a0, 0(a0); j 0x08C7A9D8; addu a1, zero, zero  (the target is a `.sceStub.text` import entry)

} // namespace
} // namespace new_batch_main_916
} // namespace gt::game

#define NEW916(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_916::name, gt::ReturnKind::kind)
