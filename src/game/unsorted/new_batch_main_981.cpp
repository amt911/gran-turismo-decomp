// New batch main-session 981: functions the earlier batches skipped or that mismatched the original in the gate.
// Structured C from tools.disasm; every body follows its listing exit by exit (v0 included).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_981 {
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
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
void put16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}

// 0x08B0029C (self = a0, a1 = a record, a2 = three floats, a3 = four floats, t0 = three floats or 0, t1 = three floats or
// 0, t2/t3 = flag bytes, three stack words at the caller's sp +0/+4/+8): stores a3's four floats at self, a2's three at
// self + 0x20, t0's three at self + 0x38 (zeroed when t0 is 0), clears the blocks at self + 0x80 and +0x8C, builds the flags
// halfword at +0xE2 as t2 | (t3 ? 0x10 : 0) | (stack byte +0 ? 0x20 : 0) | (stack byte +8 ? 0 : 0x80), keeps the record at
// +0xD8, the low half of stack word +4 at +0xE0 and -1 at +0xD0 / +0xEA / +0xEC; then the setup calls run and +0xE6 = 0x7FFF.

// 0x08C55DF0 (out = a0, text = a1, flag = a2): clears the byte at out, resolves the record at text + word(word(text) - 0xC);
// with the flag clear and the record's word +0xC holding 0x1000 it walks the character run of the record's +0x78 state (cursor
// at +8 while below +0xC, else virtual slot 0x24 to peek and 0x28 to consume) and tests bit 8 of each character through the
// table at the record's +0x7C; the flags step then ends in the tail call 0x08C54CFC with the record's +0x14 word, or answers 1.

// 0x08B5A018 (self = a0, count = a1): the first-fit block list of self +0x200 / +0x204; when the free bytes at +0x208 are
// enough the found block is split out through 0x08B59BC0 / 0x08B59D6C, otherwise the largest free run is recomputed over the
// list at +0x206 and a block taken from it. v0 = the block index (0xFF when none).

// 0x08A4D0E8 (self = a0, text = a1, holder = a2, lines = a3, flag = t0 & 0xFF, second = t1 & 0xFF, f12): splits the text at
// '\n' / NUL, copies each piece into a stack buffer, runs 0x08A4CFCC on it (twice when `second` is clear), keeps the running
// maxima at +0x28 / +0x34 and the value at +0x28 selected by the flags at +0x58, then 0x08A4CF24. v0 = lines.

} // namespace
} // namespace new_batch_main_981
} // namespace gt::game

#define NEW981(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_981::name, gt::ReturnKind::kind)
