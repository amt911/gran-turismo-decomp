// Functions from 08C68000 on, in address order.
#include "gt/types/08C6.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C6B8ACu, NumGet_do_get_unsigned_short, Word, (Game &game, Ptr<Object_08C59B3C> self, Ptr<Object_08C6B8AC_1> first, Ptr<Object_08C6B8AC_2> second, Ptr<Object_08C6AC7C_3> io, Ptr<Object_08C6AC7C_4> error, Ptr<u16> value)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, first->f0);
    put(game, sp + 0x14u, first->f4);
    put(game, sp + 8u, second->f0);
    put(game, sp + 0xCu, second->f4);
    return static_cast<u32>(extract_unsigned_short(game, self, sp + 0x10u, sp + 8u, io, error, value));
}

} // namespace gt::game
