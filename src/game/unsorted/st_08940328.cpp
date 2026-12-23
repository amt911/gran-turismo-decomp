// Structured rewrites of functions from 08940328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08940328 {

using namespace gt::game::structured;

// Configures the record writer (argument 0) from the source bytes (argument 1) and the owner (argument 2): six fields
// through 0x089448AC, then, when the target's byte +3 is zero, rebuilds its flags byte +7.
void func_08940328(Runtime &rt, AllegrexContext &ctx) {
    const u32 writer = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    s32 byte6 = s8_at(rt, source + 6u);
    const u32 target = word(rt, writer + 8u);
    const u32 object = word(rt, writer);
    s32 byte3 = s8_at(rt, source + 3u);
    s32 byte2 = s8_at(rt, source + 2u);
    if (call(rt, ctx, 0x0895B58Cu, {owner}) != 0u) byte6 = 0;
    u32 enabled = byte3 != 0 ? 1u : 0u;
    if (call(rt, ctx, 0x0894D050u, {object}) != 0u) {
        enabled = 0u;
        byte3 = 0;
        byte2 = 0;
    }
    call(rt, ctx, 0x089448ACu, {writer, 3u, enabled});
    call(rt, ctx, 0x089448ACu, {writer, 1u, static_cast<u32>(s8_at(rt, owner + 0x1C4u))});
    const u32 count = call(rt, ctx, 0x08944418u, {owner});
    call(rt, ctx, 0x089448ACu, {writer, 2u, count});
    call(rt, ctx, 0x089448ACu, {writer, 5u, static_cast<u32>(s8_at(rt, owner + 0x1ACu))});
    call(rt, ctx, 0x089448ACu, {writer, 6u, static_cast<u32>(s8_at(rt, owner + 0x1ADu))});
    call(rt, ctx, 0x089448ACu, {writer, 4u, static_cast<u32>(s8_at(rt, owner + 0x1AEu))});
    const u32 flags = target + 7u;
    const s32 locked = s8_at(rt, target + 3u);
    put8(rt, flags, 0u);
    if (locked != 0) return;
    if (byte2 != 0) put8(rt, flags, 1u);
    if (byte3 != 0) put8(rt, flags, u8_at(rt, flags) | 4u);
    const u32 mode = u8_at(rt, 0x08CDE685u);
    u32 result = 1u;
    bool set_bit = false;
    switch (mode) {
    case 0u:
        break;
    case 1u:
        set_bit = byte2 != 0;
        break;
    case 2u:
        set_bit = byte3 != 0;
        break;
    case 3u:
        set_bit = true;
        break;
    case 4u:
        give(ctx, 4u);
        result = call(rt, ctx, 0x089499F8u, {owner});
        set_bit = result != 0u;
        break;
    default:
        result = 4u;
        break;
    }
    if (set_bit) {
        result = u8_at(rt, flags) | 2u;
        put8(rt, flags, result);
    }
    if (byte6 != 0) {
        const u32 first = u8_at(rt, flags);
        put8(rt, flags, first | 8u);
        if (byte6 == 1) put8(rt, flags, first | 0x48u);
        const u32 second = u8_at(rt, flags);
        result = second | 0x10u;
        put8(rt, flags, result);
        if (byte6 == 1) {
            result = second | 0x50u;
            put8(rt, flags, result);
        }
    }
    give(ctx, result);
}

// Runs the record pipeline on the owner (argument 0) with the record (argument 1), four block bytes and settings
// (arguments 2-5), the reset kind (argument 6) and a flag byte (argument 7). Returns the answer of 0x089426C4.
void func_089408D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    const u32 arg6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    const u32 owner_c = word(rt, owner + 0xCu);
    const u32 block = word(rt, owner + 8u);
    const u32 object = word(rt, owner);
    if (arg6 != 0u) {
        call(rt, ctx, 0x08945E80u, {owner, arg6, arg2, arg3, arg4, arg5, arg6, flag});
    } else {
        const u32 answer = call(rt, ctx, 0x08945ECCu, {owner, arg6, arg2, arg3, arg4, arg5, arg6, flag});
        call(rt, ctx, 0x089582F8u, {answer});
    }
    put8(rt, block + 1u, 0x7Fu);
    call(rt, ctx, 0x0894052Cu, {owner, arg5});
    put8(rt, block, arg4);
    put8(rt, block + 2u, arg3);
    put8(rt, block + 3u, arg2);
    put8(rt, block + 0xEu, 0u);
    call(rt, ctx, 0x08944484u, {owner});
    call(rt, ctx, 0x08940328u, {owner, arg5, record});
    const u32 index = u8_at(rt, record + 0x1FFu);
    const u32 saved_byte = u8_at(rt, record + 0x1F5u);
    const u32 entry_b = index * 192u + record;
    const u32 entry_c = (index + 3u) * 192u + record;
    const u32 saved_b = u8_at(rt, entry_b + 0x279u);
    const u32 saved_c = u8_at(rt, entry_c + 0x279u);
    if (call(rt, ctx, 0x0894D050u, {object, (index + 3u) * 192u, index * 64u}) == 2u) {
        put8(rt, record + 0x1F5u, index);
        put8(rt, entry_b + 0x279u, u8_at(rt, entry_b + 0x283u));
        put8(rt, entry_c + 0x279u, u8_at(rt, entry_c + 0x283u));
    }
    const u32 result = call(rt, ctx, 0x089426C4u,
                            {owner_c, record, static_cast<u32>(s8_at(rt, block + 3u)), 0u, flag, object + 0xE0u, arg6});
    call(rt, ctx, 0x08940290u, {owner, arg5});
    if (call(rt, ctx, 0x0894D050u, {object}) == 2u) {
        put8(rt, record + 0x1F5u, saved_byte);
        put8(rt, entry_b + 0x279u, saved_b);
        put8(rt, entry_c + 0x279u, saved_c);
    }
    call(rt, ctx, 0x08940218u, {owner, arg5, 1u});
    give(ctx, result);
}

