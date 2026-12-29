// Structured rewrites of functions from 08BA5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reinitialises the object at a0: installs the 0x08CC1488 vtable, rebuilds the part at +0x50 through 08B9A574 (a2 = a stack
// slot), frees a non-null +0x50 with guest::free, then sets the 0x08CC1238 vtable and finishes with 08B64654.
GT_FUNCTION(0x08BA5748u, func_08BA5748, Void, (Game &game, Ptr<Object_08BA5388> object)) {
    GT_FRAME(0x20u);
    object->f0 = pointer_cast<Object_08BA53E8_table>(methods_08CC1488);
    func_08B9A574(game, object->f50.f0, object->f50.f4);
    const Ptr<u8> inner = pointer_cast<u8>(object->f50.f0);
    if (inner != 0u) gt_libc_free(game, inner);
    object->f0 = pointer_cast<Object_08BA53E8_table>(methods_08CC1238);
    func_08B64654(game, object);
}

// When bit 0 of the halfword at object+0xE is clear, calls 0x08AF802C(object) and tail-calls a2(first, result); otherwise returns.
GT_FUNCTION(0x08BA5FA0u, func_08BA5FA0, Void, (Game &game, Ptr<Object_088853F0_1> object, Ptr<Object_08AF7FF8_1> first, u32 target)) {
    const u32 flag = object->fE & 1u;
    if (flag != 0u) {
        return;
    }
    u32 result;
    {
        GT_FRAME(0x10u);
        result = func_08AF802C(game, object);
    }
    call_address(game, target, {first, result});
}

// When bit 0 of the halfword at object+0xE is set, returns the word at object+0x68; otherwise calls 0x08AF802C(object), then
// callback(result), and tail-calls 0x08AF7FF8(object, callback result).
GT_FUNCTION(0x08BA6000u, func_08BA6000, Word, (Game &game, Ptr<Object_088853F0_1> object, u32 callback)) {
    if ((object->fE & 1u) != 0u) {
        return object->f68;
    }
    u32 result;
    {
        GT_FRAME(0x10u);
        const u32 inner = func_08AF802C(game, object);
        result = call_address(game, callback, {inner}).v0;
    }
    return func_08AF7FF8(game, object, result);
}

// Destroys the object at a0: 0x08CC18E0 vtable, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8 if set,
// sets the 0x08CBF518 vtable and calls 08B64654(object).
GT_FUNCTION(0x08BA8B74u, func_08BA8B74, Void, (Game &game, Ptr<Object_088870B8> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088877DC_block> child = self->f1C.f0;
    self->f0 = methods_08CC18E0;
    if (child != 0u) release_block(game, child);
    func_08B8E5D8(game, pointer_cast<Object_088875CC>(self->f8.f0), self->f8.f4, frame.at(0u));
    const Ptr<Object_08BA7AC8> owned = pointer_cast<Object_08BA7AC8>(self->f8.f0);
    if (owned != 0u) gt_libc_free(game, owned);
    self->f0 = methods_08CBF518;
    func_08B64654(game, self);
}

// Stores a, b, c and the two words pointed to by t0 into self[0..4]; returns self.
GT_FUNCTION(0x08BAA464u, func_08BAA464, Void, (Game &game, Ptr<Object_08BAA464> self, u32 a1, Ptr<Object_08867D0C_1> a2, u32 a3, Ptr<Object_08BAA464_4> pair)) {
    const u32 low = pair->f0;
    const u32 high = pair->f4;
    self->f0 = a1;
    self->f4 = a2;
    self->f8 = a3;
    self->f10 = high;
    self->fC = low;
}

// Stores a, b, c and the two words pointed to by t0 into self[0..4]; returns self.
GT_FUNCTION(0x08BAA488u, func_08BAA488, Void, (Game &game, Ptr<Object_08BAA488> self, u32 a1, u32 a2, u32 a3, Ptr<Object_08BAA488_4> pair)) {
    const u32 low = pair->f0;
    const u32 high = pair->f4;
    self->f0 = a1;
    self->f4 = a2;
    self->f8 = a3;
    self->f10 = high;
    self->fC = low;
}

// Copies four floats through the pointers a1..t0 into destination[0..3]; v0 is left as the last loaded float (f0 bit 0x8).
GT_FUNCTION(0x08BAC0D0u, func_08BAC0D0, Void, (Game &game, Ptr<Object_08BAC0D0> destination, Ptr<Object_08BAC0D0_1> a1, Ptr<Object_08BAC0D0_2> a2, Ptr<Object_08BAC0D0_3> a3, Ptr<Object_08BAC0D0_4> a4)) {
    destination->f0 = a1->f0;
    destination->f4 = a2->f0;
    destination->f8 = a3->f0;
    destination->fC = a4->f0;
}

} // namespace gt::game
