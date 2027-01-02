// Functions that share the helpers of this file.
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kRegistrations[][2] = {
    {text_08CAC3C8, 0x08A2E410u}, {text_08CAC3DC, 0x08A2EDE4u}, {text_08CAC3E8, 0x08A2DFCCu}, {text_08CAC3F4, 0x08A2EEDCu},
    {text_08CAC40C, 0x08A2E39Cu}, {text_08CAC424, 0x08A2F1C8u}, {text_08CAC440, 0x08A2E328u}, {text_08CAC45C, 0x08A2DFD8u},
    {text_08CAC468, 0x08A2DFE4u}, {text_08CAC474, 0x08A2F29Cu}, {text_08CAC484, 0x08A2F34Cu}, {text_08CAC494, 0x08A2F3FCu},
    {text_08CAC49C, 0x08A2F494u}, {text_08CAC4AC, 0x08A2E264u}, {text_08CAC4C0, 0x08A2E128u}, {text_08CAC4D0, 0x08A2F4E8u},
    {text_08CAC4E0, 0x08A2F530u}, {text_08CAC4F0, 0x08A2DFF8u}, {text_08CAC504, 0x08A2E000u}, {text_08CAC518, 0x08A2DFF0u},
    {text_08CAC524, 0x08A2F5B0u}, {text_08CAC530, 0x08A2F628u}, {text_08CAC544, 0x08A2F6A0u}, {text_08CAC550, 0x08A2F750u},
    {text_08CAC560, 0x08A2E008u}, {text_08CAC570, 0x08A2E014u}, {text_08CAC580, 0x08A2E660u}, {text_08CAC58C, 0x08A2E6D4u},
    {text_08CAC5A8, 0x08A2E0A8u}, {text_08CAC5B4, 0x08A2F800u}, {text_08CAC5BC, 0x08A2F858u}, {text_08CAC5C8, 0x08A2F8A8u},
    {text_08CAC5DC, 0x08A2DF3Cu}, {text_08CAC5F0, 0x08A2FB84u}, {text_08CAC608, 0x08A2FE90u}, {text_08CAC624, 0x08A3013Cu},
    {text_08CAC640, 0x08A30418u}, {text_08CAC658, 0x08A30468u}, {text_08CAC678, 0x08A30594u}, {text_08CAC698, 0x08A30870u},
    {text_08CAC6AC, 0x08A308C0u}, {text_08CAC6C4, 0x08A30918u}, {text_08CAC6E0, 0x08A2DF60u}, {text_08CAC6F8, 0x08A2DF84u},
    {text_08CAC710, 0x08A2DFA8u},
};

void copy_words(Game &game, u32 to, u32 from, u32 count) {
    for (u32 index = 0u; index != count; ++index) put(game, to + index * 4u, word(game, from + index * 4u));
}

u32 word_unaligned(Game &game, u32 address) {
    return u8_at(game, address) | (u8_at(game, address + 1u) << 8) | (u8_at(game, address + 2u) << 16) |
           (u8_at(game, address + 3u) << 24);
}

} // namespace

GT_FUNCTION(0x0888EE48u, load_replay_records_and_car_parameters, Word, (Game &game, Ptr<Object_0888EA68> self, u32 first_argument, u32 second_argument)) {
    GT_FRAME(0x50u);
    if (is_replay_header_valid(game, first_argument) == 0u) {
        return 0u;
    }
    if (self->is_active != 0u) release_loaded_objects(game, self);
    func_0888F3CC(game, frame.at(0u));
    func_0888F53C(game, frame.at(0u), first_argument, second_argument);
    const u32 value = word(game, frame.at(4u));
    self->f0 = value;
    const u32 first = relocate_file_pointers(game, frame.at(0u));
    put(game, frame.at(0x10u), first);
    const u32 source = func_0888F548(game, frame.at(0u));
    copy_words(game, self + 8u, source, 94u);
    // The record count is stored big-endian: `wsbw $s0, word(+0xF0)`.
    const u32 count = __builtin_bswap32(self->encoded_count);
    self->count = count;
    if (static_cast<s32>(count) <= 0) {
        self->loaded_block = 0u;
    } else {
        const Ptr<Object_0888EA68_block> records = static_cast<u32>(operator_new_array(game, count << 5u));
        self->loaded_block = records;
        const u32 base = __builtin_bswap32(self->base);
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(self->count); ++index) {
            const Ptr<Object_0888EA68_block> target = records + index * 0x20u;
            const u32 from = base + index * 0x20u;
            for (u32 word_index = 0u; word_index != 8u; ++word_index)
                put(game, target + word_index * 4u, word_unaligned(game, from + word_index * 4u));
            target->f0[2u] = 0u; // the original swaps the index before the loop, so always 0
        }
    }
    read_header_front_part(game, frame.at(0u), address_of(self->front_part));
    read_header_block(game, frame.at(0u), address_of(self->block));
    read_header_array(game, frame.at(0u), address_of(self->array));
    for (u32 slot = 0u; slot != 4u; ++slot) {
        if (has_entry_with_id(game, frame.at(0u), slot) == 0u) continue;
        const Ptr<Object_0881AFA0_1> registered = static_cast<u32>(operator_new(game, 8u));
        create_car_parameter(game, registered, 0u);
        self->slots[slot].f0 = registered;
        send_entry_value_by_id(game, frame.at(0u), slot, registered);
        if (static_cast<s32>(self->f1D0) < 0) {
            if (CarParameter_target(game, pointer_cast<Object_088A5928>(self->slots[slot].f0)) != 0u)
                self->f1D0 = slot;
        }
        for (u32 part = 0u; part != 2u; ++part) {
            if (is_item_index_in_range(game, frame.at(0u), slot, part) == 0u) continue;
            const Ptr<Object_08866510_4> block = static_cast<u32>(operator_new(game, 0x30u));
            Class_08CC1FF0_construct(game, block);
            put(game, self + 0x1B0u + slot * 8u + part * 4u, block);
            assign_record_item(game, frame.at(0u), slot, part, block);
        }
    }
    if (word(game, frame.at(0x10u)) != 0u) unrelocate_file_pointers(game, frame.at(0u));
    self->is_active = 1u;
    func_0888F3E0(game);
    return 1u;
}

GT_FUNCTION(0x08A2E8CCu, mPDINetwork_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 make = table->registration_method;  // the slot, read before the call (its delay slot)
    String_from_text(game, frame.at(4u), text_08CAC3BC, frame.at(1u));
    call_pointer(game, make, {self, frame.at(4u)});
    const u32 made = word(game, frame.at(4u));
    if (made - 0xCu != &g_empty_string_sentinel) {
        // Not the static block: 0x08B60804 says whether the payload may be freed (a count); 0 when it may.
        if (static_cast<s32>(exchange_and_add(game, made - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, made - 0xCu);
    }
    const Ptr<Object_08808D54> holder = hObject_the_class(game);
    if (holder != 0u) gt_core_object_retain_weak(game, holder);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, holder);
    u32 result = register_method_by_symbol(game, self, &g_method_symbol, 0x08C1AA40u);
    for (const auto &registration : kRegistrations)
        result = register_native_method(game, self, registration[0], registration[1]);
    return result;
}

} // namespace gt::game
