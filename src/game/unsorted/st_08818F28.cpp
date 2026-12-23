// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28 {

using namespace gt::game::structured;

namespace {

// The object held by a pointer slot, reported through the release-build check when it is null.
static u32 checked_holder_505(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 class_name) {
    const u32 object = word(rt, slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Moves the holder in `slot` into `destination` (unless they are the same slot) and destroys the slot.
static void move_holder_505(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 slot) {
    if (destination != slot) call(rt, ctx, guest::holder_reset, {destination, word(rt, slot)});
    call(rt, ctx, guest::holder_destroy, {slot});
}

} // namespace

// The low nibble of byte (t0 + 2) of the record 0x0881A840 returns for the arguments it passes on.
void func_0881A8C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 offset = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0881A840u, {});
    give(ctx, u8_at(rt, record + offset + 0x2u) & 0xFu);
}

// When 0x0881A8C0(object, a1, a2, a3, t0) is positive, stores t0, a2 and a3 at object + 0xC, +0x10 and +0x14 and returns
// 1 (v1 = 1), otherwise stores nothing and returns 0 (v1 = 0).
void func_0881A968(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const u32 answer = call(rt, ctx, 0x0881A8C0u, {object, argument(ctx, 1), second, third, fourth});
    if (signed_of(answer) <= 0) {
        give(ctx, 0u);
        give_pair(ctx, 0u, 0u);
        return;
    }
    put(rt, object + 0xCu, fourth);
    put(rt, object + 0x10u, second);
    put(rt, object + 0x14u, third);
    give_pair(ctx, 1u, 1u);
}

// Removes the last entry (key a2 & 0xFFFF, tag t0 & 0xFF) from the table at a1 (4-byte entries, up to 100, a zero key ends
// it): the entries after it shift down and the last slot is cleared. Returns 1 (v0 = v1) when one was found, else 0.
void func_0881AB64(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 1);
    const u32 key = argument(ctx, 2) & 0xFFFFu;
    const u32 tag = argument(ctx, 4) & 0xFFu;
    u32 entry = table;
    s32 found = -1;
    u32 index = 0u;
    u32 last = 0x64u;
    for (;;) {
        const u32 entry_key = u16_at(rt, entry);
        if (entry_key == key && (u8_at(rt, entry + 2u) ^ tag) == 0u) found = static_cast<s32>(index);
        entry += 4u;
        if (entry_key == 0u) {
            last = index - 1u;
            break;
        }
        index += 1u;
        if (index == 0x64u) {
            last = 0x63u;
            break;
        }
    }
    u32 result = 0u;
    if (found >= 0) {
        const u32 after = last + 1u;
        if (static_cast<u32>(found) < after) {
            u32 in = table + (static_cast<u32>(found) * 4u);
            u32 out = in;
            const u32 count = after - static_cast<u32>(found);
            for (u32 k = 0u; k < count; ++k) {
                const u32 next_key = u16_at(rt, in + 4u);
                const u32 next_tag = u16_at(rt, in + 6u);
                put16(rt, out, next_key);
                put16(rt, out + 2u, next_tag);
                in += 4u;
                out += 4u;
            }
        }
        const u32 cleared = table + (last * 4u);
        put8(rt, cleared + 2u, 0u);
        put16(rt, cleared, 0u);
        result = 1u;
    }
    give_pair(ctx, result, result);
}

// Scans the 0x1E 8-byte entries at object + 0x354 for the one whose key pair (a2, a3) of 0x088A5EE0 and value of
// 0x088A6164 equal (a2, a3, t0); returns its index, or -1 when the key pair is (-1, -1) or none matches.
void func_0881AD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted_key1 = argument(ctx, 2);
    const u32 wanted_key2 = argument(ctx, 3);
    const u32 wanted_value = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    u32 probe = argument(ctx, 0) + 0x354u;
    u32 index = 0u;
    for (;;) {
        const GuestResult key = call_full(rt, ctx, 0x088A5EE0u, {probe});
        const u32 current = probe;
        probe += 8u;
        const u32 value = call(rt, ctx, 0x088A6164u, {current});
        if (key.v0 == wanted_key1 && key.v1 == wanted_key2 && value == wanted_value) break;
        index += 1u;
        if (key.v0 == 0xFFFFFFFFu && key.v1 == 0xFFFFFFFFu) {
            index = 0xFFFFFFFFu;
            break;
        }
        if (index == 0x1Eu) {
            index = 0xFFFFFFFFu;
            break;
        }
    }
    give(ctx, index);
}

