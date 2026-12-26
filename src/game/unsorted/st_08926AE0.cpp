// Structured rewrites of functions from 08926AE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08926AE0 {

using namespace gt::game::structured;

namespace {

// ORs `bits` into the byte or word at `address` and answers the new value.
static u32 set_byte_bits_048(Runtime &rt, u32 address, u32 bits) {
    const u32 value = u8_at(rt, address) | bits;
    put8(rt, address, value);
    return value;
}
static u32 set_word_bits_048(Runtime &rt, u32 address, u32 bits) {
    const u32 value = word(rt, address) | bits;
    put(rt, address, value);
    return value;
}

} // namespace

} // namespace st_08926AE0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08926AE0;

// Updates the object (a1-a3 go on to its virtual +0x48): copies the vector at +0x50 to +0xB0 and counts the update at +0x1F4.
// The vector at +0x70 is then cleared (flag +0xC0 set) or rebuilt from +0x50 through 0x08B4A8D4 and 0x08B4A6D4.
GT_FUNCTION(0x08926AE0u, func_08926AE0, Void, (Game &game, u32 object, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x40u);
    const u32 source = object + 0x50u;
    const u32 previous = object + 0xB0u;
    const u32 result = object + 0x70u;
    func_08926008(game, object + 0x10u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, previous + offset, word(game, source + offset));
    put(game, object + 0x1F4u, word(game, object + 0x1F4u) + 1u);
    call_virtual(game, object, 0x48u, {object, second, third, fourth});
    const u32 cleared = u8_at(game, object + 0xC0u);
    if (cleared != 0u) {
        put(game, result, 0u);
        put(game, result + 0xCu, 0u);
        put(game, result + 4u, 0u);
        put(game, result + 8u, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), word(game, source + offset));
    func_08B4A8D4(game, frame.at(0u), frame.at(0u), previous);
    const float scale = float_at(game, 0x08CDDD68u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(0x10u + offset), word(game, frame.at(offset)));
      // the address half of the scale, which the callee may leave in place
    func_08B4A6D4(game, frame.at(0x10u), scale);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, result + offset, word(game, frame.at(0x10u + offset)));
}

// When the list's current 8-byte entry is empty, steps the index (a3: backwards, a2 == 1: back to 0) until 0x08927BC8 accepts an entry.
// a0 = owner, a1 = list (entries, count, index). Answers 1 if the index stayed, else tells 0x089274C8 and answers 0.
GT_FUNCTION(0x08927BE4u, func_08927BE4, Word, (Game &game, u32 owner, u32 list, u32 a2, u32 a3)) {
    const bool rewind = (a2 & 0xFFu) == 1u;
    const bool backwards = (a3 & 0xFFu) != 0u;
    Frame frame(game, 0x20u);
    const u32 start = word(game, list + 8u);
    u32 index = start;
    if (word(game, word(game, list) + start * 8u) == 0u) {
        s32 count = s32_at(game, list + 4u);
        for (s32 step = 0; step < count; ++step) {
            const u32 entry = word(game, list) + index * 8u;
            const u32 accepted = func_08927BC8(game, owner, word(game, entry + 4u));
            index = word(game, list + 8u);
            if (accepted != 0u) break;
            index = backwards ? index - 1u : index + 1u;
            put(game, list + 8u, index);
            if (rewind) {
                put(game, list + 8u, 0u);
                index = 0u;
            }
            count = s32_at(game, list + 4u);
            if (signed_of(index) >= count) {
                index = 0u;
                put(game, list + 8u, index);
            } else if (signed_of(index) < 0) {
                index = static_cast<u32>(count) - 1u;
                put(game, list + 8u, index);
            }
        }
    }
    if (start == index) {
        return 1u;
    }
    func_089274C8(game, owner, list);
    return 0u;
}

// Acts on the object (a0) while its state word +0x1FB8 is 3 and nothing holds it back: either activates the holder +0x1F70
// or, when 0x08927120 and 0x0892778C agree, goes on to 0x089281E4(object, 3).
GT_FUNCTION(0x089282E0u, func_089282E0, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, object + 0x1FB8u) != 3u) return;
        if (func_089273B4(game, object) != 0u) return;
        const u32 pending = word(game, object + 0x2050u);
        if (pending != 0u) return;
        const u32 blocked = u8_at(game, object + 0x2054u);
        if (blocked == 1u) return;
        const u32 record = func_0892778C(game, object, 3u);
        if (u8_at(game, record + 0xCCu) == 0u) {
            const u32 holder = word(game, object + 0x1F70u);
            put(game, object + 0x1FA4u, holder);
            call_virtual(game, holder, 0x18u, {holder, 0u});
            put8(game, object + 0x1FC5u, 1u);
            return;
        }
        const u32 first = func_08927120(game, object);
        const u32 second = func_0892778C(game, object, 0u);
        if (first != second) return;
    }
    func_089281E4(game, object, 3u);
}

