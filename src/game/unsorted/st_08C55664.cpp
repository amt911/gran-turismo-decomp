// Structured rewrites of functions from 08C55664 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of an object with a sub-object at +8: initialises the sub-object with 0x08B65660, sets both vtables and clears
// the sub-object's flags and words. v0 = 0x08CDB174 (the object's vtable).
GT_FUNCTION(0x08C55664u, construct_stream_object_with_subobject, Word, (Game &game, Ptr<Object_08C55664> self)) {
    const Ptr<Object_08C55D38> sub = address_of(self->sub);
    GT_FRAME(0x10u);
    IosBase_construct(game, pointer_cast<Object_08B6534C>(sub));
    sub->method_table = methods_08CDB188;
    sub->f74 = 0u;
    sub->f84 = 0u;
    self->method_table = methods_08CDB174;
    self->f4 = 0u;
    sub->f70 = 0u;
    sub->f75 = 0u;
    sub->f78 = 0u;
    sub->f7C = 0u;
    sub->f80 = 0u;
    return methods_08CDB174;
}

// Sets the flag byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the sign-extended low byte of new_flag;
// the first time (byte +0x75 == 0) it calls 0x08C5477C(sub, 0x20), sets +0x75 = 1 and +0x74 = 0. v0 = this.
GT_FUNCTION(0x08C556D0u, set_fill_char_2, Word, (Game &game, Ptr<u32> self, u32 new_flag)) {
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(new_flag & 0xFFu)));
    GT_FRAME(0x10u);
    const Ptr<Object_08C556D0_object> object = self + word(game, *self - 0xCu);
    const u32 flag = object->f75;
    if (flag == 0u) {
        func_08C5477C(game, object, 0x20u);
        object->f75 = 1u;
        object->f74 = 0u;
    }
    object->f74 = value;
    return self;
}

// Constructor: vtable 0x08CDB838 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60910(this).
GT_FUNCTION(0x08C5D3C8u, Moneypunct_construct_5, Word, (Game &game, Ptr<Object_08B60910> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB838;
    self->money_punctuation = 0u;
    return initialize_money_punctuation(game, self);
}

// Constructor: vtable 0x08CDB838 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60910(this).
GT_FUNCTION(0x08C5D420u, Moneypunct_construct_6, Word, (Game &game, Ptr<Object_08B60910> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB838;
    self->money_punctuation = 0u;
    return initialize_money_punctuation(game, self);
}

// Constructor: vtable 0x08CDB800 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60C98(this).
GT_FUNCTION(0x08C5D5F8u, MoneypunctInternational_construct_5, Word, (Game &game, Ptr<Object_08B60A94> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB800;
    self->inner = 0u;
    return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(self));
}

// Constructor: vtable 0x08CDB800 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60C98(this).
GT_FUNCTION(0x08C5D650u, MoneypunctInternational_construct_6, Word, (Game &game, Ptr<Object_08B60A94> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB800;
    self->inner = 0u;
    return initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(self));
}

// Constructor: vtable 0x08CDB798 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60DB8(this).
GT_FUNCTION(0x08C5D9C8u, Numpunct_construct_5, Word, (Game &game, Ptr<Object_08B60F40> self, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB798;
    self->inner = 0u;
    return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
}

// Constructor: vtable 0x08CDB798 at 0, (raw_flag != 0) at +4, +8 cleared, then the base constructor 0x08B60DB8(this).
GT_FUNCTION(0x08C5DA20u, Numpunct_construct_6, Word, (Game &game, Ptr<Object_08B60F40> self, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB798;
    self->inner = 0u;
    return initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(self));
}

// Constructor: vtable 0x08CDB7F0 at 0, (raw_flag != 0) at +4, a1 at +8, the result of 0x08B5C274() at +0x10, then 0x08B610C0(this, 0).
GT_FUNCTION(0x08C5DC90u, Timepunct_construct_4, Word, (Game &game, Ptr<Object_08B610C0> object, Ptr<Object_08C5A260> second, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    object->f4 = flag;
    object->method_table = methods_08CDB7F0;
    object->string_table = second;
    const Ptr<Object_0880D054_2> made = func_08B5C274(game);
    object->previous_object = made;
    return initialize_string_table(game, object);
}

// Constructor: vtable 0x08CDB870 at 0, (name != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
GT_FUNCTION(0x08C5E0C8u, Messages_construct, Word, (Game &game, Ptr<Object_08C5A5F4> self, u32 name)) {
    const u32 flag = name != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB870;
    const u32 member = get_or_init_global_word(game);
    self->member = member;
    return member;
}

// Constructor: vtable 0x08CDB870 at 0, (raw_flag != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
GT_FUNCTION(0x08C5E2F0u, Messages_construct_3, Word, (Game &game, Ptr<Object_08C5A5F4> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB870;
    const u32 member = get_or_init_global_word(game);
    self->member = member;
    return member;
}

// Constructor: vtable 0x08CDB870 at 0, (raw_flag != 0) at +4, then 0x08B5C230(this) whose result goes at +8.
GT_FUNCTION(0x08C5E348u, Messages_construct_4, Word, (Game &game, Ptr<Object_08C5A5F4> self, u32, u32, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x10u);
    self->f4 = flag;
    self->method_table = methods_08CDB870;
    const u32 member = get_or_init_global_word(game);
    self->member = member;
    return member;
}

} // namespace gt::game
