// Structured rewrites of functions from 088987BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088987BC {

using namespace gt::game::structured;

} // namespace st_088987BC
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Sets the member at +0xB88 to value; when it differs and value is non-zero, rebuilds +0xB8C and +0xB90 with 0x08AF94CC.
GT_FUNCTION(0x08899AB0u, func_08899AB0, Void, (Game &game, Ptr<Object_088737EC> object, Ptr<Object_08899AB0_1> value)) {
    Frame frame(game, 0x10u);
    if (object->fB88 == value) return;
    if (value != 0u) {
        object->fB8C = func_08AF94CC(game, value, 0x08CA0880u);
        object->fB90 = func_08AF94CC(game, value, 0x08CA088Cu);
    }
    object->fB88 = value;
}

} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088987BC;

// Calls the member object at +0x40's virtual slot 0x28; returns 0 (leaving v0 as the null member) when there is none.
GT_FUNCTION(0x088987BCu, func_088987BC, Word, (Game &game, Ptr<Object_08865F04_2> a0)) {
    const Ptr<Object_088984E4> object = word(game, a0 + 0x40u);
    if (object == 0u) return object;
    const Ptr<Object_08898570_vtable> vtable = object->f0;
    const u32 method = vtable->f28;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Calls the member object at +0x40's virtual slot 0x2C; returns 0 (leaving v0 as the null member) when there is none.
GT_FUNCTION(0x088987E0u, func_088987E0, Word, (Game &game, Ptr<Object_08865F04_2> a0)) {
    const Ptr<Object_088984E4> object = word(game, a0 + 0x40u);
    if (object == 0u) return object;
    const Ptr<Object_08898570_vtable> vtable = object->f0;
    const u32 method = vtable->f2C;
    low_word_before(game, vtable);
    return call_address(game, method, {object}).v0;
}

// Constructor: base 0x088F946C, vtable 0x08CC20A8, two allocated members at +0x30 (0x10 bytes) and +0x38 (0x14 bytes); returns the second.
GT_FUNCTION(0x08898DB4u, func_08898DB4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    Frame frame(game, 0x10u);
    func_088F946C(game, pointer_cast<u32>(self));
    self->f0 = 0x08CC20A8u;
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    const Ptr<Object_08898FF8> first = static_cast<u32>(func_08B62344(game, 0x10u));
    first->f0 = 0x08CC2220u;
    first->fC = self;
    first->f4 = 0u;
    first->f8 = 0u;
    put(game, self + 0x30u, first);
    const Ptr<Object_088C4D5C> second = static_cast<u32>(func_08B62344(game, 0x14u));
    second->f0 = 0x08CC32D0u;
    second->f4 = 0x08CC3300u;
    second->f8 = 0x08CC3318u;
    second->fC = 0x08CC332Cu;
    second->f10 = 0u;
    put(game, self + 0x38u, second);
    return second;
}

// Constructor: base 0x088F8884, member at +0x20 built by 0x08897B8C, vtable 0x08CC2190, zero byte at +0x50; returns the vtable.
GT_FUNCTION(0x08898F30u, func_08898F30, Word, (Game &game, Ptr<Object_08898E64> self)) {
    Frame frame(game, 0x10u);
    func_088F8884(game, self);
    self->f0 = 0x08CC2020u;
    func_08897B8C(game, address_of(self->f20));
    self->f0 = 0x08CC2190u;
    self->f50 = 0u;
    return 0x08CC2190u;
}

// Updates the flag byte at +0xB09 (and +0xB08) from a scaled float comparison through the object at self->+0x20's holder;
// returns the byte at +0xB09, or 0.
GT_FUNCTION(0x0889A19Cu, func_0889A19C, Word, (Game &game, Ptr<Object_0889A19C> self, u32 a1, float scale)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    if (self->f8EC != 0u) {
        return 0u;
    }
    if (flag != 0u && self->fB08 != 0u) {
        return self->fB09;
    }
    const Ptr<Object_0889A19C_leading> leading = self->f20;
    const Ptr<Object_0889A19C_deep> holder = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->f8) : nullptr;
    const Ptr<Object_0889A19C_block> block = holder->f30;
    if (block == 0u) {
        return 0u;
    }
    const Ptr<Object_0889A19C_deep> node = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->f8) : nullptr;
    if (signed_of(node->f10) < 6) {
        return 0u;
    }
    const Ptr<Object_0889A19C_deep> deep = leading != 0u ? Ptr<Object_0889A19C_deep>(leading->f8) : nullptr;
    if (deep->f30 + 0xF0u == 0u) {
        return 0u;
    }
    const float first = func_08B54288(game, block + 4u);
    const float scaled = psp_mul(psp_mul(psp_mul(first, block->f0), float_at(game, 0x08CE2FE0u)), scale);
    const u32 result = scaled < 1.0f ? 1u : 0u;
    self->fB09 = result;
    if (flag != 0u) self->fB08 = 1u;
    return self->fB09;
}

} // namespace gt::game

