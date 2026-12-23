// Structured rewrites of functions from 088819D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088819D0 {

using namespace gt::game::structured;

// While bit 2 of self+0x16EC is set, 0x0886B120 and 0x0886BAEC on the second argument must both return 0, which clears the bit.
// Returns 1 when nothing blocked and the word at self+0x16F0 is not negative, else 0.
void func_088819D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (bit_field(word(rt, self + 0x16ECu), 2u, 1u) != 0u) {
        if (call(rt, ctx, 0x0886B120u, {owner}) != 0u || call(rt, ctx, 0x0886BAECu, {owner}) != 0u) {
            give(ctx, 0u);
            return;
        }
        put(rt, self + 0x16ECu, with_bit_field(word(rt, self + 0x16ECu), 0u, 2u, 1u));
    }
    give(ctx, s32_at(rt, self + 0x16F0u) >= 0 ? 1u : 0u);
}

// Converts the second argument with 0x0888195C and passes it, with the low byte of the third, on to 0x08881D40 for the same object.
void func_08881D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    u32 converted;
    {
        GuestFrame frame(ctx, 0x10u);
        converted = call(rt, ctx, 0x0888195Cu, {argument(ctx, 1)});
    }
    tail_call(ctx, 0x08881D40u, {self, converted, flag});
}

// Returns what the virtual at +0x20 of the object at (self+0xC)+0x4C answers (second argument 0), or 0 when there is no object.
void func_08881FF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, word(rt, self + 0xCu) + 0x4Cu);
    u32 result = 0u;
    if (object != 0u) result = call_virtual(rt, ctx, object, 0x20u, {object, 0u});
    give(ctx, result);
}

// (state, context, holder): fills the holder's free 38-byte record at state+0x1710 with an id per name of the table at 0x08C8994C,
// then applies each non-negative id of the first record: entry 0 goes to 0x08B4E9D4(context), 1 and 2 set state+0x16E4, 2..5 set angles.
void func_08882030(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (holder == 0u) return;
    const u32 object = call(rt, ctx, 0x0886F8D4u, {holder});
    if (object == 0u) return;

    u32 names[7];
    for (u32 i = 0u; i < 7u; ++i) names[i] = word(rt, 0x08C8994Cu + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(rt, frame.at(i * 4u), names[i]);
    // The name walk below can run past the seven names into the prologue's saved registers (s0-s6, ra), so they are stored too.
    for (u32 i = 0u; i < 7u; ++i) put(rt, frame.at(0x20u + i * 4u), argument(ctx, 12u + i));
    put(rt, frame.at(0x3Cu), argument(ctx, 27u));

    const u32 kind = call(rt, ctx, 0x0886F8DCu, {holder, names[0], names[1], names[3], names[4], names[5], names[6]});
    const u32 ids = state + 0x1710u + kind * 38u + 0xCu;
    if (u8_at(rt, ids) == 0u) {
        const u32 record = state + 0x1710u + call(rt, ctx, 0x0886F8DCu, {holder}) * 38u;
        if (u8_at(rt, record + 0xCu) == 0u) {
            put8(rt, record + 0xCu, 1u);
            u32 lookup = 0u;  // the object's slot that turns a name into an id
            if (signed_of(call_virtual(rt, ctx, object, 0x40u, {object})) > 0) {
                lookup = 0x54u;
            } else if (signed_of(call_virtual(rt, ctx, object, 0x44u, {object})) > 0) {
                lookup = 0x60u;
            }
            if (lookup != 0u) {
                u32 out = record + 0xCu;
                for (u32 offset = 0u; offset != 0x48u; offset += 4u) {
                    const u32 name = word(rt, frame.at(offset));
                    if (name == 0u || s8_at(rt, name) == 0) break;
                    put16(rt, out + 2u, call_virtual(rt, ctx, object, lookup, {object, name}));
                    out += 2u;
                }
            }
        }
    }

    for (u32 index = 0u; index < 7u; ++index) {
        const u32 entry = ids + 2u + index * 2u;
        const s32 id = s16_at(rt, entry);
        if (id < 0) continue;
        const u32 first = call_virtual(rt, ctx, object, 0x94u, {object, static_cast<u32>(id)});
        const u32 values = call_virtual(rt, ctx, object, 0xC4u, {object, 0u, static_cast<u32>(s16_at(rt, entry))});
        if (index >= 6u) continue;
        if (index == 0u) {
            call(rt, ctx, 0x08B4E9D4u, {context, first});
        } else if (index == 1u) {
            put(rt, state + 0x16E4u, word(rt, context + 0x30u));
        } else {
            if (index == 2u) put(rt, state + 0x16E4u, word(rt, values + 4u));
            const float radians_per_degree = float_of(0x3C8EFA35u);
            const u32 angles = state + index * 0x24u;
            put(rt, state + 0x16E0u, word(rt, state + 0x16E0u) | 8u);
            put_float(rt, angles + 0x1018u, float_at(rt, values) * radians_per_degree);
            const float second_angle = float_at(rt, values + 4u);
            put(rt, angles + 0x101Cu, 0u);
            put_float(rt, angles + 0x1020u, second_angle * radians_per_degree);
        }
    }
    give(ctx, 7u);
}

// (out, unused, plane): builds a 4x4 frame of the plane (a, b, c, d) at `out`: two normalised directions taken from the matrix
// with rows (1, -a/b, 0, 0), (0, -c/b, 1, 0), (0, -d/b, 0, 1), their cross product and the matrix's translation.
void func_08882E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 plane = argument(ctx, 2);
    GuestFrame frame(ctx, 0xC0u);
    const u32 point = frame.at(0x0u), along_x = frame.at(0x10u), along_z = frame.at(0x20u);
    const u32 normal = frame.at(0x40u), matrix = frame.at(0x50u);

    const float b = float_at(rt, plane + 0x4u);
    const float x_slope = -float_at(rt, plane) / b;
    const float z_slope = -float_at(rt, plane + 0x8u) / b;
    const float height = -float_at(rt, plane + 0xCu) / b;
    for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(rt, matrix + offset, 0u);
    put_float(rt, matrix, 1.0f);
    put_float(rt, matrix + 0x4u, x_slope);
    put_float(rt, matrix + 0x24u, z_slope);
    put_float(rt, matrix + 0x28u, 1.0f);
    put_float(rt, matrix + 0x34u, height);
    put_float(rt, matrix + 0x3Cu, 1.0f);
    call(rt, ctx, 0x08B4E9D4u, {matrix, argument(ctx, 1)});

    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, point + offset, word(rt, matrix + 0x30u + offset));
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, along_x + offset, word(rt, plane + offset));
    put(rt, along_x + 0xCu, 0u);
    const float x_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {along_x}));
    call(rt, ctx, 0x08B4A6A0u, {along_x}, {1.0f / x_length});

    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, along_z + offset, word(rt, matrix + 0x20u + offset));
    const float z_length = std::sqrt(call_float(rt, ctx, 0x08B4A744u, {along_z}));
    call(rt, ctx, 0x08B4A6A0u, {along_z}, {1.0f / z_length});
    call(rt, ctx, 0x08B4A82Cu, {normal, along_x, along_z});

    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, out + offset, word(rt, normal + offset));
    put(rt, out + 0x3Cu, word(rt, point + 0xCu));
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, out + 0x10u + offset, word(rt, along_x + offset));
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(rt, out + 0x20u + offset, word(rt, along_z + offset));
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) put(rt, out + 0x30u + offset, word(rt, point + offset));
    put(rt, out + 0xCu, 0u);
}

