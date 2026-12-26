// 0x08A4E198 (a0 = self, a1 = text): the text-layout scanner. It reads UTF-style characters from the cursor held at
// frame + 0x20 (0x08A4DF6C(cursor, &length) answers the code and the byte count), adds each count to the running
// position (the answer) and emits glyph records to self->layout (the object at self + 0x20) through 0x08A4F3CC.
// Written from `tools/disasm` as structured C (b74; an earlier register-level draft answered 0x19 where the original
// answered 0x1A on a real route).
//
//   * an ordinary character: 0x08A4F5C0(code) answers a 6-byte glyph (v0 word + the low half of v1), which goes to
//     the layout; a non-zero answer of 0x08A4F3CC ends the scan with -1.
//   * '%' or '#' followed by: '%' (the glyph of the marker itself), 'B' (a glyph from 0x08A4E01C), 'C' (0x08A4E6F4
//     resets, 0x08A4DFB4 reads a value into layout + 0x3C), '[' (a bracket: "[C" takes the value form, anything else
//     a glyph from 0x08A4E01C and skips one more character), anything else (the marker's own glyph, the next
//     character is handled by the loop).
//   * layout + 0x70 always holds the character that is about to be handled; it is zeroed when the text ends.
//   * The glyph records are also copied to the dead stack slots the original uses (frame + 0x30 / 0x34 hold the answer
//     as v0 / v1 halves; the records sit at +0x14, +0x1A, +0xE and +0x8): written as the original writes them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A4E198 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNextCode = 0x08A4DF6Cu;   // (cursor, &length) -> code
constexpr u32 kReadValue = 0x08A4DFB4u;  // (self, cursor) -> value
constexpr u32 kReadGlyph = 0x08A4E01Cu;  // (self, cursor) -> glyph (v0, v1)
constexpr u32 kReset = 0x08A4E6F4u;      // (layout, 0, flag)
constexpr u32 kGlyphOf = 0x08A4F5C0u;    // (code) -> glyph (v0, v1)
constexpr u32 kEmit = 0x08A4F3CCu;       // (layout, &glyph, flag) -> failure

GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 byte = 0u; byte < 4u; ++byte) rt.memory().store8(address + byte, static_cast<std::uint8_t>(value >> (8u * byte)));
}

// The glyph answer as the original spills it: word v0 and half v1 at frame + 0x30 / 0x34, then the 6-byte record.
void spill_glyph(Runtime &rt, const GuestFrame &frame, const GuestResult &glyph, u32 record, bool aligned) {
    put(rt, frame.at(0x30u), glyph.v0);
    rt.memory().store16(frame.at(0x34u), static_cast<std::uint16_t>(glyph.v1));
    if (aligned) put(rt, record, glyph.v0); else put_unaligned(rt, record, glyph.v0);
    rt.memory().store16(record + 4u, static_cast<std::uint16_t>(glyph.v1));
}

} // namespace
} // namespace big_08A4E198
} // namespace gt::game

#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_08A4E198::name, gt::ReturnKind::kind)
