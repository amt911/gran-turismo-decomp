// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Stores the vtable `first_vtable` at +0 of `object`, releases its child at +0x2C, releases its owned object at +0x24,
// stores the vtable 0x08CC3000 at +0, then tail-calls 0x08B64654 with `object`.
void destroy_with_held_members(Game &game, u32 object, u32 first_vtable) {
    GT_FRAME(0x10u);
    const u32 child = word(game, object + 0x2Cu);
    put(game, object, first_vtable);
    release_block(game, child);
    const u32 owned = word(game, object + 0x24u);
    if (owned != 0u && count_down(game, owned + 8u)) call_virtual(game, owned, 0xCu, {owned});
    put(game, object, methods_08CC3000);
    frame.close();
    return operator_delete(game, object);
}

} // namespace

// Stores vtable 0x08CC2FE0 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BAF3C4u, Class_08CC2FE0_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC2FE0);
}

// Stores vtable 0x08CC5220 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BC02E4u, Class_08CC5220_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC5220);
}

// Stores vtable 0x08CC53C0 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BD014Cu, Class_08CC53C0_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC53C0);
}

// Stores vtable 0x08CC5550 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BD3A78u, Class_08CC5550_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC5550);
}

// Stores vtable 0x08CC55A8 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BD6BC0u, Class_08CC55A8_destroy_and_free, Void, (Game &game, Ptr<Object_08BAEC24> object)) {
    return destroy_with_held_members(game, object, methods_08CC55A8);
}

// Stores vtable 0x08CC5628 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BD71C4u, Class_08CC5628_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC5628);
}

// Stores vtable 0x08CC6888 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BE0C14u, Class_08CC6888_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC6888);
}

// Stores vtable 0x08CC68F0 at +0 of the object, releases its child and owned objects, stores 0x08CC3000 and tail-calls 0x08B64654.
GT_FUNCTION(0x08BE1218u, Class_08CC68F0_destroy_and_free, Void, (Game &game, u32 object)) {
    return destroy_with_held_members(game, object, methods_08CC68F0);
}

} // namespace gt::game
