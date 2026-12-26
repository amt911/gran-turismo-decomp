// Functions from 08B14000 on, in address order.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B14708: 0x08B144F0(a0) with the caller's own a0; v0 = its result.
GT_FUNCTION(0x08B14708u, func_08B14708, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08B144F0(game, a0);
}

// 0x08B14A18 (a0 = stream, a1 = request holder, a2 = {destination, size}): reads min(size, left) bytes of the file at
// holder+0x10. While the stream's current id still matches, the 2 KiB-and-up blocks covering the range are loaded through the
// cache (0x08B12D50) and the data copied from it; otherwise the request is restarted (0x08B1297C) and read directly
// (0x08B33E50). v0 = bytes read, or -1 with the error code at holder+4.
GT_FUNCTION(0x08B14A18u, func_08B14A18, Word, (Game &game, u32 stream, u32 holder, u32 request)) {
    Frame frame(game, 0x30u);
    const u32 file = word(game, holder + 0x10u);
    u32 wanted = word(game, request + 4u);
    const u32 destination = word(game, request);
    const u32 left = word(game, file + 0xCu);
    if (left < wanted) wanted = left;
    u32 id = func_08B14724(game, stream);
    if (id != word(game, file + 0x10u)) {
        func_08B129F4(game, stream, holder, id);
        id = word(game, file + 0x10u);
    }

    u32 count = 0u;
    bool finished = false;
    if (static_cast<s32>(id) > 0) {
        const u32 offset = word(game, file + 4u);
        const u32 last_block = ((wanted != 0u ? wanted - 1u : 0u) + offset) >> 16;
        u32 block = offset >> 16;
        bool cached = true;
        if (!(last_block < block)) {
            do {
                const u32 loaded = func_08B12D50(game, stream, block);
                ++block;
                if (loaded == 0u) {
                    cached = false;
                    break;
                }
            } while (!(last_block < block));
        }
        if (cached) {
            count = func_08B33E50(game, word(game, file), destination, wanted);
            if (count == wanted) finished = id == func_08B14724(game, stream);
        }
        if (!finished) (void)func_08B1297C(game, stream, holder);
    }
    if (!finished) count = func_08B33E50(game, word(game, file), destination, wanted);

    if (static_cast<s32>(count) < 0) {
        const u32 error = func_08B1830C(game, count);
        put(game, holder + 4u, error);
        return 0xFFFFFFFFu;
    }
    if (count == 0u) {
        return 0u;
    }
    const u32 source = word(game, file + 4u) + word(game, file + 8u);
    func_08B13DC8(game, source, destination, count);
    call_address(game, 0x08C7AAF8u, {destination, count});
    const u32 position = word(game, file + 8u);
    const u32 remaining = word(game, file + 0xCu);
    put(game, file + 0xCu, remaining - count);
    put(game, file + 8u, count + position);
    return count;
}

// 0x08B14BBC: base constructor, then vtable 0x08CD8ED0 at +0; v0 = the vtable.
GT_FUNCTION(0x08B14BBCu, func_08B14BBC, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B14CF8(game, self, a1, a2, a3);
    put(game, self, 0x08CD8ED0u);
    return 0x08CD8ED0u;
}

GT_FUNCTION(0x08B14BECu, func_08B14BEC, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B14CF8(game, self, a1, a2, a3);
    put(game, self, 0x08CD8ED0u);
}

GT_FUNCTION(0x08B14C1Cu, func_08B14C1C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8ED0u);
    func_08B14D58(game, self);
}

GT_FUNCTION(0x08B14C2Cu, func_08B14C2C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8ED0u);
    func_08B14D58(game, self);
}

GT_FUNCTION(0x08B14C3Cu, func_08B14C3C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8ED0u);
    {
        Frame frame(game, 0x10u);
        func_08B14D58(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B14C70u, func_08B14C70, Void, (Game &)) {
}

GT_FUNCTION(0x08B14C78u, func_08B14C78, Void, (Game &)) {
}

GT_FUNCTION(0x08B14CBCu, func_08B14CBC, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B14BEC(game, self, a1, a2, a3);
     // lui $a0, 0xA leaves the high half in a0
    const u32 head = word(game, 0x08D77350u);
    const u32 node = self + 0xA8u;
    put(game, node + 4u, self);
    put(game, node, head);
    put(game, 0x08D77350u, node);
    return node;
}

GT_FUNCTION(0x08B14CF8u, func_08B14CF8, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B165AC(game, self, a1, a2, a3);
    put(game, self, 0x08CD8FA0u);
}

GT_FUNCTION(0x08B14D28u, func_08B14D28, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B165AC(game, self, a1, a2, a3);
    put(game, self, 0x08CD8FA0u);
}

GT_FUNCTION(0x08B14D58u, func_08B14D58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8FA0u);
    func_08B1666C(game, self);
}

GT_FUNCTION(0x08B14D68u, func_08B14D68, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8FA0u);
    func_08B1666C(game, self);
}

GT_FUNCTION(0x08B14D78u, func_08B14D78, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD8FA0u);
    {
        Frame frame(game, 0x10u);
        func_08B1666C(game, self);
    }
    func_08B64654(game, self);
}

// func_08B14DAC(_, char *name, n): when name starts with the 6 characters at 0x08CB4C04 (func_08B7C6BC
// gives 0), characters 6..n-1 are upper-cased.
GT_FUNCTION(0x08B14DACu, func_08B14DAC, Void, (Game &game, u32, u32 name, u32 n)) {
    u32 answer = 0u;
    u32 differs;
    {
        Frame frame(game, 0x10u);
        differs = func_08B7C6BC(game, name, 0x08CB4C04u, 6u);
    }
    if (differs != 0u || n < 7u) return;
    for (u32 i = 6u; i != n; ++i) {
        const auto c = s8_at(game, name + i);
        answer = static_cast<u32>(c - 97) < 26u ? 1u : 0u;
        if (answer != 0u) put8(game, name + i, static_cast<u8>(c - 32));
    }
}

GT_FUNCTION(0x08B14EC0u, func_08B14EC0, Word, (Game &game, u32, u32 argument_value)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = call_address(game, 0x08C7A868u, {argument_value}).v0;
    }
    if (static_cast<s32>(answer) < 0) {
        return func_08B1830C(game, answer);
    }
    return 0u;
}

