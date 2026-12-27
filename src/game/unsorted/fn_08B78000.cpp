// Functions from 08B78000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B78040u, func_08B78040, Word, (Game &game, u32 self, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B796C4(game);
    }
    return func_08B77F84(game, result, self, second);
}

// Initialises the object at a0 as a 0x20-byte record: pointers 0x08B7B898 at +0x2C, 0x08B7B6F0 at +0x20, 0x08B7B780 at +0x24
// and 0x08B7B804 at +0x28; halfwords a1 at +0xC and a2 at +0xE; zero words at +0, +4, +8, +0x10, +0x14, +0x18; self at +0x1C.
GT_FUNCTION(0x08B78360u, func_08B78360, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put(game, self + 0x2Cu, 0x08B7B898u);
    put(game, self + 0x20u, 0x08B7B6F0u);
    put16(game, self + 0xCu, a1);
    put16(game, self + 0xEu, a2);
    put(game, self + 0x24u, 0x08B7B780u);
    put(game, self + 0x28u, 0x08B7B804u);
    put(game, self + 0x0u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, self);
}

// func_08808608 with other constants:
GT_FUNCTION(0x08B785A4u, func_08B785A4, Word, (Game &game, u32 a0)) {
    return func_08B794F4(game, a0, 0x08B7807Cu);
}

GT_FUNCTION(0x08B78750u, func_08B78750, Word, (Game &game, u32 self, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B796C4(game);
    }
    return func_08B7865C(game, result, self, second);
}

// 0x08B78E7C (a0, a1, a2): 0x08B796C4(a0, a1, a2) gives the value the tail call to 0x08B789A4(value, a0, a1, a2) starts from.
GT_FUNCTION(0x08B78E7Cu, func_08B78E7C, Word, (Game &game, u32 self, u32 second, u32 third)) {
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        value = func_08B796C4(game);
    }
    return func_08B789A4(game, value, self, second, third);
}

GT_FUNCTION(0x08B78EC8u, func_08B78EC8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        put(game, 0x08D774A8u, 0u);
        const u32 result = func_08B779D8(game, a1, a2);
        if (result == 0xFFFFFFFFu) {
            const u32 error = word(game, 0x08D774A8u);
            if (error != 0u) put(game, out, error);
        }
        return result;
    }
}

