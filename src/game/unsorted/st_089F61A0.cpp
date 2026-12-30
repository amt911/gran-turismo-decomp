// Structured rewrites of functions from 089F61A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of the object in a0: the base constructor 0x08A0FDD8, the two vtables, 1.0 at +0x80, 2.0 at +0x88 and the
// other fields from +0x78 to +0x99 cleared.
GT_FUNCTION(0x089F61A0u, mFadeActor_construct, Void, (Game &game, Ptr<mFadeActor> object)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(object));
    object->method_table = pointer_cast<Object_089F6270_table>(methods_of_mFadeActor);
    object->secondary_method_table = methods_08CC800C;
    object->start = 1.0f;
    object->scale = 2.0f;
    object->stored_item = 0u;
    object->widget = 0u;
    object->opacity = 0.0f;
    object->end = 0.0f;
    object->slope = 0.0f;
    object->src_over = 0.0f;
    object->dest_over = 0.0f;
    object->reversing = 0u;
    object->repeat = 0u;
}

// Sets up the vector in a0 with a 0x20-byte block: 0x08BE6028 fills one element from four 1.0 floats and the word -1.
// Then the end is one element past the start and +0xC is -1. Returns the new end.
GT_FUNCTION(0x089FA008u, construct_with_default_record, Word, (Game &game, Ptr<Object_089FA008> object)) {
    GT_FRAME(0x40u);
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    const Ptr<Object_08BE6028> block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0x20u));
    object->f0 = block;
    object->f4 = block;
    object->f8 = block + 0x20u;
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x10u), 1.0f);
    put_float(game, frame.at(0x1Cu), 1.0f);
    put_float(game, frame.at(0x18u), 1.0f);
    put_float(game, frame.at(0x14u), 1.0f);
    fill_32byte_vec4_records(game, block, 1u, frame.at(0x10u));
    const Ptr<Object_08BE6028> begin = object->f0;
    object->fC = 0xFFFFFFFFu;
    const Ptr<Object_08BE6028> end = begin + 0x20u;
    object->f4 = end;
    return end;
}

// Builds something from a1 with 0x089FAEC0 and hands it to 0x089F9ED4 together with the object in a0. Returns the object.
GT_FUNCTION(0x089FAF9Cu, get_value_name_2, Word, (Game &game, u32 object, Ptr<Object_089F9B24> source)) {
    GT_FRAME(0x10u);
    const u32 built = get_single_or_cached_value(game, source);
    construct_name_from_key(game, object, built);
    return object;
}

// Resizes the vector of 0x20-byte elements in a0 to a1 elements (the default element is four 1.0 floats and -1). When it
// had one element, the new ones are copies of it. Returns 1 if a1 >= 2 and nothing was copied, else 0.
GT_FUNCTION(0x089FB168u, resize_entries, Word, (Game &game, Ptr<Object_089F9B34> vector, u32 count)) {
    GT_FRAME(0x40u);
    const Ptr<Object_08BE6028> end = vector->end;
    const Ptr<Object_08BE6028> begin = vector->begin;
    put_float(game, frame.at(0u), 1.0f);
    const s32 size = signed_of(end - begin) >> 5;
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put_float(game, frame.at(0xCu), 1.0f);
    put_float(game, frame.at(8u), 1.0f);
    put_float(game, frame.at(4u), 1.0f);
    if (count < static_cast<u32>(size)) {
        erase_vector4_element_range_2(game, pointer_cast<Object_08C0DBBC>(vector), begin + count * 0x20u, end);
    } else {
        fill_insert_elements_2(game, pointer_cast<Object_089E8408_current>(vector), end, count - static_cast<u32>(size), frame.at(0u));
    }
    const bool two_or_more = signed_of(count) >= 2;
    if (size != 1 || !two_or_more) {
        return two_or_more ? 1u : 0u;
    }
    for (s32 index = 1; index < signed_of(count); ++index) {
        const Ptr<Object_08BE6028> first = vector->begin;
        const Ptr<Object_08C0DBBC_1> element = first + static_cast<u32>(index) * 0x20u;
        if (element != first) {
            Vector4_assign(game, element, first);
            element->f10 = first->entries[0u].f10;
        }
    }
    return 0u;
}

