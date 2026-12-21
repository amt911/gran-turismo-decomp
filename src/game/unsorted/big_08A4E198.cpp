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

void func_08A4E198(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 cursor = frame.at(0x20u);
    const u32 length = frame.at(4u);
    put(rt, cursor, ctx.gpr[5]);

    u32 current = call(rt, ctx, kNextCode, {cursor, frame.at(0u)}).v0;
    u32 position = word(rt, frame.at(0u));
    const auto layout = [&] { return word(rt, self + 0x20u); };
    const auto flag = [&] { return rt.memory().load8(self + 0x24u); };
    const auto fail = [&] {
        ctx.gpr[2] = 0xFFFFFFFFu;
    };

    while (current != 0u) {
        u32 next = call(rt, ctx, kNextCode, {cursor, length}).v0;
        position += word(rt, length);
        put(rt, layout() + 0x70u, next);

        if (current != 0x25u && current != 0x23u) {
            // An ordinary character.
            const u32 owner = layout();
            const GuestResult glyph = call(rt, ctx, kGlyphOf, {current});
            spill_glyph(rt, frame, glyph, frame.at(0x14u), true);
            if (call(rt, ctx, kEmit, {owner, frame.at(0x14u), flag()}).v0 != 0u) { fail(); return; }
        } else if (next == 0x42u) {  // 'B'
            const GuestResult glyph = call(rt, ctx, kReadGlyph, {self, cursor});
            spill_glyph(rt, frame, glyph, frame.at(0x1Au), false);
            next = call(rt, ctx, kNextCode, {cursor, length}).v0;
            put(rt, layout() + 0x70u, next);
            position += word(rt, length);
            if (call(rt, ctx, kEmit, {layout(), frame.at(0x1Au), flag()}).v0 != 0u) { fail(); return; }
        } else if (next == 0x43u) {  // 'C'
            call(rt, ctx, kReset, {layout(), 0u, flag()});
            const u32 value = call(rt, ctx, kReadValue, {self, cursor}).v0;
            if (flag() != 0u) put(rt, layout() + 0x3Cu, value);
            next = call(rt, ctx, kNextCode, {cursor, length}).v0;
            position += word(rt, length);
            put(rt, layout() + 0x70u, next);
        } else if (next == 0x5Bu) {  // '['
            const u32 text = word(rt, cursor);
            if (rt.memory().load8(text) == 0x43u) {
                put(rt, cursor, text + 1u);
                call(rt, ctx, kReset, {layout(), 0u, flag()});
                const u32 value = call(rt, ctx, kReadValue, {self, cursor}).v0;
                if (flag() != 0u) put(rt, layout() + 0x3Cu, value);
                put(rt, cursor, word(rt, cursor) + 1u);
                next = call(rt, ctx, kNextCode, {cursor, length}).v0;
                position += 2u + word(rt, length);
                put(rt, layout() + 0x70u, next);
            } else {
                const GuestResult glyph = call(rt, ctx, kReadGlyph, {self, cursor});
                spill_glyph(rt, frame, glyph, frame.at(0x1Au), false);
                const u32 plus_one = position + 1u;
                const u32 advanced = word(rt, cursor) + 1u;
                put(rt, cursor, advanced);
                next = call(rt, ctx, kNextCode, {cursor, length}).v0;
                put(rt, layout() + 0x70u, next);
                position = plus_one + word(rt, length);
                if (call(rt, ctx, kEmit, {layout(), frame.at(0x1Au), flag()}).v0 != 0u) { fail(); return; }
            }
        } else if (next == 0x25u) {  // "%%" / "#%"
            next = call(rt, ctx, kNextCode, {cursor, length}).v0;
            put(rt, layout() + 0x70u, next);
            position += word(rt, length);
            const u32 owner = layout();
            const GuestResult glyph = call(rt, ctx, kGlyphOf, {current});
            spill_glyph(rt, frame, glyph, frame.at(0xEu), false);
            if (call(rt, ctx, kEmit, {owner, frame.at(0xEu), flag()}).v0 != 0u) { fail(); return; }
        } else {
            // The marker is an ordinary character; the next one is handled by the loop.
            const u32 owner = layout();
            const GuestResult glyph = call(rt, ctx, kGlyphOf, {current});
            spill_glyph(rt, frame, glyph, frame.at(8u), true);
            if (call(rt, ctx, kEmit, {owner, frame.at(8u), flag()}).v0 != 0u) { fail(); return; }
        }

        put(rt, frame.at(0u), word(rt, length));
        current = next;
    }
    put(rt, layout() + 0x70u, 0u);
    ctx.gpr[2] = position;
}

} // namespace
} // namespace big_08A4E198
} // namespace gt::game

#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_08A4E198::name, gt::ReturnKind::kind)
BIG(0x08A4E198u, func_08A4E198, Word);
