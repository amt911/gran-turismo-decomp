// Functions from 08B8C000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_XXXXXXXX (make node): see make_node.
GT_FUNCTION(0x08B8C1E4u, add_int_node, Void, (Game &game, u32 owner)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    const Ptr<stInt> node = allocate_memory(game, 0x38u, 4u);
    (void)Symbol_from_text(game, &local_0, text_08C99740);
    (void)stType_construct_5(game, pointer_cast<Object_08A52660>(node), address_of(local_0));
    (void)Symbol_release(game, &local_0.symbol);
    node->method_table = methods_of_stInt;
    put(game, frame.at(4u), node);
    Holder_copy_6(game, owner, frame.at(4u));
}

GT_FUNCTION(0x08B8C25Cu, add_short_node, Void, (Game &game, u32 owner)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    const Ptr<stShort> node = allocate_memory(game, 0x38u, 4u);
    (void)Symbol_from_text(game, &local_0, text_08C99748);
    (void)stType_construct_5(game, pointer_cast<Object_08A52660>(node), address_of(local_0));
    (void)Symbol_release(game, &local_0.symbol);
    node->method_table = methods_of_stShort;
    put(game, frame.at(4u), node);
    Holder_copy_6(game, owner, frame.at(4u));
}

GT_FUNCTION(0x08B8C2D4u, mSoundContext_empty_text, Word, (Game &)) {
    return data_empty_text_22;
}

