// Functions from 08BB8000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BB8068u, func_08BB8068, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3200;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8078u, func_08BB8078, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB8080u, func_08BB8080, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3200;
    return methods_08CC3200;
}

// Sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BB80A8u, Class_08CC32D0_destroy_and_delete, Void, (Game &game, Ptr<Object_08BAC018> self)) {
    self->method_table = methods_08CC2128;
    self->fourth_method_table = methods_08CC2170;
    self->third_method_table = methods_08CC2158;
    self->second_method_table = methods_08CC2140;
    operator_delete(game, self);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BB8090u, Class_08CC332C_destroy_from_interior_pointer, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy_and_delete(game, part - 0xCu);
}

GT_FUNCTION(0x08BB8098u, Class_08CC3318_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy_and_delete(game, part - 0x8u);
}

GT_FUNCTION(0x08BB80A0u, Class_08CC3300_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy_and_delete(game, part - 0x4u);
}

GT_FUNCTION(0x08BB80DCu, func_08BB80DC, Word, (Game &game, Ptr<Object_088C5BF0_3> self)) {
    return func_088C4EB0(game, self + 0xFFFFFFFCu);
}

// Adjustor thunk: moves the first argument back to the object start.
GT_FUNCTION(0x08BB80E4u, func_08BB80E4, Word, (Game &game, Ptr<Object_088C5BF0_3> self_part, u32 index, Ptr<Object_088C4EB8_2> output)) {
    return Class_08CC32D0_copy_second_table_entry(game, self_part + 0xFFFFFFFCu, index, output);
}

GT_FUNCTION(0x08BB80ECu, func_08BB80EC, Word, (Game &game, Ptr<Object_088C5834> self, Ptr<Object_088AEFD4_1> a1)) {
    return Class_08CC32D0_probe_ground_at_contact(game, self + 0xFFFFFFF8u, a1);
}

GT_FUNCTION(0x08BB80F4u, func_08BB80F4, Word, (Game &game, u32 self)) {
    return func_088C4F94(game, self + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08BB80FCu, func_08BB80FC, Float, (Game &game, u32 self, u32 index)) {
    return Class_08CC32D0_get_point_value_or_zero(game, self + 0xFFFFFFF4u, index);
}

// Adjustor thunk: moves the first argument back to the object start.
GT_FUNCTION(0x08BB8104u, func_08BB8104, Word, (Game &game, u32 self_part, u32 index, Ptr<Object_088C4FFC_2> out)) {
    return Class_08CC32D0_copy_point_position(game, self_part + 0xFFFFFFF4u, index, out);
}

// Sets the method tables of its bases.
GT_FUNCTION(0x08BB8124u, Class_08CC32D0_destroy, Void, (Game &game, Ptr<Object_08BAC018> self)) {
    self->method_table = methods_08CC2128;
    self->fourth_method_table = methods_08CC2170;
    self->third_method_table = methods_08CC2158;
    self->second_method_table = methods_08CC2140;
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BB810Cu, Class_08CC332C_destroy, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy(game, part - 0xCu);
}

GT_FUNCTION(0x08BB8114u, Class_08CC3318_destroy, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy(game, part - 0x8u);
}

GT_FUNCTION(0x08BB811Cu, Class_08CC3300_destroy, Void, (Game &game, u32 part)) {
    Class_08CC32D0_destroy(game, part - 0x4u);
}

GT_FUNCTION(0x08BB8158u, Class_08CC33C0_destroy, Word, (Game &game, Ptr<Object_088C63A8> self)) {
    self->method_table = methods_08CC33C0;
    return methods_08CC33C0;
}

GT_FUNCTION(0x08BB8168u, Class_08CC33C0_destroy_and_free, Void, (Game &game, Ptr<Object_088C63A8> self)) {
    self->method_table = methods_08CC33C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8178u, func_08BB8178, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB8180u, func_08BB8180, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8188u, func_08BB8188, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8190u, func_08BB8190, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB8198u, func_08BB8198, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB81A0u, func_08BB81A0, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB81A8u, func_08BB81A8, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB81B0u, func_08BB81B0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81B8u, func_08BB81B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81C0u, func_08BB81C0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81C8u, func_08BB81C8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81D0u, func_08BB81D0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81D8u, func_08BB81D8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81E0u, func_08BB81E0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB81E8u, func_08BB81E8, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BB81F0u, func_08BB81F0, Void, (Game &)) {
}

GT_FUNCTION(0x08BB81F8u, Class_08CC33A8_destroy, Word, (Game &game, Ptr<Object_088C541C> self)) {
    self->method_table = methods_08CC33A8;
    return methods_08CC33A8;
}

GT_FUNCTION(0x08BB8208u, Class_08CC33A8_destroy_and_free, Void, (Game &game, Ptr<Object_088C541C> self)) {
    self->method_table = methods_08CC33A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8218u, func_08BB8218, Void, (Game &game, Ptr<Object_088C544C> self)) {
    self->method_table = methods_08CC33A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8228u, func_08BB8228, Word, (Game &game, Ptr<Object_088C544C> self)) {
    self->method_table = methods_08CC33A8;
    return methods_08CC33A8;
}

GT_FUNCTION(0x08BB8238u, func_08BB8238, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8248u, func_08BB8248, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8250u, func_08BB8250, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8258u, func_08BB8258, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8260u, func_08BB8260, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8268u, func_08BB8268, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8270u, func_08BB8270, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    return methods_08CBF518;
}

// func_XXXXXXXX (pair_tail): see pair_tail.
GT_FUNCTION(0x08BB8280u, Class_08CC3468_draw_strips_on_instance, Word, (Game &game, Ptr<u32>, u32 argument)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        result = func_088C7F64(game);
    }
    return draw_strips_if_enabled(game, result, argument);
}

GT_FUNCTION(0x08BB82ACu, func_08BB82AC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BB82BCu, Class_08CC3468_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB82F0u, func_08BB82F0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8300u, func_08BB8300, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8308u, func_08BB8308, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8310u, func_08BB8310, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8318u, func_08BB8318, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8320u, func_08BB8320, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8328u, Class_08CC34B8_draw_sprites_on_instance, Word, (Game &game, Ptr<u32>, u32 argument)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        result = get_forwarded_static_instance(game);
    }
    return draw_sprites_if_enabled(game, result, argument);
}

GT_FUNCTION(0x08BB8354u, func_08BB8354, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BB8364u, func_08BB8364, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BB8374u, Class_08CC34B8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB83A8u, func_08BB83A8, Void, (Game &game, Ptr<Object_088CB414> self)) {
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB83B8u, func_08BB83B8, Void, (Game &)) {
}

GT_FUNCTION(0x08BB83C0u, func_08BB83C0, Void, (Game &)) {
}

GT_FUNCTION(0x08BB83C8u, func_08BB83C8, Void, (Game &)) {
}

GT_FUNCTION(0x08BB83D0u, func_08BB83D0, Void, (Game &)) {
}

GT_FUNCTION(0x08BB83D8u, func_08BB83D8, Word, (Game &game, Ptr<Object_088CB414> self)) {
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BB83E8u, Class_08CC3508_draw_colored_trails, Word, (Game &game, Ptr<u32>, u32 argument)) {
    Ptr<Object_088CB414> result = 0u;
    {
        GT_FRAME(0x10u);
        result = get_driving_line_disp_flags(game);
    }
    return draw_four_colored_trails(game, result, argument);
}

GT_FUNCTION(0x08BB8414u, func_08BB8414, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BB8424u, Class_08CC3508_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8458u, func_08BB8458, Void, (Game &game, Ptr<Object_088CDF50> self)) {
    self->method_table = methods_08CC1AA8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8468u, func_08BB8468, Word, (Game &game, Ptr<Object_088CDF50> self)) {
    self->method_table = methods_08CC1AA8;
    return methods_08CC1AA8;
}

GT_FUNCTION(0x08BB8478u, func_08BB8478, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB8480u, func_08BB8480, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF368;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8490u, func_08BB8490, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF368;
    return methods_08CBF368;
}

