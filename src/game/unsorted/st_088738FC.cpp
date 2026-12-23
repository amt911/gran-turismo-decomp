// Structured rewrites of functions from 088738FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088738FC {

using namespace gt::game::structured;

namespace {

// The word of the current 8-byte slot of a table: the slot index is the byte at +0x25.
static u32 current_entry_024(Runtime &rt, u32 table) {
    return word(rt, table + u8_at(rt, table + 0x25u) * 8u + 0x14u);
}

// Drops a reference-counted string (`text` points at its characters, the header is 0xC bytes before): unless it is the shared
// empty one, the count at text - 4 goes down and with none left the header is freed. v0 is the empty header or the last call's.
static void release_string_024(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 empty_header = 0x08D75298u;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

} // namespace

// If the object (a0) or its current entry at +0x14 is busy, calls 0x08AF7CB8. Otherwise passes to 0x08AF7C8C up to four square
// slices of the buffer (the object's, or the one of the entry at +0xC), or four empty ones when there is nothing to show.
void func_088738FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 busy = word(rt, self + 8u);
    if (busy == 0u) {
        const u32 entry = current_entry_024(rt, word(rt, self + 0x14u));
        if (entry != 0u) busy = word(rt, entry + 8u);
    }
    if (busy != 0u) {
        call(rt, ctx, 0x08AF7CB8u, {busy, self});
        return;
    }

    u32 size = 0u;
    const u32 sized = current_entry_024(rt, word(rt, self + 0xCu));
    if (sized != 0u && u8_at(rt, sized + 0x2Cu) != 0u) size = word(rt, word(rt, sized + 8u) + 0x10u);

    const u32 table = word(rt, self + 0xCu);
    u32 extent = 0u;
    const u32 entry = current_entry_024(rt, table);
    if (entry != 0u && u8_at(rt, entry + 0x2Cu) != 0u) extent = word(rt, word(rt, entry + 8u) + 0xCu);

    u32 buffer = word(rt, self + 4u);
    if (buffer == 0u) {
        const u32 source = current_entry_024(rt, table);
        if (source != 0u && u8_at(rt, source + 0x2Cu) != 0u) buffer = word(rt, source + 0x10u);
    }

    if (buffer != 0u && signed_of(size) > 0 && signed_of(extent) > 0) {
        const s32 slices = signed_of(extent) / signed_of(size);
        const s32 count = slices < 4 ? slices : 4;
        u32 row = 0u;
        for (s32 i = 0; i < count; ++i) {
            const s32 area = signed_of(size * row);
            row += size;
            call(rt, ctx, 0x08AF7C8Cu, {static_cast<u32>(i), buffer + static_cast<u32>(area / 2), size, size, 8u});
        }
        give(ctx, 0u);  // the failed `i < count` test
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) {
        call(rt, ctx, 0x08AF7C8Cu, {i, 0u, 0u, 0u, 8u});
    }
}

