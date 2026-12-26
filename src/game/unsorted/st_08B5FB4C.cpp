// Structured rewrites of functions from 08B5FB4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// istream::getline: reads into `buffer` (a1) at most `size` (a2) bytes until `delimiter` (a3), end of file or a full
// buffer, then terminates the string, sets the stream's flags through 0x08C54CFC and returns the stream (a0).
GT_FUNCTION(0x08B5FB4Cu, func_08B5FB4C, Word, (Game &game, u32 self, u32 buffer_first, s32 size, u32 a3)) {
    const u32 delimiter = a3 & 0xFFu;
    const u32 delimiter_arg = static_cast<u32>(static_cast<s32>(static_cast<s8>(a3)));
    Frame frame(game, 0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                                  {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    put(game, self + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), self, 1u);
    u32 buffer = buffer_first;
    u32 flags = 0u;
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 streambuf = word(game, self + word(game, word(game, self) - 0xCu) + 0x78u);
        u32 pending;
        if (word(game, streambuf + 8u) < word(game, streambuf + 0xCu)) {
            pending = u8_at(game, word(game, streambuf + 8u));
        } else {
            pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
        }
        for (;;) {
            const u32 count = word(game, self + 4u);
            const u32 next_count = count + 1u;
            if (signed_of(next_count) < size) {
                if (pending == 0xFFFFFFFFu) {  // end of file
                    flags = 2u;
                    break;
                }
                if (delimiter == pending) {  // the delimiter is consumed, not stored
                    const u32 gptr = word(game, streambuf + 8u);
                    if (gptr < word(game, streambuf + 0xCu)) {
                        put(game, self + 4u, next_count);
                        put(game, streambuf + 8u, gptr + 1u);
                    } else {
                        call_virtual(game, streambuf, 0x28u, {streambuf, gptr, count});
                    }
                    flags = 0u;
                    break;
                }
                const u32 gptr = word(game, streambuf + 8u);
                const u32 available = word(game, streambuf + 0xCu) - gptr;
                const u32 room = static_cast<u32>(size) - count - 1u;
                put(game, frame.at(8u), available);
                put(game, frame.at(4u), room);
                const u32 take = signed_of(room) < signed_of(available) ? room : available;
                if (signed_of(take) < 2) {
                    // One char at a time: store it, count it, then take the next one from the buffer.
                    put8(game, buffer, pending);
                    buffer += 1u;
                    const u32 stored = word(game, self + 4u) + 1u;
                    put(game, self + 4u, stored);
                    const u32 char_ptr = word(game, streambuf + 8u);
                    if (char_ptr < word(game, streambuf + 0xCu)) {
                        put(game, streambuf + 8u, char_ptr + 1u);
                        const u32 next = u8_at(game, char_ptr) + 1u;
                        if (next == 0u) {
                            pending = 0xFFFFFFFFu;
                        } else {
                            const u32 ptr = word(game, streambuf + 8u);
                            if (ptr < word(game, streambuf + 0xCu)) pending = u8_at(game, ptr);
                            else pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                        }
                    } else {
                        pending = call_virtual(game, streambuf, 0x28u, {streambuf, char_ptr, stored}).v0;
                        if (pending + 1u == 0u) {
                            pending = 0xFFFFFFFFu;
                        } else {
                            const u32 ptr = word(game, streambuf + 8u);
                            if (ptr < word(game, streambuf + 0xCu)) pending = u8_at(game, ptr);
                            else pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                        }
                    }
                    continue;
                }
                const u32 found = func_08B79998(game, gptr, delimiter_arg, take);
                u32 copied = take;
                if (found != 0u) copied = found - word(game, streambuf + 8u);
                gt_libc_memcpy(game, buffer, word(game, streambuf + 8u), copied);
                const u32 next_ptr = word(game, streambuf + 8u) + copied;
                const u32 new_count = word(game, self + 4u) + copied;
                buffer += copied;
                put(game, streambuf + 8u, next_ptr);
                put(game, self + 4u, new_count);
                if (!(next_ptr < word(game, streambuf + 0xCu))) {
                    pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                    continue;
                }
                pending = u8_at(game, next_ptr);
                continue;
            }
            // The buffer is full: end of file is eofbit, a missing delimiter failbit.
            if (pending == 0xFFFFFFFFu) {
                flags = 2u;
                break;
            }
            if (delimiter != pending) {
                flags = 4u;
                break;
            }
            const u32 gptr = word(game, streambuf + 8u);
            if (gptr < word(game, streambuf + 0xCu)) {
                put(game, self + 4u, next_count);
                put(game, streambuf + 8u, gptr + 1u);
            } else {
                call_virtual(game, streambuf, 0x28u, {streambuf, gptr, 4u});
            }
            flags = 0u;
            break;
        }
    }
    if (size > 0) put8(game, buffer, 0u);  // the terminator goes where the copy stopped
    if (word(game, self + 4u) == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 offset = word(game, word(game, self) - 0xCu);
        func_08C54CFC(game, self + offset, word(game, self + offset + 0x14u) | flags);
    }
    return self;
}

// Tail call to 0x08B7E820 with the arguments shifted left: (a1, a2, a3) become (a0, a1, a2).
GT_FUNCTION(0x08B60890u, func_08B60890, Word, (Game &game, u32, u32 a1, u32 a2, u32 a3)) {
    return func_08B7E820(game, a1, a2, a3);
}