// A float of the object (a0): for kind 3 (0x089277BC) the larger of 1.0 and sqrt(0x08B4A720 of the offset between two points) - 2.0,
// otherwise the float at +0xA8 of its record (0x089277B4).
GT_FUNCTION(0x08928794u, func_08928794, Float, (Game &game, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 offset_vector = frame.at(8u);
    if (func_089277BC(game, object) != 3u) {
        const u32 record = func_089277B4(game, object);
        return float_at(game, record + 0xA8u);
    }
    for (u32 offset = 0x14u; offset <= 0x20u; offset += 4u) put(game, frame.at(offset), 0u);
    const u32 record = func_089277B4(game, object);
    func_08926AB8(game, record, frame.at(0x14u));
    func_08928194(game, offset_vector, object);
    const float x = float_at(game, frame.at(8u)) - float_at(game, frame.at(0x14u));
    const float y = float_at(game, frame.at(0xCu)) - float_at(game, frame.at(0x18u));
    const float z = float_at(game, frame.at(0x10u)) - float_at(game, frame.at(0x1Cu));
    put_float(game, frame.at(8u), x);
    put_float(game, frame.at(0xCu), y);
    put_float(game, frame.at(0x10u), z);
    put_float(game, frame.at(4u), 1.0f);
    const float square = func_08B4A720(game, offset_vector);
    const float reach = std::sqrt(square) - 2.0f;
    const float floor = float_at(game, frame.at(4u));
    return floor < reach ? reach : floor;
}

// Setter switch of the object (a0): when a2 is non-zero, selector a1 (0..44, jump table at 0x08C8A8E0) picks which counter to
// change or which flag bits to set or clear.
GT_FUNCTION(0x0892AB78u, func_0892AB78, Void, (Game &game, u32 object, u32 selector, u32 a2)) {
    if (a2 == 0u) return;
    if (selector >= 45u) {
        return;
    }
      // the table entry: what the selectors without a setter answer
    switch (selector) {
    case 1u:
    case 2u: {
        const u32 delta = selector == 1u ? 2u : 0xFFFFFFFEu;
        const u32 flags = u8_at(game, object);
        const u32 count = delta + u16_at(game, object + 4u);
        put8(game, object + 1u, 0u);
        put16(game, object + 4u, count);
        put8(game, object, flags & ~1u);
        break;
    }
    case 3u: {
        const u32 flags = u8_at(game, object);
        put16(game, object + 8u, 1u);
        put8(game, object, flags & 0x9Du);
        break;
    }
    case 5u: {
        const u32 flags = u8_at(game, object);
        put16(game, object + 0xAu, 1u);
        put8(game, object, flags & ~4u);
        break;
    }
    case 6u: {
        const u32 flags = u8_at(game, object);
        put16(game, object + 0xEu, 1u);
        put8(game, object, flags & ~0x10u);
        break;
    }
    case 7u: {
        const u32 flags = u8_at(game, object);
        const u32 value = u16_at(game, object + 0xCu) | 1u;
        put16(game, object + 0xCu, value);
        put8(game, object, flags & ~8u);
        break;
    }
    case 8u:
    case 9u: {
        const u32 delta = selector == 8u ? 1u : 0xFFFFFFFFu;
        const u32 count = delta + u8_at(game, object + 2u);
        put8(game, object + 2u, count);
        break;
    }
    case 4u: (void)(set_byte_bits_048(game, object + 7u, 1u)); break;
    case 11u: (void)(set_byte_bits_048(game, object + 7u, 2u)); break;
    case 12u: (void)(set_byte_bits_048(game, object + 7u, 4u)); break;
    case 13u: (void)(set_byte_bits_048(game, object + 7u, 8u)); break;
    case 14u: (void)(set_word_bits_048(game, object + 0x28u, 2u)); break;
    case 28u: (void)(set_word_bits_048(game, object + 0x28u, 1u)); break;
    case 29u: (void)(set_word_bits_048(game, object + 0x28u, 0x10u)); break;
    case 30u: (void)(set_word_bits_048(game, object + 0x28u, 0x20u)); break;
    case 31u: (void)(set_word_bits_048(game, object + 0x28u, 4u)); break;
    case 32u: (void)(set_word_bits_048(game, object + 0x28u, 8u)); break;
    case 23u: (void)(set_word_bits_048(game, object + 0x24u, 0x40u)); break;
    case 24u: (void)(set_word_bits_048(game, object + 0x24u, 0x10u)); break;
    case 25u: (void)(set_word_bits_048(game, object + 0x24u, 0x20u)); break;
    case 26u: (void)(set_word_bits_048(game, object + 0x24u, 0x80u)); break;
    case 27u: (void)(set_word_bits_048(game, object + 0x24u, 0x100u)); break;
    case 33u: (void)(set_word_bits_048(game, object + 0x24u, 2u)); break;
    case 34u: (void)(set_word_bits_048(game, object + 0x24u, 1u)); break;
    case 36u: (void)(set_word_bits_048(game, object + 0x20u, 0x80u)); break;
    case 37u:
    case 38u:
    case 39u:
    case 40u:
    case 41u:
    case 42u:
    case 43u:
    case 44u: (void)(set_word_bits_048(game, object + 0x38u, 1u << (selector - 37u))); break;
    default: break;
    }
}

// Builds a resource from a2 into +0x2C of the object (a0), asks a1's virtual +0x14 (with a2) for another and stores it in the
// state block at +0x260, which also keeps a2 at +0x98.
GT_FUNCTION(0x0892BA30u, func_0892BA30, Void, (Game &game, u32 object, u32 factory, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 source = func_0892B714(game, value);
    put(game, object + 0x2Cu, func_08B21938(game, source));
    const u32 state = word(game, object + 0x260u);
    put(game, state, call_virtual(game, factory, 0x14u, {factory, value}).v0);
    const u32 current = word(game, object + 0x260u);
    put(game, current + 0x98u, value);
}

// Constructor of the object (a0): base construction, vtable, a new 0x9C-byte state block at +0x260 with its members, and at
// +0x264 the address of a shared static that is set up on first use.
GT_FUNCTION(0x0892BE4Cu, func_0892BE4C, Void, (Game &game, u32 object)) {
    const u32 guard = 0x08D76A18u;
    const u32 shared = 0x08D76A20u;
    Frame frame(game, 0x20u);
    func_08B225FC(game, object);
    put(game, object, 0x08CC6740u);
    const u32 state = static_cast<u32>(func_08B62344(game, 0x9Cu));
    func_0892991C(game, state + 4u);
    func_0892B758(game, state + 0x78u);
    put(game, state + 0x90u, 0u);
    put(game, state + 0x94u, 0u);
    put(game, object + 0x260u, state);
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, shared, 0x08CC6768u);
        func_08B64494(game, guard);
    }
    const u32 block = word(game, object + 0x260u);
    put(game, object + 0x264u, shared);
    put(game, block, 0u);
    func_08929980(game, word(game, object + 0x260u) + 4u);
    func_08B20BA0(game, word(game, object + 0x260u) + 0x40u);
    func_08B20BA0(game, word(game, object + 0x260u) + 0x5Cu);
    put(game, word(game, object + 0x260u) + 0x98u, 0xFFFFFFFFu);
}