// Runs the step and reports its error; 0 on success.
GT_FUNCTION(0x08B14EF4u, func_08B14EF4, Word, (Game &game, u32, u32 a1, u32 a2)) {
    u32 status = 0u;
    {
        Frame frame(game, 0x10u);
        status = call_address(game, 0x08C7A838u, {a1, a2, a2}).v0;
    }
    if (static_cast<s32>(status) < 0) {
        return func_08B1830C(game, status);
    }
    return 0u;
}

// Runs the call with 0x1ED and reports its error; 0 on success.
GT_FUNCTION(0x08B14F2Cu, func_08B14F2C, Word, (Game &game, u32, u32 a1)) {
    u32 status = 0u;
    {
        Frame frame(game, 0x10u);
        status = call_address(game, 0x08C7A810u, {a1, 0x1EDu}).v0;
    }
    if (static_cast<s32>(status) < 0) {
        return func_08B1830C(game, status);
    }
    return 0u;
}

GT_FUNCTION(0x08B14F64u, func_08B14F64, Word, (Game &game, u32, u32 argument_value)) {
    u32 answer;
    {
        Frame frame(game, 0x10u);
        answer = call_address(game, 0x08C7A878u, {argument_value}).v0;
    }
    if (static_cast<s32>(answer) < 0) {
        return func_08B1830C(game, answer);
    }
    return 0u;
}

GT_FUNCTION(0x08B14F98u, func_08B14F98, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0u;
}

GT_FUNCTION(0x08B14FE4u, func_08B14FE4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B14D28(game, self, a1, a2, a3);
     // lui $a0, 0xA leaves the high half in a0
    const u32 head = word(game, 0x08D77350u);
    const u32 node = self + 0xA8u;
    put(game, node + 4u, self);
    put(game, node, head);
    put(game, 0x08D77350u, node);
    return node;
}

// Object a1: when word(+0xC) is set, stores 2 at +4 and returns -1. Otherwise calls 0x08C7A818(word(+0x10), word(a2 + 4),
// word(a1)); a negative result goes through 0x08B1830C and is stored at +4. Returns the call's result (-1 on the first branch).
GT_FUNCTION(0x08B15020u, func_08B15020, Word, (Game &game, u32, u32 self, u32 request)) {
    Frame frame(game, 0x10u);
    u32 result = 0xFFFFFFFFu;
    if (word(game, self + 0xCu) != 0u) {
        put(game, self + 4u, 2u);
    } else {
        result = call_address(game, 0x08C7A818u, {word(game, self + 0x10u), word(game, request), word(game, request + 4u)}).v0;
        if (static_cast<s32>(result) < 0) {
            const u32 status = func_08B1830C(game, result);
            put(game, self + 4u, status);
        }
    }
    return result;
}

// 0x08B15360 (a0 = an argument of the first call, a1 = a holder): 0x08B104F8(a0, a1), then the status
// 0x08B33A24(a1[4]); a negative status is turned into a value by 0x08B1830C that goes to a1[1]. v0 = the status.
GT_FUNCTION(0x08B15360u, func_08B15360, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    func_08B104F8(game, self, holder);
    const u32 status = func_08B33A24(game, word(game, holder + 0x10u));
    if (static_cast<s32>(status) < 0) {
        const u32 converted = func_08B1830C(game, status);
        put(game, holder + 4u, converted);
    }
    return status;
}

// 0x08B153B0(a0?, a1 = a record, a2 = a pointer pair): calls 0x08B33E50(a0 = [a1+0x10], a1 = [a2], a2 = [a2+4]); the result is kept, and when it is
// negative 0x08B1830C(result) runs and its result is stored at [a1+4]. Returns the first result.
GT_FUNCTION(0x08B153B0u, func_08B153B0, Word, (Game &game, u32, u32 record, u32 pair_value)) {
    Frame frame(game, 0x10u);
    const u32 target = word(game, record + 0x10u);
    const u32 size = word(game, pair_value + 4u);
    const u32 data = word(game, pair_value);
    const u32 result = func_08B33E50(game, target, data, size);
    if (static_cast<s32>(result) < 0) {
        put(game, record + 4u, func_08B1830C(game, result));
    }
    return result;
}

GT_FUNCTION(0x08B154C0u, func_08B154C0, Void, (Game &game, u32 a0)) {
    gt_libc_free(game, a0);
}

GT_FUNCTION(0x08B154C8u, func_08B154C8, Word, (Game &)) {
    return 0x08D47840u;
}

// Constructor: points at the static buffer, capacity 0x8000.
GT_FUNCTION(0x08B15530u, func_08B15530, Word, (Game &game, u32 self)) {
    put(game, self, 0x08D47880u);
    put(game, self + 4u, 0x8000u);
    return self;
}

