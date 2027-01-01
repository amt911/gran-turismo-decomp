// Structured rewrites of functions from 08B5FB4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/stream_failure.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// istream::getline: reads into `buffer` (a1) at most `size` (a2) bytes until `delimiter` (adjusted), end of file or a full
// buffer, then terminates the string, sets the stream's flags through 0x08C54CFC and returns the stream (a0).
GT_FUNCTION(0x08B5FB4Cu, get_line, Word, (Game &game, Ptr<Object_08B5FB4C> self, Ptr<u8> buffer_first, s32 size, u32 adjusted)) {
    const u32 delimiter = adjusted & 0xFFu;
    const u32 delimiter_arg = static_cast<u32>(static_cast<s32>(static_cast<s8>(adjusted)));
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu},
                                                  {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    self->f4 = 0u;
    forward_locale_digit_step(game, frame.at(0u), pointer_cast<Object_08C55FDC_1>(self), 1u);
    Ptr<u8> buffer = buffer_first;
    u32 flags = 0u;
    if (u8_at(game, frame.at(0u)) != 0u) {
        catching(game, [&] {
            const Ptr<Object_08B5FB4C_streambuf> streambuf = word(game, self + word(game, self->f0 - 0xCu) + 0x78u);
            u32 pending;
            if (streambuf->current < streambuf->end) {
                pending = streambuf->current->f0;
            } else {
                pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
            }
            for (;;) {
                const u32 count = self->f4;
                const u32 next_count = count + 1u;
                if (signed_of(next_count) < size) {
                    if (pending == 0xFFFFFFFFu) {  // end of file
                        flags = 2u;
                        break;
                    }
                    if (delimiter == pending) {  // the delimiter is consumed, not stored
                        const Ptr<Object_08B5FB4C_char_ptr> gptr = streambuf->current;
                        if (gptr < streambuf->end) {
                            self->f4 = next_count;
                            streambuf->current = gptr + 1u;
                        } else {
                            call_virtual(game, streambuf, 0x28u, {streambuf, gptr, count});
                        }
                        flags = 0u;
                        break;
                    }
                    const Ptr<Object_08B5FB4C_char_ptr> gptr = streambuf->current;
                    const u32 available = streambuf->end - gptr;
                    const u32 room = static_cast<u32>(size) - count - 1u;
                    put(game, frame.at(8u), available);
                    put(game, frame.at(4u), room);
                    const u32 take = signed_of(room) < signed_of(available) ? room : available;
                    if (signed_of(take) < 2) {
                        // One char at a time: store it, count it, then take the next one from the buffer.
                        *buffer = pending;
                        ++buffer;
                        const u32 stored = self->f4 + 1u;
                        self->f4 = stored;
                        const Ptr<Object_08B5FB4C_char_ptr> char_ptr = streambuf->current;
                        if (char_ptr < streambuf->end) {
                            streambuf->current = char_ptr + 1u;
                            const u32 next = char_ptr->f0 + 1u;
                            if (next == 0u) {
                                pending = 0xFFFFFFFFu;
                            } else {
                                const Ptr<Object_08B5FB4C_char_ptr> ptr = streambuf->current;
                                if (ptr < streambuf->end) pending = ptr->f0;
                                else pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                            }
                        } else {
                            pending = call_virtual(game, streambuf, 0x28u, {streambuf, char_ptr, stored}).v0;
                            if (pending + 1u == 0u) {
                                pending = 0xFFFFFFFFu;
                            } else {
                                const Ptr<Object_08B5FB4C_char_ptr> ptr = streambuf->current;
                                if (ptr < streambuf->end) pending = ptr->f0;
                                else pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                            }
                        }
                        continue;
                    }
                    const u32 found = find_byte_in_memory(game, address_of(gptr->f0), delimiter_arg, take);
                    u32 copied = take;
                    if (found != 0u) copied = found - streambuf->current;
                    gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(buffer), address_of(streambuf->current->f0), copied);
                    const Ptr<Object_08B5FB4C_char_ptr> next_ptr = streambuf->current + copied;
                    const u32 new_count = self->f4 + copied;
                    buffer += copied;
                    streambuf->current = next_ptr;
                    self->f4 = new_count;
                    if (!(next_ptr < streambuf->end)) {
                        pending = call_virtual(game, streambuf, 0x24u, {streambuf}).v0;
                        continue;
                    }
                    pending = next_ptr->f0;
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
                const Ptr<Object_08B5FB4C_char_ptr> gptr = streambuf->current;
                if (gptr < streambuf->end) {
                    self->f4 = next_count;
                    streambuf->current = gptr + 1u;
                } else {
                    call_virtual(game, streambuf, 0x28u, {streambuf, gptr, 4u});
                }
                flags = 0u;
                break;
            }
        }, [&](u32 exception) {
            mark_stream(game, self, exception);
        });
    }
    if (size > 0) *buffer = 0u;  // the terminator goes where the copy stopped
    if (self->f4 == 0u) flags |= 4u;
    if (flags != 0u) {
        const u32 offset = word(game, self->f0 - 0xCu);
        Ios_clear(game, self + offset, word(game, self + offset + 0x14u) | flags);
    }
    return self;
}