// Put-area copy in the style of xsputn: self holds the stream (put +0, free run +8, flags +0xC, end +0x10, size +0x14, writer +0x1C / +0x24);
// request holds {entry array +0, byte count +8}. Returns 0 when all is taken, -1 on failure.
GT_FUNCTION(0x08B79074u, func_08B79074, Word, (Game &game, u32 self, u32 request)) {
    Frame frame(game, 0x30u);
    if (word(game, request + 8u) == 0u) {
        return 0u;
    }
    const auto fail = [&] {
        put16(game, self + 0xCu, u16_at(game, self + 0xCu) | 0x40u);
        return 0xFFFFFFFFu;
    };
    const auto copy_from = [&](u32 source, u32 count) { gt_libc_memmove(game, word(game, self), source, count); };
    const auto flush = [&] { return func_08B7807C(game, self) != 0u; };
    const auto writer = [&](u32 source, u32 count) {
        return call_pointer(game, word(game, self + 0x24u), {word(game, self + 0x1Cu), source, count}).v0;
    };
    u32 flags = u16_at(game, self + 0xCu);
    if ((flags & 8u) == 0u || word(game, self + 0x10u) == 0u) {
        if (func_08B804B0(game, self) != 0u) {
            return 0xFFFFFFFFu;  // no error flag on this path
        }
        flags = u16_at(game, self + 0xCu);
    }
    u32 block = word(game, request);
    if ((flags & 2u) != 0u) {
        // The writer path: each entry, at most 0x400 bytes a call, until the request is satisfied or the writer stops.
        u32 data;
        u32 length;
        for (;;) {
            data = word(game, block);
            length = word(game, block + 4u);
            block += 8u;
            while (length == 0u) {
                data = word(game, block);
                length = word(game, block + 4u);
                block += 8u;
            }
            for (;;) {
                const u32 written = writer(data, length < 0x401u ? length : 0x400u);
                if (signed_of(written) <= 0) {
                    return fail();
                }
                length -= written;
                data += written;
                const u32 remaining = word(game, request + 8u) - written;
                put(game, request + 8u, remaining);
                if (remaining == 0u) {
                    return 0u;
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
                data = word(game, block);
                length = word(game, block + 4u);
                block += 8u;
            } while (length == 0u);
            for (;;) {  // per chunk of the entry
                const u32 state = u16_at(game, self + 0xCu);
                u32 free_run = word(game, self + 8u);
                u32 consumed;
                u32 advance;
                if ((state & 0x200u) != 0u) {
                    advance = free_run;
                    if (free_run < length && (state & 0x80u) != 0u) {
                        const u32 put_before = word(game, self + 0u);
                        const u32 end_before = word(game, self + 0x10u);
                        const u32 buffer = func_08B796C4(game);
                        free_run = put_before - end_before;  // the delay slot of the call, before it runs
                        const u32 target = free_run + length;
                        const u32 grown = func_08B35EB8(game, buffer, word(game, self + 0x10u), target);
                        if (grown == 0u) {
                            return fail();
                        }
                        put(game, self + 0u, grown + free_run);
                        put(game, self + 0x14u, target);
                        put(game, self + 0x10u, grown);
                        put(game, self + 8u, length);
                        free_run = length;
                        advance = length;
                    }
                    if (length < advance) {
                        advance = length;
                        free_run = length;
                    }
                    copy_from(data, advance);
                    put(game, self + 8u, word(game, self + 8u) - free_run);
                    put(game, self + 0u, word(game, self + 0u) + advance);
                    consumed = length;
                    advance = length;
                } else if (word(game, self + 0x10u) < word(game, self + 0u) && free_run < length) {
                    advance = free_run;
                    copy_from(data, free_run);
                    put(game, self + 0u, word(game, self + 0u) + free_run);
                    if (flush()) {
                        return fail();
                    }
                    consumed = free_run;
                } else if (length < word(game, self + 0x14u)) {
                    copy_from(data, length);
                    put(game, self + 8u, word(game, self + 8u) - length);
                    put(game, self + 0u, word(game, self + 0u) + length);
                    consumed = length;
                    advance = length;
                } else {
                    const u32 written = writer(data, word(game, self + 0x14u));
                    if (signed_of(written) <= 0) {
                        return fail();
                    }
                    consumed = written;
                    advance = written;
                }
                const u32 remaining = word(game, request + 8u) - consumed;
                data += advance;
                length -= advance;
                put(game, request + 8u, remaining);
                if (remaining == 0u) {
                    return 0u;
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
            data = word(game, block);
            length = word(game, block + 4u);
            block += 8u;
        } while (length == 0u);
        find_chunk = true;
        for (;;) {  // per chunk of the entry
            if (find_chunk) {
                const u32 found = func_08B79998(game, data, 0xAu, length);
                chunk_limit = found != 0u ? found - data + 1u : length + 1u;
            }
            const u32 want = length < chunk_limit ? length : chunk_limit;
            const u32 limit = word(game, self + 0x14u);
            const u32 room = word(game, self + 8u) + limit;
            u32 consumed;
            bool flushed = false;
            bool copied = false;
            if (word(game, self + 0x10u) < word(game, self + 0u) && signed_of(room) < signed_of(want)) {
                copy_from(data, room);
                put(game, self + 0u, word(game, self + 0u) + room);
                if (flush()) {
                    return fail();
                }
                chunk_limit -= room;
                consumed = room;
                copied = true;
                if (chunk_limit == 0u) {
                    if (flush()) {
                        return fail();
                    }
                    flushed = true;
                }
            }
            if (!copied) {
                if (signed_of(want) < signed_of(limit)) {
                    copy_from(data, want);
                    put(game, self + 8u, word(game, self + 8u) - want);
                    put(game, self + 0u, word(game, self + 0u) + want);
                    consumed = want;
                } else {
                    const u32 written = writer(data, limit);
                    if (signed_of(written) <= 0) {
                        return fail();
                    }
                    consumed = written;
                }
                chunk_limit -= consumed;
                if (chunk_limit == 0u) {
                    if (flush()) {
                        return fail();
                    }
                    flushed = true;
                }
            }
            const u32 remaining = word(game, request + 8u) - consumed;
            data += consumed;
            length -= consumed;
            put(game, request + 8u, remaining);
            if (remaining == 0u) {
                return 0u;
            }
            if (length == 0u) break;
            find_chunk = flushed;
        }
    }
}

// Links the object at a0 to the pair (a1, a2) when a2 is set: a1 and a2 are stored at +0x30 and +0x34, unless the second check
// (0x08B35FD8 on a2 with 0x08C96E5C) answers nonzero after the first (0x08B35FD8 on a2 with 0x08CB5E98) did too, which stores
// nothing and returns 0. Otherwise v0 is 0x08CB5E98.
GT_FUNCTION(0x08B796E8u, func_08B796E8, Word, (Game &game, u32 self, u32 a1_value, u32 a2_value)) {
    constexpr u32 kDefault = 0x08CB5E98u;
    u32 result = kDefault;
    Frame frame(game, 0x20u);
    if (a2_value != 0u) {
        const u32 first = gt_libc_strcmp(game, a2_value, kDefault);
        bool store = true;
        if (first != 0u) {
            const u32 second = gt_libc_strcmp(game, a2_value, 0x08C96E5Cu);
            if (second != 0u) {
                store = false;
                result = 0u;
            }
        }
        if (store) {
            put(game, self + 0x34u, a2_value);
            put(game, self + 0x30u, a1_value);
        }
    }
    return result;
}

GT_FUNCTION(0x08B7977Cu, func_08B7977C, Word, (Game &game)) {
    return word(game, 0x08CE11F8u);
}

// 0x08B79788: v0 = the address 0x08C96E60 (a table).
GT_FUNCTION(0x08B79788u, func_08B79788, Word, (Game &)) {
    return 0x08C96E60u;
}

GT_FUNCTION(0x08B79794u, func_08B79794, Word, (Game &game, u32 self, u32 second)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08B796C4(game);
    }
    return func_08B796E8(game, result, self, second);
}

// 0x08B797D0: 0x08B796C4() answers the pointer the tail call 0x08B79788 goes on with in a0; the delay slot of the `j`
// restores sp, so the frame is gone before the tail call.
GT_FUNCTION(0x08B797D0u, func_08B797D0, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08B796C4(game);
    }
    return func_08B79788(game);
}

// Gives the stream its buffer. Flag 2 (halfword at +0xC): the one-byte area inside the object at +0x43. Otherwise the descriptor at +0xE
// is statted to pick the flags, and a 0x400-byte buffer is allocated (the small area if that fails); a character device may set flag 1.
GT_FUNCTION(0x08B797F0u, func_08B797F0, Void, (Game &game, u32 stream)) {
    Frame frame(game, 0x50u);
    const auto flags = [&]() -> u32 { return u16_at(game, stream + 0xCu); };
    const auto set_flags = [&](u32 value) { put16(game, stream + 0xCu, value); };
    const auto small_area = [&]() {
        put(game, stream + 0x14u, 1u);
        put(game, stream + 0x10u, stream + 0x43u);
        put(game, stream, stream + 0x43u);
    };
    if ((flags() & 2u) != 0u) {
        small_area();
        return;
    }
    const s32 descriptor = s16_at(game, stream + 0xEu);
    bool interactive = false;
    bool regular_file = false;
    if (descriptor >= 0) {
        const u32 owner = func_08B796C4(game);
        const u32 status = func_08B78EC8(game, owner, static_cast<u32>(s16_at(game, stream + 0xEu)), frame.at(0u));
        if (static_cast<s32>(status) >= 0) {
            const u32 mode = word(game, frame.at(4u)) & 0xF000u;
            interactive = mode == 0x2000u;
            regular_file = mode == 0x8000u;
        }
    }
    if (regular_file && word(game, stream + 0x28u) == 0x08B7B804u) {
        put(game, stream + 0x4Cu, 0x400u);
        set_flags(flags() | 0x400u);
    } else {
        set_flags(flags() | 0x800u);
    }
    const u32 owner = func_08B796C4(game);
    const u32 buffer = gt_libc_malloc_r(game, owner, 0x400u);
    if (buffer == 0u) {
        set_flags(flags() | 2u);
        small_area();
        return;
    }
    const u32 owner_again = func_08B796C4(game);
    const u32 value = flags() | 0x80u;
    put(game, owner_again + 0x3Cu, 0x08B785A4u);
    set_flags(value);
    put(game, stream + 0x10u, buffer);
    put(game, stream + 0x14u, 0x400u);
    put(game, stream, buffer);
    if (!interactive) return;
    if (func_08B779E8(game) == 0u) return;
    set_flags(flags() | 1u);
}

// func_08B79F58(key = a0, value = a1): a table of 32 slots per cell (cell[0] = next cell, value at cell + 4 + 4 * (key % 32), key at cell + 0x84 + 4 * (key % 32)), the first cell at D_08D72D1C, filled under sceKernelCpuSuspendIntr: value[0x37C] = key; the first cell whose slot is empty takes (value, key) and answers 0, a cell whose slot already holds the key answers -1 (nothing changes), and when the chain ends a new 0x104-byte cell (func_08B35DAC(D_08CE0E60, 0x104), cleared with func_08B36018) takes the pair and is linked at the last cell's [0] under a second suspend / resume.
GT_FUNCTION(0x08B79F58u, func_08B79F58, Word, (Game &game, u32 key, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 mask = call_address(game, 0x08C7A888u, {key, value}).v0;
    const u32 sign = static_cast<u32>(signed_of(key) >> 31) >> 27;
    const u32 slot = ((key + sign) & 0x1Fu) - sign;
    const u32 offset = slot << 2;  // s2
    u32 cell = 0x08D72D1Cu;
    put(game, value + 0x37Cu, key);
    for (;;) {
        const u32 entry = cell + offset;
        const u32 stored = word(game, entry + 0x84u);
        if (stored == 0u) {
            put(game, entry + 4u, value);
            put(game, entry + 0x84u, key);
            call_address(game, 0x08C7A8A8u, {mask});
            return 0u;
        }
        if (key == stored) {
            call_address(game, 0x08C7A8A8u, {mask});
            return 0xFFFFFFFFu;
        }
        const u32 next = word(game, cell);
        if (next == 0u) break;
        cell = next;
    }
    call_address(game, 0x08C7A8A8u, {mask});
    const u32 fresh = gt_libc_malloc_r(game, word(game, 0x08CE0E60u), 0x104u);
    gt_libc_memset(game, fresh, 0u, 0x104u);
    put(game, fresh + offset + 4u, value);
    put(game, fresh + offset + 0x84u, key);
    const u32 second = call_address(game, 0x08C7A888u, {}).v0;
    put(game, cell, fresh);  // the delay slot of the jal
    call_address(game, 0x08C7A8A8u, {second});
    return 0u;
}

GT_FUNCTION(0x08B7A2C8u, func_08B7A2C8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        const u32 first = a1;
        const u32 second = a2;
        const u32 third = a3;
        put(game, 0x08D774A8u, 0u);
        const u32 result = func_08B7748C(game, first, second, third);
        if (result == 0xFFFFFFFFu) {
            const u32 error = word(game, 0x08D774A8u);
            if (error != 0u) put(game, out, error);
        }
        return result;
    }
}

// Records an owner and a cleared word on the object the getter returns.
GT_FUNCTION(0x08B7AD14u, func_08B7AD14, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x10u);
    const u32 object = func_08B796C4(game);
    put(game, object + 0xA8u, owner);
    put(game, object + 0xACu, 0u);
    return object;
}

