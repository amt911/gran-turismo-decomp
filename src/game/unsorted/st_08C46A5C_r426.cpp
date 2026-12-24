// Structured rewrites of functions from 08C46A5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C46A5C_r426 {

using namespace gt::game::structured;

// out[k] = sum_j v[j] * m[4*j + k] for a 4-float vector v and 4x4 row-major matrix m (the products are psp_mul, and a
// +0.0f on the first term normalises -0.0); out == v reads all of v first and stores k = 0, 1, 3, 2, leaving v0/v1 = out[0]/out[1].
// Otherwise each out[k] is stored right after its sum. In the out == v arm v1 and v0 hold the bits of out[1] and out[0].
void func_08C46A5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), matrix = argument(ctx, 1), vector = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (out == vector) {
        const float c0 = float_at(rt, vector), c1 = float_at(rt, vector + 4u);
        const float c2 = float_at(rt, vector + 8u), c3 = float_at(rt, vector + 0xCu);
        float r[4];
        for (u32 k = 0u; k < 4u; ++k) {
            const float a = psp_mul(c0, float_at(rt, matrix + 4u * k));
            const float b = psp_mul(c1, float_at(rt, matrix + 0x10u + 4u * k));
            const float c = psp_mul(c2, float_at(rt, matrix + 0x20u + 4u * k));
            const float d = psp_mul(c3, float_at(rt, matrix + 0x30u + 4u * k));
            r[k] = (((a + 0.0f) + b) + c) + d;
        }
        put(rt, out, bits_of(r[0]));
        put(rt, out + 4u, bits_of(r[1]));
        put(rt, out + 0xCu, bits_of(r[3]));
        put(rt, out + 8u, bits_of(r[2]));
        give_pair(ctx, bits_of(r[0]), bits_of(r[1]));
        return;
    }
    for (u32 k = 0u; k < 4u; ++k) {
        const float a = psp_mul(float_at(rt, vector), float_at(rt, matrix + 4u * k));
        const float b = psp_mul(float_at(rt, vector + 4u), float_at(rt, matrix + 0x10u + 4u * k));
        const float c = psp_mul(float_at(rt, vector + 8u), float_at(rt, matrix + 0x20u + 4u * k));
        const float d = psp_mul(float_at(rt, vector + 0xCu), float_at(rt, matrix + 0x30u + 4u * k));
        put_float(rt, out + 4u * k, (((a + 0.0f) + b) + c) + d);
    }
}

// Erases the 4-byte element at a1 from the list whose end pointer is at a0 + 4: memmoves [a1 + 4, end) down over a1 when
// needed, shrinks the end by 4 and returns a1.
void func_08C47150(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), element = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(rt, list + 4u);
    if (end != next) call(rt, ctx, guest::memmove, {element, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    give(ctx, element);
}

// Same list erase step as 08C47150: moves [a1 + 4, end) over a1 when the end pointer at a0 + 4 differs, shrinks the end
// by 4 and returns a1.
void func_08C471AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), element = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = element + 4u;
    const u32 end = word(rt, list + 4u);
    if (end != next) call(rt, ctx, guest::memmove, {element, next, end - next});
    put(rt, list + 4u, word(rt, list + 4u) - 4u);
    give(ctx, element);
}

// Partial sort of halfword indices, smallest key first: makes a heap of [first, middle), lets each smaller element of [middle, last)
// replace its top, then sorts it with 0x08C49480. The fourth argument is the comparer {column, table}.
void func_08C49524(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    const u32 comparer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const s32 count = signed_of(middle - first) >> 1;
    const u32 column = word(rt, comparer);
    const u32 table = word(rt, comparer + 4u);
    put(rt, frame.at(0x20u), last);
    put(rt, frame.at(0xCu), table);
    put(rt, frame.at(0x8u), column);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        u32 cursor = first + static_cast<u32>(parent) * 2u;
        for (s32 hole = parent; hole >= 0; --hole, cursor -= 2u) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            call(rt, ctx, 0x08C4935Cu, {first, static_cast<u32>(hole), static_cast<u32>(count), value, frame.at(0x8u)});
        }
    }
    for (u32 cursor = middle; cursor < last; cursor += 2u) {
        const s32 index = s16_at(rt, cursor);
        const s32 head = s16_at(rt, first);
        const u32 rows = word(rt, table);
        const float key = float_at(rt, rows + static_cast<u32>(index) * 240u + column * 4u + 0x98u);
        const float head_key = float_at(rt, rows + static_cast<u32>(head) * 240u + column * 4u + 0x98u);
        if (key < head_key) {
            const u32 value = static_cast<u32>(s16_at(rt, cursor));
            put(rt, frame.at(4u), table);
            put(rt, frame.at(0u), column);
            put16(rt, cursor, static_cast<u32>(head));
            call(rt, ctx, 0x08C4935Cu, {first, 0u, static_cast<u32>(count), value, frame.at(0u)});
        }
    }
    put(rt, frame.at(0x10u), column);
    put(rt, frame.at(0x14u), table);
    call(rt, ctx, 0x08C49480u, {first, middle, frame.at(0x10u)});
}

// Finds the string `*key_ref` in the tree of the map (header at map+4, root at map+8; node string at +0x10, children at +8 and
// +0xC). Returns the node with that string or the last one not below it; the header when the key is below it or there is none.
void func_08C4E950(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0), key_ref = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = map + 4u;
    u32 found = header;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            put(rt, frame.at(4u), node_length);
            put(rt, frame.at(0u), key_length);
            s32 order = signed_of(node_length - key_length);
            const u32 compared = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(rt, key_ref);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 node_length = word(rt, word(rt, found + 0x10u) - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        put(rt, frame.at(0u), key_length);
        put(rt, frame.at(4u), node_length);
        s32 order = signed_of(key_length - node_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    give(ctx, result);
}

// (a0 = this, a1 = a signed byte): the object at +0x7C holds a 256-byte table at +0x1D and a flag at +0x1C (0 empty, 1 built,
// 2 mismatch). An empty table is filled 0..255, built by the virtual at +0x1C, compared with guest::memcmp, then the virtual
// at +0x18 is called with the byte; a built one reads the table entry. v0 = the sign-extended answer, or what 0x08B5A9FC leaves
// when there is no object.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        call(rt, ctx, 0x08B5A9FCu, {self, byte});
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(static_cast<s32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu)))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(0u) + i, i);
    const u32 table = object + 0x1Du;
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    const u32 mismatch = call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u});
    if (mismatch != 0u) put8(rt, object + 0x1Cu, 2u);
    call_pointer(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, byte});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s8>(given(ctx)))));
}

} // namespace st_08C46A5C_r426
} // namespace gt::game

GT_DECOMP(0x08C46A5Cu, gt::game::st_08C46A5C_r426::func_08C46A5C, gt::ReturnKind::Void);
GT_DECOMP(0x08C47150u, gt::game::st_08C46A5C_r426::func_08C47150, gt::ReturnKind::Word);
GT_DECOMP(0x08C471ACu, gt::game::st_08C46A5C_r426::func_08C471AC, gt::ReturnKind::Word);
GT_DECOMP(0x08C49524u, gt::game::st_08C46A5C_r426::func_08C49524, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E950u, gt::game::st_08C46A5C_r426::func_08C4E950, gt::ReturnKind::Word);
GT_DECOMP(0x08C5477Cu, gt::game::st_08C46A5C_r426::func_08C5477C, gt::ReturnKind::Word);
