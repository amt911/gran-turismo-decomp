// Functions from 088EC000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x088EC09C (a0 = object): read the count through 0x08B0979C / 0x08B099A4 and return 4 when the
// +0xAC virtual reports, 3 when neither +0xB8 nor the 0x560 limit trips, and 0 with a 0x08B0A998
// tick (0x2E or 0x2D) otherwise.
GT_FUNCTION(0x088EC09Cu, func_088EC09C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 block = func_08B0979C(game);
    const u32 count = func_08B099A4(game, block, 0u);
    const u32 total = (count << 6) - (count << 2);
    const u32 object = word(game, self + 0x538u);
    const u32 first = call_pointer(game, word(game, word(game, object) + 0xACu), {object}).v0;
    if (first != 0u) { low_word_before(game, 4u); return 4u;  }
    const u32 object2 = word(game, self + 0x538u);
    const u32 second = call_pointer(game, word(game, word(game, object2) + 0xB8u), {object2}).v0;
    if (second != 0u) {
        func_08B0A998(game, 0x2Eu);
        return 0u;
    }
    if (total < word(game, self + 0x560u)) {
        func_08B0A998(game, 0x2Du);
        return 0u;
    }
    return 3u;
}

// 0x088EC328 (a0 = index, a1 = value, a2 = object): call the +0x74 virtual, store a1 and the result in the a0*4-selected
// slot at +0x598/+0x5A8, then tail-call 0x08B0A338 with the +0xB and +0x38 fields of the stored result.
GT_FUNCTION(0x088EC328u, func_088EC328, Void, (Game &game, u32 index, u32 value, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = self + 0xECu;
    const u32 slot = self + (index << 2);
    const u32 object = word(game, self + 0x538u);
    const u32 result = call_pointer(game, word(game, word(game, object) + 0x74u), {object}).v0;
    gt_libc_page_heap_heap_lock(game, block);
    put(game, slot + 0x598u, value);
    put(game, slot + 0x5A8u, result);  // the sw sits in the 0x08B3457C call's delay slot: written before it runs
    gt_libc_page_heap_heap_unlock(game, block);
    func_08B0979C(game);
    frame.close();
    func_08B0A338(game);
}

GT_FUNCTION(0x088EC61Cu, func_088EC61C, Word, (Game &game, u32, u32 argument_value, u32 state)) {
    constexpr u32 kGuardOffset = 0x4E8u;
    Frame frame(game, 0x20u);
    const u32 guard = state + kGuardOffset;
    for (;;) {
        const u32 current = word(game, guard);
        if (current == 0u) {
            put(game, guard, 2u);
            break;
        }
        if (current == 4u) break;
        func_08B2E2B8(game, 0x1F4u);
    }
    const u32 holder = word(game, state + 0x538u);
    const u32 answer = call_pointer(game, word(game, word(game, holder) + 0x74u), {holder, argument_value}).v0;
    u32 index = word(game, state + 0x4ECu);
    if (index != word(game, state + 0x4F0u)) {
        for (;;) {
            const u32 entry = state + index * 40u + 4u;
            if (word(game, entry) == answer) {
                put(game, entry, 0u);
                break;
            }
            index = static_cast<u32>((static_cast<s32>(index) + 1) % 4);
            if (index == word(game, state + 0x4F0u)) break;
        }
    }
    if (answer != 0u) {
        const s32 which = s8_at(game, answer);
        if (which >= 0 && which < 4) {
            const u32 lock = state + 0xC4u;
            const u32 callback = word(game, state + 0xB8u);
            if (callback != 0u) call_pointer(game, callback, {static_cast<u32>(which), word(game, state + 0xBCu)});
            gt_libc_page_heap_heap_lock(game, lock);
            const u32 table = word(game, state + 0x11Cu);
            put16(game, table + static_cast<u32>(s8_at(game, answer)) * 2u, 0xFFFFu);
            put8(game, word(game, state + 0x11Cu) + 0x1Au, 0u);
            gt_libc_page_heap_heap_unlock(game, lock);
            const u32 slot = func_088EEE98(game, word(game, state + 0x118u), static_cast<u32>(s8_at(game, answer)));
            put(game, slot, 0u);
        }
    }
    if (word(game, guard) == 2u) put(game, guard, 0u);
    return 1u;
}

// The object's +0x538 holder runs virtual 0xD4, registers the record's text (when there is one) and a second name (ids to *first_out / *second_out
// through virtual 0x74), then submits a 0x40-byte request record built in the frame. Returns the 0x74 result for that last id.
// record: {text, length, .., byte +9, word +0x1C}.
GT_FUNCTION(0x088EC7D8u, func_088EC7D8, Word, (Game &game, u32 self, u32 record, u32 first_out, u32 second_out)) {
    Frame frame(game, 0x70u);
    const u32 request = frame.at(0u);
    // The prologue's saves: callees see them, and the epilogue reloads the registers from the frame.
    const SavedAndReloaded saved(game, frame,
                                 {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u}, {21u, 0x64u}, {30u, 0x68u}, {31u, 0x6Cu}});
    VariableFrame stack(game, 0u);  // for the alloca below
    const u32 holder = word(game, self + 0x538u);
    call_virtual(game, holder, 0xD4u, {holder, record, first_out, second_out});
    s32 first_id = -1;
    if (word(game, record) != 0u && word(game, record + 4u) != 0u) {
        const u32 length = word(game, record + 4u);
        const u32 buffer = stack.alloca_bytes(word(game, 0x08CE9C54u), 0x1Eu, 4u);
        const u32 tail = buffer + length;
        put8(game, buffer + 0u, 0u);
        put8(game, buffer + 1u, 0u);
        put8(game, buffer + 2u, 0u);
        put8(game, buffer + 3u, 0u);
        put(game, tail, 3u);
        put8(game, tail + 5u, 0u);
        put8(game, tail + 4u, 0u);
        gt_libc_memcpy(game, buffer, word(game, record), length);
        const u32 writer = word(game, self + 0x538u);
        const u32 kind = static_cast<u32>(s16_at(game, 0x08CDD3ACu));
        first_id = static_cast<s32>(call_virtual(game, writer, 0x68u, {writer, kind, 0x08CA0B44u, 0u, buffer, 0u}).v0);
        const u32 answerer = word(game, self + 0x538u);
        put(game, first_out, call_virtual(game, answerer, 0x74u, {answerer, static_cast<u32>(first_id)}).v0);
    }
    const u32 id_writer = word(game, self + 0x538u);
    const u32 second_kind = static_cast<u32>(s16_at(game, self + 0x58Cu));
    const u32 second_id = call_virtual(game, id_writer, 0x68u, {id_writer, second_kind, 0x08CA0B34u, 0u, 0u, 0u}).v0;
    const u32 id_answerer = word(game, self + 0x538u);
    put(game, second_out, call_virtual(game, id_answerer, 0x74u, {id_answerer, second_id}).v0);

    gt_libc_memset(game, request, 0u, 0x40u);
    put8(game, request + 0x00u, 0xFFFFFFFFu);
    const u32 source = word(game, self + 0x538u);
    // a1 still holds the holder; a2 = 0x40 and a3 = 0 are left over.
    const u32 flag = call_virtual(game, source, 0x90u, {source, source, 0x40u, 0u}).v0;
    put8(game, request + 0x02u, flag);
    put(game, request + 0x18u, 0u);
    put(game, request + 0x1Cu, 0u);
    put(game, request + 0x08u, second_id);
    put(game, request + 0x0Cu, static_cast<u32>(first_id));
    put(game, request + 0x10u, word(game, record + 4u));
    put(game, request + 0x38u, 9u);
    put8(game, request + 0x3Du, 0xFFFFFFFFu);
    put8(game, request + 0x3Fu, 1u);
    put8(game, request + 0x03u, 0u);
    put(game, request + 0x14u, 0u);
    put8(game, request + 0x35u, 1u);
    put8(game, request + 0x34u, 0u);
    put(game, request + 0x30u, 0u);
    put8(game, request + 0x3Cu, 0xFFFFFFFFu);
    put8(game, request + 0x3Eu, 0u);
    if (u8_at(game, record + 9u) != 0u) put(game, request + 0x30u, word(game, record + 0x1Cu));

    const u32 final_writer = word(game, self + 0x538u);
    const u32 final_kind = static_cast<u32>(s16_at(game, self + 0x578u));
    const u32 final_id = call_virtual(game, final_writer, 0x68u, {final_writer, final_kind, 0x08CA0B5Cu, 0u, request, 0u}).v0;
    const u32 final_answerer = word(game, self + 0x538u);
    const u32 answer = call_virtual(game, final_answerer, 0x74u, {final_answerer, final_id}).v0;
    if (answer != 0u) put(game, answer + 4u, final_id);
    const u32 last = word(game, self + 0x538u);
    call_virtual(game, last, 0xD8u, {last, final_id, 0x08CA0B5Cu, 0u, request, 0u});  // a1..t1 left from the 0x68 call
    return answer;
}

