// Functions from 08BC4000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BC40E8u, Class_08CC5160_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC40E8_object> object = static_cast<u32>(operator_new(game, 16u));
    object->f8 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08BC4094(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC413Cu, func_08BC413C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC414Cu, func_08BC414C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4260u, Class_08CC5118_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC4260_object> object = static_cast<u32>(operator_new(game, 16u));
    object->f8 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08BC420C(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC42B4u, func_08BC42B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC42C4u, func_08BC42C4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC43D8u, Class_08CC50D0_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC43D8_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    wrap_signed_int_type(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC442Cu, func_08BC442C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC443Cu, func_08BC443C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4550u, Class_08CC5088_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC4550_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    wrap_unsigned_short_type(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC45A4u, func_08BC45A4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC45B4u, func_08BC45B4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC46C8u, Class_08CC5040_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC46C8_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    wrap_signed_short_type(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC471Cu, func_08BC471C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC472Cu, func_08BC472C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4840u, Class_08CC4FF8_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC4840_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    wrap_signed_char_type(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC4894u, func_08BC4894, Word, (Game &game, Ptr<Object_08B9BD70> self)) {
    self->f0 = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC48A4u, func_08BC48A4, Void, (Game &game, Ptr<Object_08B9BD70> self)) {
    self->f0 = methods_08CBFF88;
    operator_delete(game, self);
}

// 0x08BC48B4: the function-local static at 0x08D765D4 with its guard byte at 0x08D76190: when the byte is set
// the address answers at once; otherwise cxa_guard_acquire(0x08D76190) must answer non-zero, the block's vtable
// (0x08CC4FB0), the two vtables (0x08C8A47C at +8, 0) and its counted words are stored, cxa_guard_release ends the
// construction and v0 = 0x08D765D4 on every path.
GT_FUNCTION(0x08BC48B4u, get_unsigned_char_type, Word, (Game &game)) {
    constexpr u32 kStatic = &g_unsigned_char_type_static;
    GT_FRAME(0x10u);
    if (g_unsigned_char_type_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_unsigned_char_type_is_ready)) != 0u) {
            put(game, kStatic + 8u, data_static_type_descriptor);
            put(game, kStatic + 4u, 0u);
            put(game, kStatic + 0xCu, 0u);
            put(game, kStatic + 0x14u, 0u);
            put(game, kStatic + 0x24u, 0u);
            put(game, kStatic + 0x10u, 0u);
            put(game, kStatic + 0x20u, 0u);
            put(game, kStatic + 0x1Cu, 0u);
            put(game, kStatic + 0x2Cu, 0u);
            put(game, kStatic, methods_08CC4FB0);
            put(game, kStatic + 0x30u, 0u);
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_unsigned_char_type_is_ready));
        }
    }
    return kStatic;
}

