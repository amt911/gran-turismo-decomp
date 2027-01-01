// Functions from 08BBC000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BBC004u, Class_08CC4358_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4358;
    return methods_08CC4358;
}

GT_FUNCTION(0x08BBC014u, Class_08CC4358_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4358;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBC024u, Class_08CC4338_destroy, Word, (Game &game, Ptr<Object_08BBC024> self)) {
    self->method_table = methods_08CC4338;
    return methods_08CC4338;
}

GT_FUNCTION(0x08BBC034u, Class_08CC4338_destroy_and_free, Void, (Game &game, Ptr<Object_08BBC024> self)) {
    self->method_table = methods_08CC4338;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBC05Cu, func_08BBC05C, Void, (Game &game, u32)) {
    func_088FBADC(game);
}

GT_FUNCTION(0x08BBC064u, func_08BBC064, Void, (Game &game, u32 self, u32 a1)) {
    remove_value_from_target_list(game, self + 0xFFFFFFF4u, a1);
}

GT_FUNCTION(0x08BBC06Cu, Class_08CC4320_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4320;
    return methods_08CC4320;
}

GT_FUNCTION(0x08BBC07Cu, Class_08CC4320_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC4320;
    operator_delete(game, self);
}

// func_08BBC08C(pair = self): v0 = pair[0], v1 = pair[1].
GT_FUNCTION(0x08BBC08Cu, func_08BBC08C, DoubleWord, (Game &game, Ptr<Object_08BBC08C> self)) {
    return pair(self->f0, self->f4);
}

