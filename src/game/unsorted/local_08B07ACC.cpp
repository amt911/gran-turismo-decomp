// Functions that share the helpers of this file.
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return std::bit_cast<float>(0x7FC00000u);
    return a / b;
}

} // namespace

GT_FUNCTION(0x08B07ACCu, build_and_solve_constraints, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08AFD994_1> record, Ptr<s16> list, float scale_divisor)) {
    float saved_float_high = 0.0f;
    float saved_float_low = 0.0f;
    GT_FRAME(0xF0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    GT_LOCAL(u32, local_44, 0x44u);
    GT_LOCAL(u32, local_48, 0x48u);
    GT_LOCAL(u32, local_4C, 0x4Cu);
    GT_LOCAL(u32, local_50, 0x50u);
    GT_LOCAL(u32, local_54, 0x54u);
    GT_LOCAL(u32, local_58, 0x58u);
    GT_LOCAL(u32, local_5C, 0x5Cu);
    const float scale = psp_div(1.0f, scale_divisor);
    const float step = hot::psp_mul(scale, self->step_scale);
    const s32 limit = signed_of(((static_cast<u32>(signed_of((self->end - self->begin)) >> 4)) * 0xB6DB6DB7u) - 6u);
    // The prologue's float spills are ordinary stores (the memory check at a call compares them): f21 and f20 are
    // saved before the body renames them.
    put_float(game, frame.at(0xE4u), saved_float_high);
    put_float(game, frame.at(0xE0u), saved_float_low);
    self->item_count = 0u;
    self->row_count = 0u;
    self->constraint_count = 0u;
    // A byte stored into the frame and read back as a word: the call's first argument word carries the stack's stale
    // upper bytes, as the original's does. put8 truncates 0xB6DB6DB7 to its low byte 0xB7, as the asm's `sb` does.
    put8(game, frame.at(0x40u), 0xB6DB6DB7u);
    const u32 leader = word(game, frame.at(0x40u));
    Ptr<Object_08AFEC54_1> element_base = self->records;
    u32 accumulator = self->begin;
    Ptr<Object_08B058A0_row> exported = self->rows;
    Ptr<Object_08AFD524> entry = record->record_array.begin + static_cast<u32>(*list) * 0xF0u;
    // The original's frame copies (the cursors it keeps of the tables it walks), in its order.
    put(game, frame.at(0x9Cu), static_cast<u32>(limit));
    put(game, frame.at(0x90u), element_base);
    put(game, frame.at(0x98u), self + 0xCu);
    put(game, frame.at(0x94u), self + 0x18u);
    put(game, frame.at(0xA4u), record + 0x44u);
    put(game, frame.at(0x60u), leader);
    put(game, frame.at(0x68u), entry);
    local_4C = 0u;
    local_48 = entry;
    local_44 = record;
    local_50 = leader;
    local_54 = record;
    local_58 = entry;
    local_5C = 0u;
    put(game, frame.at(0x64u), record);
    put(game, frame.at(0x6Cu), 0u);
    while (entry != 0u) {
        const s32 first_child = entry->chain_head;
        if (first_child >= 0) {
            entry->flags &= ~4u;
            const u32 magic = ((static_cast<u32>(signed_of((entry - record->record_array.begin)) >> 4)) * 0xEEEEEEEFu);
            u32 writer = get_or_assign_index(game, self, entry, magic);
            Ptr<Object_08C49B00_1> node = bits(record->record_array.rest_limit) + (static_cast<u32>(first_child) << 3);
            {
                const u32 stale = local_20;  // read before anything of this function writes it
                local_2C = 0u;
                put(game, frame.at(0x70u), stale);
                local_28 = node;
                local_24 = record + 0x44u;
                local_30 = stale;
                local_34 = record + 0x44u;
                local_38 = node;
                local_3C = 0u;
                put(game, frame.at(0x74u), record + 0x44u);
                put(game, frame.at(0x78u), node);
                put(game, frame.at(0x7Cu), 0u);
            }
            while (node != 0u) {
                Ptr<Object_08B014BC_1> element = record->node_array.begin + static_cast<u32>(node->f4) * 84u;
                {
                    const u32 stale = local_0;
                    put(game, frame.at(0x80u), stale);
                    local_C = 0u;
                    local_8 = element;
                    local_4 = record + 0x60u;
                    local_10 = stale;
                    local_14 = record + 0x60u;
                    local_18 = element;
                    local_1C = 0u;
                    put(game, frame.at(0x84u), record + 0x60u);
                    put(game, frame.at(0x88u), element);
                    put(game, frame.at(0x8Cu), 0u);
                }
                while (element != 0u) {
                    const s32 target = node->target;
                    const u32 kind = u8_at(game, element + 0x50u);
                    u32 result;
                    if (target >= 0) {
                        const Ptr<Object_08AFD524> item = record->record_array.begin + static_cast<u32>(target) * 0xF0u;
                        const u32 previous = get_or_assign_index(game, self, item, static_cast<u32>(target));
                        if (kind == 4u) {
                            result = build_two_body_axis_constraints(game, accumulator, element_base, element, entry, item, writer, previous, step, self->f54);
                        } else if (kind == 5u) {
                            result = append_shape_constraint_records(game, accumulator, element_base, element, entry, item, writer, previous, step, self->f54);
                        } else {
                            result = build_two_body_constraints(game, accumulator, element_base, element, entry, item, writer, previous, self->constraint_count, step, self->f50);
                        }
                    } else if (kind == 4u) {
                        result = build_one_body_axis_constraints(game, accumulator, element_base, element, entry, writer, step, self->f54);
                    } else {
                        result = build_one_body_constraints(game, accumulator, element_base, element, entry, writer, self->constraint_count, step, self->f50);
                    }
                    exported->f2 = result;
                    exported->weight = ((static_cast<u32>(signed_of((element - record->node_array.begin)) >> 2)) * 0x3CF3CF3Du);
                    accumulator += result * 112u;
                    ++exported;
                    const s32 accumulated = signed_of(result + self->constraint_count);
                    self->row_count += 1u;
                    self->constraint_count = static_cast<u32>(accumulated);
                    if (!(accumulated < limit) ||
                        !(signed_of(self->item_count) < signed_of(self->max_count))) {
                        solve_and_apply_constraints(game, self, record, scale);
                        element_base = self->records;
                        exported = self->rows;
                        self->item_count = 0u;
                        self->row_count = 0u;
                        self->constraint_count = 0u;
                        accumulator = self->begin;
                        writer = get_or_assign_index(game, self, entry, magic);
                    }
                    const s32 next_element = s16_at(game, element + 0x52u);
                    element = next_element < 0 ? 0u : record->node_array.begin + static_cast<u32>(next_element) * 84u;
                }
                const s32 next_node = node->next_node;
                node = next_node < 0 ? 0u : bits(record->record_array.rest_limit) + (static_cast<u32>(next_node) << 3);
            }
        }
        put(game, frame.at(0x6Cu), entry);  // the delay slot's store, before the call
        const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s16>(forward_variadic_call(game, entry, frame.at(0x60u), self))));
        entry = signed_of(next) < 0 ? 0u : record->record_array.begin + next * 0xF0u;
    }
    solve_and_apply_constraints(game, self, record, scale);
}

} // namespace gt::game
