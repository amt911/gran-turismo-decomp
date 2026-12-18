// 0x08B5FB4C: decompiled by hand from tools.disasm, repaired against the asm (see the function comment).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B5FB4C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee left, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}

[[nodiscard]] u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[nodiscard]] s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
[[nodiscard]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

inline float fbits(u32 bits) { return std::bit_cast<float>(bits); }
inline u32 bits_of(float value) { return std::bit_cast<u32>(value); }
// The Allegrex pair lock at 0x08B344E0 / unlock at 0x08B3457C several of these wrap their body in.
constexpr u32 kLock = 0x08B344E0u;
constexpr u32 kUnlock = 0x08B3457Cu;

// `lw v0, slot(vtable); jalr v0` on `object`: v0 = the target at the callee's entry, then the callee's v0.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 function = word(rt, word(rt, object) + slot);
    return call_indirect(rt, ctx, function, arguments);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B5FB4C (a0 = stream, a1 = buffer, a2 = size, a3 = delimiter as a signed char): istream::getline. The sentry at
// 0x08C55FDC(&sentry, stream, 1) decides; without it the buffer is only terminated and the state flags are merged.
// With it the streambuf at word(stream + word(word(stream) - 0xC) + 0x78) is drained one char at a time (0x24 is the
// underflow slot, 0x28 the one-char advance) up to size-1 chars, copying runs of 2+ with 0x08B79998 (find the
// delimiter) and 0x08B79A88 (copy), until the delimiter (consumed, cleared flags), end of file (eofbit 2) or a full
// buffer without a delimiter (failbit 4). The count at stream+4 rises per stored char; 0 leaves failbit set too, and
// 0x08C54CFC(stream + word(word(stream)-0xC), word(...+0x14) | flags) merges the flags. v0 = the stream.
void func_08B5FB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 buffer_first = ctx.gpr[5];
    const s32 size = static_cast<s32>(ctx.gpr[6]);
    const u32 delimiter = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[7])));
    GuestFrame frame(ctx, 0x30u);
    put(rt, self + 4u, 0u);
    (void)call_keep(rt, ctx, 0x08C55FDCu, {frame.at(0u), self, 1u});
    u32 buffer = buffer_first;
    u32 flags = 0u;
    if (byte_u(rt, frame.at(0u)) != 0u) {
        const u32 streambuf = word(rt, self + word(rt, word(rt, self) - 0xCu) + 0x78u);
        u32 pending;
        if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
            pending = byte_u(rt, word(rt, streambuf + 8u));
        } else {
            ctx.gpr[6] = 0u;  // a2 holds 0 here
            pending = virtual_call(rt, ctx, streambuf, 0x24u, {streambuf});  // underflow
        }
        for (;;) {
            const u32 count = word(rt, self + 4u);
            if (!(static_cast<s32>(count + 1u) < size)) {
                // The buffer is full: end of file is eofbit, a missing delimiter failbit.
                if (pending == 0xFFFFFFFFu) {
                    flags = 2u;
                    break;
                }
                if ((delimiter & 0xFFu) != pending) {
                    flags = 4u;
                    break;
                }
                put(rt, self + 4u, count + 1u);
                if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
                    put(rt, streambuf + 8u, word(rt, streambuf + 8u) + 1u);
                } else {
                    ctx.gpr[6] = 4u;  // a2 = 4 (the failbit value) at the full-buffer delimiter path
                    ctx.gpr[7] = pending;
                    (void)virtual_call(rt, ctx, streambuf, 0x28u, {streambuf});
                }
                flags = 0u;
                break;
            }
            if (pending == 0xFFFFFFFFu) {  // end of file
                flags = 2u;
                break;
            }
            if ((delimiter & 0xFFu) == pending) {  // the delimiter is consumed, not stored
                put(rt, self + 4u, count + 1u);
                if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
                    put(rt, streambuf + 8u, word(rt, streambuf + 8u) + 1u);
                } else {
                    ctx.gpr[6] = count;
                    ctx.gpr[7] = pending;
                    (void)virtual_call(rt, ctx, streambuf, 0x28u, {streambuf});
                }
                flags = 0u;
                break;
            }
            const u32 gptr = word(rt, streambuf + 8u);
            const u32 available = word(rt, streambuf + 0xCu) - gptr;
            const u32 room = static_cast<u32>(size) - count - 1u;
            put(rt, frame.at(8u), available);  // the two values `min` compares live in the frame
            put(rt, frame.at(4u), room);
            const u32 room_signed = room;  // `slt`, both read as signed
            u32 take = available;
            if (static_cast<s32>(room_signed) < static_cast<s32>(available)) take = room_signed;
            if (static_cast<s32>(take) < 2) {
                // One char at a time: store it, count it, then take the next one from the buffer.
                put8(rt, buffer, pending);
                buffer += 1u;
                put(rt, self + 4u, word(rt, self + 4u) + 1u);
                if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
                    put(rt, streambuf + 8u, word(rt, streambuf + 8u) + 1u);
                } else {
                    ctx.gpr[6] = word(rt, self + 4u);  // the stored count + 1
                    ctx.gpr[7] = pending;
                    const u32 next = virtual_call(rt, ctx, streambuf, 0x28u, {streambuf});
                    if (next + 1u == 0u) {  // 0xFFFFFFFF: end of file
                        pending = 0xFFFFFFFFu;
                        continue;
                    }
                }
                if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
                    pending = byte_u(rt, word(rt, streambuf + 8u));
                } else {
                    ctx.gpr[5] = word(rt, streambuf + 8u);
                    ctx.gpr[6] = word(rt, self + 4u);
                    ctx.gpr[7] = pending;
                    pending = virtual_call(rt, ctx, streambuf, 0x24u, {streambuf});  // underflow
                }
                continue;
            }
            const u32 found = call_keep(rt, ctx, 0x08B79998u, {gptr, delimiter, take}).v0;
            u32 copied = take;
            if (found != 0u) copied = found - word(rt, streambuf + 8u);
            (void)call_keep(rt, ctx, 0x08B79A88u, {buffer, word(rt, streambuf + 8u), copied});
            const u32 next_ptr = word(rt, streambuf + 8u) + copied;
            const u32 next_count = word(rt, self + 4u) + copied;
            const bool more = next_ptr < word(rt, streambuf + 0xCu);
            buffer += copied;
            put(rt, streambuf + 8u, next_ptr);
            put(rt, self + 4u, next_count);
            if (!more) {
                ctx.gpr[5] = next_ptr;
                ctx.gpr[6] = next_count;
                ctx.gpr[7] = pending;
                pending = virtual_call(rt, ctx, streambuf, 0x24u, {streambuf});  // underflow
                continue;
            }
            pending = byte_u(rt, next_ptr);
        }
    }
    if (size > 0) put8(rt, buffer, 0u);  // the terminator goes where the copy stopped, not at the first byte
    const u32 total = word(rt, self + 4u);
    if (total == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        (void)call_keep(rt, ctx, 0x08C54CFCu, {self + offset, word(rt, self + offset + 0x14u) | flags, flags});  // a2 still holds the flags
    }
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_08B5FB4C
} // namespace gt::game

GT_DECOMP(0x08B5FB4Cu, gt::game::big_08B5FB4C::func_08B5FB4C, gt::ReturnKind::Word);
