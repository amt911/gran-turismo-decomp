// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool release_string(Game &game, u32 text, u32 empty, u32 free_function, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == empty) return false;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

} // namespace

// 0x08885B90 (a0 = object): destructor; releases the two owned objects, two strings and a shared object.
GT_FUNCTION(0x08885B90u, destroy_owned_strings_and_shared, Word, (Game &game, Ptr<Object_088737EC> self)) {
    constexpr u32 kEmptyRepOther = data_shared_empty_cell;
    GT_FRAME(0x20u);
    for (const u32 offset : {0x190u, 0x194u}) {
        const Ptr<Object_08885B90_owned> owned = word(game, self + offset);
        if (owned != 0u) {
            const Ptr<Object_08885B90_vtable> vtable = owned->method_table;
            call_pointer(game, vtable->f2C, {owned});
            put(game, self + offset, 0u);
        }
    }
    release_held_object_via_virtual(game, self);
    release_string(game, self->string.string_data, kEmptyRepOther, 0x08B93554u, frame.at(1u));
    release_string(game, word(game, self + 0x184u), kEmptyRepOther, 0x08B93554u, frame.at(0u));
    const Ptr<Object_08BA62CC> shared = bits(self->second_node.fC);
    if (shared != 0u && own_count_down(game, shared + 4u)) {
        const Ptr<Object_08885B90_again> vtable = shared->method_table;
        call_pointer(game, vtable->f8, {shared});
        if (own_count_down(game, shared + 8u)) {
            const Ptr<Object_08885B90_again> again = shared->method_table;
            call_pointer(game, again->callback, {shared});
        }
    }
    self->f48.f8[0u] = methods_08CC1798;
    return func_08AF86DC(game, address_of(self->f48.f8[0u]));
}

} // namespace gt::game