// 0x08B1554C (a0 = handle, a1 = destination, a2 = length): reads `length` bytes for the handle through 0x08B0C650 into the destination:
// a first chunk up to the next 16-byte boundary, then blocks of up to 0x8000 bytes through the staging buffer 0x08D47880 (copied out in
// 128- and 16-byte pieces), then the sub-16-byte tail. v0 = the length, or the first negative answer. The lock 0x08D47840 brackets it.
GT_FUNCTION(0x08B1554Cu, func_08B1554C, Word, (Game &game, u32 handle, u32 destination, u32 length)) {
    Frame frame(game, 0x90u);
    put(game, frame.at(0x58u), handle);
    put(game, frame.at(0x5Cu), length);
    gt_libc_page_heap_heap_lock(game, 0x08D47840u);
    u32 result = 0u; // s2
    u32 pending = length;
    put(game, frame.at(0x20u), pending);
    [&]() {
        const u32 misalignment = destination & 0xFu;
        if (misalignment != 0u) {
            u32 chunk = 0x10u - misalignment;
            if (length < chunk) chunk = length;
            put(game, frame.at(0x10u), destination);
            put(game, frame.at(0x14u), chunk);
            pending = length - chunk;
            put(game, frame.at(0x20u), pending);
            destination += chunk;
            result = func_08B0C650(game, handle, frame.at(0x10u));
            if (static_cast<s32>(result) < 0) return;
        }
        auto tail = [&]() {
            put(game, frame.at(0u), destination);
            put(game, frame.at(4u), pending);
            result = func_08B0C650(game, handle, frame.at(0u));
            if (static_cast<s32>(result) < 0) return;
            result = length;
        };
        if (pending < 0x10u) {
            if (pending == 0u) {
                result = length;
                return;
            }
            tail();
            return;
        }
        for (;;) {
            u32 bulk = pending & ~0xFu;
            if (bulk == 0u) {
                tail();
                return;
            }
            if (bulk > 0x7FFFu) bulk = 0x8000u;
            pending -= bulk;
            put(game, frame.at(0x20u), pending);
            put(game, frame.at(8u), 0x08D47880u);
            put(game, frame.at(0xCu), bulk);
            result = func_08B0C650(game, handle, frame.at(8u));
            if (static_cast<s32>(result) < 0) return;
            u32 source = 0x08D47880u;
            const u32 blocks = bulk >> 7;
            const u32 units = (bulk >> 4) & 7u;
            for (u32 b = 0; b < blocks; ++b) {
                u32 words[32];
                for (u32 k = 0; k < 32u; ++k) words[k] = word(game, source + 4u * k);
                for (u32 k = 0; k < 32u; ++k) put(game, destination + 4u * k, words[k]);
                source += 0x80u;
                destination += 0x80u;
            }
            for (u32 u = 0; u < units; ++u) {
                u32 words[4];
                for (u32 k = 0; k < 4u; ++k) words[k] = word(game, source + 4u * k);
                for (u32 k = 0; k < 4u; ++k) put(game, destination + 4u * k, words[k]);
                source += 0x10u;
                destination += 0x10u;
            }
            if (pending >= 0x10u) continue;
            if (pending == 0u) {
                result = length;
                return;
            }
            tail();
            return;
        }
    }();
    gt_libc_page_heap_heap_unlock(game, 0x08D47840u);
    return result;
}

GT_FUNCTION(0x08B1587Cu, func_08B1587C, Word, (Game &game)) {
    return gt_libc_page_heap_heap_lock(game, 0x08D4F880u);
}

GT_FUNCTION(0x08B15888u, func_08B15888, Word, (Game &game)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08D4F880u));
}

// Sets a pair in the 512-entry table.
GT_FUNCTION(0x08B15894u, func_08B15894, Void, (Game &game, u32 index, u32 a1, u32 a2)) {
    if (index < 0x200u) {
        put(game, 0x08D4F8A8u + (index << 3), a1);
        put(game, 0x08D4F8A8u + (index << 3) + 0x4u, a2);
    }
}

GT_FUNCTION(0x08B15934u, func_08B15934, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9070u);
    return func_08B0C23C(game, self);
}

GT_FUNCTION(0x08B15944u, func_08B15944, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9070u);
    return func_08B0C23C(game, self);
}

GT_FUNCTION(0x08B15954u, func_08B15954, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9070u);
    {
        Frame frame(game, 0x10u);
        func_08B0C23C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B159BCu, func_08B159BC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD9088u);
        func_08B15944(game, self + 0xF8u);
    }
    func_08B0DDDC(game, self + 0x0u);
}

GT_FUNCTION(0x08B159F4u, func_08B159F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9088u);
    {
        Frame frame(game, 0x10u);
        func_08B15944(game, self + 0xF8u);
    }
    func_08B0DDDC(game, self);
}

GT_FUNCTION(0x08B15A2Cu, func_08B15A2C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9088u);
    {
        Frame frame(game, 0x10u);
        func_08B15944(game, self + 248u);
        func_08B0DDDC(game, self);
    }
    func_08B64654(game, self);
}

// func_08B15AC8(_, object): func_08B0EA58(object), then the virtual +0x4 of the object when set (tail call).
GT_FUNCTION(0x08B15AC8u, func_08B15AC8, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B0EA58(game, object);
    }
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 4u), {object});
}

// func_08B15B10(this, a, b): the object +0x54's +0x34 = a and +0x38 = b.
GT_FUNCTION(0x08B15B10u, func_08B15B10, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = word(game, a0 + 84u);
    put(game, object + 56u, a2);
    put(game, object + 52u, a1);
}

// Static constructor/destructor: clears the table and registers, or unregisters.
GT_FUNCTION(0x08B15B20u, func_08B15B20, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) return 0x08D50000u;
        for (u32 entry = 0x08D4F8A8u; entry != 0x08D508A8u; entry += 0x8u) {
            put(game, entry, 0u);
            put(game, entry + 0x4u, 0u);
        }
        return func_08B28DCC(game, 0x08D4F880u);
    } else if (initialize == 0u && priority == 0xFFFFu) {
        return func_08B28DC4(game, 0x08D4F880u);
    }
    return 0xFFFFu;
}

// Clears a byte of the object at +0x54 and copies a pair into it.
GT_FUNCTION(0x08B15B98u, func_08B15B98, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x54u);
    put8(game, object + 0x30u, 0u);
    const u32 second = word(game, a1 + 4u);
    const u32 first = word(game, a1);
    put(game, object + 0x2Cu, second);
    put(game, object + 0x28u, first);
    return object;
}

// Clears a pair in the 512-entry table.
GT_FUNCTION(0x08B15BB4u, func_08B15BB4, Void, (Game &game, u32 index)) {
    if (index < 0x200u) {
        put(game, 0x08D4F8A8u + (index << 3), 0u);
        put(game, 0x08D4F8A8u + (index << 3) + 0x4u, 0u);
    }
}

// 0x08B15BDC (a0 = object): 0x08B0CDC8 then five fields stored (vtable +0, +0x18, +0x34, +0x38 = 0x200, +0x1C = 0).
// v0 ends as the last stored constant, v1 as 0x200.
GT_FUNCTION(0x08B15BDCu, func_08B15BDC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0CDC8(game, self);
    put(game, self + 0x18u, 0x08B15FC0u);
    put(game, self + 0x00u, 0x08CD9070u);
    put(game, self + 0x34u, 0x08D4F8A8u);
    put(game, self + 0x38u, 0x200u);
    put(game, self + 0x1Cu, 0u);
    return 0x08D4F8A8u;
}

