// Functions that share the helpers of this file.
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Returns word(table+0x10) + index * word(table+0xC) + extra, or 0 when index is outside [0, word(table+8)).
u32 scaled_entry(Game &game, u32 table, u32 index, u32 extra) {
    const s32 signed_index = static_cast<s32>(index);
    if (signed_index < 0 || signed_index >= static_cast<s32>(word(game, table + 8u))) return 0u;
    return word(game, table + 0x10u) + index * word(game, table + 0xCu) + extra;
}

} // namespace

// Tails to 0x08957930(object, a1, f12 = self[0x34]) where object = self[0xC]; without one returns 0 in v0 and 0.0 in f0.
GT_FUNCTION(0x088A9060u, Class_08CC2CB8_get_car_control_value, Float, (Game &game, Ptr<Object_08899D84> self, u32 input)) {
    const Ptr<Car> object = self->car;
    if (object == 0u) return 0.0f;
    return get_control_value(game, object, input);
}

// reset_record_and_fields(this): clear_record_storage(this), +0x7C = -1, +0x84 = 0, bytes +0x80 = +0x81 = 0.
GT_FUNCTION(0x088D43E4u, reset_record_and_fields, Word, (Game &game, Ptr<Object_088D43A8> self)) {
    GT_FRAME(0x10u);
    clear_record_storage(game, self);
    self->session_id = 0xFFFFFFFFu;
    self->f84 = 0u;
    self->f80 = 0u;
    self->f81 = 0u;
    return 0xFFFFFFFFu;
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 4u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A104u, get_element_at_offset_four, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 4u);
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 8u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A3A4u, get_element_at_offset_eight, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 8u);
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 0x10u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A3DCu, get_element_at_offset_sixteen, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 0x10u);
}

// pack_color_scaled_alpha(color, f12 = alpha) -> the colour's four floats clamped to [0, 1], times 255, the fourth also times
// alpha, truncated and packed into bytes (vsat0, vscl, vmul, vf2iz 23, vi2uc).
GT_FUNCTION(0x08964254u, pack_color_scaled_alpha, Word, (Game &game, u32 color, float alpha)) {
    GT_FRAME(0x10u);
    put_float(game, frame.at(0u), alpha);
    vfpu::load_quad(game.rt, game.ctx, 0x00u, color);
    vfpu::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);
    vfpu::move_to(game.ctx, 0x437F0000u, 0x01u);
    vfpu::load_scalar(game.rt, game.ctx, 0x21u, frame.at(0u));
    vfpu::scale(game.ctx, 0x00u, 0x00u, 0x01u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x60u, 0x60u, 0x21u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x00u, 0x00u, 23u, 4u);
    vfpu::pack_ints(game.ctx, 0u, 0x00u, 0x00u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, frame.at(0u));
    return word(game, frame.at(0u));
}

// construct_layout_transform(this) -> func_08A17B28(this), after which the words at +0x4..+0x14 are cleared.
GT_FUNCTION(0x08A17C48u, construct_layout_transform, Void, (Game &game, Ptr<Object_08A17C10> self, u32 value)) {
    GT_FRAME(0x10u);
    func_08A17B28(game, pointer_cast<Object_08A17B28>(self), value);
    self->f14 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
}

// Allocates an 8-byte-aligned pair from the arena at self+0x24, advances the arena pointer, and calls 0x08B71EC8 with
// the pair's two words.
GT_FUNCTION(0x08A9E1B0u, Class_08CD48E0_forward_next_double_word, Word, (Game &game, Ptr<Object_08A9E0F4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A9E1B0_entry> entry = (self->cursor + 7u) & ~7u;
    self->cursor = address_of(entry->next_cursor);
    const u32 low = entry->low;
    const u32 high = entry->high;
    return call_address(game, 0x08B71EC8u, {low, high}).v0;
}

// nothing rows
GT_FUNCTION(0x08B34DB0u, func_08B34DB0, Void, (Game &game)) {
}

// Sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BD2ADCu, Class_08CC5408_destroy_and_delete, Void, (Game &game, Ptr<Object_08BBC024> object)) {
    object->method_table = methods_08CC4338;
    object->third_method_table = methods_08CC4320;
    object->second_method_table = methods_08CD7118;
    operator_delete(game, object);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BD2ACCu, Class_08CC5454_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC5408_destroy_and_delete(game, part - 0x8u);
}

GT_FUNCTION(0x08BD2AD4u, Class_08CC5438_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC5408_destroy_and_delete(game, part - 0x4u);
}

// Forwards to 0x08BBD0E4 with the eight argument registers a0-t3, after storing a2-t3 in the frame's outgoing slots (a2 is then 0).
GT_FUNCTION(0x08BD2B14u, forward_with_third_zeroed, Void, (Game &game, Ptr<Object_08B9BD70> first, u32 second, u32 third, u32 fourth, u32 fifth,
                                              u32 sixth, u32 seventh, u32 eighth)) {
    GT_SHARED_FRAME(0x30u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    local_18 = third;
    local_1C = fourth;
    local_20 = fifth;
    local_24 = sixth;
    local_28 = seventh;
    local_2C = eighth;
    wrap_static_object_record_handle(game, first, second, 0u, fourth, fifth, sixth, seventh, eighth);
}

// Sets the method tables of its bases.
GT_FUNCTION(0x08BD2B90u, Class_08CC5408_destroy, Word, (Game &game, Ptr<Object_08BBC024> object)) {
    object->method_table = methods_08CC4338;
    object->third_method_table = methods_08CC4320;
    object->second_method_table = methods_08CD7118;
    return methods_08CD7118;
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BD2B80u, Class_08CC5454_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC5408_destroy(game, part - 0x8u);
}

GT_FUNCTION(0x08BD2B88u, Class_08CC5438_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC5408_destroy(game, part - 0x4u);
}

} // namespace gt::game