GT_FUNCTION(0x08B8C2E0u, mSoundContext_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8C2E8u, mSoundContext_get_class, Word, (Game &game, Ptr<mSoundContext> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mSoundContext_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8C304u, func_08B8C304, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE920;
    return methods_08CBE920;
}

GT_FUNCTION(0x08B8C314u, func_08B8C314, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE920;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8C39Cu, Class_08CBE908_destroy_holders_and_free, Void, (Game &game, Ptr<u32>, Ptr<Object_0885E31C> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, object + 0xCu);
        gt_core_holder_destroy(game, address_of(object->holder));
        release_owner_2(game, object);
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08B8C3F0u, func_08B8C3F0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE920;
    return methods_08CBE920;
}

GT_FUNCTION(0x08B8C400u, func_08B8C400, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE920;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8C42Cu, mRaceFadeActor_set_speed, Void, (Game &game, Ptr<Object_08B8C42C> self, float value)) {
    self->speed = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08B8C434u, mRaceFadeActor_get_speed, Float, (Game &game, Ptr<mRaceFadeActor> self)) {
    return self->speed;
}

GT_FUNCTION(0x08B8C43Cu, mRaceFadeActor_set_continuous, Void, (Game &game, Ptr<mRaceFadeActor> self, u32 value)) {
    self->continuous = value;
}

GT_FUNCTION(0x08B8C444u, mRaceFadeActor_get_continuous, Word, (Game &game, Ptr<mRaceFadeActor> self)) {
    return self->continuous;
}

GT_FUNCTION(0x08B8C44Cu, func_08B8C44C, Word, (Game &)) {
    return data_08C88090;
}

GT_FUNCTION(0x08B8C458u, func_08B8C458, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B8C460u, func_08B8C460, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B8C468u, func_08B8C468, Word, (Game &)) {
    return data_08C88090;
}

GT_FUNCTION(0x08B8C474u, func_08B8C474, Word, (Game &)) {
    return 20u;
}

// Reads the byte at address 0, as the original does.
GT_FUNCTION(0x08B8C47Cu, func_08B8C47C, Word, (Game &game)) {
    return u8_at(game, 0x0u);
}

GT_FUNCTION(0x08B8C484u, func_08B8C484, Void, (Game &)) {
}

GT_FUNCTION(0x08B8C48Cu, func_08B8C48C, Word, (Game &)) {
    return data_08C88090;
}

GT_FUNCTION(0x08B8C498u, func_08B8C498, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08B8C4A0u, func_08B8C4A0, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B8C540u, func_08B8C540, Word, (Game &)) {
    return data_08C88090;
}

GT_FUNCTION(0x08B8C54Cu, func_08B8C54C, Word, (Game &)) {
    return 20u;
}

// Reads the float at address 0, as the original does.
GT_FUNCTION(0x08B8C554u, func_08B8C554, Float, (Game &game)) {
    return float_at(game, 0x0u);
}

GT_FUNCTION(0x08B8C55Cu, func_08B8C55C, Void, (Game &)) {
}

// assign_bool_value(o, flag) -> o: assign_bool_object(o, flag & 0xFF).
GT_FUNCTION(0x08B8C564u, assign_bool_value, Void, (Game &game, u32 o, u32 flag)) {
    GT_FRAME(0x10u);
    (void)assign_bool_object(game, o, flag & 0xFFu);
}

GT_FUNCTION(0x08B8C590u, get_bool_value, Word, (Game &game, u32 value_argument)) {
    GT_FRAME(0x10u);
    return get_held_bool(game, value_argument);
}

GT_FUNCTION(0x08B8C5ACu, assign_float_value, Void, (Game &game, u32 self, float value)) {
    GT_FRAME(0x10u);
    assign_float_object(game, self, value);
}

GT_FUNCTION(0x08B8C5D4u, func_08B8C5D4, Float, (Game &game, u32 self)) {
    return get_held_float(game, self);
}

// Returns the pair at self (v0, v1); the original has a special case for one sentinel that yields the same values.
GT_FUNCTION(0x08B8C5DCu, read_word_pair_with_sentinel, DoubleWord, (Game &game, Ptr<Object_08B8C5DC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08B8C624u, Class_08CBEA10_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08B8C634u, Class_08CBEA10_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8C670u, Class_08CBE980_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08B8C680u, Class_08CBE980_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8C9B4u, func_08B8C9B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08B8C9C4u, Class_08CBE9C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8CA00u, func_08B8CA00, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08B8CA10u, Class_08CBE938_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08B8CF08u, hIterator_empty_text, Word, (Game &)) {
    return data_empty_text_23;
}

GT_FUNCTION(0x08B8CF14u, hIterator_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8CF1Cu, func_08B8CF1C, Word, (Game &)) {
    return 1u;
}

// hIterator_copy_nested_holder(this, dest): a local holder is made by Holder_copy_3(local, the word at this[5] + 4); dest takes it (core::holder_reset)
// unless dest is the local itself; the local holder is destroyed.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): dest == the local holder (the reset is skipped).
GT_FUNCTION(0x08B8CF24u, hIterator_copy_nested_holder, Word, (Game &game, Ptr<hIterator> self, u32 destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)Holder_copy_3(game, address_of(local_0), address_of(self->held_object->f4));
    if (destination != address_of(local_0)) (void)gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08B8CF6Cu, func_08B8CF6C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8CF74u, func_08B8CF74, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8CF7Cu, hIterator_get_class, Word, (Game &game, Ptr<hIterator> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hIterator_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8CF98u, func_08B8CF98, Void, (Game &, Ptr<Object_08B8CF98> cursor, Ptr<Object_08B8CF98_1> last)) {
    while (cursor != last) ++cursor;
}

// func_08B8CFA8 / func_08B8CFF0(first, last, dest) -> dest after the copy: 2 bytes per element of [first, last) (a null dest only advancing).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the copy loop, null dest included).
GT_FUNCTION(0x08B8CFA8u, func_08B8CFA8, Word, (Game &game, Ptr<Object_08B8CFA8> source, u32 last, Ptr<Object_08B8CF98> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) {
                destination->f0 = static_cast<u8>(source->f0);
                destination->f1 = static_cast<u8>(source->f1);
            }
            ++source;
            ++destination;
        } while (last != source);
    }
    return destination;
}

GT_FUNCTION(0x08B8CFE0u, func_08B8CFE0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08B8CFF0u, func_08B8CFF0, Word, (Game &game, Ptr<Object_08B8CFF0> source, u32 last, Ptr<Object_08B8CFF0_2> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) {
                destination->f0 = static_cast<u8>(source->f0);
                destination->f1 = static_cast<u8>(source->f1);
            }
            ++source;
            ++destination;
        } while (last != source);
    }
    return destination;
}

GT_FUNCTION(0x08B8D368u, func_08B8D368, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBC0;
    return methods_08CBEBC0;
}

GT_FUNCTION(0x08B8D378u, func_08B8D378, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8D388u, func_08B8D388, Word, (Game &)) {
    return data_08C881FC;
}

GT_FUNCTION(0x08B8D394u, func_08B8D394, Word, (Game &)) {
    return 24u;
}

