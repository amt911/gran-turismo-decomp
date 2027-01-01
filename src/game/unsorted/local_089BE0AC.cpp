// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/089B.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == &g_empty_string_sentinel) return;  // the shared empty string
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
}

// Creates the object of `size` bytes for `self` (+0), then puts at self+4 the static object guarded by `guard`, built on first use.
u32 make_singleton(Game &game, u32 self, u32 size, void (*init)(Game &, u32), u32 guard, u32 object, u32 vtable) {
    const u32 created = static_cast<u32>(operator_new(game, size));
    init(game, created);
    put(game, self, created);
    u32 result = (object + 0x8000u) & 0xFFFF0000u;  // what the address computation leaves in v0
    if (s8_at(game, guard) == 0) {
        result = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (result != 0u) {
            put(game, object, vtable);
            result = static_cast<u32>(cxa_guard_release(game, guard));
        }
    }
    put(game, self + 4u, object);
    return result;
}

} // namespace

// Reads a string property from `visitor` and hands it to the virtual +0x108 of `self`.
GT_FUNCTION(0x089BE0ACu, mNode_load_name, Void, (Game &game, Ptr<Object_089BE0AC> self, Ptr<Object_089BE0AC_1> visitor)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 apply = self->method_table->f108;
    const Ptr<Object_089BE0AC_table> table = visitor->table;
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, &g_empty_string_table);
    put(game, descriptor, methods_08CCD9D8);
    text = &g_empty_string_table;
    put(game, descriptor + 0xCu, address_of(text));
    high_word_before(game, 0xFFFFFFFFu);
    call_pointer(game, table->method, {visitor, descriptor, &g_empty_string_table, table});
    const u32 data = word(game, descriptor + 0x4u);
    put(game, descriptor, methods_08CCD990);
    release_string(game, data);
    call_address(game, apply, {self, address_of(text)});
    release_string(game, text);
}

// Makes the 0xD4-byte object and its static companion, storing both pointers in `self`.
GT_FUNCTION(0x08ACC184u, create_singleton_pair, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    return make_singleton(game, self, 0xD4u, with_words<Class_08CD6A18_construct>, data_static_pair_storage, data_08D77248, methods_08CD6A70);
}

// Makes the 0x35C-byte object and its static companion, storing both pointers in `self`.
GT_FUNCTION(0x08ACCA18u, create_singleton_pair_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    return make_singleton(game, self, 0x35Cu, with_words<Class_08CD6AA0_construct>, data_dialog_state_storage, data_dialog_state_guard, methods_08CD6AF8);
}

} // namespace gt::game