// Copies `item` (a1) into the entry of self's table at +0x354 whose key (0x088A5EE0, 0x088A6164) matches item's, using
// 0x0881AD9C to find it; returns 1 (v0 = v1) when found, else 0.
void func_0881AFA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const GuestResult key = call_full(rt, ctx, 0x088A5EE0u, {item});
    const u32 extra = call(rt, ctx, 0x088A6164u, {item});
    const s32 index = signed_of(call(rt, ctx, 0x0881AD9Cu, {self, item, key.v0, key.v1, extra}));
    const u32 entry = self + 0x354u + static_cast<u32>(index) * 8u;
    u32 result = 0u;
    if (index >= 0) {
        call(rt, ctx, 0x088A6C18u, {entry, item});
        result = 1u;
    }
    give_pair(ctx, result, result);
}

// Resolves args[0] (the pointer array at a2) to a 64-bit key written to *out64 (a3) and an extra word to *out32 (t0):
// kind A (0x08A5D70C / 0x08A82A5C) takes slot 0x50, kind B (0x08A85448 / 0x08A5F374) slot 0x3C as an index into owner (a0)
// and 0x0893119C/0x08930170 give the key, kind C (0x08854634) resolves args[0] through 0x088547C4/0x08854678 and
// 0x088A5EE0/0x088A6164. The key is then checked by 0x08935B10 on a 0x0893600C context; a failed check sets the key to -1
// and *out32 to 0. Returns 1 (2 when slot 0x3C of args[1] was read, 0 for an unknown kind); mode (a1) < 2 gives
// *out32 = -1.
void func_0881BF5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 mode = argument(ctx, 1);
    const u32 args = argument(ctx, 2);
    const u32 out64 = argument(ctx, 3);
    const u32 out32 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x2B0u);
    const auto reload = [&]() { return checked_holder_505(rt, ctx, args, 0x08C98EFCu); };
    const auto is_a = [&](u32 object, u32 type_getter) {
        const u32 type = call(rt, ctx, type_getter, {});
        return call(rt, ctx, 0x08A76F20u, {object, type}) != 0u;
    };
    const auto finish = [&]() {
        const u32 context = frame.at(0x108u);
        call(rt, ctx, 0x0893600Cu, {context});
        const u32 low = word(rt, out64);
        const u32 high = word(rt, out64 + 4u);
        if (call(rt, ctx, 0x08935B10u, {context, argument(ctx, 1), low, high}) == 0u) {
            put(rt, out64, 0xFFFFFFFFu);
            put(rt, out64 + 4u, 0xFFFFFFFFu);
            put(rt, out32, 0u);
        }
        call(rt, ctx, 0x08932448u, {context});
        give(ctx, mode);
    };
    const auto tail_pair = [&]() {
        if (signed_of(mode) < 2) {
            mode = 1u;
            put(rt, out32, 0xFFFFFFFFu);
        } else {
            const u32 second = checked_holder_505(rt, ctx, args + 4u, 0x08C98EFCu);
            const u32 value = call_virtual(rt, ctx, second, 0x3Cu, {second});
            mode = 2u;
            put(rt, out32, value);
        }
    };

    u32 object = reload();
    bool direct = is_a(object, 0x08A5D70Cu);
    if (!direct) direct = is_a(reload(), 0x08A82A5Cu);
    if (direct) {
        object = reload();
        const GuestResult pair = call_full(rt, ctx, word(rt, word(rt, object) + 0x50u), {object});
        put(rt, out64, pair.v0);
        put(rt, out64 + 4u, pair.v1);
        tail_pair();
        finish();
        return;
    }
    bool indexed = is_a(reload(), 0x08A85448u);
    if (!indexed) indexed = is_a(reload(), 0x08A5F374u);
    if (indexed) {
        object = reload();
        const u32 index = call_virtual(rt, ctx, object, 0x3Cu, {object});
        if (signed_of(index) < 0 || !(signed_of(index) < signed_of(word(rt, owner)))) {
            put(rt, out64, 0xFFFFFFFFu);
            put(rt, out64 + 4u, 0xFFFFFFFFu);
            mode = 2u;
            put(rt, out32, 0xFFFFFFFFu);
            finish();
            return;
        }
        const u32 buffer = frame.at(4u);
        call(rt, ctx, 0x0893119Cu, {index, buffer, 0x100u});
        const GuestResult pair = call_full(rt, ctx, 0x08930170u, {buffer});
        put(rt, out64, pair.v0);
        put(rt, out64 + 4u, pair.v1);
        tail_pair();
        finish();
        return;
    }
    object = reload();
    mode = 0u;
    const u32 type = call(rt, ctx, 0x08854634u, {});
    if (call(rt, ctx, 0x08A76F20u, {object, type}) != 0u) {
        const u32 holder = frame.at(0u);
        call(rt, ctx, 0x088547C4u, {holder, args});
        const u32 inner = checked_holder_505(rt, ctx, holder, 0x08C98F58u);
        const u32 resolved = call(rt, ctx, 0x08854678u, {inner});
        call(rt, ctx, guest::holder_destroy, {holder});
        const GuestResult pair = call_full(rt, ctx, 0x088A5EE0u, {resolved});
        put(rt, out64, pair.v0);
        put(rt, out64 + 4u, pair.v1);
        mode = 1u;
        const u32 extra = call(rt, ctx, 0x088A6164u, {resolved});
        put(rt, out32, extra);
    }
    finish();
}