// func_08B15F40(_, key{a, b}) -> the record r = func_08B15EBC(...) (0 when none): its +0x14 byte = 1, +0x30 byte = 0,
// +0x28 / +0x2C of its +0xF8 block = the pair, +0x7C = 0.
GT_FUNCTION(0x08B15F40u, func_08B15F40, Word, (Game &game, u32 a0, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08B15EBC(game, a0);
    if (record == 0u) return record;
    const u32 block = record + 248u;
    put8(game, block + 48u, 0u);
    const u32 second = word(game, key + 4u), first = word(game, key);
    put8(game, block + 20u, 1u);
    put(game, block + 40u, first);
    put(game, block + 44u, second);
    put(game, record + 124u, 0u);
    return record;
}

// 0x08B15F8C: base constructor, vtable 0x08CD9088 at +0, tail func_08B15C30(this + 0xF8).
GT_FUNCTION(0x08B15F8Cu, func_08B15F8C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B0E008(game, self);
    put(game, self, 0x08CD9088u);
    frame.close();
    return func_08B15C30(game, self + 0xF8u);
}

// Reads a PAC archive through the open file of `loader` and hands each entry to its handler or places it in the buffer. Returns the
// bytes used, or a negative result with the error code at loader +4 (0xF busy, 3 memory, 5 reading, 2 magic, 0x15 a handler).
// Loader: +8 file (+0xB8 size), +0x20 busy, +0x28 buffer, +0x2C size limit, +0x30 buffer owned, +0x34 handlers, +0x38 typed handlers.
GT_FUNCTION(0x08B15FC0u, func_08B15FC0, Word, (Game &game, u32, u32 loader)) {
    Frame frame(game, 0x70u);
    const auto fail = [&](u32 code) -> u32 {
        func_08B0C71C(game, loader);
        put(game, loader + 4u, code);
        return 0xFFFFFFFFu;
    };
    const auto fail_read = [&](u32 result) -> u32 {
        func_08B0C71C(game, loader);
        put(game, loader + 4u, 5u);
        return result;
    };
    // A byte-reversed word at `address`, any alignment.
    const auto reverse = [&](u32 address) {
        const u32 byte0 = u8_at(game, address);
        const u32 byte1 = u8_at(game, address + 1u);
        const u32 byte2 = u8_at(game, address + 2u);
        const u32 byte3 = u8_at(game, address + 3u);
        put8(game, address, byte3);
        put8(game, address + 1u, byte2);
        put8(game, address + 2u, byte1);
        put8(game, address + 3u, byte0);
    };
    // The handler record of an entry: its first halfword indexes a table of 8-byte records when loader +0x38 is not negative,
    // else every entry shares the record at +0x34.
    const auto handler_of = [&](u32 entry) -> u32 {
        if (s32_at(game, loader + 0x38u) >= 0) return word(game, loader + 0x34u) + u16_at(game, entry) * 8u;
        return word(game, loader + 0x34u);
    };

    const u32 file_size = word(game, word(game, loader + 8u) + 0xB8u);
    u32 limit = word(game, loader + 0x2Cu);
    u32 buffer = word(game, loader + 0x28u);
    if (word(game, loader + 0x20u) != 0u) {
        put(game, loader + 4u, 0xFu);
        return 0xFFFFFFFFu;
    }
    if (file_size < limit) limit = file_size;
    const u32 opened = func_08B0C880(game, loader);
    if (signed_of(opened) < 0) return opened;
    u32 size = limit;
    if (buffer == 0u) {
        size = limit != 0u ? limit : 0x800u;
        buffer = func_08B15490(game, size, 1u);
        if (buffer == 0u) return fail(3u);
        put8(game, loader + 0x30u, 1u);
    }
    put(game, loader + 0x28u, buffer);
    if (size < 0x40u) return fail(3u);

    // {buffer, size} pairs for the reads.
    put(game, frame.at(0x14u), 0x40u);
    put(game, frame.at(0x10u), buffer);
    const u32 header_read = func_08B0C650(game, loader, frame.at(0x10u));
    if (signed_of(header_read) < 0) return fail_read(header_read);

    u32 native = 0u;
    const u32 magic = word(game, buffer);
    if (magic == 0x4C434150u || magic == 0x50414342u) {
        native = 1u;
    } else if (magic == 0x42434150u || magic == 0x5041434Cu) {
        for (u32 offset = 4u; offset < 0x40u; offset += 4u) reverse(buffer + offset);
    } else {
        return fail(2u);
    }
    u32 header = buffer;  // where the entry count is read: the buffer, or its grown copy
    const u32 table_size = word(game, buffer + 0x3Cu) * 16u;
    const u32 start = table_size + 0x40u;
    if (size < start) {
        if (u8_at(game, loader + 0x30u) == 0u) return fail(3u);
        buffer = gt_libc_realloc(game, buffer, start);
        header = buffer;
        if (buffer == 0u) return fail(3u);
        size = start;
    }
    put(game, frame.at(8u), buffer + 0x40u);
    put(game, frame.at(0xCu), table_size);
    const u32 table_read = func_08B0C650(game, loader, frame.at(8u));
    if (signed_of(table_read) < 0) return fail_read(table_read);

    const auto count = [&] { return word(game, header + 0x3Cu); };
    // A foreign-endian archive: each entry's two halfwords and three words are byte-reversed.
    if (native == 0u) {
        for (u32 index = 0u; index < count(); ++index) {
            const u32 entry = buffer + 0x40u + index * 16u;
            const u32 byte0 = u8_at(game, entry);
            const u32 byte1 = u8_at(game, entry + 1u);
            const u32 byte2 = u8_at(game, entry + 2u);
            const u32 byte3 = u8_at(game, entry + 3u);
            put8(game, entry, byte1);
            put8(game, entry + 1u, byte0);
            put8(game, entry + 2u, byte3);
            put8(game, entry + 3u, byte2);
            reverse(entry + 4u);
            reverse(entry + 8u);
            reverse(entry + 0xCu);
        }
    }
    // The handlers' state, at frame +0x18: loader, size, buffer, native, index, entry, cursor, room, file position.
    const u32 state = frame.at(0x18u);
    if (u8_at(game, loader + 0x30u) != 0u) {
        put(game, frame.at(0x30u), 0u);
        put(game, frame.at(0x34u), 0u);
        put(game, frame.at(0x1Cu), size);
        put(game, frame.at(0x18u), loader);
        put(game, frame.at(0x20u), buffer);
        put8(game, frame.at(0x24u), native);
        put(game, frame.at(0x38u), size);
        for (u32 index = 0u; index < count(); ++index) {
            const u32 entry = buffer + 0x40u + index * 16u;
            put(game, frame.at(0x28u), index);
            put(game, frame.at(0x2Cu), entry);
            const u32 handler = handler_of(entry);
            if (handler != 0u && word(game, handler) != 0u) {
                if (signed_of(call_address(game, word(game, handler), {word(game, handler + 4u), state, 1u}).v0) < 0) return fail(0x15u);
                continue;
            }
            put(game, frame.at(0x1Cu), word(game, frame.at(0x1Cu)) + word(game, entry + 4u) + word(game, entry + 0xCu));
        }
        const u32 needed = word(game, frame.at(0x1Cu));
        if (size != needed) {
            buffer = gt_libc_realloc(game, buffer, needed);
            header = buffer;
            size = needed;
            if (buffer == 0u) return fail(3u);
        }
    }
    put8(game, frame.at(0x24u), native);
    put(game, frame.at(0x34u), size - start);
    put(game, frame.at(0x30u), buffer + start);
    put(game, frame.at(0x1Cu), size);
    put(game, frame.at(0x18u), loader);
    put(game, frame.at(0x20u), buffer);
    put(game, frame.at(0x38u), start);
    for (u32 index = 0u; index < count(); ++index) {
        const u32 entry = buffer + 0x40u + index * 16u;
        const u32 gap = word(game, entry + 8u) - word(game, frame.at(0x38u));
        const u32 bytes = word(game, entry + 0xCu);
        if (signed_of(func_08B158BC(game, loader, gap)) < 0) return fail(5u);
        put(game, frame.at(0x28u), index);
        const u32 position = gap + word(game, frame.at(0x38u));
        put(game, frame.at(0x38u), position);
        put(game, frame.at(0x2Cu), entry);
        const u32 handler = handler_of(entry);
        if (handler != 0u && word(game, handler) != 0u) {
            if (signed_of(call_address(game, word(game, handler), {word(game, handler + 4u), state, 0u}).v0) < 0) return fail(0x15u);
        } else {
            const u32 mask = word(game, entry + 4u) - 1u;
            const u32 cursor = word(game, frame.at(0x30u));
            const u32 placed = (mask + cursor) & ~mask;
            put(game, entry + 8u, placed);
            const u32 room = word(game, frame.at(0x34u)) - (placed - cursor);
            put(game, frame.at(0x30u), placed);
            put(game, frame.at(0x34u), room);
            if (room < bytes) return fail(3u);
            put(game, frame.at(0u), placed);
            put(game, frame.at(4u), bytes);
            if (signed_of(func_08B0C650(game, loader, frame.at(0u))) < 0) return fail(0x15u);
        }
        put(game, frame.at(0x38u), bytes + word(game, frame.at(0x38u)));
    }
    const u32 used = word(game, frame.at(0x30u)) - buffer;
    const u32 closed = func_08B0C71C(game, loader);
    if (signed_of(closed) >= 0) return used;
    return signed_of(used) >= 0 ? closed : used;
}

// 0x08B1660C: call 0x08B11830(this); this->+0x10 = a3, vtable 0x08CD90B8, this->+0xA0 = a1, this->+0xA4 = a2; v0 = vtable.
GT_FUNCTION(0x08B1660Cu, func_08B1660C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    func_08B11830(game, self);
    put(game, self + 0x10u, a3);
    put(game, self, 0x08CD90B8u);
    put(game, self + 0xA0u, a1);
    put(game, self + 0xA4u, a2);
    return 0x08CD90B8u;
}

GT_FUNCTION(0x08B1666Cu, func_08B1666C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD90B8u);
    func_08B11918(game, self);
}

