// Functions that share the helpers of this file.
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

u32 call_with_v0(Game &game, u32 target, u32 v0, std::initializer_list<u32> arguments) {
    low_word_before(game, v0); return call_address(game, target, arguments).v0;
}

} // namespace

// 0x088A48C8 (self = a0): the destructor that follows func_088A3750. The vtable words go 0x08CC29A8 at self, 0x08CC2C30 at
// self + 0x318 and 0x08CC2C4C at self + 0x31C (func_08A8420), then func_08BAE078 over the pair at self + 0x338 / +0x33C, the
// object at self + 0x338 freed (func_08B35254) and func_08BAC238 over self + 0x32C / +0x330, that object freed too. The
// words become 0x08CC2A98 / 0x08CC2AB0, the owned object at self + 0x274 goes through its virtual slot 0 (with self + 0x270
// as the argument) and both words are cleared. Then the vtable words 0x08CC2CB8 / 0x08CC2DDC at self + 0x20/+0x24 and two
// runs of four virtual slots 0 (at self + 0x158 downwards by 0x10 and at self + 0x118 downwards by 0x1C), the words
// 0x08CBF428 / 0x08CC16A0 / 0x08CC2AD8 and func_088A7548(self + 8); finally 0x08CC2AE8 at self and func_08B64654(self).
// v0 is that last call's.
GT_FUNCTION(0x088A48C8u, func_088A48C8, Void, (Game &game, Ptr<Object_088A3654> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_088A7C14> field = self + 0x318u;
    self->f0[0u].f0 = 0x08CC29A8u;
    func_088A3750(game, self);
    field->f0 = 0x08CC2C30u;
    field->f4[0u].f0 = 0x08CC2C4Cu;
    func_088A8420(game, pointer_cast<Object_088A8420>(field));
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    const u32 first = word(game, self + 0x338u);
    if (first != 0u) gt_libc_free(game, first);
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    const u32 second = word(game, self + 0x32Cu);
    if (second != 0u) gt_libc_free(game, second);
    field->f4[0u].f0 = 0x08CC2A98u;
    field->f0 = 0x08CC2AB0u;
    const Ptr<Object_088A48C8_owned> owned = bits(self->f20.f190.f0.fB8[3u]);
    if (owned != 0u) {
        const u32 target = owned->f0->f0;
        call_pointer(game, target, {owned, bits(self->f20.f190.f0.fB8[2u])});
        self->f20.f190.f0.fB8[3u] = 0.0f;
        self->f20.f190.f0.fB8[2u] = 0.0f;
    }
    self->f20.f0 = 0x08CC2CB8u;
    self->f20.f4 = 0x08CC2DDCu;
    for (u32 index = 0u; index != 4u; index += 1u) {
        const Ptr<Object_088A48C8_object> object = self + 0x158u - index * 0xCu;
        call_with_v0(game, word(game, object->f0[0u]), object, {object});
    }
    for (u32 index = 0u; index != 4u; index += 1u) {
        const Ptr<Object_088A48C8_object_v2> object = address_of(self->f0[0x118u - index]);
        call_with_v0(game, object->f0->f0, object, {object});
    }
    self->f20.f0 = 0x08CBF428u;
    self->f20.f4 = 0x08CC16A0u;
    self->f0[0u].f10 = 0x08CC2AD8u;  // the delay slot of the next call
    func_088A7548(game, self + 8u);
    self->f0[0u].f0 = 0x08CC2AE8u;
    func_08B64654(game, self);
}

} // namespace gt::game