// calls the function whose address is in f14 with the two arguments and two zeros
GT_FUNCTION(0x08B8D39Cu, func_08B8D39C, Word, (Game &game, Ptr<Object_08B8D388> self, u32 first, u32 second)) {
    const u32 target = self->f14;
    return call_address(game, target, {first, second, 0u, 0u}).v0;
}

// 0x08B8D3F8
GT_FUNCTION(0x08B8D3F8u, func_08B8D3F8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_race_spec_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_race_spec_is_ready)) != 0u) {
        g_race_spec_methods = methods_08CBEBA8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_spec_is_ready));
    }
    return &g_race_spec_methods;
}

// register_named_value_member with a copy on the stack of the pair of words at 0x08C88200
GT_FUNCTION(0x08B8D51Cu, register_attribute_with_one_handler, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 value, u32)) {
    GT_FRAME(0x20u);
    const u32 pair_second = g_08C88204;
    const u32 pair_first = method_08C88200[0u];
    put(game, frame.at(0u), pair_first);
    put(game, frame.at(4u), pair_second);
    return register_named_value_member(game, owner, name, frame.at(0u), value);
}

GT_FUNCTION(0x08B8D558u, func_08B8D558, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBC0;
    return methods_08CBEBC0;
}

GT_FUNCTION(0x08B8D568u, func_08B8D568, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8D578u, Class_08CBEB68_destroy, Word, (Game &game, Ptr<Object_08B8D388> self)) {
    self->method_table = methods_08CBEB68;
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B8D588u, Class_08CBEB68_destroy_and_free, Void, (Game &game, Ptr<Object_08B8D388> self)) {
    self->method_table = methods_08CBEB68;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Whether the first bytes are equal.
GT_FUNCTION(0x08B8D5C4u, func_08B8D5C4, Word, (Game &game, Ptr<s8> a0, Ptr<s8> a1)) {
    const s32 left = *a0;
    const s32 right = *a1;
    return left == right ? 1u : 0u;
}

GT_FUNCTION(0x08B8D7D0u, copy_holder_from_source, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A5DBE8(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08B8D810u, call_named_method_with_argument_2, Void, (Game &game, Ptr<Object_08808D54> target, u32 text, Ptr<u32> argument)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    GT_LOCAL(Object_08A7C5C8_1, local_C, 0xCu);
    (void)Symbol_from_text(game, &local_8, text);
    (void)func_08A5DBE8(game, address_of(local_0), argument);
    (void)copy_holder_from_source(game, address_of(local_4), address_of(local_0));
    (void)build_defined_value_pair(game, address_of(local_C), address_of(local_8), address_of(local_4));
    (void)call_method_with_resolved_value(game, target, &local_C);
    (void)gt_core_holder_destroy(game, &local_C.value_holder);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_0);
    Symbol_release(game, &local_8.symbol);
}

GT_FUNCTION(0x08B8D9CCu, func_08B8D9CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBF0;
    return methods_08CBEBF0;
}

GT_FUNCTION(0x08B8D9DCu, func_08B8D9DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DAC0u, func_08B8DAC0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBF0;
    return methods_08CBEBF0;
}

GT_FUNCTION(0x08B8DAD0u, func_08B8DAD0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEBF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DAE0u, func_08B8DAE0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC20;
    return methods_08CBEC20;
}

GT_FUNCTION(0x08B8DAF0u, func_08B8DAF0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC20;
    operator_delete(game, self);
}

// 0x08B8DB44
GT_FUNCTION(0x08B8DB44u, func_08B8DB44, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_race_build_parameter_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_race_build_parameter_is_ready)) != 0u) {
        g_race_build_parameter_methods = methods_08CBEC08;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_build_parameter_is_ready));
    }
    return &g_race_build_parameter_methods;
}

GT_FUNCTION(0x08B8DBBCu, func_08B8DBBC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC20;
    return methods_08CBEC20;
}

GT_FUNCTION(0x08B8DBCCu, func_08B8DBCC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC20;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DBDCu, func_08B8DBDC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC50;
    return methods_08CBEC50;
}

GT_FUNCTION(0x08B8DBECu, func_08B8DBEC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC50;
    operator_delete(game, self);
}

// 0x08B8DC40
GT_FUNCTION(0x08B8DC40u, func_08B8DC40, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_gadget_condition_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_gadget_condition_is_ready)) != 0u) {
        g_gadget_condition_methods = methods_08CBEC38;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_gadget_condition_is_ready));
    }
    return &g_gadget_condition_methods;
}

