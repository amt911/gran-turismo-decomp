// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 call_with_v0(Game &game, u32 target, u32 value, std::initializer_list<u32> arguments) {
    low_word_before(game, value); return call_address(game, target, arguments).v0;
}

} // namespace

// 0x088A48C8 (self = a0): the destructor that follows Class_08CC29A8_reset_and_detach_car. The vtable words go 0x08CC29A8 at self, 0x08CC2C30 at
// self + 0x318 and 0x08CC2C4C at self + 0x31C (func_08A8420), then func_08BAE078 over the pair at self + 0x338 / +0x33C, the
// object at self + 0x338 freed (gt_libc_free) and func_08BAC238 over self + 0x32C / +0x330, that object freed too. The
// words become 0x08CC2A98 / 0x08CC2AB0, the owned object at self + 0x274 goes through its virtual slot 0 (with self + 0x270
// as the argument) and both words are cleared. Then the vtable words 0x08CC2CB8 / 0x08CC2DDC at self + 0x20/+0x24 and two
// runs of four virtual slots 0 (at self + 0x158 downwards by 0x10 and at self + 0x118 downwards by 0x1C), the words
// 0x08CBF428 / 0x08CC16A0 / 0x08CC2AD8 and release_info_and_object(self + 8); finally 0x08CC2AE8 at self and operator_delete(self).
// v0 is that last call's.
GT_FUNCTION(0x088A48C8u, Class_08CC29A8_destroy_and_free, Void, (Game &game, Ptr<Object_088A3654> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088A7C14> field = self + 0x318u;
    self->method_table[0u] = methods_08CC29A8;
    Class_08CC29A8_reset_and_detach_car(game, self);
    field->method_table = methods_08CC2C30;
    field->bodies[0u].f0 = methods_08CC2C4C;
    release_loaded_model(game, pointer_cast<Object_088A8420>(field));
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    const u32 first = word(game, self + 0x338u);
    if (first != 0u) gt_libc_free(game, first);
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    const u32 second = word(game, self + 0x32Cu);
    if (second != 0u) gt_libc_free(game, second);
    field->bodies[0u].f0 = methods_08CC2A98;
    field->method_table = methods_08CC2AB0;
    const Ptr<Object_088A48C8_owned> owned = bits(self->sub_object.f190.matrix.fB8[3u]);
    if (owned != 0u) {
        const u32 target = owned->f0->f0;
        call_pointer(game, target, {owned, bits(self->sub_object.f190.matrix.fB8[2u])});
        self->sub_object.f190.matrix.fB8[3u] = 0.0f;
        self->sub_object.f190.matrix.fB8[2u] = 0.0f;
    }
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CC2CB8);
    self->sub_object.secondary_method_table = methods_08CC2DDC;
    for (u32 index = 0u; index != 4u; index += 1u) {
        const Ptr<Object_088A48C8_object> object = self + 0x158u - index * 0xCu;
        call_with_v0(game, object->f0->f0, object, {object});
    }
    for (u32 index = 0u; index != 4u; index += 1u) {
        const Ptr<Object_088A48C8_object_v2> object = self + 0x118u - index * 0x1Cu;
        call_with_v0(game, object->f0->f0, object, {object});
    }
    self->sub_object.method_table = pointer_cast<Object_08899D84_0>(methods_08CBF428);
    self->sub_object.secondary_method_table = methods_08CC16A0;
    self->secondary_method_table = methods_08CC2AD8;  // the delay slot of the next call
    release_info_and_object(game, address_of(self->car_parameter));
    self->method_table[0u] = methods_08CC2AE8;
    operator_delete(game, self);
}

} // namespace gt::game
