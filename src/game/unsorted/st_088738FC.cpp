// Structured rewrites of functions from 088738FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088738FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088738FC;

// Script command (a0 = the object, a1 = the script arguments): converts the first two arguments to floats and passes the first
// and 60 times the second (and 0) to 0x0886B130 on the object's target.
GT_FUNCTION(0x08876C7Cu, func_08876C7C, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x50u);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    const u64 first = func_08B77BF4(game, func_08AB856C(game, values));
    const u64 second = func_08B77BF4(game, func_08AB856C(game, values));
    const float start = func_08B71EC8(game, static_cast<u32>(first), static_cast<u32>(first >> 32));
    const float seconds = func_08B71EC8(game, static_cast<u32>(second), static_cast<u32>(second >> 32));
    func_0886B130(game, word(game, object), start, seconds * 60.0f, 0.0f);
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads one float and, if the named item of the object is found,
// stores it at +0x44 of the item.
GT_FUNCTION(0x08876E04u, func_08876E04, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 values = frame.at(8u);
    const u32 number = frame.at(4u);
    func_08AB85F0(game, values, a1);
    func_088755E4(game, self, number, values, 1u);
    if (s32_at(game, frame.at(0x10u)) > 0) {
        if (func_088756F0(game, self, 0x08CA0070u, 0x08CA0074u) != 0u) {
            const u32 item = func_088757B0(game, self, 0x08CA0074u);
            if (item != 0u) put_float(game, item + 0x44u, float_at(game, number));
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads three floats and, if the named item of the object is
// found, passes their negation to 0x088723B8 on it.
GT_FUNCTION(0x08876F98u, func_08876F98, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 values = frame.at(0x10u);
    const u32 vector = frame.at(4u);
    func_08AB85F0(game, values, a1);
    func_088755E4(game, object, vector, values, 3u);
    if (s32_at(game, frame.at(0x18u)) >= 3) {
        if (func_088756F0(game, object, 0x08CA0070u, 0x08CA0074u) != 0u) {
            const u32 item = func_088757B0(game, object, 0x08CA0074u);
            if (item != 0u) {
                const float x = float_at(game, vector);
                const float y = float_at(game, vector + 4u);
                const float z = float_at(game, vector + 8u);
                put_float(game, vector, -x);
                put_float(game, vector + 4u, -y);
                put_float(game, vector + 8u, -z);
                func_088723B8(game, item, vector);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a vector and a switch, normalises the vector and passes
// it to 0x0887CA78 (switch zero) or 0x0887C930 on the object found from the target.
GT_FUNCTION(0x08877FB0u, func_08877FB0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x50u);
    const u32 values = frame.at(0x10u);
    const u32 vector = frame.at(0x20u);
    func_08AB85F0(game, values, a1);
    func_088755E4(game, self, vector, values, 3u);
    put(game, frame.at(0x2Cu), 0u);
    const u32 kind = func_08B77BFC(game, func_08AB856C(game, values));
    if (s32_at(game, frame.at(0x18u)) >= 3) {
        const u32 copy = frame.at(4u);
        put(game, copy, word(game, vector));
        put(game, copy + 4u, word(game, vector + 4u));
        put(game, copy + 8u, word(game, vector + 8u));
        const float length_squared = func_08B4A720(game, copy);
        func_08B4A5E8(game, copy, 1.0f / std::sqrt(length_squared));
        const u32 target = word(game, self);
        put(game, vector, word(game, copy));
        put(game, vector + 4u, word(game, copy + 4u));
        put(game, vector + 8u, word(game, copy + 8u));
        const u32 found = func_0886AFA8(game, target);
        if (kind == 0u) {
            func_0887CA78(game, found + 4u, vector);
        } else {
            func_0887C930(game);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): turns the first argument into an index (0x08A517A4) and passes it
// to 0x0886F8AC on part 5 of the named item of the object.
GT_FUNCTION(0x088780E8u, func_088780E8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    func_08AB856C(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 index = func_08A517A4(game);
        if (signed_of(index) >= 0) {
            const u32 item = func_088756F0(game, self, 0x08CA0084u, 0x08CA0074u);
            if (item != 0u) {
                const u32 part = func_0886A9A0(game, item, 5u);
                if (part != 0u) func_0886F8AC(game);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float and passes it to 0x08881D04 on part 2 of every
// child of the object's target for which 0x0886A950 says it has one.
GT_FUNCTION(0x088783D4u, func_088783D4, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x50u);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    const u64 number = func_08B77BF4(game, func_08AB856C(game, values));
    const float value = func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const s32 count = signed_of(func_0886B2E0(game, word(game, object)));
        for (s32 i = 0; i < count; ++i) {
            const u32 child = func_0886BC5C(game, word(game, object), static_cast<u32>(i));
            if (child != 0u && func_0886A950(game, child, 0x08CA0088u) != 0u) {
                const u32 part = func_0886A9A0(game, child, 2u);
                func_08881D04(game, part, value);
            }
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float and a second value and passes the float to
// 0x08881D04 on part 2 of the named item of the object.
GT_FUNCTION(0x088784F0u, func_088784F0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    const u64 number = func_08B77BF4(game, func_08AB856C(game, values));
    const float value = func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    const u32 extra = func_08AB856C(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 item = func_088756F0(game, self, 0x08CA0088u, extra);
        if (item != 0u) {
            const u32 part = func_0886A9A0(game, item, 2u);
            if (part != 0u) func_08881D04(game, part, value);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads an item, four floats and a last value, and passes the four
// floats (or null when the item was not found) to 0x088824F8 on part 2 of the named item of the object.
GT_FUNCTION(0x088785C8u, func_088785C8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 values = frame.at(4u);
    const u32 numbers = frame.at(0x14u);
    func_08AB85F0(game, values, a1);
    const u32 wanted = func_088755B4(game, self, func_08AB856C(game, values));
    for (u32 i = 0u; i < 4u; ++i) {
        const u64 number = func_08B77BF4(game, func_08AB856C(game, values));
        put_float(game, numbers + i * 4u,
                  func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32)));
    }
    const u32 extra = func_08AB856C(game, values);
    if (s32_at(game, frame.at(0xCu)) > 0) {
        const u32 item = func_088756F0(game, self, 0x08CA0088u, extra);
        if (item != 0u) {
            const u32 part = func_0886A9A0(game, item, 2u);
            if (part != 0u) func_088824F8(game, part, wanted != 0u ? numbers : 0u);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

// Script command (a0 = the object, a1 = the script arguments): reads a float, clamped to zero when negative or missing, and
// passes it to 0x0886F89C on part 5 of every child of the object's target.
GT_FUNCTION(0x08878B68u, func_08878B68, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    const u32 values = frame.at(4u);
    func_08AB85F0(game, values, a1);
    const u64 number = func_08B77BF4(game, func_08AB856C(game, values));
    float value = func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
    if (s32_at(game, frame.at(0xCu)) <= 0 || value < 0.0f) value = 0.0f;
    const s32 count = signed_of(func_0886B2E0(game, word(game, self)));
    for (s32 i = 0; i < count; ++i) {
        const u32 child = func_0886BC5C(game, word(game, self), static_cast<u32>(i));
        if (child != 0u) {
            const u32 part = func_0886A9A0(game, child, 5u);
            if (part != 0u) func_0886F89C(game);
        }
    }
    release_string_024(game.rt, game.ctx, word(game, values), frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x088738FCu, gt::game::st_088738FC::func_088738FC, gt::ReturnKind::Word);