// ---- 0x08BBC0A0: frees every node of the ring this->0 until it comes back to this (0x08B35254 each). ----
GT_FUNCTION(0x08BBC0A0u, free_ring_nodes, Void, (Game &game, Ptr<Object_08961310> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08961310> node = self->next;
    while (node != self) {
        const Ptr<Object_08961310> next = node->next;
        gt_libc_free(game, node);
        if (self == next) break;
        node = next;
    }
}

GT_FUNCTION(0x08BBC0E4u, func_08BBC0E4, Word, (Game &game, u32, Ptr<Object_08BBC0E4_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// Copies the pair of words at a2 to a1.
GT_FUNCTION(0x08BBC11Cu, func_08BBC11C, DoubleWord, (Game &game, u32, Ptr<Object_08BBC11C_1> target, Ptr<Object_08BBC11C_2> source)) {
    const u32 low = source->f0;
    const u32 high = source->f4;
    target->f0 = low;
    target->f4 = high;
    return pair(low, high);
}

GT_FUNCTION(0x08BBC130u, func_08BBC130, Word, (Game &game, u32, Ptr<Object_08BBC130_1> object)) {
    const u32 count = object->f8 + 1u;
    object->f8 = count;
    return count;
}

// func_08BBC11C with other constants:
GT_FUNCTION(0x08BBC168u, func_08BBC168, DoubleWord, (Game &game, u32, Ptr<Object_08BBC168_1> target, Ptr<Object_08BBC168_2> source)) {
    const u32 low = source->f0;
    const u32 high = source->f4;
    target->f0 = low;
    target->f4 = high;
    return pair(low, high);
}

GT_FUNCTION(0x08BBC17Cu, func_08BBC17C, Word, (Game &game, u32, Ptr<Object_08BBC17C_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC1B4u, func_08BBC1B4, Word, (Game &game, u32, Ptr<Object_08BBC1B4_1> object, Ptr<Object_08BBC1B4_2> source)) {
    const u32 value = source->f0;
    object->f0 = value;
    return value;
}

GT_FUNCTION(0x08BBC1C0u, func_08BBC1C0, Word, (Game &game, u32, Ptr<Object_08BBC1C0_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// Copies a halfword from the third argument to the second.
GT_FUNCTION(0x08BBC1F8u, func_08BBC1F8, Word, (Game &game, u32, Ptr<u16> destination, Ptr<u16> source)) {
    const u32 value = *source;
    *destination = static_cast<u16>(value);
    return value;
}

GT_FUNCTION(0x08BBC204u, func_08BBC204, Word, (Game &game, u32, Ptr<Object_08BBC204_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// func_08BBC1F8 with other constants:
GT_FUNCTION(0x08BBC23Cu, func_08BBC23C, Word, (Game &game, u32, Ptr<u16> destination, Ptr<u16> source)) {
    const u32 value = *source;
    *destination = static_cast<u16>(value);
    return value;
}

GT_FUNCTION(0x08BBC248u, func_08BBC248, Word, (Game &game, u32, Ptr<Object_08BBC248_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// func_08B9B64C with other constants:
GT_FUNCTION(0x08BBC280u, func_08BBC280, Word, (Game &game, u32, Ptr<u8> destination, Ptr<u8> source)) {
    const u32 value = *source;
    *destination = static_cast<u8>(value);
    return value;
}

GT_FUNCTION(0x08BBC28Cu, func_08BBC28C, Word, (Game &game, Ptr<Object_08B9BD70>, Ptr<Object_08BBC28C_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC2C4u, func_08BBC2C4, Word, (Game &game, Ptr<Object_08B9BD70>, Ptr<u8> destination, Ptr<u8> source)) {
    const u32 value = *source;
    *destination = static_cast<u8>(value);
    return value;
}

GT_FUNCTION(0x08BBC2D0u, func_08BBC2D0, Word, (Game &game, u32, Ptr<Object_08BBC2D0_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC308u, func_08BBC308, Word, (Game &game, u32, Ptr<u8> destination, Ptr<u8> source)) {
    const u32 value = *source;
    *destination = static_cast<u8>(value);
    return value;
}

GT_FUNCTION(0x08BBC314u, func_08BBC314, Word, (Game &game, u32, Ptr<Object_08BBC314_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC324u, func_08BBC324, Word, (Game &game, u32, Ptr<Object_08BBC324_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC334u, Class_08CC43A0_release_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08BBC334_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BBC354u, Class_08CC51E8_release_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08BBC354_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->f0->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BBC374u, func_08BBC374, Word, (Game &game, u32, Ptr<Object_08BBC374_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC3ACu, Class_08CC43B8_copy_large_record, Word, (Game &game, u32, Ptr<Object_08BBC3AC_1> destination, u32 source)) {
    const u32 end = source + 0x4A0u;
    for (; source != end; source += 0x10u, ++destination) {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        destination->f0 = first;
        destination->f4 = second;
        destination->f8 = third;
        destination->fC = fourth;
    }
    const u32 last = word(game, source + 8u);
    const u32 head = word(game, source);
    const u32 next = word(game, source + 4u);
    destination->f8 = last;
    destination->f0 = head;
    destination->f4 = next;
    return last;
}

GT_FUNCTION(0x08BBC3FCu, func_08BBC3FC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC404u, func_08BBC404, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC40Cu, func_08BBC40C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC414u, func_08BBC414, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC41Cu, func_08BBC41C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC424u, func_08BBC424, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC42Cu, func_08BBC42C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC434u, func_08BBC434, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC43Cu, func_08BBC43C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC444u, func_08BBC444, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC44Cu, func_08BBC44C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC454u, func_08BBC454, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC45Cu, func_08BBC45C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC464u, func_08BBC464, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC46Cu, func_08BBC46C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC474u, func_08BBC474, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC47Cu, func_08BBC47C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC484u, func_08BBC484, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC48Cu, func_08BBC48C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC494u, func_08BBC494, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC49Cu, func_08BBC49C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4A4u, func_08BBC4A4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4ACu, func_08BBC4AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4B4u, func_08BBC4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4BCu, func_08BBC4BC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4C4u, func_08BBC4C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4CCu, func_08BBC4CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4D4u, func_08BBC4D4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4DCu, func_08BBC4DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4E4u, func_08BBC4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC4ECu, func_08BBC4EC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC4F4u, func_08BBC4F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC4FCu, func_08BBC4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC504u, func_08BBC504, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC50Cu, func_08BBC50C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC514u, func_08BBC514, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC51Cu, func_08BBC51C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC524u, func_08BBC524, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC52Cu, func_08BBC52C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC534u, func_08BBC534, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC53Cu, func_08BBC53C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC544u, func_08BBC544, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC54Cu, func_08BBC54C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC554u, func_08BBC554, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC55Cu, func_08BBC55C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC564u, func_08BBC564, Word, (Game &game, u32, Ptr<Object_08BBC564_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC574u, func_08BBC574, Word, (Game &game, u32, Ptr<Object_08BBC574_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

GT_FUNCTION(0x08BBC5E8u, func_08BBC5E8, Word, (Game &game, Ptr<Object_08BBC5E8> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BBC5F0u, func_08BBC5F0, Word, (Game &game, Ptr<Object_08BBC5F0> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BBC5F8u, func_08BBC5F8, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC600u, func_08BBC600, Word, (Game &game, u32, Ptr<Object_08BBC600_1> object)) {
    const u32 count = object->f10 + 1u;
    object->f10 = count;
    return count;
}

GT_FUNCTION(0x08BBC638u, Class_08CC4428_copy_four_words, Word, (Game &game, u32, Ptr<Object_08BBC638_1> destination, Ptr<Object_08BBC638_2> source)) {
    const u32 fourth = source->fC;
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    destination->fC = fourth;
    destination->f0 = first;
    destination->f4 = second;
    destination->f8 = third;
    return fourth;
}

GT_FUNCTION(0x08BBC65Cu, func_08BBC65C, Word, (Game &game, Ptr<Object_08BBC65C> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BBC664u, func_08BBC664, Word, (Game &game, Ptr<Object_08BBC664> self)) {
    return self->f10;
}

GT_FUNCTION(0x08BBC66Cu, func_08BBC66C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC674u, func_08BBC674, Word, (Game &game, u32, Ptr<Object_08BBC674_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// Copies the five words at a2 to a1.
GT_FUNCTION(0x08BBC6ACu, Class_08CC4940_copy_five_words, Word, (Game &game, u32, Ptr<Object_08BBC6AC_1> to, Ptr<Object_08BBC6AC_2> from)) {
    const u32 last = from->f10;
    const u32 first = from->f0;
    const u32 second = from->f4;
    const u32 third = from->f8;
    const u32 fourth = from->fC;
    to->f10 = last;
    to->f0 = first;
    to->f4 = second;
    to->f8 = third;
    to->fC = fourth;
    return last;
}

GT_FUNCTION(0x08BBC6D8u, func_08BBC6D8, Word, (Game &game, u32, Ptr<Object_08BBC6D8_1> object)) {
    const u32 count = object->reference_count + 1u;
    object->reference_count = count;
    return count;
}

// Copies a 0x28-byte structure from a2 to a1.
GT_FUNCTION(0x08BBC710u, Class_08CC4560_copy_40_byte_record, Void, (Game &game, u32, Ptr<Object_08BBC710_1> to, u32 from)) {
    const u32 end = from + 0x20u;
    do {
        const u32 a = word(game, from + 0x0u);
        const u32 b = word(game, from + 0x4u);
        const u32 c = word(game, from + 0x8u);
        const u32 d = word(game, from + 0xCu);
        to->f0 = a;
        to->f4 = b;
        to->f8 = c;
        to->fC = d;
        from += 0x10u;
        ++to;
    } while (from != end);
    const u32 high = word(game, from + 0x4u);
    const u32 low = word(game, from + 0x0u);
    to->f4 = high;
    to->f0 = low;
}

// install_object_target_callbacks with other constants:
GT_FUNCTION(0x08BBC758u, install_fixed_callbacks, Word, (Game &game, Ptr<Object_08BBC758> self)) {
    const Ptr<Object_08BBC758_target> target = self->target;
    self->callback = 0x08BC0090u;
    self->self = self;
    target->self = self;
    target->f74 = 0x08BBFF84u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BBFF84u;
}

GT_FUNCTION(0x08BBC788u, func_08BBC788, Word, (Game &)) {
    return 0x08BC0F50u;
}

// Function-local static: cleared on first use.
GT_FUNCTION(0x08BBC7A0u, func_08BBC7A0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762D8->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D762D8))) != 0u) {
        g_08D76390 = 0u;
        g_08D7638C = 0u;
        g_08D76388 = 0u;
        cxa_guard_release(game, &g_08D762D8);
    }
    return &g_08D76388;
}

// 0x08BBC804 (a0 unused, a1 = a pointer to the holder pointer, a2 = the source): operator_new(0x4B0) allocates
// the object, its vtable 0x08CC43E8 is stored and 0x4AC bytes (0x4A0 in 0x10-byte steps, then three words) are
// copied from the source; the holder takes the new object and a previous one, when non-null, is released through
// its virtual +4 as the tail call. With no previous object v0 = the last word copied (the original loads it and
// never overwrites it).
GT_FUNCTION(0x08BBC804u, Class_08CC43B8_replace_with_copy, Word, (Game &game, u32, Ptr<Object_08BBC804_1> holder_address, Ptr<Object_08BBC804_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE1A4> object = static_cast<u32>(operator_new(game, 0x4B0u));
    object->method_table = methods_08CC43E8;
    Ptr<Object_08BBC804_at_> at = address_of(object->f4);
    const Ptr<Object_08BBC804_end> end = address_of(source->f4A0);
    for (u32 from = source; from != end; from += 0x10u, ++at) {
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, at + offset, word(game, from + offset));
    }
    at->f0 = end->f0;
    at->f4 = end->f4;
    at->f8 = end->f8;
    const Ptr<Object_08BBE1A4> previous = holder_address->previous;
    holder_address->previous = object;
    if (previous == 0u) {
        low_word_before(game, end->f8); return end->f8;
    }
    frame.close();
    return call_slot(game, previous, 4u, {previous}).v0;
}

GT_FUNCTION(0x08BBC8BCu, func_08BBC8BC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8C4u, func_08BBC8C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8CCu, func_08BBC8CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC8D4u, func_08BBC8D4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8DCu, func_08BBC8DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8E4u, func_08BBC8E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC8ECu, func_08BBC8EC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC8F4u, func_08BBC8F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC8FCu, func_08BBC8FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC904u, func_08BBC904, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC90Cu, func_08BBC90C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC914u, func_08BBC914, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC91Cu, func_08BBC91C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC924u, func_08BBC924, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC92Cu, func_08BBC92C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC934u, func_08BBC934, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC93Cu, func_08BBC93C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC944u, func_08BBC944, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC94Cu, func_08BBC94C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC954u, func_08BBC954, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC95Cu, func_08BBC95C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC964u, func_08BBC964, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC96Cu, func_08BBC96C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC974u, func_08BBC974, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC97Cu, func_08BBC97C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC984u, func_08BBC984, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC98Cu, func_08BBC98C, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC994u, func_08BBC994, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC99Cu, func_08BBC99C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC9A4u, func_08BBC9A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC9ACu, func_08BBC9AC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BBC9B4u, func_08BBC9B4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BBC9BCu, func_08BBC9BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BBC9C4u, func_08BBC9C4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_d_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_three_words_d_is_ready)) != 0u) {
            g_08D7639C = 0u;
            g_08D76398 = 0u;
            g_08D76394 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_d_is_ready));
        }
    }
    return &g_08D76394;
}

GT_FUNCTION(0x08BBCA28u, func_08BBCA28, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_c_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_three_words_c_is_ready)) != 0u) {
            g_08D763A8 = 0u;
            g_08D763A4 = 0u;
            g_08D763A0 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_c_is_ready));
        }
    }
    return &g_08D763A0;
}

GT_FUNCTION(0x08BBCA8Cu, func_08BBCA8C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_b_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_three_words_b_is_ready)) != 0u) {
            g_08D763B4 = 0u;
            g_08D763B0 = 0u;
            g_08D763AC = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_b_is_ready));
        }
    }
    return &g_08D763AC;
}

GT_FUNCTION(0x08BBCAF0u, func_08BBCAF0, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_a_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_three_words_a_is_ready)) != 0u) {
            g_08D763C0 = 0u;
            g_08D763BC = 0u;
            g_08D763B8 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_a_is_ready));
        }
    }
    return &g_08D763B8;
}