// 0x08B7AFDC (a0 = object): a null object is replaced by 0x08B796C4(). Each node of the list at +0x148 has a callback
// count at +4 and the callbacks at +8 upward; they run from the last down to the first (a0 as it came in), then the next
// node. The word at +0x3C, when set, is tail called with this. v0 = the last callback's result (or (count-1)<<2 for an
// empty node, or 0x08B796C4's result when nothing runs).
GT_FUNCTION(0x08B7AFDCu, func_08B7AFDC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (self == 0u) {
        self = func_08B796C4(game);
    }
    u32 node = word(game, self + 0x148u);
    while (node != 0u) {
        const u32 count = word(game, node + 4u);
        const u32 last = count - 1u;
        if (static_cast<s32>(last) < 0) {
        } else {
            u32 slot = node + (last << 2) + 8u;
            u32 index = 0u;
            do {
                const u32 target = word(game, slot);
                index += 1u;
                slot -= 4u;
                call_pointer(game, target, {});
            } while (count != index);
        }
        node = word(game, node);
    }
    const u32 tail = word(game, self + 0x3Cu);
    if (tail == 0u) return;
    frame.close();
    call_address(game, tail, {self});
}

// 0x08B7B298 (a0 = a reader: the position at +0, the remaining count at +4; v0 = the byte or -1): 0x08B7B0CC(object) nonzero
// gives 0xFFFFFFFF, otherwise the byte at the position, which advances with the count decremented.
GT_FUNCTION(0x08B7B298u, func_08B7B298, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (func_08B7B0CC(game, self) != 0u) {
            return 0xFFFFFFFFu;
        }
        const u32 position = word(game, self);
        put(game, self + 4u, word(game, self + 4u) - 1u);
        put(game, self, position + 1u);
        return u8_at(game, position);
    }
}

