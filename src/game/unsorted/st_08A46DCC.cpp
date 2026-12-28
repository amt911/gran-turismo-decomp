// Structured rewrites of functions from 08A46DCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the object's +0x34 to the pending float at +0x30 (when it is above zero: +0x30 is cleared, else +0x28 is cleared
// and 0x08A4CFCC is called with a flag 1 and the float is re-read), computes +0x28 from the kind in +0x58 & 3; when t0's
// low byte is clear calls 0x08A4CFCC again with flag 0, then tail-calls 0x08A4CF24(object) with f12 = the incoming float.
GT_FUNCTION(0x08A4CFECu, func_08A4CFEC, Void, (Game &game, Ptr<Object_08A4CDD8> self, Ptr<u8> first, u32 second, u32 third, u32 choose, float advance)) {
    Frame frame(game, 0x30u);
    float held = self->f30;
    self->f28 = 0.0f;
    if (held <= 0.0f) {
        func_08A4CFCC(game, self, first, second, third & 0xFFu, 1u);
        held = self->f28;
    } else {
        self->f30 = 0.0f;
    }
    const u32 kind = u8_at(game, self + 0x58u) & 3u;
    const float span = self->f50 - self->f48;
    self->f34 = held;
    if (kind == 1u) self->f28 = (span - held) * 0.5f;
    else if (kind == 2u) self->f28 = span - held;
    if ((choose & 0xFFu) == 0u) func_08A4CFCC(game, self, first, second, third & 0xFFu, 0u);
    frame.close();
    func_08A4CF24(game, self, advance);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Registers five script callbacks on the holder stored in *this: builds a 0x38-byte object, a holder at frame+8 and
// adds (name, callback) entries through 0x08B86FB0; finally calls 0x08A7CE50(this->object, holder) and destroys the holder.
GT_FUNCTION(0x08A46DCCu, func_08A46DCC, Void, (Game &game, Ptr<Object_08858E20> self)) {
    Frame frame(game, 0x30u);
    func_08A69B3C(game, frame.at(0u), 0x08CAEAA4u);
    const Ptr<Object_08A7D4E4> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, object, frame.at(0u));
    put(game, frame.at(4u), object);
    func_08A76AB4(game, frame.at(8u), frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    struct Binding {
        u32 name;
        u32 callback;
    };
    static constexpr Binding bindings[] = {
        {0x08CAEABCu, 0x08A47294u}, {0x08CAEAC4u, 0x08A471A0u}, {0x08CAEAD0u, 0x08A470A8u},
        {0x08CAEADCu, 0x08A46F64u}, {0x08CAEAECu, 0x08A46F64u},
    };
    for (const Binding &binding : bindings) {
        const Ptr<Object_08808D54> holder = word(game, frame.at(8u));
        if (holder == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, holder, binding.name, binding.callback);
    }
    const Ptr<Object_08808D54> target = self->f0;
    if (target == 0u) gt_core_null_object_check(game);
    func_08A7CE50(game, target, frame.at(8u));
    gt_core_holder_destroy(game, frame.at(8u));
}

// Callback (list, count, holder pointer): for a positive count it fills a temporary through the holder's virtual +0xC,
// converts the record 0x08B1E528 returns via 0x08B7DF7C (or makes an empty entry 0x08A76AA0), puts it into the list
// with 0x08A5BAD8 when it is not the temporary, destroys the temporary and handles the list node through 0x08B60804/0x08B8542C.
GT_FUNCTION(0x08A470A8u, adhoc_init_242DCC_GetInteger, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A470A8_2> a2)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 holder = a2->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<s8> record = func_08B1E528(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const u32 value = func_08B7DF7C(game, record, 0u, 0xAu);
        slot = frame.at(8u);
        adhoc_new_integer_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        func_08A76AA0(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, Ptr<Object_08808608>(slot)->f0[0u]);
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        return;
    }
    if (signed_of(func_08B60804(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, head);
}

// Same callback as 0x08A470A8 but for floats: the record goes through 0x08B7DC58 (giving f0) and 0x08A87EEC creates the
// float object in the holder; otherwise 0x08A76AA0 makes an empty one.
GT_FUNCTION(0x08A471A0u, adhoc_init_242DCC_GetFloat, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A471A0_2> a2)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 holder = a2->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<u8> record = func_08B1E528(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const float value = func_08B7DC58(game, record, 0u);
        slot = frame.at(8u);
        adhoc_new_float_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        func_08A76AA0(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, Ptr<Object_08808608>(slot)->f0[0u]);
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        return;
    }
    if (signed_of(func_08B60804(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, head);
}

// Same callback as 0x08A470A8 but for booleans: the record goes through 0x08B1E390 and 0x08A97A6C creates the boolean
// object in the holder; otherwise 0x08A76AA0 makes an empty one.
GT_FUNCTION(0x08A47294u, adhoc_init_242DCC_GetBool, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A47294_2> a2)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const u32 holder = a2->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<u8> record = func_08B1E528(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const u32 value = func_08B1E390(game, record, 0u);
        slot = frame.at(8u);
        adhoc_new_bool_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        func_08A76AA0(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, Ptr<Object_08808608>(slot)->f0[0u]);
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == 0x08D74FD0u) {
        return;
    }
    if (signed_of(func_08B60804(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, head);
}

// Stores the opposite of the top bit of 0x08B3412C() into the boolean holder at frame+0, hands the value to the list
// (a0) when the holder is not the list itself and destroys the holder.
GT_FUNCTION(0x08A4C88Cu, pdistd_IsMemoryStickInserted, Word, (Game &game, u32 list)) {
    Frame frame(game, 0x20u);
    const u32 value = func_08B3412C(game);
    adhoc_new_integer_object(game, frame.at(0u), (~value) >> 31);
    if (list != frame.at(0u)) gt_core_holder_reset(game, list, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Variadic wrapper: spills a2..t3 to the stack argument block and calls 0x08A4D79C(a0, a1, block, 1, 0, t1, t2, t3).
GT_FUNCTION(0x08A4DB60u, func_08A4DB60, Void, (Game &game, Ptr<Object_08A4CDD8> a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x40u);
    const u32 block = frame.at(0x28u);
    put(game, block, a2);
    put(game, block + 4u, a3);
    put(game, block + 8u, a4);
    put(game, block + 12u, a5);
    put(game, block + 16u, a6);
    put(game, block + 20u, a7);
    put(game, frame.at(0u), block);
    func_08A4D79C(game, a0, a1, block, 1u, 0u);
}

// Calls 0x08A4F6EC(self), then the node is *(self) - 0xC: the sentinel 0x08D75298 ends with v0 = sentinel; else
// 0x08B60804(head - 4, -1) and when its answer is not positive 0x08B93554(node, sp).
GT_FUNCTION(0x08A4FD54u, func_08A4FD54, Void, (Game &game, Ptr<Object_08A4FD54> self)) {
    Frame frame(game, 0x20u);
    func_08A4F6EC(game, pointer_cast<Object_08A4F6EC>(self));
    const u32 head = self->f0;
    const u32 node = head - 0xCu;
    if (node == 0x08D75298u) {
        return;
    }
    if (signed_of(func_08B60804(game, head - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B93554(game, node);
}

// Allocates a 0x118-byte object with 0x08B62344, initialises it with 0x08B0CC04 and 0x08B0C99C(object, owner, 0, 0). On a
// non-negative result stores 0 to *out and returns the object; otherwise *out = 0x80460005, calls the object's virtual
// +4 if non-null and returns 0.
GT_FUNCTION(0x08A50104u, func_08A50104, Word, (Game &game, u32, u32 owner, Ptr<u32> out)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08AC0290_1> object = static_cast<u32>(func_08B62344(game, 0x118u));
    func_08B0CC04(game, object);
    if (signed_of(func_08B0C99C(game, object, owner, 0u, 0u)) >= 0) {
        *out = 0u;
        return object;
    }
    *out = 0x80460005u;
    if (object != 0u) call_virtual(game, object, 4u, {object});
    return 0u;
}

} // namespace gt::game