GT_FUNCTION(0x08BBCB54u, func_08BBCB54, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76360 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76360)) != 0u) {
            g_08D763CC = 0u;
            g_08D763C8 = 0u;
            g_08D763C4 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76360));
        }
    }
    return &g_08D763C4;
}

GT_FUNCTION(0x08BBCBB8u, func_08BBCBB8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76358 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76358)) != 0u) {
            g_08D763D8 = 0u;
            g_08D763D4 = 0u;
            g_08D763D0 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76358));
        }
    }
    return &g_08D763D0;
}

GT_FUNCTION(0x08BBCC1Cu, func_08BBCC1C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76350 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76350)) != 0u) {
            g_08D763E4 = 0u;
            g_08D763E0 = 0u;
            g_08D763DC = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76350));
        }
    }
    return &g_08D763DC;
}

GT_FUNCTION(0x08BBCC80u, func_08BBCC80, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76348 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76348)) != 0u) {
            g_08D763F0 = 0u;
            g_08D763EC = 0u;
            g_08D763E8 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76348));
        }
    }
    return &g_08D763E8;
}

GT_FUNCTION(0x08BBCCE4u, func_08BBCCE4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76340 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76340)) != 0u) {
            g_08D763FC = 0u;
            g_08D763F8 = 0u;
            g_08D763F4 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76340));
        }
    }
    return &g_08D763F4;
}

GT_FUNCTION(0x08BBCD48u, func_08BBCD48, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76338 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D76338)) != 0u) {
            g_08D76408 = 0u;
            g_08D76404 = 0u;
            g_08D76400 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76338));
        }
    }
    return &g_08D76400;
}

GT_FUNCTION(0x08BBCDACu, func_08BBCDAC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762D0 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D762D0)) != 0u) {
            g_08D76414 = 0u;
            g_08D76410 = 0u;
            g_08D7640C = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762D0));
        }
    }
    return &g_08D7640C;
}

GT_FUNCTION(0x08BBCE10u, func_08BBCE10, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C8 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D762C8)) != 0u) {
            g_08D76420 = 0u;
            g_08D7641C = 0u;
            g_08D76418 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C8));
        }
    }
    return &g_08D76418;
}

GT_FUNCTION(0x08BBCE74u, func_08BBCE74, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B8 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D762B8)) != 0u) {
            g_08D7642C = 0u;
            g_08D76428 = 0u;
            g_08D76424 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B8));
        }
    }
    return &g_08D76424;
}

GT_FUNCTION(0x08BBCED8u, func_08BBCED8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B0 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D762B0)) != 0u) {
            g_08D76438 = 0u;
            g_08D76434 = 0u;
            g_08D76430 = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B0));
        }
    }
    return &g_08D76430;
}

GT_FUNCTION(0x08BBCF3Cu, func_08BBCF3C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C0 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D762C0)) != 0u) {
            g_08D76444 = 0u;
            g_08D76440 = 0u;
            g_08D7643C = 0u;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C0));
        }
    }
    return &g_08D7643C;
}

// release_held_lock(this): RecursiveLock_release(this[0] + 108) (tail call) when this[0] is set; v0 = this[0] meanwhile.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[0] == 0 (returns 0).
GT_FUNCTION(0x08BBCFA0u, release_held_lock, Word, (Game &game, Ptr<Object_08BBCFA0> self)) {
    const Ptr<Object_08BBD3B4> object = self->f0;
    if (object == 0u) return object;
    return static_cast<u32>(RecursiveLock_release(game, address_of(object->lock)));
}

GT_FUNCTION(0x08BBD138u, func_08BBD138, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return init_static_object_record(game);
}

// Calls through a pointer to member function: this-adjustment in +0x10 (bit 0 = virtual), target or vtable offset in +0xC.
GT_FUNCTION(0x08BBD154u, Class_08CC51D0_call_member_pointer, Word, (Game &game, Ptr<Object_08BBD154> self)) {
    const u32 packed = self->adjustment;
    const Ptr<Object_088FBC1C_result> base = self->target_object;
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08BBD154_object> object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = self->function_offset;
        const Ptr<Object_08BBD154_entry> entry = object->entries + offset;
        low_word_before(game, entry);
        target = entry->f0;
    } else {
        target = self->function_offset;
        low_word_before(game, half);
    }
    return call_address(game, target, {object, object}).v0;
}

GT_FUNCTION(0x08BBD194u, Class_08CC5240_call_child_virtual, Word, (Game &game, Ptr<Object_08BBD194> self)) {
    const Ptr<Object_08BBD194_result> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BBD194_table> table = child->table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Class_08CC51D0_call_member_pointer with other constants:
GT_FUNCTION(0x08BBD210u, Class_08CC4388_call_member_pointer, Word, (Game &game, Ptr<Object_08BBD210> self)) {
    const u32 packed = self->adjustment;
    const Ptr<Object_088FBC04_result> base = self->base_object;
    const u32 half = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08BBD210_object> object = base + half;
    u32 target = 0u;
    if ((packed & 0x1u) != 0u) {
        const u32 offset = self->function;
        const Ptr<Object_08BBD210_entry> entry = object->entries + offset;
        low_word_before(game, entry);
        target = entry->f0;
    } else {
        target = self->function;
        low_word_before(game, half);
    }
    return call_address(game, target, {object, object}).v0;
}

GT_FUNCTION(0x08BBD250u, construct_from_source_3, Void, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_089000BC> a1)) {
    GT_FRAME(0x10u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)wrap_static_object_record_handle(game, self, a1, 0u);
}

