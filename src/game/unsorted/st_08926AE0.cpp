// Structured rewrites of functions from 08926AE0 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Updates the object (a1-a3 go on to its virtual +0x48): copies the vector at +0x50 to +0xB0 and counts the update at +0x1F4.
// The vector at +0x70 is then cleared (flag +0xC0 set) or rebuilt from +0x50 through 0x08B4A8D4 and 0x08B4A6D4.
void func_08926AE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 source = object + 0x50u;
    const u32 previous = object + 0xB0u;
    const u32 result = object + 0x70u;
    call(rt, ctx, 0x08926008u, {object + 0x10u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, previous + offset, word(rt, source + offset));
    put(rt, object + 0x1F4u, word(rt, object + 0x1F4u) + 1u);
    call_virtual(rt, ctx, object, 0x48u, {object, second, third, fourth});
    const u32 cleared = u8_at(rt, object + 0xC0u);
    if (cleared != 0u) {
        put(rt, result, 0u);
        put(rt, result + 0xCu, 0u);
        put(rt, result + 4u, 0u);
        put(rt, result + 8u, 0u);
        give(ctx, cleared);
        return;
    }
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame.at(offset), word(rt, source + offset));
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0u), frame.at(0u), previous});
    const float scale = float_at(rt, 0x08CDDD68u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, frame.at(0x10u + offset), word(rt, frame.at(offset)));
    give(ctx, 0x08CE0000u);  // the address half of the scale, which the callee may leave in place
    call(rt, ctx, 0x08B4A6D4u, {frame.at(0x10u)}, {scale});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, result + offset, word(rt, frame.at(0x10u + offset)));
}

// When the list's current 8-byte entry is empty, steps the index (a3: backwards, a2 == 1: back to 0) until 0x08927BC8 accepts an entry.
// a0 = owner, a1 = list (entries, count, index). Answers 1 if the index stayed, else tells 0x089274C8 and answers 0.
void func_08927BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const bool rewind = (argument(ctx, 2) & 0xFFu) == 1u;
    const bool backwards = (argument(ctx, 3) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x20u);
    const u32 start = word(rt, list + 8u);
    u32 index = start;
    if (word(rt, word(rt, list) + start * 8u) == 0u) {
        s32 count = s32_at(rt, list + 4u);
        for (s32 step = 0; step < count; ++step) {
            const u32 entry = word(rt, list) + index * 8u;
            const u32 accepted = call(rt, ctx, 0x08927BC8u, {owner, word(rt, entry + 4u)});
            index = word(rt, list + 8u);
            if (accepted != 0u) break;
            index = backwards ? index - 1u : index + 1u;
            put(rt, list + 8u, index);
            if (rewind) {
                put(rt, list + 8u, 0u);
                index = 0u;
            }
            count = s32_at(rt, list + 4u);
            if (signed_of(index) >= count) {
                index = 0u;
                put(rt, list + 8u, index);
            } else if (signed_of(index) < 0) {
                index = static_cast<u32>(count) - 1u;
                put(rt, list + 8u, index);
            }
        }
    }
    if (start == index) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x089274C8u, {owner, list});
    give(ctx, 0u);
}

// Acts on the object (a0) while its state word +0x1FB8 is 3 and nothing holds it back: either activates the holder +0x1F70
// or, when 0x08927120 and 0x0892778C agree, goes on to 0x089281E4(object, 3).
void func_089282E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, 3u);
        if (word(rt, object + 0x1FB8u) != 3u) return;
        if (call(rt, ctx, 0x089273B4u, {object}) != 0u) return;
        const u32 pending = word(rt, object + 0x2050u);
        give(ctx, pending);
        if (pending != 0u) return;
        const u32 blocked = u8_at(rt, object + 0x2054u);
        give(ctx, blocked);
        if (blocked == 1u) return;
        const u32 record = call(rt, ctx, 0x0892778Cu, {object, 3u});
        if (u8_at(rt, record + 0xCCu) == 0u) {
            const u32 holder = word(rt, object + 0x1F70u);
            put(rt, object + 0x1FA4u, holder);
            call_virtual(rt, ctx, holder, 0x18u, {holder, 0u});
            put8(rt, object + 0x1FC5u, 1u);
            return;
        }
        const u32 first = call(rt, ctx, 0x08927120u, {object, 0u});
        const u32 second = call(rt, ctx, 0x0892778Cu, {object, 0u});
        if (first != second) return;
    }
    tail_call(ctx, 0x089281E4u, {object, 3u});
}

