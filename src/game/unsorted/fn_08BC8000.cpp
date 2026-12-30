// Functions from 08BC8000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BC9ED8u, func_08BC9ED8, Word, (Game &game, Ptr<Object_08BBD564> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BC9EE8u, func_08BC9EE8, Void, (Game &game, Ptr<Object_08BBD564> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BC9EF8u, func_08BC9EF8, Word, (Game &game, Ptr<Object_08BBD51C> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BC9F08u, func_08BC9F08, Void, (Game &game, Ptr<Object_08BBD51C> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCA018u, Class_08CC5160_make_handle_from_holder, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BC9F18(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC4094(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA178u, Class_08CC5118_make_handle_from_holder, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA078(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC420C(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA2D8u, Class_08CC50D0_make_handle_from_holder, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA1D8(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_signed_int_type(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA438u, Class_08CC5088_make_handle_from_holder, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA338(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_unsigned_short_type(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA598u, Class_08CC5040_make_handle_from_holder, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA498(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_signed_short_type(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA6F8u, Class_08CC4FF8_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA5F8(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_signed_char_type(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA858u, Class_08CC4FB0_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA758(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_unsigned_char_type(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCA9B8u, Class_08CC4F68_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCA8B8(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC4ADC(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCAB18u, Class_08CC4F20_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCAA18(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC4C54(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCAC78u, Class_08CC4ED8_construct_from_handle, Word, (Game &game, Ptr<Object_08BC4DDC> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCAB78(game, handle);
    out->answer = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_with_static_record(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCADD8u, Class_08CC4EA8_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCACD8(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC4F64(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCAF38u, Class_08CC4CD0_construct_from_handle, Word, (Game &game, Ptr<Object_08BCAF38> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCAE38(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) init_block_with_static_pair(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCB098u, Class_08CC4940_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = func_08BCAF98(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) wrap_handle_with_static_pair(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCB1F8u, Class_08CC4560_make_handle_from_handle, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = cast_handle_to_class_08cc4560(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) func_08BC5E74(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCB358u, Class_08CC4428_construct_from_handle, Word, (Game &game, Ptr<Object_08BCB358> out, u32, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 found = cast_handle_to_class_08cc4428(game, handle);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) init_block_with_static_pair_2(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08BCB3B8u, func_08BCB3B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB3C8u, func_08BCB3C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB3D8u, func_08BCB3D8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB3E8u, func_08BCB3E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB3F8u, func_08BCB3F8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB408u, func_08BCB408, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB418u, func_08BCB418, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB428u, func_08BCB428, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB438u, func_08BCB438, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB448u, func_08BCB448, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB458u, func_08BCB458, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB468u, func_08BCB468, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB478u, func_08BCB478, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB488u, func_08BCB488, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB498u, func_08BCB498, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB4A8u, func_08BCB4A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB4B8u, func_08BCB4B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB4C8u, func_08BCB4C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB4D8u, func_08BCB4D8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB4E8u, func_08BCB4E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB4F8u, func_08BCB4F8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB508u, func_08BCB508, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB5E8u, func_08BCB5E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB5F8u, func_08BCB5F8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB6D8u, func_08BCB6D8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB6E8u, func_08BCB6E8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB7C8u, func_08BCB7C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB7D8u, func_08BCB7D8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB8B8u, func_08BCB8B8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB8C8u, func_08BCB8C8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCB9A8u, func_08BCB9A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCB9B8u, func_08BCB9B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBA98u, func_08BCBA98, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBAA8u, func_08BCBAA8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBB88u, func_08BCBB88, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBB98u, func_08BCBB98, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBC78u, func_08BCBC78, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBC88u, func_08BCBC88, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBEE8u, func_08BCBEE8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBEF8u, func_08BCBEF8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF08u, func_08BCBF08, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF18u, func_08BCBF18, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBF28u, func_08BCBF28, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF38u, func_08BCBF38, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBF48u, func_08BCBF48, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF58u, func_08BCBF58, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBF68u, func_08BCBF68, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF78u, func_08BCBF78, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBF88u, func_08BCBF88, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBF98u, func_08BCBF98, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBFA8u, func_08BCBFA8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBFB8u, func_08BCBFB8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBFC8u, func_08BCBFC8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBFD8u, func_08BCBFD8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08BCBFE8u, func_08BCBFE8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BCBFF8u, func_08BCBFF8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

} // namespace gt::game
