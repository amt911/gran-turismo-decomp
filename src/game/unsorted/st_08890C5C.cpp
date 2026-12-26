// Structured rewrites of functions from 08890C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08890C5C {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word (the Allegrex `wsbw` instruction; records in this engine are big-endian).
static u32 byte_swapped_521(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

} // namespace st_08890C5C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08890C5C;

// Resolves the entry of `self` (a0) through 0x08890AC0 and its record through 0x0888F548; when the record's flags (+4,
// big-endian) are zero, adds the word at self+0 to the big-endian word at first+8; answers that value big-endian.
GT_FUNCTION(0x08890C5Cu, func_08890C5C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 first = func_08890AC0(game, self, a1);
    const u32 answer = func_0888F548(game, self);
    u32 value = word(game, first + 8u);
    if (byte_swapped_521(word(game, answer + 4u)) == 0u) {
        value = byte_swapped_521(byte_swapped_521(value) + word(game, self));
    }
    put(game, frame.at(0u), value);
    return byte_swapped_521(word(game, frame.at(0u)));
}

// Stores five words into the object (a0): a1..a3 at +0x8C..+0x94, t0 at +0x98, t1 at +0x9C.
GT_FUNCTION(0x08891080u, func_08891080, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    put(game, object + 0x8Cu, a1);
    put(game, object + 0x90u, a2);
    put(game, object + 0x94u, a3);
    put(game, object + 0x98u, a4);
    put(game, object + 0x9Cu, a5);
}

// Resets the object (a0) through 0x088DAD00(object->0x8C, 0), then tail-calls the virtual slot +0x20 of object->0x94.
GT_FUNCTION(0x088910E4u, func_088910E4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        func_088DAD00(game, word(game, object + 0x8Cu), 0u);
    }
    const u32 target = word(game, object + 0x94u);
    const u32 vtable = word(game, target);
    call_address(game, word(game, vtable + 0x20u), {target});
}

// Stores five words into the object (a0): a1..a3 at +4..+0xC, t0 at +0x10, t1 at +0x14.
GT_FUNCTION(0x08891278u, func_08891278, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    put(game, object + 4u, a1);
    put(game, object + 8u, a2);
    put(game, object + 0xCu, a3);
    put(game, object + 0x10u, a4);
    put(game, object + 0x14u, a5);
}

// Stores five words (a1..a3, t0, t1) into the object at self+0 via 0x08891080, then into self+0x14 via 0x08891278.
GT_FUNCTION(0x088914B4u, func_088914B4, Void, (Game &game, u32 self, u32 value1, u32 value2, u32 value3, u32 value4, u32 value5)) {
    {
        Frame frame(game, 0x20u);
        const Saved saved(game.rt, game.ctx, frame,
                          {{31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08891080(game, word(game, self), value1, value2, value3, value4, value5);
    }
    func_08891278(game, word(game, self) + 0x14u, value1, value2, value3, value4, value5);
}

// Loads the entry `key` of `count` bytes into the buffer at self+0x34: when the capacity (+0x40) is at least `count`,
// 0x08891124(key, count) accepts it, the bytes are copied, the stream at self+0x4C is reset and 0x0889095C opens the
// record, whose flags (+0x7C, big-endian) go to self+0x58 with the byte at self+0x6A set. Returns 1 on success, 0 else.
GT_FUNCTION(0x08891854u, func_08891854, Void, (Game &game, u32 self, u32 key, u32 count)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    if (word(game, self + 0x40u) >= count && func_08891124(game, key) != 0u) {
        gt_libc_memcpy(game, word(game, self + 0x34u), key, count);
        func_08890068(game, word(game, self + 0x4Cu));
        const u32 stream = func_0889095C(game, word(game, self + 0x4Cu), 0u);
        const u32 record = byte_swapped_521(word(game, stream + 0xCu));
        const u32 flags = word(game, record + 0x7Cu);
        put8(game, self + 0x6Au, 1u);
        put(game, self + 0x58u, flags);
    }
}

// Builds two values from self+0xC with self+0x18 and self+0x1C into self+0x24 / +0x28, submits the indexed entry
// (self+0x44 + 4*self+0x70) with the object's words +4..+0x18 to 0x0888FBD8, feeds both 0x08890C5C and 0x08890B20
// results of that entry to 0x0889605C, runs 0x088963C4 on self+0x24, writes 0x481907FF into the indexed self+0x50
// and sets the byte at self+0x6B. Leaves the command in v0 and the indexed slot in v1.
GT_FUNCTION(0x08891984u, func_08891984, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 first = func_088984D4(game, word(game, self + 0xCu), word(game, self + 0x18u));
    put(game, self + 0x24u, first);
    const u32 second = func_088984D4(game, word(game, self + 0xCu), word(game, self + 0x1Cu));
    const u32 entry = word(game, self + word(game, self + 0x70u) * 4u + 0x44u);
    const u32 arg_c = word(game, self + 0xCu);
    const u32 arg_10 = word(game, self + 0x10u);
    const u32 arg_14 = word(game, self + 0x14u);
    const u32 arg_18 = word(game, self + 0x18u);
    const u32 arg_8 = word(game, self + 8u);
    const u32 arg_4 = word(game, self + 4u);
    put(game, self + 0x28u, second);
    func_0888FBD8(game, entry, arg_4, arg_8, arg_c, arg_10, arg_14, 1u, arg_18);
    const u32 key = word(game, self + 0x24u);
    const u32 entry2 = word(game, self + word(game, self + 0x70u) * 4u + 0x44u);
    const u32 first_value = func_08890C5C(game, entry2, 0u);
    const u32 entry3 = word(game, self + word(game, self + 0x70u) * 4u + 0x44u);
    const u32 second_value = func_08890B20(game, entry3, 0u);
    func_0889605C(game, key, first_value, second_value);
    func_088963C4(game, word(game, self + 0x24u));
    const u32 slot = self + word(game, self + 0x70u) * 4u;
    put(game, slot + 0x50u, 0x481907FFu);
    put8(game, self + 0x6Bu, 1u);
    return 0x481907FFu;
}

// Tail-calls 0x088921E0 with the pointed-to object (a0 = *a0) and a null seventh argument (t2).
GT_FUNCTION(0x0889245Cu, func_0889245C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    return func_088921E0(game, word(game, a0), a1, a2, a3, a4, a5, 0u);
}

// Tail-calls 0x088921E0 with the pointed-to object (a0 = *a0) and t2 = 1, the other arguments unchanged.
GT_FUNCTION(0x08892468u, func_08892468, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    func_088921E0(game, word(game, a0), a1, a2, a3, a4, a5, 1u);
}

// Clears 0x26D0 bytes of the object (a0) with memset (0x08B36018) and sets the two sentinels at +0x22A8 / +0x22AC to -1;
// returns the memset result.
GT_FUNCTION(0x08892B68u, func_08892B68, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 result = gt_libc_memset(game, self, 0u, 0x26D0u);
    put(game, self + 0x22A8u, 0xFFFFFFFFu);
    put(game, self + 0x22ACu, 0xFFFFFFFFu);
    return result;
}

} // namespace gt::game