GT_FUNCTION(0x088ECA38u, func_088ECA38, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 0x11Cu);
    if (kept_v1 != 0u) return u8_at(game, kept_v1 + 0x1Au) != 0u ? 1u : 0u;
    return 1u;
}

// 0x088ECA54: when the table at self + 0x11C exists, mark its entry at index a1 (a halfword) as 0xFFFF and clear
// the byte at the table's +0x1A; always clear the byte at self + a1 + 0x4B8.
GT_FUNCTION(0x088ECA54u, func_088ECA54, Void, (Game &game, u32 self, u32 index)) {
    const u32 table = word(game, self + 0x11Cu);
    u32 result = index << 1;
    if (table != 0u) {
        result = 0xFFFFFFFFu;
        put16(game, (index << 1) + table, result);
        put8(game, word(game, self + 0x11Cu) + 0x1Au, 0u);
    }
    put8(game, self + index + 0x4B8u, 0u);
}

GT_FUNCTION(0x088ECAC8u, func_088ECAC8, Void, (Game &)) {
}

// 0x088ECAD0: value = a1; r = 0x08B0979C(self), then 0x08B0980C(r), then 0x08B08AC0(r); tail-calls 0x088D5028(value, last result).
GT_FUNCTION(0x088ECAD0u, func_088ECAD0, Void, (Game &game, u32 self, u32 value)) {
    u32 last;
    {
        Frame frame(game, 0x10u);
        const u32 first = func_08B0979C(game);
        const u32 second = func_08B0980C(game, first);
        last = func_08B08AC0(game, second);
    }
    func_088D5028(game, value, last);
}

GT_FUNCTION(0x088ECB0Cu, func_088ECB0C, Word, (Game &game, u32, u32 a1)) {
    return func_08B0A1CC(game, a1);
}

GT_FUNCTION(0x088ECB14u, func_088ECB14, Word, (Game &game, u32, u32 a1)) {
    return func_08B09C54(game, a1);
}

// Virtual +0xF4 of the object at +0x538, with the two arguments moved to t0 and t1.
GT_FUNCTION(0x088ECB84u, func_088ECB84, Word, (Game &game, u32 a0, u32 first, u32 a2)) {
    const u32 object = word(game, a0 + 0x538u);
    const u32 doubled = a2 << 1;
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0xF4u);
    low_word_before(game, target);
    return call_pointer(game, target, {object, 0u, 0xFFFFFFFFu, 0u, first, doubled}).v0;
}

