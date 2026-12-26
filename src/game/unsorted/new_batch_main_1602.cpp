// New batch (main session 1602): four functions drafted before that mismatched the original in the gate, rewritten
// from tools.disasm as structured C (the gate's finding for each one is in the batch notes). Draft batch: not yet
// verified by the differential gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1602 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result becomes v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call with the float arguments in $f12.. like the original's; v0 is the answer (the float results are not read back).
u32 call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
           std::initializer_list<float> float_arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments, float_arguments).v0;
    return ctx.gpr[2];
}
// The compiler's virtual call: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0; v0 is the answer.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    ctx.gpr[2] = call_guest(rt, ctx, function, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The 4x4 matrix 0x08B4E648 / 0x08B4E9D4 build: identity with (x, y, z, 1) in the last row.
void put_matrix(Runtime &rt, u32 at, float x, float y, float z) {
    put_float(rt, at + 0x00u, 1.0f);
    put_float(rt, at + 0x04u, 0.0f);
    put_float(rt, at + 0x08u, 0.0f);
    put_float(rt, at + 0x0Cu, 0.0f);
    put_float(rt, at + 0x10u, 0.0f);
    put_float(rt, at + 0x14u, 1.0f);
    put_float(rt, at + 0x18u, 0.0f);
    put_float(rt, at + 0x1Cu, 0.0f);
    put_float(rt, at + 0x20u, 0.0f);
    put_float(rt, at + 0x24u, 0.0f);
    put_float(rt, at + 0x28u, 1.0f);
    put_float(rt, at + 0x2Cu, 0.0f);
    put_float(rt, at + 0x30u, x);
    put_float(rt, at + 0x34u, y);
    put_float(rt, at + 0x38u, z);
    put_float(rt, at + 0x3Cu, 1.0f);
}

// 0x08A4EE1C (a0 = object, a1 = a two-word kind descriptor, a2 = a flag byte): the per-frame update of the state row at
// +0x90. The kind at info+0 picks the path; each path moves the row by a step taken from the object's own fields, calls
// the row helpers (0x08A4CEDC / 0x08A4CF24 move it and answer a status, 0x08A4E6F4 resets, 0x08A4EE08 sets its flag) and,
// on the common path, appends one 16-byte entry to the ring at +0x98 (count at +0x9C, step at +0x20/+0x24, interpolation
// factors f21/f22) before asking 0x08A4CEDC once more. v0 = the final mode test on the word at +0x58, 0 on every earlier
// return (the asm ends every one of them with `a0 = 0`).
// The 0x08A4F214 re-centre block runs when the descriptor's kind is an ASCII digit and the mode has no 0x800 bit, or when
// it is not a digit and the mode has no 0x400 bit.

} // namespace
} // namespace new_batch_main_1602
} // namespace gt::game

#define NEW1602(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1602::name, gt::ReturnKind::kind)
