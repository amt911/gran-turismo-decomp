// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Number of 0xC-byte records between two pointers (exact division by 0xC, as the compiler open-coded it).
u32 record_count(u32 begin, u32 end) {
    return static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0xAAAAAAABu;
}
// Resets the holder at +8 of each record of `list` from the array of words at `destination`; the list is read again after each reset.
void assign_records(Game &game, u32 list, u32 begin, u32 end, u32 destination) {
    u32 offset = 0u;
    for (u32 index = 0u; index < record_count(begin, end); ++index) {
        const u32 field = begin + offset + 8u;
        offset += 0xCu;
        if (field != destination) {
            gt_core_holder_reset(game, field, word(game, destination));
            end = word(game, list + 4u);
            begin = word(game, list);
        }
        destination += 4u;
    }
}

} // namespace

// Builds a new 0x34-byte node from the object's member at +8, copies the two record lists of it (at +0x24 and +0x18) into the
// target's arrays, and registers a derived 0x1C-byte holder with the target.
GT_FUNCTION(0x08C23B9Cu, func_08C23B9C, Word, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x50u);
    const u32 owner = word(game, self + 8u);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 node = func_08A5BC20(game, 0x34u, 4u);
    func_08A90D6C(game, node, owner);
    put(game, frame.at(0xCu), node);
    func_08A90470(game, frame.at(0x1Cu), frame.at(0xCu));
    u32 holder = word(game, frame.at(0x1Cu));
    if (holder == 0u) gt_core_null_object_check(game);
    u32 list = holder + 0x24u;
    u32 destination = func_08A6159C(game, target, record_count(word(game, holder + 0x24u), word(game, list + 4u)));
    assign_records(game, list, word(game, holder + 0x24u), word(game, list + 4u), destination);
    holder = word(game, frame.at(0x1Cu));
    if (holder == 0u) gt_core_null_object_check(game);
    list = holder + 0x18u;
    destination = func_08A6159C(game, target, record_count(word(game, holder + 0x18u), word(game, list + 4u)));
    assign_records(game, list, word(game, holder + 0x18u), word(game, list + 4u), destination);
    const u32 total = func_08A61624(game, target);
    holder = word(game, frame.at(0x1Cu));
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A90BF4(game, holder, total);
    func_08A6972C(game, frame.at(0x14u), 0x08CF6FE8u);
    func_08A76AA0(game, frame.at(0x10u));
    func_08A6972C(game, frame.at(0u), frame.at(0x14u));
    func_08A74A4C(game, frame.at(4u), frame.at(0u), frame.at(0x1Cu));
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A80550(game, object, frame.at(0x10u), frame.at(4u));
    put(game, frame.at(8u), object);
    func_08A76AB4(game, frame.at(0x18u), frame.at(8u));
    gt_core_holder_destroy(game, frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    func_08A61584(game, target, frame.at(0x18u));
    gt_core_holder_destroy(game, frame.at(0x18u));
    gt_core_holder_destroy(game, frame.at(0x10u));
    func_08A69D68(game, frame.at(0x14u));
    return gt_core_holder_destroy(game, frame.at(0x1Cu));
}

} // namespace gt::game
