// Structured rewrites of functions from 08C5E3A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C6.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5E3A0 {

using namespace gt::game::structured;

} // namespace st_08C5E3A0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C5E3A0;

// Constructor of the object at a0: vtable 0x08CDB7C0 at +0, the boolean flag (raw_flag != 0) at +4, and the base built by
// 0x08B5C230 at +8.
GT_FUNCTION(0x08C5E3A0u, Collate_construct_3, Word, (Game &game, Ptr<Object_08C5A97C> self, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    self->f4 = flag;
    self->method_table = methods_08CDB7C0;
    const u32 member = get_or_init_global_word(game);
    self->f8 = member;
    return member;
}

// The same constructor as 0x08C5E3A0: vtable 0x08CDB7C0 at +0, the boolean flag (raw_flag != 0) at +4, base 0x08B5C230 at +8.
GT_FUNCTION(0x08C5E3F8u, Collate_construct_4, Word, (Game &game, Ptr<Object_08C5A97C> self, u32 raw_flag)) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    self->f4 = flag;
    self->method_table = methods_08CDB7C0;
    const u32 member = get_or_init_global_word(game);
    self->f8 = member;
    return member;
}

// Sets the byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the low byte of value_word; the first time
// (flag byte +0x75 = 0) it calls 0x08C5477C(object, 0x20) and sets the flag. Returns this.
GT_FUNCTION(0x08C6FEE4u, set_fill_character, Word, (Game &game, Ptr<Object_08C6FEE4> self, u32 value_word)) {
    const u32 value = value_word & 0xFFu;
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 vtable = self->method_table;
    const Ptr<Object_08C6FEE4_object> object = self + word(game, vtable - 0xCu);
    if (object->f75 == 0u) {
        const u32 result = func_08C5477C(game, object, 0x20u);
        object->f75 = 1u;
        object->f74 = result;
    }
    object->f74 = value;
    return self;
}

// Tail call 0x08C735D0 with the characters of `string` and its length word (-0xC from the characters).
GT_FUNCTION(0x08C73718u, func_08C73718, Word, (Game &game, u32 slot, Ptr<Object_08C73718_1> string, u32 offset)) {
    const u32 characters = string->f0;
    return find_substring_3(game, slot, characters, offset, word(game, characters - 0xCu));
}

// Tail call 0x08C7366C with the characters of `string` and its length word (-0xC from the characters).
GT_FUNCTION(0x08C73724u, func_08C73724, Word, (Game &game, u32 self, Ptr<Object_08C73724_1> string, u32 bound)) {
    const Ptr<u8> characters = string->f0;
    return find_last_not_in_set(game, self, characters, bound, word(game, characters - 0xCu));
}

// Tail call 0x08C73920 with the characters of `string` and its length word (-0xC from the characters).
GT_FUNCTION(0x08C739C4u, func_08C739C4, Word, (Game &game, u32 self, Ptr<Object_08C739C4_1> string, u32 position, u32, u32, u32, u32, u32)) {
    const Ptr<Object_08838DA8_1> characters = string->f0;
    return find_last_substring_2(game, self, characters, position, word(game, characters - 0xCu));
}

} // namespace gt::game