// A float of the object (a0): for kind 3 (0x089277BC) the larger of 1.0 and sqrt(0x08B4A720 of the offset between two points) - 2.0,
// otherwise the float at +0xA8 of its record (0x089277B4).
void func_08928794(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 offset_vector = frame.at(8u);
    if (call(rt, ctx, 0x089277BCu, {object}) != 3u) {
        const u32 record = call(rt, ctx, 0x089277B4u, {object});
        give_float(ctx, float_at(rt, record + 0xA8u));
        return;
    }
    for (u32 offset = 0x14u; offset <= 0x20u; offset += 4u) put(rt, frame.at(offset), 0u);
    const u32 record = call(rt, ctx, 0x089277B4u, {object});
    call(rt, ctx, 0x08926AB8u, {record, frame.at(0x14u)});
    call(rt, ctx, 0x08928194u, {offset_vector, object});
    const float x = float_at(rt, frame.at(8u)) - float_at(rt, frame.at(0x14u));
    const float y = float_at(rt, frame.at(0xCu)) - float_at(rt, frame.at(0x18u));
    const float z = float_at(rt, frame.at(0x10u)) - float_at(rt, frame.at(0x1Cu));
    put_float(rt, frame.at(8u), x);
    put_float(rt, frame.at(0xCu), y);
    put_float(rt, frame.at(0x10u), z);
    put_float(rt, frame.at(4u), 1.0f);
    const float square = call_float(rt, ctx, 0x08B4A720u, {offset_vector});
    const float reach = std::sqrt(square) - 2.0f;
    const float floor = float_at(rt, frame.at(4u));
    give_float(ctx, floor < reach ? reach : floor);
}

// Setter switch of the object (a0): when a2 is non-zero, selector a1 (0..44, jump table at 0x08C8A8E0) picks which counter to
// change or which flag bits to set or clear.
void func_0892AB78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    if (argument(ctx, 2) == 0u) return;
    if (selector >= 45u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 0x08C8A8E0u + selector * 4u);  // the table entry: what the selectors without a setter answer
    switch (selector) {
    case 1u:
    case 2u: {
        const u32 delta = selector == 1u ? 2u : 0xFFFFFFFEu;
        const u32 flags = u8_at(rt, object);
        const u32 count = delta + u16_at(rt, object + 4u);
        put8(rt, object + 1u, 0u);
        put16(rt, object + 4u, count);
        put8(rt, object, flags & ~1u);
        give(ctx, count);
        break;
    }
    case 3u: {
        const u32 flags = u8_at(rt, object);
        put16(rt, object + 8u, 1u);
        put8(rt, object, flags & 0x9Du);
        give(ctx, flags & 0x9Du);
        break;
    }
    case 5u: {
        const u32 flags = u8_at(rt, object);
        put16(rt, object + 0xAu, 1u);
        put8(rt, object, flags & ~4u);
        give(ctx, flags & ~4u);
        break;
    }
    case 6u: {
        const u32 flags = u8_at(rt, object);
        put16(rt, object + 0xEu, 1u);
        put8(rt, object, flags & ~0x10u);
        give(ctx, flags & ~0x10u);
        break;
    }
    case 7u: {
        const u32 flags = u8_at(rt, object);
        const u32 value = u16_at(rt, object + 0xCu) | 1u;
        put16(rt, object + 0xCu, value);
        put8(rt, object, flags & ~8u);
        give(ctx, value);
        break;
    }
    case 8u:
    case 9u: {
        const u32 delta = selector == 8u ? 1u : 0xFFFFFFFFu;
        const u32 count = delta + u8_at(rt, object + 2u);
        put8(rt, object + 2u, count);
        give(ctx, count);
        break;
    }
    case 4u: give(ctx, set_byte_bits_048(rt, object + 7u, 1u)); break;
    case 11u: give(ctx, set_byte_bits_048(rt, object + 7u, 2u)); break;
    case 12u: give(ctx, set_byte_bits_048(rt, object + 7u, 4u)); break;
    case 13u: give(ctx, set_byte_bits_048(rt, object + 7u, 8u)); break;
    case 14u: give(ctx, set_word_bits_048(rt, object + 0x28u, 2u)); break;
    case 28u: give(ctx, set_word_bits_048(rt, object + 0x28u, 1u)); break;
    case 29u: give(ctx, set_word_bits_048(rt, object + 0x28u, 0x10u)); break;
    case 30u: give(ctx, set_word_bits_048(rt, object + 0x28u, 0x20u)); break;
    case 31u: give(ctx, set_word_bits_048(rt, object + 0x28u, 4u)); break;
    case 32u: give(ctx, set_word_bits_048(rt, object + 0x28u, 8u)); break;
    case 23u: give(ctx, set_word_bits_048(rt, object + 0x24u, 0x40u)); break;
    case 24u: give(ctx, set_word_bits_048(rt, object + 0x24u, 0x10u)); break;
    case 25u: give(ctx, set_word_bits_048(rt, object + 0x24u, 0x20u)); break;
    case 26u: give(ctx, set_word_bits_048(rt, object + 0x24u, 0x80u)); break;
    case 27u: give(ctx, set_word_bits_048(rt, object + 0x24u, 0x100u)); break;
    case 33u: give(ctx, set_word_bits_048(rt, object + 0x24u, 2u)); break;
    case 34u: give(ctx, set_word_bits_048(rt, object + 0x24u, 1u)); break;
    case 36u: give(ctx, set_word_bits_048(rt, object + 0x20u, 0x80u)); break;
    case 37u:
    case 38u:
    case 39u:
    case 40u:
    case 41u:
    case 42u:
    case 43u:
    case 44u: give(ctx, set_word_bits_048(rt, object + 0x38u, 1u << (selector - 37u))); break;
    default: break;
    }
}

