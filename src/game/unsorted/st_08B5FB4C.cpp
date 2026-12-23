// Structured rewrites of functions from 08B5FB4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5FB4C {

using namespace gt::game::structured;

// istream::getline: reads into `buffer` (a1) at most `size` (a2) bytes until `delimiter` (a3), end of file or a full
// buffer, then terminates the string, sets the stream's flags through 0x08C54CFC and returns the stream (a0).
void func_08B5FB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer_first = argument(ctx, 1);
    const s32 size = signed_of(argument(ctx, 2));
    const u32 delimiter = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    put(rt, self + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), self, 1u});
    u32 buffer = buffer_first;
    u32 flags = 0u;
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 streambuf = word(rt, self + word(rt, word(rt, self) - 0xCu) + 0x78u);
        u32 pending;
        if (word(rt, streambuf + 8u) < word(rt, streambuf + 0xCu)) {
            pending = u8_at(rt, word(rt, streambuf + 8u));
        } else {
            pending = call_virtual(rt, ctx, streambuf, 0x24u, {streambuf});
        }
        for (;;) {
            const u32 count = word(rt, self + 4u);
            const u32 next_count = count + 1u;
            if (signed_of(next_count) < size) {
                if (pending == 0xFFFFFFFFu) {  // end of file
                    flags = 2u;
                    break;
                }
                if (delimiter == pending) {  // the delimiter is consumed, not stored
                    put(rt, self + 4u, next_count);
                    const u32 gptr = word(rt, streambuf + 8u);
                    if (gptr < word(rt, streambuf + 0xCu)) {
                        put(rt, streambuf + 8u, gptr + 1u);
                    } else {
                        call_virtual(rt, ctx, streambuf, 0x28u, {streambuf, count, pending});
                    }
                    flags = 0u;
                    break;
                }
                const u32 gptr = word(rt, streambuf + 8u);
                const u32 available = word(rt, streambuf + 0xCu) - gptr;
                const u32 room = static_cast<u32>(size) - count - 1u;
                put(rt, frame.at(8u), available);
                put(rt, frame.at(4u), room);
                const u32 take = signed_of(room) < signed_of(available) ? room : available;
                if (signed_of(take) < 2) {
                    // One char at a time: store it, count it, then take the next one from the buffer.
                    put8(rt, buffer, pending);
                    buffer += 1u;
                    const u32 stored = word(rt, self + 4u) + 1u;
                    put(rt, self + 4u, stored);
                    const u32 char_ptr = word(rt, streambuf + 8u);
                    if (char_ptr < word(rt, streambuf + 0xCu)) {
                        put(rt, streambuf + 8u, char_ptr + 1u);
                        const u32 next = u8_at(rt, char_ptr) + 1u;
                        if (next == 0u) {
                            pending = 0xFFFFFFFFu;
                        } else {
                            const u32 ptr = word(rt, streambuf + 8u);
                            if (ptr < word(rt, streambuf + 0xCu)) pending = u8_at(rt, ptr);
                            else pending = call_virtual(rt, ctx, streambuf, 0x24u, {streambuf});
                        }
                    } else {
                        pending = call_virtual(rt, ctx, streambuf, 0x28u, {streambuf, stored, pending});
                        if (pending + 1u == 0u) {
                            pending = 0xFFFFFFFFu;
                        } else {
                            const u32 ptr = word(rt, streambuf + 8u);
                            if (ptr < word(rt, streambuf + 0xCu)) pending = u8_at(rt, ptr);
                            else pending = call_virtual(rt, ctx, streambuf, 0x24u, {streambuf});
                        }
                    }
                    continue;
                }
                const u32 found = call(rt, ctx, 0x08B79998u, {gptr, delimiter, take});
                u32 copied = take;
                if (found != 0u) copied = found - word(rt, streambuf + 8u);
                call(rt, ctx, 0x08B79A88u, {buffer, word(rt, streambuf + 8u), copied});
                const u32 next_ptr = word(rt, streambuf + 8u) + copied;
                const u32 new_count = word(rt, self + 4u) + copied;
                buffer += copied;
                put(rt, streambuf + 8u, next_ptr);
                put(rt, self + 4u, new_count);
                if (!(next_ptr < word(rt, streambuf + 0xCu))) {
                    pending = call_virtual(rt, ctx, streambuf, 0x24u, {streambuf});
                    continue;
                }
                pending = u8_at(rt, next_ptr);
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
            put(rt, self + 4u, next_count);
            const u32 gptr = word(rt, streambuf + 8u);
            if (gptr < word(rt, streambuf + 0xCu)) {
                put(rt, streambuf + 8u, gptr + 1u);
            } else {
                call_virtual(rt, ctx, streambuf, 0x28u, {streambuf, 0u, pending});
            }
            flags = 0u;
            break;
        }
    }
    if (size > 0) put8(rt, buffer, 0u);  // the terminator goes where the copy stopped
    if (word(rt, self + 4u) == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 offset = word(rt, word(rt, self) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {self + offset, word(rt, self + offset + 0x14u) | flags, flags});
    }
    give(ctx, self);
}