GT_FUNCTION(0x08BB84A0u, func_08BB84A0, Void, (Game &game, Ptr<Object_088CE56C> self)) {
    self->method_table = methods_08CC2790;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB84B0u, func_08BB84B0, Word, (Game &game, Ptr<Object_088CE56C> self)) {
    self->method_table = methods_08CC2790;
    return methods_08CC2790;
}

GT_FUNCTION(0x08BB84C0u, func_08BB84C0, Void, (Game &game, Ptr<Object_08867D0C_1> self)) {
    self->method_table = pointer_cast<Object_088CD73C_table>(methods_08CBF368);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB84D0u, func_08BB84D0, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    self->method_table = pointer_cast<Object_088CD73C_table>(methods_08CBF368);
    return methods_08CBF368;
}

GT_FUNCTION(0x08BB84E0u, func_08BB84E0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3710;
    return methods_08CC3710;
}

GT_FUNCTION(0x08BB84F0u, func_08BB84F0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3710;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8500u, func_08BB8500, Void, (Game &game, Ptr<Object_08BB8500>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08BB8580u, func_08BB8580, Word, (Game &game, Ptr<Object_08BB8500> self)) {
    self->method_table = methods_08CC3710;
    return methods_08CC3710;
}

GT_FUNCTION(0x08BB8590u, func_08BB8590, Void, (Game &game, Ptr<Object_08BB8500> self)) {
    self->method_table = methods_08CC3710;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB85A0u, Class_08CC3728_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    return methods_08CC3728;
}

GT_FUNCTION(0x08BB85B0u, Class_08CC3728_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB85C0u, func_08BB85C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3760;
    return methods_08CC3760;
}

GT_FUNCTION(0x08BB85D0u, func_08BB85D0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB869Cu, func_08BB869C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3760;
    return methods_08CC3760;
}

GT_FUNCTION(0x08BB86ACu, func_08BB86AC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB86BCu, func_08BB86BC, Word, (Game &game, Ptr<Object_088E60B4> self)) {
    return Class_08C89E7C_step_pair_state_machines(game, self);
}

GT_FUNCTION(0x08BB86C4u, func_08BB86C4, Void, (Game &game, Ptr<Object_088E70C0> self)) {
    self->method_table = methods_08CC1AA8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB86D4u, func_08BB86D4, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    self->method_table = methods_08CC1AA8;
    return methods_08CC1AA8;
}

GT_FUNCTION(0x08BB86E4u, Class_08CC3A20_destroy, Word, (Game &game, Ptr<Object_08BB86E4> self)) {
    self->method_table = methods_08CC3A20;
    return func_08B08340(game, pointer_cast<Object_088A10B4>(self));
}

GT_FUNCTION(0x08BB86F4u, Class_08CC3A20_destroy_and_free, Void, (Game &game, Ptr<Object_08BB86E4> self)) {
    self->method_table = methods_08CC3A20;
    {
        GT_FRAME(0x10u);
        func_08B08340(game, pointer_cast<Object_088A10B4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8728u, func_08BB8728, Word, (Game &game, Ptr<Object_08BB86E4> self)) {
    return copy_all_source_buffers(game, self->owner);
}

GT_FUNCTION(0x08BB8730u, Class_08CC3AA8_destroy, Word, (Game &game, Ptr<Object_088F0A20> self)) {
    self->method_table = methods_08CC3AA8;
    return methods_08CC3AA8;
}

GT_FUNCTION(0x08BB8740u, Class_08CC3AA8_destroy_and_free, Void, (Game &game, Ptr<Object_088F0A20> self)) {
    self->method_table = methods_08CC3AA8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8750u, func_08BB8750, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8758u, func_08BB8758, Word, (Game &, Ptr<Object_088DB5CC_1> self)) {
    return self + 36u;
}

// fill_halfword_range_2(first, last, value*): every halfword of [first, last) takes the low 16 bits of the word *value.
GT_FUNCTION(0x08BB8760u, fill_halfword_range_2, Void, (Game &game, Ptr<u16> begin, u32 last, Ptr<Object_08BB8760_2> object)) {
    const u32 value = object->f0;
    for (Ptr<u16> p = begin; p != last; ++p) *p = value;
}

GT_FUNCTION(0x08BB88ECu, func_08BB88EC, Void, (Game &game, Ptr<s8> begin, u32 end, Ptr<u32> source)) {
    func_08BB88FC(game, begin, end, source);
}

GT_FUNCTION(0x08BB8ABCu, write_description_byte_returning_writer, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance_2(game, self, source, 1u);
    return self;
}

GT_FUNCTION(0x08BB8AE8u, write_four_bytes_2, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance_2(game, self, source, 4u);
    return self;
}

GT_FUNCTION(0x08BB8B14u, write_description_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance_2(game, self, pointer_cast<Object_088F18CC_1>(source), 1u);
}

GT_FUNCTION(0x08BB8B40u, read_description_byte_returning_reader, Word, (Game &game, u32 self, u32 second)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance_2(game, self, second, 0x1u);
    return self;
}

GT_FUNCTION(0x08BB8B6Cu, read_four_bytes_2, Word, (Game &game, u32 self, Ptr<Object_088BA534_1> second)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance_2(game, self, second, 0x4u);
    return self;
}

GT_FUNCTION(0x08BB8B98u, read_description_byte_void, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> second)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance_2(game, self, second, 0x1u);
}

GT_FUNCTION(0x08BB8BC4u, func_08BB8BC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B18;
    return methods_08CC3B18;
}

GT_FUNCTION(0x08BB8BD4u, func_08BB8BD4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B18;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8CDCu, func_08BB8CDC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B18;
    return methods_08CC3B18;
}

GT_FUNCTION(0x08BB8CECu, func_08BB8CEC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B18;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8CFCu, write_eight_bytes_2, Void, (Game &game, u32 self, Ptr<Object_088F0EF4> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance_2(game, self, pointer_cast<Object_088F18CC_1>(source), 8u);
}

GT_FUNCTION(0x08BB8D28u, read_eight_bytes_3, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> second)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance_2(game, self, second, 0x8u);
}

// func_0888F3CC with other constants:
GT_FUNCTION(0x08BB8D54u, func_08BB8D54, Void, (Game &game, Ptr<Object_08BB8D54> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08BB8E14u, write_64_bytes, Void, (Game &game, u32 self, Ptr<Object_088F1588> source)) {
    GT_FRAME(0x10u);
    (void)write_bytes_and_advance_2(game, self, pointer_cast<Object_088F18CC_1>(source), 64u);
}

GT_FUNCTION(0x08BB8E40u, read_64_bytes, Void, (Game &game, u32 self, Ptr<Object_088BA534_1> second)) {
    GT_FRAME(0x10u);
    read_bytes_and_advance_2(game, self, second, 0x40u);
}

GT_FUNCTION(0x08BB8E6Cu, func_08BB8E6C, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8E74u, func_08BB8E74, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8E7Cu, func_08BB8E7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8E84u, func_08BB8E84, Void, (Game &)) {
}

GT_FUNCTION(0x08BB8E8Cu, Class_08CC3BD0_destroy, Word, (Game &game, Ptr<Object_08BB8E8C> self)) {
    self->method_table = methods_08CC3BD0;
    return methods_08CC3BD0;
}

GT_FUNCTION(0x08BB8E9Cu, Class_08CC3BD0_destroy_and_free, Void, (Game &game, Ptr<Object_08BB8E8C> self)) {
    self->method_table = methods_08CC3BD0;
    operator_delete(game, self);
}

// Halfword entry a1 of the table, 0xFFFF when out of range.
GT_FUNCTION(0x08BB8EACu, Class_08CC3BA8_get_halfword_entry, Word, (Game &game, Ptr<Object_08BB8EAC> self, u32 index)) {
    const u32 count = self->entry_count;
    u32 result = 0xFFFFu;
    if (index < count) result = self->entries[index].f2;
    return result;
}

// func_0881ACA0 with other constants:
GT_FUNCTION(0x08BB8ED0u, func_08BB8ED0, Word, (Game &, Ptr<Object_08BB8EAC> object, u32 index)) {
    return object + (index << 2) + 0x8u;
}

// a1 plus the halfword of entry a1 of the table at self+4.
GT_FUNCTION(0x08BB8EE0u, func_08BB8EE0, Word, (Game &game, Ptr<Object_08BB8EAC> self, u32 index)) {
    return index + self->entries[index].f0;
}

GT_FUNCTION(0x08BB8EF4u, func_08BB8EF4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B90;
    return methods_08CC3B90;
}

GT_FUNCTION(0x08BB8F04u, func_08BB8F04, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B90;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB8F14u, Class_08CC3B30_destroy, Word, (Game &game, Ptr<Object_088F1B60> self)) {
    // Destructor: destroys the two 0x408-byte members, the list at +4, then the base.
    {
        GT_FRAME(0x20u);
        self->method_table = methods_08CC3B30;
        Class_08CC3E50_destroy(game, address_of(self->part_array));
        const Ptr<Object_08BB8EAC> first = self + 0x30u;
        u32 member = self + 0x840u;
        if (first != 0u && first != member) {
            u32 header = self + 0x438u;
            u32 left = 2u;
            do {
                const Ptr<Object_08BB8F14_vtable> vtable = word(game, header);
                member -= 0x408u;
                --left;
                const u32 destroy = vtable->destroy;
                low_word_before(game, vtable);
                header -= 0x408u;
                call_address(game, destroy, {member});
            } while (left != 0u);
        }
        LightMutex_delete_mutex(game, self + 4u);
    }
    return func_08AF20E8(game, address_of(self->method_table));
}

// 0x08BB8FA8 (a0 = object): store the vtable, destroy a0+0x844, call the two embedded vtables' first
// slots (the objects at a0+0x438 / a0+0x30, a0 = the decremented slot pointers), then 0x08B28DC4(a0+4),
// 0x08AF20E8(a0) and tail-call 0x08B64654(a0).
GT_FUNCTION(0x08BB8FA8u, Class_08CC3B30_destroy_2, Void, (Game &game, Ptr<Object_088F1B60> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3B30;
    Class_08CC3E50_destroy(game, address_of(self->part_array));
    if (self + 0x30u != 0u && self + 0x30u != self + 0x840u) {
        u32 slot = self + 0x840u;
        u32 object = self + 0x438u;
        for (u32 count = 2u; count != 0u; --count) {
            const Ptr<u32> value = word(game, object);
            slot -= 0x408u;
            call_address(game, *value, {slot});
            object -= 0x408u;
        }
    }
    LightMutex_delete_mutex(game, self + 4u);
    func_08AF20E8(game, address_of(self->method_table));
    frame.close();
    operator_delete(game, self);
}

// The count at +0x404 in bytes of words.
GT_FUNCTION(0x08BB9064u, func_08BB9064, Word, (Game &game, Ptr<Object_08BB8EAC> self)) {
    return self->entry_count << 2;
}

GT_FUNCTION(0x08BB9070u, func_08BB9070, Word, (Game &, Ptr<Object_08BB8EAC> self)) {
    return self + 4u;
}

GT_FUNCTION(0x08BB90F0u, func_08BB90F0, Word, (Game &game, Ptr<Object_08BB8EAC> self)) {
    self->method_table = methods_08CC3BD0;
    return methods_08CC3BD0;
}

GT_FUNCTION(0x08BB9100u, func_08BB9100, Void, (Game &game, Ptr<Object_08BB8EAC> self)) {
    self->method_table = methods_08CC3BD0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB9110u, func_08BB9110, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B90;
    return methods_08CC3B90;
}

GT_FUNCTION(0x08BB9120u, func_08BB9120, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3B90;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB9174u, func_08BB9174, Void, (Game &)) {
}

GT_FUNCTION(0x08BB917Cu, func_08BB917C, Void, (Game &)) {
}

GT_FUNCTION(0x08BB9184u, func_08BB9184, Void, (Game &)) {
}

GT_FUNCTION(0x08BB918Cu, func_08BB918C, Void, (Game &)) {
}

GT_FUNCTION(0x08BB9194u, get_data_08, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_data_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_data_is_ready)) != 0u) {
            g_08D7606C = data_08C8A21C;
            g_08D76070 = 0u;
            g_08D76068 = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D76068));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_data_is_ready));
        }
    }
    return &g_08D76068;
}

