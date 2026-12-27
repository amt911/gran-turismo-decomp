// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A554BC {

using namespace gt::game::structured;

} // namespace st_08A554BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A554BC;

// With a2 == 2, takes the value at *a3 (holder) and the object *a3's +4 (pointer_slot), asks the object's virtual +0x5C to fill
// the frame, then passes the value, the frame and the object's +4 record to 0x08A565C0 and releases both; v0 = 2 otherwise.
GT_FUNCTION(0x08A57930u, adhoc_init_254118_setMember, Word, (Game &game, u32, u32 a1, u32 a2, Ptr<Object_08A57930_3> holder)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A57930_3> pointer_slot = holder;
    const u32 slot = frame.at(4u);
    const u32 scratch = frame.at(0u);
    if (a2 != 2u) return 2u;
    func_08A57854(game, slot, a1);
    const Ptr<Object_08A54104_1> value = word(game, slot);
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A57930_object> object = pointer_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A57930_table> table = object->f0;
    const u32 method = table->f5C;
    call_pointer(game, method, {scratch, object});
    func_08A565C0(game, value, scratch, pointer_slot + 4u);
    func_08A69D68(game, scratch);
    return gt_core_holder_destroy(game, slot);
}

// a0 = out, a1, a2 = mode, a3 = extra. Mode 0: takes a holder at frame+4, a result holder at frame+8 made from its object, stores
// it in out (unless out is frame+8) and releases both. Mode 1: takes a holder at frame, calls 0x08A56824(object, extra), releases it.
GT_FUNCTION(0x08A57D74u, func_08A57D74, Word, (Game &game, u32 out, u32 a1, u32 mode, u32 extra)) {
    Frame frame(game, 0x30u);
    if (mode == 0u) {
        const u32 first = frame.at(4u);
        const u32 second = frame.at(8u);
        func_08A57854(game, first, a1);
        const Ptr<Object_08A54104_1> object = word(game, first);
        if (object == 0u) gt_core_null_object_check(game);
        func_08A56884(game, second, object);
        const u32 made = word(game, second);
        if (out != second) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, second);
        return gt_core_holder_destroy(game, first);
    }
    if (mode != 1u) return 1u;
    func_08A57854(game, frame.at(0u), a1);
    const Ptr<Object_08A54104_1> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A56824(game, object, extra);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Allocates a 0x20-byte, 4-aligned block, builds it from a1 (0x08A58394) and registers it in a0 (0x08A76AB4) through a local holder.
