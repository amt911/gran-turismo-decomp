// 0x08C5BA40: decompiled by hand from tools.disasm, repaired against the asm (see the function comment).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C5BA40 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The batch files' convention: a guest call whose result ends in v0.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that leaves v0/v1/f0 as the callee left them (a 64-bit result, a float result).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call (`lw v1, 0(object); lw v0, slot(v1); jalr v0`), keeping v0/v1/f0 as the callee
// leaves them: the callee starts with v0 = its own address, as the original's `lw v0, slot(v1)` leaves it.
GuestResult call_slot_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                           std::initializer_list<u32> arguments) {
    const u32 target = word(rt, word(rt, object) + slot);
    ctx.gpr[2] = target;
    ctx.gpr[3] = word(rt, object);  // v1 = the vtable, which a callee that does not set it hands back
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void store16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(load8(rt, address)); }
// The conversion table 0x08B64C80(source + 0x6C) answers: a per-source object with a vtable and a 256-byte cache
// of converted characters at +0x11D (0 means "not converted yet").
constexpr u32 kConversionCache = 0x11Du;
// The output stream's fields: cursor and end of its write buffer, and its vtable slots (0x08 flush, 0x20 the
// character conversion, 0x34 a single character when the buffer is full).
constexpr u32 kStreamCursor = 0x14u;
constexpr u32 kStreamBufferEnd = 0x18u;

// One character through the conversion cache: the cached answer for the byte, else the table object's virtual
// slot 0x20 (called with the signed byte and 0), cached when it answers.
s32 convert_character(Runtime &rt, AllegrexContext &ctx, u32 table, u32 raw) {
    const u32 slot = table + (raw & 0xFFu);
    const s32 cached = static_cast<std::int8_t>(load8(rt, slot + kConversionCache));
    if (cached != 0) return cached;
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, table) + 0x20u), {table, raw, 0u});
    if (answer != 0u) store8(rt, slot + kConversionCache, answer & 0xFFu);  // the whole word is tested, the low byte stored
    return static_cast<std::int8_t>(answer);
}

} // namespace
} // namespace big_08C5BA40
} // namespace gt::game