// ---------------------------------------------------------------------------------------------------
// 0x08B7B3C0 (a0 = stdio record, a1 = buffer or 0, a2 = mode, a3 = size): setvbuf over the record the
// stdio globals point at: +0/+0x10 the buffer, +4 read count, +8 write count, +0xC the flags (0x80 =
// the buffer is ours, 0x8 = unbuffered-ish, 0x1/0x2 the mode bits), +0x14 the size, +0x18 the line
// buffer size, +0x43 the one-byte buffer. The globals' +0x38 slot decides whether stdio is set up
// (0x08B78430 when it is not); the globals' +0x3C receives 0x08B785A4 on the buffer path.
// Modes 3 and up and a negative size answer -1; a mode-2 record works on the one-byte buffer; a 0
// buffer allocates (size, or 0x400 when 0, and 0x400 again when that fails, which answers -1).
// v0 = 0 on success, -1 on the failures above.
GT_FUNCTION(0x08B7B3C0u, func_08B7B3C0, Void, (Game &game, u32 record, u32 buffer, u32 mode, u32 size)) {
    Frame frame(game, 0x20u);
    u32 globals = func_08B796C4(game);
    if (word(game, globals + 0x38u) == 0u) {
        globals = func_08B796C4(game);
        func_08B78430(game, globals);
    }
    if (mode >= 3u) {
        return;
    }
    if (static_cast<s32>(size) < 0) {
        return;
    }
    func_08B7807C(game, record);
    u32 flags = u16_at(game, record + 0xCu);
    put(game, record + 4u, 0u);
    put(game, record + 0x18u, 0u);
    if ((flags & 0x80u) != 0u) {
        // The record owns its buffer: release it and forget it.
        globals = func_08B796C4(game);
        func_08B354A4(game, globals, word(game, record + 0x10u));
        flags = u16_at(game, record + 0xCu);
        put(game, record + 0x10u, 0u);
    }
    flags &= 0xFFFFFF7Cu;  // the asm's mask: -0x84
    put16(game, record + 0xCu, flags);
    if (mode == 2u) {
        // The one-byte buffer at +0x43.
        put16(game, record + 0xCu, flags | 2u);
        put(game, record + 0x14u, 1u);
        put(game, record + 0x10u, record + 0x43u);
        put(game, record + 8u, 0u);
        put(game, record, record + 0x43u);
        return;
    }
    if (buffer == 0u) {
        if (size == 0u) size = 0x400u;  // the asm writes the default into the size itself
        const u32 wanted = size;
        u32 block = static_cast<u32>(gt_libc_malloc(game, wanted));
        if (block == 0u) {
            block = static_cast<u32>(gt_libc_malloc(game, 0x400u));
            if (block == 0u) {
                // Read again: the two allocations may have changed the flags.
                put16(game, record + 0xCu, u16_at(game, record + 0xCu) | 2u);
                put(game, record + 0x14u, 1u);
                put(game, record + 0x10u, record + 0x43u);
                put(game, record + 8u, 0u);
                put(game, record, record + 0x43u);
                return;
            }
            size = 0x400u;
        }
        buffer = block;
        flags = u16_at(game, record + 0xCu) | 0x80u;
        put16(game, record + 0xCu, flags);
    }
    if (mode != 0u) {
        // Line buffered: the count at +0x18 is minus the size, and bit 0 goes on.
        put(game, record + 0x18u, buffer != 0u ? 0u - size : 0u);
        flags |= 1u;
        put16(game, record + 0xCu, flags);
    }
    // The buffer goes in place through the stdio globals.
    globals = func_08B796C4(game);
    flags = u16_at(game, record + 0xCu);
    put(game, globals + 0x3Cu, 0x08B785A4u);
    put(game, record + 0x10u, buffer);
    put(game, record, buffer);
    put(game, record + 0x14u, size);
    if ((flags & 8u) != 0u) put(game, record + 8u, (flags & 3u) == 0u ? size : 0u);
}