// (self, holder): after 0x08B4E648, a non-null holder of kind 3 (0x0886F8C4) goes on to 0x0888329C(self, holder, holder),
// any other kind to 0x08882030(self, self, holder).
void func_08883AE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    u32 kind;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B4E648u, {self, holder});
        if (holder == 0u) return;
        call(rt, ctx, 0x0886F8CCu, {holder});
        call(rt, ctx, 0x0886F8E4u, {holder});
        const u32 index = call(rt, ctx, 0x0886F8DCu, {holder});
        kind = call(rt, ctx, 0x0886F8C4u, {holder, index});
    }
    if (kind == 3u) {
        tail_call(ctx, 0x0888329Cu, {self, holder, holder});
    } else {
        tail_call(ctx, 0x08882030u, {self, self, holder});
    }
}

// (self, owner, name, flag): once only (self+0x16F4), looks `name` up in the owner's handler, creates the 0x48-byte item object
// as the shared pointer at self+0x4C/+0x50 and tells the handler. Returns self+0x16F4, or 0 when nothing was started.
void func_08883E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    u32 name = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    if (word(rt, self + 0x16F4u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 text = frame.at(0x10u);
    call(rt, ctx, 0x08B7C830u, {text, name, 8u});
    put8(rt, frame.at(0x18u), 0u);
    u32 width = 0u;
    if (call(rt, ctx, 0x08B7B8C4u, {text, 0x08CA0634u}) == 0u) {
        call(rt, ctx, 0x08B7BB6Cu, {text, name + 8u});
        width = call(rt, ctx, 0x08B77BFCu, {text});
        name = call(rt, ctx, 0x0886C638u, {owner, width});
    }
    if (name == 0u || s8_at(rt, name) == 0) {
        give(ctx, 0u);
        return;
    }
    const u32 handler = call(rt, ctx, 0x0886B080u, {owner});
    const s32 index = signed_of(call_virtual(rt, ctx, handler, 0x18u, {handler, name}));
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 item = call_virtual(rt, ctx, handler, 0x28u, {handler, static_cast<u32>(index)});
    if (item == 0u) {
        call_virtual(rt, ctx, handler, 0x24u, {handler, static_cast<u32>(index)});
        give(ctx, 0u);
        return;
    }
    put(rt, self + 0x16F0u, static_cast<u32>(index));
    call_virtual(rt, ctx, handler, 0x2Cu, {handler, static_cast<u32>(index), 0u});
    const u32 first = call_virtual(rt, ctx, handler, 0x20u, {handler, word(rt, self + 0x16F0u), 0u});
    const u32 second = call_virtual(rt, ctx, handler, 0x20u, {handler, word(rt, self + 0x16F0u), 1u});

    const u32 memory = call(rt, ctx, 0x08B62344u, {0x48u});
    call(rt, ctx, 0x0889F1DCu, {memory, item, first, second, flag, 1u});
    put(rt, frame.at(0x0u), memory);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control, 0x08CBF458u);
    put(rt, control + 0x4u, 1u);
    put(rt, control + 0xCu, memory);
    put(rt, control + 0x8u, 1u);
    put(rt, frame.at(0x4u), control);
    call(rt, ctx, 0x08B8E380u, {frame.at(0x4u), memory, memory, 1u});

    // Swap the new pointer into self+0x4C/+0x50 and release the old one.
    const u32 old_object = word(rt, self + 0x4Cu);
    const u32 new_object = word(rt, frame.at(0x0u));
    const u32 old_block = word(rt, self + 0x50u);
    const u32 new_block = word(rt, frame.at(0x4u));
    put(rt, frame.at(0x0u), old_object);
    put(rt, self + 0x50u, new_block);
    put(rt, self + 0x4Cu, new_object);
    put(rt, frame.at(0x4u), old_block);
    release_block(rt, ctx, old_block);

    put(rt, frame.at(0x8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x0889E258u, {word(rt, self + 0x4Cu), frame.at(0x8u)});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    put(rt, self + 0x16F4u, 1u);

    const u32 table = word(rt, handler);
    const u32 current = word(rt, self + 0x16F0u);
    const u32 notify = word(rt, table + 0x30u);
    give(ctx, table);
    const u32 label = call(rt, ctx, 0x0886C31Cu, {owner, width});
    call(rt, ctx, notify, {handler, current, label});
    const u32 started = word(rt, self + 0x16F4u);
    if (started == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x0886BC14u, {owner});
    const u32 flags = word(rt, self + 0x16ECu);
    const u32 result = word(rt, self + 0x16F4u);
    put(rt, self + 0x16ECu, flags | 4u);
    give(ctx, result);
}

// Resets the object: its two sub-blocks, the flags at +0x16EC, sixteen 38-byte records at +0x171C (ids -1) and four slots.
void func_08884314(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 block = self + 0x130u;
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    call(rt, ctx, 0x088A0BD8u, {self + 0x54u, block, 0u}, {0.0f});
    call(rt, ctx, 0x0889FBA0u, {block});
    call(rt, ctx, 0x0889FBA0u, {self + 0xC08u});

    const u32 flags = word(rt, self + 0x16ECu);
    put_float(rt, self + 0x16E8u, 1.0f);
    put(rt, self + 0x16ECu, with_bit_field(flags, 0u, 0u, 2u) | 4u);
    put(rt, self + 0x16F0u, 0xFFFFFFFFu);
    put(rt, self + 0x16E0u, 0u);
    put(rt, self + 0x16E4u, 0u);
    put(rt, self + 0x16F4u, 0u);
    put(rt, self + 0x16F8u, 0u);

    for (u32 row = 0u; row < 16u; ++row) {
        const u32 record = self + 0x171Cu + row * 38u;
        put8(rt, record, 0u);
        for (u32 i = 0u; i < 18u; ++i) put16(rt, record + 2u + i * 2u, 0xFFFFu);
    }
    for (u32 i = 0u; i < 3u; ++i) put(rt, self + 0x40u + i * 4u, 0u);
    for (u32 i = 0u; i < 4u; ++i) {
        put8(rt, self + 0xDC4u + i * 0xB8u, 1u);
        put(rt, self + 0x16FCu + i * 4u, 0u);
        put(rt, self + 0x170Cu + i * 4u, 0u);
    }
    give(ctx, self + 4u * 0xB8u);
}

// (self, step): advances the time at +0x15C (wrapped by 0x08B6728C with the rate at +0x160), keeps the step, the fraction and the
// milliseconds, and when there is an object at +0x44 goes on to 0x08AF8214 for it.
void func_08884C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float step = float_argument(ctx, 0);
    u32 object;
    {
        GuestFrame frame(ctx, 0x20u);
        const float sum = float_at(rt, self + 0x15Cu) + step;
        const float rate = float_at(rt, self + 0x160u);
        put_float(rt, self + 0x15Cu, sum);
        const float time = call_float(rt, ctx, 0x08B6728Cu, {self}, {sum, rate});
        const float scale = 1.0f / rate;
        put_float(rt, self + 0x15Cu, time);
        object = word(rt, self + 0x44u);
        put_float(rt, self + 0x168u, step);
        put_float(rt, self + 0x164u, psp_mul(time, scale));
    }
    if (object == 0u) return;
    const u32 milliseconds = word(rt, self + 0x16Cu) + static_cast<u32>(gt::trunc_word(step * 1000.0f));
    put(rt, self + 0x16Cu, milliseconds);
    give(ctx, milliseconds);
    tail_call(ctx, 0x08AF8214u, {word(rt, object), object, self});
}