GT_FUNCTION(0x08BB920Cu, func_08BB920C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3C40;
    return methods_08CC3C40;
}

GT_FUNCTION(0x08BB921Cu, func_08BB921C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3C40;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB9354u, func_08BB9354, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3C40;
    return methods_08CC3C40;
}

GT_FUNCTION(0x08BB9364u, func_08BB9364, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3C40;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB93DCu, func_08BB93DC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BB93E4u, func_08BB93E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BB93ECu, func_08BB93EC, Void, (Game &)) {
}

GT_FUNCTION(0x08BB93F4u, func_08BB93F4, Word, (Game &game, Ptr<Object_08BB93F4> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BB93FCu, func_08BB93FC, Word, (Game &game, Ptr<Object_08BB93FC> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BB9404u, func_08BB9404, Void, (Game &)) {
}

GT_FUNCTION(0x08BB940Cu, func_08BB940C, Word, (Game &game, u32, Ptr<Object_08BB940C_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// func_08B9B690 with other constants:
GT_FUNCTION(0x08BB9444u, func_08BB9444, Float, (Game &game, u32, Ptr<float> destination, Ptr<float> source)) {
    const float value = *source;
    *destination = value;
    return value;
}

GT_FUNCTION(0x08BB9450u, func_08BB9450, Word, (Game &game, u32, Ptr<Object_08BB9450_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// Class_08CC0BF8_copy_four_words with other constants:
GT_FUNCTION(0x08BB9488u, Class_08CC3D58_copy_four_words, Word, (Game &game, u32, Ptr<Object_08BB9488_1> destination, Ptr<Object_08BB9488_2> source)) {
    const u32 fourth = source->fC;
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    destination->fC = fourth;
    destination->f0 = first;
    destination->f4 = second;
    destination->f8 = third;
    return fourth;
}

GT_FUNCTION(0x08BB94ACu, get_type_key, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_type_key_is_ready)) != 0u) {
            g_08D76080 = 0u;
            g_08D7607C = 0u;
            g_type_key = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_is_ready));
        }
    }
    return &g_type_key;
}

GT_FUNCTION(0x08BB9510u, get_type_key_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_2_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_type_key_2_is_ready)) != 0u) {
            g_08D7608C = 0u;
            g_08D76088 = 0u;
            g_type_key_2 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_2_is_ready));
        }
    }
    return &g_type_key_2;
}

GT_FUNCTION(0x08BB9574u, func_08BB9574, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BB9590u, func_08BB9590, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08BB95ACu, Class_08CC3C70_construct_from_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BB95AC_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BB95ECu, func_08BB95EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BB95FCu, func_08BB95FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB960Cu, func_08BB960C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BB961Cu, func_08BB961C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB962Cu, func_08BB962C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BB963Cu, func_08BB963C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB96FCu, func_08BB96FC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BB9840u, func_08BB9840, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08BB9850u, func_08BB9850, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB9910u, func_08BB9910, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08BB9860(game);
}

GT_FUNCTION(0x08BB9AE4u, func_08BB9AE4, Word, (Game &game, Ptr<Object_08BB9A54> self)) {
    self->method_table = pointer_cast<Object_08BB9B04_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BB9AF4u, func_08BB9AF4, Void, (Game &game, Ptr<Object_08BB9A54> self)) {
    self->method_table = pointer_cast<Object_08BB9B04_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08BB9B90u, func_08BB9B90, Word, (Game &game, Ptr<Object_08BB9AA8> self)) {
    self->method_table = pointer_cast<Object_08BB9BB0_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08BB9BA0u, func_08BB9BA0, Void, (Game &game, Ptr<Object_08BB9AA8> self)) {
    self->method_table = pointer_cast<Object_08BB9BB0_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Class_08CC0290_set_boxed_float with other constants:
GT_FUNCTION(0x08BB9BB0u, Class_08CC3C98_set_boxed_float, Word, (Game &game, u32, Ptr<Object_08BB9BB0_1> slot, Ptr<Object_08BB9BB0_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BB9AA8> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BB9BB0_table>(methods_08CC3CC8);
        const u32 bits = source->f0;
        gt::bits(object->f4) = bits;
        previous = slot->previous;
        slot->previous = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08BB9AA8>(previous)->method_table;
        destructor = Ptr<Object_08BB9BB0_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08BB9D24u, Class_08CC3C98_construct_from_type_cast, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 search_key)) {
    GT_FRAME(0x10u);
    const u32 found = cast_by_type_key(game, search_key);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BB992C(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BB9D84u, Class_08CC3CC8_get_type_key, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_2_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_type_key_2_is_ready)) != 0u) {
        g_08D7608C = 0u;
        g_08D76088 = 0u;
        g_type_key_2 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_2_is_ready));
    }
    return &g_type_key_2;
}