// enable_or_remove_target_callbacks with other constants:
GT_FUNCTION(0x08BBD288u, set_callbacks_by_enable_word, Word, (Game &game, Ptr<Object_08BBD288> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BBD288_result> target = self->target;
    if (enable != 0u) {
        target->f6C = 0x08BC0190u;
        target->f74 = 0x08BBFF84u;
        target->f70 = self;
        target->f78 = self;
        return target;
    }
    target->f78 = self;
    target->f74 = 0x08BBFF84u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BBFF84u;
}

GT_FUNCTION(0x08BBD42Cu, func_08BBD42C, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76268 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76268)) != 0u) {
            g_08D76484 = data_static_type_descriptor;
            g_08D76488 = 0u;
            g_08D76480 = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D76480));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76268));
        }
    }
    return &g_08D76480;
}

GT_FUNCTION(0x08BBD4A4u, func_08BBD4A4, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_08D76270 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76270)) != 0u) {
            g_08D76490 = data_static_type_descriptor;
            g_08D76494 = 0u;
            g_08D7648C = 0u;
            (void)append_to_global_list_2(game, pointer_cast<Object_08B18E40>(&g_08D7648C));
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76270));
        }
    }
    return &g_08D7648C;
}

GT_FUNCTION(0x08BBD51Cu, Class_08CC4370_call_child_virtual, Word, (Game &game, Ptr<Object_08BBD51C> self)) {
    const Ptr<Object_08BCD6A8> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BBD51C_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BBD540u, Class_08CC52A0_call_child_virtual, Word, (Game &game, Ptr<Object_08BBD540> self)) {
    const Ptr<Object_08BC1DFC> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BBD540_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BBD564u, Class_08CC51B8_call_child_virtual, Word, (Game &game, Ptr<Object_08BBD564> self)) {
    const Ptr<Object_08BCCDE4> object = self->child_object;
    if (object == 0u) return object;
    low_word_before(game, object->method_table);
    const Ptr<Object_08BBD564_answer> answer = object->method_table;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

// Sets the method tables of its bases.
GT_FUNCTION(0x08BBD598u, Class_08CC4180_destroy, Word, (Game &game, Ptr<Object_088F200C> self)) {
    self->method_table = methods_08CBF518;
    self->third_method_table = methods_08CBF560;
    self->second_method_table = methods_08CBF548;
    return methods_08CBF548;
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBD588u, Class_08CC4160_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC4180_destroy(game, part - 0xCu);
}

GT_FUNCTION(0x08BBD590u, Class_08CC41D0_destroy, Word, (Game &game, u32 part)) {
    return Class_08CC4180_destroy(game, part - 0x8u);
}

// Sets the method tables of its bases and frees the object.
GT_FUNCTION(0x08BBD5D0u, Class_08CC4180_destroy_and_delete, Void, (Game &game, Ptr<Object_088F200C> self)) {
    self->method_table = methods_08CBF518;
    self->third_method_table = methods_08CBF560;
    self->second_method_table = methods_08CBF548;
    operator_delete(game, self);
}

// The entries of its other bases: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BBD5C0u, Class_08CC4160_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC4180_destroy_and_delete(game, part - 0xCu);
}

GT_FUNCTION(0x08BBD5C8u, Class_08CC41D0_destroy_and_delete, Void, (Game &game, u32 part)) {
    Class_08CC4180_destroy_and_delete(game, part - 0x8u);
}

GT_FUNCTION(0x08BBD6E4u, func_08BBD6E4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    return methods_08CC2578;
}

GT_FUNCTION(0x08BBD6F4u, func_08BBD6F4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBD77Cu, func_08BBD77C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    return methods_08CC2578;
}

GT_FUNCTION(0x08BBD78Cu, func_08BBD78C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BBD9CCu, func_08BBD9CC, Word, (Game &game, u32 self, Ptr<Object_088FC214_1> object)) {
    return add_object_to_entry_list(game, self + 0xFFFFFFF4u, object);
}

// Function-local static: cleared on first use.
GT_FUNCTION(0x08BBD9D4u, Class_08CC5190_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (u8_at(game, &g_three_words_d_is_ready) == 0u && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_d_is_ready)) != 0u) {
        g_08D7639C = 0u;
        g_08D76398 = 0u;
        g_08D76394 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_d_is_ready));
    }
    return &g_08D76394;
}

GT_FUNCTION(0x08BBDA38u, Class_08CC5160_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_d_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_d_is_ready)) != 0u) {
        g_08D7639C = 0u;
        g_08D76398 = 0u;
        g_08D76394 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_d_is_ready));
    }
    return &g_08D76394;
}

GT_FUNCTION(0x08BBDA9Cu, Class_08CC5028_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76358 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76358)) != 0u) {
        g_08D763D8 = 0u;
        g_08D763D4 = 0u;
        g_08D763D0 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76358));
    }
    return &g_08D763D0;
}

GT_FUNCTION(0x08BBDB00u, Class_08CC4FF8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76358 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76358)) != 0u) {
        g_08D763D8 = 0u;
        g_08D763D4 = 0u;
        g_08D763D0 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76358));
    }
    return &g_08D763D0;
}

GT_FUNCTION(0x08BBDB64u, Class_08CC4F98_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76348 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76348)) != 0u) {
        g_08D763F0 = 0u;
        g_08D763EC = 0u;
        g_08D763E8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76348));
    }
    return &g_08D763E8;
}

GT_FUNCTION(0x08BBDBC8u, Class_08CC4F68_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76348 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76348)) != 0u) {
        g_08D763F0 = 0u;
        g_08D763EC = 0u;
        g_08D763E8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76348));
    }
    return &g_08D763E8;
}

GT_FUNCTION(0x08BBDC2Cu, Class_08CC4F08_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76338 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76338)) != 0u) {
        g_08D76408 = 0u;
        g_08D76404 = 0u;
        g_08D76400 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76338));
    }
    return &g_08D76400;
}

GT_FUNCTION(0x08BBDC90u, Class_08CC4ED8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76338 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76338)) != 0u) {
        g_08D76408 = 0u;
        g_08D76404 = 0u;
        g_08D76400 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76338));
    }
    return &g_08D76400;
}

GT_FUNCTION(0x08BBDCF4u, Class_08CC4FE0_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76350 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76350)) != 0u) {
        g_08D763E4 = 0u;
        g_08D763E0 = 0u;
        g_08D763DC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76350));
    }
    return &g_08D763DC;
}

GT_FUNCTION(0x08BBDD58u, Class_08CC4FB0_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76350 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76350)) != 0u) {
        g_08D763E4 = 0u;
        g_08D763E0 = 0u;
        g_08D763DC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76350));
    }
    return &g_08D763DC;
}

GT_FUNCTION(0x08BBDDBCu, Class_08CC4970_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762B8)) != 0u) {
        g_08D7642C = 0u;
        g_08D76428 = 0u;
        g_08D76424 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B8));
    }
    return &g_08D76424;
}

GT_FUNCTION(0x08BBDE20u, Class_08CC4940_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762B8)) != 0u) {
        g_08D7642C = 0u;
        g_08D76428 = 0u;
        g_08D76424 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B8));
    }
    return &g_08D76424;
}