GT_FUNCTION(0x08B8DCB8u, func_08B8DCB8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC50;
    return methods_08CBEC50;
}

GT_FUNCTION(0x08B8DCC8u, func_08B8DCC8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEC50;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DCD8u, func_08B8DCD8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBED80;
    return methods_08CBED80;
}

GT_FUNCTION(0x08B8DCE8u, func_08B8DCE8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBED80;
    operator_delete(game, self);
}

// 0x08B8DD3C
GT_FUNCTION(0x08B8DD3Cu, func_08B8DD3C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_game_condition_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_game_condition_is_ready)) != 0u) {
        g_game_condition_methods = methods_08CBED68;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_game_condition_is_ready));
    }
    return &g_game_condition_methods;
}

GT_FUNCTION(0x08B8DDB4u, func_08B8DDB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBED80;
    return methods_08CBED80;
}

GT_FUNCTION(0x08B8DDC4u, func_08B8DDC4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBED80;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DDD4u, func_08B8DDD4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDB0;
    return methods_08CBEDB0;
}

GT_FUNCTION(0x08B8DDE4u, func_08B8DDE4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDB0;
    operator_delete(game, self);
}

// 0x08B8DE38
GT_FUNCTION(0x08B8DE38u, func_08B8DE38, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_race_parameter_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_race_parameter_is_ready)) != 0u) {
        g_race_parameter_methods = methods_08CBED98;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_race_parameter_is_ready));
    }
    return &g_race_parameter_methods;
}

GT_FUNCTION(0x08B8DEB0u, func_08B8DEB0, Word, (Game &game, Ptr<Object_08B8DDF4> self)) {
    self->method_table = methods_08CBEDB0;
    return methods_08CBEDB0;
}

GT_FUNCTION(0x08B8DEC0u, func_08B8DEC0, Void, (Game &game, Ptr<Object_08B8DDF4> self)) {
    self->method_table = methods_08CBEDB0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DED0u, func_08B8DED0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDE0;
    return methods_08CBEDE0;
}

GT_FUNCTION(0x08B8DEE0u, func_08B8DEE0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDE0;
    operator_delete(game, self);
}

// 0x08B8DF34
GT_FUNCTION(0x08B8DF34u, func_08B8DF34, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_car_driver_parameter_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_car_driver_parameter_is_ready)) != 0u) {
        g_car_driver_parameter_methods = methods_08CBEDC8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_car_driver_parameter_is_ready));
    }
    return &g_car_driver_parameter_methods;
}

GT_FUNCTION(0x08B8DFACu, func_08B8DFAC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDE0;
    return methods_08CBEDE0;
}

GT_FUNCTION(0x08B8DFBCu, func_08B8DFBC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEDE0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8DFCCu, stObject_empty_text, Word, (Game &)) {
    return data_empty_text_11;
}

GT_FUNCTION(0x08B8DFD8u, stObject_object_size, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08B8DFE0u, stObject_value_size, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08B8DFE8u, func_08B8DFE8, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x08B8DFF4u, stObject_get_class, Word, (Game &game, Ptr<stObject> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return stObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8E010u, hFunctionObject_empty_text, Word, (Game &)) {
    return data_empty_text_11;
}

GT_FUNCTION(0x08B8E01Cu, hFunctionObject_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08B8E024u, func_08B8E024, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8E02Cu, func_08B8E02C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08B8E034u, hFunctionObject_get_class, Word, (Game &game, Ptr<hFunctionObject> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hFunctionObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8E050u, mGraphFace_empty_text, Word, (Game &)) {
    return data_empty_text_11;
}

GT_FUNCTION(0x08B8E05Cu, mGraphFace_object_size, Word, (Game &)) {
    return 3696u;
}

GT_FUNCTION(0x08B8E064u, mGraphFace_get_class, Word, (Game &game, Ptr<mGraphFace> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return mGraphFace_the_class(game);
    return value;
}

GT_FUNCTION(0x08B8E140u, func_08B8E140, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF2F0;
    return methods_08CBF2F0;
}

GT_FUNCTION(0x08B8E150u, func_08B8E150, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF2F0;
    operator_delete(game, self);
}

// 0x08B8E1A4
GT_FUNCTION(0x08B8E1A4u, func_08B8E1A4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D751E0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D751E0)) != 0u) {
        g_car_parameter_methods = methods_08CBF2D8;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D751E0));
    }
    return &g_car_parameter_methods;
}

