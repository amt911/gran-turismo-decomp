// Structured rewrites of functions from 089AC618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AC618 {

using namespace gt::game::structured;

// Emits a grid of vertices through 0x089AC2A8(emitter, record, vertices + 16 * k, descriptor; x, y): `columns` and `rows` are
// float arrays (begin at +0, end at +4). Each row (y * rows[r], then a closing row at y) runs over each column (x * columns[j],
// then a closing column at x), updating the record on the stack before each call.
void func_089ACCA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 emitter = argument(ctx, 0);
    const u32 columns = argument(ctx, 1);
    const u32 rows = argument(ctx, 2);
    const u32 vertices = argument(ctx, 3);
    const u32 descriptor = argument(ctx, 4);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = frame.at(0u);
    put(rt, frame.at(0x18u), rows);
    const s32 column_count = signed_of(word(rt, columns + 4u) - word(rt, columns)) >> 2;
    const s32 row_count = signed_of(word(rt, rows + 4u) - word(rt, rows)) >> 2;
    put(rt, frame.at(0x14u), static_cast<u32>(row_count));
    put(rt, record, 0u);
    put(rt, frame.at(0x10u), static_cast<u32>(column_count + 1));
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 4u, 0u);
    const auto emit_row = [&](u32 first_vertex) {
        u32 column = 0u;
        if (column_count > 0) {
            for (; column != static_cast<u32>(column_count); ++column) {
                const u32 values = word(rt, columns);
                const u32 base = word(rt, vertices);
                put_float(rt, record + 8u, psp_mul(x, float_at(rt, values + column * 4u)));
                call(rt, ctx, 0x089AC2A8u, {emitter, record, base + (first_vertex + column) * 16u, descriptor}, {x, y});
                put_float(rt, record, float_at(rt, record + 8u));
            }
        }
        const u32 base = word(rt, vertices);
        put_float(rt, record + 8u, x);
        call(rt, ctx, 0x089AC2A8u, {emitter, record, base + (column + first_vertex) * 16u, descriptor}, {x, y});
    };
    u32 row = 0u;
    if (row_count > 0) {
        do {
            const u32 values = word(rt, word(rt, frame.at(0x18u)));
            const float value = float_at(rt, values + row * 4u);
            put(rt, record, 0u);
            put_float(rt, record + 0xCu, psp_mul(y, value));
            emit_row(row * word(rt, frame.at(0x10u)));
            ++row;
            put_float(rt, record + 4u, float_at(rt, record + 0xCu));
        } while (word(rt, frame.at(0x14u)) != row);
    }
    const u32 first_vertex = row * word(rt, frame.at(0x10u));
    put_float(rt, record + 0xCu, y);
    put(rt, record, 0u);
    emit_row(first_vertex);
}

// Builds and installs self's fields +0xB8, +0xBC and +0xC0 from guest factories, then calls 0x089AF5E8(self, 1) and
// 0x08BFA998(self + 0x12C, 10); the temporaries are destroyed in turn. v0 is the last destroy's.
void func_089AF6A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 a = frame.at(0x14u);
    const u32 t = frame.at(0xCu);
    const u32 r = frame.at(0x10u);
    const u32 b = frame.at(0x18u);
    const u32 c = frame.at(0x1Cu);
    const u32 n1 = frame.at(8u);
    const u32 n2 = frame.at(4u);
    const u32 field_b8 = self + 0xB8u;

    call(rt, ctx, 0x089C9C34u, {a});
    const u32 handle = word(rt, a);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA518Cu});
    call(rt, ctx, 0x08B85EB8u, {t, 0x08CA51DCu, frame.at(1u)});
    call(rt, ctx, 0x089C5D04u, {r, handle, t});
    if (field_b8 != r) call(rt, ctx, 0x08A5BAD8u, {field_b8, word(rt, r)});
    call(rt, ctx, 0x08A5B9ECu, {r});
    {
        const u32 block = word(rt, t);
        if (block - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }

    call(rt, ctx, 0x089A5CF0u, {b});
    const u32 owner = word(rt, self + 0xB8u);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50D4u});
    call(rt, ctx, 0x08A69B3Cu, {n1, 0x08CA51ECu});
    call(rt, ctx, 0x08A7BFD0u, {owner, b, n1});
    call(rt, ctx, 0x08A69D68u, {n1});

    put(rt, self + 0xBCu, word(rt, b));
    call(rt, ctx, 0x089E2350u, {c});
    const u32 target = word(rt, b);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
    call(rt, ctx, 0x08A69B3Cu, {n2, 0x08CA51F8u});
    call(rt, ctx, 0x08A7BFD0u, {target, c, n2});
    call(rt, ctx, 0x08A69D68u, {n2});

    const u32 holder = word(rt, c);
    if (holder != 0u) {
        put(rt, self + 0xC0u, holder);
    } else {
        const u32 source = word(rt, b);
        if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5170u});
        put(rt, self + 0xC0u, word(rt, source + 0xF4u));
    }

    call(rt, ctx, 0x089AF5E8u, {self, 1u});
    call(rt, ctx, 0x08BFA998u, {self + 0x12Cu, 0xAu});
    call(rt, ctx, 0x08A5B9ECu, {c});
    call(rt, ctx, 0x08A5B9ECu, {b});
    call(rt, ctx, 0x08A5B9ECu, {a});
}

} // namespace st_089AC618
} // namespace gt::game

GT_DECOMP(0x089ACCA0u, gt::game::st_089AC618::func_089ACCA0, gt::ReturnKind::Void);
GT_DECOMP(0x089AF6A0u, gt::game::st_089AC618::func_089AF6A0, gt::ReturnKind::Word);
