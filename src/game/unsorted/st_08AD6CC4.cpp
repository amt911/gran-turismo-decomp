// Structured rewrites of functions from 08AD6CC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD6CC4 {

using namespace gt::game::structured;

namespace {

// Initial state of the 0x38-byte object with table 0x08CD6F28: scale 1.0 at +0x30 and every other field up to +0x34 zero.
static void initialise_scaled_object_836(Runtime &rt, u32 object) {
    put(rt, object, 0x08CD6F28u);
    put_float(rt, object + 0x30u, 1.0f);
    put16(rt, object + 0x34u, 0u);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(rt, object + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(rt, object + offset, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
}

} // namespace

// Initialises the object in argument 0 (table 0x08CD6F28, scale 1.0, the rest zero); same code as 0x08AD6D28.
void func_08AD6CC4(Runtime &rt, AllegrexContext &ctx) {
    initialise_scaled_object_836(rt, argument(ctx, 0));
    give(ctx, 0x08CD6F28u);
}

// Initialises the object in argument 0: table 0x08CD6F28, scale 1.0 at +0x30, every other field zero. Returns the table.
void func_08AD6D28(Runtime &rt, AllegrexContext &ctx) {
    initialise_scaled_object_836(rt, argument(ctx, 0));
    give(ctx, 0x08CD6F28u);
}

// Sets the five words of the block in argument 0: 1.0 first, then four zeroes.
void func_08AD7314(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    put_float(rt, block, 1.0f);
    put(rt, block + 0x10u, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
}

// Resets the object in argument 0: bytes +4 and +5 to -1, 1.0 at +8, zero at +0xC. Returns -1.
void func_08AD7CA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 5u, 0xFFu);
    put_float(rt, object + 8u, 1.0f);
    put(rt, object + 0xCu, 0u);
    put8(rt, object + 4u, 0xFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Picks the pair of record indices (bytes +9 and +0x19) of the object in argument 0 for the value at +0x2C (at least 200),
// from its +0x28 records of 16 bytes at +0x24, then applies the changes pending in the two 16-byte entries at +4.
void func_08AD8094(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    s32 level = s32_at(rt, self + 0x2Cu);
    const s32 count = s32_at(rt, self + 0x28u);
    u32 record = word(rt, self + 0x24u);
    if (level < 200) level = 200;

    if (count > 0) {
        u32 previous = 0u;
        s32 index = 0;
        do {
            const bool below = level < s16_at(rt, record + 2u);
            if (!below && s16_at(rt, record + 4u) >= level) {
                put8(rt, self + 9u, static_cast<u32>(index));
                put8(rt, self + 0x19u, 0xFFFFFFFFu);
                break;
            }
            if (previous != 0u && s16_at(rt, previous + 4u) < level && below) {
                const s32 upper = static_cast<s8>(index);
                put8(rt, self + 9u, static_cast<u32>(upper - 1));
                put8(rt, self + 0x19u, static_cast<u32>(upper));
                break;
            }
            ++index;
            previous = record;
            record += 0x10u;
        } while (index != count);
    }

    const s32 chosen = s8_at(rt, self + 9u);
    const s32 active = s8_at(rt, self + 0x18u);
    const u32 other = u8_at(rt, self + 0x19u);
    if (active == chosen || static_cast<s8>(other) == s8_at(rt, self + 8u)) {
        put8(rt, self + 9u, other);
        put8(rt, self + 0x19u, static_cast<u32>(chosen));
    }

    for (u32 i = 0u; i < 2u; ++i) {
        const u32 entry = self + 4u + i * 0x10u;
        const s32 next = s8_at(rt, entry + 5u);
        const s32 old = s8_at(rt, entry + 4u);
        give(ctx, static_cast<u32>(old));
        put8(rt, entry + 4u, static_cast<u32>(next));
        if (next >= 0) {
            const u32 known = call_virtual(rt, ctx, self, 0x18u, {self, static_cast<u32>(old), static_cast<u32>(next)});
            if (known != 0u) {
                call(rt, ctx, 0x08AD800Cu, {self, i, static_cast<u32>(level), 1u});
                call_virtual(rt, ctx, self, 0x20u, {self, i});
            } else {
                // v0 holds the table, not the method, during this call.
                const u32 table = word(rt, self);
                give(ctx, table);
                call(rt, ctx, word(rt, table + 0x28u), {self, i, static_cast<u32>(level), 1u});
                call(rt, ctx, 0x08AD800Cu, {self, i, static_cast<u32>(level), 0u});
                call_virtual(rt, ctx, self, 0x1Cu, {self, entry, static_cast<u32>(next)});
                call_virtual(rt, ctx, self, 0x24u, {self, i});
            }
        } else if (old >= 0) {
            const u32 table = word(rt, self);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 0x28u), {self, i, static_cast<u32>(next)});
        }
    }
}

// Calls 0x08AD9E08 with the address 0x08CDFB48 and returns what it returns.
void func_08AD9E2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AD9E08u, {0x08CDFB48u});
}