// Clears +0x15C and +0x164; when the members at +0x40 and +0x44 are both set, goes on to 0x08AF80BC(first, 0, second).
void func_08884D38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = word(rt, self + 0x40u);
    put(rt, self + 0x15Cu, 0u);
    put(rt, self + 0x164u, 0u);
    if (member == 0u) return;
    const u32 object = word(rt, self + 0x44u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08AF80BCu, {member, 0u, object});
}

// (self, value): puts the low 12 bits of `value` into the word at +0x78 and, with an object at +0x44, passes them sign-extended
// to 0x08AF8FF0. Returns the new word.
void func_08884EB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 packed = with_bit_field(word(rt, self + 0x78u), argument(ctx, 1), 0u, 12u);
    const u32 object = word(rt, self + 0x44u);
    put(rt, self + 0x78u, packed);
    give(ctx, packed);
    if (object != 0u) tail_call(ctx, 0x08AF8FF0u, {object, static_cast<u32>(signed_of(packed << 20u) >> 20), object});
}

// Looks through the entries of resource 0x1F4 of the archive at +0x40 for the one named like the string at +0x188 and keeps
// it at +0x18C. Returns 0 (untouched v0 without an archive).
void func_0888531C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 archive = word(rt, self + 0x40u);
    if (archive == 0u) return;
    const u32 wanted = self + 0x188u;
    if (word(rt, word(rt, wanted) - 0xCu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 header = call(rt, ctx, 0x08AF8C54u, {archive, 0x1F4u});
    if (header == 0u) return;
    if (s16_at(rt, header + 0x6u) != 0) {
        u32 index = 0u;
        do {
            const u32 node = call(rt, ctx, 0x08AF8C54u, {word(rt, self + 0x40u), word(rt, header + 0x8u + index * 4u)});
            ++index;
            if (node != 0u && call(rt, ctx, 0x08B7B8C4u, {word(rt, node), word(rt, wanted)}) == 0u) {
                put(rt, self + 0x18Cu, node);
                break;
            }
        } while (index < static_cast<u32>(s16_at(rt, header + 0x6u)));
    }
    give(ctx, 0u);
}

} // namespace st_088819D0
} // namespace gt::game