GT_FUNCTION(0x08B8E21Cu, func_08B8E21C, Word, (Game &game, Ptr<Object_08B859C4_1> self)) {
    self->method_table = methods_08CBF2F0;
    return methods_08CBF2F0;
}

GT_FUNCTION(0x08B8E22Cu, func_08B8E22C, Void, (Game &game, Ptr<Object_08B859C4_1> self)) {
    self->method_table = methods_08CBF2F0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E23Cu, func_08B8E23C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF320;
    return methods_08CBF320;
}

GT_FUNCTION(0x08B8E24Cu, func_08B8E24C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF320;
    operator_delete(game, self);
}

// 0x08B8E2A0
GT_FUNCTION(0x08B8E2A0u, func_08B8E2A0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (s8_at(game, &g_car_object_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_car_object_is_ready))) != 0u) {
        g_car_object_methods = methods_08CBF308;
        cxa_guard_release(game, &g_car_object_is_ready);
    }
    return &g_car_object_methods;
}

GT_FUNCTION(0x08B8E318u, func_08B8E318, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF320;
    return methods_08CBF320;
}

GT_FUNCTION(0x08B8E328u, func_08B8E328, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF320;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E338u, Class_08CBF488_destroy, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B8E348u, Class_08CBF488_destroy_and_free, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E358u, func_08B8E358, Void, (Game &)) {
}

// call_second_virtual_if_present(object): the method at vtable offset 4 of the object (tail call, a0 unchanged) unless it is null.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (returns with v0 untouched).
GT_FUNCTION(0x08B8E360u, call_second_virtual_if_present, Void, (Game &game, Ptr<Object_08B8E360> object)) {
    if (object == 0u) return;
    {
        const Ptr<Object_08B8E360_table> table = object->method_table;
        const u32 method = table->method;
        call_address(game, method, {object});
    }
}

GT_FUNCTION(0x08B8E3A8u, Class_08CBF428_destroy, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08B8E3B8u, Class_08CBF428_destroy_and_free, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E3C8u, Class_08CBF518_destroy, Word, (Game &game, Ptr<Object_088F200C> self)) {
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08B8E3D8u, Class_08CBF518_destroy_and_free, Void, (Game &game, Ptr<Object_088F200C> self)) {
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E3E8u, Class_08CBF548_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF548;
    return methods_08CBF548;
}

GT_FUNCTION(0x08B8E3F8u, Class_08CBF548_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF548;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E408u, Class_08CBF4A0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF4A0;
    return methods_08CBF4A0;
}

GT_FUNCTION(0x08B8E418u, Class_08CBF4A0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF4A0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E428u, Class_08CBF578_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF578;
    return methods_08CBF578;
}

GT_FUNCTION(0x08B8E438u, Class_08CBF578_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E448u, Class_08CBF560_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF560;
    return methods_08CBF560;
}

GT_FUNCTION(0x08B8E458u, Class_08CBF560_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF560;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E468u, Class_08CBF500_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF500;
    return methods_08CBF500;
}

GT_FUNCTION(0x08B8E478u, Class_08CBF500_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF500;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E488u, Class_08CBF4D0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF4D0;
    return methods_08CBF4D0;
}

GT_FUNCTION(0x08B8E498u, Class_08CBF4D0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF4D0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E4A8u, func_08B8E4A8, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08B8E4B0u, Class_08CBF368_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF368;
    return methods_08CBF368;
}

GT_FUNCTION(0x08B8E4C0u, Class_08CBF368_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF368;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E4D0u, func_08B8E4D0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// fill_byte_range(first, last, value): every byte of [first, last) = *value; v0 = that byte (read even for an empty range).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): an empty range (v0 is still the byte: its lbu sits in the delay slot of the first beq).
GT_FUNCTION(0x08B8E4E0u, fill_byte_range, Void, (Game &game, u32 p, u32 last, Ptr<u8> source)) {
    const u32 value = *source;
    if (p == last) return;
    do {
        *Ptr<u8>{p} = static_cast<u8>(value);
        ++p;
    } while (p != last);
}

// Function-local static: built on first use.
GT_FUNCTION(0x08B8E510u, func_08B8E510, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75200->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75200))) != 0u) {
        g_08D75238 = data_static_type_info;
        g_08D75234 = data_08D7523C;
        g_08D75230 = 0u;
        cxa_guard_release(game, &g_08D75200);
    }
    return &g_08D75230;
}

