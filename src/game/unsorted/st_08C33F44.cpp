// Structured rewrites of functions from 08C33F44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C33F44 {

using namespace gt::game::structured;

// Reads one signed byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
void func_08C39AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 count = call_virtual(rt, ctx, stream, 0x108u, {stream, buffer, 1u});
    give(ctx, count == 1u ? static_cast<u32>(s8_at(rt, buffer)) : 0u);
}

// Reads one unsigned byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
void func_08C39CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 count = call_virtual(rt, ctx, stream, 0x108u, {stream, buffer, 1u});
    give(ctx, count == 1u ? u8_at(rt, buffer) : 0u);
}

} // namespace st_08C33F44
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C33F44;

// Asks the object in *source (argument 2) for a temporary string (virtual +0xC), hands it to 0x08C33F1C with the
// target (argument 1) and drops the string's reference.
GT_FUNCTION(0x08C33F44u, func_08C33F44, Void, (Game &game, u32, u32 target, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCu, {text, object});
    func_08C33F1C(game, target, text);

    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) {  // the shared empty string is not counted
        return;
    }
    const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
    if (uses <= 0) func_08B8542C(game, header);
}

// Gets a holder from the object in *source (argument 2, virtual +0xF0), passes a copy of it to 0x08C34248 with the
// target (argument 1) and destroys both holders.
GT_FUNCTION(0x08C34520u, func_08C34520, Word, (Game &game, u32, u32 target, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 copy = frame.at(0u);
    const u32 holder = frame.at(4u);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xF0u, {holder, object});
    func_08A76ABC(game, copy, holder);
    func_08C34248(game, target, copy);
    gt_core_holder_destroy(game, copy);
    return gt_core_holder_destroy(game, holder);
}

// Destroys the holder at +4 of every 12-byte element in [first, end).
GT_FUNCTION(0x08C35198u, func_08C35198, Void, (Game &game, u32 first, u32 end, u32)) {
    Frame frame(game, 0x10u);
    for (u32 element = first; element != end; element += 0xCu) {
        gt_core_holder_destroy(game, element + 4u);
    }
}

// Builds a 0x24-byte object (vtable 0x08CD5A40) holding the two word pairs at arguments 2 and 3, and stores a
// shared pointer to it into self (argument 0). Argument 1 goes to the constructor of the temporary.
GT_FUNCTION(0x08C38B2Cu, func_08C38B2C, Void, (Game &game, u32 self, u32 name, u32 first_pair, u32 second_pair)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(8u);
    const u32 pointer = frame.at(4u);
    const u32 raw = frame.at(0u);
    const u32 first_low = word(game, first_pair);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 second_low = word(game, second_pair);
    const u32 second_high = word(game, second_pair + 4u);
    func_08A69B3C(game, text, name);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    func_08A80214(game, object, text);
    put(game, object, 0x08CD5A40u);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    func_08A69D68(game, text);
    put(game, raw, object);
    func_08A5D414(game, pointer, raw);
    func_08A7C5C8(game, self, pointer);
    gt_core_holder_destroy(game, pointer);
}

// Constructor: runs 0x08B0DF38 on the object and 0x08B0C304 on its member at +0xF8, then fills in their fields.
GT_FUNCTION(0x08C3C6D4u, func_08C3C6D4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 member = self + 0xF8u;
    func_08B0DF38(game, self);
    func_08B0C304(game, member);
    put(game, member + 0x18u, 0x08AC0290u);
    put(game, member + 0x1Cu, 0u);
    put(game, self + 0x54u, member);
    put(game, self + 0x6Cu, 0x08B10588u);
    put(game, self + 0x74u, 0x08B10590u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x70u, 0u);
    return 0x08B10588u;
}

// Constructor of (object, argument 1, size): the base 0x08B24954 with 0x2000, then the vtable 0x08CD6790.
GT_FUNCTION(0x08C3CCE0u, func_08C3CCE0, Void, (Game &game, u32 object, u32 source, u32 size)) {
    Frame frame(game, 0x10u);
    func_08B24954(game, object, source, 0x2000u, size);
    put(game, object, 0x08CD6790u);
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
GT_FUNCTION(0x08C3CF6Cu, func_08C3CF6C, Void, (Game &game, u32 destination, u32 count, u32 a2)) {
    const u32 value = word(game, a2);
    for (u32 i = 0u; i != count; ++i) {
        put(game, destination, value);
        destination += 4u;
    }
}

// Fills `count` words from `destination` with the word at argument 2; returns the end of the filled range.
GT_FUNCTION(0x08C3D074u, func_08C3D074, Void, (Game &game, u32 destination, u32 count, u32 a2)) {
    const u32 value = word(game, a2);
    for (u32 i = 0u; i != count; ++i) {
        put(game, destination, value);
        destination += 4u;
    }
}

// Fills the words in [first, end) with the word at argument 2; returns end, and leaves v0 alone for an empty range.
GT_FUNCTION(0x08C3D0A4u, func_08C3D0A4, Void, (Game &game, u32 first, u32 end, u32 a2)) {
    const u32 value = word(game, a2);
    if (first == end) return;
    for (u32 cursor = first; cursor != end; cursor += 4u) put(game, cursor, value);
}

// Passes a non-null pointer (argument 1) on to 0x08B64654 as its first argument.
GT_FUNCTION(0x08C3D4F8u, func_08C3D4F8, Void, (Game &game, u32, u32 block)) {
    if (block == 0u) return;
    func_08B64654(game, block);
}

} // namespace gt::game

GT_DECOMP(0x08C39AF8u, gt::game::st_08C33F44::func_08C39AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C39CD8u, gt::game::st_08C33F44::func_08C39CD8, gt::ReturnKind::Word);