// 0x088ECCD4 (a0 = a source object, a1 = a byte, a2 = a four-halfword source): the virtual at +0x18 of a0 (a1 = 0) answers the
// first two words of a stack record; +8 is the byte, +0xA is (a2 != 0), +0xC..+0x12 are a2's four halfwords (when a2 exists) and
// +0x14..+0x17 are the four bytes at a0+0x4AC. The virtual at +0xF4 of a0[0x538] takes the record with
// (device, 0, -1, 3, &record, 0x18).
GT_FUNCTION(0x088ECCD4u, func_088ECCD4, Word, (Game &game, u32 self, u32 a1, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 byte = a1 & 0xFFu;
    const GuestResult first = call_virtual(game, self, 0x18u, {self, 0u});
    put(game, frame.at(0u), first.v0);
    put(game, frame.at(4u), first.v1);
    put16(game, frame.at(8u), byte);
    put16(game, frame.at(0xAu), source != 0u ? 1u : 0u);
    if (source != 0u) {
        for (u32 index = 0; index != 8u; index += 2u) put16(game, frame.at(0xCu + index), u16_at(game, source + index));
    }
    for (u32 index = 0; index != 4u; ++index) put8(game, frame.at(0x14u + index), u8_at(game, self + 0x4ACu + index));
    const u32 device = word(game, self + 0x538u);
    return call_virtual(game, device, 0xF4u, {device, 0u, 0xFFFFFFFFu, 3u, frame.at(0u), 0x18u}).v0;
}

// Virtual call (slot 0xF4) on the device with the mode picked from the argument.
GT_FUNCTION(0x088ECD98u, func_088ECD98, Word, (Game &game, u32 self, u32 value)) {
    const u32 device = word(game, self + 0x538u);
    const u32 table = word(game, device);
    const u32 mode = ~value == 0u ? 0u : 2u;
    const u32 method = word(game, table + 0xF4u);
    low_word_before(game, method);
    return call_pointer(game, method, {device, mode, value, 1u, self + 0x128u, 0x50u}).v0;
}

// Counts the request, then the device's vtable slot 0xF4.
GT_FUNCTION(0x088ECDCCu, func_088ECDCC, Word, (Game &game, u32 self, u32 request)) {
    const u32 count = word(game, request + 0x80u);
    put8(game, request + 0x88u, 0u);
    put(game, request + 0x80u, count + 1u);
    const u32 device = word(game, self + 0x538u);
    const u32 table = word(game, device);
    const u32 method = word(game, table + 0xF4u);
    low_word_before(game, method);
    return call_pointer(game, method, {device, 0u, 0xFFFFFFFFu, 2u, request, 0x90u}).v0;
}

// Virtual call (slot +0xF4) on the member at +0x538.
GT_FUNCTION(0x088ECE04u, func_088ECE04, Word, (Game &game, u32 a0, u32 value, u32 second, u32 third)) {
    const u32 object = word(game, a0 + 0x538u);
    const u32 vtable = word(game, object);
    const u32 method = word(game, vtable + 0xF4u);
    const u32 mode = value == 0xFFFFFFFFu ? 0u : 2u;
    low_word_before(game, method);
    return call_pointer(game, method, {object, mode, value, 0xDu, second, third}).v0;
}

GT_FUNCTION(0x088ECEECu, func_088ECEEC, Word, (Game &game, u32 self, u32 a1, u32 source, u32 a3)) {
    Frame frame(game, 0x110u);
    const u32 message = frame.at(0x0u);
    put8(game, message + 1u, u8_at(game, source));
    put8(game, message, a1);
    put8(game, message + 2u, a3);
    put8(game, message + 3u, 1u);
    const u32 object = word(game, self + 0x538u);
    return call_pointer(game, word(game, word(game, object) + 0xF4u), {object, 2u, u8_at(game, source + 2u), 9u, message, 0xF4u}).v0;
}

GT_FUNCTION(0x088ED078u, func_088ED078, Void, (Game &)) {
}

GT_FUNCTION(0x088ED080u, func_088ED080, Word, (Game &)) {
    return 0u;
}

// 0x088ED0D4 (a0 = an object, a1 = a byte, a2 = 8 bytes of data): the two words at a2 and the byte go to a 9-byte block on
// the frame, then the object's vtable slot 0xF4 runs with (object, 0, -1, 0xB, block, 0xC).
GT_FUNCTION(0x088ED0D4u, func_088ED0D4, Word, (Game &game, u32 self, u32 value, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 first = unaligned_word(game, source);  // the eight bytes may start anywhere
    const u32 second = unaligned_word(game, source + 4u);
    put8(game, frame.at(0x08), value);
    put(game, frame.at(0x04), second);
    put(game, frame.at(0x00), first);
    const u32 object = word(game, self + 0x538u);
    return call_virtual(game, object, 0xF4u, {object, 0u, 0xFFFFFFFFu, 0x0Bu, frame.at(0), 0x0Cu}).v0;
}

GT_FUNCTION(0x088ED374u, func_088ED374, Word, (Game &game, u32 self, u32 a1)) {
    u32 kept_v1 = 0u;
    const u32 flag = a1 & 0xFFu;
    const u32 index = word(game, self + 0x540u);
    const s32 next = static_cast<s32>(index) + 1;
    const s32 slot = next % 32;
    kept_v1 = next < 0 ? 31u : 0u;
    u32 result = 0u;
    bool accept = false;
    if (flag == 0u) {
        if (static_cast<u32>(slot) != word(game, self + 0x53Cu)) {
            kept_v1 = word(game, self + 0x544u);
            accept = true;
        }
    } else {
        const u32 difference = static_cast<u32>(slot) - word(game, self + 0x53Cu);
        const s32 offset = static_cast<s32>(difference) < 0 ? static_cast<s32>(difference + 0x20u) : static_cast<s32>(difference);
        kept_v1 = static_cast<s32>(difference) < 0 ? 1u : 0u;
        if (offset < 17) {
            if (static_cast<u32>(slot) != word(game, self + 0x53Cu)) {
                kept_v1 = word(game, self + 0x544u);
                accept = true;
            }
        }
    }
    if (accept) {
        put(game, self + 0x540u, static_cast<u32>(slot));
        result = kept_v1 + (index << 5);
    }
    return result;
}

GT_FUNCTION(0x088ED494u, func_088ED494, Void, (Game &game, u32 a0)) {
    put8(game, a0, 0u);
    put8(game, a0 + 1u, 0u);
    put8(game, a0 + 2u, 0u);
    put8(game, a0 + 3u, 0u);
    put(game, a0 + 4u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0x10u, 0u);
    put(game, a0 + 0xCu, 0u);
}

GT_FUNCTION(0x088EE14Cu, func_088EE14C, Word, (Game &game, u32 a0)) {
    return func_088EE010(game, a0);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088EE1EC (a0 = self): the queue step of the record at self+0x11C. A null record returns -1. When the id word at self+0x548 is
// not -1 and equals the one at self+0x54C, and the record's read index byte +0x18 differs from its write one +0x19, the virtual
// word self+0xB0 (a0 = word(self+0xBC)) answers an index that is stored into the record (halfword at record + 2*index takes the
// halfword at record + 2*read + 0x10, the read index advances modulo 4) around 0x08B344E0 / 0x08B3457C(self+0xC4). Then, unless
// the index words at self+0x4EC / self+0x4F0 are equal, the word at self+0x4E8 is taken as a try-lock (a busy one releases
// nothing and returns 1 as well) and the current 40-byte entry at self+index*40 is used: when its word +0x28 is not zero and
// 0x08B3453C(0x08D473E8) succeeds, a two-word value is asked of the virtual word 0x70 of word(self+0x538) for the entry's words
// +8 and +0xC. A null entry word at +4 goes on with the id at self+0x54C searched in the record's four halfwords (and the flag
// byte at self+0x4B8 + i), reporting the index into the entry and setting that byte; an entry with data either goes through
// 0x088EEE98 / 0x088EEC88 / 0x088EED18 / 0x088EEDD8 and clears its 0x90-byte area at self + index*144 + 0x210 (a -1 halfword
// first, then 0x80 bytes zeroed), or, when the next index is not the one at self+0x4F0, moves the entry (its 0x20 bytes and the
// 8 at +0x20 through the stack, with 0x3C at stack +0x20) and counts down its +0x20 word. The index at self+0x4EC becomes the
// next one on the paths that finish through the entry, and the lock word is cleared. v0 = 1.
GT_FUNCTION(0x088EE1ECu, func_088EE1EC, Void, (Game &game, u32 a0)) {
    const u32 self = a0;  // s3
    Frame frame(game, 0x70u);
    const u32 record = word(game, self + 0x11Cu);
    if (record == 0u) {
        return;
    }
    const u32 current_id = word(game, self + 0x548u);
    if (current_id != 0xFFFFFFFFu && current_id == word(game, self + 0x54Cu) &&
        u8_at(game, record + 0x19u) != u8_at(game, record + 0x18u)) {
        const u32 slot = self + 0xC4u;  // s1
        const u32 index = call_pointer(game, word(game, self + 0xB0u), {word(game, self + 0xBCu)}).v0;
        gt_libc_page_heap_heap_lock(game, slot);
        const u32 live_record = word(game, self + 0x11Cu);  // read again after the two calls
        const u32 read = u8_at(game, live_record + 0x18u);
        put16(game, live_record + 2u * index, u16_at(game, live_record + 2u * read + 0x10u));
        put8(game, live_record + 0x18u, (read + 1u) & 3u);
        gt_libc_page_heap_heap_unlock(game, slot);
    }
    const u32 lock = self + 0x4E8u;  // s4
    if (word(game, self + 0x4ECu) != word(game, self + 0x4F0u) && word(game, lock) == 0u) {
        put(game, lock, 1u);
        const u32 entry_base = self + word(game, self + 0x4ECu) * 40u;
        if (word(game, entry_base + 0x28u) != 0u && func_08B3453C(game, 0x08D473E8u) != 0u) {
            u32 first = 0u;    // fp, from the virtual word 0x70 for the entry's +0xC
            u32 stored = 0u;   // stack +0x30, from the virtual word 0x70 for the entry's +8
            put(game, frame.at(0x30u), 0u);
            const u32 base = self + word(game, self + 0x4ECu) * 40u;
            const u32 entry = base + 4u;  // s5
            const u32 source = word(game, base + 4u);  // s1
            if (source != 0u) {
                const u32 owner = word(game, self + 0x538u);
                stored = call_virtual(game, owner, 0x70u, {owner, word(game, source + 8u)}).v0;
                put(game, frame.at(0x30u), stored);
                const u32 owner2 = word(game, self + 0x538u);  // reloaded after the first virtual call
                first = call_virtual(game, owner2, 0x70u, {owner2, word(game, source + 0xCu)}).v0;
            }
            gt_libc_page_heap_heap_unlock(game, 0x08D473E8u);
            const u32 stored_now = word(game, frame.at(0x30u));  // read after the calls, like 088EE3F8
            const u32 second = word(game, entry + 4u);            // s2
            const u32 next = static_cast<u32>(static_cast<s32>(word(game, self + 0x4ECu) + 1u) % 4);  // s7
            u32 found = 0u;  // a0
            if (second == 0u) {
                const u32 wanted = word(game, self + 0x54Cu);
                const u32 flags = word(game, self + 0x11Cu);
                for (u32 i = 0; i < 4u; ++i) {
                    if (static_cast<u32>(s16_at(game, flags + 2u * i)) == wanted && s8_at(game, self + 0x4B8u + i) == 0) {
                        if (source != 0u) put8(game, source, i);
                        put8(game, self + 0x4B8u + i, 1u);
                        found = 1u;
                        break;
                    }
                }
            } else if (source != 0u && first != 0u && stored_now != 0u) {
                found = s8_at(game, source) != -1 ? 2u : 0u;
            }
            if (source == 0u) {
                put(game, entry + 0x24u, 0u);
                put(game, self + 0x4ECu, next);
            } else if (found == 0u) {
                // 0x088EE4E4: the entry is either moved to the next index or its +0x20 word counted down
                if (next != word(game, self + 0x4F0u)) {
                    const u32 counter = word(game, entry + 0x20u);
                    if (counter != 0u) {
                        put(game, entry + 0x20u, counter - 1u);
                    } else {
                        const u32 destination = self + next * 40u + 4u;
                        for (u32 i = 0; i < 0x28u; i += 4u) put(game, frame.at(i), word(game, destination + i));
                        for (u32 i = 0; i < 0x20u; i += 4u) put(game, destination + i, word(game, entry + i));
                        for (u32 i = 0; i < 8u; i += 4u) put(game, destination + 0x20u + i, word(game, entry + 0x20u + i));
                        put(game, frame.at(0x20u), 0x3Cu);
                        const u32 live = self + word(game, self + 0x4ECu) * 40u + 4u;
                        for (u32 i = 0; i < 0x20u; i += 4u) put(game, live + i, word(game, frame.at(i)));
                        for (u32 i = 0; i < 8u; i += 4u) put(game, live + 0x20u + i, word(game, frame.at(0x20u + i)));
                    }
                }
            } else {
                // 0x088EE430: the entry's data
                const u32 table = word(game, self + 0x118u);
                const u32 flag = second != 0u ? 1u : 0u;
                const u32 handle = func_088EEE98(game, table, static_cast<u32>(s8_at(game, word(game, entry))));
                const u32 node = func_088EEC88(game, handle, source, flag);
                func_088EED18(game, handle);
                func_088EEDD8(game, handle);
                const u32 area = self + static_cast<u32>(s8_at(game, node)) * 144u + 0x210u;
                const u32 data = area + 8u;
                gt_libc_memset(game, data, 0u, 0x80u);
                put16(game, area + 8u, 0xFFFFFFFFu);
                put(game, data + 0x84u, 0u);
                put8(game, data + 0x88u, 0u);
                put8(game, data + 0x89u, 0u);
                put(game, data + 0x80u, 0u);
                if (flag == 0u) put8(game, node + 0x37u, 1u);
                put(game, entry + 0xCu, first);
                put(game, entry + 0x18u, word(game, frame.at(0x30u)));
                call_pointer(game, word(game, self + 0xB4u), {node, entry + 4u, word(game, self + 0xBCu)});
                put(game, entry + 0x24u, 0u);
                put(game, self + 0x4ECu, next);
            }
        }
    }
    if (word(game, lock) == 1u) put(game, lock, 0u);
}

// func_088EE6C0(self): the constructor of a 0x558-byte object. self[0] = 0x08CC3970, self[0xA4] = self[0xA8] = 0; self[0xAC] = func_08B62344(1) after func_088EF418 initialises it; self[0xB0 .. 0xC0] = 0; func_08B28DCC(self + 0xC4) and (self + 0xEC); self[0x114] = func_08B62344(0x288) initialised by func_088EF210, self[0x118] = func_08B62344(0x30) initialised by func_088EEF20; the zeroed pairs at self + 0x128 and self + 0x178 (halfword -1 first), func_08B28DCC(self + 0x1C8); words self[0x1F0 .. 0x20C] = 0; four entries of 0x90 bytes at self + 0x218 (func_08B36018(e, 0, 0x80), halfword -1, bytes 0x88 / 0x89 and words 0x80 / 0x84 zero); the flag block self[0x4E0 .. 0x554] set to its defaults (-1 at 0x510, 0x52D .. 0x52F, 0x548, 0x54C; 1 at 0x524), self[0x544] = func_08B6461C(0x400), func_08B36018(self + 4, 0, 0xA0), func_08B36018(self + 0x218, 0, 0x240), self[0xA8] = func_08B0980C(func_08B0979C()), self[0x120] = func_08B6461C(8), self[0x4E8] = self[0x4F0] = 0, func_088ED494(self + 0x4C0) and four slots k = 0..3 of small tables (words self[0x468 + 8k], [0x46C + 8k], [0x488 + 8k], [0x48C + 8k] and [0x28 + 0x28k], halfword [0x458 + 2k], bytes [0x210 + k], [0x460 + k], [0x4A8 + k] = 0xFF, [0x4AC + k], [0x4B0 + k], [0x4B4 + k] = 0xFF, [0x4B8 + k]). v0 = self + 3.
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x088EE6C0u, func_088EE6C0, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x20u);
    put(game, self, 0x08CC3970u);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0xA8u, 0u);
    u32 s0 = static_cast<u32>(func_08B62344(game, 1u));
    func_088EF418(game);
    put(game, self + 0xACu, s0);
    put(game, self + 0xB0u, 0u);
    put(game, self + 0xB4u, 0u);
    put(game, self + 0xB8u, 0u);
    put(game, self + 0xBCu, 0u);
    put(game, self + 0xC0u, 0u);
    func_08B28DCC(game, self + 0xC4u);
    func_08B28DCC(game, self + 0xECu);
    s0 = static_cast<u32>(func_08B62344(game, 0x288u));
    func_088EF210(game, s0);
    put(game, self + 0x114u, s0);
    s0 = static_cast<u32>(func_08B62344(game, 0x30u));
    func_088EEF20(game, s0);
    put(game, self + 0x118u, s0);
    put(game, self + 0x11Cu, 0u);
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    put16(game, self + 0x178u, 0xFFFFFFFFu);
    put(game, self + 0x128u + 8u, 0u);
    put(game, self + 0x128u + 0xCu, 0u);
    put16(game, self + 0x128u + 2u, 0u);
    put(game, self + 0x128u + 4u, 0u);
    put(game, self + 0x178u + 8u, 0u);
    put(game, self + 0x178u + 0xCu, 0u);
    put16(game, self + 0x128u, 0xFFFFFFFFu);
    put16(game, self + 0x178u + 2u, 0u);
    put(game, self + 0x178u + 4u, 0u);
    func_08B28DCC(game, self + 0x1C8u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x1F0u, 0u);
    put(game, self + 0x1F4u, 0u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);
    const u32 list = self + 0x218u;
    u32 entry = list;
    for (u32 remaining = 4u; remaining != 0u; --remaining) {
        gt_libc_memset(game, entry, 0u, 0x80u);
        put16(game, entry, 0xFFFFFFFFu);
        put8(game, entry + 0x88u, 0u);
        put8(game, entry + 0x89u, 0u);
        put(game, entry + 0x80u, 0u);
        put(game, entry + 0x84u, 0u);
        entry += 0x90u;
    }
    put8(game, self + 0x524u, 1u);
    put(game, self + 0x504u, 0u);
    put(game, self + 0x500u, 0u);
    put8(game, self + 0x52Fu, 0xFFFFFFFFu);
    put(game, self + 0x4E0u, 0u);
    put(game, self + 0x4E4u, 0u);
    put(game, self + 0x4ECu, 0u);
    put(game, self + 0x4F4u, 0u);
    put(game, self + 0x4F8u, 0u);
    put(game, self + 0x510u, 0xFFFFFFFFu);
    put8(game, self + 0x514u, 0u);
    put(game, self + 0x518u, 0u);
    put(game, self + 0x51Cu, 0u);
    for (const u32 at : {0x520u, 0x521u, 0x522u, 0x523u, 0x525u, 0x526u, 0x527u, 0x528u, 0x529u, 0x52Au, 0x52Bu, 0x52Cu}) put8(game, self + at, 0u);
    put8(game, self + 0x52Du, 0xFFFFFFFFu);
    put8(game, self + 0x52Eu, 0xFFFFFFFFu);
    put(game, self + 0x530u, 0u);
    put(game, self + 0x534u, 0u);
    put(game, self + 0x538u, 0u);
    put(game, self + 0x53Cu, 0u);
    put(game, self + 0x540u, 0u);
    const u32 buffer = static_cast<u32>(func_08B6461C(game, 0x400u));
    put(game, self + 0x544u, buffer);
    put(game, self + 0x54Cu, 0xFFFFFFFFu);
    put(game, self + 0x548u, 0xFFFFFFFFu);
    put(game, self + 0x550u, 0u);
    put8(game, self + 0x554u, 0u);
    gt_libc_memset(game, self + 4u, 0u, 0xA0u);
    gt_libc_memset(game, list, 0u, 0x240u);
    const u32 answer = func_08B0979C(game);
    const u32 handle = func_08B0980C(game, answer);
    put(game, self + 0xA8u, handle);
    const u32 small = static_cast<u32>(func_08B6461C(game, 8u));
    put(game, self + 0x120u, small);
    put(game, self + 0x4E8u, 0u);
    put(game, self + 0x4F0u, 0u);
    func_088ED494(game, self + 0x4C0u);
    u32 column = self;
    u32 cell = self + 0x28u;
    u32 pair = self + 0x458u;
    for (u32 k = 0u; k != 4u; ++k) {
        const u32 at = k + self;
        put(game, column + 0x468u, 0u);
        put(game, column + 0x46Cu, 0u);
        put(game, column + 0x488u, 0u);
        put(game, column + 0x48Cu, 0u);
        column += 8u;
        put16(game, pair, 0u);
        pair += 2u;
        put8(game, at + 0x210u, 0u);
        put8(game, at + 0x460u, 0u);
        put8(game, at + 0x4B0u, 0u);
        put8(game, at + 0x4B4u, 0xFFFFFFFFu);
        put8(game, at + 0x4ACu, 0u);
        put8(game, at + 0x4B8u, 0u);
        put(game, cell, 0u);
        cell += 0x28u;
        put8(game, at + 0x4A8u, 0xFFFFFFFFu);
    }
}

