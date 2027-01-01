// Functions that share the helpers of this file.
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the table of functions of an object and gives it back, as the destructors leave it in the result.
u32 put_table(Game &game, u32 object, u32 table) {
    put(game, object, table);
    return table;
}

} // namespace

// Runs the setup steps of `self` (its race parameter handle is at +4), then applies func_088D0924 to each of its listed entries.
// Race type 4 or 0 runs steps 2, 1, 4, 5 and 0; any other type runs steps 3 and 0.
GT_FUNCTION(0x088E9614u, sort_and_assign_entry_order, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08861CB0_1> handle = address_of(self->course_codes[0u]);
    if (RaceParameter_race_type(game, handle) != 0u && RaceParameter_race_type(game, handle) != 4u) {
        sort_entry_indices(game, self, 3u);
    } else {
        sort_entry_indices(game, self, 2u);
        sort_entry_indices(game, self, 1u);
        sort_entry_indices(game, self, 4u);
        sort_entry_indices(game, self, 5u);
    }
    sort_entry_indices(game, self, 0u);
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(func_088D9F80(game, self)); ++index) {
        const Ptr<Object_088DA1C8_list> address = (index << 1) + word(game, self + 0x138u);
        const Ptr<Object_088D0924> object = get_slot_subobject(game, self, address->slot_index);
        func_088D0924(game, object, index);
    }
}

// Destructor of `self`: releases the members at +0x18, +0xC and +8, then leaves the base table.
GT_FUNCTION(0x08A65444u, destroy_class_08cd29a8, Word, (Game &game, Ptr<Object_08A65444> self)) {
    GT_FRAME(0x10u);
    put_table(game, self, methods_08CD29A8);
    gt_core_holder_destroy(game, address_of(self->f18));
    destroy_symbol_vector(game, self + 0xCu);
    Symbol_release(game, address_of(self->symbol));
    return put_table(game, self, methods_08CD3638);
}

// Destructor of `self`: releases the members at +0x18, +0x14 and +8, then leaves the base table.
GT_FUNCTION(0x08A65844u, destroy_class_08cd2a48, Word, (Game &game, Ptr<Object_08A65844> self)) {
    GT_FRAME(0x10u);
    put_table(game, self, methods_08CD2A48);
    Symbol_release(game, self + 0x18u);
    Symbol_release(game, self + 0x14u);
    destroy_symbol_vector(game, address_of(self->symbol_vector));
    return put_table(game, self, methods_08CD3638);
}

// Destructor of `self`: releases the member at +8, then leaves the base table.
GT_FUNCTION(0x08AC64BCu, destroy_member_and_reset_base_table, Word, (Game &game, Ptr<Object_08AC64BC> self)) {
    GT_FRAME(0x10u);
    put_table(game, self, methods_08CD6690);
    Class_08CD7B80_destroy(game, address_of(self->f8));
    return put_table(game, self, methods_08CD6718);
}

} // namespace gt::game
