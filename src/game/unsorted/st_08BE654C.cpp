// Structured rewrites of functions from 08BE654C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies `count` (a1) records of 0x30 bytes from the source (a2) to the cursor (a0), one after the other; a null cursor skips its
// copy. Each copy takes every word and float of the source except the first word, which becomes the vtable 0x08CCDE00.
// Returns 0x08CD0000, or the source word at +4 once a copy was made.
GT_FUNCTION(0x08BE654Cu, construct_copies_n, Void, (Game &game, u32 record, u32 count, Ptr<Object_08BE654C_2> source)) {
    const u32 vtable = methods_08CCDE00;
    if (count == 0u) return;
    for (u32 index = 0u; index < count; ++index) {
        if (record != 0u) {
            const u32 field_04 = source->f4;
            const u32 field_08 = source->f8;
            const float field_0c = source->fC;
            const float field_10 = source->f10;
            const float field_14 = source->f14;
            const float field_18 = source->f18;
            const float field_1c = source->f1C;
            put(game, record + 4u, field_04);
            put(game, record + 8u, field_08);
            put_float(game, record + 0xCu, field_0c);
            put_float(game, record + 0x10u, field_10);
            put_float(game, record + 0x14u, field_14);
            put_float(game, record + 0x18u, field_18);
            put_float(game, record + 0x1Cu, field_1c);
            put(game, record, vtable);
            put_float(game, record + 0x20u, source->f20);
            put_float(game, record + 0x24u, source->f24);
            put_float(game, record + 0x28u, source->f28);
            put_float(game, record + 0x2Cu, source->f2C);
        }
        record += 0x30u;
    }
}

// Copies the 0x28-byte records from the source (a0) up to end (a1) onto the array at dest (a2). A copied record gets the tag
// 0x08CCE6E0 at +0, the words at +4 and +8 and the floats up to +0x24. dest advances even when it is null (the copy is then
// skipped). Returns the advanced dest.
GT_FUNCTION(0x08BE6B5Cu, func_08BE6B5C, Void, (Game &game, Ptr<Object_08BE6B5C> source, Ptr<Object_08BE5EA0_1> end, Ptr<Object_08BE6B5C_2> dest)) {
    const u32 vtable = methods_08CCE6E0;
    if (source != end) {
        do {
            if (dest != 0u) {
                const u32 field_04 = source->f4;
                const u32 field_08 = source->f8;
                const float field_0c = source->fC;
                const float field_10 = source->f10;
                const float field_14 = source->f14;
                const float field_18 = source->f18;
                const float field_1c = source->f1C;
                dest->f4 = field_04;
                dest->f8 = field_08;
                dest->fC = field_0c;
                dest->f10 = field_10;
                dest->f14 = field_14;
                dest->f18 = field_18;
                dest->f1C = field_1c;
                const float field_20 = source->f20;
                const float field_24 = source->f24;
                dest->f0 = vtable;
                dest->f20 = field_20;
                dest->f24 = field_24;
            }
            ++source;
            ++dest;
        } while (source != end);
    }
}

// Sets the vtable 0x08CCBA90 at self (a0) and destroys the members at self+0x3C and self+0x38. Then 0x08B856B0 reads the range at
// self+0x2C..+0x34 into a frame buffer, the storage from its begin (size: the range rounded down to words) goes to 0x08A5BC54
// when begin is not null, and 0x08974124(self) ends the function.
GT_FUNCTION(0x08BE75C4u, mScriptWatcher_destroy, Word, (Game &game, Ptr<mScriptWatcher> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mScriptWatcher;
    gt_core_holder_destroy(game, self + 0x3Cu);
    gt_core_holder_destroy(game, address_of(self->holder));
    const Ptr<Object_089E8408_current> range = address_of(self->watched_state);
    destroy_holder_range(game, range->f0[0u], range->f0[1u], frame.at(0u));
    const Ptr<Object_08BF0C9C_1> begin = range->f0[0u];
    if (begin != 0u) free_memory(game, begin);
    return func_08974124(game, pointer_cast<mWatcher>(self));
}

// Element `index` of the vector at self+0xA8 (64-byte records; begin word +0xA8, end word +0xAC). It runs 0x089D76A8 on a scratch
// object, stores the vtable 0x08CCFC90 in it and destroys the two halves at +0x20 and +0x30 with 0x089FA09C. The record is then
// inserted (0x08BE5CB8 below the count (end - begin) / 64, else 0x08BE8700), the halves are destroyed with 0x089F9B74 and
// 0x089D6684 destroys the scratch object; its result is returned.
GT_FUNCTION(0x08BE8A4Cu, mFaceColorInterpolator_resize_elements, Word, (Game &game, Ptr<mFaceColorInterpolator> self, u32 index)) {
    const Ptr<Object_08BE5A78> vector = address_of(self->records);
    const u32 vtable = methods_08CCFC90;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, temporary, 0u);
    Class_08CCF440_construct_2(game, pointer_cast<Object_089D76A8>(&temporary));
    temporary = vtable;
    construct_with_default_record_2(game, frame.at(0x20u));
    construct_with_default_record_2(game, frame.at(0x30u));
    const Ptr<Object_08C0CE08_2> begin = pointer_cast<Object_08C0CE08_2>(vector->begin);
    const Ptr<Object_089F7908> end = pointer_cast<Object_089F7908>(vector->end);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 6);
    if (index < count) {
        erase_64byte_record_range(game, vector, begin + index * 64u, pointer_cast<Object_08BE5CB8_2>(end));
    } else {
        insert_40byte_element_copies(game, vector, pointer_cast<Object_08BE7828>(end), index - count, pointer_cast<Object_08BE84CC_2>(&temporary));
    }
    temporary = vtable;
    destroy_range_and_free(game, frame.at(0x30u));
    destroy_range_and_free(game, frame.at(0x20u));
    return func_089D6684(game, &temporary);
}

// Pointer-to-member call on this (a0) with ref (a1) and a2. The object is *ref moved by this[0x18] >> 1; the function is this[0x14],
// or the vtable entry at that offset when bit 0 of this[0x18] is set. Its result, moved by this[0x28] >> 1, is the object of the
// second function, this[0x24] (or its vtable entry when bit 0 of this[0x28] is set), which runs on that object and a frame
// filled by 0x08BE9098 from a2. Returns the second function's v0.
GT_FUNCTION(0x08BEBECCu, Class_08CCDA98_set_bound_float_pair, Word, (Game &game, Ptr<Object_08BEBECC> self, Ptr<Object_08BEBECC_1> ref, Ptr<Object_08974C20_3> extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089761DC, local_0, 0u);
    const u32 flags = self->flags;
    const u32 object = ref->f0;
    const u32 field = self->f14;
    const Ptr<Object_08BEBECC_adjusted> adjusted = object + static_cast<u32>(signed_of(flags) >> 1);
    u32 function = field;
    if ((flags & 1u) != 0u) function = word(game, adjusted->method_table + field);
    const u32 result = call_pointer(game, function, {adjusted, object, field, flags}).v0;
    const u32 second_flags = self->second_flags;
    const Ptr<Object_08BEBECC_target> target = result + static_cast<u32>(signed_of(second_flags) >> 1);
    const u32 second_field = self->f24;
    u32 second = second_field;
    if ((second_flags & 1u) != 0u) second = word(game, target->f0 + second_field);
    read_float_pair(game, &local_0, extra);
    return call_address(game, second, {target, address_of(local_0)}).v0;
}

} // namespace gt::game