GT_FUNCTION(0x08BBDE84u, Class_08CC5100_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_b_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_b_is_ready)) != 0u) {
        g_08D763B4 = 0u;
        g_08D763B0 = 0u;
        g_08D763AC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_b_is_ready));
    }
    return &g_08D763AC;
}

GT_FUNCTION(0x08BBDEE8u, Class_08CC50D0_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_b_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_b_is_ready)) != 0u) {
        g_08D763B4 = 0u;
        g_08D763B0 = 0u;
        g_08D763AC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_b_is_ready));
    }
    return &g_08D763AC;
}

GT_FUNCTION(0x08BBDF4Cu, Class_08CC5070_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76360 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76360)) != 0u) {
        g_08D763CC = 0u;
        g_08D763C8 = 0u;
        g_08D763C4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76360));
    }
    return &g_08D763C4;
}

GT_FUNCTION(0x08BBDFB0u, Class_08CC5040_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76360 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76360)) != 0u) {
        g_08D763CC = 0u;
        g_08D763C8 = 0u;
        g_08D763C4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76360));
    }
    return &g_08D763C4;
}

GT_FUNCTION(0x08BBE014u, Class_08CC50B8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_a_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_a_is_ready)) != 0u) {
        g_08D763C0 = 0u;
        g_08D763BC = 0u;
        g_08D763B8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_a_is_ready));
    }
    return &g_08D763B8;
}

GT_FUNCTION(0x08BBE078u, Class_08CC5088_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_a_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_a_is_ready)) != 0u) {
        g_08D763C0 = 0u;
        g_08D763BC = 0u;
        g_08D763B8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_a_is_ready));
    }
    return &g_08D763B8;
}

GT_FUNCTION(0x08BBE0DCu, Class_08CC5148_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_c_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_c_is_ready)) != 0u) {
        g_08D763A8 = 0u;
        g_08D763A4 = 0u;
        g_08D763A0 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_c_is_ready));
    }
    return &g_08D763A0;
}

GT_FUNCTION(0x08BBE140u, Class_08CC5118_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_three_words_c_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_three_words_c_is_ready)) != 0u) {
        g_08D763A8 = 0u;
        g_08D763A4 = 0u;
        g_08D763A0 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_three_words_c_is_ready));
    }
    return &g_08D763A0;
}

GT_FUNCTION(0x08BBE1A4u, Class_08CC43E8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (s8_at(game, &g_08D762D8) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D762D8))) != 0u) {
        g_08D76390 = 0u;
        g_08D7638C = 0u;
        g_08D76388 = 0u;
        (void)cxa_guard_release(game, &g_08D762D8);
    }
    return &g_08D76388;
}

GT_FUNCTION(0x08BBE208u, Class_08CC43B8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (s8_at(game, &g_08D762D8) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_08D762D8))) != 0u) {
        g_08D76390 = 0u;
        g_08D7638C = 0u;
        g_08D76388 = 0u;
        (void)cxa_guard_release(game, &g_08D762D8);
    }
    return &g_08D76388;
}

GT_FUNCTION(0x08BBE26Cu, Class_08CC4EA8_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762D0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762D0)) != 0u) {
        g_08D76414 = 0u;
        g_08D76410 = 0u;
        g_08D7640C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762D0));
    }
    return &g_08D7640C;
}

GT_FUNCTION(0x08BBE3D0u, Class_08CC4F50_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76340 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76340)) != 0u) {
        g_08D763FC = 0u;
        g_08D763F8 = 0u;
        g_08D763F4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76340));
    }
    return &g_08D763F4;
}

GT_FUNCTION(0x08BBE434u, Class_08CC4F20_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D76340 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D76340)) != 0u) {
        g_08D763FC = 0u;
        g_08D763F8 = 0u;
        g_08D763F4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D76340));
    }
    return &g_08D763F4;
}

GT_FUNCTION(0x08BBE498u, Class_08CC4590_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762B0)) != 0u) {
        g_08D76438 = 0u;
        g_08D76434 = 0u;
        g_08D76430 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B0));
    }
    return &g_08D76430;
}

GT_FUNCTION(0x08BBE4FCu, Class_08CC4560_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762B0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762B0)) != 0u) {
        g_08D76438 = 0u;
        g_08D76434 = 0u;
        g_08D76430 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762B0));
    }
    return &g_08D76430;
}

GT_FUNCTION(0x08BBE560u, Class_08CC4D00_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762C8)) != 0u) {
        g_08D76420 = 0u;
        g_08D7641C = 0u;
        g_08D76418 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C8));
    }
    return &g_08D76418;
}

GT_FUNCTION(0x08BBE5C4u, Class_08CC4CD0_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762C8)) != 0u) {
        g_08D76420 = 0u;
        g_08D7641C = 0u;
        g_08D76418 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C8));
    }
    return &g_08D76418;
}

GT_FUNCTION(0x08BBE628u, Class_08CC4458_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762C0)) != 0u) {
        g_08D76444 = 0u;
        g_08D76440 = 0u;
        g_08D7643C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C0));
    }
    return &g_08D7643C;
}

GT_FUNCTION(0x08BBE68Cu, Class_08CC4428_get_static_three_words, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D762C0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D762C0)) != 0u) {
        g_08D76444 = 0u;
        g_08D76440 = 0u;
        g_08D7643C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D762C0));
    }
    return &g_08D7643C;
}

// 0x08BBE774 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 16-byte elements through 0x08B957D8 (which takes the first word) plus the three words after it,
// appends through 0x08BBE6F0 and shrinks the container's size by the copied byte count with the low four bits cleared.
// v0 = a1, v1 = the new size.
GT_FUNCTION(0x08BBE774u, erase_string_record_range, Void, (Game &game, Ptr<Object_08BBE774> self, Ptr<Object_088B0AA0> destination, Ptr<Object_088B0AA0> source)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->end - source)) >> 4));
    u32 out = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i < count; ++i) {
            assign_shared_string(game, out, from);
            const u32 first = word(game, from + 4u);
            const u32 second = word(game, from + 8u);
            const u32 third = word(game, from + 0xCu);
            put(game, out + 4u, first);
            put(game, out + 8u, second);
            put(game, out + 0xCu, third);
            from += 0x10u;
            out += 0x10u;
        }
    }
    destroy_record_range_2(game, out, self->end);
    const Ptr<Object_088B0AA0> size = self->end;
    const Ptr<Object_088B0AA0> new_size = size - ((source - destination) & ~15u);
    self->end = new_size;
}

