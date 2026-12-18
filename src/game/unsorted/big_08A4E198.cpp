// Big function 0x08A4E198 (a0 = the text object, a1 = the text: a pointer to its bytes). The walker of a text with
// control sequences, written from the asm (the fuzzer drafts of this function held only a comment).
//
// The stream pointer lives in the caller's frame (a slot passed to 0x08A4DF6C, which decodes one UTF-8-like character,
// advances the pointer and answers how many bytes it consumed). The character in hand (s0) is looked at together with
// the next one (s1, which is also stored at word(self + 0x20) + 0x70 for the writers):
//   * a character that is neither '%' nor '#' is looked up with 0x08A4F5C0 (answers a 6-byte glyph record in v0 / v1)
//     and written with 0x08A4F3CC(word(self + 0x20), record, byte(self + 0x24));
//   * '%' or '#' followed by '%' writes the first character the same way; followed by 'B' reads three decimal digits
//     (0x08A4E01C), writes that record and reads the next character; followed by 'C' runs the layout 0x08A4E6F4, reads
//     eight hex digits (0x08A4DFB4, stored at +0x3C of the object when byte(self + 0x24) is set) and goes on; followed
//     by '[' it does the same for "[C" + hex + one skipped character (2 more bytes counted) and otherwise reads three
//     digits, skips one character and writes that record; any other character writes the first one;
//   * a writer that answers non-zero ends the walk with -1; the walk ends at the first zero character (word +0x70 = 0)
//     and answers the number of bytes consumed.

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
using s32 = std::int32_t;

constexpr u32 kDecodeChar = 0x08A4DF6Cu;   // (stream slot, length out) -> the character
constexpr u32 kHexColor = 0x08A4DFB4u;     // (self, stream slot) -> 8 hex digits
constexpr u32 kDecimal3 = 0x08A4E01Cu;     // (self, stream slot) -> 3 decimal digits, v1 = 2
constexpr u32 kLayout = 0x08A4E6F4u;       // (object, 0, byte)
constexpr u32 kWriter = 0x08A4F3CCu;       // (object, record, byte) -> non-zero on failure
constexpr u32 kGlyph = 0x08A4F5C0u;        // (character) -> v0, v1 = the 6-byte record

// Stores the 6-byte record the original builds from a callee's v0 / v1: the word as swl / swr (unaligned) and the half.
void store_record(Runtime &rt, u32 at, u32 v0, u32 v1) {
    for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(at + i, static_cast<std::uint8_t>(v0 >> (8u * i)));
    rt.memory().store16(at + 4u, static_cast<std::uint16_t>(v1));
}

} // namespace

void func_08A4E198(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 stream = frame.at(0x20u);
    const u32 first_len = frame.at(0u);
    const u32 next_len = frame.at(4u);
    put(rt, stream, ctx.gpr[5]);
    u32 current = call_guest(rt, ctx, kDecodeChar, {stream, first_len});
    s32 total = static_cast<s32>(word(rt, first_len));
    auto finish = [&](s32 value) { ctx.gpr[2] = static_cast<u32>(value); };
    if (current == 0u) {
        put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
        finish(total);
        return;
    }
    for (;;) {
        u32 following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
        total += static_cast<s32>(word(rt, next_len));
        put(rt, word(rt, self + 0x20u) + 0x70u, following);
        // Writes `record` (built from the glyph of `character`) with the writer; true when the walk must end with -1.
        const auto emit = [&](u32 character, u32 record) {
            const u32 object = word(rt, self + 0x20u);
            const GuestResult glyph = call_guest(rt, ctx, kGlyph, {character}, {});
            store_record(rt, record, glyph.v0, glyph.v1);
            return call_guest(rt, ctx, kWriter, {object, record, rt.memory().load8(self + 0x24u)}) != 0u;
        };
        if (current != 0x25u && current != 0x23u) {
            if (emit(current, frame.at(0x14u))) { finish(-1); return; }
        } else if (following == 0x25u) {
            following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
            total += static_cast<s32>(word(rt, next_len));
            put(rt, word(rt, self + 0x20u) + 0x70u, following);
            if (emit(current, frame.at(0xEu))) { finish(-1); return; }
        } else if (following == 0x42u) {
            const GuestResult digits = call_guest(rt, ctx, kDecimal3, {self, stream}, {});
            store_record(rt, frame.at(0x1Au), digits.v0, digits.v1);
            following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
            put(rt, word(rt, self + 0x20u) + 0x70u, following);
            total += static_cast<s32>(word(rt, next_len));
            if (call_guest(rt, ctx, kWriter, {word(rt, self + 0x20u), frame.at(0x1Au), rt.memory().load8(self + 0x24u)}) != 0u) {
                finish(-1);
                return;
            }
        } else if (following == 0x43u) {
            call_guest(rt, ctx, kLayout, {word(rt, self + 0x20u), 0u, rt.memory().load8(self + 0x24u)});
            const u32 color = call_guest(rt, ctx, kHexColor, {self, stream});
            if (rt.memory().load8(self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, color);
            following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
            total += static_cast<s32>(word(rt, next_len));
            put(rt, word(rt, self + 0x20u) + 0x70u, following);
        } else if (following == 0x5Bu) {
            const u32 text = word(rt, stream);
            if (rt.memory().load8(text) == 0x43u) {
                put(rt, stream, text + 1u);
                call_guest(rt, ctx, kLayout, {word(rt, self + 0x20u), 0u, rt.memory().load8(self + 0x24u)});
                const u32 color = call_guest(rt, ctx, kHexColor, {self, stream});
                if (rt.memory().load8(self + 0x24u) != 0u) put(rt, word(rt, self + 0x20u) + 0x3Cu, color);
                put(rt, stream, word(rt, stream) + 1u);
                following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
                total += 2 + static_cast<s32>(word(rt, next_len));
                put(rt, word(rt, self + 0x20u) + 0x70u, following);
            } else {
                const GuestResult digits = call_guest(rt, ctx, kDecimal3, {self, stream}, {});
                store_record(rt, frame.at(0x1Au), digits.v0, digits.v1);
                const s32 counted = total + 1;
                put(rt, stream, word(rt, stream) + 1u);
                following = call_guest(rt, ctx, kDecodeChar, {stream, next_len});
                put(rt, word(rt, self + 0x20u) + 0x70u, following);
                total = counted + static_cast<s32>(word(rt, next_len));
                if (call_guest(rt, ctx, kWriter, {word(rt, self + 0x20u), frame.at(0x1Au), rt.memory().load8(self + 0x24u)}) != 0u) {
                    finish(-1);
                    return;
                }
            }
        } else {
            if (emit(current, frame.at(8u))) { finish(-1); return; }
        }
        put(rt, first_len, word(rt, next_len));
        current = following;
        if (following == 0u) break;
    }
    put(rt, word(rt, self + 0x20u) + 0x70u, 0u);
    finish(total);
}

} // namespace big_08A4E198
} // namespace gt::game

GT_DECOMP(0x08A4E198u, gt::game::big_08A4E198::func_08A4E198, gt::ReturnKind::Word);
