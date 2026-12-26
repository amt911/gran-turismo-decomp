// New batch, main session 2: small leaves (recompiler-emitted, not decompiled yet), written as structured C from
// `tools.disasm` and verified by synthetic cases (the routes reach few of them). Shapes: stores through a member
// pointer word at +0, table/vtable stores, byte-swapped halfword getters, address computations, and one-argument
// tail calls (argument registers the original leaves unchanged are left to the caller's context, as `tail_call`
// does). No names: none has evidence.
// Verified by synthetic cases (v1+v2, 11 scenes): 29 functions compared, 0 mismatched, sabotage pinned 29/29; the
// candidates that never compared (35) or mismatched (1) were dropped, code and registration both.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// `wsbh`: the bytes of each halfword swap; on a 16-bit value that is a byte swap of the low half.
u32 swap_half(u32 value) { return __builtin_bswap16(static_cast<std::uint16_t>(value)); }

// A VFPU scalar register number: S<m><c><r> is m * 4 + c + r * 0x20 (include/gt/vfpu.hpp), so row r of matrix 0,
// column 0 is r * 0x20 (S000, S001, ...).
constexpr u32 vfpu_scalar(u32 row) { return row * 0x20u; }

} // namespace
} // namespace new_batch_main_2
} // namespace gt::game

#define NEWM2(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2::name, gt::ReturnKind::kind)