GT_FUNCTION(0x08BB9DE8u, Class_08CC3C98_get_type_key, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_2_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_type_key_2_is_ready)) != 0u) {
        g_08D7608C = 0u;
        g_08D76088 = 0u;
        g_type_key_2 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_2_is_ready));
    }
    return &g_type_key_2;
}

GT_FUNCTION(0x08BB9F4Cu, Class_08CC3D58_construct_from_type_cast, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 search_key)) {
    GT_FRAME(0x10u);
    const u32 found = cast_by_type_key_2(game, search_key);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BB9718(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BB9FACu, Class_08CC3D88_get_type_key, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_type_key_is_ready)) != 0u) {
        g_08D76080 = 0u;
        g_08D7607C = 0u;
        g_type_key = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_is_ready));
    }
    return &g_type_key;
}

GT_FUNCTION(0x08BBA010u, Class_08CC3D58_get_type_key, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_type_key_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_type_key_is_ready)) != 0u) {
        g_08D76080 = 0u;
        g_08D7607C = 0u;
        g_type_key = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_type_key_is_ready));
    }
    return &g_type_key;
}

GT_FUNCTION(0x08BBA074u, func_08BBA074, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA084u, func_08BBA084, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BBA19Cu, func_08BBA19C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BBA1ACu, func_08BBA1AC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA1BCu, func_08BBA1BC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA1CCu, func_08BBA1CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BBA2D0u, func_08BBA2D0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BBA2E0u, func_08BBA2E0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// Empties `self`, then calls construct_holding_thread_handle with the address of the word `index` of the table that starts at `base` plus the offset in `source`.
GT_FUNCTION(0x08BBA2F0u, Class_08CC3D30_construct_from_table_entry, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08BBA2F0_1> source, u32 base, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 byte_index = index << 2;
    const u32 offset = source->fC;
    self->f0 = 0u;
    const u32 start = base + offset + byte_index;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, start, 0u, byte_index);
    return self;
}

GT_FUNCTION(0x08BBA338u, Class_08CC3E08_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E08;
    return methods_08CC3E08;
}

GT_FUNCTION(0x08BBA348u, Class_08CC3E08_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E08;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA358u, func_08BBA358, Void, (Game &game, Ptr<Object_088F4AB8> self)) {
    self->method_table = methods_08CC3E08;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA368u, func_08BBA368, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E38;
    return methods_08CC3E38;
}

GT_FUNCTION(0x08BBA378u, func_08BBA378, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E38;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA400u, func_08BBA400, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E38;
    return methods_08CC3E38;
}

GT_FUNCTION(0x08BBA410u, func_08BBA410, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3E38;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA420u, func_08BBA420, Word, (Game &game, Ptr<Object_088F4AB8> self)) {
    self->method_table = methods_08CC3E08;
    return methods_08CC3E08;
}

// Sets the vtables of the object in a1, then 08B64654.
GT_FUNCTION(0x08BBA430u, Class_08CC3E20_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08BB8E8C> object)) {
    if (object == 0u) {
        return;
    }
    object->tertiary_method_table = methods_08CC3E08;
    object->method_table = methods_08CC3BD0;
    object->secondary_method_table = methods_08CC3BD0;
    operator_delete(game, object);
}

GT_FUNCTION(0x08BBA460u, Class_08CC3E60_destroy, Word, (Game &game, Ptr<Object_08898F78> self)) {
    self->method_table = methods_08CC3E60;
    return methods_08CC3E60;
}

GT_FUNCTION(0x08BBA470u, Class_08CC3E60_destroy_and_free, Void, (Game &game, Ptr<Object_08898F78> self)) {
    self->method_table = methods_08CC3E60;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA480u, func_08BBA480, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBA488u, func_08BBA488, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA490u, func_08BBA490, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBA498u, Class_08CC4040_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4040;
    return methods_08CC4040;
}

GT_FUNCTION(0x08BBA4A8u, Class_08CC4040_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4040;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA4B8u, func_08BBA4B8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4C0u, func_08BBA4C0, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4C8u, func_08BBA4C8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4D0u, func_08BBA4D0, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4D8u, func_08BBA4D8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4E0u, func_08BBA4E0, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4E8u, func_08BBA4E8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4F0u, func_08BBA4F0, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA4F8u, func_08BBA4F8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA500u, func_08BBA500, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA508u, func_08BBA508, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA510u, func_08BBA510, Void, (Game &)) {
}

GT_FUNCTION(0x08BBA518u, Class_08CC4020_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4020;
    return methods_08CC4020;
}

GT_FUNCTION(0x08BBA528u, Class_08CC4020_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4020;
    operator_delete(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBA538u, func_08BBA538, Word, (Game &game, u32)) {
    return func_08BBA540(game);
}

// Thunk for the base at -4: the address of the object at 08CA0C50.
GT_FUNCTION(0x08BBA540u, func_08BBA540, Word, (Game &)) {
    return text_08CA0C50;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBA54Cu, func_08BBA54C, Void, (Game &game, u32 self, u32 value)) {
    func_08BBA554(game, self - 0x4u, value);
}

// Adjusts `this` by -4 and stores value at +8 (the jump target is the next two instructions).
GT_FUNCTION(0x08BBA554u, func_08BBA554, Void, (Game &game, Ptr<Object_08BBA554> self, u32 value)) {
    self->f8 = value;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBA55Cu, func_08BBA55C, Void, (Game &game, u32 self)) {
    func_08BBA564(game, self - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBA570u, func_08BBA570, Word, (Game &game, u32 base, u32 argument, Ptr<Object_08BBA570_2> out)) {
    return Class_08CC3F68_call_virtual_and_clear_output(game, base - 0x18u, argument, out);
}

// Adjusts `this` by -0x18, calls its virtual +0x2C and clears two words of the a2 object; answers 1.
GT_FUNCTION(0x08BBA578u, Class_08CC3F68_call_virtual_and_clear_output, Word, (Game &game, Ptr<Object_08BBA578> self, u32 a1, Ptr<Object_08BBA570_2> out)) {
    const u32 method = self->method_table->f2C;
    GT_FRAME(0x10u);
    call_pointer(game, method, {self, a1, out});
    out->f14 = 0u;
    out->f10 = 0u;
    return 1u;
}

GT_FUNCTION(0x08BBA5B0u, func_08BBA5B0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40A8;
    return methods_08CC40A8;
}

GT_FUNCTION(0x08BBA5C0u, func_08BBA5C0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40A8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA5D0u, func_08BBA5D0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4078;
    return methods_08CC4078;
}

GT_FUNCTION(0x08BBA5E0u, func_08BBA5E0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4078;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBA69Cu, func_08BBA69C, Void, (Game &, Ptr<Object_088FFFF8> cursor, Ptr<Object_08BBA69C_1> last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08BBA7E4u, copy_records_returning_destination, Word, (Game &game, Ptr<Object_08BBA69C_1> begin, u32 end, Ptr<Object_088FFFF8> dest)) {
    // Copies the records of [begin, end) to `dest` — eight words, 0x20 bytes apart — skipping the stores while
    // `dest` is null; returns the destination after the last record.
    for (Ptr<Object_08BBA69C_1> source = begin; source != end; ++source, ++dest) {
        if (dest == 0u) continue;
        const u32 last = source->f0[7u];
        const u32 w0 = source->f0[0u];
        const u32 w1 = source->f0[1u];
        const u32 w2 = source->f0[2u];
        const u32 w3 = source->f0[3u];
        const u32 w4 = source->f0[4u];
        const u32 w5 = source->f0[5u];
        const u32 w6 = source->f0[6u];
        dest->f0[0u] = w0;
        dest->f0[1u] = w1;
        dest->f0[2u] = w2;
        dest->f0[3u] = w3;
        dest->f10.x = w4;
        dest->f10.y = w5;
        dest->f10.f8 = w6;
        dest->f1C = last;
    }
    return dest;
}

// Copies the 8-word block at a2 into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BBA854u, fill_n_records, Void, (Game &game, u32 dest, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[8];
            for (u32 i = 0u; i < 8u; ++i) block[i] = source[i];
            for (u32 i = 0u; i < 8u; ++i) put(game, dest + 4u * i, block[i]);
        }
        dest += 0x20u;
    } while (count != done);
}

