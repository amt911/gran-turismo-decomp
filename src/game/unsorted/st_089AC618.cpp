// Structured rewrites of functions from 089AC618 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Emits a grid of vertices through 0x089AC2A8(emitter, record, vertices + 16 * k, descriptor; x, y): `columns` and `rows` are
// float arrays (begin at +0, end at +4). Each row (y * rows[r], then a closing row at y) runs over each column (x * columns[j],
// then a closing column at x), updating the record on the stack before each call.
GT_FUNCTION(0x089ACCA0u, draw_gradient_quad_grid, Void,
            (Game &game, Ptr<Object_08809BB0_1> emitter, Ptr<Object_089ACCA0_1> columns, Ptr<Object_089ACCA0_1> rows, Ptr<Object_089ACCA0_3> vertices, u32 descriptor, float x, float y)) {
    GT_FRAME(0x60u);
    const u32 record = frame.at(0u);
    put(game, frame.at(0x18u), rows);
    const s32 column_count = signed_of(columns->end - columns->begin) >> 2;
    const s32 row_count = signed_of(rows->end - rows->begin) >> 2;
    put(game, frame.at(0x14u), static_cast<u32>(row_count));
    put(game, record, 0u);
    put(game, frame.at(0x10u), static_cast<u32>(column_count + 1));
    put(game, record + 8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 4u, 0u);
    const auto emit_row = [&](u32 first_vertex) {
        u32 column = 0u;
        if (column_count > 0) {
            for (; column != static_cast<u32>(column_count); ++column) {
                const Ptr<Object_08984824_answer> values = columns->begin;
                const u32 base = vertices->f0;
                put_float(game, record + 8u, psp_mul(x, values->f0[column]));
                draw_gradient_quad(game, emitter, record, base + (first_vertex + column) * 16u, descriptor, x, y);
                put_float(game, record, float_at(game, record + 8u));
            }
        }
        const u32 base = vertices->f0;
        put_float(game, record + 8u, x);
        draw_gradient_quad(game, emitter, record, base + (column + first_vertex) * 16u, descriptor, x, y);
    };
    u32 row = 0u;
    if (row_count > 0) {
        do {
            const Ptr<float> values = word(game, word(game, frame.at(0x18u)));
            const float value = values[row];
            put(game, record, 0u);
            put_float(game, record + 0xCu, psp_mul(y, value));
            emit_row(row * word(game, frame.at(0x10u)));
            ++row;
            put_float(game, record + 4u, float_at(game, record + 0xCu));
        } while (word(game, frame.at(0x14u)) != row);
    }
    const u32 first_vertex = row * word(game, frame.at(0x10u));
    put_float(game, record + 0xCu, y);
    put(game, record, 0u);
    emit_row(first_vertex);
}

// Builds and installs self's fields +0xB8, +0xBC and +0xC0 from guest factories, then calls 0x089AF5E8(self, 1) and
// 0x08BFA998(self + 0x12C, 10); the temporaries are destroyed in turn. v0 is the last destroy's.
GT_FUNCTION(0x089AF6A0u, mRenderContext_create_root_window_widgets, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, a, 0x14u);
    GT_LOCAL(u32, t, 0xCu);
    GT_LOCAL(u32, r, 0x10u);
    GT_LOCAL(u32, b, 0x18u);
    GT_LOCAL(u32, c, 0x1Cu);
    GT_LOCAL(Object_08A69B3C, n1, 8u);
    GT_LOCAL(Object_08A69B3C, n2, 4u);
    const u32 field_b8 = self + 0xB8u;

    get_shared_manager_singleton(game, address_of(a));
    const Ptr<Object_089C5D04_1> handle = a;
    if (handle == 0u) gt_core_null_object_check(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&t), text_08CA51DC, frame.at(1u));
    get_project_value_by_name(game, &r, handle, address_of(t));
    if (field_b8 != address_of(r)) gt_core_holder_reset(game, field_b8, r);
    gt_core_holder_destroy(game, &r);
    {
        const u32 block = t;
        if (block - 0xCu != &g_empty_string_sentinel &&
            static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block - 0xCu);
        }
    }

    mRootWindow_new_object(game, address_of(b));
    const u32 owner = self->owner;
    if (owner == 0u) gt_core_null_object_check(game);
    Symbol_from_text(game, &n1, text_08CA51EC);
    lookup_named_value_by_key(game, owner, address_of(b), address_of(n1));
    Symbol_release(game, &n1.symbol);

    self->fBC = b;
    mImageFace_new_object(game, address_of(c));
    const u32 target = b;
    if (target == 0u) gt_core_null_object_check(game);
    Symbol_from_text(game, &n2, text_08CA51F8);
    lookup_named_value_by_key(game, target, address_of(c), address_of(n2));
    Symbol_release(game, &n2.symbol);

    const Ptr<Object_08808D54> holder = c;
    if (holder != 0u) {
        self->cursor = holder;
    } else {
        const Ptr<Object_089AF6A0_source> source = b;
        if (source == 0u) gt_core_null_object_check(game);
        self->cursor = source->cursor;
    }

    mRenderContext_set_cursor_visible(game, self, 1u);
    reserve_root_window_widget_list(game, address_of(self->widget_list), 0xAu);
    gt_core_holder_destroy(game, &c);
    gt_core_holder_destroy(game, &b);
    return gt_core_holder_destroy(game, &a);
}

} // namespace gt::game
