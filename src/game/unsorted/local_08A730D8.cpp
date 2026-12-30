// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- "assign the holder's value, or insert it" (4 instances) ----------------------------------------------
// (a0 = the destination, a1 = a pointer to the holder pointer): a null holder assigns 0; else the object is
// compared against the kind `kind_getter` answers (gt_game_isInstanceOf) — of that kind, the holder's value is
// assigned; otherwise `insert` fills a frame value object (the holder's pointer), which is assigned when it is
// non-null. v0 = 1 except when nothing was inserted.
u32 assign_or_insert(Game &game, u32 out, u32 holder_ref, u32 kind_getter, u32 insert) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, holder_ref);
    u32 result = 1u;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
    } else {
        const u32 kind = call_address(game, kind_getter, {out, 0u}).v0;
        if (gt_game_isInstanceOf(game, object, kind) != 0u) {
            gt_core_holder_reset(game, out, word(game, holder_ref));
        } else {
            call_address(game, insert, {address_of(local_0), holder_ref});
            const u32 value = local_0;
            if (value != 0u) {
                gt_core_holder_reset(game, out, value);
            } else {
                result = 0u;
            }
            gt_core_holder_destroy(game, &local_0);
        }
    }
    return result;
}

// A 16-byte-record range move shared by 0x08B89338 and (8-byte records) 0x08C49B00: the record count is
// (end - source) >> shift, the records are copied to `destination` and `at` advances; the tail from `at` to the
// end pointer is handed to `builder` with a frame scratch value; the end pointer shrinks by (source -
// destination) rounded down to the record size, and v0 = the original destination. A zero or negative count
// skips the copy but runs the tail.
void move_record_range(Game &game, u32 self, u32 destination, u32 source, u32 builder, u32 shift, u32 record_bytes, u32 round_mask) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - source) >> shift;
    u32 at = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            for (u32 w = 0; w < record_bytes; w += 4u) put(game, at + w, word(game, from + w));
            at += record_bytes;
            from += record_bytes;
        }
    }
    call_address(game, builder, {at, word(game, self + 4u), frame.at(0u)});
    put(game, self + 4u, word(game, self + 4u) - ((source - destination) & round_mask));
}

} // namespace

GT_FUNCTION(0x08A730D8u, assign_or_insert_2, Word, (Game &game, Ptr<u32> out, u32 holder_ref)) {
    return assign_or_insert(game, out, holder_ref, 0x08A72CC0u, 0x08AA257Cu);
}

GT_FUNCTION(0x08A87C28u, assign_or_insert_entry, Word, (Game &game, Ptr<u32> out, u32 holder_ref)) {
    return assign_or_insert(game, out, holder_ref, 0x08A87690u, 0x08AA22BCu);
}

GT_FUNCTION(0x08AB173Cu, assign_or_insert_3, Word, (Game &game, Ptr<u32> out, u32 holder_ref)) {
    return assign_or_insert(game, out, holder_ref, 0x08AB1304u, 0x08AA25F0u);
}

GT_FUNCTION(0x08B89338u, erase_sixteen_byte_record_range, Void, (Game &game, Ptr<Object_08B89338> self, u32 destination, u32 source)) {
    move_record_range(game, self, destination, source, 0x08B89328u, 4u, 16u, 0xFFFFFFF0u);
}

GT_FUNCTION(0x08C49B00u, erase_eight_byte_range, Void, (Game &game, Ptr<Object_089AFA10_2> self, Ptr<Object_08C49B00_1> destination, Ptr<Object_08C46E38_1> source)) {
    move_record_range(game, self, destination, source, 0x08C470F4u, 3u, 8u, 0xFFFFFFF8u);
}

} // namespace gt::game
