// Functions from 08B78000 on, in address order.
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B78040u, open_descriptor_stream, Word, (Game &game, u32 self, Ptr<Object_08B77F84_2> second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = libc_reent(game);
    }
    return open_stream_on_descriptor(game, result, self, second);
}

// Initialises the object at a0 as a 0x20-byte record: pointers 0x08B7B898 at +0x2C, 0x08B7B6F0 at +0x20, 0x08B7B780 at +0x24
// and 0x08B7B804 at +0x28; halfwords value at +0xC and halfword_e at +0xE; zero words at +0, +4, +8, +0x10, +0x14, +0x18; self at +0x1C.
GT_FUNCTION(0x08B78360u, construct_context_registered_object, Void, (Game &game, Ptr<Object_08B78360> self, u32 value, u32 halfword_e)) {
    self->f2C = 0x08B7B898u;
    self->f20 = 0x08B7B6F0u;
    self->fC = value;
    self->fE = halfword_e;
    self->f24 = 0x08B7B780u;
    self->f28 = 0x08B7B804u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = self;
}

// func_08808608 with other constants:
GT_FUNCTION(0x08B785A4u, func_08B785A4, Word, (Game &game, u32 block)) {
    return for_each_live_record(game, block, 0x08B7807Cu);
}

GT_FUNCTION(0x08B78750u, open_stream_for_current_thread, Word, (Game &game, u32 self, Ptr<Object_08B77F84_2> second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = libc_reent(game);
    }
    return open_file_stream(game, result, self, second);
}

// 0x08B78E7C (a0, a1, a2): 0x08B796C4(a0, a1, a2) gives the value the tail call to 0x08B789A4(value, a0, a1, a2) starts from.
GT_FUNCTION(0x08B78E7Cu, seek_stream_3, Word, (Game &game, Ptr<Object_08B6197C_1> self, u32 second, u32 third)) {
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        value = libc_reent(game);
    }
    return seek_stream_reentrant(game, value, self, second, third);
}

// makes the call and, when it fails and has left an error number, stores that number in `errno_out`
GT_FUNCTION(0x08B78EC8u, call_and_store_error, Word, (Game &game, Ptr<Object_08B78EC8> errno_out, u32 handle, u32 record)) {
    GT_FRAME(0x10u);
    g_stored_errno = 0u;
    const u32 result = func_08B779D8(game, handle, record);
    if (result == 0xFFFFFFFFu) {
        const u32 error = g_stored_errno;
        if (error != 0u) errno_out->error_code = error;
    }
    return result;
}