GT_FUNCTION(0x08BBAA74u, draw_nearby_objects_with_shadows, Void, (Game &game, Ptr<Object_08BBAA74> self, u32 actor)) {
    GT_FRAME(0x160u);
    GT_LOCAL(Object_08B55140_2, local_C, 0xCu);
    GT_LOCAL(Object_08AF52E4_2, local_3C, 0x3Cu);
    GT_LOCAL(Object_08B4B114_1, local_80, 0x80u);
    if (self->f8 == 0u) {
        return;
    }
    render::get_matrix(game, 1u, address_of(local_3C), 0u, 0u);
    render::get_light(game, 0x65u, 0xDu, &local_C);
    const float scale = g_nearby_object_scale;
    const float limit = hot::psp_mul(scale, scale);
    const Ptr<float> position = get_active_object_vector(game, actor);
    const Ptr<Vector3> direction = forward_to_active_object(game, actor);
    const Ptr<Object_08AF7FF8_1> value = self->f8->track;
    set_current_track(game, self->f8, value);
    const Ptr<Object_08BBAA74_elements> list = self->list;
    const s32 count = static_cast<s32>(call_pointer(game, list->vtable->f8, {list}).v0);
    if (count > 0) {
        put(game, frame.at(0x10Cu), position + 4u);
        put(game, frame.at(0x108u), position + 8u);
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_08BBAA74_elements> elements = self->list;
            call_pointer(game, elements->vtable->fC, {elements, static_cast<u32>(index), frame.at(0x1Cu)});
            const Ptr<Object_088853F0_1> world = self->f8;
            const s32 element = s16_at(game, frame.at(0x1Cu));
            const Ptr<Vector3> point = word(game, frame.at(0x24u));
            const Ptr<Object_08BBAA74_row> row = address_of(world->entries->f0[element]);
            const Ptr<Object_08BBAA74_record> record = world->records[row->record_index];
            const float dx = point->x - *position;
            const float dy = point->y - float_at(game, word(game, frame.at(0x10Cu)));
            const float dz = point->z - float_at(game, word(game, frame.at(0x108u)));
            const float radius = record->f20;
            const float distance = (hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy)) + hot::psp_mul(dz, dz);
            if (hot::psp_mul(limit, hot::psp_mul(radius, radius)) < distance) continue;
            const float along = (hot::psp_mul(dx, direction->x) + hot::psp_mul(dy, direction->y)) +
                                hot::psp_mul(dz, direction->z);
            if (along < hot::psp_mul(radius, std::bit_cast<float>(0xC0000000u))) continue;

            const Ptr<Object_08BBAA74_box> box = word(game, frame.at(0x20u));
            put(game, frame.at(0x2Cu), box->f0);
            put(game, frame.at(0x30u), box->f4);
            put(game, frame.at(0x34u), box->f8);
            put(game, frame.at(0x38u), box->fC);
            put(game, frame.at(0x110u), record + 0x24u);
            put(game, frame.at(0x104u), record + 0x28u);
            put(game, frame.at(0x100u), record + 0x2Cu);
            build_matrix4_from_quaternion_translation(game, frame.at(0x2Cu), &local_80, point->x, point->y, point->z);
            const Ptr<Vector4> plane = word(game, frame.at(0x28u));
            put_float(game, frame.at(0u), point->x);
            const float sum = hot::psp_mul(plane->x, point->x) +
                              hot::psp_mul(plane->z, point->z);
            put_float(game, frame.at(4u), (-(sum + plane->w)) / plane->y);
            put_float(game, frame.at(8u), point->z);
            const float gap = compute_projected_ratio(game, plane, frame.at(0u), &local_3C);
            if (0.0f < gap) {
                put(game, frame.at(0x104u), record + 0x28u);
                put(game, frame.at(0x100u), record + 0x2Cu);
                render::set_depth_offset(game, hot::psp_mul(gap, std::bit_cast<float>(0xBCA3D70Au)));
                render::push_matrix(game);
                build_oblique_projection_matrix(game, frame.at(0xC0u), pointer_cast<Vector3>(&local_C), word(game, frame.at(0x28u)));
                render::multiply_matrix(game, frame.at(0xC0u));
                render::multiply_matrix(game, address_of(local_80));
                render::translate(game, -record->position_x, -record->f28, -record->f2C);
                const u32 slot = (static_cast<u32>(s16_at(game, frame.at(0x1Cu))) << 1) + 1u;
                run_track_entry_for_mode(game, self->f8, slot, value, 0u);
                render::pop_matrix(game);
                render::set_depth_offset(game, 0.0f);
            }
            render::push_matrix(game);
            render::multiply_matrix(game, address_of(local_80));
            render::translate(game, -float_at(game, word(game, frame.at(0x110u))), -float_at(game, word(game, frame.at(0x104u))), -float_at(game, word(game, frame.at(0x100u))));
            const u32 half_slot = static_cast<u32>(s16_at(game, frame.at(0x1Cu))) << 1;
            const Ptr<Object_088853F0_1> current = self->f8;
            const u32 extra = func_08AF2954(game, actor);
            run_track_entry_for_mode(game, current, half_slot, value, extra);
            render::pop_matrix(game);
        }
    }
    reset_pending_object(game, self->f8);
}

GT_FUNCTION(0x08BBAE24u, func_08BBAE24, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

// Copies 0x20-byte records (eight words each) from source_begin up to a1 into the buffer at a2, skipping the copy when the
// destination is null. v0 = the destination after the last record.
GT_FUNCTION(0x08BBAE34u, copy_records, Void, (Game &game, Ptr<u32> source_begin, Ptr<Object_08BBA69C_1> end, u32 dst)) {
    u32 src = source_begin;
    if (source_begin != end) {
        for (;;) {
            if (dst != 0u) {
                u32 words[8];
                for (u32 i = 0; i < 8u; ++i) words[i] = word(game, src + 4u * i);
                for (u32 i = 0; i < 8u; ++i) put(game, dst + 4u * i, words[i]);
            }
            src += 0x20u;
            dst += 0x20u;
            if (src == end) break;
        }
    }
}

// Copies the 8-word block at a2 into each of the a1 entries at a0 (0x20 apart); an entry at address 0 is skipped.
GT_FUNCTION(0x08BBAEA0u, fill_n_32_byte_records, Void, (Game &game, u32 dest, u32 count, Ptr<u32> source)) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            u32 block[8];
            for (u32 i = 0u; i < 8u; ++i) block[i] = source[i];
            for (u32 i = 0u; i < 8u; ++i) put(game, dest + 4u * i, block[i]);
        }
        dest += 0x20u;
    } while (count != done);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBAF7Cu, func_08BBAF7C, Word, (Game &game, u32 base, u32 index, Ptr<Object_08BBAF7C_2> out)) {
    return Class_08CC3F68_describe_group_entry(game, base - 0x18u, index, out);
}

// Thunk (this - 0x18): describes entry a1 (32 bytes) of the current group into the a2 record; answers 1.
GT_FUNCTION(0x08BBAF84u, Class_08CC3F68_describe_group_entry, Word, (Game &game, Ptr<Object_08BBA578> self, u32 index, Ptr<Object_08BBAF7C_2> out)) {
    const u32 group = self->group_entries.f8;
    const Ptr<Object_08BBAF84_slot> slot = (group << 4) - (group << 2) + self;
    const Ptr<Object_08BBAF84_entry> entry = slot->entry_array + (index << 5);
    const u16 count = entry->count;
    out->f8 = entry + 0x10u;
    out->count = count;
    out->fC = 0u;
    out->f2 = 0u;
    out->f4 = entry;
    return 1u;
}

