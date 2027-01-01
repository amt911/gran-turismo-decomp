// Functions that share the helpers of this file.
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_element_head(Game &game, u32 target, u32 source) {
    const u32 first = word(game, source + 4u);
    const u32 second = word(game, source + 8u);
    float values[5];
    for (u32 index = 0u; index < 5u; ++index) values[index] = float_at(game, source + 0xCu + 4u * index);
    put(game, target + 4u, first);
    put(game, target + 8u, second);
    for (u32 index = 0u; index < 5u; ++index) put_float(game, target + 0xCu + 4u * index, values[index]);
}

} // namespace

// 0x08C11600 (self = a0, position = a1, value = a2): the libstdc++ vector<0x60-byte element>::insert of a copy of
// *value before `position`. With room left the last element is constructed again at the end, a temporary element is
// built from *value in the frame, the elements after `position` are moved one slot up (Vector4_assign for the parts),
// the temporary is assigned into *position and destroyed (func_089D6684). Without room the length check reports through
// throw_length_error(0x08CA8F14) at the maximum size, allocate_memory allocates 1 / twice the size / the overflow marker
// elements' bytes, copy_lagging_60byte_record_range copies the prefix (the answer is where the new element goes, constructed from *value)
// and the suffix, destroy_96_byte_elements destroys the old range and free_memory frees it. v0 is the last callee's.
GT_FUNCTION(0x08C11600u, insert_96_byte_element_copy, Void, (Game &game, Ptr<Object_08BE6244> self, Ptr<Object_08BE7730> position, Ptr<Object_08BE7730> value)) {
    GT_FRAME(0xB0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const Ptr<Object_089D76A8> temporary = at(0x10u);
    if (self->end != self->capacity) {
        const Ptr<Object_089D76A8> end = pointer_cast<Object_089D76A8>(self->end);
        if (end != 0u) {
                           Ptr<Object_08C11600_source> source = end - 0x60u;
                           copy_element_head(game, end, source);
                           end->element[0u].f0 = methods_08CCFF88;
                           copy_vec4_over_default_2(game, end + 0x20u, source + 0x20u);
                           end->element[0u].f30 = source->f30;
                           copy_vec4_over_default_2(game, end + 0x40u, source + 0x40u);
                           end->element[0u].f50 = source->f50;
                       }
        self->end = (end != 0u ? u32(self->end) : 0u) + 0x60u;
        {
            copy_element_head(game, temporary, value);
            temporary->element[0u].f0 = methods_08CCFF88;
            copy_vec4_over_default_2(game, temporary + 0x20u, value + 0x20u);
            temporary->element[0u].f30 = value->f30;
            copy_vec4_over_default_2(game, temporary + 0x40u, value + 0x40u);
            temporary->element[0u].f50 = value->last;
        }
        const Ptr<Object_089D76A8> grown = pointer_cast<Object_089D76A8>(self->end);
        // The elements from `position` up to the one before the constructed copy move up one slot: the original's
        // (grown - 0xC0 - position) / 0x60.
        const s32 moved = static_cast<s32>(static_cast<u32>(static_cast<s32>((grown - 0xC0u - position)) >> 5) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 to = grown - 0x60u;
            u32 from = grown - 0xC0u - 0x60u;
            for (s32 done = 0; done != moved; ++done) {
                to -= 0x60u;
                {
                    copy_element_head(game, to, from);
                    if (to + 0x20u != from + 0x20u) {
                        Vector4_assign(game, to + 0x20u, from + 0x20u);
                        Ptr<Object_08C11600_to>(to)->f30 = Ptr<Object_08C11600_from>(from)->f30;
                    }
                    if (to + 0x40u != from + 0x40u) {
                        Vector4_assign(game, to + 0x40u, from + 0x40u);
                        Ptr<Object_08C11600_to>(to)->f50 = Ptr<Object_08C11600_from>(from)->f50;
                    }
                }
                from -= 0x60u;
            }
        }
        {
            copy_element_head(game, position, temporary);
            if (position + 0x20u != temporary + 0x20u) {
                Vector4_assign(game, position + 0x20u, temporary + 0x20u);
                position->f30 = temporary->element[0u].f30;
            }
            if (position + 0x40u != temporary + 0x40u) {
                Vector4_assign(game, position + 0x40u, temporary + 0x40u);
                position->last = temporary->element[0u].f50;
            }
        }
        temporary->element[0u].f0 = methods_08CCFF88;
        func_089D6684(game, address_of(temporary->element[0u].f0));
        return;
    }
    const Ptr<Object_08BE59D4> begin = pointer_cast<Object_08BE59D4>(self->begin);
    const Ptr<Object_089D76A8> end = pointer_cast<Object_089D76A8>(self->end);
    const s32 size = static_cast<s32>(static_cast<u32>(static_cast<s32>((end - begin)) >> 5) * 0xAAAAAAABu);
    if (size == 0x02AAAAAA) (void)throw_length_error(game, text_08CA8F14);
    const u32 grown = size == 0 ? 1u : static_cast<u32>(size) << 1;
    const u32 bytes = grown < static_cast<u32>(size) ? 0xFFFFFFC0u : (grown << 7) - (grown << 5);
    put(game, at(0x70u), bytes);
    const Ptr<Object_08BE59D4> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_089D76A8> fresh = copy_lagging_60byte_record_range(game, self->begin, position, pointer_cast<Object_089D76A8>(block));
    if (fresh != 0u) {
                         copy_element_head(game, fresh, value);
                         fresh->element[0u].f0 = methods_08CCFF88;
                         copy_vec4_over_default_2(game, fresh + 0x20u, value + 0x20u);
                         fresh->element[0u].f30 = value->f30;
                         copy_vec4_over_default_2(game, fresh + 0x40u, value + 0x40u);
                         fresh->element[0u].f50 = value->last;
                     }
    // The new end is where the second copy stopped, not what the destructor loop leaves in v0.
    const Ptr<Object_089D76A8> new_end = copy_lagging_60byte_record_range(game, position, self->end, fresh + 0x60u);
    destroy_96_byte_elements(game, self->begin, self->end, at(0u));
    const Ptr<Object_08BE59D4> old = pointer_cast<Object_08BE59D4>(self->begin);
    if (old != 0u) (void)free_memory(game, old);
    self->end = pointer_cast<Object_08BE7730_1>(new_end);
    const Ptr<Object_08C10EE8_2> capacity_end = block + word(game, at(0x70u));
    self->capacity = capacity_end;
    self->begin = pointer_cast<Object_08BE7730>(block);
}

} // namespace gt::game
