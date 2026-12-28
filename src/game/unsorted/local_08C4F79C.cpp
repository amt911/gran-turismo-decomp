// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct VecAssign {
    u32 bytes;
    u32 shift;
    u32 copy;
    u32 destroy;
    u32 destroy_tail;
};

u32 vector_assign(Game &game, u32 self, u32 other, const VecAssign &k) {
    Frame frame(game, 0x30u);
    if (other == self) return self;
    // count elements from `from` to `to`, in the asm's order (2 bytes: low then high; 8 bytes: both words read, then stored).
    auto assign = [&](u32 from, u32 to, u32 count) {
        for (u32 i = 0u; i < count; ++i, from += k.bytes, to += k.bytes) {
            if (k.bytes == 2u) {
                put8(game, to + 0x0u, u8_at(game, from + 0x0u));
                put8(game, to + 0x1u, u8_at(game, from + 0x1u));
            } else {
                const u32 lo = word(game, from + 0x0u);
                const u32 hi = word(game, from + 0x4u);
                put(game, to + 0x0u, lo);
                put(game, to + 0x4u, hi);
            }
        }
        return to;
    };
    u32 begin = word(game, other + 0x0u);
    u32 end = word(game, other + 0x4u);
    const u32 count = static_cast<u32>(static_cast<s32>((end - begin)) >> (k.shift));
    u32 grown;
    if (static_cast<u32>(static_cast<s32>((word(game, self + 0x8u) - word(game, self + 0x0u))) >> (k.shift)) < count) {
        const u32 bytes = count == 0u ? 0u : count << k.shift;
        const u32 storage = count == 0u ? 0u : static_cast<u32>(gt_libc_malloc(game, bytes));
        call_address(game, k.copy, {begin, end, storage, frame.at(0u)});
        call_address(game, k.destroy, {word(game, self + 0x0u), word(game, self + 0x4u), frame.at(0x3u)});
        const u32 old = word(game, self + 0x0u);
        if (old != 0u) gt_libc_free(game, old);
        put(game, self + 0x8u, storage + bytes);
        put(game, self + 0x0u, storage);
        grown = bytes;
    } else {
        const u32 first = word(game, self + 0x0u);
        const u32 last = word(game, self + 0x4u);
        const u32 size = static_cast<u32>(static_cast<s32>((last - first)) >> (k.shift));
        if (!(size < count)) {
            const u32 stop = static_cast<s32>(count) > 0 ? assign(begin, first, count) : first;
            call_address(game, k.destroy_tail, {stop, word(game, self + 0x4u), frame.at(0x2u)});
        } else {
            if (static_cast<s32>(size) > 0) {
                assign(begin, first, size);
                begin = word(game, other + 0x0u);
                end = word(game, other + 0x4u);
            }
            const u32 now_first = word(game, self + 0x0u);
            const u32 now_last = word(game, self + 0x4u);
            call_address(game, k.copy, {begin + ((now_last - now_first) & ~(k.bytes - 1u)), end, now_last, frame.at(0x1u)});
        }
        grown = count << k.shift;
    }
    put(game, self + 0x4u, word(game, self + 0x0u) + grown);
    return self;
}

} // namespace

GT_FUNCTION(0x08C4F79Cu, func_08C4F79C, Word, (Game &game, Ptr<Object_08C4F79C> self, Ptr<Object_08C4F79C_1> other)) {
    return vector_assign(game, self, other, VecAssign{8u, 3u, 0x08C4F134u, 0x08C4F124u, 0x08C4F16Cu});
}

} // namespace gt::game