GT_FUNCTION(0x08B7B5D0u, func_08B7B5D0, Word, (Game &)) {
    return 0u;
}

// 0x08B181E0: clears +0x1874, func_08B24D6C(this), the virtual at slot 0x18; func_08B7B2E4(this + 0x1878): 2 returns, 0 also calls
// func_08B25968(this); any other answer ends with the virtual at slot 0x1C(this, 1).
// 0x08B322CC: a chain of calls that each must succeed (a negative answer ends the chain); the last handle goes to 0x08CE0C88; v0 = 1 / 0.
// 0x08B7B780: when bit 8 of the half at +0xC is set, func_08B807FC(func_08B796C4(), half at +0xE, 0, 2); bit 12 cleared; tail call
// func_08B80438(func_08B796C4(), half at +0xE, a1, a2).
GT_FUNCTION(0x08B7B780u, func_08B7B780, Word, (Game &game, u32 self, u32 first, u32 second)) {
    u32 flags = u16_at(game, self + 0xCu);
    u32 handle;
    {
        Frame frame(game, 0x10u);
        if ((flags & 0x100u) != 0u) {
            const u32 state = func_08B796C4(game);
            func_08B807FC(game, state, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0xEu))))), 0u, 2u);
            flags = u16_at(game, self + 0xCu);
        }
        put16(game, self + 0xCu, static_cast<u16>(flags & ~(1u << 12)));
        handle = func_08B796C4(game);
    }
    return func_08B80438(game, handle, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0xEu))))), first, second);
}

