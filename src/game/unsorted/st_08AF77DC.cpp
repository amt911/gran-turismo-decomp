// Structured rewrites of functions from 08AF77DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/meshes.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF77DC {

using namespace gt::game::structured;

namespace {

// Runs self's virtual +0x14, stores the count (0 when below 2) and the value, starts a query on self + 0x2C and, when it
// starts, keeps the two words and runs virtual +0x34. v0 = whether it started.
static void start_query_114(Runtime &rt, AllegrexContext &ctx, u32 query_t2, u32 query_t3, u32 stacked) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    call_virtual(rt, ctx, self, 0x14u, {self, first, second, value, count, argument(ctx, 5), argument(ctx, 6)});
    put(rt, self + 0x28u, signed_of(count) < 2 ? 0u : count);
    put(rt, self + 0xCu, value);
    put(rt, frame.at(0u), stacked);
    const u32 started =
        call(rt, ctx, 0x08B52B70u, {self + 0x2Cu, first, second, 0u, value, count, query_t2, query_t3}) != 0u ? 1u : 0u;
    if (started != 0u) {
        const u32 table = word(rt, self);
        put(rt, self + 4u, first);
        put(rt, self + 8u, second);
        call_pointer(rt, ctx, word(rt, table + 0x34u), {self, 0u, 0u, first, second});
    }
    give(ctx, started);
}

// Copies one 0x3C-byte record.
static void copy_record_114(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08AF77DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF77DC;

// Calls `object->virtual_40(object, 0, ...)`, then tail calls 0x08B52B00 on self + 0x2C with the same arguments and the answer in t1.
static void forward_through_virtual_114(Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth, u32 object, u32 sixth, u32 seventh) {
    {
        Frame frame(game, 0x30u);
        // The caller's two stack arguments are put back after the virtual call.
        const u32 stacked_low = word(game, frame.at(0x30u));
        const u32 stacked_high = word(game, frame.at(0x34u));
        call_virtual(game, object, 0x40u, {object, 0u, second, third, fourth, object, sixth, seventh});
        put(game, frame.at(0x30u), stacked_low);
        put(game, frame.at(0x34u), stacked_high);
    }
    func_08B52B00(game);
}

// Advances a runner by the frame delta (f12) over the 8-byte segments of the table at +8, forwards or backwards; a0 = its
// state block. +0x10 = distance in the segment, +0xC/+0xE = indices, +0x14 = settle count, +0x16 = direction, +1 = mode.
GT_FUNCTION(0x08AF77DCu, advance_along_segments, Void, (Game &game, Ptr<Object_08AF77DC> self, float frame_delta)) {
    s32 settle = self->settle;
    if (settle > 0) {
        return;
    }
    u32 index = self->current_index;
    const Ptr<Object_08AF77DC_table> table = self->table;
    float last = self->last_value;
    float remaining = last + frame_delta;
    self->last_value = remaining;
    for (;;) {
        const float length = std::fabs(float(table[index & 0xFFFFu].f0));
        if (!(length <= remaining)) break;
        // The segment is used up: the next index becomes the current one and the mode picks the one after it.
        remaining -= length;
        index = self->start_index;
        const u32 mode = self->mode;
        self->last_value = remaining;
        self->current_index = index;
        if (mode == 1u) {
            if (index == 0u) {
                self->f16 = 1u;
            } else if (index == self->segment_count - 1u) {
                self->f16 = 0xFFFFFFFFu;
            }
            const s32 direction = self->f16;
            self->start_index = u32(self->current_index) + static_cast<u32>(direction);
        } else if (mode == 0u) {
            self->start_index = index == self->segment_count - 1u ? 0u : index + 1u;
        } else if (mode == 2u) {
            if (index == self->segment_count - 1u) {
                self->last_value = 0.0f;
            } else {
                self->start_index = index + 1u;
            }
        }
        if (table[index & 0xFFFFu].f0 < 0.0f) {
            ++settle;
            self->settle = static_cast<u32>(settle);
        }
        if (static_cast<s16>(settle) > 0) {
            remaining = 0.0f;
            self->last_value = remaining;
        } else {
            remaining = self->last_value;
        }
    }
    // Run backwards while the distance is negative.
    while (remaining < 0.0f) {
        if (table[index & 0xFFFFu].f0 < 0.0f && 0.0f <= last) {
            ++settle;
            self->settle = static_cast<u32>(settle);
        }
        if (static_cast<s16>(settle) > 0) {
            self->last_value = 0.0f;
            break;
        }
        const u32 mode = self->mode;
        self->start_index = index;
        if (mode == 1u) {
            const u32 current = index & 0xFFFFu;
            if (current == 0u) {
                self->f16 = 0xFFFFFFFFu;
            } else if (current == self->segment_count - 1u) {
                self->f16 = 1u;
            }
            index -= static_cast<u32>(self->f16);
            self->current_index = index;
        } else if (mode == 0u) {
            index = (index & 0xFFFFu) != 0u ? (index & 0xFFFFu) - 1u : u32(self->segment_count) - 1u;
            self->current_index = index;
        } else if (mode == 2u) {
            if ((index & 0xFFFFu) != 0u) {
                index = (index & 0xFFFFu) - 1u;
                self->current_index = index;
            } else {
                self->start_index = self->segment_count < 2u ? 0u : 1u;
                remaining = 0.0f;
                self->last_value = remaining;
            }
        }
        remaining += std::fabs(float(table[index & 0xFFFFu].f0));
        self->last_value = remaining;
        last = remaining;
    }
    self->f17 = 1u;
}

// For every entry (0x30 bytes, table at self + 0x30) runs 0x08AF6474 on its non-negative id number `kind` (a1).
// a0 = self, a2 = the source (nothing happens when null).
GT_FUNCTION(0x08AF80BCu, run_scripts_for_all_entries, Void, (Game &game, Ptr<Object_088853F0_1> self, u32 kind, Ptr<Object_08AF7FF8_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AF6474, local_0, 0u);
    if (source == 0u) return;
    const u32 field_64 = self->script_data;
    local_0.bytecode = field_64;
    func_08AF80A8(game, pointer_cast<Object_08AF80A8>(&local_0), source);
    u32 count = self->entry_count;
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const Ptr<Object_08AF8CAC> entry = self->entries + index * 0x30u;
        const s32 id = entry->script_ids[kind];
        ++index;
        if (id >= 0) {
            run_script_bytecode(game, &local_0, static_cast<u32>(id), source->bytecode);
            count = self->entry_count;
        }
    } while (signed_of(index) < signed_of(count));
}