// Tail call to 0x08B7E820 with the arguments shifted left: (a1, a2, a3) become (a0, a1, a2).
void func_08B60890(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B7E820u, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
}

// Size of the stream (a0) according to the mode word read by 0x08B7E884: when that call succeeds and the mode is
// 0x8000, the distance 0x08B7E88C reports is subtracted from the stream size; otherwise 0.
void func_08B61A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 handle = call(rt, ctx, 0x08B61664u, {self});
    const u32 failed = call(rt, ctx, 0x08B7E884u, {handle, frame.at(0u)});
    u32 result = 0u;
    if (failed == 0u && (word(rt, frame.at(4u)) & 0xF000u) == 0x8000u) {
        const u32 size = word(rt, frame.at(0x10u));
        const u32 other = call(rt, ctx, 0x08B61664u, {self});
        result = size - call(rt, ctx, 0x08B7E88Cu, {other, 0u, 1u});
    }
    give(ctx, result);
}

// Starts the library once (through 0x08C7A888 and the counter byte at 0x08D721B1, polling 0x08C7A988 until the flag
// at 0x08D721B0 is set), clamps the signed word at 0x08CE0E04 to 0, and returns 0x08CE0000.
void func_08B62038(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (s8_at(rt, 0x08D721B0u) == 0) {
        const u32 handle = call(rt, ctx, 0x08C7A888u, {});
        const s32 counter = static_cast<s8>(u8_at(rt, 0x08D721B1u) + 1u);
        put8(rt, 0x08D721B1u, static_cast<u32>(counter));
        if (counter == 1) {
            call(rt, ctx, 0x08C7A8A8u, {handle});
            call(rt, ctx, 0x08B6202Cu, {});
            put8(rt, 0x08D721B0u, static_cast<u32>(counter));
        } else {
            call(rt, ctx, 0x08C7A8A8u, {handle});
            while (s8_at(rt, 0x08D721B0u) == 0) {
                call(rt, ctx, 0x08C7A988u, {0x64u});
                if (s8_at(rt, 0x08D721B0u) != 0) break;
                call(rt, ctx, 0x08C7A988u, {0x64u});
            }
        }
    }
    const u32 value = word(rt, 0x08CE0E04u);
    put(rt, 0x08CE0E04u, signed_of(value) < 0 ? 0u : value);
    give(ctx, 0x08CE0000u);
}

// Records in the t3 result where the key of a0 (a1 in t0, a3 node, t1 limit, t2 end, t3 out) matches: the t1 end
// when t0 == t2, else the a3 node; answers 0.
void func_08B6283C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 2);
    const u32 node = argument(ctx, 3);
    const u32 position = argument(ctx, 4);
    const u32 limit = argument(ctx, 5);
    const u32 end = argument(ctx, 6);
    const u32 out = argument(ctx, 7);
    const u32 key = word(rt, argument(ctx, 0) + 0x4u);
    if (position == end) {
        if (key == word(rt, limit + 0x4u)) {
            put(rt, out + 0x8u, value);
            give(ctx, 0u);
            return;
        }
    }
    if (key == word(rt, node + 0x4u)) {
        put(rt, out + 0xCu, 1u);
        put(rt, out + 0x0u, position);
        put(rt, out + 0x4u, value);
    }
    give(ctx, 0u);
}

// Calls 0x08B62884(self, first, second, third); when it answers zero the object at *(self + 8) runs its slot 0x18 with
// the same arguments. Returns 1 or that slot's answer (both in v0 and v1).
void func_08B628BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 handled = call(rt, ctx, 0x08B62884u, {self, first, second, third});
    if (handled == 0u) {
        const u32 object = word(rt, self + 8u);
        give_pair(ctx, call_virtual(rt, ctx, object, 0x18u, {object, first, second, third}), 0u);
        const u32 answer = call_virtual(rt, ctx, object, 0x18u, {object, first, second, third});
        give_pair(ctx, answer, answer);
    } else {
        give_pair(ctx, 1u, 1u);
    }
}