GT_DECOMP(0x088819D0u, gt::game::st_088819D0::func_088819D0, gt::ReturnKind::Word);
GT_DECOMP(0x08881D84u, gt::game::st_088819D0::func_08881D84, gt::ReturnKind::Word);
GT_DECOMP(0x08881FF0u, gt::game::st_088819D0::func_08881FF0, gt::ReturnKind::Word);
GT_DECOMP(0x08882030u, gt::game::st_088819D0::func_08882030, gt::ReturnKind::Word);
GT_DECOMP(0x08882E34u, gt::game::st_088819D0::func_08882E34, gt::ReturnKind::Word);
GT_DECOMP(0x08883AE0u, gt::game::st_088819D0::func_08883AE0, gt::ReturnKind::Word);
GT_DECOMP(0x08883E74u, gt::game::st_088819D0::func_08883E74, gt::ReturnKind::Word);
GT_DECOMP(0x08884314u, gt::game::st_088819D0::func_08884314, gt::ReturnKind::Word);
GT_DECOMP(0x08884C80u, gt::game::st_088819D0::func_08884C80, gt::ReturnKind::Word);
GT_DECOMP(0x08884D38u, gt::game::st_088819D0::func_08884D38, gt::ReturnKind::Word);
GT_DECOMP(0x08884EB4u, gt::game::st_088819D0::func_08884EB4, gt::ReturnKind::Word);
GT_DECOMP(0x0888531Cu, gt::game::st_088819D0::func_0888531C, gt::ReturnKind::Word);
