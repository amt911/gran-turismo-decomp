// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Vector assignment `self = other` (begin +0, end +4, capacity end +8) of elements of (1 << shift) bytes; returns self.
// assign copies one live element, uninit_copy constructs a range, destroy_range and destroy_tail destroy one.
template <typename Assign, typename Copy, typename Destroy, typename Tail>
u32 vector_assign(Game &game, u32 self, u32 other, unsigned shift, Assign assign, Copy uninit_copy, Destroy destroy_range, Tail destroy_tail) {
    GT_FRAME(0x30u);
    if (other == self) return self;
    const u32 step = 1u << shift;
    u32 source = word(game, other);
    u32 source_end = word(game, other + 4u);
    const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - word(game, self)) >> shift);
    const u32 count = static_cast<u32>(signed_of(source_end - source) >> shift);
    u32 bytes;
    if (capacity < count) {
        bytes = count << shift;
        const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
        uninit_copy(game, source, source_end, block);
        destroy_range(game, word(game, self), word(game, self + 4u));
        const u32 old = word(game, self);
        if (old != 0u) gt_libc_free(game, old);
        put(game, self + 8u, block + bytes);
        put(game, self, block);
    } else {
        u32 end = word(game, self + 4u);
        u32 begin = word(game, self);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> shift);
        u32 target = begin;
        if (!(size < count)) {
            if (signed_of(count) > 0) {
                for (u32 index = 0u; index != count; ++index) {
                    assign(game, target, source);
                    source += step;
                    target += step;
                }
                end = word(game, self + 4u);
            }
            destroy_tail(game, target, end);
        } else {
            if (signed_of(size) > 0) {
                for (u32 index = 0u; index != size; ++index) {
                    assign(game, target, source);
                    source += step;
                    target += step;
                }
                source = word(game, other);
                source_end = word(game, other + 4u);
                begin = word(game, self);
                end = word(game, self + 4u);
            }
            const u32 used = (end - begin) & ~(step - 1u);
            uninit_copy(game, source + used, source_end, end);
        }
        bytes = count << shift;
    }
    put(game, self + 4u, word(game, self) + bytes);
    return self;
}

} // namespace

// Vector assignment `self = other` of 32-byte elements.
GT_FUNCTION(0x08C0E654u, assign_element_vector, Void, (Game &game, Ptr<Object_08C0DCF0> self, u32 other)) {
    const auto assign = [](Game &inner, u32 target, u32 source) {
        if (source == target) return;
        Vector4_assign(inner, target, source);
        put(inner, target + 0x10u, word(inner, source + 0x10u));
    };
    vector_assign(game, self, other, 5u, assign, with_words<copy_20_byte_record_range>, func_08BE5888, func_08C0D870);
}

// Vector assignment `self = other` of 16-byte elements.
GT_FUNCTION(0x08C12E58u, assign_vector_4, Word, (Game &game, Ptr<Object_089ACCA0_3> self, u32 other)) {
    return vector_assign(game, self, other, 4u, with_words<assign_element_vector_and_word>, copy_elements_3, with_words<destroy_element_range_2>, with_words<destroy_element_range_3>);
}

} // namespace gt::game