GT_FUNCTION(0x08BBAFC8u, func_08BBAFC8, Word, (Game &game, Ptr<Object_08BBA65C> self)) {
    self->method_table = methods_08CC4078;
    return methods_08CC4078;
}

GT_FUNCTION(0x08BBAFD8u, func_08BBAFD8, Void, (Game &game, Ptr<Object_08BBA65C> self)) {
    self->method_table = methods_08CC4078;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBAFE8u, func_08BBAFE8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40A8;
    return methods_08CC40A8;
}

GT_FUNCTION(0x08BBAFF8u, func_08BBAFF8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40A8;
    operator_delete(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBB144u, func_08BBB144, Word, (Game &game, u32 self)) {
    return Class_08CC3F68_get_group_entry_count(game, self - 0x18u);
}

// Thunk (this - 0x18): the number of 32-byte elements in the current bucket.
GT_FUNCTION(0x08BBB14Cu, Class_08CC3F68_get_group_entry_count, Word, (Game &game, Ptr<Object_08BBA578> self)) {
    const u32 bucket = self + self->group_entries.f8 * 12u + 0x10u;
    const u32 begin = word(game, bucket + 0xCu);
    return static_cast<u32>(static_cast<s32>(word(game, bucket + 0x10u) - begin) >> 5);
}

// --- a vector of 32-byte elements: insert `count` copies of a value at a position ---
//
// a0 = the vector {begin, finish, end of storage}, a1 = the position, a2 = the count, a3 = the value.
// With room left past the finish, the elements after the position move up and the new range is filled; otherwise a
// new block is allocated (max(size, count) more elements), the head, the fill and the tail are built into it and
// the old block is destroyed and freed.
GT_FUNCTION(0x08BBB178u, insert_32_byte_element_copies, Void, (Game &game, Ptr<Object_08BBA6AC> vector, Ptr<Object_08BBA69C_1> position, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x60u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    const Ptr<Object_088FFFF8> start = vector->begin;
    const Ptr<Object_08BBA69C_1> finish = vector->end;
    const u32 after = static_cast<u32>(static_cast<s32>(finish - position) >> 5);
    if ((static_cast<u32>(static_cast<s32>(vector->capacity - finish) >> 5)) < count) {
        // No room: the new capacity is max(size, count) elements more than the size (the size of a vector whose
        // largest possible capacity would overflow reports through 0x08B5ADDC first).
        const u32 size = static_cast<u32>(static_cast<s32>(finish - start) >> 5);
        put(game, frame.at(8u), size);
        if (0x07FFFFFFu - size < count) (void)throw_length_error(game, text_08CA0C58);
        const u32 wanted = word(game, size < count ? frame.at(0x30u) : frame.at(8u));
        const u32 grown = size + wanted;
        // The overflow arm of the capacity check asks for a negative byte count, as the original does.
        const u32 bytes = grown < size ? 0xFFFFFFE0u : grown << 5;
        const Ptr<Object_088FFFF8> fresh = bytes != 0u ? Ptr<Object_088FFFF8>(static_cast<u32>(gt_libc_malloc(game, bytes))) : nullptr;
        const Ptr<Object_088FFFF8> old_start = bytes != 0u ? Ptr<Object_088FFFF8>(vector->begin) : start;  // read again after the allocation
        const Ptr<Object_088FFFF8> head_end = copy_records_returning_destination(game, pointer_cast<Object_08BBA69C_1>(old_start), position, fresh);
        // Each result kept here is the one of the call before the next `jal`: its delay slot saves v0.
        fill_n_records(game, head_end, word(game, frame.at(0x30u)), value);
        const Ptr<Object_08BBA69C_1> ended = copy_records_returning_destination(game, position, vector->end, head_end + (word(game, frame.at(0x30u)) << 5));
        func_08BBAE24(game, vector->begin, vector->end);
        if (vector->begin != 0u) (void)gt_libc_free(game, vector->begin);
        const u32 new_end = fresh + bytes;
        vector->capacity = new_end;
        vector->end = ended;
        vector->begin = fresh;
        return;
    }
    for (u32 word_index = 0; word_index < 8u; ++word_index)
        put(game, frame.at(0x0Cu) + 4u * word_index, value[word_index]);
    if (count < after) {
        // The elements after the position move up by `count`: the last `count` into unused storage, the rest down
        // from there.
        copy_records(game, finish - (count << 5), finish, finish);
        const u32 shift = word(game, frame.at(0x30u)) << 5;
        const Ptr<u32> centre = finish - shift;
        vector->end = vector->end + shift;
        const s32 moves = static_cast<s32>(centre - position) >> 5;
        u32 source = centre;
        u32 target = finish;
        for (s32 moved = 0; moved < moves; ++moved) {
            target -= 0x20u;
            source -= 0x20u;
            for (u32 word_index = 0; word_index < 8u; ++word_index)
                Ptr<Object_08BBA69C_1>(target)->f0[word_index] = word(game, source + 4u * word_index);
              // the copy loads through v0, which the fill can leave
        }
        fill_vector_record_range(game, position, position + (word(game, frame.at(0x30u)) << 5), frame.at(0x0Cu));
        return;
    }
    fill_n_32_byte_records(game, finish, count - after, frame.at(0x0Cu));
    const Ptr<Object_08BBA69C_1> extended = vector->end + ((word(game, frame.at(0x30u)) - after) << 5);
    vector->end = extended;
    copy_slot_range(game, position, finish, extended);
    vector->end = vector->end + (after << 5);
    fill_vector_record_range(game, position, finish, frame.at(0x0Cu));
}

// Releases what it holds, sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BBB460u, Class_08CC3F68_destroy_and_delete, Void, (Game &game, Ptr<Object_08BA6068> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3F68;
    self->secondary_method_table = methods_08CC3FA0;
    self->third_method_table = methods_08CC3FBC;
    if (self + 0x1Cu != 0u) {
        u32 slot = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left, slot -= 0xCu) {
            const u32 begin = Ptr<Object_08BBB450_slot>(slot)->f0;
            const u32 end = Ptr<Object_08BBB450_slot>(slot)->f4;
            func_08BBAE24(game, begin, end);
            const u32 storage = Ptr<Object_08BBB450_slot>(slot)->f0;
            if (storage != 0u) gt_libc_free(game, storage);
        }
    }
    self->third_method_table = methods_08CC4040;
    self->secondary_method_table = methods_08CC4020;
    self->method_table = methods_08CC1730;
    func_08AF20E8(game, address_of(self->method_table));
    operator_delete(game, self);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBB450u, Class_08CC3FBC_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC3F68_destroy_and_delete(game, part - 0x18u);
}

GT_FUNCTION(0x08BBB458u, Class_08CC3FA0_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC3F68_destroy_and_delete(game, part - 0x4u);
}

// Releases what it holds, sets the method tables of its bases.
GT_FUNCTION(0x08BBB550u, Class_08CC3F68_destroy, Word, (Game &game, Ptr<Object_08BA6068> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3F68;
    self->secondary_method_table = methods_08CC3FA0;
    self->third_method_table = methods_08CC3FBC;
    if (self + 0x1Cu != 0u) {
        u32 slot = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left, slot -= 0xCu) {
            const u32 begin = Ptr<Object_08BBB450_slot>(slot)->f0;
            const u32 end = Ptr<Object_08BBB450_slot>(slot)->f4;
            func_08BBAE24(game, begin, end);
            const u32 storage = Ptr<Object_08BBB450_slot>(slot)->f0;
            if (storage != 0u) gt_libc_free(game, storage);
        }
    }
    self->third_method_table = methods_08CC4040;
    self->secondary_method_table = methods_08CC4020;
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBB540u, Class_08CC3FBC_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC3F68_destroy(game, part - 0x18u);
}