GT_FUNCTION(0x08B1667Cu, func_08B1667C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD90B8u);
    func_08B11918(game, self);
}

GT_FUNCTION(0x08B1668Cu, func_08B1668C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD90B8u);
    {
        Frame frame(game, 0x10u);
        func_08B11918(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08B166C0u, func_08B166C0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0xA4u);
    Frame frame(game, 0x10u);
    return func_08B23FA0(game, object, a1);
}

GT_FUNCTION(0x08B166DCu, func_08B166DC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x000000A4u);
    Frame frame(game, 0x10u);
    return func_08B23E50(game, object);
}

GT_FUNCTION(0x08B16814u, func_08B16814, Void, (Game &)) {
}

// func_08B1284C with other constants:
GT_FUNCTION(0x08B1681Cu, func_08B1681C, Word, (Game &game, u32, u32 a1)) {
    return word(game, a1 + 0x50u);
}

GT_FUNCTION(0x08B169CCu, func_08B169CC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B0CE58(game, self);
        put(game, self, 2u);
        return self;
    }
}

// func_08B169FC(this, _, char *out, n) -> whether this's name (virtual +0xA0, func_08B17A98) fits in n: then
// it is copied to out (func_08B7BB6C); the name is released (func_08B17AA8).
GT_FUNCTION(0x08B169FCu, func_08B169FC, Word, (Game &game, u32 self, u32 a1, u32 out, u32 n)) {
    Frame frame(game, 0x20u);
    const u32 name = call_pointer(game, word(game, word(game, self) + 160u), {self, a1, out, n}).v0;
    const u32 text = func_08B17A98(game, name);
    u32 fits = 0u;
    if (gt_libc_strlen(game, text) < n) {
        fits = 1u;
        (void)func_08B7BB6C(game, out, text);
    }
    (void)func_08B17AA8(game, name);
    return fits;
}

GT_FUNCTION(0x08B16A8Cu, func_08B16A8C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B0CE58(game, self);
        put(game, self, 2u);
        return self;
    }
}

GT_FUNCTION(0x08B16ABCu, func_08B16ABC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08B0CE58(game, self);
        put(game, self, 2u);
        return self;
    }
}

