// Structured rewrites of functions from 08937918 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08937918 {

using namespace gt::game::structured;

// Opens the file named from this+0xC plus a suffix and, for the record picked in this+0x1F4, reads it into a new buffer and
// stores the record's +8 word in *slot (t0). Arguments: this, a1 (passed through), a2, a3, slot. Gives 0x08937AF4's buffer or 0.
void func_08937918(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 slot = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 records = self + 0x1F4u;
    const GuestResult busy = call_full(rt, ctx, 0x0893656Cu, {self});
    const u32 prepared = call(rt, ctx, 0x08936578u, {self, busy.a1, second, third});
    if (busy.v0 != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 choice = call(rt, ctx, 0x08939920u, {records, prepared});
    if (choice == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08938EF0u, {records, choice});
    const u32 file = frame.at(0x108u);
    const u32 path = frame.at(8u);
    call(rt, ctx, 0x08B0CC04u, {file});
    call(rt, ctx, 0x08B7BB6Cu, {path, self + 0xCu});
    call(rt, ctx, 0x08B7B9ACu, {path, 0x08CA2220u});
    u32 buffer = 0u;
    if (signed_of(call(rt, ctx, 0x08B0C99Cu, {file, path, 0u, 0u})) >= 0) {
        call(rt, ctx, 0x08B0C5C0u, {file, 0u, word(rt, record + 4u), 0u});
        buffer = call(rt, ctx, 0x08937AF4u, {word(rt, record + 8u)});
        const u32 request = frame.at(0u);  // {buffer, size}
        put(rt, request + 4u, word(rt, record + 8u));
        put(rt, request, buffer);
        call(rt, ctx, 0x08B0C650u, {file, request});
        call(rt, ctx, 0x08B0C778u, {file});
        put(rt, slot, word(rt, record + 8u));
    }
    call(rt, ctx, 0x08B0C808u, {file});
    give(ctx, buffer);
}

// Address of string `index` in the table at this+4 (count at +4, offsets from +0x10, each string after a 2-byte header), or 0 when
// the index is out of range.
void func_08937D90(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 4u);
    const u32 index = argument(ctx, 1);
    const u32 count = word(rt, table + 4u);
    const u32 strings = table + 0x10u + count * 4u;
    u32 result = 0u;
    if (index < count) result = strings + word(rt, table + index * 4u + 0x10u) + 2u;
    give(ctx, result);
}

// Looks `key` up in the table at this+4 (count at +4, 8-byte entries {offset, key} from +0x10) and gives the address of its string
// (after the entries, past a 2-byte header), or 0 when the key is not there.
void func_08938018(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0) + 4u);
    const u32 key = argument(ctx, 1);
    const s32 count = s32_at(rt, table + 4u);
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = table + static_cast<u32>(index) * 8u;
        if (word(rt, entry + 0x14u) == key) {
            const u32 offset = word(rt, entry + 0x10u);
            give(ctx, table + 0x10u + static_cast<u32>(count) * 8u + offset + 2u);
            return;
        }
    }
    give(ctx, 0u);
}

// Loads the resource `key` of this (a1) into `destination` (a2) under the lock at this+0x3C, using the cache at this+0x28: a cached
// entry gives the cache's +4 word; otherwise the element is copied or unpacked, recorded in the cache, and its table's +0xC given.
void func_08938CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = self + 0x3Cu;
    const u32 cache = self + 0x28u;
    u32 size = 0u;
    call(rt, ctx, guest::heap_lock, {lock});
    if (call(rt, ctx, 0x0893A414u, {cache, key, destination}) != 0u) {
        size = word(rt, cache + 4u);
    } else {
        const u32 index = call(rt, ctx, 0x08938684u, {self, key});
        const u32 table = word(rt, self + 4u);
        if (index < word(rt, table + 8u)) {
            const u32 offset = word(rt, table + index * 8u + 0x14u);
            const u32 flags = u16_at(rt, table + 4u);
            const u32 source = word(rt, self + 0x24u) + offset;
            size = word(rt, table + 0xCu);
            if ((flags & 1u) != 0u) {
                call(rt, ctx, 0x08938940u, {self, source, destination});
            } else {
                call(rt, ctx, guest::memcpy, {destination, source, size});
            }
            call(rt, ctx, 0x0893A4ACu, {cache, key, index, destination});
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, size);
}

// Counts the consecutive entries of this that answer `wanted` (a1), starting at the one 0x089399B8 finds; -1 when it finds none.
void func_08939A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 index = call(rt, ctx, 0x089399B8u, {self, wanted});
    if (index == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    u32 length = 1u;
    for (;;) {
        const u32 next = index + 1u;
        if (call(rt, ctx, 0x089398DCu, {self, next}) != wanted) break;
        if (!(index < word(rt, word(rt, self + 4u) + 0x14u))) break;
        index = next;
        ++length;
    }
    give(ctx, length);
}

