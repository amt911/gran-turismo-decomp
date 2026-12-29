// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of a string's data (the count is at -4, the block starts at -12); the shared empty string is never counted.
void release_string_data(Game &game, u32 data) {
    const u32 block = data - 12u;
    if (block == &g_08D74FD0) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, block);
    }
}

// Has the visitor (table slot +8) fill a string through a property descriptor built on the stack, then hands the string to `apply`.
template <typename Apply>
void read_string_then(Game &game, u32 self, u32 visitor, Apply apply) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 4u);
    const u32 descriptor = frame.at(8u);
    const u32 table = word(game, visitor);
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0x4u, &g_08D74FDC);
    text = &g_08D74FDC;
    put(game, descriptor, methods_08CCD9D8);
    put(game, descriptor + 0xCu, address_of(text));
    high_word_before(game, &g_08D74FDC);
    call_pointer(game, word(game, table + 0x8u), {visitor, descriptor, table});
    const u32 name = word(game, descriptor + 0x4u);
    put(game, descriptor, methods_08CCD990);
    release_string_data(game, name);
    apply(game, self, address_of(text));
    release_string_data(game, text);
}

} // namespace

// Reads a string from the visitor and hands it to func_0897E6A4 of the object.
GT_FUNCTION(0x0897FCECu, func_0897FCEC, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_0897E6A4>);
}

// Reads a string from the visitor and hands it to func_089962B8 of the object.
GT_FUNCTION(0x089994E0u, func_089994E0, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089962B8>);
}

// Reads a string from the visitor and hands it to func_089CD344 of the object.
GT_FUNCTION(0x089D3DFCu, func_089D3DFC, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_089CD344);
}

// Reads a string from the visitor and hands it to func_089D7580 of the object.
GT_FUNCTION(0x089D80D8u, func_089D80D8, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089D7580>);
}

// Reads a string from the visitor and hands it to func_089D7530 of the object.
GT_FUNCTION(0x089D81CCu, func_089D81CC, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089D7530>);
}

// Reads a string from the visitor and hands it to func_089E04F8 of the object.
GT_FUNCTION(0x089E36F0u, func_089E36F0, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_089E04F8);
}

// Reads a string from the visitor and hands it to func_089E05C8 of the object.
GT_FUNCTION(0x089E37E4u, func_089E37E4, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_089E05C8);
}

// Reads a string from the visitor and hands it to func_089E04F8 of the object.
GT_FUNCTION(0x089E38D8u, func_089E38D8, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_089E04F8);
}

// Reads a string from the visitor and hands it to func_089E05C8 of the object.
GT_FUNCTION(0x089E39CCu, func_089E39CC, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_089E05C8);
}

// Reads a string from the visitor and hands it to func_089E008C of the object.
GT_FUNCTION(0x089E46C0u, func_089E46C0, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089E008C>);
}

// Reads a string from the visitor and hands it to func_089FCA70 of the object.
GT_FUNCTION(0x089FD498u, func_089FD498, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_089FCA70>);
}

// Reads a string from the visitor and hands it to func_08A07468 of the object.
GT_FUNCTION(0x08A0AB1Cu, func_08A0AB1C, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, func_08A07468);
}

// Reads a string from the visitor and hands it to func_08A0F800 of the object.
GT_FUNCTION(0x08A10CA8u, func_08A10CA8, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_08A0F800>);
}

// Reads a string from the visitor and hands it to func_08A0F938 of the object.
GT_FUNCTION(0x08A10D9Cu, func_08A10D9C, Void, (Game &game, u32 object, u32 visitor)) {
    read_string_then(game, object, visitor, with_words<func_08A0F938>);
}

} // namespace gt::game