GT_FUNCTION(0x08A584B8u, func_08A584B8, Word, (Game &game, Ptr<Object_08808608> self, u32 value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A54104_1> block = func_08A5BC20(game, 0x20u, 4u);
    func_08A58394(game, block, value);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// Copies the string object at self+0x14 (virtual +0x120) into the member holder self+0x18 and its data (destination from self+0x1C
// or the +0xC of self+0x18) into destination a1; returns destination + the size rounded up to 16.
GT_FUNCTION(0x08A58634u, func_08A58634, Word, (Game &game, Ptr<Object_08A58634> self, Ptr<u8> destination)) {
    Frame frame(game, 0x30u);
    const u32 member = self + 0x18u;
    const u32 text = frame.at(4u);
    u32 source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 length = call_virtual(game, source, 0x120u, {source}).v0;
    const Ptr<Object_08A56018> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A56018(game, block, 0u, length, 0u, 0u);
    put(game, frame.at(0u), block);
    gt_core_holder_copy_2(game, text, frame.at(0u));
    const u32 made = word(game, frame.at(4u));
    if (member != text) gt_core_holder_reset(game, member, made);
    gt_core_holder_destroy(game, text);
    Ptr<Object_0880D054_2> target = self->f1C;
    if (target == 0u) {
        const Ptr<Object_08A58634_node> node = self->f18;
        if (node == 0u) gt_core_null_object_check(game);
        target = node->fC;
    }
    source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 size = call_virtual(game, source, 0x120u, {source}).v0;
    gt_libc_memcpy(game, target, destination, size);
    source = self->f14;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 copied = call_virtual(game, source, 0x120u, {source}).v0;
    return destination + ((copied + 0xFu) & ~0xFu);
}

// a0 = self, a1 = record. For each of the count (self+0x3C) entries of self+0x38, multiplies the index by its virtual +0x120,
// adds the record's +0x1C (or the +0xC of its +0x18), resolves the result with 0x08A57B54(list, stamp, offset) into a frame
// holder, hands it to 0x08A56974 and releases it; returns 0 (also at once when the count is 0).
GT_FUNCTION(0x08A5B2D0u, func_08A5B2D0, Word, (Game &game, Ptr<Object_08A56884> self, Ptr<Object_08A5B2D0_1> record)) {
    Frame frame(game, 0x40u);
    if (self->f38.f0[1u] == 0u) {
        return 0u;
    }
    const Ptr<Object_08808608> list = address_of(self->f38);
    const Ptr<Object_08808608> stamp = address_of(record->f18);
    u32 index = 0u;
    do {
        const Ptr<Object_08A56884> entry = self->f38.f0[0u];
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 size = call_virtual(game, entry, 0x120u, {entry}).v0;
        const u32 scaled = static_cast<u32>(static_cast<s32>(index) * static_cast<s32>(size));
        ++index;
        const u32 key = record->f18.f0[1u];
        Ptr<u8> offset = key + scaled;
        if (key == 0u) {
            const Ptr<Object_08A5B2D0_owner> owner = record->f18.f0[0u];
            if (owner == 0u) gt_core_null_object_check(game);
            offset = owner->fC + scaled;
        }
        func_08A57B54(game, frame.at(0u), list, stamp, offset);
        const Ptr<Object_08A56974> result = word(game, frame.at(0u));
        if (result == 0u) gt_core_null_object_check(game);
        func_08A56974(game, result);
        gt_core_holder_destroy(game, frame.at(0u));
    } while (index < self->f38.f0[1u]);
    return 0u;
}

// a0 = owner, a1 = record, a2 = count, a3 = output. Scales the virtual +0x120 size of owner+0x38 by the count, adds the record's
// +0x1C (or the +0xC of its +0x18), resolves that extent with 0x08A57B54(owner+0x38, record+0x18, extent) into a frame holder,
// gives it to output through 0x08A56824 and releases it.
GT_FUNCTION(0x08A5B4D8u, func_08A5B4D8, Word, (Game &game, Ptr<Object_08A56884> owner, Ptr<Object_08A5B4D8_1> record, u32 count, u32 output)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08808608> list = address_of(owner->f38);
    const Ptr<Object_08A56884> entry = owner->f38.f0[0u];
    if (entry == 0u) gt_core_null_object_check(game);
    const u32 size = call_virtual(game, entry, 0x120u, {entry}).v0;
    const u32 scaled = static_cast<u32>(static_cast<s32>(size) * static_cast<s32>(count));
    const u32 key = record->f18.f0[1u];
    Ptr<u8> extent = key + scaled;
    if (key == 0u) {
        const Ptr<Object_08A5B4D8_node> node = record->f18.f0[0u];
        if (node == 0u) gt_core_null_object_check(game);
        extent = node->fC + scaled;
    }
    func_08A57B54(game, frame.at(0u), list, address_of(record->f18), extent);
    const Ptr<Object_08A54104_1> result = word(game, frame.at(0u));
    if (result == 0u) gt_core_null_object_check(game);
    func_08A56824(game, result, output);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Takes the 64-bit value at a0+0x18 (low) / +0x1C (high) through 0x08B6EE4C; when its answer is <= 0 it calls 0x08B6EE80 on the
// value halved logically (plus the low bit) and 0x08B71328 on that result twice, else only 0x08B6EE80 on the value.
GT_FUNCTION(0x08A5D9D4u, func_08A5D9D4, DoubleWord, (Game &game, Ptr<Object_08A5D750> record)) {
    Frame frame(game, 0x10u);
    const u32 value_hi = record->f1C;
    const Ptr<Object_08808608> value_lo = record->f18;
    const u32 answer = func_08B6EE4C(game, value_lo, value_hi, 0u, 0u);
    const u32 carry = value_hi << 31;
    if (signed_of(answer) > 0) {
        return func_08B6EE80(game, value_lo, value_hi);
    }
    const u32 half_lo = (value_lo >> 1) | carry;
    const u32 half_hi = value_hi >> 1;
    const u32 low = (value_lo & 1u) | half_lo;
    const u64 both = func_08B6EE80(game, low, half_hi);
    const u32 result_lo = static_cast<u32>(both);
    const u32 result_hi = static_cast<u32>(both >> 32);
    return func_08B71328(game, result_lo, result_hi, result_lo, result_hi);
}

// a0 = self, a2 = holder of an object whose virtual +0x4C value is wrapped by 0x08A5FA8C into a frame temporary, handed to self
// through 0x08A76ABC and released; returns self.
GT_FUNCTION(0x08A5FAECu, func_08A5FAEC, Word, (Game &game, Ptr<Object_08A5F3B8> self, u32, Ptr<Object_08A5FAEC_2> holder)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A5FAEC_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5FAEC_table> table = object->f0;
    const u32 method = table->f4C;
    const u32 value = call_pointer(game, method, {object}).v0;
    func_08A5FA8C(game, frame.at(0u), value);
    func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return self;
}

} // namespace gt::game

