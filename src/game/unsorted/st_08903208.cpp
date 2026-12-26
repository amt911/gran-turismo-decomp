// Structured rewrites of functions from 08903208 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With the object's words +0x8C and +0x90 set: query the inner object at +0x20 with (value, source) and, on a hit, run 0x08901DB8 into destination.
// Otherwise copy the two 12-byte vectors value and source to the stack and hand them to 0x08908A14(destination, object, vectors).
GT_FUNCTION(0x08903208u, func_08903208, Word, (Game &game, u32 object, u32 destination, u32 value, u32 source)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    if (word(game, object + 0x8Cu) != 0u) {
        const u32 field_90 = word(game, object + 0x90u);
        if (field_90 != 0u) {
            const u32 inner = object + 0x20u;
            const u32 near_point = frame.at(0u);
            const u32 far_point = frame.at(0xCu);
            if ((result = func_088FB728(game, inner, near_point, far_point, value, source)) != 0u) {
                const u32 top_level = word(game, object + 0x94u) - 1u;
                return func_08901DB8(game, object, destination, inner, near_point, far_point, 0u, top_level, 0u);
            }
            return result;
        }
    }
    gt_libc_memmove(game, frame.at(0x18u), value, 0xCu);
    gt_libc_memmove(game, frame.at(0x24u), source, 0xCu);
    return func_08908A14(game, destination, object, frame.at(0x18u));
}

// Prepares a query over the inner object at self+0x20 (0x088FB8F8) and, when it succeeds, walks the tree with 0x089041C8.
// Arguments: self, the walk's argument, and two values for the preparation. Returns the walk's result, else 0.
GT_FUNCTION(0x08904970u, func_08904970, Word, (Game &game, u32 self, u32 query, u32 third, u32 fourth)) {
    Frame frame(game, 0x40u);
    const u32 inner = self + 0x20u;
    const u32 near_point = frame.at(0u);
    const u32 far_point = frame.at(0xCu);
    u32 result = 0u;
    if (func_088FB8F8(game, inner, near_point, far_point, third, fourth) != 0u) {
        const u32 top_level = u16_at(game, self + 0x4Cu) - 1u;
        result = func_089041C8(game, self, query, inner, near_point, far_point, 0u, top_level, 0u);
    }
    return result;
}

// Releases the members of the object (+4..+0x18 with 0x08BD2D48, +0x50 and +0x54 with 0x08BD2C50), then hands +0x84, if set, to 0x08AF75A0.
GT_FUNCTION(0x08905A18u, func_08905A18, Void, (Game &game, u32 object)) {
    u32 component = 0u;
    {
        Frame frame(game, 0x10u);
        for (u32 offset = 4u; offset <= 0x18u; offset += 4u) func_08BD2D48(game, word(game, object + offset));
        func_08BD2C50(game, word(game, object + 0x50u));
        func_08BD2C50(game, word(game, object + 0x54u));
        component = word(game, object + 0x84u);
    }
    if (component != 0u) func_08AF75A0(game, component);
}

// With a component (word +0x84 of the block at +0x48) the work goes to 0x08AF7CB8. Otherwise 0x08AF7C8C runs for up to four slots
// of the block at +0xA8 (count = word +0xC / word +0x10).
GT_FUNCTION(0x08905AE4u, func_08905AE4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    const u32 holder = word(game, object + 0x48u);
    const u32 component = word(game, holder + 0x84u);
    if (component != 0u) {
        func_08AF7CB8(game, component);
        return;
    }
    const u32 block = word(game, object + 0xA8u);
    u32 total = 0u;
    u32 per_slot = 0u;
    if (block != 0u) {
        per_slot = word(game, block + 0x10u);
        total = word(game, block + 0xCu);
    }
    const s32 available = quotient(signed_of(total), signed_of(per_slot));
    const u32 limit_slot = frame.at(4u);
    put(game, limit_slot, 4u);
    const u32 smaller = available < 4 ? frame.at(0u) : limit_slot;
    put(game, frame.at(0u), static_cast<u32>(available));
    const s32 slots = s32_at(game, smaller);
    if (slots <= 0) {
        return;
    }
    const u32 step = per_slot * per_slot;
    u32 offset = 0u;
    u32 index = 0u;
    do {
        const u32 slot = block + static_cast<u32>(signed_of(offset) / 2);
        const u32 entry = block != 0u ? slot + 0x80u : 0u;
        func_08AF7C8C(game, index, entry, per_slot, per_slot, 8u);
        ++index;
        offset += step;
    } while (index != static_cast<u32>(slots));
}

// Relocates an object that was moved: word +0 holds its old address; every member is told the distance moved.
GT_FUNCTION(0x08905BE0u, func_08905BE0, Void, (Game &game, u32 self)) {
    u32 distance = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 old_address = word(game, self);
        put(game, self, self);
        distance = self - old_address;
        func_08BD2BD8(game, self + 4u, distance);
        func_08BD2BD8(game, self + 8u, distance);
        func_08BD2BD8(game, self + 0xCu, distance);
        func_08BD2BD8(game, self + 0x10u, distance);
        func_08BD2BD8(game, self + 0x14u, distance);
        func_08BD2C68(game, self + 0x18u, distance);
        func_08BD2BF0(game, self + 0x4Cu, distance);
        func_08BD2C94(game, self + 0x64u, distance);
        func_08BD2C94(game, self + 0x68u, distance);
        func_08BD2CB8(game, self + 0x58u, distance);
        func_08BD2C08(game, self + 0x40u, distance);
        for (u32 offset = 0x28u; offset <= 0x3Cu; offset += 4u) func_08BD2CDC(game, self + offset, distance);
        func_08BD2D00(game, self + 0x74u, distance);
        func_08BD2BD8(game, self + 0x78u, distance);
        func_08BD2C20(game, self + 0x7Cu, distance);
        func_08BD2D24(game, self + 0x80u, distance);
    }
    func_08BD2C38(game, self + 0x84u, distance);
}