// Script command (a0 = the object, its word +0 the target; a1 = the script arguments; a2, a3 = two bytes): reads five values
// from the arguments and, when there are any, makes a 0x7C-byte object from them and attaches it to the target.
void func_08876188(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 first = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 second = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 third_item = call(rt, ctx, 0x088755B4u, {object, third});
    const u32 fourth = call(rt, ctx, 0x08AB856Cu, {values});
    const u32 fourth_item = call(rt, ctx, 0x08875584u, {object, fourth});
    const u32 fifth = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 target = word(rt, object);
        const u32 made = call(rt, ctx, 0x08B62344u, {0x7Cu});
        call(rt, ctx, 0x0887F4FCu, {made, second, target});
        call(rt, ctx, 0x08875418u, {object, made, third_item, fourth_item, fifth});
        call(rt, ctx, 0x0887EE40u, {made, first, flag, mode});
        call(rt, ctx, 0x0886ADECu, {made, 1u});
        call(rt, ctx, 0x0886B2E8u, {word(rt, object), made});
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): converts the first two arguments to floats and passes the first
// and 60 times the second (and 0) to 0x0886B130 on the object's target.
void func_08876C7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u64 first = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
    const u64 second = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
    const float start = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(first), static_cast<u32>(first >> 32)});
    const float seconds = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(second), static_cast<u32>(second >> 32)});
    call(rt, ctx, 0x0886B130u, {word(rt, object)}, {start, seconds * 60.0f, 0.0f});
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads one float and, if the named item of the object is found,
// stores it at +0x44 of the item.
void func_08876E04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 values = frame.at(8u);
    const u32 number = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    call(rt, ctx, 0x088755E4u, {self, number, values, 1u});
    if (s32_at(rt, frame.at(0x10u)) > 0) {
        if (call(rt, ctx, 0x088756F0u, {self, 0x08CA0070u, 0x08CA0074u}) != 0u) {
            const u32 item = call(rt, ctx, 0x088757B0u, {self, 0x08CA0074u});
            if (item != 0u) put_float(rt, item + 0x44u, float_at(rt, number));
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads three floats and, if the named item of the object is
// found, passes their negation to 0x088723B8 on it.
void func_08876F98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 values = frame.at(0x10u);
    const u32 vector = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    call(rt, ctx, 0x088755E4u, {object, vector, values, 3u});
    if (s32_at(rt, frame.at(0x18u)) >= 3) {
        if (call(rt, ctx, 0x088756F0u, {object, 0x08CA0070u, 0x08CA0074u}) != 0u) {
            const u32 item = call(rt, ctx, 0x088757B0u, {object, 0x08CA0074u});
            if (item != 0u) {
                const float x = float_at(rt, vector);
                const float y = float_at(rt, vector + 4u);
                const float z = float_at(rt, vector + 8u);
                put_float(rt, vector, -x);
                put_float(rt, vector + 4u, -y);
                put_float(rt, vector + 8u, -z);
                call(rt, ctx, 0x088723B8u, {item, vector});
            }
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a vector and a switch, normalises the vector and passes
// it to 0x0887CA78 (switch zero) or 0x0887C930 on the object found from the target.
void func_08877FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 values = frame.at(0x10u);
    const u32 vector = frame.at(0x20u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    call(rt, ctx, 0x088755E4u, {self, vector, values, 3u});
    put(rt, frame.at(0x2Cu), 0u);
    const u32 kind = call(rt, ctx, 0x08B77BFCu, {call(rt, ctx, 0x08AB856Cu, {values})});
    if (s32_at(rt, frame.at(0x18u)) >= 3) {
        const u32 copy = frame.at(4u);
        put(rt, copy, word(rt, vector));
        put(rt, copy + 4u, word(rt, vector + 4u));
        put(rt, copy + 8u, word(rt, vector + 8u));
        const float length_squared = call_float(rt, ctx, 0x08B4A720u, {copy});
        call(rt, ctx, 0x08B4A5E8u, {copy}, {1.0f / std::sqrt(length_squared)});
        const u32 target = word(rt, self);
        put(rt, vector, word(rt, copy));
        put(rt, vector + 4u, word(rt, copy + 4u));
        put(rt, vector + 8u, word(rt, copy + 8u));
        const u32 found = call(rt, ctx, 0x0886AFA8u, {target});
        if (kind == 0u) {
            call(rt, ctx, 0x0887CA78u, {found + 4u, vector});
        } else {
            call(rt, ctx, 0x0887C930u, {found + 4u, vector});
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): turns the first argument into an index (0x08A517A4) and passes it
// to 0x0886F8AC on part 5 of the named item of the object.
void func_088780E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 index = call(rt, ctx, 0x08A517A4u, {name});
        if (signed_of(index) >= 0) {
            const u32 item = call(rt, ctx, 0x088756F0u, {self, 0x08CA0084u, 0x08CA0074u});
            if (item != 0u) {
                const u32 part = call(rt, ctx, 0x0886A9A0u, {item, 5u});
                if (part != 0u) call(rt, ctx, 0x0886F8ACu, {part, index});
            }
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float and passes it to 0x08881D04 on part 2 of every
// child of the object's target for which 0x0886A950 says it has one.
void func_088783D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u64 number = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
    const float value = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const s32 count = signed_of(call(rt, ctx, 0x0886B2E0u, {word(rt, object)}));
        for (s32 i = 0; i < count; ++i) {
            const u32 child = call(rt, ctx, 0x0886BC5Cu, {word(rt, object), static_cast<u32>(i)});
            if (child != 0u && call(rt, ctx, 0x0886A950u, {child, 0x08CA0088u}) != 0u) {
                const u32 part = call(rt, ctx, 0x0886A9A0u, {child, 2u});
                call(rt, ctx, 0x08881D04u, {part}, {value});
            }
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float and a second value and passes the float to
// 0x08881D04 on part 2 of the named item of the object.
void func_088784F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u64 number = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
    const float value = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(number), static_cast<u32>(number >> 32)});
    const u32 extra = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 item = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, extra});
        if (item != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {item, 2u});
            if (part != 0u) call(rt, ctx, 0x08881D04u, {part}, {value});
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads an item, four floats and a last value, and passes the four
// floats (or null when the item was not found) to 0x088824F8 on part 2 of the named item of the object.
void func_088785C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 values = frame.at(4u);
    const u32 numbers = frame.at(0x14u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u32 wanted = call(rt, ctx, 0x088755B4u, {self, call(rt, ctx, 0x08AB856Cu, {values})});
    for (u32 i = 0u; i < 4u; ++i) {
        const u64 number = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
        put_float(rt, numbers + i * 4u,
                  call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(number), static_cast<u32>(number >> 32)}));
    }
    const u32 extra = call(rt, ctx, 0x08AB856Cu, {values});
    if (s32_at(rt, frame.at(0xCu)) > 0) {
        const u32 item = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, extra});
        if (item != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {item, 2u});
            if (part != 0u) call(rt, ctx, 0x088824F8u, {part, wanted != 0u ? numbers : 0u});
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float, clamped to zero when negative or missing, and
// passes it to 0x0886F89C on part 5 of every child of the object's target.
void func_08878B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 values = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {values, argument(ctx, 1)});
    const u64 number = call_wide(rt, ctx, 0x08B77BF4u, {call(rt, ctx, 0x08AB856Cu, {values})});
    float value = call_float(rt, ctx, 0x08B71EC8u, {static_cast<u32>(number), static_cast<u32>(number >> 32)});
    if (s32_at(rt, frame.at(0xCu)) <= 0 || value < 0.0f) value = 0.0f;
    const s32 count = signed_of(call(rt, ctx, 0x0886B2E0u, {word(rt, self)}));
    for (s32 i = 0; i < count; ++i) {
        const u32 child = call(rt, ctx, 0x0886BC5Cu, {word(rt, self), static_cast<u32>(i)});
        if (child != 0u) {
            const u32 part = call(rt, ctx, 0x0886A9A0u, {child, 5u});
            if (part != 0u) call(rt, ctx, 0x0886F89Cu, {part}, {value});
        }
    }
    release_string_024(rt, ctx, word(rt, values), frame.at(0u));
}

} // namespace st_088738FC
} // namespace gt::game

