// Structured rewrites of functions from 088987BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088987BC {

using namespace gt::game::structured;

} // namespace st_088987BC
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Sets the member at +0xB88 to value; when it differs and value is non-zero, rebuilds +0xB8C and +0xB90 with 0x08AF94CC.
GT_FUNCTION(0x08899AB0u, set_source_and_cache_values, Void, (Game &game, Ptr<Object_088737EC> object, Ptr<Object_08899AB0_1> value)) {
    GT_FRAME(0x10u);
    if (object->source == value) return;
    if (value != 0u) {
        object->first_cached_value = get_tree_entry_value_by_key(game, value, text_08CA0880);
        object->second_cached_value = get_tree_entry_value_by_key(game, value, text_08CA088C);
    }
    object->source = value;
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088987BC;

// Calls the member object at +0x40's virtual slot 0x28; returns 0 (leaving v0 as the null member) when there is none.
GT_FUNCTION(0x088987BCu, Class_08CC20A8_forward_to_child_first, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    if (object == 0u) return object;
    const Ptr<Object_08898570_vtable> vtable = object->method_table;
    const u32 method = vtable->first_child_forwarder;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Calls the member object at +0x40's virtual slot 0x2C; returns 0 (leaving v0 as the null member) when there is none.
GT_FUNCTION(0x088987E0u, Class_08CC20A8_forward_to_child_second, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    if (object == 0u) return object;
    const Ptr<Object_08898570_vtable> vtable = object->method_table;
    const u32 method = vtable->second_child_forwarder;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Constructor: base 0x088F946C, vtable 0x08CC20A8, two allocated members at +0x30 (0x10 bytes) and +0x38 (0x14 bytes); returns the second.
GT_FUNCTION(0x08898DB4u, construct_pair_return_second, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    func_088F946C(game, pointer_cast<u32>(self));
    self->replay = pointer_cast<Object_088910E4>(methods_08CC20A8);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    const Ptr<Object_08898FF8> first = static_cast<u32>(operator_new(game, 0x10u));
    first->method_table = pointer_cast<Object_088983DC_table>(methods_08CC2220);
    first->slot_list = self;
    first->fill_callback = 0u;
    first->f8 = 0u;
    put(game, self + 0x30u, first);
    const Ptr<Object_088C4D5C> second = static_cast<u32>(operator_new(game, 0x14u));
    second->method_table = pointer_cast<Object_088983DC_table_v2>(methods_08CC32D0);
    second->second_method_table = methods_08CC3300;
    second->third_method_table = methods_08CC3318;
    second->fourth_method_table = methods_08CC332C;
    second->track = 0u;
    put(game, self + 0x38u, second);
    return second;
}

// Constructor: base 0x088F8884, member at +0x20 built by 0x08897B8C, vtable 0x08CC2190, zero byte at +0x50; returns the vtable.
GT_FUNCTION(0x08898F30u, func_08898F30, Word, (Game &game, Ptr<Object_08898E64> self)) {
    GT_FRAME(0x10u);
    Class_08CC3E60_construct(game, self);
    self->method_table = methods_08CC2020;
    Class_08CC1FF0_construct(game, address_of(self->f20));
    self->method_table = methods_08CC2190;
    self->f50 = 0u;
    return methods_08CC2190;
}

// Updates the flag byte at +0xB09 (and +0xB08) from a scaled float comparison through the object at self->+0x20's holder;
// returns the byte at +0xB09, or 0.
GT_FUNCTION(0x0889A19Cu, update_small_on_screen_flag, Word, (Game &game, Ptr<Object_0889A19C> self, u32 flag_word, float scale)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    if (self->f8EC != 0u) {
        return 0u;
    }
    if (flag != 0u && self->fB08 != 0u) {
        return self->small_on_screen_flag;
    }
    const Ptr<Object_0889A19C_leading> leading = self->leading;
    const Ptr<Object_0889A19C_deep> holder = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->holder) : nullptr;
    const Ptr<Object_0889A19C_block> block = holder->block;
    if (block == 0u) {
        return 0u;
    }
    const Ptr<Object_0889A19C_deep> node = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->holder) : nullptr;
    if (signed_of(node->f10) < 6) {
        return 0u;
    }
    const Ptr<Object_0889A19C_deep> deep = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->holder) : nullptr;
    if (deep->block + 0xF0u == 0u) {
        return 0u;
    }
    const float first = render::size_on_screen(game, block + 4u);
    const float scaled = psp_mul(psp_mul(psp_mul(first, block->scale), g_small_on_screen_scale), scale);
    const u32 result = scaled < 1.0f ? 1u : 0u;
    self->small_on_screen_flag = result;
    if (flag != 0u) self->fB08 = 1u;
    return self->small_on_screen_flag;
}

} // namespace gt::game