// Builds a new record (0x08955300) for the object (argument 0): scale 1.0 at +0x5C, zeroed fields +0xA4..+0xB9, then
// sets +0xB4, +0xB9, +0x5C and +0xB0 from the block at word(object) + 0x64 as 0x0895EA38 / 0x0895EA44 say.
void func_08940A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08955300u, {object});
    put_float(rt, record + 0x5Cu, 1.0f);
    put(rt, record + 0xA4u, 0u);
    put_float(rt, record + 0xA8u, 1.0f);
    put(rt, record + 0xB4u, 0u);
    put8(rt, record + 0xB9u, 0u);
    put8(rt, record + 0xB8u, 0u);
    put(rt, record + 0xACu, 0u);
    put(rt, record + 0xB0u, 0u);
    const u32 block = word(rt, object);
    const u32 source = block + 0x64u;
    if (call(rt, ctx, 0x0895EA38u, {source}) != 0u) {
        put_float(rt, record + 0xB4u, float_at(rt, block + 0x64u));
        if (call(rt, ctx, 0x0895EA44u, {source}) == 0u) {
            if (float_at(rt, record + 0xB4u) < 0.0f) {
                give(ctx, 0xFFFFFFC1u);
                put8(rt, record + 0xB9u, 0xC1u);
            } else {
                put8(rt, record + 0xB9u, 0u);
            }
        }
        put_float(rt, record + 0x5Cu, 1.0f - float_at(rt, source + 4u));
    }
    if (call(rt, ctx, 0x0895EA44u, {source}) != 0u) {
        const float value = float_at(rt, source + 0x50u);
        put_float(rt, record + 0xB0u, value);
        if (value < 0.0f) {
            give(ctx, 0xFFFFFFC1u);
            put8(rt, record + 0xB9u, 0xC1u);
        } else {
            put8(rt, record + 0xB9u, 0u);
        }
        put_float(rt, record + 0x5Cu, psp_mul(float_at(rt, record + 0x5Cu), 1.0f - float_at(rt, source + 0x54u)));
    }
}

// From the mode byte +0x510 and the speeds of the car at object + 8 decides a direction (0 or 1) and, when the byte
// +0x5F8 asks for a change, calls 0x0895DCAC(object, direction) and may mark +0x5F9 with 2.
void func_0894A01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 car = word(rt, object + 8u);
    const s32 mode = s8_at(rt, car + 0x510u);
    const u32 current = u8_at(rt, car + 0x5F8u);
    give(ctx, static_cast<u32>(mode));
    u32 direction = 0u;
    if (mode == 0) {
        const float speed = float_at(rt, car + 0x6C4u);
        if (float_of(0x3E8E38E4u) < speed || 0.0f < float_at(rt, car + 0x534u)) {
            direction = 1u;
        } else if (!(speed < float_of(0xBE8E38E4u))) {
            return;
        }
    }
    if (direction == 1u ? current != 0u : current == 0u) return;
    call(rt, ctx, 0x0895DCACu, {object, direction});
    const u32 marked = call(rt, ctx, 0x0895BBC4u, {word(rt, object + 0xCu) + 0x270u});
    give(ctx, 2u);
    if (marked != 0u) put8(rt, car + 0x5F9u, 2u);
}

// Argument 0 is this, argument 1 a string-like object: when its length word (-0xC) is non-zero, builds a text on the
// frame, looks it up and hands the found text (or the argument) to 0x0897F1D8, then releases the frame strings.
void func_0897F34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 buffer = frame.at(8u);
    const u32 found_slot = frame.at(4u);
    const u32 sentinel = 0x08D74FD0u;
    const u32 data_of_text = word(rt, text);
    give(ctx, data_of_text);
    if (word(rt, data_of_text - 0xCu) == 0u) return;
    // Releases the string at `slot` (its node is the pointer - 0xC); a positive count answer keeps it.
    auto release = [&](u32 slot, u32 allocator) {
        const u32 data = word(rt, slot);
        const u32 node = data - 0xCu;
        give(ctx, data);
        if (node == sentinel) return;
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {node, allocator});
    };
    call(rt, ctx, 0x08BEEED0u, {buffer, 0x08CA369Cu, text});
    const u32 key = call(rt, ctx, 0x089BD4DCu, {self});
    const u32 found = call(rt, ctx, 0x08968668u, {key, self + 0x1E0u, buffer});
    if (found != 0u) {
        call(rt, ctx, 0x08B85EB8u, {found_slot, found, frame.at(2u)});
        call(rt, ctx, 0x0897F1D8u, {self, found_slot});
        release(found_slot, frame.at(1u));
    } else {
        call(rt, ctx, 0x0897F1D8u, {self, text});
    }
    release(buffer, frame.at(0u));
}

} // namespace st_08940328
} // namespace gt::game

GT_DECOMP(0x08940328u, gt::game::st_08940328::func_08940328, gt::ReturnKind::Word);
GT_DECOMP(0x089408D0u, gt::game::st_08940328::func_089408D0, gt::ReturnKind::Word);
GT_DECOMP(0x08940A98u, gt::game::st_08940328::func_08940A98, gt::ReturnKind::Word);
GT_DECOMP(0x0894A01Cu, gt::game::st_08940328::func_0894A01C, gt::ReturnKind::Word);
GT_DECOMP(0x0897F34Cu, gt::game::st_08940328::func_0897F34C, gt::ReturnKind::Word);