GT_FUNCTION(0x08B16AECu, func_08B16AEC, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16AF4u, func_08B16AF4, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16AFCu, func_08B16AFC, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B04u, func_08B16B04, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B0Cu, func_08B16B0C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B16B14u, func_08B16B14, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08B17044u, func_08B17044, Word, (Game &game)) {
    return func_08B18088(game, 0x08D6112Cu);
}

GT_FUNCTION(0x08B17050u, func_08B17050, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B26A80(game, self);
    put(game, self, 0x08CD9188u);
    return 0x08CD9188u;
}

GT_FUNCTION(0x08B17080u, func_08B17080, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B26A80(game, self);
    put(game, self, 0x08CD9188u);
    return 0x08CD9188u;
}

GT_FUNCTION(0x08B170B0u, func_08B170B0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9188u);
    return func_08B24D3C(game, self);
}

GT_FUNCTION(0x08B170C0u, func_08B170C0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9188u);
    return func_08B24D3C(game, self);
}

GT_FUNCTION(0x08B170D0u, func_08B170D0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD9188u);
    {
        Frame frame(game, 0x10u);
        func_08B24D3C(game, self);
    }
    func_08B64654(game, self);
}

// 0x08B1728C (a0 = object): 0x08B0CC04 primes the 0x130-byte block at sp, the object's state words are set (-1 at
// +0x19F8, the block's address at +0x19E0, the byte at +0x19DC and the words at +0x19EC, +0x19F0, +0x19FC zero, the
// last one in the call's delay slot), the six members from +0x18D4 to +0x19B0 are primed with 0x08B28C74 and
// 0x08B0C808(sp) finishes.
GT_FUNCTION(0x08B1728Cu, func_08B1728C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x130u);
    func_08B0CC04(game, frame.at(0u));
    put(game, self + 0x19F8u, 0xFFFFFFFFu);
    put(game, self + 0x19E0u, frame.at(0u));
    put8(game, self + 0x19DCu, 0u);
    put(game, self + 0x19FCu, 0u);
    put(game, self + 0x19F0u, 0u);
    put(game, self + 0x19ECu, 0u);
    func_08B28C74(game, self + 0x18D4u);
    func_08B28C74(game, self + 0x1900u);
    func_08B28C74(game, self + 0x192Cu);
    func_08B28C74(game, self + 0x1958u);
    func_08B28C74(game, self + 0x1984u);
    func_08B28C74(game, self + 0x19B0u);
    func_08B0C808(game, frame.at(0u));
}

// ---- 0x08B17308: when this->+0x19DD is set, clear +0x19F0 and +0x19EC, 0x08B28C74(this + 0x1984),
// 0x08B28C44(this + 0x1900), then the flag. v0 = the last callee's. ----
GT_FUNCTION(0x08B17308u, func_08B17308, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 flag = u8_at(game, self + 0x19DDu);
    if (flag == 0u) {
        return 0u;
    }
    put(game, self + 0x19F0u, 0u);
    put(game, self + 0x19ECu, 0u);
    func_08B28C74(game, self + 0x1984u);
    result = func_08B28C44(game, self + 0x1900u);
    put8(game, self + 0x19DDu, 0u);
    return result;
}

// Takes the current pair of the table and hands it to func_08B28C74.
GT_FUNCTION(0x08B1734Cu, func_08B1734C, Word, (Game &game, u32 self)) {
    const u32 entry = (word(game, self + 0x1874u) << 3u) + self;
    const u32 first = word(game, entry + 0x1868u);
    const u32 second = word(game, entry + 0x1864u);
    put(game, self + 0x19E8u, first);
    put(game, self + 0x19E4u, second);
    return func_08B28C74(game, self + 0x192Cu);
}

// 0x08B173EC (a0 = an object): 0x08B28C44(object + 0x18D4) and, while the byte at +0x19DC stays non-zero,
// 0x08B17240(object) and 0x08B28C74(object + 0x1900); v0 is the byte that ended the loop (0).
GT_FUNCTION(0x08B173ECu, func_08B173EC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (;;) {
        func_08B28C44(game, self + 0x18D4u);
        const u32 flag = u8_at(game, self + 0x19DCu);
        if (flag == 0u) return flag;
        func_08B17240(game, self);
        func_08B28C74(game, self + 0x1900u);
    }
}

// Raises the flag at +0x19DC and passes on.
GT_FUNCTION(0x08B17444u, func_08B17444, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x19DCu, 0x1u);
    return func_08B173EC(game, a0);
}

GT_FUNCTION(0x08B17450u, func_08B17450, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    // Service loop: while the active flag is set, poll the stream and publish an error code.
    const u32 lock = self + 0x192C;
    Frame frame(game, 0x10);
    for (;;) {
        func_08B28C44(game, lock);
        const u32 active = u8_at(game, self + 0x19DC);
        result = active;
        if (active == 0) break;
        const u32 status = func_08B0C6B8(game, word(game, self + 0x19E0), self + 0x19E4);
        if (static_cast<s32>(status) < 0) {
            const u32 handler = word(game, self + 0x19FC);
            put(game, self + 0x19F8, status);
            if (handler != 0) {
                const u32 stream = word(game, self + 0x19E0);
                put(game, word(game, stream + 0x8) + 0xEC, handler);
            }
            func_08B28C74(game, self + 0x1958);
        } else {
            func_08B28C74(game, self + 0x1958);
        }
    }
    return result;
}

// func_08B17444 with other constants:
GT_FUNCTION(0x08B174C8u, func_08B174C8, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x19DCu, 0x1u);
    return func_08B17450(game, a0);
}

// 0x08B174D4: the table 0x08D6112C is prepared (0x08B1728C) and the two globals 0x08D62B40 and 0x08D62B3C are released
// (0x08B1B99C) and cleared when present. v0 ends as the last value loaded (0) or as the second release's result.
GT_FUNCTION(0x08B174D4u, func_08B174D4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B1728C(game, 0x08D6112Cu);
    u32 result = word(game, 0x08D62B40u);
    if (result != 0u) {
        func_08B1B99C(game, result);
        put(game, 0x08D62B40u, 0u);
    }
    result = word(game, 0x08D62B3Cu);
    if (result != 0u) {
        func_08B1B99C(game, result);
        put(game, 0x08D62B3Cu, 0u);
    }
}

