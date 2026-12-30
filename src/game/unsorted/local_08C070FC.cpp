// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Assigns a vector of elements from `other` into `self`, reallocating or copying as needed.
template <u32 Element, void (*UninitCopy)(Game &, u32, u32, u32), void (*DestroyRange)(Game &, u32, u32),
          void (*DestroyTail)(Game &, u32, u32), bool AssignByCall>
void vector_assign(Game &game, u32 self, u32 other) {
    constexpr u32 kShift = Element == 8u ? 3u : 4u;
    GT_FRAME(0x30u);
    if (other == self) return;
    u32 source = word(game, other);
    u32 source_end = word(game, other + 4u);
    u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - begin) >> kShift);
    u32 count = static_cast<u32>(signed_of(source_end - source) >> kShift);
    const auto assign = [&](u32 destination, u32 from) {
        if constexpr (AssignByCall) {
            (void)Vector4_assign(game, destination, from);
        } else {
            put(game, destination, word(game, from));
            put(game, destination + 4u, word(game, from + 4u));
        }
    };
    u32 bytes;
    if (capacity < count) {
        count <<= kShift;
        const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, count));
        UninitCopy(game, source, source_end, block);
        DestroyRange(game, word(game, self), word(game, self + 4u));
        const u32 old = word(game, self);
        if (old != 0u) gt_libc_free(game, old);
        put(game, self + 8u, block + count);
        put(game, self, block);
        bytes = count;
    } else {
        u32 end = word(game, self + 4u);
        const u32 size = static_cast<u32>(signed_of(end - begin) >> kShift);
        u32 destination = begin;
        if (!(size < count)) {
            if (signed_of(count) > 0) {
                for (u32 index = 0u; index != count; ++index) {
                    assign(destination, source);
                    source += Element;
                    destination += Element;
                }
                end = word(game, self + 4u);
            }
            DestroyTail(game, destination, end);
        } else {
            if (signed_of(size) > 0) {
                for (u32 index = 0u; index != size; ++index) {
                    assign(destination, source);
                    source += Element;
                    destination += Element;
                }
                source = word(game, other);
                source_end = word(game, other + 4u);
                begin = word(game, self);
                end = word(game, self + 4u);
            }
            const u32 used = (end - begin) & ~(Element - 1u);
            UninitCopy(game, source + used, source_end, end);
        }
        bytes = count << kShift;
    }
    put(game, self + 4u, word(game, self) + bytes);
}

} // namespace

// Assigns a vector of 16-byte elements from `other` into `self`.
GT_FUNCTION(0x08C070FCu, assign_vec4_vector, Void, (Game &game, Ptr<u32> self, u32 other)) {
    vector_assign<16u, copy_construct_vec4_range_2, func_08C06684, with_words<func_08C06560>, true>(game, self, other);
}

// Assigns a vector of 8-byte elements from `other` into `self`.
GT_FUNCTION(0x08C07E24u, assign_float_pair_vector, Void, (Game &game, u32 self, u32 other)) {
    vector_assign<8u, with_words<copy_float_pair_range>, func_08BF0BF0, with_words<func_08BF1070>, false>(game, self, other);
}

} // namespace gt::game