// 0x088EE9A4 (a0 = object): constructor. Vtable 0x08CC3970, 1 / 0x288 / 0x30 / 0x400 / 8-byte allocations through
// 0x08B62344, three 0x08B28DCC members, four 0x90-byte records cleared from +0x218 (half 0xFFFF at +0), then a four-pass
// fill of the +0x458 / +0x468 / +0x488 / +0x4A8 blocks; v0 = object + 3.
GT_FUNCTION(0x088EE9A4u, func_088EE9A4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC3970u);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0xA8u, 0u);
    const u32 first = static_cast<u32>(func_08B62344(game, 1u));
    func_088EF418(game);
    put(game, self + 0xACu, first);
    put(game, self + 0xB0u, 0u);
    put(game, self + 0xB4u, 0u);
    put(game, self + 0xB8u, 0u);
    put(game, self + 0xBCu, 0u);
    put(game, self + 0xC0u, 0u);
    func_08B28DCC(game, self + 0xC4u);
    func_08B28DCC(game, self + 0xECu);
    const u32 second = static_cast<u32>(func_08B62344(game, 0x288u));
    func_088EF210(game, second);
    put(game, self + 0x114u, second);
    const u32 third = static_cast<u32>(func_08B62344(game, 0x30u));
    func_088EEF20(game, third);
    put(game, self + 0x118u, third);
    put(game, self + 0x11Cu, 0u);
    put(game, self + 0x120u, 0u);
    put(game, self + 0x124u, 0u);
    put16(game, self + 0x128u, 0xFFFFu);
    put16(game, self + 0x12Au, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x130u, 0u);
    put(game, self + 0x134u, 0u);
    put16(game, self + 0x178u, 0xFFFFu);
    put16(game, self + 0x17Au, 0u);
    put(game, self + 0x17Cu, 0u);
    put(game, self + 0x180u, 0u);
    put(game, self + 0x184u, 0u);
    func_08B28DCC(game, self + 0x1C8u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x1F0u, 0u);
    put(game, self + 0x1F4u, 0u);
    put(game, self + 0x1F8u, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 element = self + 0x218u + i * 0x90u;
        gt_libc_memset(game, element, 0u, 0x80u);
        put16(game, element, 0xFFFFu);
        put(game, element + 0x80u, 0u);
        put(game, element + 0x84u, 0u);
        put8(game, element + 0x88u, 0u);
        put8(game, element + 0x89u, 0u);
    }
    put8(game, self + 0x524u, 1u);
    put(game, self + 0x500u, 0u);
    put(game, self + 0x504u, 0u);
    put8(game, self + 0x52Fu, 0xFFu);
    put(game, self + 0x4E0u, 0u);
    put(game, self + 0x4E4u, 0u);
    put(game, self + 0x4ECu, 0u);
    put(game, self + 0x4F4u, 0u);
    put(game, self + 0x4F8u, 0u);
    put(game, self + 0x510u, 0xFFFFFFFFu);
    put8(game, self + 0x514u, 0u);
    put(game, self + 0x518u, 0u);
    put(game, self + 0x51Cu, 0u);
    put8(game, self + 0x520u, 0u);
    put8(game, self + 0x521u, 0u);
    put8(game, self + 0x522u, 0u);
    put8(game, self + 0x523u, 0u);
    put8(game, self + 0x525u, 0u);
    put8(game, self + 0x526u, 0u);
    put8(game, self + 0x527u, 0u);
    put8(game, self + 0x528u, 0u);
    put8(game, self + 0x529u, 0u);
    put8(game, self + 0x52Au, 0u);
    put8(game, self + 0x52Bu, 0u);
    put8(game, self + 0x52Cu, 0u);
    put8(game, self + 0x52Du, 0xFFu);
    put8(game, self + 0x52Eu, 0xFFu);
    put(game, self + 0x530u, 0u);
    put(game, self + 0x534u, 0u);
    put(game, self + 0x538u, 0u);
    put(game, self + 0x53Cu, 0u);
    put(game, self + 0x540u, 0u);
    const u32 table = static_cast<u32>(func_08B6461C(game, 0x400u));
    put(game, self + 0x544u, table);
    put(game, self + 0x54Cu, 0xFFFFFFFFu);
    put(game, self + 0x548u, 0xFFFFFFFFu);
    put(game, self + 0x550u, 0u);
    put8(game, self + 0x554u, 0u);
    gt_libc_memset(game, self + 4u, 0u, 0xA0u);
    gt_libc_memset(game, self + 0x218u, 0u, 0x240u);
    const u32 handle = func_08B0979C(game);
    put(game, self + 0xA8u, func_08B0980C(game, handle));
    put(game, self + 0x120u, static_cast<u32>(func_08B6461C(game, 8u)));
    put(game, self + 0x4E8u, 0u);
    put(game, self + 0x4F0u, 0u);
    func_088ED494(game, self + 0x4C0u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 at = self + i;
        put(game, self + i * 8u + 0x468u, 0u);
        put(game, self + i * 8u + 0x46Cu, 0u);
        put(game, self + i * 8u + 0x488u, 0u);
        put(game, self + i * 8u + 0x48Cu, 0u);
        put16(game, self + 0x458u + i * 2u, 0u);
        put8(game, at + 0x210u, 0u);
        put8(game, at + 0x460u, 0u);
        put8(game, at + 0x4B0u, 0u);
        put8(game, at + 0x4B4u, 0xFFu);
        put8(game, at + 0x4ACu, 0u);
        put8(game, at + 0x4B8u, 0u);
        put8(game, at + 0x4A8u, 0xFFu);
        put(game, self + 0x28u + i * 0x28u, 0u);
    }
    return self + 3u;
}