// func_08B1753C() -> the object at 0x08D6112C when func_08B1815C accepts it, else 0.
GT_FUNCTION(0x08B1753Cu, func_08B1753C, Word, (Game &game)) {
    constexpr u32 kSingleton112C = 0x08D6112Cu;
    Frame frame(game, 0x10u);
    return func_08B1815C(game, kSingleton112C) != 0u ? kSingleton112C : 0u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B17570 (a0 = the object): construct the base with 0x08B18264(a0, sp) over a frame pair (0x08D59100, 0x8000),
// store the vtable 0x08CD91A0 at +0, initialise the six 0x2C-byte sub-objects at +0x18D4..+0x19B0 through
// 0x08B28D34, and clear +0x19FC (word), +0x19DC / +0x19DD (bytes) and +0x19E4..+0x19F0 (four words).
// v0 = the last 0x08B28D34 result (nothing after the calls writes v0).
GT_FUNCTION(0x08B17570u, func_08B17570, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0x08D59100u);
    put(game, frame.at(4u), 0x8000u);
    func_08B18264(game, self, frame.at(0u));
    put(game, self, 0x08CD91A0u);
    func_08B28D34(game, self + 0x18D4u);
    func_08B28D34(game, self + 0x1900u);
    func_08B28D34(game, self + 0x192Cu);
    func_08B28D34(game, self + 0x1958u);
    func_08B28D34(game, self + 0x1984u);
    result = func_08B28D34(game, self + 0x19B0u);
    put(game, self + 0x19FCu, 0u);
    put8(game, self + 0x19DCu, 0u);
    put8(game, self + 0x19DDu, 0u);
    put(game, self + 0x19E4u, 0u);
    put(game, self + 0x19E8u, 0u);
    put(game, self + 0x19ECu, 0u);
    put(game, self + 0x19F0u, 0u);
    return result;
}

// Initialises the object at a0: a 2-word descriptor {0x08D59100, 0x8000} is passed to 08B18264 with a0, the vtable is set
// to 0x08CD91A0, six sub-objects (+0x18D4, +0x1900, +0x192C, +0x1958, +0x1984, +0x19B0) are set up by 08B28D34, then the
// flags and words +0x19DC..+0x19F0 are cleared. v0 is the last callee's.
GT_FUNCTION(0x08B17604u, func_08B17604, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 descriptor = frame.at(0u);
    put(game, descriptor, 0x08D59100u);
    put(game, descriptor + 4u, 0x8000u);
    func_08B18264(game, self, descriptor);
    put(game, self, 0x08CD91A0u);
    func_08B28D34(game, self + 0x18D4u);
    func_08B28D34(game, self + 0x1900u);
    func_08B28D34(game, self + 0x192Cu);
    func_08B28D34(game, self + 0x1958u);
    func_08B28D34(game, self + 0x1984u);
    func_08B28D34(game, self + 0x19B0u);
    put(game, self + 0x19FCu, 0u);
    put8(game, self + 0x19DCu, 0u);
    put8(game, self + 0x19DDu, 0u);
    put(game, self + 0x19E4u, 0u);
    put(game, self + 0x19E8u, 0u);
    put(game, self + 0x19ECu, 0u);
    put(game, self + 0x19F0u, 0u);
}

GT_FUNCTION(0x08B17744u, func_08B17744, Word, (Game &game, u32 self, u32 request, u32 range)) {
    // Takes a new buffer request (a2 = start, size) at +0x19DD, or queues it as pending.
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (u8_at(game, request + 0x15u) == 0u) {
        if (u8_at(game, self + 0x19DDu) == 0u) {
            put(game, self + 0x19E0u, request);
            put(game, self + 0x19F8u, 0u);
            put(game, self + 0x19FCu, 0u);
            const u32 start = word(game, range);
            const u32 size = word(game, range + 4u);
            put8(game, self + 0x19DDu, 1u);
            put(game, self + 0x1Cu, start + size);
            put(game, self + 0x14u, start);
            put(game, self + 0x18u, start);
            func_08B28C74(game, self + 0x18D4u);
        } else {
            const u32 size = word(game, range + 4u);
            const u32 start = word(game, range);
            put(game, self + 0x19F0u, size);
            put(game, self + 0x19ECu, start);
            func_08B28C74(game, self + 0x1984u);
        }
        func_08B28C44(game, self + 0x19B0u);
        result = word(game, self + 0x19F8u);
        if (result == 0u) result = word(game, self + 0x19F4u);
    }
    return result;
}

// 0x08B17924: creates two global handles once. 0x08D62B40 from the record {0x08B17444, 0x08D6112C, 0, 0x2800} through
// 0x08B2E314(3, 2) / 0x08B2E134 / 0x08B1B92C, then 0x08D62B3C from {0x08B174C8, 0x08D6112C} through 0x08B2E314(3, -1) / 0x08B2E134 /
// 0x08B1B96C. v0 is the second handle.
GT_FUNCTION(0x08B17924u, func_08B17924, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    if (word(game, 0x08D62B40u) == 0u) {
        put(game, frame.at(0), 0x08B17444u);
        put(game, frame.at(4), 0x08D6112Cu);
        put(game, frame.at(0xC), 0x2800u);
        put(game, frame.at(8), 0u);
        const u32 token = func_08B2E314(game, 3u, 2u);
        const u32 thread = func_08B2E134(game, token);
        put(game, 0x08D62B40u, func_08B1B92C(game, frame.at(0), frame.at(8), thread, 0u));
    }
    if (word(game, 0x08D62B3Cu) == 0u) {
        put(game, frame.at(0xC), 0x08D6112Cu);
        put(game, frame.at(8), 0x08B174C8u);
        const u32 token = func_08B2E314(game, 3u, 0xFFFFFFFFu);
        const u32 thread = func_08B2E134(game, token);
        put(game, 0x08D62B3Cu, func_08B1B96C(game, frame.at(8), thread, 0u));
    }
}

GT_FUNCTION(0x08B179F0u, func_08B179F0, Void, (Game &)) {
}

GT_FUNCTION(0x08B179F8u, func_08B179F8, Void, (Game &)) {
}

