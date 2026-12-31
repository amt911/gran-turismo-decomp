// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24);
}

} // namespace

// 0x08890A1C: looks up a word-swapped field through the table at +0xDC of the record `self` holds; the result is that value
// plus (minor_index << 4). The branches add the object's own word at +0 when the record's first table entry is zero.
GT_FUNCTION(0x08890A1Cu, get_entry_item_address, Word, (Game &game, Ptr<u32> self, u32 major_index, u32 minor_index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08890A1C_r> record = func_0888F548(game, pointer_cast<Object_0888F53C>(self));
    const u32 first_marker = bswap32(record->first_marker);
    const Ptr<Object_08890A1C_a2v> table = (first_marker == 0u) ? bswap32(record->table) + *self
                                  : bswap32(record->table);
    const Ptr<Object_08890A1C_a2v> entry = table + (major_index << 5);
    const u32 second_marker = bswap32(record->first_marker);
    const u32 start = (second_marker == 0u) ? bswap32(entry->offset) + *self
                                  : bswap32(entry->offset);
    return start + (minor_index << 4);
}

} // namespace gt::game