// Looks up the name in (a0, a1): when 0x0893656C finds nothing and 0x08938CB4 can build the record from the global at
// 0x08CF297C, copies it rearranged into a2 and answers 1; otherwise 0.
GT_FUNCTION(0x08930338u, func_08930338, Word, (Game &game, u32 name_low, u32 name_high, u32 out)) {
    Frame frame(game, 0x70u);
    u32 list = func_089363FC(game);
    const u32 found = func_0893656C(game, list, 0u, name_low, name_high);
    list = func_089363FC(game);
    const u32 key = func_08936578(game, list, 0u, name_low, name_high);
    if (found != 0u || func_08938CB4(game, word(game, 0x08CF297Cu), key, frame.at(0u)) == 0u) {
        return 0u;
    }
    put(game, out + 0x40u, word(game, frame.at(0x38u)));
    put(game, out, word(game, frame.at(0u)));
    put(game, out + 4u, word(game, frame.at(4u)));
    put(game, out + 0x44u, word(game, frame.at(0x3Cu)));
    for (u32 offset = 8u; offset < 0x30u; offset += 4u) put(game, out + offset, word(game, frame.at(offset)));
    put8(game, out + 0x30u, u8_at(game, frame.at(0x40u)));
    put(game, out + 0x38u, word(game, frame.at(0x30u)));
    put(game, out + 0x3Cu, word(game, frame.at(0x34u)));
    return 1u;
}