// Put-area copy in the style of xsputn: self holds the stream (put +0, free run +8, flags +0xC, end +0x10, size +0x14, writer +0x1C / +0x24);
// request holds {entry array +0, byte count +8}. Returns 0 when all is taken, -1 on failure.
GT_FUNCTION(0x08B79074u, write_vectors_to_stream, Word, (Game &game, Ptr<Object_08B6197C_1> self, Ptr<Object_08B79074_1> request)) {
    GT_FRAME(0x30u);
    if (request->f8 == 0u) {
        return 0u;
    }
    const auto fail = [&] {
        self->flags |= 0x40u;
        return 0xFFFFFFFFu;
    };
    const auto copy_from = [&](Ptr<u8> source, u32 count) { gt_libc_memmove(game, address_of(self->cursor->f0[0u]), source, count); };
    const auto flush = [&] { return flush_stream_2(game, self) != 0u; };
    const auto writer = [&](u32 source, u32 count) {
        return call_pointer(game, self->writer, {self->handle, source, count}).v0;
    };
    u32 flags = self->flags;
    if ((flags & 8u) == 0u || self->buffer_start == 0u) {
        if (prepare_stream_for_writing_2(game, self) != 0u) {
            return 0xFFFFFFFFu;  // no error flag on this path
        }
        flags = self->flags;
    }
    Ptr<Object_08B79074_block> block = request->block;
    if ((flags & 2u) != 0u) {
        // The writer path: each entry, at most 0x400 bytes a call, until the request is satisfied or the writer stops.
        u32 data;
        u32 length;
        for (;;) {
            data = block->f0;
            length = block->length;
            ++block;
            while (length == 0u) {
                data = block->f0;
                length = block->length;
                ++block;
            }
            for (;;) {
                const u32 written = writer(data, length < 0x401u ? length : 0x400u);
                if (signed_of(written) <= 0) {
                    return fail();
                }
                length -= written;
                data += written;
                const u32 remaining = request->f8 - written;
                request->f8 = remaining;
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
                data = block->f0;
                length = block->length;
                ++block;
            } while (length == 0u);
            for (;;) {  // per chunk of the entry
                const u32 state = self->flags;
                u32 free_run = self->free_space;
                u32 consumed;
                u32 advance;
                if ((state & 0x200u) != 0u) {
                    advance = free_run;
                    if (free_run < length && (state & 0x80u) != 0u) {
                        const Ptr<Object_08B7B3C0_1> put_before = self->cursor;
                        const Ptr<Object_08B7B3C0_1> end_before = self->buffer_start;
                        const u32 buffer = libc_reent(game);
                        free_run = put_before - end_before;  // the delay slot of the call, before it runs
                        const u32 target = free_run + length;
                        const Ptr<Object_08B7B3C0_1> grown = func_08B35EB8(game, buffer, address_of(self->buffer_start->f0[0u]), target);
                        if (grown == 0u) {
                            return fail();
                        }
                        self->cursor = grown + free_run;
                        self->capacity = target;
                        self->buffer_start = grown;
                        self->free_space = length;
                        free_run = length;
                        advance = length;
                    }
                    if (length < advance) {
                        advance = length;
                        free_run = length;
                    }
                    copy_from(data, advance);
                    self->free_space -= free_run;
                    self->cursor = self->cursor + advance;
                    consumed = length;
                    advance = length;
                } else if (self->buffer_start < self->cursor && free_run < length) {
                    advance = free_run;
                    copy_from(data, free_run);
                    self->cursor = self->cursor + free_run;
                    if (flush()) {
                        return fail();
                    }
                    consumed = free_run;
                } else if (length < self->capacity) {
                    copy_from(data, length);
                    self->free_space -= length;
                    self->cursor = self->cursor + length;
                    consumed = length;
                    advance = length;
                } else {
                    const u32 written = writer(data, self->capacity);
                    if (signed_of(written) <= 0) {
                        return fail();
                    }
                    consumed = written;
                    advance = written;
                }
                const u32 remaining = request->f8 - consumed;
                data += advance;
                length -= advance;
                request->f8 = remaining;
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
            data = block->f0;
            length = block->length;
            ++block;
        } while (length == 0u);
        find_chunk = true;
        for (;;) {  // per chunk of the entry
            if (find_chunk) {
                const u32 found = find_byte_in_memory(game, data, 0xAu, length);
                chunk_limit = found != 0u ? found - data + 1u : length + 1u;
            }
            const u32 want = length < chunk_limit ? length : chunk_limit;
            const u32 limit = self->capacity;
            const u32 room = self->free_space + limit;
            u32 consumed;
            bool flushed = false;
            bool copied = false;
            if (self->buffer_start < self->cursor && signed_of(room) < signed_of(want)) {
                copy_from(data, room);
                self->cursor = self->cursor + room;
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
                    self->free_space -= want;
                    self->cursor = self->cursor + want;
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
            const u32 remaining = request->f8 - consumed;
            data += consumed;
            length -= consumed;
            request->f8 = remaining;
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
GT_FUNCTION(0x08B796E8u, set_name_if_recognized, Word, (Game &game, Ptr<Object_08B796E8> self, u32 a1_value, Ptr<u8> a2_value)) {
    constexpr u32 kDefault = table_default_name;
    u32 result = kDefault;
    GT_FRAME(0x20u);
    if (a2_value != 0u) {
        const u32 first = gt_libc_strcmp(game, a2_value, kDefault);
        bool store = true;
        if (first != 0u) {
            const u32 second = gt_libc_strcmp(game, a2_value, table_recognized_name);
            if (second != 0u) {
                store = false;
                result = 0u;
            }
        }
        if (store) {
            self->f34 = a2_value;
            self->f30 = a1_value;
        }
    }
    return result;
}

GT_FUNCTION(0x08B7977Cu, func_08B7977C, Word, (Game &game)) {
    return g_08CE11F8;
}

// 0x08B79788: v0 = the address 0x08C96E60 (a table).
GT_FUNCTION(0x08B79788u, func_08B79788, Word, (Game &)) {
    return data_08C96E60;
}

GT_FUNCTION(0x08B79794u, set_name_if_known, Word, (Game &game, u32 self, Ptr<u8> second)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = libc_reent(game);
    }
    return set_name_if_recognized(game, result, self, second);
}

// 0x08B797D0: 0x08B796C4() answers the pointer the tail call 0x08B79788 goes on with in a0; the delay slot of the `j`
// restores sp, so the frame is gone before the tail call.
GT_FUNCTION(0x08B797D0u, call_with_thread_record, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        libc_reent(game);
    }
    return func_08B79788(game);
}

// Gives the stream its buffer. Flag 2 (halfword at +0xC): the one-byte area inside the object at +0x43. Otherwise the descriptor at +0xE
// is statted to pick the flags, and a 0x400-byte buffer is allocated (the small area if that fails); a character device may set flag 1.
GT_FUNCTION(0x08B797F0u, allocate_stream_buffer, Void, (Game &game, Ptr<Object_08B6197C_1> stream)) {
    GT_FRAME(0x50u);
    const auto flags = [&]() -> u32 { return stream->flags; };
    const auto set_flags = [&](u32 value) { stream->flags = value; };
    const auto small_area = [&]() {
        stream->capacity = 1u;
        stream->buffer_start = stream + 0x43u;
        stream->cursor = stream + 0x43u;
    };
    if ((flags() & 2u) != 0u) {
        small_area();
        return;
    }
    const s32 descriptor = stream->descriptor;
    bool interactive = false;
    bool regular_file = false;
    if (descriptor >= 0) {
        const u32 owner = libc_reent(game);
        const u32 status = call_and_store_error(game, owner, static_cast<u32>(stream->descriptor), frame.at(0u));
        if (static_cast<s32>(status) >= 0) {
            const u32 mode = word(game, frame.at(4u)) & 0xF000u;
            interactive = mode == 0x2000u;
            regular_file = mode == 0x8000u;
        }
    }
    if (regular_file && stream->seek == 0x08B7B804u) {
        stream->ungetc_buffer.fC = 0x400u;
        set_flags(flags() | 0x400u);
    } else {
        set_flags(flags() | 0x800u);
    }
    const u32 owner = libc_reent(game);
    const Ptr<Object_08B7B3C0_1> buffer = gt_libc_malloc_r(game, owner, 0x400u);
    if (buffer == 0u) {
        set_flags(flags() | 2u);
        small_area();
        return;
    }
    const Ptr<Object_08B797F0_owner_again> owner_again = libc_reent(game);
    const u32 value = flags() | 0x80u;
    owner_again->f3C = 0x08B785A4u;
    set_flags(value);
    stream->buffer_start = buffer;
    stream->capacity = 0x400u;
    stream->cursor = buffer;
    if (!interactive) return;
    if (func_08B779E8(game) == 0u) return;
    set_flags(flags() | 1u);
}

// insert_thread_record(key = a0, value = a1): a table of 32 slots per cell (cell[0] = next cell, value at cell + 4 + 4 * (key % 32), key at cell + 0x84 + 4 * (key % 32)), the first cell at D_08D72D1C, filled under sceKernelCpuSuspendIntr: value[0x37C] = key; the first cell whose slot is empty takes (value, key) and answers 0, a cell whose slot already holds the key answers -1 (nothing changes), and when the chain ends a new 0x104-byte cell (gt_libc_malloc_r(D_08CE0E60, 0x104), cleared with gt_libc_memset) takes the pair and is linked at the last cell's [0] under a second suspend / resume.
GT_FUNCTION(0x08B79F58u, insert_thread_record, Word, (Game &game, u32 key, Ptr<Object_08B79F58_1> value)) {
    GT_FRAME(0x20u);
    const u32 mask = platform::cpu_suspend_intr(game);
    const u32 sign = static_cast<u32>(signed_of(key) >> 31) >> 27;
    const u32 slot = ((key + sign) & 0x1Fu) - sign;
    const u32 offset = slot << 2;  // s2
    Ptr<Object_08B79F58_cell> cell = pointer_cast<Object_08B79F58_cell>(&g_thread_record_chain);
    value->key = key;
    for (;;) {
        const Ptr<Object_08B79F58_entry> entry = cell + offset;
        const u32 stored = entry->key;
        if (stored == 0u) {
            entry->f4 = value;
            entry->key = key;
            platform::cpu_resume_intr(game, mask);
            return 0u;
        }
        if (key == stored) {
            platform::cpu_resume_intr(game, mask);
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08B79F58_cell> next = cell->next;
        if (next == 0u) break;
        cell = next;
    }
    platform::cpu_resume_intr(game, mask);
    const Ptr<Object_08B79F58_cell> fresh = gt_libc_malloc_r(game, g_default_thread_data, 0x104u);
    gt_libc_memset(game, pointer_cast<u8>(fresh), 0u, 0x104u);
    put(game, fresh + offset + 4u, value);
    put(game, fresh + offset + 0x84u, key);
    const u32 second = platform::cpu_suspend_intr(game);
    cell->next = fresh;  // the delay slot of the jal
    platform::cpu_resume_intr(game, second);
    return 0u;
}

// makes the call and, when it fails and has left an error number, stores that number in `errno_out`
GT_FUNCTION(0x08B7A2C8u, open_file_storing_errno, Word, (Game &game, Ptr<Object_08B7865C> errno_out, u32 path, u32 flags, u32 mode)) {
    GT_FRAME(0x10u);
    g_stored_errno = 0u;
    const u32 result = open_path_translate_flags(game, path, flags, mode);
    if (result == 0xFFFFFFFFu) {
        const u32 error = g_stored_errno;
        if (error != 0u) errno_out->error_number = error;
    }
    return result;
}

// Records an owner and a cleared word on the object the getter returns.
GT_FUNCTION(0x08B7AD14u, seed_random, Word, (Game &game, u32 owner)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B7AD14_result> object = libc_reent(game);
    object->owner = owner;
    object->fAC = 0u;
    return object;
}

// 0x08B7AFDC (a0 = object): a null object is replaced by 0x08B796C4(). Each node of the list at +0x148 has a callback
// count at +4 and the callbacks at +8 upward; they run from the last down to the first (a0 as it came in), then the next
// node. The word at +0x3C, when set, is tail called with this. v0 = the last callback's result (or (count-1)<<2 for an
// empty node, or 0x08B796C4's result when nothing runs).
GT_FUNCTION(0x08B7AFDCu, run_exit_callbacks, Void, (Game &game, Ptr<Object_08B7AFDC> self)) {
    GT_FRAME(0x20u);
    if (self == 0u) {
        self = libc_reent(game);
    }
    Ptr<Object_08B7AFDC_node> node = self->callback_list;
    while (node != 0u) {
        const u32 count = node->count;
        const u32 last = count - 1u;
        if (static_cast<s32>(last) < 0) {
        } else {
            u32 slot = node + (last << 2) + 8u;
            u32 index = 0u;
            do {
                const u32 target = *Ptr<u32>{slot};
                index += 1u;
                slot -= 4u;
                call_pointer(game, target, {});
            } while (count != index);
        }
        node = node->next;
    }
    const u32 tail = self->tail;
    if (tail == 0u) return;
    frame.close();
    call_address(game, tail, {self});
}

// 0x08B7B298 (a0 = a reader: the position at +0, the remaining count at +4; v0 = the byte or -1): 0x08B7B0CC(object) nonzero
// gives 0xFFFFFFFF, otherwise the byte at the position, which advances with the count decremented.
GT_FUNCTION(0x08B7B298u, read_stream_byte, Word, (Game &game, Ptr<Object_08B6197C_1> self)) {
    {
        GT_FRAME(0x10u);
        if (refill_read_buffer(game, self) != 0u) {
            return 0xFFFFFFFFu;
        }
        const Ptr<Object_08B7B3C0_1> position = self->cursor;
        self->unread_count -= 1u;
        self->cursor = position + 1u;
        return position->f0[0u];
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
GT_FUNCTION(0x08B7B3C0u, set_stream_buffer_2, Void, (Game &game, Ptr<Object_08B6197C_1> record, Ptr<Object_08B7B3C0_1> buffer, u32 mode, u32 size)) {
    GT_FRAME(0x20u);
    u32 globals = libc_reent(game);
    if (Ptr<Object_08B35E30>(globals)->initialized == 0u) {
        globals = libc_reent(game);
        initialize_standard_streams(game, globals);
    }
    if (mode >= 3u) {
        return;
    }
    if (static_cast<s32>(size) < 0) {
        return;
    }
    flush_stream_2(game, record);
    u32 flags = record->flags;
    record->unread_count = 0u;
    record->f18 = 0u;
    if ((flags & 0x80u) != 0u) {
        // The record owns its buffer: release it and forget it.
        globals = libc_reent(game);
        func_08B354A4(game, globals, record->buffer_start);
        flags = record->flags;
        record->buffer_start = 0u;
    }
    flags &= 0xFFFFFF7Cu;  // the asm's mask: -0x84
    record->flags = flags;
    if (mode == 2u) {
        // The one-byte buffer at +0x43.
        record->flags = flags | 2u;
        record->capacity = 1u;
        record->buffer_start = record + 0x43u;
        record->free_space = 0u;
        record->cursor = record + 0x43u;
        return;
    }
    if (buffer == 0u) {
        if (size == 0u) size = 0x400u;  // the asm writes the default into the size itself
        const u32 wanted = size;
        Ptr<Object_08B7B3C0_1> block = static_cast<u32>(gt_libc_malloc(game, wanted));
        if (block == 0u) {
            block = static_cast<u32>(gt_libc_malloc(game, 0x400u));
            if (block == 0u) {
                // Read again: the two allocations may have changed the flags.
                record->flags |= 2u;
                record->capacity = 1u;
                record->buffer_start = record + 0x43u;
                record->free_space = 0u;
                record->cursor = record + 0x43u;
                return;
            }
            size = 0x400u;
        }
        buffer = block;
        flags = record->flags | 0x80u;
        record->flags = flags;
    }
    if (mode != 0u) {
        // Line buffered: the count at +0x18 is minus the size, and bit 0 goes on.
        record->f18 = buffer != 0u ? 0u - size : 0u;
        flags |= 1u;
        record->flags = flags;
    }
    // The buffer goes in place through the stdio globals.
    globals = libc_reent(game);
    flags = record->flags;
    Ptr<Object_08B7B3C0_globals>(globals)->f3C = 0x08B785A4u;
    record->buffer_start = buffer;
    record->cursor = buffer;
    record->capacity = size;
    if ((flags & 8u) != 0u) record->free_space = (flags & 3u) == 0u ? size : 0u;
}

GT_FUNCTION(0x08B7B5D0u, func_08B7B5D0, Word, (Game &)) {
    return 0u;
}

// 0x08B181E0: clears +0x1874, func_08B24D6C(this), the virtual at slot 0x18; func_08B7B2E4(this + 0x1878): 2 returns, 0 also calls
// inflate_compressed_stream(this); any other answer ends with the virtual at slot 0x1C(this, 1).
// 0x08B322CC: a chain of calls that each must succeed (a negative answer ends the chain); the last handle goes to 0x08CE0C88; v0 = 1 / 0.
// 0x08B7B780: when bit 8 of the half at +0xC is set, seek_file_storing_errno(libc_reent(), half at +0xE, 0, 2); bit 12 cleared; tail call
// write_file_storing_errno(libc_reent(), half at +0xE, a1, a2).
GT_FUNCTION(0x08B7B780u, write_to_stream_file, Word, (Game &game, Ptr<Object_08B7B780> self, u32 first, u32 second)) {
    u32 flags = self->flags;
    u32 handle;
    {
        GT_FRAME(0x10u);
        if ((flags & 0x100u) != 0u) {
            const u32 state = libc_reent(game);
            seek_file_storing_errno(game, state, static_cast<u32>(static_cast<s32>(static_cast<s16>(self->fE))), 0u, 2u);
            flags = self->flags;
        }
        self->flags = static_cast<u16>(flags & ~(1u << 12));
        handle = libc_reent(game);
    }
    return write_file_storing_errno(game, handle, static_cast<u32>(static_cast<s32>(static_cast<s16>(self->fE))), first, second);
}

// append_c_string_at_end(dest): strcat. The end of the string at dest (the first zero byte; the asm tests four bytes at a time once dest is aligned, which finds the same byte) is passed to
// libc_strcpy(end, src) (src stays the caller's); the answer is dest.
GT_FUNCTION(0x08B7B9ACu, append_c_string_at_end, Void, (Game &game, Ptr<u8> dest, u32 src)) {
    GT_FRAME(0x10u);
    u32 end = dest;
    while (*Ptr<u8>{end} != 0u) ++end;
    libc_strcpy(game, end, src);
}

// find_char_in_string(s, c): strchr: the address of the first byte equal to the low byte of c (the terminating 0 counts), or 0. The asm scans a word at a time when s is aligned; the result is the same as a byte scan.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a match (`beq a3,v1` to the return of the pointer); the compared cases run to the terminating 0 and answer 0.
GT_FUNCTION(0x08B7BA50u, find_char_in_string, Word, (Game &game, u32 address, u32 wanted_word)) {
    const u32 wanted = wanted_word & 0xFFu;
    for (;;) {
        const u32 byte = *Ptr<u8>{address};
        if (byte == wanted) {
            return address;
        }
        if (byte == 0u) {
            return 0u;
        }
        ++address;
    }
}

GT_FUNCTION(0x08B7BB64u, func_08B7BB64, Word, (Game &game, Ptr<u8> left_string, Ptr<u8> right_string)) {
    return gt_libc_strcmp(game, left_string, right_string);
}

// libc_strcpy(dst = a0, src = a1): strcpy; the bytes up to and including the first zero are copied (the original copies whole words while none holds a zero byte, then bytes) and v0 = dst.
GT_FUNCTION(0x08B7BB6Cu, libc_strcpy, Word, (Game &game, u32 dst, u32 src)) {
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