// func_08B7B9AC(dest): strcat. The end of the string at dest (the first zero byte; the asm tests four bytes at a time once dest is aligned, which finds the same byte) is passed to
// func_08B7BB6C(end, src) (a1 stays the caller's); the answer is dest.
GT_FUNCTION(0x08B7B9ACu, func_08B7B9AC, Void, (Game &game, u32 dest, u32 a1)) {
    Frame frame(game, 0x10u);
    u32 end = dest;
    while (u8_at(game, end) != 0u) ++end;
    func_08B7BB6C(game, end, a1);
}

// func_08B7BA50(s, c): strchr: the address of the first byte equal to the low byte of c (the terminating 0 counts), or 0. The asm scans a word at a time when s is aligned; the result is the same as a byte scan.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a match (`beq a3,v1` to the return of the pointer); the compared cases run to the terminating 0 and answer 0.
GT_FUNCTION(0x08B7BA50u, func_08B7BA50, Word, (Game &game, u32 address, u32 a1)) {
    const u32 wanted = a1 & 0xFFu;
    for (;;) {
        const u32 byte = u8_at(game, address);
        if (byte == wanted) {
            return address;
        }
        if (byte == 0u) {
            return 0u;
        }
        ++address;
    }
}

GT_FUNCTION(0x08B7BB64u, func_08B7BB64, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_libc_strcmp(game, a0, a1);
}

// func_08B7BB6C(dst = a0, src = a1): strcpy; the bytes up to and including the first zero are copied (the original copies whole words while none holds a zero byte, then bytes) and v0 = dst.
GT_FUNCTION(0x08B7BB6Cu, func_08B7BB6C, Word, (Game &game, u32 dst, u32 src)) {
    u32 i = 0u;
    for (;;) {
        const u32 c = u8_at(game, src + i);
        put8(game, dst + i, c);
        ++i;
        if (c == 0u) break;
    }
    return dst;
}

} // namespace gt::game
