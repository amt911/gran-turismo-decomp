// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684 {

using namespace gt::game::structured;

} // namespace st_08811684
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08811684;

// Builds a call description on the frame (`head` as the first word, type 2 at +4, three bytes at +5..+7, `last` at +8)
// and passes it to 0x08818168 with `self` unchanged.
GT_FUNCTION(0x08818264u, append_run_license_event, Void, (Game &game, Ptr<Object_08818264> self, u32 head, u32 first, u32 second, u32 optional, u32 last)) {
    GT_FRAME(0xB0u);
    put(game, frame.at(0u), head);
    put8(game, frame.at(4u), 2u);
    put8(game, frame.at(5u), first);
    put8(game, frame.at(6u), second);
    put8(game, frame.at(7u), optional);
    put(game, frame.at(8u), last);
    append_record_to_ring(game, pointer_cast<Object_08818168>(self), frame.at(0u));
}

// Builds a call description on the frame (`head` at +0, type 1 at +4, `second` at +5, `low` at +8, the byte `flags` at +0xC,
// `extra` at +0x10), fills +0x14 with 0x08B7C830 of the string the caller left on the stack (0x80) and passes it to 0x08818168.
GT_FUNCTION(0x088183D4u, append_garage_event, Void, (Game &game, Ptr<Object_088183D4> self, u32 head, u32 second, Ptr<Object_088183D4_3>, u32 low, Ptr<Object_088183D4_3>, u32 flags, u32 extra)) {
    Frame frame(game, 0xB0u);
    const Ptr<Object_088183D4_source> source = word(game, frame.at(0xB0u));
    put(game, frame.at(0u), head);
    put8(game, frame.at(4u), 1u);
    put8(game, frame.at(5u), second);
    put(game, frame.at(8u), low);
    put8(game, frame.at(0xCu), flags);
    put(game, frame.at(0x10u), extra);
    libc_strncpy(game, frame.at(0x14u), source->string, 0x80u);
    append_record_to_ring(game, pointer_cast<Object_08818168>(self), frame.at(0u));
}

} // namespace gt::game

