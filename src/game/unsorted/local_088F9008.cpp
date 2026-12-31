// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls `first` with the object and the constant at 0x08CF6ED8, then hands object and source over to `tail`.
static u32 check_then_tail(Game &game, u32 object, u32 source, u32 (*first)(Game &, u32, u32), u32 (*tail)(Game &, u32, u32)) {
    GT_FRAME(0x10u);
    first(game, object, &g_empty_holder);
    frame.close();
    return tail(game, object, source);
}

} // namespace

// Calls virtual +0x3C on the two objects of each of the four slots of `self` that are not skipped (bit set at +0x2C).
// The result is what the last load or call left.
GT_FUNCTION(0x088F9008u, call_method_on_all_objects, Word, (Game &game, Ptr<Object_088F9008> self)) {
    GT_FRAME(0x20u);
    Ptr<Object_088F9008_result> result = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_088F9008_result> skip_word = address_of(self->skip_bitmask[index >> 5]);
        result = skip_word;
        if (((skip_word->f0 >> (index & 31u)) & 1u) != 0u) continue;
        for (u32 side = 0u; side != 2u; ++side) {
            const Ptr<Object_088F9008_result> object = word(game, self + index * 8u + 4u + side * 4u);
            result = object;
            if (object == 0u) continue;
            const Ptr<Object_088F9008_table> table = object->f0;
            const u32 method = table->method;
            low_word_before(game, table);
            high_word_before(game, method);
            low_word_before(game, table);
            result = call_address(game, method, {object}).v0;
        }
    }
    return result;
}

// Runs Holder_copy on the object, then assign_as_double with the object and the source.
GT_FUNCTION(0x08A8AEB0u, copy_holder_then_assign_double, Word, (Game &game, u32 object, u32 source)) {
    return check_then_tail(game, object, source, with_words<Holder_copy>, with_words<assign_as_double>);
}

// Stores into `destination` the holder Holder_make_empty gives. With mode 1 it first builds an object from `source` (func_08A8AE70)
// and passes it the 64-bit value of the virtual +0x58 of the object in `source_slot`.
GT_FUNCTION(0x08A8AF5Cu, apply_virtual_double_to_object, Word, (Game &game, u32 destination, Ptr<Object_08A8ADC0_1> source, u32 mode, Ptr<Object_08A8AF5C_3> source_slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 1u) {
        GT_LOCAL(u32, built, 4u);
        func_08A8AE70(game, &built, source);
        const Ptr<Object_08A8A9BC> object = built;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A8AF5C_provider> provider = source_slot->f0;
        if (provider == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A8AF5C_table> table = provider->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        const GuestResult value = call_address(game, method, {provider, method});
        func_08A8A9BC(game, object, 0u, value.v0, value.v1);
        gt_core_holder_destroy(game, &built);
    }
    Holder_make_empty(game, address_of(local_0));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Runs func_08A70EC8 on the object, then hTextReader_take_or_empty with the object and the source.
GT_FUNCTION(0x08AB2DC0u, hTextReader_holder_from_2, Word, (Game &game, u32 object, u32 source)) {
    return check_then_tail(game, object, source, with_words<func_08A70EC8>, with_words<hTextReader_take_or_empty>);
}

// Variadic wrapper: formats into a 0x400-byte buffer and passes it to post_request_by_name with `self` and `extra`.
GT_FUNCTION(0x08ADF614u, post_formatted_request, Word, (Game &game, u32 self, u32 format, u32 extra, u32 first, u32 second,
                                                   u32 third, u32 fourth, u32 fifth)) {
    GT_SHARED_FRAME(0x430u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u32[5], local_41C, 0x41Cu);
    local_41C[0] = first;
    local_41C[1] = second;
    local_41C[2] = third;
    local_41C[3] = fourth;
    local_41C[4] = fifth;
    gt_libc_vsprintf(game, address_of(local_0), format, address_of(local_41C[0]));
    return post_request_by_name(game, self, &local_0, extra);
}

// Variadic wrapper: formats into a 0x100-byte buffer and passes it to execute_script_entry with `self`.
GT_FUNCTION(0x08AEAABCu, execute_script_entry_formatted, Word, (Game &game, u32 self, u32 format, u32 first, u32 second,
                                                   u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    GT_SHARED_FRAME(0x130u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u32[6], local_118, 0x118u);
    local_118[0] = first;
    local_118[1] = second;
    local_118[2] = third;
    local_118[3] = fourth;
    local_118[4] = fifth;
    local_118[5] = sixth;
    gt_libc_vsprintf(game, address_of(local_0), format, address_of(local_118[0]));
    return execute_script_entry(game, self, &local_0);
}

} // namespace gt::game
