// Structured rewrites of functions from 08B15EBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates a 0x138-byte object (0x08B62344), builds it (0x08B15C84) and initialises it with self (0x08B0EA48); on success
// its +0x30 is 0x08B15AC8, byte +0x68 is 1 and +0x34 is 0, otherwise the object is released through virtual +4. v0 = the object or 0.
GT_FUNCTION(0x08B15EBCu, func_08B15EBC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x138u));
    func_08B15C84(game, object);
    const u32 ok = func_08B0EA48(game, object, self);
    if (ok != 0u) {
        put(game, object + 0x30u, 0x08B15AC8u);
        put8(game, object + 0x68u, 1u);
        put(game, object + 0x34u, 0u);
        return object;
    } else {
        if (object != 0u) call_virtual(game, object, 4u, {object});
        return 0u;
    }
}

// Constructor of the 0xA8-byte object self: runs the base 0x08B11830 with the same arguments, then stores the vtable
// 0x08CD90B8, a3 at +0x10 and a1 / a2 at +0xA0 / +0xA4. Returns the vtable address in v0.
GT_FUNCTION(0x08B165ACu, func_08B165AC, Void, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x20u);
    func_08B11830(game, self);
    put(game, self + 0x10u, third);
    put(game, self, 0x08CD90B8u);
    put(game, self + 0xA0u, first);
    put(game, self + 0xA4u, second);
}

// Runs the base constructor 0x08B11830 on self, stores the vtable 0x08CD91C8 and tail-calls 0x08C4C82C on self+0xA0.
GT_FUNCTION(0x08B17C44u, func_08B17C44, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08B11830(game, self);
        put(game, self, 0x08CD91C8u);
    }
    func_08C4C82C(game, self + 0xA0u);
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
GT_FUNCTION(0x08B17F30u, func_08B17F30, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08B26AD4(game, self);
    put(game, self, 0x08CD9270u);
    func_08B28D34(game, self + 0x182Cu);
    put(game, self + 0x1858u, 0u);
    const u32 entries = self + 0x1864u;
    put(game, self + 0x1860u, word(game, source + 4u));
    put(game, self + 0x185Cu, word(game, source));
    u32 cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        put(game, cursor, 0u);
        put(game, cursor + 4u, 0u);
        cursor += 8u;
    }
    const u32 half = word(game, self + 0x1860u) >> 1;
    put8(game, self + 0x28u, 1u);
    put(game, self + 0x1874u, 0u);
    put(game, self + 0x1868u, half);
    put(game, self + 0x1870u, half);
    const u32 base = word(game, self + 0x185Cu);
    const u32 sum = base + word(game, entries + 4u);
    put(game, self + 0x186Cu, sum);
    put(game, self + 0x1864u, base);
    return sum;
}

// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34), copies
// source+0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, sets byte +0x28, zeroes +0x1874, derives
// +0x1868/+0x1870 (the word at +0x1860 halved) and +0x186C (the base plus the second entry's); v0 ends as that sum.
GT_FUNCTION(0x08B18264u, func_08B18264, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08B26AD4(game, self);
    put(game, self, 0x08CD9270u);
    func_08B28D34(game, self + 0x182Cu);
    put(game, self + 0x1858u, 0u);
    const u32 entries = self + 0x1864u;
    put(game, self + 0x1860u, word(game, source + 4u));
    put(game, self + 0x185Cu, word(game, source));
    u32 cursor = entries;
    for (u32 remaining = 2u; remaining != 0u; --remaining) {
        put(game, cursor, 0u);
        put(game, cursor + 4u, 0u);
        cursor += 8u;
    }
    const u32 half = word(game, self + 0x1860u) >> 1;
    put8(game, self + 0x28u, 1u);
    put(game, self + 0x1874u, 0u);
    put(game, self + 0x1868u, half);
    put(game, self + 0x1870u, half);
    const u32 base = word(game, self + 0x185Cu);
    const u32 sum = base + word(game, entries + 4u);
    put(game, self + 0x186Cu, sum);
    put(game, self + 0x1864u, base);
}

// Fills the 0x20-byte record a0 for the path a1: after 0x08B0CE58, 0x08C7A848 stats the path into a frame block (mode at +0,
// 64-bit size at +8/+0xC). A negative status stores 0x08B1830C(status) at +0 and ends. Otherwise the record gets kind at +4
// (0 on an error, 3 for a FIFO, 1 for a directory or a short file, 2 for a recognised header), flag at +8 (1 for a header),
// value at +0x10 (negated second header word), 0 at +0x14, size at +0x18/+0x1C and 0 at +0. v0 = the record.
GT_FUNCTION(0x08B1837Cu, func_08B1837C, Void, (Game &game, u32 record, u32 path)) {
    Frame frame(game, 0x100u);
    func_08B0CE58(game, record);
    const u32 status = call_address(game, 0x08C7A848u, {path, frame.at(0u)}).v0;
    u32 size_low = word(game, frame.at(8u));
    u32 size_high = word(game, frame.at(0xCu));
    u32 value = size_low;
    u32 kind;
    u32 flag;
    if (status != 0u) {
        if (static_cast<s32>(status) < 0) {
            const u32 error = func_08B1830C(game, status);
            put(game, record, error);
            return;
        }
        kind = 0u;
        flag = 0u;
    } else if ((word(game, frame.at(0u)) & 0xF000u) == 0x1000u) {
        kind = 3u;
        flag = 0u;
    } else if ((static_cast<s32>(size_high) <= 0 && size_high != 0u) || (size_high == 0u && size_low < 9u)) {
        kind = 1u;
        flag = 0u;
    } else {
        kind = 1u;
        flag = 0u;
        const u32 descriptor = func_08B33C0C(game, path, 1u, 0u);
        const u32 buffer = (frame.at(0x97u)) & ~0x3Fu;
        if (static_cast<s32>(descriptor) < 0) {
            size_low = word(game, frame.at(8u));
            size_high = word(game, frame.at(0xCu));
        } else {
            bool recognised = false;
            if (func_08B33D3C(game, descriptor, buffer, 8u) == 8u) {
                const u32 first = unaligned_word(game, buffer);
                if (first == 0xFFF7EEC5u || first == 0xFEFDDB45u) {
                    const u32 second = unaligned_word(game, buffer + 4u);
                    value = 0u - second;
                    recognised = true;
                }
            }
            func_08B33A24(game, descriptor);
            size_low = word(game, frame.at(8u));
            if (recognised) {
                kind = 2u;
                flag = 1u;
            }
            size_high = word(game, frame.at(0xCu));
        }
    }
    put(game, record + 4u, kind);
    put(game, record + 8u, flag);
    put(game, record + 0x10u, value);
    put(game, record + 0x14u, 0u);
    put(game, record + 0x18u, size_low);
    put(game, record + 0x1Cu, size_high);
    put(game, record, 0u);
}

} // namespace gt::game
