// Structured rewrites of functions from 08AFB360 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFB360 {

using namespace gt::game::structured;

namespace {

// v1 as the last call left it.
static u32 high_result(const AllegrexContext &ctx) { return given_high(ctx); }

} // namespace

} // namespace st_08AFB360
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFB360;

// Initializes the object at a0: its first word is the table 0x08CD7798, the words +4..+0x20 are cleared and +0x24 is 1.0f.
// v0 = the table address.
GT_FUNCTION(0x08AFB360u, Class_08CD7798_construct_2, Void, (Game &game, Ptr<Object_08AFB068> object)) {
    object->method_table = methods_08CD7798;
    object->f24 = 1.0f;
    for (u32 offset = 4u; offset < 0x24u; offset += 4u) put(game, object + offset, 0u);
}

// Tail call to 0x08AFBD44 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08AFBD74u, func_08AFBD74, Word, (Game &game)) {
    return reset_state_on_request(game, 1u, 0xFFFFu);
}

// True when the word at self is 0x53584453 (0xACB7BBAD negated) or 0x73484453 (0x8CB7BBAD negated).
GT_FUNCTION(0x08AFC970u, has_known_tag, Word, (Game &game, Ptr<Object_08AFC970> self)) {
    const u32 tag = self->tag;
    const u32 first = (tag + 0xACB7BBADu) == 0u ? 1u : 0u;
    const u32 second = (tag + 0x8CB7BBADu) == 0u ? 1u : 0u;
    return first | second;
}

} // namespace gt::game