GT_FUNCTION(0x08B8E584u, func_08B8E584, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

// release_object_block_range / release_object_block_range_2(first, last): release_object_and_block_3 / release_object_and_block(p) on every 8-byte slot of [first, last).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): every range the routes pass is empty (returns at once, v0 untouched): the loop (callee(p) with a0 = the slot, the
// slot advancing by 8 in the jal's delay slot, back while it differs from last) is checked against the asm only.
GT_FUNCTION(0x08B8E594u, release_object_block_range, Void, (Game &game, Ptr<Object_0888879C> p, u32 last, u32)) {
    GT_FRAME(0x10u);
    if (p == last) return;
    do {
        const Ptr<Object_0888879C> current = p;
        ++p;
        release_object_and_block_3(game, current);
    } while (p != last);
}

GT_FUNCTION(0x08B8E5D8u, release_object_block_range_2, Void, (Game &game, Ptr<Object_088875CC> p, u32 last, u32)) {
    GT_FRAME(0x10u);
    if (p == last) return;
    do {
        const Ptr<Object_088875CC> current = p;
        ++p;
        release_object_and_block(game, current);
    } while (p != last);
}

GT_FUNCTION(0x08B8E61Cu, func_08B8E61C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF5B0;
    return methods_08CBF5B0;
}

GT_FUNCTION(0x08B8E62Cu, func_08B8E62C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF5B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8E63Cu, func_08B8E63C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF350;
    return methods_08CBF350;
}

GT_FUNCTION(0x08B8E64Cu, func_08B8E64C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF350;
    operator_delete(game, self);
}

// Copies 8-byte records from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08B8E770u, copy_eight_byte_records, Void, (Game &game, Ptr<Object_08B8E770> src, Ptr<Object_08B8E770_1> end, Ptr<Object_08B8E770_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            dst->f0 = src->f0;
            dst->f4 = src->f4;
        }
        ++src;
        ++dst;
    }
}

GT_FUNCTION(0x08B8E808u, func_08B8E808, Word, (Game &game)) {
    GT_FRAME(0x10u);
    {
        if (g_linked_static_object_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_static_object_is_ready))) != 0u) {
            g_08D75254 = data_static_type_info;
            g_08D75250 = data_type_name;
            g_08D7524C->f0 = 0u;
            cxa_guard_release(game, &g_linked_static_object_is_ready);
        }
        return &g_08D7524C;
    }
}

// 0x08B8E8A8: the slot is not the guard's neighbour here (+0x3C from it).
GT_FUNCTION(0x08B8E8A8u, func_08B8E8A8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_screen_resources_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_screen_resources_is_ready)) != 0u) {
        g_screen_resources_methods = methods_08CBF338;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_screen_resources_is_ready));
    }
    return &g_screen_resources_methods;
}

// 0x08B8E920: likewise (+0x38).
GT_FUNCTION(0x08B8E920u, func_08B8E920, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75228 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75228)) != 0u) {
        g_08D75260 = methods_08CBF598;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75228));
    }
    return &g_08D75260;
}

// Class_08CBF458_call_child_virtual_method / Class_08CC5570_call_child_virtual_method / Class_08CC5750_call_child_virtual / Class_08CC5768_call_child_virtual(this): the vtable method at offset 4 of the child this[3].
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (v0 = 0, returns).
GT_FUNCTION(0x08B8EB80u, Class_08CBF458_call_child_virtual_method, Word, (Game &game, Ptr<Object_08B8EB80> self)) {
    const Ptr<Object_0889DB2C> child = self->child;
    if (child == 0u) return child;
    const Ptr<Object_08B8EB80_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {child}).v0;
}

GT_FUNCTION(0x08B8EBA4u, func_08B8EBA4, Word, (Game &game, Ptr<Object_08B8EBA4> self)) {
    self->method_table = methods_08CBF500;
    return methods_08CBF500;
}

