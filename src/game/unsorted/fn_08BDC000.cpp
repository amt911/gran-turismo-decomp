// Functions from 08BDC000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BDC854u, func_08BDC854, Word, (Game &game, Ptr<Object_08BDBF9C> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDC864u, func_08BDC864, Void, (Game &game, Ptr<Object_08BDBF9C> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC874u, Class_08CC58A8_destroy, Void, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    self->m00 = float_of(methods_08CD7310);
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC8A8u, func_08BDC8A8, Word, (Game &game, Ptr<Object_0886CBE8_1> self)) {
    self->m00 = float_of(methods_08CD7310);
    return func_08AF484C(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08BDC8B8u, Class_08CC5A98_destroy, Word, (Game &game, Ptr<Object_08918844> self)) {
    self->method_table = methods_08CC5A98;
    return methods_08CC5A98;
}

GT_FUNCTION(0x08BDC8C8u, Class_08CC5A98_destroy_and_free, Void, (Game &game, Ptr<Object_08918844> self)) {
    self->method_table = methods_08CC5A98;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC8D8u, func_08BDC8D8, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8E0u, func_08BDC8E0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8E8u, func_08BDC8E8, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8F0u, func_08BDC8F0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8F8u, func_08BDC8F8, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BDC900u, func_08BDC900, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDC908u, func_08BDC908, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC910u, func_08BDC910, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC918u, func_08BDC918, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC920u, func_08BDC920, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC928u, Class_08CC5990_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5990;
    return func_08925AE4(game, pointer_cast<Object_08925A90>(self));
}

GT_FUNCTION(0x08BDC938u, Class_08CC5990_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5990;
    {
        GT_FRAME(0x10u);
        func_08925AE4(game, pointer_cast<Object_08925A90>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC96Cu, func_08BDC96C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC974u, func_08BDC974, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC97Cu, func_08BDC97C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC984u, func_08BDC984, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC98Cu, func_08BDC98C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC994u, func_08BDC994, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC99Cu, func_08BDC99C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC9A4u, func_08BDC9A4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC9ACu, func_08BDC9AC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC9B4u, Class_08CC5950_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5950;
    return methods_08CC5950;
}

GT_FUNCTION(0x08BDC9C4u, Class_08CC5950_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5950;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC9D4u, Class_08CC5A80_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5A80;
    return methods_08CC5A80;
}

GT_FUNCTION(0x08BDC9E4u, Class_08CC5A80_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5A80;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDC9F4u, func_08BDC9F4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC9FCu, func_08BDC9FC, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCA04u, func_08BDCA04, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDCA0Cu, func_08BDCA0C, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08BDCA14u, func_08BDCA14, Word, (Game &)) {
    return 0u;
}

// func_0891A7CC with other constants:
GT_FUNCTION(0x08BDCA1Cu, func_08BDCA1C, Void, (Game &game, Ptr<Object_08BDCA1C> self, float value_at_84, float value_at_88)) {
    self->f88 = bits_of(value_at_88);
    self->f84 = bits_of(value_at_84);
}

GT_FUNCTION(0x08BDCA28u, func_08BDCA28, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA30u, Class_08CC5A28_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5A28;
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCA40u, Class_08CC5A28_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5A28;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCA74u, func_08BDCA74, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08BDCA7Cu, func_08BDCA7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA84u, func_08BDCA84, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA8Cu, func_08BDCA8C, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA94u, func_08BDCA94, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA9Cu, func_08BDCA9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCAA4u, func_08BDCAA4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCAACu, func_08BDCAAC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCAB4u, Class_08CC59D0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC59D0;
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCAC4u, Class_08CC59D0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC59D0;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCAF8u, func_08BDCAF8, Word, (Game &)) {
    return 7u;
}

GT_FUNCTION(0x08BDCB00u, func_08BDCB00, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB08u, func_08BDCB08, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB10u, func_08BDCB10, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB18u, func_08BDCB18, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB20u, func_08BDCB20, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB28u, func_08BDCB28, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB30u, func_08BDCB30, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB38u, Class_08CC5978_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5978;
    return methods_08CC5978;
}

GT_FUNCTION(0x08BDCB48u, Class_08CC5978_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5978;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCB58u, func_08BDCB58, Word, (Game &game, Ptr<Object_08BDCB58> self)) {
    return self->f4 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BDCB64u, func_08BDCB64, Word, (Game &game, Ptr<Object_08BDCB58> self)) {
    return self->f4;
}

GT_FUNCTION(0x08BDCB6Cu, func_08BDCB6C, Word, (Game &game, Ptr<Object_08BDCB58> self)) {
    return self->f8;
}

GT_FUNCTION(0x08BDCB74u, func_08BDCB74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB7Cu, func_08BDCB7C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB84u, func_08BDCB84, Word, (Game &game, Ptr<Object_08BDCB58> self)) {
    self->method_table = methods_08CC5950;
    return methods_08CC5950;
}

GT_FUNCTION(0x08BDCB94u, func_08BDCB94, Void, (Game &game, Ptr<Object_08BDCB58> self)) {
    self->method_table = methods_08CC5950;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCBA4u, func_08BDCBA4, Void, (Game &game, Ptr<Object_08918AEC> self)) {
    self->method_table = methods_08CC5A80;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCBB4u, func_08BDCBB4, Word, (Game &game, Ptr<Object_08918AEC> self)) {
    self->method_table = methods_08CC5A80;
    return methods_08CC5A80;
}

GT_FUNCTION(0x08BDCBC4u, func_08BDCBC4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBCCu, func_08BDCBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBD4u, func_08BDCBD4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCBDCu, func_08BDCBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBE4u, func_08BDCBE4, Void, (Game &)) {
}

// 12 when the word at +0x400 is set, else 3.
GT_FUNCTION(0x08BDCBECu, func_08BDCBEC, Word, (Game &game, Ptr<Object_08918B40> self)) {
    return self->list != 0u ? 0xCu : 0x3u;
}

GT_FUNCTION(0x08BDCC00u, func_08BDCC00, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCC08u, func_08BDCC08, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCC10u, func_08BDCC10, Word, (Game &game, Ptr<Object_08918B40> self)) {
    return self->flags;
}

GT_FUNCTION(0x08BDCC18u, func_08BDCC18, Word, (Game &, Ptr<Object_08918B40> self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCC20u, func_08BDCC20, Word, (Game &)) {
    return 9u;
}

GT_FUNCTION(0x08BDCC28u, Class_08CC5B40_destroy, Word, (Game &game, Ptr<Object_08918EF4> self)) {
    self->method_table = methods_08CC5B40;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BDCC38u, Class_08CC5B40_destroy_and_free, Void, (Game &game, Ptr<Object_08918EF4> self)) {
    self->method_table = methods_08CC5B40;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCC6Cu, func_08BDCC6C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08BDCC74u, func_08BDCC74, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDCC7Cu, func_08BDCC7C, Word, (Game &)) {
    return 10u;
}

GT_FUNCTION(0x08BDCC84u, func_08BDCC84, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BDCC98u, func_08BDCC98, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BDCCA0u, func_08BDCCA0, DoubleWord, (Game &, u32 slot, float half_value)) {
    return pair(slot, bits_of(half_value));
}

GT_FUNCTION(0x08BDCCB8u, func_08BDCCB8, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

// Constructor: sets the vtables, then release_owned_object_pointer.
GT_FUNCTION(0x08BDCCCCu, Class_08CC5CA0_destroy, Word, (Game &game, Ptr<Object_0891A698> self)) {
    self->angle_x.method_table = methods_08CC6130;
    self->method_table = pointer_cast<Object_0891A2C0_vt>(methods_08CC5CA0);
    self->angle_z.method_table = methods_08CC6130;
    self->f58.method_table = methods_08CC6130;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

// Destructor: sets the four vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDCCF0u, Class_08CC5CA0_destroy_and_free, Void, (Game &game, Ptr<Object_0891A698> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_0891A2C0_vt>(methods_08CC5CA0);
        self->angle_x.method_table = methods_08CC6130;
        self->angle_z.method_table = methods_08CC6130;
        self->f58.method_table = methods_08CC6130;
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCD38u, func_08BDCD38, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCD40u, Class_08CC5D18_destroy, Word, (Game &game, Ptr<Object_0891C614> self)) {
    self->method_table = methods_08CC5D18;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BDCD50u, Class_08CC5D18_destroy_and_free, Void, (Game &game, Ptr<Object_0891C614> self)) {
    self->method_table = methods_08CC5D18;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCD84u, func_08BDCD84, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08BDCD8Cu, func_08BDCD8C, Word, (Game &game)) {
    return g_default_flags;
}

GT_FUNCTION(0x08BDCD98u, func_08BDCD98, Word, (Game &)) {
    return 11u;
}

GT_FUNCTION(0x08BDCDA0u, func_08BDCDA0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCDA8u, func_08BDCDA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCDB0u, func_08BDCDB0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCDB8u, func_08BDCDB8, Word, (Game &game, Ptr<Object_0891FC34_3> self)) {
    self->index = 4294967295u;
    return 4294967295u;
}

GT_FUNCTION(0x08BDCDC4u, func_08BDCDC4, Word, (Game &, Ptr<Object_0891FC34_3> self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCDCCu, Class_08CC5F60_destroy, Word, (Game &game, Ptr<Object_0892020C> self)) {
    self->method_table = methods_08CC5F60;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCDDCu, Class_08CC5F60_destroy_and_free, Void, (Game &game, Ptr<Object_0892020C> self)) {
    self->method_table = methods_08CC5F60;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCE10u, func_08BDCE10, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08BDCE18u, Class_08CC6020_destroy, Word, (Game &game, Ptr<Object_08920470> self)) {
    self->method_table = methods_08CC6020;
    return func_08925FF8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BDCE28u, Class_08CC6020_destroy_and_free, Void, (Game &game, Ptr<Object_08920470> self)) {
    self->method_table = methods_08CC6020;
    {
        GT_FRAME(0x10u);
        func_08925FF8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCE5Cu, Class_08CC6000_destroy, Word, (Game &game, Ptr<Object_08920468> self)) {
    self->method_table = methods_08CC6000;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCE6Cu, Class_08CC6000_destroy_and_free, Void, (Game &game, Ptr<Object_08920468> self)) {
    self->method_table = methods_08CC6000;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCEA0u, Class_08CC5FE0_destroy, Word, (Game &game, Ptr<Object_0891FCD8> self)) {
    self->method_table = methods_08CC5FE0;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCEB0u, Class_08CC5FE0_destroy_and_free, Void, (Game &game, Ptr<Object_0891FCD8> self)) {
    self->method_table = methods_08CC5FE0;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCEE4u, Class_08CC5FA0_destroy, Word, (Game &game, Ptr<Object_0891FD28> self)) {
    self->method_table = methods_08CC5FA0;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCEF4u, Class_08CC5FA0_destroy_and_free, Void, (Game &game, Ptr<Object_0891FD28> self)) {
    self->method_table = methods_08CC5FA0;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCF28u, Class_08CC5F80_destroy_and_delete, Void, (Game &game, Ptr<Object_0892063C> self)) {
    self->method_table = pointer_cast<Object_0892063C_0>(methods_08CC5F60);
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCF5Cu, Class_08CC5F40_destroy, Word, (Game &game, Ptr<Object_0892125C> self)) {
    self->method_table = methods_08CC5F40;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCF6Cu, Class_08CC5F40_destroy_and_free, Void, (Game &game, Ptr<Object_0892125C> self)) {
    self->method_table = methods_08CC5F40;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCFA0u, Class_08CC5F20_destroy, Word, (Game &game, Ptr<Object_089211A0> self)) {
    self->method_table = methods_08CC5F20;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCFB0u, Class_08CC5F20_destroy_and_free, Void, (Game &game, Ptr<Object_089211A0> self)) {
    self->method_table = methods_08CC5F20;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDCFE4u, Class_08CC5F00_destroy, Word, (Game &game, Ptr<Object_0891FC94> self)) {
    self->method_table = methods_08CC5F00;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDCFF4u, Class_08CC5F00_destroy_and_free, Void, (Game &game, Ptr<Object_0891FC94> self)) {
    self->method_table = methods_08CC5F00;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

// 0x08BDD140 (a0 = this): vtable 0x08CC5EE0 at *this, then three runs of three 0x2C-byte embedded objects destroyed
// through their own first vtable entry (a0 = the object), from the top down: this + 0x1A0 / 0x174 / 0x148, this + 0x11C
// / 0xF0 / 0xC4 and this + 0x98 / 0x6C / 0x40. The guards compare those ends with the next run's end (the values are
// distinct, so the runs always happen). 0x08925F98(this) runs and 0x08B64654(this) is the tail call.
GT_FUNCTION(0x08BDD140u, Class_08CC5EE0_destroy_and_free, Void, (Game &game, Ptr<Object_08920C68> self)) {
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CC5EE0;
        if (self + 0x148u != 0u && self + 0x1CCu != self + 0x148u) {
            for (u32 index = 0u; index < 3u; ++index) {
                const Ptr<Object_08BDD140_slot> slot = self + 0x1A0u - index * 0x2Cu;
                call_pointer(game, *slot->f0, {slot});
            }
        }
        const Ptr<Object_08926398> second_end = address_of(self->f40[3u]);
        if (second_end != 0u && second_end != self + 0x148u) {
            for (u32 index = 0u; index < 3u; ++index) {
                const Ptr<Object_08BDD140_slot_v2> slot = self + 0x11Cu - index * 0x2Cu;
                call_pointer(game, *slot->f0, {slot});
            }
        }
        const Ptr<Object_08926398> third_end = address_of(self->f40[0u]);
        if (third_end != 0u && third_end != second_end) {
            for (u32 index = 0u; index < 3u; ++index) {
                const Ptr<Object_08BDD140_slot_v3> slot = self + 0x98u - index * 0x2Cu;
                call_pointer(game, *slot->f0, {slot});
            }
        }
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD260u, Class_08CC5E80_destroy, Word, (Game &game, Ptr<Object_0891FC34> self)) {
    self->method_table = methods_08CC5E80;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDD270u, Class_08CC5E80_destroy_and_free, Void, (Game &game, Ptr<Object_0891FC34> self)) {
    self->method_table = methods_08CC5E80;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD2A4u, Class_08CC5E60_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E60;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDD2B4u, Class_08CC5E60_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E60;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD2E8u, Class_08CC5E40_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E40;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDD2F8u, Class_08CC5E40_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E40;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD32Cu, Class_08CC5E20_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E20;
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDD33Cu, Class_08CC5E20_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5E20;
    {
        GT_FRAME(0x10u);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD370u, func_08BDD370, Word, (Game &game, Ptr<Object_0892063C> self)) {
    self->method_table = pointer_cast<Object_0892063C_0>(methods_08CC5F60);
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

GT_FUNCTION(0x08BDD380u, Class_08CC5EA0_destroy, Void, (Game &game, Ptr<Object_089201B4> self)) {
    self->smoother.method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    self->method_table = methods_08CC5EA0;
    release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

// Destructor: sets both vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDD39Cu, Class_08CC5EA0_destroy_and_free, Void, (Game &game, Ptr<Object_089201B4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC5EA0;
        self->smoother.method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

// Sets the vtables of the object and its members, then 08925F98.
GT_FUNCTION(0x08BDD3DCu, Class_08CC5EC0_destroy, Word, (Game &game, Ptr<Object_08920BA8> self)) {
    self->tilt_filters[0u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    self->method_table = methods_08CC5EC0;
    self->tilt_filters[4u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    self->tilt_filters[3u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    self->tilt_filters[2u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    self->tilt_filters[1u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

// Destructor: restores the vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDD408u, Class_08CC5EC0_destroy_and_free, Void, (Game &game, Ptr<Object_08920BA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC5EC0;
        self->tilt_filters[0u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        self->tilt_filters[4u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        self->tilt_filters[3u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        self->tilt_filters[2u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        self->tilt_filters[1u].method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD660u, Class_08CC6130_destroy, Word, (Game &game, Ptr<Object_08926398> self)) {
    self->method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    return methods_08CC6130;
}

GT_FUNCTION(0x08BDD670u, Class_08CC6130_destroy_and_free, Void, (Game &game, Ptr<Object_08926398> self)) {
    self->method_table = pointer_cast<Object_08926398_0>(methods_08CC6130);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD680u, func_08BDD680, Void, (Game &game, Ptr<Object_08926610> self)) {
    self->method_table = methods_08CC6130;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD690u, func_08BDD690, Word, (Game &game, Ptr<Object_089264E8> self)) {
    self->method_table = methods_08CC6130;
    return methods_08CC6130;
}

GT_FUNCTION(0x08BDD6A0u, func_08BDD6A0, Void, (Game &game, Ptr<Object_089264E8> self)) {
    self->method_table = methods_08CC6130;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD6B0u, func_08BDD6B0, Word, (Game &game, Ptr<Object_08926784> self)) {
    self->method_table = methods_08CC6130;
    return methods_08CC6130;
}

GT_FUNCTION(0x08BDD6C0u, func_08BDD6C0, Void, (Game &game, Ptr<Object_08926784> self)) {
    self->method_table = methods_08CC6130;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD6D0u, func_08BDD6D0, Word, (Game &game, Ptr<Object_08926440> self)) {
    self->method_table = methods_08CC6130;
    return methods_08CC6130;
}

GT_FUNCTION(0x08BDD6E0u, func_08BDD6E0, Void, (Game &game, Ptr<Object_08926440> self)) {
    self->method_table = methods_08CC6130;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD6F0u, func_08BDD6F0, Word, (Game &game, Ptr<Object_08926610> self)) {
    self->method_table = methods_08CC6130;
    return methods_08CC6130;
}

// Points both table slots at 08CC6130.
GT_FUNCTION(0x08BDD700u, func_08BDD700, Word, (Game &game, Ptr<Object_08926514> self)) {
    self->method_table = methods_08CC6130;
    self->extra_value.method_table = methods_08CC6130;
    return methods_08CC6130;
}

// Points both table slots at 08CC6130 and goes on in 08B64654.
GT_FUNCTION(0x08BDD714u, func_08BDD714, Void, (Game &game, Ptr<Object_08926514> self)) {
    self->method_table = methods_08CC6130;
    self->extra_value.method_table = methods_08CC6130;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD728u, func_08BDD728, Void, (Game &game, Ptr<Object_08929620> self)) {
    self->method_table = methods_08CC2760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD738u, func_08BDD738, Void, (Game &game, u32 self, Ptr<Object_08917E30_2> source)) {
    func_08929610(game, self + 0xFFFFFFFCu, source);
}

GT_FUNCTION(0x08BDD740u, func_08BDD740, Void, (Game &game, u32)) {
    func_08929618(game);
}

GT_FUNCTION(0x08BDD748u, func_08BDD748, Word, (Game &game, Ptr<Object_08929620> self)) {
    self->method_table = methods_08CC2760;
    return methods_08CC2760;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BDD758u, func_08BDD758, Word, (Game &game, u32 self)) {
    return Class_08CC6200_set_vtables(game, self - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BDD788u, Class_08CC6200_destroy_from_part, Void, (Game &game, u32 self)) {
    Class_08CC6200_destroy(game, self - 0x4u);
}

// Adjustor thunk (this - 4): sets the three vtables, then 08B64654.
GT_FUNCTION(0x08BDD790u, Class_08CC6200_destroy, Void, (Game &game, Ptr<Object_089293E4> self)) {
    self->method_table = methods_08CBF428;
    self->tertiary_method_table = methods_08CC2760;
    self->secondary_method_table = methods_08CC5978;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDD7B8u, func_08BDD7B8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08BDD7C8u, func_08BDD7C8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08BDD7D8 (a0 = first record, a1 = one past the last): destroy the 0x1C-byte records of [first, last). For each
// record, with s0 = record + 4: 0x08BDD7C8(s0->+0xC, s0->+0x10, sp+1), release s0->+0xC when not null (0x08B35254),
// 0x08BDD7B8(s0->+0, s0->+4, sp) and release s0->+0 when not null. An empty range does nothing and leaves v0 alone.
// v0 = the last 0x08B35254 result (or the last 0x08BDD7B8 when the final head word is null).
GT_FUNCTION(0x08BDD7D8u, destroy_records, Void, (Game &game, Ptr<Object_08BDD7D8> first, u32 last)) {
    if (first == last) return;
    GT_FRAME(0x30u);
    u32 cursor = first;
    Ptr<Object_08BDD7D8_slot> slot = address_of(first->f4);
    for (;;) {
        func_08BDD7C8(game, slot->fC, slot->f10);
        cursor += 0x1Cu;
        const u32 second = slot->fC;
        if (second != 0u) gt_libc_free(game, second);
        func_08BDD7B8(game, slot->f0, slot->f4);
        const u32 head = slot->f0;
          // lw v0, 0(s0): a null head leaves v0 = 0, not the 0x08BDD7B8 result
        ++slot;
        if (head != 0u) gt_libc_free(game, head);
        if (cursor == last) return;
    }
}

GT_FUNCTION(0x08BDD878u, destroy_vector_range, Void, (Game &game, Ptr<Object_0892A58C> value, Ptr<Object_08BDD878_1> range_end)) {
    GT_FRAME(0x20u);
    {
        Ptr<Object_0892A58C> cursor = value;
        const Ptr<Object_08BDD878_1> last = range_end;
        while (cursor != last) {
            destroy_records(game, pointer_cast<Object_08BDD7D8>(cursor->records.begin), cursor->records.end);
            const u32 member = cursor->records.begin;
            ++cursor;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

// 0x08BDD8D8: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDD8D8u, copy_first_pair_vector, Word, (Game &game, Ptr<Object_08BDD8D8> src, u32 end, Ptr<Object_08BDD8D8_2> dst)) {
    while (src != end) {
        const Ptr<Object_08BDD8D8> next = src + 2u;
        if (dst != 0u) {
            const u32 first = src->f0;
            dst->f0 = first;
            const u32 second = src->f1;
            dst->f1 = second;
        }
        src = next;
        ++dst;
    }
    return dst;
}

// 0x08BDD910: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDD910u, copy_second_pair_vector, Word, (Game &game, Ptr<Object_08BDD910> src, u32 end, Ptr<Object_08BDD910_2> dst)) {
    while (src != end) {
        const Ptr<Object_08BDD910> next = src + 2u;
        if (dst != 0u) {
            const u32 first = src->f0;
            dst->f0 = first;
            const u32 second = src->f1;
            dst->f1 = second;
        }
        src = next;
        ++dst;
    }
    return dst;
}

// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BDD978u, func_08BDD978, Void, (Game &game, Ptr<Object_08BDD978> src, u32 end, Ptr<Object_08BDD978_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            dst->f0 = src->f0;
            dst->f1 = src->f1;
        }
        ++src;
        ++dst;
    }
}

// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BDD9DCu, func_08BDD9DC, Void, (Game &game, Ptr<Object_08BDD9DC> src, u32 end, Ptr<Object_08BDD9DC_2> dst)) {
    while (src != end) {
        if (dst != 0u) {
            dst->f0 = src->f0;
            dst->f1 = src->f1;
        }
        ++src;
        ++dst;
    }
}

GT_FUNCTION(0x08BDDA10u, fill_byte_pair_range, Void, (Game &game, Ptr<Object_08BDDA10> dest, u32 end, Ptr<Object_08BDDA10_2> source)) {
    while (dest != end) {
        const u32 answer = source->answer;
        dest->f0 = answer;
        const u32 value = source->f1;
        dest->f1 = value;
        ++dest;
    }
}

// 0x08BDDA3C: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDDA3Cu, func_08BDDA3C, Void, (Game &game, Ptr<Object_08BDDA3C> src, u32 end, Ptr<Object_08BDDA3C_2> dst)) {
    while (src != end) {
        const Ptr<Object_08BDDA3C> next = src + 2u;
        if (dst != 0u) {
            const u32 first = src->f0;
            dst->f0 = first;
            const u32 second = src->f1;
            dst->f1 = second;
        }
        src = next;
        ++dst;
    }
}

GT_FUNCTION(0x08BDDA74u, fill_byte_pair_range_2, Void, (Game &game, Ptr<Object_08BDDA74> dest, u32 end, Ptr<Object_08BDDA74_2> source)) {
    while (dest != end) {
        const u32 answer = source->answer;
        dest->answer = answer;
        const u32 value = source->f1;
        dest->f1 = value;
        ++dest;
    }
}

// 0x08BDDAA0: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDDAA0u, func_08BDDAA0, Void, (Game &game, Ptr<Object_08BDDAA0> src, u32 end, Ptr<Object_08BDDAA0_2> dst)) {
    while (src != end) {
        const Ptr<Object_08BDDAA0> next = src + 2u;
        if (dst != 0u) {
            const u32 first = src->f0;
            dst->f0 = first;
            const u32 second = src->f1;
            dst->f1 = second;
        }
        src = next;
        ++dst;
    }
}

// insert_28byte_record_copies(vector, position, count, value): the libstdc++ vector::insert(position, count, value) for 0x1C-byte
// elements {word +0, halfword vector +4..+0xC, halfword vector +0x10..+0x18}. Nothing for count 0. The value is first copied
// to a frame element (frame +0x10; each halfword vector gets a block from gt_libc_malloc and copy_first_pair_vector / copy_second_pair_vector
// copy into it). With room: when more than `count` elements follow the position the last `count` move up (copy_28byte_record_range),
// the middle ones are assigned backwards (word, then assign_pair_vector and assign_pair_vector_2 on the two vectors) and assign_28byte_record_range
// fills; otherwise construct_repeated_28byte_records fills the overflow, relocate_records_3 moves the tail and assign_28byte_record_range fills the rest. Without
// room a block of size + max(size, count) elements (throw_length_error(0x08CA1ABC) beyond 0x09249249) takes the prefix
// (relocate_records_2), the new elements (construct_records_in_new_block) and the suffix (relocate_records_2); the old range is destroyed
// (destroy_records), freed (gt_libc_free) and begin / end / capacity updated. The frame element's vectors are destroyed
// (func_08BDD7C8 / func_08BDD7B8) and freed at the end of the room paths.
GT_FUNCTION(0x08BDF434u, insert_28byte_record_copies, Void, (Game &game, Ptr<Object_0892A454> vector, Ptr<Object_08BDE44C> position, u32 count, Ptr<Object_08BDF434_3> value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_30, 0x30u);
    local_30 = count;
    if (count == 0u) return;
    constexpr u32 kInverse = 0xB6DB6DB7u;
    const u32 end_in = vector->end;
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end_in) >> 2) * kInverse;
    if (!(room < count)) {
        local_14 = 0u;
        local_10 = value->f0;
        local_18 = 0u;
        local_1C = 0u;
        const u32 half_count = static_cast<u32>(signed_of(value->first_span_end - value->f4) >> 1);
        u32 bytes = 0u;
        Ptr<Object_08BDD8D8_2> block = 0u;
        if (half_count != 0u) {
            bytes = half_count << 1;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        local_14 = block;
        local_18 = block;
        local_1C = block + bytes;
        const u32 copied = copy_first_pair_vector(game, value->f4, value->first_span_end, block);
        local_20 = 0u;
        local_18 = copied;
        local_24 = 0u;
        local_28 = 0u;
        const u32 second_count = static_cast<u32>(signed_of(value->second_span_end - value->second_span_begin) >> 1);
        u32 second_bytes = 0u;
        Ptr<Object_08BDD910_2> second_block = 0u;
        if (second_count != 0u) {
            second_bytes = second_count << 1;
            second_block = static_cast<u32>(gt_libc_malloc(game, second_bytes));
        }
        local_28 = second_block + second_bytes;
        local_20 = second_block;
        local_24 = second_block;
        const u32 second_copied =
            copy_second_pair_vector(game, value->second_span_begin, value->second_span_end, second_block);
        const u32 end = vector->end;
        const u32 after_raw = static_cast<u32>(signed_of(end - position) >> 2);
        local_24 = second_copied;
        const u32 after = after_raw * kInverse;
        const u32 temp = frame.at(0x10u);
        if (count < after) {
            copy_28byte_record_range(game, end - count * 0x1Cu, end, pointer_cast<Object_08BDE70C_2>(Ptr<Object_08BDE44C_1>(end)));
            const u32 moved_bytes = count * 0x1Cu;
            const u32 source_end = end - moved_bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 2) * kInverse;
            vector->end = vector->end + moved_bytes;
            if (signed_of(middle) > 0) {
                u32 source = source_end - 0x1Cu;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    const u32 moved = Ptr<Object_08BDF434_source>(source)->f0;
                    destination -= 0x1Cu;
                    put(game, destination, moved);
                    assign_pair_vector(game, destination + 4u, source + 4u);
                    assign_pair_vector_2(game, destination + 0x10u, source + 0x10u);
                    source -= 0x1Cu;
                }
            }
              // 0x08BDF638
            assign_28byte_record_range(game, position, position + moved_bytes, temp);
        } else {
            construct_repeated_28byte_records(game, pointer_cast<Object_08BDE5B0>(Ptr<Object_08BDE44C_1>(end)), count - after, temp);
            const u32 new_end = vector->end + (count - after) * 0x1Cu;
            vector->end = new_end;
            relocate_records_3(game, position, end, pointer_cast<Object_08BDE44C_2>(Ptr<Object_08BDE44C_1>(new_end)));
            vector->end = vector->end + (after_raw << 2);
              // 0x08BDF6AC
            assign_28byte_record_range(game, position, end, temp);
        }
        func_08BDD7C8(game, word(game, frame.at(0x20u)), word(game, frame.at(0x24u)));
        if (word(game, frame.at(0x20u)) != 0u) gt_libc_free(game, word(game, frame.at(0x20u)));
        func_08BDD7B8(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
        if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
        return;
    }
    const Ptr<Object_08BDE18C_2> begin_in = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end_in - begin_in) >> 2) * kInverse;
    local_C = size;
    if (0x09249249u - size < count) throw_length_error(game, text_08CA1ABC);
    const u32 larger = size < count ? count : size;
    const u32 total = size + larger;
    u32 bytes = 0xFFFFFFFCu;
    Ptr<Object_08BDE18C_2> block = 0u;
    Ptr<Object_08BDE18C_2> begin = begin_in;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total * 0x1Cu;
    }
    if (total < size || total != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        begin = vector->begin;
    }
    const Ptr<Object_08BDE18C_2> front = relocate_records_2(game, begin, position, block);
    construct_records_in_new_block(game, front, local_30, address_of(value->f0));
    const u32 back =
        relocate_records_2(game, position, vector->end, front + local_30 * 0x1Cu);
    destroy_records(game, pointer_cast<Object_08BDD7D8>(vector->begin), vector->end);
    if (vector->begin != 0u) gt_libc_free(game, vector->begin);
    vector->capacity = block + bytes;
    vector->end = back;
    vector->begin = block;
}

GT_FUNCTION(0x08BDF848u, assign_28byte_record_vector, Void, (Game &game, Ptr<Object_08BDF848> self, Ptr<Object_08BDF848> other)) {
    GT_FRAME(0x30u);
    if (other == self) {
        return;
    }
    const s32 magic = static_cast<s32>((0xB6DBu << 16) | 0x6DB7u);  // `lui` and `ori` into different registers
    const u32 capacity_count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(self->capacity_end - self->begin)) >> 2))) * static_cast<s64>(magic));
    const u32 other_count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(other->end - other->begin)) >> 2))) * static_cast<s64>(magic));
    if (capacity_count < other_count) {
        // Not enough room: construct the whole source in a fresh buffer and destroy the old one.
        const Ptr<Object_08BDF848_other_begin> other_begin = other->begin;
        const Ptr<Object_08BDDCC8> other_end = other->end;
        u32 bytes = 0u;
        Ptr<Object_08BDDCC8> buffer = 0u;
        if (other_count != 0u) {
            bytes = (other_end - other_begin) & ~3u;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        relocate_records_4(game, other_begin, other_end, buffer);
        destroy_records(game, pointer_cast<Object_08BDD7D8>(self->begin), self->end);
        const Ptr<Object_08BDDCC8> old = pointer_cast<Object_08BDDCC8>(self->begin);  // read again: the destroy call may have written it
        if (old != 0u) gt_libc_free(game, old);
        self->capacity_end = buffer + bytes;
        self->begin = pointer_cast<Object_08BDF848_other_begin>(buffer);
        self->end = self->begin + bytes;
        return;
    }
    // In place: the elements the two vectors share are copy-assigned from the source's start.
    const u32 in_use = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(self->end - self->begin)) >> 2))) * static_cast<s64>(magic));
    u32 target = self->begin;
    const u32 shared = in_use < other_count ? in_use : other_count;
    Ptr<Object_08BDF848_other_begin> source = other->begin;
    for (s32 copied = 0; copied < static_cast<s32>(shared); ++copied) {
        {
            // The first word is stored before the calls (the asm's `jal` delay slot), then the two sub-objects are copied.
            put(game, target, source->f0);
            assign_pair_vector(game, target + 4u, source + 4u);
            assign_pair_vector_2(game, target + 0x10u, source + 0x10u);
        }
        ++source;
        target += 0x1Cu;
    }
    if (in_use < other_count) {
        // The source has more elements: construct its remainder after the ones just assigned.
        const u32 destination = other->begin + ((self->end - self->begin) & ~3u);
        relocate_records_4(game, destination, other->end, self->end);
    } else {
        // The source is not longer: destroy whatever the destination held beyond it.
        destroy_records_2(game, target, self->end);
    }
    self->end = self->begin + 0x1Cu * other_count;
}

