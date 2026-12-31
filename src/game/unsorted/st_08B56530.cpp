// Structured rewrites of functions from 08B56530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B56530 {

using namespace gt::game::structured;

namespace {

// Writes one word into a VFPU scalar register (mtv).
static void move_to_867(AllegrexContext &ctx, u32 bits, u32 scalar) { ctx.set_vfpu_scalar_bits(scalar, bits); }

} // namespace

} // namespace st_08B56530
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B56530;

// Walks the ring of nodes starting at a0, swapping each node's next (+0) and previous (+4) links until it comes back to a0.
GT_FUNCTION(0x08B5C054u, reverse_list, Word, (Game &game, Ptr<Object_08B5C054> head)) {
    Ptr<Object_08B5C054> node = head;
    Ptr<Object_08B5C054> next = 0u;
    do {
        next = node->next;
        const Ptr<Object_08B5C054> previous = node->previous;
        node->previous = next;
        node->next = previous;
        node = next;
    } while (next != head);
    return next;
}

} // namespace gt::game

