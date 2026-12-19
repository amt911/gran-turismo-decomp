// 0x08B79074: the FILE write loop (a newlib/BSD `__sfvwrite` shape): a0 = the stream (put pointer +0, space +8, flags
// halfword +0xC, buffer start +0x10, buffer size +0x14, cookie +0x1C, write function +0x24), a1 = the request (an array
// of {data, length} entries at +0, the byte count at +8). Written by hand from `tools/disasm`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B79074 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose result stays in the registers like the original's: v0 / v1 / f0 of the callee are what the next
// instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }


// func_08B79074(self, request) -> bytes not accepted (0 or -1).
// A put-area copy in the style of libstdc++'s xsputn: request word +8 is the byte count and word +0 points at an array
// of 8-byte {data, length} entries; self holds the put pointer at +0, the area's start at +8, flags (halfword) at +0xC,
// the area's end at +0x10, a word at +0x14 and a writer {+0x1C object, +0x24 function} (evidence: the code below).
// 0 for an empty request. Without flag 8, or with no area end, func_08B804B0(self) is asked first; a non-zero answer
// fails. Three paths, selected by the flags: bit 2 set walks the entries and writes each one through the writer, at most
// 0x400 bytes a call (a non-positive answer fails); bit 0 clear takes the insertion path (below); else the plain path:
// for each entry, the chunk is up to and including its first newline (func_08B79998(data, 0xA, length)) or length + 1,
// the wanted count the larger of that and the entry's length. With the put pointer past the area's end (an inverted
// area) it first copies area start + self+0x14 bytes of the entry and flushes; then, when the wanted count is under
// self+0x14, the entry's wanted bytes go to the put pointer, otherwise the writer takes them. A chunk that empties its
// run flushes the area (func_08B7807C; a non-zero answer sets flag 0x40 and returns -1). Every copy subtracts from the
// request's count (0 ends the loop, returning 0), moves the entry and, once the entry is used up, fetches the next. The
// insertion path: through the writer when put starts before the area end and the entry has more than the area holds;
// else it copies self+8 (the free run) bytes of the entry, or, when the entry is shorter, min(entry, free) bytes, after
// growing the area when flag 0x80 is set (func_08B796C4() the offset between put and the end, func_08B35EB8(buffer, end,
// offset + count) the new area; a zero answer fails) with put, end and the +0x14 word updated; otherwise, when the put
// pointer has not passed the area's start, the whole entry goes to the area when it fits under self+0x14 and through the
// writer otherwise.
void func_08B79074(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (word(rt, request + 8u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const auto fail = [&] {
        put16(rt, self + 0xCu, half_u(rt, self + 0xCu) | 0x40u);
        ctx.gpr[2] = 0xFFFFFFFFu;
    };
    const auto copy_from = [&](u32 source, u32 count) { call_set(rt, ctx, 0x08B79BACu, {word(rt, self + 0u), source, count}); };
    const auto flush = [&] { return call_set(rt, ctx, 0x08B7807Cu, {self}) != 0u; };
    const auto writer = [&](u32 source, u32 count) { return call_indirect(rt, ctx, word(rt, self + 0x24u), {word(rt, self + 0x1Cu), source, count}); };
    u32 flags = half_u(rt, self + 0xCu);
    if ((flags & 8u) == 0u || word(rt, self + 0x10u) == 0u) {
        if (call_set(rt, ctx, 0x08B804B0u, {self}) != 0u) {
            ctx.gpr[2] = 0xFFFFFFFFu;  // no error flag on this path
            return;
        }
        flags = half_u(rt, self + 0xCu);
    }
    u32 block = word(rt, request);
    if ((flags & 2u) != 0u) {
        // The writer path: each entry, at most 0x400 bytes a call, until the request is satisfied or the writer stops.
        u32 data;
        u32 length;
        for (;;) {
            data = word(rt, block);
            length = word(rt, block + 4u);
            block += 8u;
            while (length == 0u) {
                data = word(rt, block);
                length = word(rt, block + 4u);
                block += 8u;
            }
            for (;;) {
                const u32 written = writer(data, length < 0x401u ? length : 0x400u);
                if (signed_of(written) <= 0) {
                    fail();
                    return;
                }
                length -= written;
                data += written;
                const u32 remaining = word(rt, request + 8u) - written;
                put(rt, request + 8u, remaining);
                if (remaining == 0u) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                if (length != 0u) continue;
                break;
            }
        }
    }
    if ((flags & 1u) == 0u) {
        // The insertion path.
        u32 data;
        u32 length;
        for (;;) {  // per entry: the next non-empty {data, length} pair (0x08B792E4)
            do {
                data = word(rt, block);
                length = word(rt, block + 4u);
                block += 8u;
            } while (length == 0u);
            for (;;) {  // per chunk of the entry
                const u32 state = half_u(rt, self + 0xCu);
                u32 free_run = word(rt, self + 8u);
                u32 consumed;
                u32 advance;
                if ((state & 0x200u) != 0u) {
                    advance = free_run;
                    if (free_run < length && (state & 0x80u) != 0u) {
                        const u32 put_before = word(rt, self + 0u);
                        const u32 end_before = word(rt, self + 0x10u);
                        const u32 buffer = call_set(rt, ctx, 0x08B796C4u, {});
                        free_run = put_before - end_before;  // the delay slot of the call, before it runs
                        const u32 target = free_run + length;
                        const u32 grown = call_set(rt, ctx, 0x08B35EB8u, {buffer, word(rt, self + 0x10u), target});
                        if (grown == 0u) {
                            fail();
                            return;
                        }
                        put(rt, self + 0u, grown + free_run);
                        put(rt, self + 0x14u, target);
                        put(rt, self + 0x10u, grown);
                        put(rt, self + 8u, length);
                        free_run = length;
                        advance = length;
                    }
                    if (length < advance) {
                        advance = length;
                        free_run = length;
                    }
                    copy_from(data, advance);
                    put(rt, self + 8u, word(rt, self + 8u) - free_run);
                    put(rt, self + 0u, word(rt, self + 0u) + advance);
                    consumed = length;
                    advance = length;
                } else if (word(rt, self + 0x10u) < word(rt, self + 0u) && free_run < length) {
                    advance = free_run;
                    copy_from(data, free_run);
                    put(rt, self + 0u, word(rt, self + 0u) + free_run);
                    if (flush()) {
                        fail();
                        return;
                    }
                    consumed = free_run;
                } else if (length < word(rt, self + 0x14u)) {
                    copy_from(data, length);
                    put(rt, self + 8u, word(rt, self + 8u) - length);
                    put(rt, self + 0u, word(rt, self + 0u) + length);
                    consumed = length;
                    advance = length;
                } else {
                    const u32 written = writer(data, word(rt, self + 0x14u));
                    if (signed_of(written) <= 0) {
                        fail();
                        return;
                    }
                    consumed = written;
                    advance = written;
                }
                const u32 remaining = word(rt, request + 8u) - consumed;
                data += advance;
                length -= advance;
                put(rt, request + 8u, remaining);
                if (remaining == 0u) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                if (length == 0u) break;
            }
        }
    }
    // The plain path.
    u32 data;
    u32 length;
    u32 chunk_limit = 0u;
    bool find_chunk = true;
    for (;;) {  // per entry: the next non-empty {data, length} pair (0x08B790EC)
        do {
            data = word(rt, block);
            length = word(rt, block + 4u);
            block += 8u;
        } while (length == 0u);
        find_chunk = true;
        for (;;) {  // per chunk of the entry
            if (find_chunk) {
                const u32 found = call_set(rt, ctx, 0x08B79998u, {data, 0xAu, length});
                chunk_limit = found != 0u ? found - data + 1u : length + 1u;
            }
            const u32 want = length < chunk_limit ? length : chunk_limit;
            const u32 limit = word(rt, self + 0x14u);
            const u32 room = word(rt, self + 8u) + limit;
            u32 consumed;
            bool flushed = false;
            bool copied = false;
            if (word(rt, self + 0x10u) < word(rt, self + 0u) && signed_of(room) < signed_of(want)) {
                copy_from(data, room);
                put(rt, self + 0u, word(rt, self + 0u) + room);
                if (flush()) {
                    fail();
                    return;
                }
                chunk_limit -= room;
                consumed = room;
                copied = true;
                if (chunk_limit == 0u) {
                    if (flush()) {
                        fail();
                        return;
                    }
                    flushed = true;
                }
            }
            if (!copied) {
                if (signed_of(want) < signed_of(limit)) {
                    copy_from(data, want);
                    put(rt, self + 8u, word(rt, self + 8u) - want);
                    put(rt, self + 0u, word(rt, self + 0u) + want);
                    consumed = want;
                } else {
                    const u32 written = writer(data, limit);
                    if (signed_of(written) <= 0) {
                        fail();
                        return;
                    }
                    consumed = written;
                }
                chunk_limit -= consumed;
                if (chunk_limit == 0u) {
                    if (flush()) {
                        fail();
                        return;
                    }
                    flushed = true;
                }
            }
            const u32 remaining = word(rt, request + 8u) - consumed;
            data += consumed;
            length -= consumed;
            put(rt, request + 8u, remaining);
            if (remaining == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
            if (length == 0u) break;
            find_chunk = flushed;
        }
    }
}

} // namespace
} // namespace big_08B79074
} // namespace gt::game

GT_DECOMP(0x08B79074u, gt::game::big_08B79074::func_08B79074, gt::ReturnKind::Word);
