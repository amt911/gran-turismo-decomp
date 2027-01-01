// New batch 16: small functions the extra seeds made emittable, written by hand from `tools.disasm`.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in are set
// where the asm sets them (a callee may read them) and put back at the end; `v0` (or `f0` for the float ones) ends as
// the asm leaves it on every path. No names: none has evidence.
// Audits: `tools.sp_loads` reports one load the C++ models (mDomNodeList_push reloads s0 from sp + 0, the word a callee
// stored there); `tools.literal_check` needs the eight `--allow` literals listed in the batch report.
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "game_exception.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/game/structured.hpp"

#include <cstdint>

namespace gt::game {

using namespace structured;

// 0x08B643A8 (a0 = two bytes): returns 1 the first time (byte 0 is zero and byte 1 is zero, which becomes 1), 0 when
// byte 0 is set; a nonzero byte 1 means an initialization is already running: it is bumped, a four-byte exception
// object is built (0x08B61E98(4), vtable 0x08CDC0D0) and thrown (0x08B62498(object, 0x08CDC098, 0x08B64364)).
GT_FUNCTION(0x08B643A8u, func_08B643A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved callers(game, frame, {{31u, 0x0u}});  // the unwinder reads it when the throw below crosses this frame
    if (static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(u8_at(game, self)))) != 0u) {
        return 0u;
    }
    const s32 state = static_cast<s32>(static_cast<std::int8_t>(u8_at(game, self + 1u)));
    put8(game, self + 1u, static_cast<u32>(state + 1));  // the branch's delay slot
    if (state != 0) {
        const u32 object = allocate_exception(game, 4u);
        put(game, object, methods_08CDC0D0);
        leave_through(game, frame, throw_exception_address, 0x08B6441Cu, {object, data_08CDC098, 0x08B64364u});
        return 0u;
    }
    return 1u;
}

// ---- end of batch 16 bodies ----
} // namespace gt::game

// compute_projected_distance skipped: a VFPU ray/segment computation (lwl/lwr scalars into S010-S012, vhtfm4.q / vtfm4.q /
// vadd.q / vrcp.s / vscl.t / vsub.t / vdot.t / vsqrt.s) whose intermediate matrix layout the vfpu helpers cannot
// express without inventing it; not readable structured C.
// Class_08CD9188_end_at_input_end skipped: its first five instructions hand this + 0x2C to 0x08B7B34C, which reloads sp/ra from that
// block and returns through the restored ra (never to the next instruction); the remaining 24 instructions are a
// separate constructor body (no functions.tsv entry at 0x08B17118) that the recompiler's boundary swept into this unit.