// Allocates a 0x28-byte object through gt_libc_malloc and copies the 0x20-byte record at a2 into it (the shared handle at
// record+8 gets one more reference, word-by-word and the flags at +0x1C / +0xC), then ListNode_hook(object, a1) and returns the object.
GT_FUNCTION(0x08BBE958u, create_and_insert_node, Word, (Game &game, Ptr<Object_089613A8>, Ptr<Object_089613A8> out_arg, Ptr<Object_08BBE958_2> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BBE958_result> object = static_cast<u32>(gt_libc_malloc(game, 0x28u));
    const Ptr<Object_08BBE958_slot> slot = address_of(object->slot);
    if (slot != 0u) {
        copy_construct_string(game, address_of(slot->string), address_of(source->string));
        object->slot.string.end = source->string.end;
        const Ptr<Object_08BBE958_shared> shared = source->string.capacity;
        object->slot.string.capacity = shared;
        if (shared != 0u) shared->reference_count += 1u;
        put16(game, slot + 0x1Cu, u16_at(game, source + 0x1Cu));
        put8(game, slot + 0xCu, u8_at(game, source + 0xCu));
        slot->string.f10 = source->string.f10;
        slot->string.f14 = source->string.f14;
        slot->string.f18 = source->string.f18;
    }
    ListNode_hook(game, pointer_cast<Object_089613A8>(object), out_arg);
    return object;
}

GT_FUNCTION(0x08BBEA18u, prune_unused_entries, Void, (Game &game, Ptr<Object_08BBEA18> sentinel)) {
    constexpr u32 kEmptyText = data_shared_empty_cell;
    GT_FRAME(0x50u);

    Ptr<Object_08BBEA18> node = sentinel->next;
    if (node == sentinel) return;
    for (;;) {
        const Ptr<Object_08BBEA18> next = node->next;
        const bool keep = node->enabled != 0u ||
                          (node->slot.previous_value != 0u && word(game, node->slot.previous_value + 4u) != 0u);
        if (keep) {
            if (next == sentinel) return;
            node = next;
            continue;
        }
        (void)func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
        // Destroy the node's elements.
        Ptr<Object_08BBD5F8> element = node->list.head;
        Ptr<Object_08BBD5F8> previous = 0u;
        while (element != 0u) {
            const Ptr<Object_08BBD5F8> following = element->next;
            put(game, frame.at(4u), element);
            put(game, frame.at(8u), previous);
            (void)unlink_list_node(game, address_of(node->list), frame.at(4u));
            call_pointer(game, element->method_table->f4, {element});
            previous = element;
            element = following;
        }
        // Drop the owner's use count; the last user makes the owner run its virtual slot 0xC.
        const Ptr<Object_08BBEA18_owner> owner = node->slot.previous_value;
        if (owner != 0u) {
            const u32 before = owner->count;
            owner->count = before - 1u;
            // a1 still holds the use count the ll read (1) when the owner's virtual runs.
            if (before == 1u) (void)call_pointer(game, owner->f0->fC, {owner, before});
        }
        const Ptr<Object_08838DA8_1> text = node->name;
        const u32 rep = text - 0xCu;
        if (rep != kEmptyText) {
            const s32 count = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) (void)free_memory_3(game, rep);
        }
        (void)gt_libc_free(game, node);
        if (next == sentinel) return;
        node = next;
    }
}