GT_FUNCTION(0x088EEEB0u, func_088EEEB0, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// Base constructor: the parent runs first, the two vtable words go in, two 0x120-byte blocks are cleared, the byte at
// +0x40 is set to -1; v0 is the second clear's answer (a memset-like return).
GT_FUNCTION(0x088EF1B0u, func_088EF1B0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08B083E4(game, self);
    put(game, self, 0x08CC3A38u);
    put(game, self + 0x38u, 0u);
    put8(game, self + 0x280u, 0u);
    gt_libc_memset(game, self + 0x40u, 0u, 0x120u);
    result = gt_libc_memset(game, self + 0x160u, 0u, 0x120u);
    put8(game, self + 0x40u, 0xFFu);
    return result;
}

GT_FUNCTION(0x088EF270u, func_088EF270, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC3A38u);
    return func_08B08340(game, self);
}

GT_FUNCTION(0x088EF280u, func_088EF280, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC3A38u);
    return func_08B08340(game, self);
}

GT_FUNCTION(0x088EF290u, func_088EF290, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC3A38u);
    {
        Frame frame(game, 0x10u);
        func_08B08340(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088EF408u, func_088EF408, Void, (Game &)) {
}

GT_FUNCTION(0x088EF410u, func_088EF410, Void, (Game &)) {
}

GT_FUNCTION(0x088EF418u, func_088EF418, Void, (Game &)) {
}

GT_FUNCTION(0x088EF420u, func_088EF420, Void, (Game &)) {
}

GT_FUNCTION(0x088EF428u, func_088EF428, Void, (Game &)) {
}

GT_FUNCTION(0x088EF430u, func_088EF430, Void, (Game &)) {
}

GT_FUNCTION(0x088EF438u, func_088EF438, Void, (Game &)) {
}

GT_FUNCTION(0x088EF440u, func_088EF440, Void, (Game &)) {
}

// 0x088EF470 (a0 = this, a1 = slot 0..6, a2 = a value): the byte at +0x92 is set to 1; a slot below 7 and a value of 0 or
// more (clamped to 250) make the eight records at this + 0x24 + index * 8 take the value in the slot's field (the jump table
// at 0x08C8A104 orders them 1, 2, 3, 4, 0, 5, 6). v0 = 1 for a bad slot, 250 for a negative value, and the last table
// index * 8 = 0x40 after the loop (the delay slot of the loop's exit branch).
GT_FUNCTION(0x088EF470u, func_088EF470, Void, (Game &game, u32 self, u32 slot, s32 value)) {
    constexpr u32 kSlotOffsets[] = {1u, 2u, 3u, 4u, 0u, 5u, 6u};
    put8(game, self + 0x92u, 1u);
    if (slot < 7u) {
        if (value >= 0) {
            if (value > 0xFAu) value = 0xFAu;
            for (u32 index = 0u; index < 8u; ++index) {
                put8(game, self + index * 8u + 0x24u + kSlotOffsets[slot], static_cast<u32>(value));
            }
        }
    }
}

GT_FUNCTION(0x088EF50Cu, func_088EF50C, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = u8_at(game, a0 + 0x92u);
    return kept_v1 != 0u ? a0 : 0u;
}

GT_FUNCTION(0x088EF51Cu, func_088EF51C, Word, (Game &game, u32 a0)) {
    return func_088EF448(game, a0);
}

// func_088EF524: a four-step countdown (a short delay), then func_088EF448.
GT_FUNCTION(0x088EF524u, func_088EF524, Void, (Game &game, u32 a0)) {
    func_088EF448(game, a0);
}

// func_088EF524 with other constants:
GT_FUNCTION(0x088EF53Cu, func_088EF53C, Word, (Game &game, u32 a0)) {
    return func_088EF448(game, a0);
}

// func_088EF7B4() / func_088C53C8() -> a new 236 / 8-byte object (func_08B62344) constructed by func_088F0D34(object, 1) /
// func_088C63FC(object).
GT_FUNCTION(0x088EF7B4u, func_088EF7B4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 236u));
    (void)func_088F0D34(game, object);
    return object;
}