// Releases the object (a1) through 0x08B567F4; when the manager at 0x08D472AC is active it first locks it, drops the
// id of self's (a0) record number a2 (-1 when negative) and ends in 0x08B56940.
GT_FUNCTION(0x08AF8590u, store_object_matrix, Void, (Game &game, Ptr<Object_08AF8590> self, u32 object, s32 index)) {
    bool active = false;
    {
        GT_FRAME(0x10u);
        active = g_object_matrix_active != 0u;
        if (active) {
            render::push_matrix(game);
            func_08AFBD3C(game);
            render::store_matrix(game, object);
        }
    }
    if (active) {
        render::pop_matrix(game);
    } else {
        render::store_matrix(game, object);
    }
}

// Runs 0x08AF9784(self, source, flag); with the flag set, fills self + 0x30 from the source and, when that is non-zero,
// passes it with the source's four words to 0x08B5379C.
GT_FUNCTION(0x08AF9794u, relocate_data_and_mesh, Void, (Game &game, Ptr<Object_08AF9784> self, Ptr<Object_08AF7460_1> source, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Ptr<Object_08B53258> value = 0u;
    {
        GT_FRAME(0x10u);
        func_08AF9784(game, self, source);
        if (flag == 0u) return;
        clamp_step_for_mesh_relocation(game, source, self + 0x30u);
        value = self->mesh;
        if (value == 0u) return;
    }
    render::relocate_mesh(game, source->self_delta, value, source->base_delta, source->old_self, source->old_base);
}

// Runs 0x08AFA208(self, a1, flag, index, a3) for every index below the count at self + 0x10.
GT_FUNCTION(0x08AFA364u, visit_all_entries, Void, (Game &game, Ptr<Object_088853F0_1> self, Ptr<Object_08AFA364_1> source, u32 bit, Ptr<Object_08AF7FF8_1> extra)) {
    const u32 flag = bit & 0xFFu;
    GT_FRAME(0x20u);
    for (s32 index = 0; index < signed_of(self->entry_count); ++index) {
        run_entry_by_selector(game, self, source, flag, static_cast<u32>(index), extra);
    }
}

// Asks the object in t1 (virtual +0x40), then forwards all arguments, with the answer as t1, to 0x08B52B00 on self + 0x2C.
GT_FUNCTION(0x08AFA4B8u, func_08AFA4B8, Void, (Game &game, Ptr<Object_08AFA3F0> self, u32 first, u32 second, u32 third, u32 fourth, u32 object, u32 sixth, u32 seventh)) {
    forward_through_virtual_114(game, self, first, second, third, fourth, object, sixth, seventh);
}

// Asks the object in t1 (virtual +0x40), then forwards all arguments, with the answer as t1, to 0x08B52B00 on self + 0x2C.
GT_FUNCTION(0x08AFA6CCu, forward_through_virtual_subobject, Void, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth, u32 object, u32 sixth, u32 seventh)) {
    forward_through_virtual_114(game, self, first, second, third, fourth, object, sixth, seventh);
}

// Formats a name from width/height and the four values after `source`, builds a record from it and the source; if that leaves no error,
// builds a second one from the source, data and width * height * 12 bytes. Returns 1 when the record ends as zero.
GT_FUNCTION(0x08AFC55Cu, func_08AFC55C, Word, (Game &game, u32 data, u32 width, u32 height, u32 source, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    GT_SHARED_FRAME(0x360u);
    GT_LOCAL(Object_08B0EF1C, name_record, 0x2C0u);
    GT_LOCAL(Object_08B0EF1C, data_record, 0x300u);
    const u32 name = frame.at(0xC0u);
    const u32 status = frame.at(0x80u);
    gt_libc_sprintf(game, name, text_08CB4AC4, width, height, third, fourth, fifth, sixth);
    reset_fields_and_records(game, status);
    const u32 length = gt_libc_strlen(game, name);
    build_name_record(game, &name_record, source, name, length);
    copy_record_114(game, frame.at(0x40u), address_of(name_record));
    copy_record_114(game, status, frame.at(0x40u));
    if (word(game, status) != 0u) {
        return 0u;
    }
    build_data_record(game, &data_record, source, data, width * height * 12u);
    copy_record_114(game, frame.at(0u), address_of(data_record));
    copy_record_114(game, status, frame.at(0u));
    return word(game, status) == 0u ? 1u : 0u;
}

} // namespace gt::game