GT_FUNCTION(0x08B17A00u, func_08B17A00, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B17A08u, func_08B17A08, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B17A10u, func_08B17A10, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B17A18u, func_08B17A18, Void, (Game &)) {
}

// func_08B17A20(this) -> the virtual +0x18.
GT_FUNCTION(0x08B17A20u, func_08B17A20, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0);
    call_address(game, word(game, answer + 0x18u), {a0});
}

GT_FUNCTION(0x08B17A30u, func_08B17A30, Void, (Game &)) {
}

// 0x08B34888(0x08D62BEC), then 0x08B1FBEC(0x08D62C78, self + 0x3C), then 0x08D62BEC is tail-called through
// 0x08B34B24.
GT_FUNCTION(0x08B17A38u, func_08B17A38, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, 0x08D62BECu);
        func_08B1FBEC(game, 0x08D62C78u, self + 0x3Cu);
    }
    return static_cast<u32>(func_08B34B24(game, 0x08D62BECu));
}

GT_FUNCTION(0x08B17A80u, func_08B17A80, Word, (Game &game, u32, u32 a1)) {
    return func_08B17A38(game, a1);
}

// func_08B17A88(x) -> func_08B2BFDC(the pool at 0x08D62B80, x).
GT_FUNCTION(0x08B17A88u, func_08B17A88, Word, (Game &game, u32 a0)) {
    constexpr u32 kPool2B80 = 0x08D62B80u; return func_08B2BFDC(game, kPool2B80, a0); }

GT_FUNCTION(0x08B17A98u, func_08B17A98, Word, (Game &game, u32 a0)) {
    constexpr u32 kPool2B80 = 0x08D62B80u; return func_08B2C1C0(game, kPool2B80, a0); }

// Forwarders: func_08B17AA8 / func_08B17A98(x) -> func_08B2C248 / func_08B2C1C0(the pool at 0x08D62B80, x);
// func_089BAC14(key) -> func_08A7C0D8(key, the table at 0x08CF6ED8); func_08A16E88(-, x) ->
// func_08966CF0(x); func_089C4558 -> func_08B599E0; func_089F0B04(this) -> func_08B0B36C(this + 0xC).
GT_FUNCTION(0x08B17AA8u, func_08B17AA8, Word, (Game &game, u32 a0)) {
    constexpr u32 kPool2B80 = 0x08D62B80u; return func_08B2C248(game, kPool2B80, a0); }

// func_08B17A88 with other constants:
GT_FUNCTION(0x08B17AB8u, func_08B17AB8, Word, (Game &game, u32 a0)) {
    constexpr u32 kPool2B80 = 0x08D62B80u; return func_08B2C124(game, kPool2B80, a0); }

// func_08B17AE4(this, x): +0x50 = x, +0x48 = func_08B17AC8, +0x4C = 0.
GT_FUNCTION(0x08B17AE4u, func_08B17AE4, Void, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kCallback7AC8 = 0x08B17AC8u;
    put(game, a0 + 0x50u, a1);
    put(game, a0 + 0x48u, kCallback7AC8);
    put(game, a0 + 0x4Cu, 0u);
}

// func_08B17AFC(this): func_08B1038C(this); for each of the 0x08CE0A30 records (304 bytes from 0x08D63C88): +0x38 = this and
// func_08B1FBEC(this + 0xA0, record + 0x3C).
GT_FUNCTION(0x08B17AFCu, func_08B17AFC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    (void)func_08B1038C(game);
    if (static_cast<s32>(word(game, 0x08CE0A30u)) <= 0) return;
    s32 i = 0;
    u32 record = 0x08D63C88u;
    do {
        put(game, record + 56u, self);
        (void)func_08B1FBEC(game, self + 160u, record + 60u);
        ++i;
        record += 304u;
    } while (i < static_cast<s32>(word(game, 0x08CE0A30u)));
}

// func_08B17B84() -> a request taken from the free pool (0x08D62C78, under the lock at 0x08D62BEC) and reset
// (func_08B17A20, its handler +0x30 = func_08B17A80, +0x34 cleared); 0 when the pool is empty.
GT_FUNCTION(0x08B17B84u, func_08B17B84, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    (void)func_08B34888(game, 0x08D62BECu);
    u32 request = 0u;
    if (const u32 node = word(game, 0x08D62C7Cu); node != 0u) {
        (void)func_08B1FC48(game, 0x08D62C78u, node);
        request = word(game, node);
    }
    (void)func_08B34B24(game, 0x08D62BECu);
    if (request != 0u) {
        (void)func_08B17A20(game, request);
        put(game, request + 48u, 0x08B17A80u);
        put(game, request + 52u, 0u);
    }
    return request;
}

// 0x08B17C10: base constructor, vtable 0x08CD91C8 at +0, tail func_08C4C82C(this + 0xA0).
GT_FUNCTION(0x08B17C10u, func_08B17C10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B11830(game, self);
    put(game, self, 0x08CD91C8u);
    frame.close();
    return func_08C4C82C(game, self + 0xA0u);
}

// func_08C3C784 with other constants:
GT_FUNCTION(0x08B17DCCu, func_08B17DCC, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CD91C8u);
        put(game, object + 0xA0u, 0x08CD7C98u);
        func_08B1FD74(game, object + 0xA0u);
        func_08B11918(game, object);
    }
    func_08B64654(game, object);
}

GT_FUNCTION(0x08B17EF0u, func_08B17EF0, Void, (Game &)) {
}

GT_FUNCTION(0x08B17EF8u, func_08B17EF8, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F00u, func_08B17F00, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F08u, func_08B17F08, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F10u, func_08B17F10, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F18u, func_08B17F18, Void, (Game &)) {
}

GT_FUNCTION(0x08B17F20u, func_08B17F20, Void, (Game &game)) {
    func_08C4CADC(game);
}

GT_FUNCTION(0x08B17F28u, func_08B17F28, Void, (Game &game)) {
    func_08C4CB24(game);
}

GT_FUNCTION(0x08B17FD8u, func_08B17FD8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD9270u);
    {
        Frame frame(game, 0x10u);
        func_08B28BE0(game);
    }
    return func_08B24DA4(game, self);
}

} // namespace gt::game