// Builds a resource from a2 into +0x2C of the object (a0), asks a1's virtual +0x14 (with a2) for another and stores it in the
// state block at +0x260, which also keeps a2 at +0x98.
void func_0892BA30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 factory = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = call(rt, ctx, 0x0892B714u, {value});
    put(rt, object + 0x2Cu, call(rt, ctx, 0x08B21938u, {source}));
    const u32 state = word(rt, object + 0x260u);
    put(rt, state, call_virtual(rt, ctx, factory, 0x14u, {factory, value}));
    const u32 current = word(rt, object + 0x260u);
    put(rt, current + 0x98u, value);
    give(ctx, current);
}

// Constructor of the object (a0): base construction, vtable, a new 0x9C-byte state block at +0x260 with its members, and at
// +0x264 the address of a shared static that is set up on first use.
void func_0892BE4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 guard = 0x08D76A18u;
    const u32 shared = 0x08D76A20u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B225FCu, {object});
    put(rt, object, 0x08CC6740u);
    const u32 state = call(rt, ctx, 0x08B62344u, {0x9Cu});
    call(rt, ctx, 0x0892991Cu, {state + 4u});
    call(rt, ctx, 0x0892B758u, {state + 0x78u});
    put(rt, state + 0x90u, 0u);
    put(rt, state + 0x94u, 0u);
    put(rt, object + 0x260u, state);
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared, 0x08CC6768u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    const u32 block = word(rt, object + 0x260u);
    put(rt, object + 0x264u, shared);
    put(rt, block, 0u);
    call(rt, ctx, 0x08929980u, {word(rt, object + 0x260u) + 4u});
    call(rt, ctx, 0x08B20BA0u, {word(rt, object + 0x260u) + 0x40u});
    call(rt, ctx, 0x08B20BA0u, {word(rt, object + 0x260u) + 0x5Cu});
    put(rt, word(rt, object + 0x260u) + 0x98u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Looks up the name in (a0, a1): when 0x0893656C finds nothing and 0x08938CB4 can build the record from the global at
// 0x08CF297C, copies it rearranged into a2 and answers 1; otherwise 0.
void func_08930338(Runtime &rt, AllegrexContext &ctx) {
    const u32 name_low = argument(ctx, 0);
    const u32 name_high = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    u32 list = call(rt, ctx, 0x089363FCu);
    const u32 found = call(rt, ctx, 0x0893656Cu, {list, 0u, name_low, name_high});
    list = call(rt, ctx, 0x089363FCu);
    const u32 key = call(rt, ctx, 0x08936578u, {list, 0u, name_low, name_high});
    if (found != 0u || call(rt, ctx, 0x08938CB4u, {word(rt, 0x08CF297Cu), key, frame.at(0u)}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, out + 0x40u, word(rt, frame.at(0x38u)));
    put(rt, out, word(rt, frame.at(0u)));
    put(rt, out + 4u, word(rt, frame.at(4u)));
    put(rt, out + 0x44u, word(rt, frame.at(0x3Cu)));
    for (u32 offset = 8u; offset < 0x30u; offset += 4u) put(rt, out + offset, word(rt, frame.at(offset)));
    put8(rt, out + 0x30u, u8_at(rt, frame.at(0x40u)));
    put(rt, out + 0x38u, word(rt, frame.at(0x30u)));
    put(rt, out + 0x3Cu, word(rt, frame.at(0x34u)));
    give(ctx, 1u);
}

// Finds the 64-bit id of the object (a0) with 0x089364AC (mode 0, then mode 0x26, which is then translated through
// 0x08936584) and answers what 0x089365F8 says about it; 0 when there is no id.
void func_08930918(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    u32 list = call(rt, ctx, 0x089363FCu);
    u64 id = call_wide(rt, ctx, 0x089364ACu, {list, object, 0u});
    u32 low = static_cast<u32>(id);
    u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        list = call(rt, ctx, 0x089363FCu);
        id = call_wide(rt, ctx, 0x089364ACu, {list, object, 0x26u});
        low = static_cast<u32>(id);
        high = static_cast<u32>(id >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
        list = call(rt, ctx, 0x089363FCu);
        if (call(rt, ctx, 0x089368DCu, {list, 0u, low, high}) == 0u) {
            give(ctx, 0u);
            return;
        }
        list = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u, {list, 0u, low, high, frame.at(0u)});
        low = word(rt, frame.at(0u));
        high = word(rt, frame.at(4u));
    }
    list = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {list, 0u, low, high, frame.at(0x18u)});
    list = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x089365F8u, {list, 0u, low, high});
}