GT_FUNCTION(0x08BBB548u, Class_08CC3FA0_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC3F68_destroy(game, part - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBB628u, Class_08CC3FD8_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC3FD8_destroy(game, self - 0x4u);
}

GT_FUNCTION(0x08BBB630u, Class_08CC3FD8_destroy, Word, (Game &game, Ptr<Object_08BBB630> self)) {
    self->method_table = methods_08CC1730;
    self->secondary_method_table = methods_08CC4020;
    return func_08AF20E8(game, address_of(self->method_table));
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBB64Cu, func_08BBB64C, Void, (Game &game, u32 self)) {
    Class_08CC3FD8_destroy_and_delete(game, self - 0x4u);
}

// Thunk destructor (this - 4): sets the vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BBB654u, Class_08CC3FD8_destroy_and_delete, Void, (Game &game, Ptr<Object_08BBB630> self)) {
    {
        GT_FRAME(0x10u);
        self->secondary_method_table = methods_08CC4020;
        self->method_table = methods_08CC1730;
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Sets bit 15 of the halfword at +2.
GT_FUNCTION(0x08BBB694u, func_08BBB694, Word, (Game &game, Ptr<Object_08BBB694> self)) {
    const u32 flags = self->flags | 0xFFFF8000u;
    self->flags = static_cast<u16>(flags);
    return flags;
}

GT_FUNCTION(0x08BBB6A8u, func_08BBB6A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40F8;
    return methods_08CC40F8;
}

GT_FUNCTION(0x08BBB6B8u, func_08BBB6B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC40F8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBB6C8u, Class_08CC40E0_release_object, Void, (Game &game, Ptr<Object_08BBB6C8>, Ptr<Object_08BBB6C8_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BBB6E8u, func_08BBB6E8, Void, (Game &, Ptr<Object_08BBB6E8> cursor, Ptr<Object_08BBB6E8> last)) {
    while (cursor != last) ++cursor;
}

// 0x08BBB6F8(self, destination, source): copies (word(self + 4) - source) / 4 records of two halfwords each from source
// to destination, advances destination by 4 until it equals word(self + 4) (func_08BBB6E8), and subtracts
// (source - destination) rounded down to 4 from word(self + 4). v0 = destination.
GT_FUNCTION(0x08BBB6F8u, erase_halfword_pair_range, Void, (Game &game, Ptr<Object_08BBB6F8> self, Ptr<Object_08BBB6F8_1> destination, Ptr<Object_08BBB6F8_2> source)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(self->end - source) >> 2;
    Ptr<Object_08BBB6F8_1> at = destination;
    for (s32 index = 0; index < count; ++index) {
        at->records[0u].pairs[0u].f0 = source[index].f0;
        at->records[0u].pairs[0u].f2 = source[index].f2;
        ++at;
    }
    func_08BBB6E8(game, address_of(at->records[0u]), self->end);
    self->end = self->end - ((source - destination) & ~3u);
}

// 0x08BBB790 (a0 = first, a1 = last, a2 = a holder): for every 4-byte slot from a0 to a1 (exclusive) call the word
// at the slot plus the holder's offset — through the virtual at that word when the holder's second word is odd —
// with a0 = the slot plus half the second word. v0 = the holder's offset, v1 = its second word.
GT_FUNCTION(0x08BBB790u, call_on_each_element, DoubleWord, (Game &game, Ptr<Object_08BBB790> begin, u32 end, Ptr<Object_08BBB790_2> holder)) {
    GT_FRAME(0x40u);
    const u32 offset = holder->function;
    const u32 span = holder->span;
    if (begin != end) {
        const u32 indirect = span & 1u;
        const u32 half = static_cast<u32>(signed_of(span) >> 1);
        u32 current = begin;
        do {
            const Ptr<Object_08BBB790_slot> slot = current + half;
            const u32 target = indirect != 0u ? word(game, slot->base_offset + offset) : offset;
            call_pointer(game, target, {slot});
            current += 4u;
        } while (current != end);
    }
    return pair(offset, span);
}

GT_FUNCTION(0x08BBB838u, func_08BBB838, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// 0x08BBB848: copies 4-byte elements as two halfwords from [a0, a1) to a2, skipping a null destination;
// v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BBB848u, copy_halfword_pair_range, Word, (Game &game, Ptr<Object_08BBB6E8> src, Ptr<Object_08BBB6E8> end, Ptr<Object_08BBB6E8> dst)) {
    while (src != end) {
        const Ptr<Object_08BBB6E8> next = src + 4u;
        if (dst != 0u) {
            const u32 high = src->pairs[0u].f2;
            const u32 low = src->pairs[0u].f0;
            dst->pairs[0u].f2 = high;
            dst->pairs[0u].f0 = low;
        }
        src = next;
        ++dst;
    }
    return dst;
}

GT_FUNCTION(0x08BBB8F8u, func_08BBB8F8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08BBB908u, erase_word_vector_entries, Void, (Game &game, Ptr<Object_08BBB908> self, Ptr<u8> start, Ptr<u8> end)) {
    GT_FRAME(0x30u);
    const u32 masked = (end - start) & ~((1u << 2u) - 1u);
    const u32 tail = self->end - end;
    gt_libc_memmove(game, start, end, tail);
    func_08BBB8F8(game, tail + start, self->end);
    self->end -= masked;
}

// 0x08BBB988 (a0 = a table holder, a1 = an index, a2 = the output record): the entry is index * 4 into the table's
// word at +4; 0x08B03BB4 looks the entry's signed halfword at +0 up under the holder's word at +0x1C. The output gets
// the entry's +2 sign-extended to 15 bits at +0, zero at +2, the object at +4, the object's +0x20 / +0x38 / +0x50 at
// +8 / +0x10 / +0x14 and — unless the object's +0xE2 has bit 0 — the object's +0xB0 at +0xC. v0 = 1 when bit 2 of the
// object's +0xE2 is clear or the entry's +2 has bit 15 set, else 0.
GT_FUNCTION(0x08BBB988u, Class_08CC40C0_get_entry_record, Word, (Game &game, Ptr<Object_08BBB988> holder, u32 index, Ptr<Object_08BBB988_2> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBB988_entry> entry = word(game, holder + 4u) + (index << 2);
    const Ptr<Object_08BBB988_object> object = get_element_3(game, pointer_cast<Object_08B03BB4>(holder->f1C), static_cast<u32>(static_cast<s32>(static_cast<s16>(
                                                       entry->index))));
    const u32 flags = object->flags;
    const u32 trimmed = static_cast<u32>(static_cast<s32>(static_cast<u32>(entry->f2) << 17) >> 17);
    out->f0 = static_cast<u16>(trimmed);
    out->f2 = 0u;
    out->f4 = object;
    out->f8 = object + 0x20u;
    out->flagged_pointer = (flags & 1u) != 0u ? object + 0xB0u : 0u;
    out->f10 = object + 0x38u;
    out->f14 = object + 0x50u;
    return (flags & 4u) == 0u || (entry->f2 & 0x8000u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BBBA34u, func_08BBBA34, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// insert_halfword_pair(vector, position, value): the libstdc++ vector::_M_insert_aux for 4-byte elements of two halfwords: with
// room, the last element is copied one past the end, [position, end - 1) moves up one element (halfword pairs, from the
// back) and *position = *value (unaligned); full, a block of twice the size (one element at least; throw_length_error
// (0x08CA0C70) at the maximum) from gt_libc_malloc gets the halves around the new element (copy_halfword_pair_range), the old range is
// destroyed (func_08BBB6E8) and freed (gt_libc_free), and begin / end / capacity updated.
GT_FUNCTION(0x08BBBA44u, insert_halfword_pair, Void, (Game &game, Ptr<Object_08BBB6F8> vector, Ptr<Object_08BBB6E8> position, Ptr<Object_08BBBA44_2> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    Ptr<Object_08BBB6E8> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            const u32 high = u16_at(game, end - 4u + 2u);
            const u32 low = u16_at(game, end - 4u);
            end->pairs[0u].f2 = high;
            end->pairs[0u].f0 = low;
            end = vector->end;
        }
        vector->end = end + 4u;
        const u32 copy = u8_at(game, value) | u8_at(game, value + 1u) << 8 | u8_at(game, value + 2u) << 16 | u8_at(game, value + 3u) << 24;
        local_4 = copy;
        const s32 count = signed_of((end - 4u) - position) >> 2;
        u32 to = end - 4u;
        u32 from = end - 4u;
        for (s32 index = 0; index < count; ++index) {
            from -= 4u;
            const u32 low = Ptr<Object_08BBBA44_from>(from)->f0;
            const u32 high = Ptr<Object_08BBBA44_from>(from)->f2;
            Ptr<Object_08BBBA44_to>(to)->f0 = low;
            Ptr<Object_08BBBA44_to>(to)->f2 = high;
            if (index + 1 != count) to -= 4u;
        }
        for (u32 offset = 0u; offset < 4u; ++offset) put8(game, position + offset, copy >> (offset * 8u));
        return;
    }
    const u32 count = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (count == 0x3FFFFFFFu) throw_length_error(game, text_08CA0C70);
    u32 bytes;
    Ptr<Object_08BBB6E8> block = 0u;
    bool allocate = true;
    if (count == 0u) {
        bytes = 4u;
    } else if (count * 2u < count) {
        bytes = 0xFFFFFFFCu;
    } else {
        bytes = (count * 2u) << 2;
        if (count * 2u == 0u) allocate = false;
    }
    if (allocate) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08BBBA44_middle> middle = copy_halfword_pair_range(game, vector->begin, position, block);
    if (middle != 0u) {
        middle->f2 = value->f2;
        middle->f0 = value->f0;
    }
    const Ptr<Object_08BBB6E8> finish = copy_halfword_pair_range(game, position, vector->end, address_of(middle->pair_range));
    func_08BBB6E8(game, vector->begin, vector->end);
    if (vector->begin != 0u) gt_libc_free(game, vector->begin);
    vector->capacity = block + bytes;
    vector->end = finish;
    vector->begin = block;
}

// Class_08CC40C0_get_entry_record_2(self, index, out) -> fills out from the index-th 4-byte slot of self->+4 (a signed halfword id, a 15-bit
// signed value): e = get_element_3(self->+0x1C, id); out = {+0: the value, +2: 0, +4: e, +8: e + 0x20, +0xC: e + 0xB0
// when e->+0xE2 has bit 1, else 0}; the result is 1 unless e->+0xE2 has bit 4 and the slot's bit 0x8000 is clear.
GT_FUNCTION(0x08BBBBF0u, Class_08CC40C0_get_entry_record_2, Word, (Game &game, Ptr<Object_08BBB988> self, u32 index, Ptr<Object_08BBBBF0_2> out)) {
    const Ptr<Object_08BBB988_entry> slot = word(game, self + 4u) + (index << 2);
    GT_FRAME(0x10u);
    const Ptr<Object_08BBBBF0_entry> entry = get_element_3(game, pointer_cast<Object_08B03BB4>(self->f1C), static_cast<u32>(static_cast<s32>(static_cast<s16>(slot->index))));
    const u32 value = static_cast<u32>(static_cast<s32>(u32(slot->f2) << 17) >> 17);
    out->flagged_pointer = (entry->flags & 1u) != 0u ? entry + 0xB0u : 0u;
    out->f0 = value;
    out->f8 = entry + 0x20u;
    out->f2 = 0u;
    out->entry = entry;
    const bool flagged = (entry->flags & 4u) != 0u;
    return flagged && (slot->f2 & 0x8000u) == 0u ? 0u : 1u;
}

// 0x08BBBC8C: the 4-byte steps from a1 + 4 up to the end word at a0 + 4 (signed (end - (a1 + 4)) >> 2 of them) are copied as
// two halfwords each to a1 upward; the end word becomes end - 4. v0 is a1.
GT_FUNCTION(0x08BBBC8Cu, erase_element, Word, (Game &game, Ptr<Object_08BBBC8C> self, Ptr<Object_08BBB790> dest)) {
    u32 end = self->f4;
    const Ptr<Object_08BBBC8C_in> source = address_of(dest->f4);
    if (source != end) {
        const s32 steps = static_cast<s32>(end - source) >> 2;
        if (steps > 0) {
            u32 out = dest;
            Ptr<Object_08BBBC8C_in> in = source;
            for (s32 i = 0; i < steps; ++i) {
                put16(game, out, in->f0);
                put16(game, out + 2u, in->f2);
                out += 4u;
                ++in;
            }
            end = self->f4;
        }
    }
    self->f4 = end - 4u;
    return dest;
}

GT_FUNCTION(0x08BBBCE8u, func_08BBBCE8, Word, (Game &game, Ptr<Object_08BBB6C8> self)) {
    self->method_table = methods_08CC40F8;
    return methods_08CC40F8;
}

GT_FUNCTION(0x08BBBCF8u, func_08BBBCF8, Void, (Game &game, Ptr<Object_08BBB6C8> self)) {
    self->method_table = methods_08CC40F8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBBD08u, func_08BBBD08, Word, (Game &game, Ptr<Object_08BBB988> self)) {
    const Ptr<Object_08889D4C_1> inner = word(game, self + 0x4u);
    return static_cast<u32>(static_cast<s32>(self->first_list.f4 - inner) >> 2);
}

GT_FUNCTION(0x08BBBE24u, func_08BBBE24, Void, (Game &game, Ptr<Object_088FA314> self)) {
    self->method_table = methods_08CC2760;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBBE34u, func_08BBBE34, Word, (Game &game, Ptr<Object_088FA314> self)) {
    self->method_table = methods_08CC2760;
    return methods_08CC2760;
}

GT_FUNCTION(0x08BBBE44u, func_08BBBE44, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBBE54u, func_08BBBE54, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BBBE8Cu, func_08BBBE8C, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BBBE94u, compute_dot_product_2, Float, (Game &game, Ptr<Object_08BAE2B0> self, Ptr<Object_08BAE2B0> object)) {
    const float answer = object->x;
    float dot_sum = self->x;
    float y_product = self->y;
    const float object_y = object->y;
    dot_sum = hot::psp_mul(dot_sum, answer);
    const float object_z = object->z;
    y_product = hot::psp_mul(y_product, object_y);
    const float answer_2 = self->z;
    dot_sum = dot_sum + y_product;
    const float answer_3 = hot::psp_mul(answer_2, object_z);
    return dot_sum + answer_3;
}

GT_FUNCTION(0x08BBBEC4u, func_08BBBEC4, Float, (Game &game, Ptr<Object_08BAE2B0> self, Ptr<Object_08BAE2B0> object)) {
    return compute_dot_product_2(game, self, object);
}

// scale_vector(out, v, s): out = v x *s (three floats).
GT_FUNCTION(0x08BBBECCu, scale_vector, Void, (Game &game, Ptr<Vector3> out, Ptr<Vector3> v, Ptr<float> scale)) {
    const float s = *scale;
    float scaled_z = s;
    float x_component = hot::psp_mul(s, v->x);
    out->x = x_component;
    const float scaled_y = hot::psp_mul(s, v->y);
    out->y = scaled_y;
    x_component = v->z;
    scaled_z = hot::psp_mul(s, x_component);
    out->z = scaled_z;
}

// the product of `first` and `second`, component by component (four floats)
GT_FUNCTION(0x08BBBF50u, multiply_components, Void, (Game &game, u32 out, u32 first, u32 second)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        const float product = hot::psp_mul(float_at(game, first + offset), float_at(game, second + offset));
        put(game, out + offset, bits_of(product));
    }
}

GT_FUNCTION(0x08BBBF94u, func_08BBBF94, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    return methods_08CC3728;
}

GT_FUNCTION(0x08BBBFA4u, func_08BBBFA4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBBFB4u, func_08BBBFB4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3728;
    return methods_08CC3728;
}

GT_FUNCTION(0x08BBBFC4u, Class_08CC52E0_destroy, Word, (Game &game, Ptr<Object_08BBBFC4> self)) {
    self->method_table = methods_08CC52E0;
    return methods_08CC52E0;
}

GT_FUNCTION(0x08BBBFD4u, Class_08CC52E0_destroy_and_free, Void, (Game &game, Ptr<Object_08BBBFC4> self)) {
    self->method_table = methods_08CC52E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBBFE4u, Class_08CC5288_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5288;
    return methods_08CC5288;
}

GT_FUNCTION(0x08BBBFF4u, Class_08CC5288_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5288;
    operator_delete(game, self);
}

} // namespace gt::game
