// Functions from 08C58000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The second argument sign-extended from a byte.
GT_FUNCTION(0x08C58894u, Ctype_do_widen_one, Word, (Game &, u32, u32 byte_value)) {
    const auto value = static_cast<s8>(byte_value);
    return static_cast<u32>(static_cast<s32>(value));
}

// Ctype_do_widen_one with other constants:
GT_FUNCTION(0x08C588CCu, Ctype_do_narrow_one, Word, (Game &, u32, u32 byte_value)) {
    const auto value = static_cast<s8>(byte_value);
    return static_cast<u32>(static_cast<s32>(value));
}

GT_FUNCTION(0x08C58904u, func_08C58904, Word, (Game &game, Ptr<Object_08C58904> self)) {
    const Ptr<Object_08C58904_table> table = self->method_table;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->method, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58928u, func_08C58928, Word, (Game &game, Ptr<Object_08C58928> self)) {
    const Ptr<Object_08C58928_table> table = self->f0;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->method, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C5894Cu, return_virtual_result, Word, (Game &game, u32 self, Ptr<Object_08C5894C_1> object)) {
    const Ptr<Object_08C5894C_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5897Cu, return_virtual_result_2, Word, (Game &game, u32 self, Ptr<Object_08C5897C_1> object)) {
    const Ptr<Object_08C5897C_table> table = object->f0;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C589ACu, return_virtual_result_3, Word, (Game &game, u32 self, Ptr<Object_08C589AC_1> object)) {
    const Ptr<Object_08C589AC_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C589DCu, func_08C589DC, Word, (Game &game, u32 self, Ptr<Object_08C589DC_1> object)) {
    const Ptr<Object_08C589DC_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    call_address(game, target, {self});
    return self;
}

