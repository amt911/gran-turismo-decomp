// 0x08C5C160: a bounded decimal-field reader of the C++ library's time parsing (std::time_get's number extractor): reads up
// to `digits` decimal characters through a stream-buffer iterator pair (a1 = {streambuf, cached char}, a2 = the end pair),
// accumulating the value in the frame; the locale facet at stream + 0x6C (0x08B64C80) widens a character through its
// virtual slot 0x20 and caches the answer in its table at +0x11D. A short or overflowing run sets error bit 4 through the
// pointer at the caller's sp+0; a full run stores the value through a3. Returns the begin iterator in v0 / v1.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C5C160 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// A nested call that leaves v0 / v1 / f0 as the callee does.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// 0x08C5C160 (a1 / a2 = begin / end stream iterators {buffer, cached char}, a3 = out value, t0 = maximum count base,
// t1 = maximum, t2 = digit count, t3 = stream state, stack word 0 = error flags): reads a bounded decimal field
// (libstdc++ time parsing); returns the begin iterator in v0 / v1.
void func_08C5C160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEof = 0xFFFFFFFFu;
    const u32 begin = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    const u32 minimum = ctx.gpr[8];
    const u32 digits = ctx.gpr[10];
    const u32 stream = ctx.gpr[11];
    const u32 errors_at = ctx.gpr[29];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0x24u), ctx.gpr[7]);
    put(rt, frame.at(0x28u), ctx.gpr[9]);
    u32 buffer = word(rt, begin);
    u32 end_buffer = word(rt, end);
    u32 cached = word(rt, begin + 4u);
    u32 end_cached = word(rt, end + 4u);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {stream + 0x6Cu});
    put(rt, frame.at(0x20u), facet);
    // The frame slots live in memory: a callee can change them, so every use re-reads them.
    auto slot_at = [&](u32 offset) -> u32 { return word(rt, frame.at(offset)); };
    s32 scale = 10;
    if (digits != 2u) scale = (digits ^ 4u) != 0u ? 1 : 1000;
    u32 index = 0u;
    u32 current = end_buffer;  // s2: the character to consume
    put(rt, frame.at(0x10u), minimum + 1u);
    put(rt, frame.at(0x14u), end_buffer);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    // The stream buffer's get area, else its virtual underflow (+0x24).
    auto peek = [&](u32 from) -> u32 {
        const u32 next = word(rt, from + 8u);
        if (next < word(rt, from + 0xCu)) return rt.memory().load8(next);
        return call_indirect(rt, ctx, word(rt, word(rt, from) + 0x24u), {from});
    };
    for (;;) {
        if (buffer == 0u) {
            current = cached;
            cached = kEof;
        } else if (cached != kEof) {
            current = cached;
        } else {
            cached = peek(buffer);
            if (cached != kEof) {
                current = cached;
            } else {
                buffer = 0u;
                current = kEof;
            }
        }
        bool end_is_eof = true;
        end_buffer = slot_at(0x14u);
        if (end_buffer != 0u) {
            if (end_cached == kEof) end_cached = peek(end_buffer);
            if (end_cached != kEof) {
                end_is_eof = end_cached + 1u == 0u;
            } else {
                end_buffer = 0u;
                put(rt, frame.at(0x14u), 0u);
            }
        }
        if ((cached == kEof) == end_is_eof) break;
        index = slot_at(0x1Cu);
        if (!(index < digits)) break;
        u32 narrow = kEof;
        if (buffer != 0u) {
            if (current == kEof) {
                current = peek(buffer);
                if (current == kEof) buffer = 0u;
            }
            if (buffer != 0u) narrow = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(current)));
        }
        const u32 slot = (narrow & 0xFFu) + slot_at(0x20u);
        u32 character = static_cast<u32>(signed_byte(rt, slot + 0x11Du));
        if (character == 0u) {
            const u32 facet_now = slot_at(0x20u);
            character = call_indirect(rt, ctx, word(rt, word(rt, facet_now) + 0x20u), {facet_now, narrow, 0x2Au});
            if (character != 0x2Au) rt.memory().store8(slot + 0x11Du, static_cast<std::uint8_t>(character));
        }
        const u32 digit = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(character)));
        if (!(((digit - 0x30u) & 0xFFu) < 10u)) break;
        const u32 value = slot_at(0x18u) * 10u + digit - 0x30u;
        put(rt, frame.at(0x18u), value);
        const u32 weighted = static_cast<u32>(scale) * value;
        if (static_cast<s32>(slot_at(0x28u)) < static_cast<s32>(weighted)) break;
        if (static_cast<s32>(static_cast<u32>(scale) + weighted) < static_cast<s32>(slot_at(0x10u))) break;
        scale = scale / 10;
        if (buffer != 0u) {
            const u32 next = word(rt, buffer + 8u);
            if (next < word(rt, buffer + 0xCu)) {
                put(rt, buffer + 8u, next + 1u);
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, buffer) + 0x28u), {buffer});
            }
            current = kEof;
        }
        put(rt, frame.at(0x1Cu), slot_at(0x1Cu) + 1u);
        cached = current;
    }
    index = slot_at(0x1Cu);
    if (digits == index) {
        put(rt, slot_at(0x24u), slot_at(0x18u));
    } else {
        const u32 errors = word(rt, errors_at);
        put(rt, errors, word(rt, errors) | 4u);
    }
    ctx.gpr[3] = current;
    ctx.gpr[2] = buffer;
}

} // namespace
} // namespace big_08C5C160
} // namespace gt::game

#define BIG08C5C160(address, name, kind) GT_DECOMP(address, gt::game::big_08C5C160::name, gt::ReturnKind::kind)
BIG08C5C160(0x08C5C160u, func_08C5C160, Word);