// Tail call to 0x08B7E820, without the first argument.
GT_FUNCTION(0x08B60890u, func_08B60890, Word, (Game &game, u32, Ptr<u8> destination, Ptr<u8> source, u32 room)) {
    return copy_string_bounded_2(game, destination, source, room);
}

// Size of the stream (a0) according to the mode word read by 0x08B7E884: when that call succeeds and the mode is
// 0x8000, the distance 0x08B7E88C reports is subtracted from the stream size; otherwise 0.
GT_FUNCTION(0x08B61A08u, get_remaining_file_size, Word, (Game &game, u32 self)) {
    GT_FRAME(0x50u);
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

// Starts the library once (through platform::cpu_suspend_intr and the counter byte at 0x08D721B1, polling platform::delay_thread until the flag
// at 0x08D721B0 is set), clamps the signed word at 0x08CE0E04 to 0, and returns 0x08CE0000.
GT_FUNCTION(0x08B62038u, initialize_library_once, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_library_init_state == 0) {
        const u32 handle = platform::cpu_suspend_intr(game);
        const s32 counter = static_cast<s8>(g_library_init_counter + 1u);
        g_library_init_counter = static_cast<u32>(counter);
        if (counter == 1) {
            platform::cpu_resume_intr(game, handle);
            func_08B6202C(game);
            g_library_init_state = static_cast<u32>(counter);
        } else {
            platform::cpu_resume_intr(game, handle);
            while (g_library_init_state == 0) {
                platform::delay_thread(game, 0x64u);
                if (g_library_init_state != 0) break;
                platform::delay_thread(game, 0x64u);
            }
        }
    }
    const u32 value = g_library_state;
    g_library_state = signed_of(value) < 0 ? 0u : value;
    return 0x08CE0000u;
}

// Records in the t3 result where the key of self (a1 in t0, a3 node, t1 limit, t2 end, t3 out) matches: the t1 end
// when t0 == t2, else the a3 node; answers 0.
GT_FUNCTION(0x08B6283Cu, ClassTypeInfo_do_dyncast, Word, (Game &game, Ptr<Object_08B6259C> self, u32, u32 value, Ptr<Object_08B6283C_3> node, u32 position, Ptr<Object_08B6283C_5> limit, u32 end, Ptr<Object_08B6283C_7> out)) {
    const u32 key = self->key;
    if (position == end) {
        if (key == limit->f4) {
            out->f8 = value;
            return 0u;
        }
    }
    if (key == node->key) {
        out->fC = 1u;
        out->f0 = position;
        out->f4 = value;
    }
    return 0u;
}

// __dynamic_cast: asks the object's typeinfo virtual +0x1C to fill a search record, then accepts or refuses the found
// pointer from the record's result words (falling back on the hint or the source type's virtual +0x20).
GT_FUNCTION(0x08B62CD4u, dynamic_cast_object, Word, (Game &game, Ptr<Object_08B62CD4> object, u32 target, Ptr<Object_08B62CD4_2> source, u32 hint)) {
    Frame frame(game, 0x40u);
    const u32 vtable = object->vtable;
    const Ptr<Object_08B62CD4_info> info = word(game, vtable - 4u);
    const u32 top = word(game, vtable - 8u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0x10u), 0x10u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    call_pointer(game, info->f0->f1C, {info, hint, 6u, source, object + top, target, object, frame.at(0u)});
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
            result = call_pointer(game, source->vtable->f20, {source, hint, found, target, object}).v0;
        }
        put(game, frame.at(0xCu), result);
    }
    return (result & 6u) == 6u ? found : 0u;
}

// Initializes the object at a0: vtable, flags, the two 0x100-byte tables at +0x1D and +0x11D cleared, and the handle
// a1 (or 0x08B64CC0() when a1 is 0) stored at +0x18.
GT_FUNCTION(0x08B64CD0u, Ctype_construct, Void, (Game &game, Ptr<Object_08B64CD0> self, u32 handle_in, u32 flag_word, u32 option_flag)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 enabled = (handle_in != 0u && flag != 0u) ? 1u : 0u;
    self->enabled = option_flag != 0u ? 1u : 0u;
    self->method_table = methods_08CDC170;
    self->fC = enabled;
    self->f10 = 0u;
    self->f14 = 0u;
    u32 handle = handle_in;
    if (handle == 0u) handle = func_08B64CC0(game);
    self->buffer = handle;
    gt_libc_memset(game, address_of(self->f1D), 0u, 0x100u);
    self->f1C = 0u;
    gt_libc_memset(game, address_of(self->f11D), 0u, 0x100u);
    self->f21D = 0u;
}

// Walks the list at a0 + 0x18 (nodes: +0 next, +4 function, +8 argument): each node's function runs with
// (a1, a0, its argument) until the end of the list.
GT_FUNCTION(0x08B6534Cu, invoke_event_callbacks, Void, (Game &game, Ptr<Object_08B6534C> self, u32 value)) {
    GT_FRAME(0x10u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    for (Ptr<Object_08B6534C_node> node = self->callback_list; node != 0u; node = node->next) {
        lose_exceptions(game, [&] { call_pointer(game, node->callback, {value, self, node->callback_data}); });
    }
}

} // namespace gt::game