GT_DECOMP(0x088738FCu, gt::game::st_088738FC::func_088738FC, gt::ReturnKind::Word);
GT_DECOMP(0x08876188u, gt::game::st_088738FC::func_08876188, gt::ReturnKind::Word);
GT_DECOMP(0x08876C7Cu, gt::game::st_088738FC::func_08876C7C, gt::ReturnKind::Word);
GT_DECOMP(0x08876E04u, gt::game::st_088738FC::func_08876E04, gt::ReturnKind::Word);
GT_DECOMP(0x08876F98u, gt::game::st_088738FC::func_08876F98, gt::ReturnKind::Word);
GT_DECOMP(0x08877FB0u, gt::game::st_088738FC::func_08877FB0, gt::ReturnKind::Word);
GT_DECOMP(0x088780E8u, gt::game::st_088738FC::func_088780E8, gt::ReturnKind::Word);
GT_DECOMP(0x088783D4u, gt::game::st_088738FC::func_088783D4, gt::ReturnKind::Word);
GT_DECOMP(0x088784F0u, gt::game::st_088738FC::func_088784F0, gt::ReturnKind::Word);
GT_DECOMP(0x088785C8u, gt::game::st_088738FC::func_088785C8, gt::ReturnKind::Word);
GT_DECOMP(0x08878B68u, gt::game::st_088738FC::func_08878B68, gt::ReturnKind::Word);