// Looks up key 0x08C90C84 for argument 0 (0x08AD9E74): returns the entry's +0x28 plus its +0x38, or 0 without an entry.
void func_08ADA968(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90C84u});
    u32 result = 0u;
    if (entry != 0u) {
        const u32 offset = word(rt, entry + 0x38u);
        result = word(rt, entry + 0x28u) + offset;
    }
    give(ctx, result);
}

// Looks up key 0x08C90C8C for argument 0 (0x08AD9E74): returns the entry's +0x28 plus its +0x3C, or 0 without an entry.
void func_08ADA9A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90C8Cu});
    u32 result = 0u;
    if (entry != 0u) {
        const u32 offset = word(rt, entry + 0x3Cu);
        result = word(rt, entry + 0x28u) + offset;
    }
    give(ctx, result);
}

// Looks up key 0x08C90CAC for argument 0 (0x08AD9E74): returns the entry's +0x2C minus its +0x40, or 0 without an entry.
void func_08ADAA90(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CACu});
    u32 result = 0u;
    if (entry != 0u) {
        const u32 offset = word(rt, entry + 0x40u);
        result = word(rt, entry + 0x2Cu) - offset;
    }
    give(ctx, result);
}

// Looks up key 0x08C90CCC for argument 0 (0x08AD9E74): returns the signed minimum of (+0x2C - +0x3C) and +0x40, or 0
// without an entry.
void func_08ADAB3C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CCCu});
    if (entry == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 start = word(rt, entry + 0x3Cu);
    const s32 length = signed_of(word(rt, entry + 0x2Cu) - start);
    const s32 limit = s32_at(rt, entry + 0x40u);
    give(ctx, static_cast<u32>(length < limit ? length : limit));
}

// 1 when the entry of key 0x08C90CF8 for argument 0 has a non-zero byte at +0x14 and 0x08ADAB0C gives no positive value,
// else 0.
void func_08ADAEEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {object, 0x08C90CF8u});
    u32 result = 0u;
    if (entry != 0u) {
        const s32 enabled = s8_at(rt, entry + 0x14u);
        if (enabled != 0) {
            give(ctx, static_cast<u32>(enabled));
            result = signed_of(call(rt, ctx, 0x08ADAB0Cu, {object})) > 0 ? 0u : 1u;
        }
    }
    give(ctx, result);
}

// Runs the callback at +0x48 of argument 0 with (+0x50, +0x4C) once +0x54 has reached +0x40, unless the signed depth byte
// at +0x16 shows it is already running. The byte is changed between 0x08AEB808 and 0x08AEB82C.
void func_08ADB03C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 depth = s8_at(rt, self + 0x16u);
    if (depth > 0) {
        give(ctx, static_cast<u32>(depth));
        return;
    }
    if (word(rt, self + 0x48u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 target = s32_at(rt, self + 0x40u);
    if (s32_at(rt, self + 0x54u) < target) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 entered = u8_at(rt, self + 0x16u) + 1u;
    put8(rt, self + 0x16u, entered);
    give(ctx, entered);
    call(rt, ctx, 0x08AEB82Cu);
    const u32 callback = word(rt, self + 0x48u);
    const u32 context = word(rt, self + 0x50u);
    call_pointer(rt, ctx, callback, {context, word(rt, self + 0x4Cu)});
    call(rt, ctx, 0x08AEB808u);
    const u32 left = u8_at(rt, self + 0x16u) - 1u;
    put8(rt, self + 0x16u, left);
    give(ctx, left);
    call(rt, ctx, 0x08AEB82Cu);
}

} // namespace st_08AD6CC4
} // namespace gt::game

GT_DECOMP(0x08AD6CC4u, gt::game::st_08AD6CC4::func_08AD6CC4, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6D28u, gt::game::st_08AD6CC4::func_08AD6D28, gt::ReturnKind::Word);
GT_DECOMP(0x08AD7314u, gt::game::st_08AD6CC4::func_08AD7314, gt::ReturnKind::Word);
GT_DECOMP(0x08AD7CA0u, gt::game::st_08AD6CC4::func_08AD7CA0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8094u, gt::game::st_08AD6CC4::func_08AD8094, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9E2Cu, gt::game::st_08AD6CC4::func_08AD9E2C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA968u, gt::game::st_08AD6CC4::func_08ADA968, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA9A0u, gt::game::st_08AD6CC4::func_08ADA9A0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAA90u, gt::game::st_08AD6CC4::func_08ADAA90, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAB3Cu, gt::game::st_08AD6CC4::func_08ADAB3C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAEECu, gt::game::st_08AD6CC4::func_08ADAEEC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB03Cu, gt::game::st_08AD6CC4::func_08ADB03C, gt::ReturnKind::Word);