GT_FUNCTION(0x08B8EBB4u, func_08B8EBB4, Void, (Game &game, Ptr<Object_08B8EBA4> self)) {
    self->method_table = methods_08CBF500;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EBC4u, func_08B8EBC4, Word, (Game &game, Ptr<Object_08B8EBC4> self)) {
    self->method_table = methods_08CBF4A0;
    return methods_08CBF4A0;
}

GT_FUNCTION(0x08B8EBD4u, func_08B8EBD4, Void, (Game &game, Ptr<Object_08B8EBC4> self)) {
    self->method_table = methods_08CBF4A0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EBE4u, func_08B8EBE4, Word, (Game &game, Ptr<Object_08B8EBE4> self)) {
    self->method_table = methods_08CBF4D0;
    return methods_08CBF4D0;
}

GT_FUNCTION(0x08B8EBF4u, func_08B8EBF4, Void, (Game &game, Ptr<Object_08B8EBE4> self)) {
    self->method_table = methods_08CBF4D0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EC04u, func_08B8EC04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF350;
    return methods_08CBF350;
}

GT_FUNCTION(0x08B8EC14u, func_08B8EC14, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF350;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EC24u, func_08B8EC24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF5B0;
    return methods_08CBF5B0;
}

GT_FUNCTION(0x08B8EC34u, func_08B8EC34, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF5B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EC44u, func_08B8EC44, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B8EC54u, func_08B8EC54, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B8EC64u, func_08B8EC64, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08B8EC74u, func_08B8EC74, Void, (Game &game, Ptr<Object_0886FA90> self)) {
    self->method_table = methods_08CBF428;
    operator_delete(game, self);
}

// Installs the object's three vtables.
GT_FUNCTION(0x08B8EC84u, set_vtable_pointers, Void, (Game &game, Ptr<Object_088F200C> self)) {
    self->method_table = methods_08CBF518;
    self->third_method_table = methods_08CBF560;
    self->second_method_table = methods_08CBF548;
}

// Clears two words and returns the object.
GT_FUNCTION(0x08B8ED64u, func_08B8ED64, Word, (Game &game, Ptr<Object_08B8EBA4> self)) {
    self->method_table = 0u;
    self->f4 = 0u;
    return self;
}

// func_08B8ED64 with other constants:
GT_FUNCTION(0x08B8ED74u, func_08B8ED74, Word, (Game &game, Ptr<Object_08B8EBE4> self)) {
    self->method_table = 0u;
    self->f4 = 0u;
    return self;
}

GT_FUNCTION(0x08B8ED84u, func_08B8ED84, Void, (Game &game, Ptr<Object_088D8B20_1> self)) {
    self->second_previous.previous = 0u;
    for (u32 at = 0; at <= 8u; at += 4u) put(game, self + at, 0u);
}

GT_FUNCTION(0x08B8EE9Cu, func_08B8EE9C, Word, (Game &game, Ptr<Object_08B8EB80> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08B8EEACu, func_08B8EEAC, Void, (Game &game, Ptr<Object_08B8EB80> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

// Function-local static: built on first use.
GT_FUNCTION(0x08B8EEBCu, func_08B8EEBC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75200->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75200))) != 0u) {
        g_08D75238 = data_static_type_info;
        g_08D75234 = data_08D7523C;
        g_08D75230 = 0u;
        cxa_guard_release(game, &g_08D75200);
    }
    return &g_08D75230;
}

GT_FUNCTION(0x08B8EF30u, func_08B8EF30, Word, (Game &game)) {
    return func_08B8EEBC(game);
}

// One-time construction of guarded static objects and their links.
GT_FUNCTION(0x08B8EF38u, get_linked_static_object, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_08D75158->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75158))) != 0u) {
        if (g_linked_static_object_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_linked_static_object_is_ready))) != 0u) {
            g_08D75254 = data_static_type_info;
            g_08D75250 = data_type_name;
            g_08D7524C->f0 = 0u;
            cxa_guard_release(game, &g_linked_static_object_is_ready);
        }
        g_08D75270 = &g_08D7524C;
        if (g_08D75138->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75138))) != 0u) {
            g_08D75248 = 0x00000000u;
            g_08D75244 = 0x00000000u;
            g_08D75240 = 0u;
            cxa_guard_release(game, &g_08D75138);
        }
        g_08D75274 = &g_08D75240;
        cxa_guard_release(game, &g_08D75158);
    }
    if (g_08D75150->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D75150))) != 0u) {
        g_08D7526C = data_static_type_info;
        g_08D75268 = &g_08D75270;
        g_08D75264->f0 = 0u;
        cxa_guard_release(game, &g_08D75150);
    }
    return &g_08D75264;
}