// Script native (result holder a0, argc a2, argv a3): with arguments, parses a key with 0x0881BF5C(owner, argc, argv,
// &key, &extra) where owner comes from 0x0881BD98/0x0881B068. A key of (-1, -1) makes the result a false boolean
// (0x08A97A6C), otherwise the entry 0x0881AEC8 finds for the key (a2, a3, t0) becomes the value (0x08857EE4).
void func_0881E7D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 argc = argument(ctx, 2);
    const u32 argv = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (signed_of(argc) <= 0) return;
    const u32 owner_slot = frame.at(8u);
    call(rt, ctx, 0x0881BD98u, {owner_slot});
    const u32 owner = call(rt, ctx, 0x0881B068u, {checked_holder_505(rt, ctx, owner_slot, 0x08C98F48u)});
    call(rt, ctx, guest::holder_destroy, {owner_slot});
    call(rt, ctx, 0x0881BF5Cu, {owner, argc, argv, frame.at(0x10u), frame.at(0xCu)});
    const u32 key_low = word(rt, frame.at(0x10u));
    const u32 key_high = word(rt, frame.at(0x14u));
    const u32 extra = word(rt, frame.at(0xCu));
    if (key_low == 0xFFFFFFFFu && key_high == 0xFFFFFFFFu) {
        const u32 slot = frame.at(4u);
        call(rt, ctx, guest::new_bool_object, {slot, 0u});
        move_holder_505(rt, ctx, result, slot);
        return;
    }
    const u32 entry = call(rt, ctx, 0x0881AEC8u, {owner, key_low, key_high, extra});
    call(rt, ctx, 0x08857EE4u, {frame.at(0u), entry, 0u});
    move_holder_505(rt, ctx, result, frame.at(0u));
}

// Binary search of `count` (a2) entries from offset a1 in the table at base (a0) with entry stride a3: asks
// compare(base, offset) where offset = start + (count / 2) * stride (signed 64-bit multiply, low word); zero returns
// that offset, negative halves the count, positive moves the start up to it. Returns the start when nothing is left.
void func_0881FB90(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 stride = argument(ctx, 3);
    const u32 compare = argument(ctx, 4);
    u32 start = argument(ctx, 1);
    u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    for (;;) {
        const u32 half = count >> 1;
        if (half == 0u) break;
        const s64 product = static_cast<s64>(static_cast<s32>(half)) * static_cast<s32>(stride);
        const u32 offset = start + static_cast<u32>(product);
        const s32 answer = signed_of(call(rt, ctx, compare, {base, offset}));
        if (answer == 0) {
            start = offset;
            break;
        }
        if (answer < 0) {
            count = half;
            continue;
        }
        count -= half;
        start = offset;
    }
    give(ctx, start);
}

// Searches the 16-word table at 0x08CE2ACC (0x08CE2AD0) for the float argument f12 with comparator 0x0881FB5C; returns the
// found index.
void func_0881FC44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(8u), bits_of(float_argument(ctx, 0)));
    call(rt, ctx, 0x0881FB90u, {frame.at(0u), word(rt, 0x08CE2ACCu), word(rt, 0x08CE2AD0u), 0x10u, 0x0881FB5Cu});
}

} // namespace st_08818F28
} // namespace gt::game

GT_DECOMP_NESTED(0x0881A8C0u, gt::game::st_08818F28::func_0881A8C0, gt::ReturnKind::Word);
GT_DECOMP(0x0881A968u, gt::game::st_08818F28::func_0881A968, gt::ReturnKind::Word);
GT_DECOMP(0x0881AB64u, gt::game::st_08818F28::func_0881AB64, gt::ReturnKind::Word);
GT_DECOMP(0x0881AD9Cu, gt::game::st_08818F28::func_0881AD9C, gt::ReturnKind::Word);
GT_DECOMP(0x0881AFA0u, gt::game::st_08818F28::func_0881AFA0, gt::ReturnKind::Word);
GT_DECOMP(0x0881BF5Cu, gt::game::st_08818F28::func_0881BF5C, gt::ReturnKind::Word);
GT_DECOMP(0x0881E7D0u, gt::game::st_08818F28::func_0881E7D0, gt::ReturnKind::Void);
GT_DECOMP(0x0881FB90u, gt::game::st_08818F28::func_0881FB90, gt::ReturnKind::Word);
GT_DECOMP(0x0881FC44u, gt::game::st_08818F28::func_0881FC44, gt::ReturnKind::Word);