// When this has no block at +4, takes one from 0x08939178 and, if it starts with the 'GTST' tag, sets it up. Gives 1 when set up.
void func_08939D50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 4u) == 0u) {
        const u32 block = call(rt, ctx, 0x08939178u, {self});
        put(rt, self + 4u, block);
        if (block != 0u && word(rt, block) == 0x54535447u) {
            call(rt, ctx, 0x08939AE8u, {self});
            call(rt, ctx, 0x08939BC0u, {self});
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Loads entry `index` (a1) of this into `destination` (a2): kind 1 (low nibble of header+0xC) goes through 0x08939828 and the cache
// at this+0xA0, the others are copied. Gives the size loaded, or 0 when the index is out of range.
void func_08939DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = word(rt, self + 4u);
    if (!(index < word(rt, header + 0x14u))) {
        give(ctx, 0u);
        return;
    }
    const u32 offset = call(rt, ctx, 0x08939898u, {self});
    const u32 kind = word(rt, header + 0xCu) & 0xFu;
    const u32 source = word(rt, self + 0x1Cu) + offset;
    u32 size = word(rt, header + 0x18u);
    if (kind == 1u) {
        const u32 key = call(rt, ctx, 0x089398DCu, {self, index});
        const bool cached = word(rt, header + 8u) == 1u &&
                            call(rt, ctx, 0x0893A61Cu, {self + 0xA0u, key, index, destination}) != 0u;
        if (!cached) {
            call(rt, ctx, 0x08939828u, {self, source, destination});
            const u32 current = word(rt, self + 4u);
            if (word(rt, current + 8u) == 1u && (word(rt, current + 0xCu) & 0xFu) == 1u) {
                call(rt, ctx, 0x0893A4ACu, {self + 0xA0u, key, index, destination});
            }
        }
    } else {
        if (word(rt, header + 8u) == 2u) size = word(rt, call(rt, ctx, 0x08938EF0u, {self, index}) + 8u);
        call(rt, ctx, guest::memcpy, {destination, source, size});
    }
    give(ctx, size);
}

// Sets to -1 the word 0x0893A104 gives for each of the this+8 entries, between 0x08939F4C(this) and 0x08939F54(this).
void func_0893A2AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 count = 0;
    u32 index = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08939F4Cu, {self});
        count = s32_at(rt, self + 8u);
        if (count > 0) {
            do {
                const u32 entry = call(rt, ctx, 0x0893A104u, {self, index});
                put(rt, entry, 0xFFFFFFFFu);
                ++index;
            } while (signed_of(index) < s32_at(rt, self + 8u));
        }
    }
    if (index == 0u) {
        give(ctx, static_cast<u32>(count));
        tail_call(ctx, 0x08939F54u, {self});
    } else {
        give(ctx, 0u);
        tail_call(ctx, 0x08939F54u, {self, index});
    }
}

// Ratio of the state's (this+8) +0x5AC value to its +0x57C limit (+0x580 when negative), the limit floored at 9.8. a1, a2, a3, t0
// and t1 are optional outputs for +0x5AC, +0x5A8, +0x57C, -(+0x580) and +0x594 scaled.
void func_0893AD80(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = word(rt, argument(ctx, 0) + 8u);
    const u32 out_value = argument(ctx, 1);
    const u32 out_second = argument(ctx, 2);
    const u32 out_upper = argument(ctx, 3);
    const u32 out_lower = argument(ctx, 4);
    const u32 out_scaled = argument(ctx, 5);
    const float value = float_at(rt, state + 0x5ACu);
    if (out_value != 0u) put_float(rt, out_value, value);
    if (out_second != 0u) put(rt, out_second, word(rt, state + 0x5A8u));
    if (out_upper != 0u) put(rt, out_upper, word(rt, state + 0x57Cu));
    if (out_lower != 0u) put_float(rt, out_lower, -float_at(rt, state + 0x580u));
    if (out_scaled != 0u) put_float(rt, out_scaled, float_at(rt, state + 0x594u) * float_of(0x3915656Cu));
    float limit = 0.0f <= value ? float_at(rt, state + 0x57Cu) : float_at(rt, state + 0x580u);
    const float floor_limit = float_of(0x411CCCCDu);
    if (limit <= floor_limit) limit = floor_limit;
    give_float(ctx, value / limit);
}

