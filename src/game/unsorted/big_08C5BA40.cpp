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

// func_08C5BA40(out = a0, state = a1, source = a2, c = a3, t0, begin = t1, end = t2): the format-string scanner.
// `state` is {stream word at +0, byte at +4} (the byte is set when a 0xFF went out, and its characters are then
// skipped); every byte of [begin, end) is converted (convert_character) and written to the stream at state[0]
// (whose buffer is flushed through virtual slot 0x34 when full). '%' starts an escape handed to the stream's
// virtual slot 8 with (out, state, source, c, t0, character, 0) or, for "%E<c>" / "%O<c>", with the character
// after the letter and the letter itself. v0 = the state word at the end. This draft declares a Word return:
// the original also leaves a stack word in v1 (only its low byte is written), which no caller reads.
void func_08C5BA40(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 argument_c = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[7])));
    const u32 argument_t0 = ctx.gpr[8];
    u32 position = ctx.gpr[9];
    const u32 end = ctx.gpr[10];
    put(rt, frame.at(0x10u), word(rt, ctx.gpr[5]));
    store8(rt, frame.at(0x14u), load8(rt, ctx.gpr[5] + 4u));
    put(rt, frame.at(0x30u), argument_c);
    put(rt, frame.at(0x34u), argument_t0);
    const u32 table = call(rt, ctx, 0x08B64C80u, {source + 0x6Cu});
    // The escape goes to the stream's virtual slot 8; its v0 becomes the state word and the low byte of its v1
    // the state byte.
    const auto escape = [&](u32 character, u32 letter) {
        const GuestResult handled = call_slot_keep(rt, ctx, out, 8u,
                                                   {out, frame.at(0x10u), source, argument_c, argument_t0, character, letter});
        put(rt, frame.at(0x24u), handled.v1);
        put(rt, frame.at(0x10u), handled.v0);
        store8(rt, frame.at(0x14u), handled.v1 & 0xFFu);
        put(rt, frame.at(0x20u), handled.v0);
        put(rt, frame.at(0x08u), handled.v0);
        store8(rt, frame.at(0x0Cu), handled.v1 & 0xFFu);
    };
    while (position != end) {
        const u32 raw = static_cast<u32>(signed_byte_at(rt, position));
        if (convert_character(rt, ctx, table, raw) == 0x25) {
            // '%': the character behind it decides.
            if (position + 1u == end) break;
            const u32 letter_raw = static_cast<u32>(signed_byte_at(rt, position + 1u));
            const s32 letter = convert_character(rt, ctx, table, letter_raw);
            if (letter == 0x45 || letter == 0x4F) {
                // "%E<c>" / "%O<c>": the letter and the character after it.
                position += 2u;
                if (position == end) break;
                const u32 character_raw = static_cast<u32>(signed_byte_at(rt, position));
                escape(static_cast<u32>(convert_character(rt, ctx, table, character_raw)), static_cast<u32>(letter));
                position += 1u;
            } else {
                escape(static_cast<u32>(letter), 0u);
                position += 2u;
            }
            continue;
        }
        if (load8(rt, frame.at(0x14u)) == 0u) {
            const u32 character = load8(rt, position);
            const u32 stream = word(rt, frame.at(0x10u));
            const u32 cursor = word(rt, stream + kStreamCursor);
            if (cursor < word(rt, stream + kStreamBufferEnd)) {
                store8(rt, cursor, character);
                put(rt, stream + kStreamCursor, word(rt, stream + kStreamCursor) + 1u);  // re-read: the byte may alias it
            } else {
                // The buffer is full: the stream's slot 0x34 takes the character; -1 sets the 0xFF byte.
                const u32 flushed =
                    call_indirect(rt, ctx, word(rt, word(rt, stream) + 0x34u), {stream, character & 0xFFu});
                if (flushed == 0xFFFFFFFFu) store8(rt, frame.at(0x14u), 1u);
            }
        }
        position += 1u;
    }
    store8(rt, frame.at(0x04u), load8(rt, frame.at(0x14u)));
    ctx.gpr[2] = word(rt, frame.at(0x10u));
}

} // namespace
} // namespace big_08C5BA40
} // namespace gt::game
GT_DECOMP(0x08C5BA40u, gt::game::big_08C5BA40::func_08C5BA40, gt::ReturnKind::Word);