GT_FUNCTION(0x08BC49B8u, Class_08CC4FB0_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC49B8_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    wrap_unsigned_char_type(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC4A0Cu, func_08BC4A0C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC4A1Cu, func_08BC4A1C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4B30u, Class_08CC4F68_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC4B30_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08BC4ADC(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08BC4B84u, func_08BC4B84, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC4B94u, func_08BC4B94, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4CA8u, Class_08CC4F20_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B9BD70> self = value;
        const Ptr<Object_08BC4CA8_holder> holder = static_cast<u32>(operator_new(game, 8u));
        holder->table = table_shared_empty_string;
        holder->f4 = 0u;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08BC4C54(game, self, holder, 0u);
        self->f8 = 1u;
        return self;
    }
}

GT_FUNCTION(0x08BC4D0Cu, func_08BC4D0C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC4D1Cu, func_08BC4D1C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC4E30u, Class_08CC4ED8_construct_with_new_holder, Word, (Game &game, Ptr<Object_08BC4DDC> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08BC4DDC> self = value;
        const Ptr<Object_08BC4E30_holder> holder = static_cast<u32>(operator_new(game, 8u));
        holder->table = table_shared_text;
        holder->f4 = 0u;
        self->answer = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        construct_with_static_record(game, self, holder, 0u);
        self->f8 = 1u;
        return self;
    }
}

GT_FUNCTION(0x08BC4E94u, func_08BC4E94, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC4EA4u, func_08BC4EA4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC5010u, func_08BC5010, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC5020u, func_08BC5020, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

// Class_08CC0C90_construct with other constants:
GT_FUNCTION(0x08BC5030u, Class_08CC4E08_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5030_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_current_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5070u, func_08BC5070, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_current_thread_record(game);
}

GT_FUNCTION(0x08BC508Cu, func_08BC508C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC509Cu, func_08BC509C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC515Cu, get_static_pair_object_2, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_static_pair_object(game);
}

GT_FUNCTION(0x08BC51CCu, Class_08CC4E58_construct_from_offset_block, Word, (Game &game, Ptr<Object_08BC51CC> self, Ptr<Object_08BC51CC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)init_block_with_static_pair(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC567Cu, get_static_pair_object_3, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_static_pair_object(game);
}

GT_FUNCTION(0x08BC5698u, Class_08CC4C58_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5698_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB992C(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC56D8u, func_08BC56D8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB9860(game);
}

GT_FUNCTION(0x08BC56F4u, Class_08CC4C08_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC56F4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5734u, Class_08CC4BB8_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5734_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5774u, Class_08CC4B68_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5774_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC57B4u, Class_08CC4B18_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC57B4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC57F4u, Class_08CC4AC8_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC57F4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5834u, Class_08CC4A78_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5834_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5874u, func_08BC5874, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC5890u, func_08BC5890, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58ACu, func_08BC58AC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58C8u, func_08BC58C8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58E4u, func_08BC58E4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC5900u, func_08BC5900, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC591Cu, func_08BC591C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC592Cu, func_08BC592C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC59ECu, func_08BC59EC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return init_static_pair(game);
}

GT_FUNCTION(0x08BC5A5Cu, Class_08CC4A28_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5A5C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)wrap_handle_with_static_pair(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5D6Cu, func_08BC5D6C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return init_static_pair(game);
}

GT_FUNCTION(0x08BC5D88u, func_08BC5D88, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC5D98u, func_08BC5D98, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC5E58u, func_08BC5E58, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BC5DA8(game);
}

GT_FUNCTION(0x08BC5EC8u, Class_08CC48C8_construct_at_object_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BC5EC8_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->offset;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08BC5E74(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5FDCu, func_08BC5FDC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BC5DA8(game);
}

GT_FUNCTION(0x08BC5FF8u, func_08BC5FF8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BC6008u, func_08BC6008, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC60C8u, func_08BC60C8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BC6018(game);
}

GT_FUNCTION(0x08BC6138u, Class_08CC44C0_construct_from_offset_block, Word, (Game &game, Ptr<Object_08BC6138> self, Ptr<Object_08BC6138_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)init_block_with_static_pair_2(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC6374u, func_08BC6374, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BC6018(game);
}

GT_FUNCTION(0x08BC6390u, func_08BC6390, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC63ACu, func_08BC63AC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC63C8u, func_08BC63C8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC63E4u, func_08BC63E4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6400u, func_08BC6400, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC641Cu, func_08BC641C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6438u, func_08BC6438, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6454u, func_08BC6454, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6470u, func_08BC6470, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC648Cu, func_08BC648C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC64A8u, func_08BC64A8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC64C4u, func_08BC64C4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC64E0u, func_08BC64E0, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC64FCu, func_08BC64FC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6518u, func_08BC6518, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BC6534u, func_08BC6534, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

// A function-local static built once. Returns at once when the guard byte at 0x08D76288 is non-zero, or when cxa_guard_acquire on the guard answers zero
// (another thread builds it). Else it fills the object of init_static_object_record, calls append_to_global_list on it and releases the guard with cxa_guard_release.
// Branches the routes do not take (checked against the asm by hand): the contended guard (cxa_guard_acquire answering zero).
GT_FUNCTION(0x08BC6550u, register_static_object_once_2, Void, (Game &game)) {
    GT_FRAME(0x10u);
    constexpr u32 kGuard = &g_static_object_guard;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, kGuard)))) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) == 0u) return;
    const u32 first_value = static_cast<u32>(func_08B9E208(game));
    const Ptr<Object_08BC6550_s0> object = static_cast<u32>(init_static_object_record(game));
    const u32 second_value = func_08BBD42C(game);
    object->f30 = first_value;
    object->f8 = text_08CA0ED8;
    object->f2C = second_value;
    const u32 object_again = static_cast<u32>(init_static_object_record(game));
    append_to_global_list(game, object_again);
    cxa_guard_release(game, kGuard);
}

GT_FUNCTION(0x08BC7724u, func_08BC7724, Word, (Game &game, Ptr<Object_08BBD540> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BC7734u, func_08BC7734, Void, (Game &game, Ptr<Object_08BBD540> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC789Cu, Class_08CC5258_destroy_and_free, Void, (Game &game, Ptr<Object_08BC207C> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BC789C_shared> shared = self->shared_block;
        self->method_table = methods_08CC5258;
        if (shared != 0u) {
                              const u32 uses = shared->use_count;
                              shared->use_count = uses - 1u;
                              if (uses == 1u) {
                                  call_pointer(game, shared->f0->f8, {shared});
                                  const u32 weak = shared->f8;
                                  shared->f8 = weak - 1u;
                                  if (weak == 1u) call_pointer(game, shared->f0->fC, {shared});
                              }
                          }
        self->method_table = methods_08CBF488;
    }
    operator_delete(game, self);
}

} // namespace gt::game
