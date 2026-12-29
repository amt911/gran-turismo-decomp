// Structured rewrites of functions from 08B56530 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/types/08B5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/commands.hpp"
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
using render::Command;
using render::Pending;
using namespace st_08B56530;

// Sets bit 1 of the graphics state's flag word (0x08D6CE00 + 0x6C, also left in v0) and tail-calls 0x08B56530(0x08D6D0E0, a0).
GT_FUNCTION(0x08B565F8u, func_08B565F8, Void, (Game &game, u32 a0)) {
    const u32 flags = render_state->pending | Pending::Matrices;
    render_state->pending = flags;
    func_08B56530(game, address_of(render_state->matrices), a0);
}

// Dispatches a selector (a1) below 16 on object a0 through the table at 0x08C95674: some entries return a word field or an interior
// address of the object, eight tail-call a handler with a0 = object, any other entry or a selector >= 16 returns 0.
GT_FUNCTION(0x08B56E20u, func_08B56E20, Word, (Game &game, Ptr<render::Matrices> object, u32 selector)) {
    if (selector >= 0x10u) {
        return 0u;
    }
    const u32 entry = methods_08C95674[selector];
    switch (entry) {
    case 0x08B56E50u: return object->world;
    case 0x08B56E58u: return object->projection;
    case 0x08B56E60u: return object->texture;
    case 0x08B56E68u: return object->fourth;
    case 0x08B56E80u: return address_of(object->kept_world);
    case 0x08B56EB8u: return address_of(object->identity);
    case 0x08B56E70u: return func_08B56C34(game, object);
    case 0x08B56E78u: return func_08B56C94(game, object);
    case 0x08B56E88u: return func_08B56F34(game, object);
    case 0x08B56E90u: return func_08B56CF4(game, object);
    case 0x08B56E98u: return func_08B56A88(game, object);
    case 0x08B56EA0u: return func_08B56D4C(game, object);
    case 0x08B56EA8u: return func_08B56DC0(game, object);
    case 0x08B56EB0u: return func_08B56B10(game, object);
    default: return 0u;
    }
}

// Ors a0 into the graphics state's word at +0x27C and sets bit 7 of its flag word at +0x6C; v0 ends at the state address.
GT_FUNCTION(0x08B571D0u, func_08B571D0, Void, (Game &game, u32 a0)) {
    const Ptr<render::State> state = &render_state;
    const u32 value = state->texture_changed | a0;
    state->pending |= Pending::Texture;
    state->texture_changed = value;
}

// Appends one word command to the display list at a0 + 0x5C: top byte (a1 + 3 * a2) << 24 with the low 24 bits of a3; v0 is the word.
GT_FUNCTION(0x08B577D0u, func_08B577D0, Void, (Game &game, Ptr<render::State> state, u32 a, u32 b, u32 c)) {
    const u32 command = render::command(Command(a + b * 3u), c);
    const Ptr<render::List> cursor = state->list;
    cursor->word[0] = command;
    state->list = cursor + 4u;
}

// If the callback at a1 + 0x12E0 is set, tail-calls it with the same a0 and a1 = a2.
GT_FUNCTION(0x08B5A2F8u, func_08B5A2F8, Void, (Game &game, u32 a0, Ptr<Object_08B5A2F8_1> a1, u32 a2)) {
    const u32 callback = a1->f12E0;
    if (callback != 0u) call_address(game, callback, {a0, a2, a2});
}

// If the callback at a1 + 0x12E4 is set, tail-calls it with the same a0 and a1 = a2.
GT_FUNCTION(0x08B5A314u, func_08B5A314, Void, (Game &game, u32 a0, Ptr<Object_08B5A314_1> a1, u32 a2)) {
    const u32 callback = a1->f12E4;
    if (callback != 0u) call_address(game, callback, {a0, a2, a2});
}

// Walks the ring of nodes starting at a0, swapping each node's next (+0) and previous (+4) links until it comes back to a0.
GT_FUNCTION(0x08B5C054u, func_08B5C054, Word, (Game &game, Ptr<Object_08B5C054> head)) {
    Ptr<Object_08B5C054> node = head;
    Ptr<Object_08B5C054> next = 0u;
    Ptr<Object_08B5C054> previous = 0u;
    do {
        next = node->f0;
        previous = node->f4;
        node->f4 = next;
        node->f0 = previous;
        node = next;
    } while (next != head);
    return next;
}

} // namespace gt::game