// Finds the 64-bit id of the object (a0) with 0x089364AC (mode 0, then mode 0x26, which is then translated through
// 0x08936584) and answers what 0x089365F8 says about it; 0 when there is no id.
GT_FUNCTION(0x08930918u, func_08930918, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x60u);
    u32 list = func_089363FC(game);
    u64 id = func_089364AC(game, list, object, 0u);
    u32 low = static_cast<u32>(id);
    u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        list = func_089363FC(game);
        id = func_089364AC(game, list, object, 0x26u);
        low = static_cast<u32>(id);
        high = static_cast<u32>(id >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            return 0u;
        }
        list = func_089363FC(game);
        if (func_089368DC(game, list, 0u, low, high) == 0u) {
            return 0u;
        }
        list = func_089363FC(game);
        func_08936584(game, list, 0u, low, high, frame.at(0u));
        low = word(game, frame.at(0u));
        high = word(game, frame.at(4u));
    }
    list = func_089363FC(game);
    func_08936584(game, list, 0u, low, high, frame.at(0x18u));
    list = func_089363FC(game);
    return func_089365F8(game, list, 0u, low, high);
}

// Copies the string of entry a1 of the object's (a0) table into the buffer a2 of a3 bytes, terminates it and answers its
// length; -1 when a1 is not below the entry count.
GT_FUNCTION(0x089310A0u, func_089310A0, Word, (Game &game, u32 object, u32 index, u32 buffer, u32 size)) {
    {
        Frame frame(game, 0x20u);
        const s32 count = signed_of(func_08931044(game, object));
        if (count < 0 || signed_of(index) >= count) {
            return 0xFFFFFFFFu;
        }
        const u32 list = func_089363FC(game);
        const u32 record = func_089366EC(game, list, object);
        const u32 table = word(game, record + 4u);
        const u32 strings = table + 0x10u + word(game, table + 4u) * 8u;
        const u32 offset = word(game, table + index * 8u + 0x10u);
        func_08B7C830(game, buffer, strings + offset + 2u, size);
        put8(game, buffer + size - 1u, 0u);
    }
    return gt_libc_strlen(game, buffer);
}

// Gets the 64-bit id of a1 (0x089364AC, mode 0x23) and answers what 0x08931D70(a0, -1, id) says; 0 when there is no id.
GT_FUNCTION(0x08931E54u, func_08931E54, Word, (Game &game, u32 object, u32 name)) {
    Frame frame(game, 0x10u);
    const u32 list = func_089363FC(game);
    const u64 id = func_089364AC(game, list, name, 0x23u);
    const u32 low = static_cast<u32>(id);
    const u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        return 0u;
    }
    return func_08931D70(game, object, 0xFFFFFFFFu, low, high);
}

// Unpacks the record of the id at +0xD8 of the object (a0) and stores what 0x089324EC makes of four of its byte pairs at
// +0x14F..+0x152. Answers 1, or 0 when 0x089368DC does not know the id.
GT_FUNCTION(0x08933FB8u, func_08933FB8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 low = word(game, object + 0xD8u);
    const u32 high = word(game, object + 0xDCu);
    u32 list = func_089363FC(game);
    if (func_089368DC(game, list, 0u, low, high) == 0u) {
        return 0u;
    }
    list = func_089363FC(game);
    func_08936584(game, list, 0u, low, high, frame.at(0u));
    const u32 first_bytes[4] = {7u, 0xDu, 0x12u, 0x18u};
    const u32 second_bytes[4] = {4u, 0xAu, 0xFu, 0x15u};
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 first = u8_at(game, frame.at(first_bytes[i]));
        const u32 second = u8_at(game, frame.at(second_bytes[i]));
        put8(game, object + 0x14Fu + i, func_089324EC(game, object, 1u, first, second));
    }
    return 1u;
}

} // namespace gt::game