// 0x08BDFA4C (a0 = a vector with the end pointer at +4, a1 = destination, a2 = source; elements of 0x10 bytes): erase-shaped move:
// each element's half at +0 is copied and its +4 part with 0x08BDF848; 0x08BDDC68(dest end, vector end, frame) closes the range
// and the end pointer drops by the moved span rounded to 0x10; v0 = the destination.
GT_FUNCTION(0x08BDFA4Cu, erase_16byte_record_range, Void, (Game &game, Ptr<Object_0892A698> vector, Ptr<Object_0892A58C> destination, Ptr<Object_08BDD878_1> source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(vector->end - source) >> 4;
    Ptr<Object_0892A58C> to = destination;
    Ptr<Object_08BDD878_1> from = source;
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            to->f0 = from->key;
            assign_28byte_record_vector(game, to + 4u, address_of(from->record_vector));
            ++index;
            ++from;
            ++to;
        }
    }
    destroy_vector_range_2(game, to, vector->end);
    const u32 span = (source - destination) & (~0u << 4);
    vector->end = vector->end - span;
}

//REG HOT116(0x08BDC338u, insert_shared_values_2, Word);
// insert_record_copies_2(vector, position, count, value): the libstdc++ vector<16-byte element>::insert(position, count, value) for an
// element {halfword +0, inner vector of 28-byte records at +4 (begin, end, capacity)}. Nothing when count == 0. The value is
// first copied to a frame element (halfword at frame +0x10, inner vector at +0x14 duplicated by gt_libc_malloc /
// relocate_records_4). With room: the elements after the position move up by count (copy_records_for_tail_shift for the tail, then halfword copy
// + assign_28byte_record_vector inner-vector assignment backwards) or, when fewer follow, fill_records_2 / copy_records_when_fewer_follow; assign_16byte_record_range fills;
// the frame copy is destroyed (destroy_records) and freed (gt_libc_free). Full: size + max(size, count) elements (maximum
// 0x0FFFFFFF, throw_length_error(0x08CA1ABC) beyond; gt_libc_malloc allocates), copy_records_for_reallocation / fill_records / copy_records_for_reallocation build the
// new range, destroy_vector_range destroys the old one, gt_libc_free frees it and begin / end / capacity are updated.
GT_FUNCTION(0x08BDFB84u, insert_record_copies_2, Void, (Game &game, Ptr<Object_0892A698> vector, Ptr<Object_08BDD878_1> position, u32 count, Ptr<Object_0892A68C> value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u16, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    local_20 = count;
    if (count == 0u) return;
    const u32 free_elements = static_cast<u32>(signed_of(vector->capacity - vector->end) >> 4);
    if (!(free_elements < count)) {
        const Ptr<Object_0892A454> inner = address_of(value->f4);
        const u32 inner_begin = value->f4.begin;
        const u32 inner_end = inner->end;
        const u32 words = static_cast<u32>(signed_of(inner_end - inner_begin) >> 2);
        const u32 records = words * 0xB6DB6DB7u;
        local_10 = value->f0;
        local_14 = 0u;
        local_18 = 0u;
        local_1C = 0u;
        u32 bytes = 0u;
        u32 block = 0u;
        if (records != 0u) {
            bytes = words << 2;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        local_1C = block + bytes;
        local_14 = block;
        local_18 = block;
        const u32 copied = relocate_records_4(game, inner->begin, inner->end, block);
        local_18 = copied;
        const Ptr<Object_08BDD878_1> end = vector->end;
        const u32 after = static_cast<u32>(signed_of(end - position) >> 4);
        const u32 element = frame.at(0x10u);
        if (count < after) {
            copy_records_for_tail_shift(game, end - (count << 4), end, end);
            const u32 shift = count << 4;
            const u32 middle_end = end - shift;
            vector->end = vector->end + shift;
            const s32 middle = signed_of(middle_end - position) >> 4;
            u32 source = middle_end - 0x10u;
            u32 destination = end - 0x10u;
            // 0x08BDFC9C: the new end is still in v0 when nothing moves
            for (s32 index = 0; index < middle; ++index) {
                const u32 answer = Ptr<Object_08BDFB84_source>(source)->f0;
                Ptr<Object_08BDFB84_destination>(destination)->f0 = answer;
                assign_28byte_record_vector(game, address_of(Ptr<Object_08BDFB84_destination>(destination)->f4), address_of(Ptr<Object_08BDFB84_source>(source)->f4));
                source -= 0x10u;
                destination -= 0x10u;
            }
            assign_16byte_record_range(game, position, position + (count << 4), element);
        } else {
            fill_records_2(game, end, count - after, element);
            const Ptr<Object_08BDD878_1> new_end = vector->end + ((count - after) << 4);
            vector->end = new_end;
            copy_records_when_fewer_follow(game, position, end, new_end);
            vector->end = vector->end + (after << 4);
            // 0x08BDFD54
            assign_16byte_record_range(game, position, end, element);
        }
        destroy_records(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
        if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
        return;
    }
    const Ptr<Object_0892A58C> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(vector->end - begin) >> 4);
    local_C = size;
    if (0x0FFFFFFFu - size < count) throw_length_error(game, text_08CA1ABC);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    Ptr<Object_0892A58C> block = 0u;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total << 4;
    }
    if (total < size || total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_0892A58C> front = copy_records_for_reallocation(game, pointer_cast<Object_08BDD878_1>(vector->begin), position, block);
    fill_records(game, front, count, value);
    const Ptr<Object_08BDD878_1> back = copy_records_for_reallocation(game, position, vector->end, front + (count << 4));
    destroy_vector_range(game, vector->begin, vector->end);
    const Ptr<Object_0892A58C> old_block = vector->begin;
    if (old_block != 0u) gt_libc_free(game, old_block);
    vector->capacity = block + bytes;
    vector->end = back;
    vector->begin = block;
}

GT_FUNCTION(0x08BDFEB4u, func_08BDFEB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6780;
    return methods_08CC6780;
}

GT_FUNCTION(0x08BDFEC4u, func_08BDFEC4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6780;
    operator_delete(game, self);
}

// Class_08CC1D78_destroy_and_free with other constants:
GT_FUNCTION(0x08BDFED4u, Class_08CC6768_destroy_and_free, Void, (Game &game, Ptr<u32>, u32 object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        func_08929978(game);
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08BDFF90u, func_08BDFF90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6780;
    return methods_08CC6780;
}

GT_FUNCTION(0x08BDFFA0u, func_08BDFFA0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC6780;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDFFB0u, Class_08CC6828_destroy, Word, (Game &game, Ptr<Object_08BDFFB0> self)) {
    self->method_table = methods_08CC6828;
    return methods_08CC6828;
}

GT_FUNCTION(0x08BDFFC0u, Class_08CC6828_destroy_and_free, Void, (Game &game, Ptr<Object_08BDFFB0> self)) {
    self->method_table = methods_08CC6828;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDFFD0u, destroy_and_free_node, Void, (Game &game, Ptr<Object_08961374>, Ptr<Object_08BDFFD0_1> object)) {
    GT_FRAME(0x10u);
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    gt_libc_free(game, object);
}

} // namespace gt::game