// func_088FBAEC with other constants:
GT_FUNCTION(0x08C58A0Cu, func_08C58A0C, Word, (Game &game, Ptr<Object_08C58A0C> self)) {
    const Ptr<Object_08C58A0C_vtable> vtable = self->method_table;
    const u32 method = vtable->f20;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C58A20u, func_08C58A20, Word, (Game &game, Ptr<Object_08C58A20> value)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08C58A20> self = value;
        const u32 packed = call_pointer(game, self->method_table->f24, {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

GT_FUNCTION(0x08C58A90u, func_08C58A90, Word, (Game &game, Ptr<Object_08C58A90> value)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08C58A90> self = value;
        const u32 packed = call_pointer(game, self->method_table->f28, {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B00u, Moneypunct_do_decimal_point, Word, (Game &game, Ptr<Object_08C58B00> self)) {
    const Ptr<Object_08C58B00_owner> owner = self->owner;
    return static_cast<u32>(owner->decimal_point);
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B0Cu, Moneypunct_do_thousands_sep, Word, (Game &game, Ptr<Object_08C58B0C> self)) {
    const Ptr<Object_08C58B0C_owner> owner = self->owner;
    return static_cast<u32>(owner->thousands_sep);
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58B18u, Moneypunct_do_frac_digits, Word, (Game &game, Ptr<Object_08C58B18> self)) {
    const Ptr<Object_08C58B18_owner> owner = self->owner;
    return owner->frac_digits;
}

// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58B24u, Moneypunct_do_pos_format, Word, (Game &game, Ptr<Object_08C58B24> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C58B24_inner> inner = self->inner;
    put(game, frame.at(0u), inner->pos_format);
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58B60u, Moneypunct_do_neg_format, Word, (Game &game, Ptr<Object_08C58B60> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C58B60_inner> inner = self->inner;
    put(game, frame.at(0u), inner->f34);
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

GT_FUNCTION(0x08C58B9Cu, func_08C58B9C, Word, (Game &game, Ptr<Object_08C58B9C> self)) {
    const Ptr<Object_08C58B9C_table> table = self->f0;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->method, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58BC0u, func_08C58BC0, Word, (Game &game, Ptr<Object_08C58BC0> self)) {
    const Ptr<Object_08C58BC0_table> table = self->method_table;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->method, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C58BE4u, func_08C58BE4, Word, (Game &game, u32 self, Ptr<Object_08C58BE4_1> object)) {
    const Ptr<Object_08C58BE4_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C14u, func_08C58C14, Word, (Game &game, u32 self, Ptr<Object_08C58C14_1> object)) {
    const Ptr<Object_08C58C14_table> table = object->method_table;
    const u32 target = table->f14;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C44u, func_08C58C44, Word, (Game &game, u32 self, Ptr<Object_08C58C44_1> object)) {
    const Ptr<Object_08C58C44_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58C74u, func_08C58C74, Word, (Game &game, u32 self, Ptr<Object_08C58C74_1> object)) {
    const Ptr<Object_08C58C74_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C58CA4u, func_08C58CA4, Word, (Game &game, Ptr<Object_08C58CA4> self)) {
    const Ptr<Object_08C58CA4_vtable> vtable = self->f0;
    const u32 method = vtable->f20;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C58CB8u, func_08C58CB8, Word, (Game &game, Ptr<Object_08C58CB8> value)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08C58CB8> self = value;
        const u32 packed = call_pointer(game, self->method_table->f24, {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

GT_FUNCTION(0x08C58D28u, func_08C58D28, Word, (Game &game, Ptr<Object_08C58D28> value)) {
    GT_FRAME(0x30u);
    {
        u32 slot = frame.at(0x0u);
        const Ptr<Object_08C58D28> self = value;
        const u32 packed = call_pointer(game, self->f0->f28, {self}).v0;
        put(game, slot, packed);
        return u8_at(game, slot) | (u8_at(game, slot + 1u) << 8) | (u8_at(game, slot + 2u) << 16) | (u8_at(game, slot + 3u) << 24);
    }
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58D98u, MoneypunctInternational_do_decimal_point, Word, (Game &game, Ptr<Object_08C58D98> self)) {
    const Ptr<Object_08C58D98_owner> owner = self->owner;
    return static_cast<u32>(owner->f11);
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58DA4u, MoneypunctInternational_do_thousands_sep, Word, (Game &game, Ptr<Object_08C58DA4> self)) {
    const Ptr<Object_08C58DA4_owner> owner = self->owner;
    return static_cast<u32>(owner->thousands_sep);
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C58DB0u, MoneypunctInternational_do_frac_digits, Word, (Game &game, Ptr<Object_08C58DB0> self)) {
    const Ptr<Object_08C58DB0_owner> owner = self->owner;
    return owner->frac_digits;
}

// Reads the word at *(self+8) + 0x30 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58DBCu, MoneypunctInternational_do_pos_format, Word, (Game &game, Ptr<Object_08C58DBC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C58DBC_inner> inner = self->inner;
    put(game, frame.at(0u), inner->pos_format);
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

// Reads the word at *(self+8) + 0x34 and returns it assembled byte by byte (the original's byte-load idiom).
GT_FUNCTION(0x08C58DF8u, MoneypunctInternational_do_neg_format, Word, (Game &game, Ptr<Object_08C58DF8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C58DF8_inner> inner = self->f8;
    put(game, frame.at(0u), inner->neg_format);
    const u32 b0 = u8_at(game, frame.at(0u));
    const u32 b1 = u8_at(game, frame.at(1u));
    const u32 b2 = u8_at(game, frame.at(2u));
    const u32 b3 = u8_at(game, frame.at(3u));
    return b0 | (b1 << 8u) | (b2 << 16u) | (b3 << 24u);
}

GT_FUNCTION(0x08C59174u, func_08C59174, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB890;
    return destroy_moneypunct_byname_base(game, self);
}

GT_FUNCTION(0x08C59184u, MoneypunctByname_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB890;
    return destroy_moneypunct_byname_base(game, self);
}

GT_FUNCTION(0x08C59194u, MoneypunctByname_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB890;
    {
        GT_FRAME(0x10u);
        destroy_moneypunct_byname_base(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C591C8u, func_08C591C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB8C8;
    return destroy_moneypunct_international_base(game, self);
}

GT_FUNCTION(0x08C591D8u, MoneypunctInternationalByname_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB8C8;
    return destroy_moneypunct_international_base(game, self);
}

GT_FUNCTION(0x08C591E8u, MoneypunctInternationalByname_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB8C8;
    {
        GT_FRAME(0x10u);
        destroy_moneypunct_international_base(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C592D4u, func_08C592D4, Word, (Game &game, Ptr<Object_08C592D4> self)) {
    self->method_table = methods_08CDB900;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C592E4u, MoneyGet_destroy, Word, (Game &game, Ptr<Object_08C592D4> self)) {
    self->method_table = methods_08CDB900;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C592F4u, MoneyGet_destroy_and_free, Void, (Game &game, Ptr<Object_08C592D4> self)) {
    self->method_table = methods_08CDB900;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C593D8u, func_08C593D8, Word, (Game &game, Ptr<Object_08C593D8> self)) {
    self->method_table = methods_08CDB918;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C593E8u, MoneyPut_destroy, Word, (Game &game, Ptr<Object_08C593D8> self)) {
    self->method_table = methods_08CDB918;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C593F8u, MoneyPut_destroy_and_free, Void, (Game &game, Ptr<Object_08C593D8> self)) {
    self->method_table = methods_08CDB918;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C594CCu, func_08C594CC, Word, (Game &game, Ptr<Object_08C594CC> self)) {
    const Ptr<Object_08C594CC_table> table = self->method_table;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->f8, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C594F0u, func_08C594F0, Word, (Game &game, Ptr<Object_08C594F0> self)) {
    const Ptr<Object_08C594F0_table> table = self->method_table;
    GT_FRAME(0x10u);
    const u32 result = call_pointer(game, table->method, {self}).v0;
    return result;
}

GT_FUNCTION(0x08C59514u, func_08C59514, Word, (Game &game, u32 self, Ptr<Object_08C59514_1> object)) {
    const Ptr<Object_08C59514_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C59544u, func_08C59544, Word, (Game &game, u32 self, Ptr<Object_08C59544_1> object)) {
    const Ptr<Object_08C59544_table> table = object->method_table;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C59574u, func_08C59574, Word, (Game &game, u32 self, Ptr<Object_08C59574_1> object)) {
    const Ptr<Object_08C59574_table> table = object->f0;
    const u32 target = table->method;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C595A4u, Numpunct_do_decimal_point, Word, (Game &game, Ptr<Object_08C595A4> self)) {
    const Ptr<Object_08C595A4_owner> owner = self->owner;
    return static_cast<u32>(owner->f24);
}

// Reads a field of the object's owner (+8).
GT_FUNCTION(0x08C595B0u, Numpunct_do_thousands_sep, Word, (Game &game, Ptr<Object_08C595B0> self)) {
    const Ptr<Object_08C595B0_owner> owner = self->owner;
    return static_cast<u32>(owner->thousands_sep);
}

GT_FUNCTION(0x08C59720u, func_08C59720, Word, (Game &game, Ptr<Object_08B60EDC> self)) {
    self->method_table = methods_08CDB930;
    return destroy_numpunct_byname_base(game, self);
}

GT_FUNCTION(0x08C59730u, NumpunctByname_destroy, Word, (Game &game, Ptr<Object_08B60EDC> self)) {
    self->method_table = methods_08CDB930;
    return destroy_numpunct_byname_base(game, self);
}

GT_FUNCTION(0x08C59740u, NumpunctByname_destroy_and_free, Void, (Game &game, Ptr<Object_08B60EDC> self)) {
    self->method_table = methods_08CDB930;
    {
        GT_FRAME(0x10u);
        destroy_numpunct_byname_base(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C59B3Cu, func_08C59B3C, Word, (Game &game, Ptr<Object_08C59B3C> self)) {
    self->method_table = methods_08CDB958;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C59B4Cu, NumGet_destroy, Word, (Game &game, Ptr<Object_08C59B3C> self)) {
    self->method_table = methods_08CDB958;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C59B5Cu, NumGet_destroy_and_free, Void, (Game &game, Ptr<Object_08C59B3C> self)) {
    self->method_table = methods_08CDB958;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C59E90u, func_08C59E90, Word, (Game &game, Ptr<Object_08C59E90> self)) {
    self->method_table = methods_08CDB998;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C59EA0u, NumPut_destroy, Word, (Game &game, Ptr<Object_08C59E90> self)) {
    self->method_table = methods_08CDB998;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C59EB0u, NumPut_destroy_and_free, Void, (Game &game, Ptr<Object_08C59E90> self)) {
    self->method_table = methods_08CDB998;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Copies a pair out of the object.
GT_FUNCTION(0x08C59EE4u, func_08C59EE4, Void, (Game &game, Ptr<Object_08C59EE4> self, Ptr<Object_08C59EE4_1> out)) {
    const Ptr<Object_08C59EE4_source> source = self->f8;
    const u32 answer = source->answer;
    out->answer = answer;
    const u32 value = source->fC;
    out->f4 = value;
}

// Copies the two words at +10/+14 of the object at *(self+8) into object.
GT_FUNCTION(0x08C59EFCu, func_08C59EFC, Word, (Game &game, Ptr<Object_08C59EFC> self, Ptr<Object_08C59EFC_1> object)) {
    const Ptr<Object_08C59EFC_obj> obj = self->f8;
    const u32 first = obj->f10;
    object->f0 = first;
    const u32 second = obj->f14;
    object->f4 = second;
    return first;
}

// Copies the two words at +18/+1C of the object at *(self+8) into object.
GT_FUNCTION(0x08C59F14u, func_08C59F14, Word, (Game &game, Ptr<Object_08C59F14> self, Ptr<Object_08C59F14_1> object)) {
    const Ptr<Object_08C59F14_obj> obj = self->f8;
    const u32 first = obj->f18;
    object->f0 = first;
    const u32 second = obj->f1C;
    object->f4 = second;
    return first;
}

GT_FUNCTION(0x08C59F2Cu, func_08C59F2C, Void, (Game &)) {
}

// Copies the two words at +20/+24 of the object at *(self+8) into object.
GT_FUNCTION(0x08C59F34u, func_08C59F34, Word, (Game &game, Ptr<Object_08C59F34> self, Ptr<Object_08C59F34_1> object)) {
    const Ptr<Object_08C59F34_obj> obj = self->f8;
    const u32 first = obj->f20;
    object->f0 = first;
    const u32 second = obj->f24;
    object->f4 = second;
    return first;
}

// Copies the seven words at +0x2C of the attached object out.
GT_FUNCTION(0x08C59F4Cu, copy_seven_source_words, Void, (Game &game, Ptr<Object_08C59F4C> self, Ptr<u32> out)) {
    const Ptr<Object_08C59F4C_source> source = self->source;
    for (u32 i = 0; i != 0x7u; ++i) {
        const u32 answer = source->f2C[i];
        out[i] = answer;
    }
}

// Copies seven words (0x48..0x60) from this[8] into a1.
GT_FUNCTION(0x08C59F8Cu, copy_seven_source_words_2, Void, (Game &game, Ptr<Object_08C59F8C> self, Ptr<Object_08C59F8C_1> dest)) {
    const Ptr<Object_08C59F8C_source> source = self->source;
    dest->f0 = source->f48;
    dest->f4 = source->f4C;
    dest->f8 = source->f50;
    dest->fC = source->f54;
    dest->f10 = source->f58;
    dest->f14 = source->f5C;
    dest->f18 = source->f60;
}

// Copies 12 words from the object's +0x94 field block into the output.
GT_FUNCTION(0x08C5A034u, copy_twelve_source_words_2, Void, (Game &game, Ptr<Object_08C5A034> self, u32 out)) {
    const u32 source = self->f8;
    for (u32 offset = 0x0u; offset <= 0x2Cu; offset += 0x4u) put(game, out + offset, word(game, source + 0x94u + offset));
}

GT_FUNCTION(0x08C5A260u, func_08C5A260, Word, (Game &game, Ptr<Object_08C5A260> self)) {
    self->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    return func_08B5C280(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08C5A270u, TimepunctCache_destroy, Word, (Game &game, Ptr<Object_08C5A260> self)) {
    self->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    return func_08B5C280(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08C5A280u, TimepunctCache_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A260> self)) {
    self->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A310u, func_08C5A310, Word, (Game &game, Ptr<Object_08C5A310> self)) {
    self->method_table = methods_08CDB9C8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A320u, TimePut_destroy, Word, (Game &game, Ptr<Object_08C5A310> self)) {
    self->method_table = methods_08CDB9C8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A330u, TimePut_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A310> self)) {
    self->method_table = methods_08CDB9C8;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A364u, func_08C5A364, Word, (Game &game, Ptr<Object_08C5A364> self)) {
    const Ptr<Object_08C5A364_vtable> vtable = self->vtable;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C5A530u, func_08C5A530, Word, (Game &game, Ptr<Object_08C5A530> self)) {
    self->method_table = methods_08CDB9F8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A540u, TimeGet_destroy, Word, (Game &game, Ptr<Object_08C5A530> self)) {
    self->method_table = methods_08CDB9F8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A550u, TimeGet_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A530> self)) {
    self->method_table = methods_08CDB9F8;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A584u, TimeGet_do_date_order, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5A58Cu, func_08C5A58C, Word, (Game &game, Ptr<Object_08C5A58C> self)) {
    const Ptr<Object_08C5A58C_vtable> vtable = self->vtable;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C5A5A0u, func_08C5A5A0, Word, (Game &game, Ptr<Object_08C5A5A0> self)) {
    const Ptr<Object_08C5A5A0_vtable> vtable = self->vtable;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C5A5B4u, func_08C5A5B4, Word, (Game &game, u32 self, Ptr<Object_08C5A5B4_1> object)) {
    const Ptr<Object_08C5A5B4_table> table = object->table;
    const u32 target = table->target;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5A5F4u, func_08C5A5F4, Word, (Game &game, Ptr<Object_08C5A5F4> self)) {
    self->method_table = methods_08CDB870;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->member));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A648u, Messages_destroy, Word, (Game &game, Ptr<Object_08C5A5F4> self)) {
    self->method_table = methods_08CDB870;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->member));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5A69Cu, Messages_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A5F4> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDB870;
            func_08B61BC8(game, address_of(self->member));
            func_08B5C280(game, address_of(self->method_table));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A6F8u, Messages_do_open, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C5A700u, Messages_do_close, Void, (Game &)) {
}

GT_FUNCTION(0x08C5A708u, func_08C5A708, Word, (Game &game, Ptr<Object_08C5A708> self)) {
    self->method_table = methods_08CDBA48;
    return func_08C5A5F4(game, pointer_cast<Object_08C5A5F4>(self));
}

GT_FUNCTION(0x08C5A718u, MessagesByname_destroy, Word, (Game &game, Ptr<Object_08C5A708> self)) {
    self->method_table = methods_08CDBA48;
    return func_08C5A5F4(game, pointer_cast<Object_08C5A5F4>(self));
}

GT_FUNCTION(0x08C5A728u, MessagesByname_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A708> self)) {
    self->method_table = methods_08CDBA48;
    {
        GT_FRAME(0x10u);
        func_08C5A5F4(game, pointer_cast<Object_08C5A5F4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A75Cu, func_08C5A75C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB738;
    return destroy_ctype_byname_base(game, pointer_cast<Object_08B64CD0>(self));
}

GT_FUNCTION(0x08C5A76Cu, CtypeByname_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB738;
    return destroy_ctype_byname_base(game, pointer_cast<Object_08B64CD0>(self));
}

GT_FUNCTION(0x08C5A77Cu, CtypeByname_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDB738;
    {
        GT_FRAME(0x10u);
        destroy_ctype_byname_base(game, pointer_cast<Object_08B64CD0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A7B0u, CodecvtByname_construct, Word, (Game &game, Ptr<Object_08C5A7B0> self, Ptr<u8> flag, u32 name)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    Codecvt_construct_3(game, pointer_cast<Object_08B646D8>(self), name);
    self->method_table = methods_08CDBA68;
    if ((result = gt_libc_strcmp(game, flag, table_byname_text)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, text_08CB57E8)) != 0u) {
            func_08B61BC8(game, address_of(self->f8));
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5A86Cu, CodecvtByname_construct_2, Word, (Game &game, Ptr<Object_08C5A7B0> self, Ptr<u8> flag, u32 name)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    Codecvt_construct_3(game, pointer_cast<Object_08B646D8>(self), name);
    self->method_table = methods_08CDBA68;
    if ((result = gt_libc_strcmp(game, flag, table_byname_text)) != 0u) {
        if ((result = gt_libc_strcmp(game, flag, text_08CB57E8)) != 0u) {
            func_08B61BC8(game, address_of(self->f8));
            return func_08B61B90(game, self + 8u, flag);
        }
    }
    return result;
}

GT_FUNCTION(0x08C5A928u, func_08C5A928, Word, (Game &game, Ptr<Object_08C5A7B0> self)) {
    self->method_table = methods_08CDBA68;
    return destroy_codecvt_byname_base(game, pointer_cast<Object_08B648FC>(self));
}

GT_FUNCTION(0x08C5A938u, CodecvtByname_destroy, Word, (Game &game, Ptr<Object_08C5A7B0> self)) {
    self->method_table = methods_08CDBA68;
    return destroy_codecvt_byname_base(game, pointer_cast<Object_08B648FC>(self));
}

GT_FUNCTION(0x08C5A948u, CodecvtByname_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A7B0> self)) {
    self->method_table = methods_08CDBA68;
    {
        GT_FRAME(0x10u);
        destroy_codecvt_byname_base(game, pointer_cast<Object_08B648FC>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5A97Cu, Collate_construct, Word, (Game &game, Ptr<Object_08C5A97C> self, u32 argument, u32 flag)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    {
        const u32 argument_slot = frame.at(0x0u);
        self->f4 = flag != 0u ? 1u : 0u;
        self->method_table = methods_08CDB7C0;
        put(game, argument_slot, argument);
        self->f8 = (result = func_08B61BD0(game));
    }
    return result;
}

// Virtual call through the object's first word: calls slot +8 of *(*a0) with a0.
GT_FUNCTION(0x08C5A9DCu, func_08C5A9DC, Void, (Game &game, Ptr<Object_08C5A9DC> self)) {
    const Ptr<Object_08C5A9DC_vtable> vtable = self->vtable;
    const u32 fn = vtable->function;
    call_address(game, fn, {self});
}

GT_FUNCTION(0x08C5A9F0u, func_08C5A9F0, Word, (Game &game, u32 self, Ptr<Object_08C5A9F0_1> object)) {
    const Ptr<Object_08C5A9F0_table> table = object->table;
    const u32 target = table->target;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08C5AA20u, func_08C5AA20, Word, (Game &game, Ptr<Object_08C5AA20> self)) {
    const Ptr<Object_08C5AA20_vtable> vtable = self->vtable;
    const u32 method = vtable->method;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

GT_FUNCTION(0x08C5AA34u, func_08C5AA34, Word, (Game &game, Ptr<Object_08C5A97C> self)) {
    self->method_table = methods_08CDB7C0;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->f8));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5AA88u, Collate_destroy, Word, (Game &game, Ptr<Object_08C5A97C> self)) {
    self->method_table = methods_08CDB7C0;
    {
        GT_FRAME(0x10u);
        func_08B61BC8(game, address_of(self->f8));
    }
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5AADCu, Collate_destroy_and_free, Void, (Game &game, Ptr<Object_08C5A97C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CDB7C0;
            func_08B61BC8(game, address_of(self->f8));
            func_08B5C280(game, address_of(self->method_table));
        }
    }
    operator_delete(game, self);
}

// Rotate-and-add hash of the signed bytes from a1 to a2; 0 for an empty range.
GT_FUNCTION(0x08C5AB38u, Collate_do_hash, Word, (Game &game, u32, u32 at, u32 end)) {
    u32 hash = 0u;
    if (at < end) {
        do {
            const u32 byte = static_cast<u32>(*Ptr<s8>{at});
            hash = std::rotr(hash, 25);
            ++at;
            hash = byte + hash;
        } while (at != end);
    }
    return hash;
}

GT_FUNCTION(0x08C5AB68u, get_locale_entry_or_default, Word, (Game &game, Ptr<Object_08C5AB68> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5AB68_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5ABC4u, func_08C5ABC4, Word, (Game &game, Ptr<Object_08C5ABC4> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_money_parse_facet);
    const Ptr<Object_08C5ABC4_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AC20u, func_08C5AC20, Word, (Game &game, Ptr<Object_08C5AC20> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_money_format_facet);
    const Ptr<Object_08C5AC20_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AC7Cu, func_08C5AC7C, Word, (Game &game, Ptr<Object_08C5AC7C> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C5AC7C_table> table = self->f0;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5ACD8u, func_08C5ACD8, Word, (Game &game, Ptr<Object_08C5ACD8> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_1);
    const Ptr<Object_08C5ACD8_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AD34u, func_08C5AD34, Word, (Game &game, Ptr<Object_08C5AD34> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_entry_c);
    const Ptr<Object_08C5AD34_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AD90u, func_08C5AD90, Word, (Game &game, Ptr<Object_08C5AD90> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_b);
    const Ptr<Object_08C5AD90_table> table = self->f0;
    const Ptr<u32> entries = table->f4;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5ADECu, func_08C5ADEC, Word, (Game &game, Ptr<Object_08C5ADEC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_a);
    const Ptr<Object_08C5ADEC_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AE48u, func_08C5AE48, Word, (Game &game, Ptr<Object_08C5AE48> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_d);
    const Ptr<Object_08C5AE48_table> table = self->f0;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AEA4u, func_08C5AEA4, Word, (Game &game, Ptr<Object_08C5AEA4> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_c);
    const Ptr<Object_08C5AEA4_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AF00u, func_08C5AF00, Word, (Game &game, Ptr<Object_08C5AF00> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_f);
    const Ptr<Object_08C5AF00_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->f8) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AF5Cu, func_08C5AF5C, Word, (Game &game, Ptr<Object_08C5AF5C> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_e);
    const Ptr<Object_08C5AF5C_table> table = self->table;
    const Ptr<u32> entries = table->f4;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5AFB8u, func_08C5AFB8, Word, (Game &game, Ptr<Object_08C5AFB8> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_last_object);
    const Ptr<Object_08C5AFB8_table> table = self->table;
    const Ptr<u32> entries = table->entries;
    if (index < table->count) {
        const u32 entry = entries[index];
        if (entry != 0u) return entry;
    }
    throw_bad_cast(game);
    return 0u;  // never reached
}

GT_FUNCTION(0x08C5B014u, func_08C5B014, Word, (Game &game, Ptr<Object_08C5B014> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_2);
    const Ptr<Object_08C5B014_table> table = self->f0;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B09Cu, func_08C5B09C, Word, (Game &game, Ptr<Object_08C5B09C> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_1);
    const Ptr<Object_08C5B09C_table> table = self->f0;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B124u, func_08C5B124, Word, (Game &game, Ptr<Object_08C5B124> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_entry_c);
    const Ptr<Object_08C5B124_table> table = self->f0;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B1ACu, func_08C5B1AC, Word, (Game &game, Ptr<Object_08C5B1AC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_number_format_facet);
    const Ptr<Object_08C5B1AC_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B234u, func_08C5B234, Word, (Game &game, Ptr<Object_08C5B234> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_b);
    const Ptr<Object_08C5B234_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->f8) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B2BCu, func_08C5B2BC, Word, (Game &game, Ptr<Object_08C5B2BC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_a);
    const Ptr<Object_08C5B2BC_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B344u, func_08C5B344, Word, (Game &game, Ptr<Object_08C5B344> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_money_parse_facet);
    const Ptr<Object_08C5B344_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->f8) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B3CCu, func_08C5B3CC, Word, (Game &game, Ptr<Object_08C5B3CC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_d);
    const Ptr<Object_08C5B3CC_table> table = self->f0;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B454u, func_08C5B454, Word, (Game &game, Ptr<Object_08C5B454> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_c);
    const Ptr<Object_08C5B454_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B4DCu, func_08C5B4DC, Word, (Game &game, Ptr<Object_08C5B4DC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5B4DC_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B564u, func_08C5B564, Word, (Game &game, Ptr<Object_08C5B564> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_f);
    const Ptr<Object_08C5B564_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B5ECu, func_08C5B5EC, Word, (Game &game, Ptr<Object_08C5B5EC> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_plain_e);
    const Ptr<Object_08C5B5EC_table> table = self->table;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B674u, func_08C5B674, Word, (Game &game, Ptr<Object_08C5B674> self)) {
    GT_FRAME(0x10u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_last_object);
    const Ptr<Object_08C5B674_table> table = self->f0;
    u32 value = table->f4;
    if (index >= table->count) {
        return 0u;
    }
    value = word(game, value + index * 4u);
    return value != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C5B6FCu, CodecvtAbstractBase_destroy, Word, (Game &game, Ptr<Object_08B648FC> self)) {
    self->method_table = methods_08CDB768;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5B70Cu, CodecvtAbstractBase_destroy_and_free, Void, (Game &game, Ptr<Object_08B648FC> self)) {
    self->method_table = methods_08CDB768;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5B740u, CtypeAbstractBase_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBAE8;
    return func_08B5C280(game, self);
}

GT_FUNCTION(0x08C5B750u, CtypeAbstractBase_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDBAE8;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, self);
    }
    operator_delete(game, self);
}

// 0x08C5B784: writes a1 into the buffer that ends at a0, back to front, and returns how many characters it wrote.
// The base comes from a3 & 0x4A: 0x40 is octal (digits from a2 + 4, three bits at a time), 8 is hexadecimal (digits
// from a2 + 4, or a2 + 0x14 when a3 has bit 14, four bits at a time), anything else decimal (digits from a2 + 4,
// divided by ten through 0xCCCCCCCD).
GT_FUNCTION(0x08C5B784u, format_integer_backwards, Word, (Game &game, Ptr<u8> buffer, u32 value, Ptr<Object_08C5B784_2> table, u32 flags)) {
    const u32 base = flags & 0x4Au;
    u32 cursor = buffer;
    if (base == 0x40u) {
        do {
            const u32 digit = value & 7u;
            cursor -= 1u;
            *Ptr<u8>{cursor} = table->digit_characters[digit];
            value >>= 3;
        } while (value != 0u);
    } else if (base == 8u) {
        const u32 offset = (flags & 0x4000u) == 0u ? 4u : 0x14u;
        do {
            const u32 digit = value & 0xFu;
            cursor -= 1u;
            *Ptr<u8>{cursor} = u8_at(game, table + offset + digit);
            value >>= 4;
        } while (value != 0u);
    } else {
        do {
            const u64 product = static_cast<u64>(value) * 0xCCCCCCCDu;
            const u32 quotient = static_cast<u32>(product >> 32) >> 3;
            const u32 digit = value - quotient * 10u;
            cursor -= 1u;
            *Ptr<u8>{cursor} = table->digit_characters[digit];
            value = quotient;
        } while (value != 0u);
    }
    return buffer - cursor;
}

// func_08B1284C with other constants:
GT_FUNCTION(0x08C5B99Cu, func_08C5B99C, Word, (Game &game, u32, Ptr<Object_08C5B99C_1> object)) {
    return object->f0;
}

GT_FUNCTION(0x08C5BCC4u, func_08C5BCC4, Word, (Game &game, Ptr<Object_08C5A310> self)) {
    self->method_table = methods_08CDB9C8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5BCD4u, TimePutByname_destroy, Word, (Game &game, Ptr<Object_08C5BCD4> self)) {
    self->method_table = methods_08CDB9C8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5BCE4u, TimePutByname_destroy_and_free, Void, (Game &game, Ptr<Object_08C5BCD4> self)) {
    self->method_table = methods_08CDB9C8;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C5BD18u, func_08C5BD18, Word, (Game &game, Ptr<Object_08C5A530> self)) {
    self->method_table = methods_08CDB9F8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5BD28u, TimeGetByname_destroy, Word, (Game &game, Ptr<Object_08C5BD28> self)) {
    self->method_table = methods_08CDB9F8;
    return func_08B5C280(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C5BD38u, TimeGetByname_destroy_and_free, Void, (Game &game, Ptr<Object_08C5BD28> self)) {
    self->method_table = methods_08CDB9F8;
    {
        GT_FRAME(0x10u);
        func_08B5C280(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

} // namespace gt::game