// Constructor of the object in a0: the base 0x08A5B828, the flag byte at +0x11 set, its vtable, the word a1 at +0xC and
// the byte at +0x10 cleared.
GT_FUNCTION(0x089FE344u, Class_08CCFD98_construct_2, Word, (Game &game, Ptr<Object_089E4B34> object, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(object));
    object->f11 = 1u;
    object->method_table = methods_08CCFD98;
    object->fC = value;
    object->f10 = 0u;
    return methods_08CCFD98;
}

// Constructor of the object in a0 with argument a1: the base 0x08A0D658, the two vtables, then 0x08A17B10 on the member
// at +0x120.
GT_FUNCTION(0x089FE4A8u, mDBox_construct_2, Void, (Game &game, Ptr<mDBox> object, u32 value)) {
    {
        GT_FRAME(0x10u);
        mBox_construct_2(game, pointer_cast<mBox>(object));
        object->method_table = methods_of_mDBox;
        object->secondary_method_table = methods_08CC8738;
    }
    func_08A17B10(game, address_of(object->f120), value);
}

// Constructor of the object in a0: the base 0x08A0FDD8, the two vtables, the member at +0x78 built with its owner, 1 at
// +0x94 and the byte at +0x98 cleared. Returns 1.
GT_FUNCTION(0x089FF1C0u, mCompositeActor_construct_2, Word, (Game &game, Ptr<mCompositeActor> object)) {
    GT_FRAME(0x10u);
    mActor_construct(game, pointer_cast<mActor>(object));
    object->method_table = methods_of_mCompositeActor;
    object->secondary_method_table = methods_08CC7588;
    Class_08CCEF10_construct_2(game, address_of(object->child_list), pointer_cast<Object_08808D54>(object));
    object->loop_count = 1u;
    object->f98 = 0u;
    return 1u;
}

// Walks up to a1 entries of the owner in a0: 0x08A00B0C gives the first, 0x08968A98 each next one. Returns the entry
// reached, null if the list ended.
GT_FUNCTION(0x08A00BF4u, get_child_at_index_2, Word, (Game &game, Ptr<Object_08A00B0C> owner, u32 limit)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> entry = find_first_unflagged_child_2(game, owner);
    Ptr<Object_08808D54> result = entry;
    if (entry == 0u || limit == 0u) return result;
    u32 walked = 0u;
    do {
        entry = (result = find_next_window(game, entry));
        ++walked;
    } while (entry != 0u && walked != limit);
    return result;
}

// Measures (0x0896A35C) every node of the list at +0xF4 of a0 that lacks flag 0x1000, and raises the floats at a1 and a2
// to the two measures. Returns the number of nodes measured.
GT_FUNCTION(0x08A01014u, measure_largest_child_size, Word, (Game &game, Ptr<Object_08A01014> object, Ptr<float> largest_first, Ptr<float> largest_second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    u32 count = 0u;
    Ptr<Object_08808D54> node = object->fF4;
    while (node != 0u) {
        if ((node->state_flags & 0x1000u) == 0u) {
            ++count;
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, &local_0, &local_4);
            float first = *largest_first;
            const float measured_first = local_0;
            const float measured_second = local_4;
            if (first < measured_first) first = measured_first;
            *largest_first = first;
            float second = *largest_second;
            if (second < measured_second) second = measured_second;
            *largest_second = second;
        }
        node = func_08968A38(game, node);
    }
    return count;
}

// Wraps float number a2 of the array at a1 + 0x20 in a temporary float object, passes it to 0x08A76ABC on a0 and
// destroys it. Returns a0.
GT_FUNCTION(0x08A03ABCu, mColorObject_get_element, Word, (Game &game, Ptr<mColorObject> object, Ptr<Object_08A03ABC_1> table, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    adhoc_new_float_object(game, address_of(holder), table->f20[index]);
    Holder_copy_3(game, object, &holder);
    gt_core_holder_destroy(game, &holder);
    return object;
}

// Constructor of the object in a0: the base 0x08A76ACC, its vtable, four floats of 1.0 from +0x20 and -1 at +0x30.
GT_FUNCTION(0x08A03D58u, mColorObject_construct_3, Word, (Game &game, Ptr<mColorObject> object)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = methods_of_mColorObject;
    object->r.fC = 1.0f;
    object->r.f8 = 1.0f;
    object->r.f4 = 1.0f;
    object->r.f0 = 1.0f;
    object->r.f10 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

} // namespace gt::game