// 0x08BBECF0: copy assignment of the vector of 16-byte elements at a0 from the one at a1 (itself: nothing to do). When the
// destination has fewer slots than the source (+8 - +0 against the source's +4 - +0) a buffer of exactly the source's size is
// allocated (0x08B35DA0) and the whole source range copy-constructed into it (0x08BBEC68); the old range is then destroyed
// (0x08BBEBE4) and freed (0x08B35254) and +0 / +4 / +8 become the new buffer and its two ends. Otherwise the elements the
// destination already holds are assigned one by one: when it holds fewer than the source the rest is copy-constructed at the old
// end (0x08BBEC68), otherwise the extra ones are destroyed (0x08BBE6F0). Either way end = begin + 16 * source count, and v0 = a0.
GT_FUNCTION(0x08BBECF0u, assign_vector_3, Void, (Game &game, Ptr<Object_088B0AA0> self, Ptr<Object_088B0AA0> source)) {
    GT_FRAME(0x30u);
    if (source == self) {
        return;
    }
    const Ptr<Object_088B0AA0> first = pointer_cast<Object_088B0AA0>(source->f0);
    const Ptr<Object_088B0AA0> last = source->end;
    const u32 count = static_cast<u32>(static_cast<s32>((last - first)) >> 4);
    const Ptr<Object_088B0AA0> begin = pointer_cast<Object_088B0AA0>(self->f0);
    if (static_cast<u32>(static_cast<s32>((self->capacity - begin)) >> 4) < count) {
        u32 bytes = 0u;
        Ptr<Object_088B0AA0> buffer = 0u;
        if (count != 0u) {
            bytes = count << 4;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        copy_construct_records_to(game, first, last, buffer);
        destroy_record_range_3(game, self->f0, self->end);
        const Ptr<Object_088B0AA0> previous = pointer_cast<Object_088B0AA0>(self->f0);
        if (previous != 0u) gt_libc_free(game, previous);
        self->capacity = buffer + bytes;
        self->f0 = pointer_cast<Object_08838DA8_1>(buffer);
        self->end = buffer + bytes;
    } else {
        const u32 held = static_cast<u32>(static_cast<s32>((self->end - begin)) >> 4);
        u32 destination = begin;
        u32 from = first;
        if (held < count) {
            for (s32 index = 0; index < static_cast<s32>(held); ++index) {
                {
                    assign_shared_string(game, destination, from);
                    put(game, destination + 0x4u, word(game, from + 0x4u));
                    put(game, destination + 0x8u, word(game, from + 0x8u));
                    put(game, destination + 0xCu, word(game, from + 0xCu));
                }
                destination += 0x10u;
                from += 0x10u;
            }
            const Ptr<Object_088B0AA0> end = self->end;
            const u32 offset = (end - self->f0) & 0xFFFFFFF0u;
            copy_construct_records_to(game, source->f0 + offset, source->end, end);
        } else {
            for (s32 index = 0; index < static_cast<s32>(count); ++index) {
                {
                    assign_shared_string(game, destination, from);
                    put(game, destination + 0x4u, word(game, from + 0x4u));
                    put(game, destination + 0x8u, word(game, from + 0x8u));
                    put(game, destination + 0xCu, word(game, from + 0xCu));
                }
                destination += 0x10u;
                from += 0x10u;
            }
            destroy_record_range_2(game, destination, self->end);
        }
        self->end = self->f0 + (count << 4);
    }
}

// insert_record_copies(vector, position, count, value): the libstdc++ vector::_M_fill_insert for 16-byte elements {string, word,
// word, word} (vector = {begin, end, capacity}). Inserts count copies of *value at position; in place when there is room,
// otherwise in a new block of size + max(size, count) elements.
GT_FUNCTION(0x08BBF0D0u, insert_record_copies, Void, (Game &game, Ptr<Object_08BBE774> vector, Ptr<Object_088B0AA0> position, u32 count, Ptr<Object_08BBE850_2> value)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_20, 0x20u);
    local_20 = count;
    if (count == 0u) return;
    if (static_cast<u32>(signed_of(vector->capacity - vector->end) >> 4) >= count) {
        const u32 copy = frame.at(0xCu);
        copy_construct_string(game, copy, address_of(value->string));
        const Ptr<Object_088B0AA0> end = vector->end;
        const u32 wanted = word(game, frame.at(0x20u));
        u32 after = static_cast<u32>(signed_of(end - position) >> 4);
        put(game, frame.at(0x10u), value->string.end);
        put(game, frame.at(0x14u), value->string.capacity);
        put(game, frame.at(0x18u), value->string.fC);
        if (wanted < after) {
            copy_construct_string_records(game, end - wanted * 16u, end, end);
            const u32 added = word(game, frame.at(0x20u));
            u32 source = end - added * 16u;
            after = static_cast<u32>(signed_of(source - position) >> 4);
            vector->end = vector->end + added * 16u;
            if (signed_of(after) > 0) {
                u32 target = end;
                for (u32 moved = 0u; moved != after; ++moved) {
                    target -= 0x10u;
                    source -= 0x10u;
                    assign_shared_string(game, target, source);
                    const u32 first_word = word(game, source + 4u);
                    const u32 second_word = word(game, source + 8u);
                    const u32 third_word = word(game, source + 0xCu);
                    put(game, target + 4u, first_word);
                    put(game, target + 8u, second_word);
                    put(game, target + 0xCu, third_word);
                }
            }
            const u32 gap = signed_of(after) > 0 ? word(game, frame.at(0x20u)) : added;
            fill_string_record_range(game, position, position + gap * 16u, copy);
        } else {
            construct_count_record_copies(game, end, wanted - after, copy);
            const Ptr<Object_088B0AA0> moved_end = vector->end + (word(game, frame.at(0x20u)) - after) * 16u;
            vector->end = moved_end;
            copy_construct_record_range_2(game, position, end, moved_end);
            vector->end = vector->end + after * 16u;
            fill_string_record_range(game, position, end, copy);
        }
        const u32 text = word(game, copy);
        const u32 rep = text - 0xCu;
        if (rep == data_shared_empty_cell) return;
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
        free_memory_3(game, rep);
        return;
    }
    const u32 size = static_cast<u32>(signed_of(vector->end - vector->begin) >> 4);
    put(game, frame.at(8u), size);
    if (0x0FFFFFFFu - size < count) throw_length_error(game, text_08CA0DC4);
    const u32 bigger = word(game, frame.at(size < count ? 0x20u : 8u));
    const u32 grown = size + bigger;
    const bool overflow = grown < size;
    const u32 bytes = overflow ? 0xFFFFFFF0u : grown << 4;
    Ptr<Object_088B0AA0> block = 0u;
    if (overflow || grown != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_088B0AA0> middle = copy_construct_record_range(game, vector->begin, position, block);
    construct_string_record_copies(game, middle, local_20, value);
    const Ptr<Object_088B0AA0> finish = copy_construct_record_range(game, position, vector->end, middle + local_20 * 16u);
    destroy_record_range_3(game, vector->begin, vector->end);
    const Ptr<Object_088B0AA0> begin = vector->begin;
    if (begin != 0u) gt_libc_free(game, begin);
    vector->capacity = block + bytes;
    vector->end = finish;
    vector->begin = block;
}

// Vector erase of [from, to) for 0x14-byte elements: moves the tail down, destroys the leftovers, shrinks the end.
GT_FUNCTION(0x08BBF46Cu, erase_twenty_byte_record_range, Void, (Game &game, Ptr<Object_08BBF46C> self, Ptr<Object_088B0AA0> from, u32 to)) {
    GT_FRAME(0x40u);

    const s32 quarter = static_cast<s32>(self->end - to) >> 2;
    const u32 count = static_cast<u32>(quarter) * 0xCCCCCCCDu;
    u32 destination = from;
    if (static_cast<s32>(count) > 0) {
        u32 source = to;
        for (u32 index = 0u; index != count; ++index) {
            assign_shared_string(game, destination, source);
            assign_vector_3(game, destination + 4u, source + 4u);
            const u32 last = word(game, source + 0x10u);
            put(game, destination + 0x10u, last);
            source += 0x14u;
            destination += 0x14u;
        }
    }
    destroy_named_list_range(game, destination, self->end);
    const u32 end = self->end - ((to - from) & ~3u);
    self->end = pointer_cast<Object_088B0AA0>(Ptr<Object_08BBEED0>(end));
}

// 0x08BBF7E8 (a0 = source begin, a1 = source end, a2 = destination): copy-constructs every 0x14-byte element of the
// source range into the destination, cloning the 16-byte sub-vector at +4..+0xF; v0 = the destination end.
GT_FUNCTION(0x08BBF7E8u, copy_construct_twenty_byte_range, Void, (Game &game, u32 in, Ptr<Object_088B0AA0> end, u32 out)) {
    GT_FRAME(0x30u);
    while (in != end) {
        const Ptr<Object_08BBF7E8_slot> slot = out + 4u;
        if (out != 0u) {
            copy_construct_string(game, out, in);
            const u32 source_begin = word(game, in + 4u);
            const u32 source_end = word(game, in + 8u);
            put(game, out + 4u, 0u);
            Ptr<Object_088B0AA0> allocated = 0u;
            s32 size = static_cast<s32>(source_end - source_begin) >> 4;
            slot->f4 = 0u;
            slot->f8 = 0u;
            if (size != 0) {
                allocated = static_cast<u32>(gt_libc_malloc(game, static_cast<u32>(size) << 4));
            }
            slot->f4 = allocated;
            const u32 capacity_end = allocated + (static_cast<u32>(size) << 4);
            slot->f0 = allocated;
            // The range is read again, and the capacity end is stored before the copy (delay slot 0x08BBF888).
            const Ptr<Object_088B0AA0> from = word(game, in + 4u);
            const u32 to = word(game, in + 8u);
            slot->f8 = capacity_end;
            const Ptr<Object_088B0AA0> copied = copy_construct_records_to(game, from, to, allocated);
            slot->f4 = copied;
            put(game, out + 0x10u, word(game, in + 0x10u));
        }
        in += 0x14u;
        out += 0x14u;
    }
}

// 0x08BBF9B8 (a0 = first source record, a1 = one past the last, a2 = destination): copies the 0x14-byte records with
// 0x08B9432C; after each, the destination's inner vector (+4: the word at +4 comes from the source's +4) is cleared, given
// (count << 4) bytes from 0x08B35DA0 where the count is the source's (end - begin)/0x10, filled with the source's range by
// 0x08BBEC68 and the record's +0x10 word copied. v0 = the destination past the last copied record.
GT_FUNCTION(0x08BBF9B8u, uninitialized_copy_records_3, Void, (Game &game, u32 begin, Ptr<Object_088B0AA0> end, u32 destination)) {
    GT_FRAME(0x30u);
    if (begin == end) {
        return;
    }
    u32 source = begin;
    while (source != end) {
        const u32 next_source = source + 0x14u;
        if (destination != 0u) {
            const Ptr<Object_08BBF9B8_vector> vector = destination + 4u;
            copy_construct_string(game, destination, pointer_cast<Object_088B0AA0>(Ptr<Object_08BBEED0>(source)));
            const u32 count = static_cast<u32>(static_cast<s32>((word(game, source + 8u) - word(game, source + 4u))) >> 4);
            put(game, destination + 4u, 0u);
            vector->f4 = 0u;
            vector->f8 = 0u;
            Ptr<Object_088B0AA0> buffer = 0u;
            u32 capacity_end = 0u;
            if (count != 0u) {
                buffer = static_cast<u32>(gt_libc_malloc(game, count << 4));
                capacity_end = buffer + (count << 4);
            }
            vector->f4 = buffer;
            vector->buffer = buffer;
            vector->f8 = capacity_end;
            const u32 finish =
                copy_construct_records_to(game, word(game, source + 4u), word(game, source + 8u), buffer);
            vector->f4 = finish;
            put(game, destination + 0x10u, word(game, source + 0x10u));
        }
        source = next_source;
        destination += 0x14u;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08BBFAAC(vector, position, count, value): the libstdc++ vector<20-byte element>::insert(position, count, value)
// for the element {string pointer +0, inner vector of 16-byte records at +4 (begin, end, capacity), word +0x10}.
// Nothing when count == 0 (v0 is left as it came in).
// With room: the value is copied to the frame element at sp + 0x10 (string by 0x08B9432C, inner vector duplicated
// through 0x08B35DA0 / 0x08BBEC68, word at +0x20), the elements after the position move up by count
// (0x08BBF7E8 for the tail, then string 0x08B957D8 + inner-vector 0x08BBECF0 assignments plus the word, backwards)
// or, when fewer follow, 0x08BBF8CC / 0x08BBF9B8; 0x08BBEED0 fills the gap; the frame element's inner vector is
// destroyed (0x08BBEBE4) and freed (0x08B35254) and its string released (0x08B60804, then 0x08B93554 unless it is
// the empty rep 0x08D75298). v0 = 0x08D75298, or the release's result when the string is not the empty rep.
// Full: size + max(size, count) elements (beyond 0x0CCCCCCC = 0x08B5ADDC(0x08CA0DC4); 0x08B35DA0 allocates),
// 0x08BBF640 / 0x08BBF554 / 0x08BBF640 build the new range, 0x08BBF734 destroys the old one, 0x08B35254 frees it
// (a0 = block) and begin / end / capacity are updated; v0 = the new capacity.
// The /20 and /5 steps are the compiler's multiply: (bytes >> 2) is a multiple of 5, so the low word of
// (n * 0xCCCCCCCD) is n / 5.
GT_FUNCTION(0x08BBFAACu, insert_twenty_byte_elements, Void, (Game &game, Ptr<Object_08BBF46C> vector, u32 position, u32 count, Ptr<Object_08BBF554_2> value)) {
    constexpr u32 kDivideByFive = 0xCCCCCCCDu;
    constexpr u32 kEmptyStringRep = data_shared_empty_cell;
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 element = frame.at(0x10u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    const Ptr<Object_088B0AA0> current_end = vector->end;
    const u32 room = static_cast<u32>(signed_of(vector->capacity - current_end) >> 2) * kDivideByFive;
    if (room < count) {
        // No room: reallocate into size + max(size, count) elements and rebuild the three ranges.
        const Ptr<Object_088B0AA0> begin = vector->begin;
        const u32 size = static_cast<u32>(signed_of(current_end - begin) >> 2) * kDivideByFive;
        local_C = size;
        if (0x0CCCCCCCu - size < count) throw_length_error(game, text_08CA0DC4);
        const u32 grow = size < count ? count : size;
        const u32 total = size + grow;
        u32 bytes = 0xFFFFFFF0u;
        Ptr<Object_088B0AA0> block = 0u;
        if (!(total < size)) {
            bytes = total * 20u;
            if (total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
        } else {
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        const Ptr<Object_088B0AA0> front = copy_construct_named_records(game, vector->begin, position, block);
        construct_vector_copies(game, front, count, value);
        const Ptr<Object_088B0AA0> back = copy_construct_named_records(game, position, vector->end, front + count * 20u);
        destroy_named_list_range_2(game, pointer_cast<Object_08BBF734>(vector->begin), vector->end);
        const Ptr<Object_088B0AA0> old_block = vector->begin;
        if (old_block != 0u) gt_libc_free(game, old_block);
        vector->capacity = block + bytes;
        vector->end = back;
        vector->begin = block;
        return;
    }
    // Room: build the element to insert in the frame, then move / fill.
    copy_construct_string(game, element, address_of(value->string));
    const Ptr<Object_08BBFAAC_inner> inner = value + 4u;
    const Ptr<Object_088B0AA0> source_begin = inner->begin;
    const u32 source_end = inner->end;
    u32 record_bytes = 0u;
    Ptr<Object_088B0AA0> records_block = 0u;
    put(game, frame.at(0x14u), 0u);
    const u32 records = static_cast<u32>(signed_of(source_end - source_begin) >> 4);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    if (records != 0u) {
        record_bytes = records << 4;
        records_block = static_cast<u32>(gt_libc_malloc(game, record_bytes));
    }
    put(game, frame.at(0x14u), records_block);
    put(game, frame.at(0x18u), records_block);
    put(game, frame.at(0x1Cu), records_block + record_bytes);
    const u32 copied = copy_construct_records_to(game, inner->begin, inner->end, records_block);
    const Ptr<Object_088B0AA0> tail_end = vector->end;
    const u32 quarters = static_cast<u32>(signed_of(tail_end - position) >> 2);  // 5 * the elements before position
    const u32 before = quarters * kDivideByFive;                                   // the elements before position
    put(game, frame.at(0x20u), value->string.f10);
    put(game, frame.at(0x18u), copied);
    if (count < before) {
        const u32 shift = count * 20u;
        const Ptr<Object_088B0AA0> moved_end = tail_end - shift;
        copy_construct_twenty_byte_range(game, moved_end, tail_end, tail_end);
        vector->end = vector->end + shift;
        const u32 middle = static_cast<u32>(signed_of(moved_end - position) >> 2) * kDivideByFive;
        if (signed_of(middle) > 0) {
            u32 destination = tail_end;
            u32 source = moved_end;
            for (u32 index = 0u; index != middle; ++index) {
                destination -= 0x14u;
                source -= 0x14u;
                assign_shared_string(game, destination, source);
                assign_vector_3(game, destination + 4u, source + 4u);
                put(game, destination + 0x10u, word(game, source + 0x10u));
            }
        }
        fill_twenty_byte_record_range(game, position, position + shift, element);
    } else {
        construct_twenty_byte_copies(game, tail_end, count - before, element);
        const Ptr<Object_088B0AA0> new_end = vector->end + (count - before) * 20u;
        vector->end = new_end;
        uninitialized_copy_records_3(game, position, tail_end, new_end);
        vector->end = vector->end + (quarters << 2);
        fill_twenty_byte_record_range(game, position, tail_end, element);
    }
    destroy_record_range_3(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
    if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
    const u32 text = word(game, element);
    if (text - 0xCu != kEmptyStringRep) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, text - 0xCu);
    }
}

// 0x08B2E2B8: j platform::delay_thread; nop  (platform::delay_thread is a `.sceStub.text` entry: ThreadManForUser import
// 0xCEADEB47, `sceKernelDelayThread` in `recomp/generated/generated_registry.cpp`; the tail call hands the host HLE
// implementation the caller's self unchanged, as the original does)
// 0x08B2EFF0: j 0x08B599E0; addiu self, zero, 0x1
// 0x08B3027C: j 0x08B301C4; nop
// 0x08B35444: j platform::total_free_mem_size; nop  (platform::total_free_mem_size is a `.sceStub.text` entry: SysMemUserForUser import 0xF919F628;
// self-a3 go to the host HLE implementation unchanged)
// 0x08BBFF7C: j 0x08BBFE68; addiu self, self, 0x98
GT_FUNCTION(0x08BBFF7Cu, func_08BBFF7C, Word, (Game &game, Ptr<Object_08BBD3B4> self, Ptr<Object_08BBEA18> object)) {
    return destroy_and_free_entry(game, self + 0x98u, object);
}

} // namespace gt::game