// Runs 0x08905E90(child, flag, value) on each of the five children at +4..+0x14.
GT_FUNCTION(0x08905EB4u, func_08905EB4, Void, (Game &game, u32 self, u32 flag, float value)) {
    {
        Frame frame(game, 0x20u);
        for (u32 offset = 4u; offset <= 0x10u; offset += 4u) func_08905E90(game, word(game, self + offset), flag, value);
    }
    // The original jumps here with its frame closed.
    func_08905E90(game, word(game, self + 0x14u), flag, value);
}

// Applies 100.0 and then minus `value` to the object's children, each step bracketed by 0x08905FD8 / 0x08905F54.
GT_FUNCTION(0x08906038u, func_08906038, Void, (Game &game, u32 self, float value)) {
    {
        Frame frame(game, 0x20u);
        func_08905FD8(game, self, 1u);
        func_08905EB4(game, self, 1u, 100.0f);
        func_08905F54(game, self, 1u);
        func_08905EB4(game, self, 1u, -value);
    }
    func_08905F54(game, self, 1u);
}

// For a non-null object, tail-calls 0x08AF8214 with the first word of the record at +0x68, the record and 0.
GT_FUNCTION(0x089061D8u, func_089061D8, Void, (Game &game, u32 object)) {
    if (object == 0u) return;
    const u32 record = word(game, object + 0x68u);
    func_08AF8214(game, word(game, record), record, 0u);
}

// Index, relative to the start 0x08907D64 gives, of the last 48-byte entry (table at +0x30, float key at +0x10) whose key is not
// above f12, by binary search over the count from 0x08907D5C; -1 if f12 is below the first entry or the count is not positive.
GT_FUNCTION(0x08907D6Cu, func_08907D6C, Word, (Game &game, u32 self, u32 context, float key)) {
    Frame frame(game, 0x30u);
    const u32 start = func_08907D64(game);
    const u32 table = word(game, self + 0x30u);
    if (key < float_at(game, table + start * 48u + 0x10u)) {
        return 0xFFFFFFFFu;
    }
    const s32 count = signed_of(func_08907D5C(game, self));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    s32 first = 0;
    s32 end = count;
    do {
        const s32 middle = signed_of(static_cast<u32>(first) + static_cast<u32>(end)) >> 1;
        if (key < float_at(game, table + (start + static_cast<u32>(middle)) * 48u + 0x10u)) end = middle;
        else first = middle + 1;
    } while (first < end);
    return static_cast<u32>(first - 1);
}

// Relocates a resource tagged "REP4" (word +4 holds its old address): moves its pointers and each 0x7C-byte entry (+0x20 count,
// +0x24 array), then leaves in +0x18 the largest entry float at +8 (at least 0).
GT_FUNCTION(0x0890815Cu, func_0890815C, Void, (Game &game, u32 object)) {
    constexpr u32 kTag = 0x34504552u;
    Frame frame(game, 0x20u);
    if (word(game, object) != kTag) {
        return;
    }
    const u32 delta = object - word(game, object + 4u);
    const u32 moved_entries = word(game, object + 0x24u) + delta;
    u32 count = word(game, object + 0x20u);
    put(game, object + 4u, object);
    put(game, object + 0x24u, moved_entries);
    if (count != 0u) {
        u32 offset = 0u;
        u32 index = 0u;
        do {
            const u32 entries = word(game, object + 0x24u);
            func_08908098(game, entries + offset, delta);
            count = word(game, object + 0x20u);
            ++index;
            offset += 0x7Cu;
        } while (index < count);
    }
    const u32 field_30 = word(game, object + 0x30u) + delta;
    const u32 field_38 = word(game, object + 0x38u) + delta;
    const u32 field_40 = word(game, object + 0x40u) + delta;
    put(game, object + 0x30u, field_30);
    put(game, object + 0x38u, field_38);
    put(game, object + 0x40u, field_40);
    put(game, object + 0x18u, 0u);
    if (count == 0u) {
        return;
    }
    const u32 entries = word(game, object + 0x24u);
    u32 entry = entries;
    for (u32 index = 0u; index < count; ++index, entry += 0x7Cu) {
        const float sample = float_at(game, entry + 8u);
        if (float_at(game, object + 0x18u) < sample) put_float(game, object + 0x18u, sample);
    }
}

// Sets the word at +8 to the object's own address and tail-calls 0x08BD5C88(distance moved, object+0x14, word +0x10).
GT_FUNCTION(0x08908F54u, func_08908F54, Void, (Game &game, u32 object)) {
    const u32 old_address = word(game, object + 8u);
    const u32 field_10 = word(game, object + 0x10u);
    put(game, object + 8u, object);
    func_08BD5C88(game, object - old_address, object + 0x14u, field_10);
}

} // namespace gt::game