// Size of the stream (a0) according to the mode word read by 0x08B7E884: when that call succeeds and the mode is
// 0x8000, the distance 0x08B7E88C reports is subtracted from the stream size; otherwise 0.
GT_FUNCTION(0x08B61A08u, func_08B61A08, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    const u32 handle = func_08B61664(game, self);
    const u32 failed = func_08B7E884(game, handle, frame.at(0u));
    u32 result = 0u;
    if (failed == 0u && (word(game, frame.at(4u)) & 0xF000u) == 0x8000u) {
        const u32 size = word(game, frame.at(0x10u));
        const u32 other = func_08B61664(game, self);
        result = size - func_08B7E88C(game, other, 0u, 1u);
    }
    return result;
}

// Starts the library once (through 0x08C7A888 and the counter byte at 0x08D721B1, polling 0x08C7A988 until the flag
// at 0x08D721B0 is set), clamps the signed word at 0x08CE0E04 to 0, and returns 0x08CE0000.
GT_FUNCTION(0x08B62038u, func_08B62038, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D721B0u) == 0) {
        const u32 handle = call_address(game, 0x08C7A888u, {}).v0;
        const s32 counter = static_cast<s8>(u8_at(game, 0x08D721B1u) + 1u);
        put8(game, 0x08D721B1u, static_cast<u32>(counter));
        if (counter == 1) {
            call_address(game, 0x08C7A8A8u, {handle});
            func_08B6202C(game);
            put8(game, 0x08D721B0u, static_cast<u32>(counter));
        } else {
            call_address(game, 0x08C7A8A8u, {handle});
            while (s8_at(game, 0x08D721B0u) == 0) {
                call_address(game, 0x08C7A988u, {0x64u});
                if (s8_at(game, 0x08D721B0u) != 0) break;
                call_address(game, 0x08C7A988u, {0x64u});
            }
        }
    }
    const u32 value = word(game, 0x08CE0E04u);
    put(game, 0x08CE0E04u, signed_of(value) < 0 ? 0u : value);
    return 0x08CE0000u;
}

// Records in the t3 result where the key of a0 (a1 in t0, a3 node, t1 limit, t2 end, t3 out) matches: the t1 end
// when t0 == t2, else the a3 node; answers 0.
GT_FUNCTION(0x08B6283Cu, func_08B6283C, Word, (Game &game, u32 a0, u32, u32 value, u32 node, u32 position, u32 limit, u32 end, u32 out)) {
    const u32 key = word(game, a0 + 0x4u);
    if (position == end) {
        if (key == word(game, limit + 0x4u)) {
            put(game, out + 0x8u, value);
            return 0u;
        }
    }
    if (key == word(game, node + 0x4u)) {
        put(game, out + 0xCu, 1u);
        put(game, out + 0x0u, position);
        put(game, out + 0x4u, value);
    }
    return 0u;
}

// __dynamic_cast: asks the object's typeinfo virtual +0x1C to fill a search record, then accepts or refuses the found
// pointer from the record's result words (falling back on the hint or the source type's virtual +0x20).
GT_FUNCTION(0x08B62CD4u, func_08B62CD4, Word, (Game &game, u32 object, u32 target, u32 source, u32 hint)) {
    Frame frame(game, 0x40u);
    const u32 vtable = word(game, object);
    const u32 info = word(game, vtable - 4u);
    const u32 top = word(game, vtable - 8u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0x10u), 0x10u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    call_pointer(game, word(game, word(game, info) + 0x1Cu), {info, hint, 6u, source, object + top, target, object, frame.at(0u)});
    const u32 found = word(game, frame.at(0u));
    if (found == 0u) {
        return 0u;
    }
    u32 result = word(game, frame.at(0xCu));
    if ((result & 6u) == 6u) {
        return found;
    }
    const u32 state = word(game, frame.at(8u));
    if (((state & word(game, frame.at(4u))) & 6u) == 6u) {
        return found;
    }
    if ((state & 5u) == 4u) {
        return 0u;
    }
    if (result == 0u) {
        if (signed_of(hint) >= 0) {
            result = found + hint == object ? 6u : 1u;
        } else if (hint == 0xFFFFFFFEu) {
            result = 1u;
        } else {
            result = call_pointer(game, word(game, word(game, source) + 0x20u), {source, hint, found, target, object}).v0;
        }
        put(game, frame.at(0xCu), result);
    }
    return (result & 6u) == 6u ? found : 0u;
}

// Initializes the object at a0: vtable, flags, the two 0x100-byte tables at +0x1D and +0x11D cleared, and the handle
// a1 (or 0x08B64CC0() when a1 is 0) stored at +0x18.
GT_FUNCTION(0x08B64CD0u, func_08B64CD0, Void, (Game &game, u32 self, u32 handle_in, u32 a2, u32 a3)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 enabled = (handle_in != 0u && flag != 0u) ? 1u : 0u;
    put(game, self + 4u, a3 != 0u ? 1u : 0u);
    put(game, self, 0x08CDC170u);
    put8(game, self + 0xCu, enabled);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    u32 handle = handle_in;
    if (handle == 0u) handle = func_08B64CC0(game);
    put(game, self + 0x18u, handle);
    gt_libc_memset(game, self + 0x1Du, 0u, 0x100u);
    put8(game, self + 0x1Cu, 0u);
    gt_libc_memset(game, self + 0x11Du, 0u, 0x100u);
    put8(game, self + 0x21Du, 0u);
}

// Walks the list at a0 + 0x18 (nodes: +0 next, +4 function, +8 argument): each node's function runs with
// (a1, a0, its argument) until the end of the list.
GT_FUNCTION(0x08B6534Cu, func_08B6534C, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    for (u32 node = word(game, self + 0x18u); node != 0u; node = word(game, node)) {
        call_pointer(game, word(game, node + 4u), {value, self, word(game, node + 8u)});
    }
}

} // namespace gt::game
