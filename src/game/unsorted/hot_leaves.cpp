// The address of one of the big records (0xB60 bytes each), which the race asks for very often.

#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CE6.hpp"

namespace gt::game {

// The record `index` of the table.
GT_FUNCTION(0x088CB360u, func_088CB360, Word, (Game &, u32 index)) {
    return data_static_block_base_table + index * 0xB60u;
}

} // namespace gt::game