GT_FUNCTION(0x088EF7ECu, func_088EF7EC, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

GT_FUNCTION(0x088EF80Cu, func_088EF80C, Word, (Game &game)) {
    return func_088EF8C4(game);
}

GT_FUNCTION(0x088EF814u, func_088EF814, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    kept_v1 = u8_at(game, a1 + 0x2Cu);
    put8(game, a0, kept_v1);
    answer = u8_at(game, a1 + 0x2Du);
    put8(game, a0 + 1u, answer);
}

GT_FUNCTION(0x088EF8B0u, func_088EF8B0, Void, (Game &game, u32 self)) {
    for (const u32 offset : {3u, 0u, 1u, 2u}) put8(game, self + offset, 0u);
}

// Stores a1 at +0xC0 and calls slot +0x10 with the address of +0xBC.
GT_FUNCTION(0x088EF8FCu, func_088EF8FC, Word, (Game &game, u32 self, u32 a1)) {
    const u32 vtable = word(game, self);
    put(game, self + 0xC0u, a1);
    const u32 method = word(game, vtable + 0x10u);
    return call_address(game, method, {self, self + 0xBCu}).v0;
}

GT_FUNCTION(0x088EF910u, func_088EF910, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 200u);
}

GT_FUNCTION(0x088EF924u, func_088EF924, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0xC4u) - 2u;
    return answer < 2u ? 1u : 0u;
}