// cast_to_static_type(obj): the lazy initialisation of a chain of function-local statics, then a tail call. Nothing (v0 = 0) when obj is null. virtual_result = the virtual call obj->vtable[2](obj). Every static is guarded by a byte guard that cxa_guard_acquire(guard) claims (it answers 0 when the static needs no work) and cxa_guard_release(guard) releases. G1 = 0x08D75148 (the outer guard): when its byte is 0 and cxa_guard_acquire(G1) answers non-zero, B = 0x08D75158 is handled the same way and inside it C = 0x08D74FF0 (initialises the record 0x08D7524C = {0, 0x08D75258, 0x08CBF5C0}) and D = 0x08D75138 (the record 0x08D75240 = {0, 0, 0}); [0x08D75270] = 0x08D7524C always runs when B was claimed, and [0x08D75274] = 0x08D75240 just before cxa_guard_release(B); then E = 0x08D75150 (the record 0x08D75264 = {0, 0x08D75270, 0x08CBF5C0}); [0x08D75288] = 0x08D75264 and cxa_guard_release(G1) close the outer guard. Then F = 0x08D75140 (the record 0x08D7527C = {0, 0x08D75288, 0x08CBF5C8}). Tail call find_tree_node_with_extra(obj, virtual_result, 0x08D7527C, 0).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (obj == 0u) {`; `const auto guarded = [&](u32 guard) { return byte_u(rt, guard) == 0u && call_set(rt, ctx, 0x08B6441Cu, {guard}) != 0u...`; `const auto release = [&](u32 guard) { (void)call_set(rt, ctx, 0x08B64494u, {guard}); };`; `const auto record = [&](u32 at, u32 next, u32 table) {`; `if (byte_u(rt, kG1) == 0u && call_set(rt, ctx, 0x08B6441Cu, {kG1}) != 0u) {`; `if (guarded(kB)) {`; `if (guarded(kC)) {`; `if (guarded(kD)) {`; `if (guarded(kE)) {`; `if (guarded(kF)) {`.
GT_FUNCTION(0x08B8F080u, cast_to_static_type, Word, (Game &game, Ptr<Object_08B8E6C0> obj)) {
    GT_FRAME(0x20u);
    if (obj == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 target = obj->f0->f8;
    const u32 virtual_result = call_pointer(game, target, {obj}).v0;
    const auto guarded = [&](Ptr<u8> guard) { return *guard == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u; };
    const auto release = [&](u32 guard) { (void)cxa_guard_release(game, guard); };
    const auto record = [&](Ptr<Object_08B8F080_at_record> at, u32 next, u32 table) {
        at->f8 = table;
        at->f4 = next;
        at->f0 = 0u;
    };
    constexpr Ptr<u8> kG1 = pointer_cast<u8>(&g_08D75148);
    constexpr Ptr<u8> kB = pointer_cast<u8>(&g_08D75158);
    constexpr Ptr<u8> kC = pointer_cast<u8>(&g_linked_static_object_is_ready);
    constexpr Ptr<u8> kD = pointer_cast<u8>(&g_08D75138);
    constexpr Ptr<u8> kE = pointer_cast<u8>(&g_08D75150);
    constexpr u32 kF = &g_08D75140;
    if (*kG1 == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(kG1))) != 0u) {
        if (guarded(kB)) {
            if (guarded(kC)) {
                record(&g_08D7524C, data_type_name, data_static_type_info);
                release(kC);
            }
            g_08D75270 = &g_08D7524C;
            if (guarded(kD)) {
                g_08D75248 = 0u;
                g_08D75244 = 0u;
                g_08D75240 = 0u;
                release(kD);
            }
            g_08D75274 = &g_08D75240;
            release(kB);
        }
        if (guarded(kE)) {
            record(&g_08D75264, &g_08D75270, data_static_type_info);
            release(kE);
        }
        g_at_record_target = &g_08D75264;
        release(kG1);
    }
    if (guarded(kF)) {
        record(&g_at_record, &g_at_record_target, data_static_type_record);
        release(kF);
    }
    return find_tree_node_with_extra(game, obj, virtual_result, &g_at_record, 0u);
}

} // namespace gt::game
