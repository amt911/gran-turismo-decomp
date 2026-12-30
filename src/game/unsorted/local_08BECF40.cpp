// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct VectorAssignRow {
    unsigned shift;
    u32 inverse;
    u32 element;
    u32 last;
    u32 construct;
    u32 destroy_old;
    u32 destroy_range;
    bool pooled;
};

inline void copy_row_fields(Game &game, u32 dest, u32 source, u32 count, u32 element, u32 last) {
    for (u32 i = 0u; i != count; ++i, dest += element, source += element) {
        for (u32 offset = 4u; offset <= last; offset += 4u) {
            put(game, dest + offset, word(game, source + offset));
        }
    }
}

u32 vector_assign_row(Game &game, u32 self, u32 other, const VectorAssignRow &row) {
    GT_FRAME(0x30u);
    if (other != self) {
        const u32 begin = word(game, self);
        const u32 capacity = word(game, self + 8u);
        const u32 room = static_cast<u32>(signed_of(capacity - begin) >> row.shift) * row.inverse;
        u32 other_end = word(game, other + 4u);
        u32 other_begin = word(game, other);
        const u32 units = static_cast<u32>(signed_of(other_end - other_begin) >> row.shift);
        const u32 count = units * row.inverse;
        u32 used;
        if (room < count) {
            const u32 bytes = units << row.shift;
            const u32 block = row.pooled ? allocate_memory(game, bytes, 4u)
                                         : static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
            if (row.pooled) {
                copy_scalar_interpolator_records(game, other_begin, other_end, block);
                destroy_scalar_interpolator_elements(game, word(game, self), word(game, self + 4u), frame.at(3u));
            } else {
                copy_30byte_record_range(game, other_begin, other_end, block);
                destroy_vector_interpolator_elements(game, word(game, self), word(game, self + 4u), frame.at(3u));
            }
            const u32 old_block = word(game, self);
            if (row.pooled) {
                if (old_block != 0u) free_memory(game, old_block);
            } else if (old_block != 0u) {
                gt_libc_free(game, old_block);
            }
            put(game, self + 8u, block + bytes);
            put(game, self, block);
            used = bytes;
        } else {
            const u32 end = word(game, self + 4u);
            const u32 size = static_cast<u32>(signed_of(end - begin) >> row.shift) * row.inverse;
            if (!(size < count)) {
                if (signed_of(count) > 0) {
                    copy_row_fields(game, begin, other_begin, count, row.element, row.last);
                    if (row.pooled) {
                        destroy_40_byte_elements(game, begin + count * row.element, word(game, self + 4u), frame.at(2u));
                    } else {
                        destroy_48_byte_elements(game, begin + count * row.element, word(game, self + 4u), frame.at(2u));
                    }
                } else {
                    if (row.pooled) {
                        destroy_40_byte_elements(game, begin, end, frame.at(2u));
                    } else {
                        destroy_48_byte_elements(game, begin, end, frame.at(2u));
                    }
                }
            } else {
                if (signed_of(size) > 0) {
                    copy_row_fields(game, begin, other_begin, size, row.element, row.last);
                    other_begin = word(game, other);
                    other_end = word(game, other + 4u);
                }
                const u32 this_begin = word(game, self);
                const u32 this_end = word(game, self + 4u);
                const u32 done_bytes = (this_end - this_begin) & ~((1u << row.shift) - 1u);
                if (row.pooled) {
                    copy_scalar_interpolator_records(game, other_begin + done_bytes, other_end, this_end);
                } else {
                    copy_30byte_record_range(game, other_begin + done_bytes, other_end, this_end);
                }
            }
            used = count * row.element;
        }
        put(game, self + 4u, word(game, self) + used);
    }
    return self;
}

} // namespace

// Reassigns the 0x30-byte row vector at self from other, reallocating with memalign when needed; returns self.
GT_FUNCTION(0x08BECF40u, assign_30byte_vector_from_other, Word, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BE5A78> other)) {
    const VectorAssignRow row{4u, 0xAAAAAAABu, 0x30u, 0x2Cu, 0x08BECEACu, 0x08BE5BC0u, 0x08BE58F0u, false};
    return vector_assign_row(game, self, other, row);
}

// Reassigns the 0x28-byte row vector at self from other, reallocating with the pooled allocator when needed; returns self.
GT_FUNCTION(0x08BF4CF0u, assign_scalar_interpolator_records, Word, (Game &game, Ptr<Object_08BE5A78> self, Ptr<Object_08BE5A78> other)) {
    const VectorAssignRow row{3u, 0xCCCCCCCDu, 0x28u, 0x24u, 0x08BF4C70u, 0x08BE5C0Cu, 0x08BE593Cu, true};
    return vector_assign_row(game, self, other, row);
}

} // namespace gt::game
