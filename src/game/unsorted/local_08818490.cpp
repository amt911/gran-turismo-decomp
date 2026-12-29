// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// release_and_destroy(this, ...) with the member's vtable and base destructor: *this = vtable; when the holder at
// this + 0x14 has an object (+4), its first virtual runs with (object, this->+0x14), then the object and
// +0x14 are cleared; then the base destructor (tail call).
u32 release_and_destroy(Game &game, u32 self, u32 vtable, u32 destroy) {
    const u32 holder = self + 0x14u;
    put(game, self, vtable);
    const u32 object = word(game, holder + 4u);
    if (object != 0u) {
        GT_FRAME(0x10u);
        const u32 table = word(game, object);
        call_pointer(game, word(game, table), {object, word(game, self + 0x14u)});
        put(game, holder + 4u, 0u);
        put(game, self + 0x14u, 0u);
    }
    return call_address(game, destroy, {self}).v0;
}

} // namespace

GT_FUNCTION(0x08818490u, func_08818490, Word, (Game &game, Ptr<Object_08817A5C> self)) {
    return release_and_destroy(game, self, methods_08CBE1F0, 0x08A780B0u);
}

GT_FUNCTION(0x0881C318u, func_0881C318, Word, (Game &game, u32 self)) {
    return release_and_destroy(game, self, methods_08CBE450, 0x08A780B0u);
}

GT_FUNCTION(0x0883909Cu, func_0883909C, Word, (Game &game, Ptr<Object_0883909C> self)) {
    return release_and_destroy(game, self, methods_08CBDAB8, 0x08A780B0u);
}

GT_FUNCTION(0x08841A00u, func_08841A00, Word, (Game &game, Ptr<Object_08841A00> self)) {
    return release_and_destroy(game, self, methods_08CBD9A8, 0x08A780B0u);
}

GT_FUNCTION(0x08843B00u, func_08843B00, Word, (Game &game, Ptr<Object_08843B00> self)) {
    return release_and_destroy(game, self, methods_08CBD898, 0x08A780B0u);
}

GT_FUNCTION(0x08844BB8u, func_08844BB8, Word, (Game &game, Ptr<Object_08844BB8> self)) {
    return release_and_destroy(game, self, methods_08CBD788, 0x08A780B0u);
}

GT_FUNCTION(0x08845AD8u, func_08845AD8, Word, (Game &game, Ptr<Object_08845A78> self)) {
    return release_and_destroy(game, self, methods_08CBD678, 0x08A780B0u);
}

GT_FUNCTION(0x08847A68u, func_08847A68, Word, (Game &game, Ptr<Object_08846E60> self)) {
    return release_and_destroy(game, self, methods_08CBD568, 0x08A780B0u);
}

GT_FUNCTION(0x0884DC44u, func_0884DC44, Word, (Game &game, Ptr<Object_0884D3E0> self)) {
    return release_and_destroy(game, self, methods_08CBD018, 0x08A780B0u);
}

GT_FUNCTION(0x08854DE4u, func_08854DE4, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return release_and_destroy(game, self, methods_08CBD238, 0x08A780B0u);
}

GT_FUNCTION(0x088589F4u, func_088589F4, Word, (Game &game, Ptr<Object_088589F4> self)) {
    return release_and_destroy(game, self, methods_08CBD128, 0x08A780B0u);
}

GT_FUNCTION(0x08A1B650u, func_08A1B650, Word, (Game &game, Ptr<Object_08A1B650> self)) {
    return release_and_destroy(game, self, methods_08CD0C48, 0x08A780B0u);
}

GT_FUNCTION(0x08A1C4FCu, func_08A1C4FC, Word, (Game &game, Ptr<Object_08A1C49C> self)) {
    return release_and_destroy(game, self, methods_08CD0B38, 0x08A780B0u);
}

GT_FUNCTION(0x08A1D658u, func_08A1D658, Word, (Game &game, Ptr<Object_08A1D658> self)) {
    return release_and_destroy(game, self, methods_08CD0A28, 0x08A780B0u);
}

GT_FUNCTION(0x08A2D540u, func_08A2D540, Word, (Game &game, Ptr<Object_08A2D540> self)) {
    return release_and_destroy(game, self, methods_08CBE6A0, 0x08A780B0u);
}

GT_FUNCTION(0x08A319B8u, func_08A319B8, Word, (Game &game, Ptr<Object_08A31880> self)) {
    return release_and_destroy(game, self, methods_08CD14C0, 0x08A780B0u);
}

GT_FUNCTION(0x08A378C8u, func_08A378C8, Word, (Game &game, Ptr<Object_08A378C8> self)) {
    return release_and_destroy(game, self, methods_08CD17F0, 0x08A780B0u);
}

} // namespace gt::game