// func_0888701C with other constants:
GT_FUNCTION(0x088EF934u, func_088EF934, Float, (Game &)) {
    return 0.0f;
}

// Stores two fields and caches the word at +8 of the object a2 points to.
GT_FUNCTION(0x088EF9F8u, func_088EF9F8, Word, (Game &game, u32 self, u32 a1, u32 holder, u32 a3)) {
    u32 value = 0u;
    put(game, self + 0xC4u, a3);
    put(game, self + 0x10u, a1);
    if (holder != 0u) {
        const u32 object = word(game, holder);
        if (object != 0u) value = word(game, object + 0x8u);
    }
    put(game, self + 0x20u, value);
    return value;
}

// func_088EFD04(this, i) -> func_088F0F68(&table->entries[i]) for 0 <= i < table->count (table at
// +0xCC: entries at +8, count at +0xC), else 0.
GT_FUNCTION(0x088EFD04u, func_088EFD04, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i >= 0) {
        const u32 table = word(game, a0 + 0xCCu);
        if (i < static_cast<s32>(word(game, table + 0xCu))) {
            Frame frame(game, 0x10u);
            value = func_088F0F68(game, word(game, table + 0x8u) + (a1 << 3));
        }
    }
    return value;
}

// Updates element `index` of the list at self for `value`, when its byte in the signed table at self+0xD4 is non-zero.
// 0x088DF13C / 0x088DD0E4 decide whether 0x088F0F24 runs with flag 1 and/or 0; for values 3..5 with byte -1, a fraction built
// from two virtual calls is compared with the threshold of the element.
GT_FUNCTION(0x088EFD54u, func_088EFD54, Void, (Game &game, u32 self, u32 value, u32, u32 index)) {
    Frame frame(game, 0x50u);
    if (signed_of(index) < 0) return;
    const u32 table = self + 0xD4u;
    if (!(signed_of(index) < s32_at(game, table + 4u))) return;
    if (s8_at(game, word(game, table) + index) == 0) return;
    const u32 source = word(game, self + 4u);
    const u32 upper = word(game, func_088DF13C(game, source, index) + 0x14u);
    const u32 lower = word(game, func_088DF13C(game, source, index) + 0x18u);
    put(game, frame.at(0u), signed_of(upper) < 1 ? 1u : 0u);
    if (func_088DD0E4(game, source, index) != 0u) return;
    if (u8_at(game, self + 0x24u) != 1u) return;
    const u32 object = word(game, self + 4u);
    if (object == 0u || value - 3u >= 3u) return;
    if (s8_at(game, word(game, table) + index) != -1) return;
    float adjustment = float_of(0x7F7FFFFFu);
    const u32 first = word(game, self + 0xCu);
    const u32 second = word(game, self + 8u);
    if (first != 0u && second != 0u) {
        const u32 described = call_virtual(game, first, 0x5Cu, {first, 0u}).v0;
        if (described != 0u) {
            const u32 length = 0u - u8_at(game, described + 0x19u) * 10u;
            const float span = static_cast<float>(signed_of(length));
            const u32 methods = word(game, second);
            high_word_before(game, methods);
            low_word_before(game, length);
            float_before(game, float_of(length));
            const float answer = call_address(game, word(game, methods + 0x14u), {second}).f0;
            if (answer < span) {
                adjustment = span - psp_mul(answer, static_cast<float>(signed_of(truncated_word(span / answer))));
            } else if (span < 0.0f) {
                const float sum = span + answer;
                adjustment = sum - psp_mul(answer, static_cast<float>(signed_of(truncated_word(span / answer))));
            } else {
                adjustment = span;
            }
        }
    }
    const u32 array = word(game, self + 0xCCu);
    u32 visible = 0u;
    if (!(signed_of(lower) < signed_of(upper))) {
        const float threshold = float_at(game, word(game, array) + index * 84u + 0x14u);
        visible = threshold < adjustment ? 0u : 1u;
    }
    u32 entries = array;
    if (word(game, frame.at(0u)) != 0u || visible != 0u) {
        func_088F0F24(game, word(game, array + 8u) + index * 8u, object, index, value, 1u);
        if (word(game, frame.at(0u)) != 0u) return;
        entries = word(game, self + 0xCCu);
    }
    const u32 entry = word(game, entries + 8u) + index * 8u;
    frame.close();
    func_088F0F24(game, entry, object, index, value, 0u);
}

} // namespace gt::game