// Copies the string of entry a1 of the object's (a0) table into the buffer a2 of a3 bytes, terminates it and answers its
// length; -1 when a1 is not below the entry count.
void func_089310A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 buffer = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        const s32 count = signed_of(call(rt, ctx, 0x08931044u, {object, index}));
        if (count < 0 || signed_of(index) >= count) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const u32 list = call(rt, ctx, 0x089363FCu);
        const u32 record = call(rt, ctx, 0x089366ECu, {list, object});
        const u32 table = word(rt, record + 4u);
        const u32 strings = table + 0x10u + word(rt, table + 4u) * 8u;
        const u32 offset = word(rt, table + index * 8u + 0x10u);
        call(rt, ctx, 0x08B7C830u, {buffer, strings + offset + 2u, size});
        put8(rt, buffer + size - 1u, 0u);
    }
    tail_call(ctx, guest::strlen, {buffer});
}

// Gets the 64-bit id of a1 (0x089364AC, mode 0x23) and answers what 0x08931D70(a0, -1, id) says; 0 when there is no id.
void func_08931E54(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 list = call(rt, ctx, 0x089363FCu);
    const u64 id = call_wide(rt, ctx, 0x089364ACu, {list, name, 0x23u});
    const u32 low = static_cast<u32>(id);
    const u32 high = static_cast<u32>(id >> 32);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08931D70u, {object, 0xFFFFFFFFu, low, high});
}

// Unpacks the record of the id at +0xD8 of the object (a0) and stores what 0x089324EC makes of four of its byte pairs at
// +0x14F..+0x152. Answers 1, or 0 when 0x089368DC does not know the id.
void func_08933FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 low = word(rt, object + 0xD8u);
    const u32 high = word(rt, object + 0xDCu);
    u32 list = call(rt, ctx, 0x089363FCu, {object});
    if (call(rt, ctx, 0x089368DCu, {list, 0u, low, high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    list = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {list, 0u, low, high, frame.at(0u)});
    const u32 first_bytes[4] = {7u, 0xDu, 0x12u, 0x18u};
    const u32 second_bytes[4] = {4u, 0xAu, 0xFu, 0x15u};
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 first = u8_at(rt, frame.at(first_bytes[i]));
        const u32 second = u8_at(rt, frame.at(second_bytes[i]));
        put8(rt, object + 0x14Fu + i, call(rt, ctx, 0x089324ECu, {object, 1u, first, second}));
    }
    give(ctx, 1u);
}

} // namespace st_08926AE0
} // namespace gt::game

GT_DECOMP(0x08926AE0u, gt::game::st_08926AE0::func_08926AE0, gt::ReturnKind::Word);
GT_DECOMP(0x08927BE4u, gt::game::st_08926AE0::func_08927BE4, gt::ReturnKind::Word);
GT_DECOMP(0x089282E0u, gt::game::st_08926AE0::func_089282E0, gt::ReturnKind::Word);
GT_DECOMP(0x08928794u, gt::game::st_08926AE0::func_08928794, gt::ReturnKind::Float);
GT_DECOMP(0x0892AB78u, gt::game::st_08926AE0::func_0892AB78, gt::ReturnKind::Word);
GT_DECOMP(0x0892BA30u, gt::game::st_08926AE0::func_0892BA30, gt::ReturnKind::Word);
GT_DECOMP(0x0892BE4Cu, gt::game::st_08926AE0::func_0892BE4C, gt::ReturnKind::Word);
GT_DECOMP(0x08930338u, gt::game::st_08926AE0::func_08930338, gt::ReturnKind::Word);
GT_DECOMP(0x08930918u, gt::game::st_08926AE0::func_08930918, gt::ReturnKind::Word);
GT_DECOMP(0x089310A0u, gt::game::st_08926AE0::func_089310A0, gt::ReturnKind::Word);
GT_DECOMP(0x08931E54u, gt::game::st_08926AE0::func_08931E54, gt::ReturnKind::Word);
GT_DECOMP(0x08933FB8u, gt::game::st_08926AE0::func_08933FB8, gt::ReturnKind::Word);