// Compares the keys (a0[4], a3[4]): equal records t0, a2 and a category in t3; otherwise, when t0 == t2 and t1[4] ==
// a0[4], records a2 in t3[8]; else calls the virtual +0x1C of the object in a0[8]. Answers 0 or that call's result.
void func_08B62934(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    const u32 sixth = argument(ctx, 6);
    const u32 record = argument(ctx, 7);
    if (word(rt, self + 4u) == word(rt, third + 4u)) {
        const u32 category = sixth == fourth + first ? 6u : 1u;
        put(rt, record + 4u, second);
        put(rt, record + 0u, fourth);
        if (signed_of(first) >= 0) {
            put(rt, record + 0xCu, category);
        } else if (first == 0xFFFFFFFEu) {
            put(rt, record + 0xCu, 1u);
        }
        give(ctx, 0u);
        return;
    }
    if (fourth == sixth) {
        if (word(rt, fifth + 4u) == word(rt, self + 4u)) {
            put(rt, record + 8u, second);
            give(ctx, 0u);
            return;
        }
    }
    const u32 holder = word(rt, self + 8u);
    give(ctx, call_virtual(rt, ctx, holder, 0x1Cu, {holder}));
}

// __dynamic_cast: asks the object's typeinfo virtual +0x1C to fill a search record, then accepts or refuses the found
// pointer from the record's result words (falling back on the hint or the source type's virtual +0x20).
void func_08B62CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 hint = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 vtable = word(rt, object);
    const u32 info = word(rt, vtable - 4u);
    const u32 top = word(rt, vtable - 8u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0x10u), 0x10u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call_pointer(rt, ctx, word(rt, word(rt, info) + 0x1Cu),
                 {info, hint, 6u, source, object + top, target, object, frame.at(0u)});
    const u32 found = word(rt, frame.at(0u));
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 result = word(rt, frame.at(0xCu));
    if ((result & 6u) == 6u) {
        give(ctx, found);
        return;
    }
    const u32 state = word(rt, frame.at(8u));
    if (((state & word(rt, frame.at(4u))) & 6u) == 6u) {
        give(ctx, found);
        return;
    }
    if ((state & 5u) == 4u) {
        give(ctx, 0u);
        return;
    }
    if (result == 0u) {
        if (signed_of(hint) >= 0) {
            result = found + hint == object ? 6u : 1u;
        } else if (hint == 0xFFFFFFFEu) {
            result = 1u;
        } else {
            result = call_pointer(rt, ctx, word(rt, word(rt, source) + 0x20u), {source, hint, found, target, object});
        }
        put(rt, frame.at(0xCu), result);
    }
    give(ctx, (result & 6u) == 6u ? found : 0u);
}

// Initializes the object at a0: vtable, flags, the two 0x100-byte tables at +0x1D and +0x11D cleared, and the handle
// a1 (or 0x08B64CC0() when a1 is 0) stored at +0x18.
void func_08B64CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 handle_in = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 enabled = (handle_in != 0u && flag != 0u) ? 1u : 0u;
    put(rt, self + 4u, argument(ctx, 3) != 0u ? 1u : 0u);
    put(rt, self, 0x08CDC170u);
    put8(rt, self + 0xCu, enabled);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    u32 handle = handle_in;
    if (handle == 0u) handle = call(rt, ctx, 0x08B64CC0u, {});
    put(rt, self + 0x18u, handle);
    call(rt, ctx, guest::memset, {self + 0x1Du, 0u, 0x100u});
    put8(rt, self + 0x1Cu, 0u);
    call(rt, ctx, guest::memset, {self + 0x11Du, 0u, 0x100u});
    put8(rt, self + 0x21Du, 0u);
}

// Walks the list at a0 + 0x18 (nodes: +0 next, +4 function, +8 argument): each node's function runs with
// (a1, a0, its argument) until the end of the list.
void func_08B6534C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    for (u32 node = word(rt, self + 0x18u); node != 0u; node = word(rt, node)) {
        call_pointer(rt, ctx, word(rt, node + 4u), {value, self, word(rt, node + 8u)});
    }
}

} // namespace st_08B5FB4C
} // namespace gt::game

GT_DECOMP(0x08B5FB4Cu, gt::game::st_08B5FB4C::func_08B5FB4C, gt::ReturnKind::Word);
GT_DECOMP(0x08B60890u, gt::game::st_08B5FB4C::func_08B60890, gt::ReturnKind::Word);
GT_DECOMP(0x08B61A08u, gt::game::st_08B5FB4C::func_08B61A08, gt::ReturnKind::Word);
GT_DECOMP(0x08B62038u, gt::game::st_08B5FB4C::func_08B62038, gt::ReturnKind::Word);
GT_DECOMP(0x08B6283Cu, gt::game::st_08B5FB4C::func_08B6283C, gt::ReturnKind::Word);
GT_DECOMP(0x08B628BCu, gt::game::st_08B5FB4C::func_08B628BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B62934u, gt::game::st_08B5FB4C::func_08B62934, gt::ReturnKind::Word);
GT_DECOMP(0x08B62CD4u, gt::game::st_08B5FB4C::func_08B62CD4, gt::ReturnKind::Word);
GT_DECOMP(0x08B64CD0u, gt::game::st_08B5FB4C::func_08B64CD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B6534Cu, gt::game::st_08B5FB4C::func_08B6534C, gt::ReturnKind::Word);