// Picks a scale (*a2) and a value (*a3) from the curve at 0x08CF2990, using the input number key/2 (a1) of this and the distance at
// +0x34 of the entry 0x08955300(this) gives. An entry with mode byte 0 gets scale 0 and the flat value.
void func_0893B160(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 curve = 0x08CF2990u;
    const u32 self = argument(ctx, 0);
    const s32 key = signed_of(argument(ctx, 1));
    const u32 out_scale = argument(ctx, 2);
    const u32 out_value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 inputs = word(rt, self + 0xCu);
    const u32 entry = call(rt, ctx, 0x08955300u, {self});
    if (u8_at(rt, entry + 0x10Cu) == 0u) {
        put(rt, out_value, word(rt, 0x08CF29D8u));
        put(rt, out_scale, 0u);
        give(ctx, 0x08CF0000u);
        return;
    }
    const float input = float_at(rt, inputs + static_cast<u32>(key >> 1) * 4u + 0x328u);
    const float low_edge = float_of(0x3E0A3D71u);
    float axis;
    if (input < low_edge) {
        axis = float_at(rt, curve + 0x34u);
    } else if (float_of(0x3EB5C290u) < input) {
        axis = float_at(rt, curve + 0x38u);
    } else {
        const float low = float_at(rt, curve + 0x34u);
        const float high = float_at(rt, curve + 0x38u);
        axis = low + (input - low_edge) * (high - low) / float_of(0x3E6147AFu);
    }
    float distance = float_at(rt, entry + 0x34u);
    if (distance < 0.0f) distance = -distance;
    const float normalized = distance / 100.0f;
    const float gain = float_at(rt, curve + 0x3Cu);
    const float near = float_at(rt, curve + 0x40u);
    float scale = axis * (normalized * normalized * gain);
    float value;
    if (distance < near) {
        value = float_at(rt, curve + 0x48u);
    } else {
        const float far = float_at(rt, curve + 0x44u);
        if (far < distance) {
            value = float_at(rt, curve + 0x4Cu);
        } else {
            const float start = float_at(rt, curve + 0x48u);
            const float end = float_at(rt, curve + 0x4Cu);
            value = start + (distance - near) * (end - start) / (far - near);
        }
    }
    const float cap = float_at(rt, curve + 0x50u);
    if (cap < scale) scale = cap;
    put_float(rt, out_value, value);
    put_float(rt, out_scale, scale);
    give(ctx, curve);
}

// Wraps the angle at *a0 (radians) into the range -pi..pi by taking whole turns off it.
void func_0893C4F0(Runtime &rt, AllegrexContext &ctx) {
    const float angle = float_at(rt, argument(ctx, 0));
    const float pi = float_of(0x40490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float turns = static_cast<float>(signed_of(gt::trunc_word((std::fabs(angle) + pi) / two_pi)));
    const float step = angle < 0.0f ? two_pi : float_of(0xC0C90FDBu);
    give_float(ctx, angle + step * turns);
}

// Sets bit i of `mask` (a1), i = 0..3, when the +0xC8 value of part i (0x08955300(this, i)) is below the +0x364 value of
// entry i/2 (0x74 bytes each) of the table at this+0xC. Gives the mask.
void func_0893C870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 mask = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self + 0xCu);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 part = call(rt, ctx, 0x08955300u, {self, index});
        const u32 entry = table + (index / 2u) * 0x74u;
        if (float_at(rt, part + 0xC8u) < float_at(rt, entry + 0x364u)) mask |= 1u << index;
    }
    give(ctx, mask);
}

} // namespace st_08937918
} // namespace gt::game

GT_DECOMP(0x08937918u, gt::game::st_08937918::func_08937918, gt::ReturnKind::Word);
GT_DECOMP(0x08937D90u, gt::game::st_08937918::func_08937D90, gt::ReturnKind::Word);
GT_DECOMP(0x08938018u, gt::game::st_08937918::func_08938018, gt::ReturnKind::Word);
GT_DECOMP(0x08938CB4u, gt::game::st_08937918::func_08938CB4, gt::ReturnKind::Word);
GT_DECOMP(0x08939A50u, gt::game::st_08937918::func_08939A50, gt::ReturnKind::Word);
GT_DECOMP(0x08939D50u, gt::game::st_08937918::func_08939D50, gt::ReturnKind::Word);
GT_DECOMP(0x08939DB8u, gt::game::st_08937918::func_08939DB8, gt::ReturnKind::Word);
GT_DECOMP(0x0893A2ACu, gt::game::st_08937918::func_0893A2AC, gt::ReturnKind::Word);
GT_DECOMP(0x0893AD80u, gt::game::st_08937918::func_0893AD80, gt::ReturnKind::Float);
GT_DECOMP(0x0893B160u, gt::game::st_08937918::func_0893B160, gt::ReturnKind::Word);
GT_DECOMP(0x0893C4F0u, gt::game::st_08937918::func_0893C4F0, gt::ReturnKind::Float);
GT_DECOMP(0x0893C870u, gt::game::st_08937918::func_0893C870, gt::ReturnKind::Word);
