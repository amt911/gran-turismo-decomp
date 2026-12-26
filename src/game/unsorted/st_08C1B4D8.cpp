// Structured rewrites of functions from 08C1B4D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1B4D8 {

using namespace gt::game::structured;

// Tears down an object: calls 0x08C1B474 on it, installs the table 0x08CD1E60 and continues with 0x08B28DCC on its member at +0x110.
void func_08C1B4D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C1B474u, {object});
        put(rt, object, 0x08CD1E60u);
        give(ctx, 0x08CD1E60u);
    }
    tail_call(ctx, 0x08B28DCCu, {object + 0x110u});
}

// Takes the bounds of a range from 0x08C1B7AC and 0x08C1BC9C (object, key), counts the steps between them and passes the range to
// 0x08C1C304. Returns the count.
void func_08C1C42C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = call(rt, ctx, 0x08C1B7ACu, {object, key});
    const u32 last = call(rt, ctx, 0x08C1BC9Cu, {object, key});
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            cursor = call(rt, ctx, 0x08B5F100u, {cursor});
            ++count;
        } while (cursor != last);
    }
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call(rt, ctx, 0x08C1C304u, {object, first, last});
    give(ctx, count);
}

// Takes the bounds of a range from 0x08C1BAF8 and 0x08C1BA58 (object, key), counts the steps between them and passes the range to
// 0x08C1C4B8. Returns the count.
void func_08C1C5E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = call(rt, ctx, 0x08C1BAF8u, {object, key});
    const u32 last = call(rt, ctx, 0x08C1BA58u, {object, key});
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            cursor = call(rt, ctx, 0x08B5F100u, {cursor});
            ++count;
        } while (cursor != last);
    }
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), last);
    call(rt, ctx, 0x08C1C4B8u, {object, first, last});
    give(ctx, count);
}

// std::string::find(character, position): the offset of the character (searched by 0x08B79998) from the start of the string, or -1.
// The string's length is the word 0xC bytes before its characters.
void func_08C1C89C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 character = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 text = word(rt, string);
    const u32 length = word(rt, text - 0xCu);
    if (position < length) {
        const u32 extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        const u32 found = call(rt, ctx, 0x08B79998u, {text + position, extended, length - position});
        if (found != 0u) {
            give(ctx, found - text);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Inserts a new 0x14-byte node holding *value_slot into the tree of `tree` next to `parent`; it goes left when forced, at the
// header, or when its string compares lower. Returns the node (and the new size in v1).
void func_08C1CF0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 parent = argument(ctx, 2);
    const u32 value_slot = argument(ctx, 3);
    const u32 header = tree + 4u;
    GuestFrame frame(ctx, 0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) {
        const u32 value = word(rt, value_slot);
        const u32 parent_value = word(rt, parent + 0x10u);
        const u32 text = word(rt, value);
        const u32 parent_text = word(rt, parent_value);
        left = signed_of(call(rt, ctx, guest::strcmp, {text, parent_text})) < 0;
    }
    const u32 node = call(rt, ctx, guest::malloc, {0x14u});
    if (node + 0x10u != 0u) put(rt, node + 0x10u, word(rt, value_slot));
    call(rt, ctx, 0x08B5F2B8u, {left ? 1u : 0u, node, parent, header});
    const u32 size = word(rt, tree + 0x14u) + 1u;
    put(rt, tree + 0x14u, size);
    give_pair(ctx, node, size);
}

// Inserts a new 0x18-byte node holding the two words at `source` into the tree of `tree` next to `parent`; it goes left when
// forced, at the header, or when its signed key is lower. Returns the node (and the new size in v1).
void func_08C1ED4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 force_left = argument(ctx, 1);
    const u32 parent = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 header = tree + 4u;
    GuestFrame frame(ctx, 0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) left = s32_at(rt, source) < s32_at(rt, parent + 0x10u);
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (node + 0x10u != 0u) {
        const u32 high = word(rt, source + 4u);
        const u32 low = word(rt, source);
        put(rt, node + 0x10u, low);
        put(rt, node + 0x14u, high);
    }
    call(rt, ctx, 0x08B5F2B8u, {left ? 1u : 0u, node, parent, header});
    const u32 size = word(rt, tree + 0x14u) + 1u;
    put(rt, tree + 0x14u, size);
    give_pair(ctx, node, size);
}

// Empties the list with sentinel `list`: destroys the holder at +8 of each node and frees the node (0xC bytes).
void func_08C1F510(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, list);
    if (node == list) return;
    u32 next = word(rt, node);
    for (;;) {
        call(rt, ctx, guest::holder_destroy, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
        if (node == list) break;
        next = word(rt, node);
    }
}

// Converts `source` with 0x08A61624 and hands the result, with the object's member at +8, to 0x08A7DF34.
void func_08C1F830(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 converted;
    {
        GuestFrame frame(ctx, 0x10u);
        converted = call(rt, ctx, 0x08A61624u, {source});
    }
    tail_call(ctx, 0x08A7DF34u, {converted, object + 8u});
}

// Builds three temporary holders from `source` and `context`, gives the last one to the object (0x08A7C5C8) and destroys them.
void func_08C203C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    const u32 third = frame.at(8u);
    call(rt, ctx, 0x08A76ABCu, {first, source});
    call(rt, ctx, 0x08BF7C60u, {second, first});
    call(rt, ctx, 0x08A758BCu, {third, context, object, second});
    call(rt, ctx, 0x08A7C5C8u, {object, third});
    call(rt, ctx, guest::holder_destroy, {third});
    call(rt, ctx, guest::holder_destroy, {second});
    call(rt, ctx, guest::holder_destroy, {first});
}

// Makes a temporary holder from the object's word at +8 (0x08A5FA8C), passes it to 0x08A61584 on `target` and destroys it.
void func_08C211D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x08A5FA8Cu, {holder, word(rt, object + 8u)});
    call(rt, ctx, 0x08A61584u, {target, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Describes `object` into the three words at `out` (its +8 pointer, an index from 0x08A905B4, its +0x10 word) and returns 1;
// returns 0 when the +8 pointer is null.
void func_08C213F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 owner = word(rt, object + 8u);
    if (owner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 record = word(rt, owner + 0x30u);
    const u32 end = word(rt, object + 0xCu);
    if (record == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CB02A4u});
        owner = word(rt, object + 8u);
    }
    const s32 index = (signed_of(end - word(rt, record + 0x1Cu)) >> 2) - 1;
    put(rt, out, call(rt, ctx, 0x08A905B4u, {owner, static_cast<u32>(index)}));
    put(rt, out + 4u, word(rt, object + 8u));
    put(rt, out + 8u, word(rt, object + 0x10u));
    give(ctx, 1u);
}

} // namespace st_08C1B4D8
} // namespace gt::game

namespace gt::game {

using namespace structured;

// Destroys a subtree of the tree `tree`: recurses into each node's +0xC child, frees the node (0x18 bytes) and goes on along +8.
GT_FUNCTION(0x08C1EC60u, func_08C1EC60, Void, (Game &game, u32 tree, u32 node)) {
    Frame frame(game, 0x10u);
    while (node != 0u) {
        func_08C1EC60(game, tree, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
    }
}

} // namespace gt::game

GT_DECOMP(0x08C1B4D8u, gt::game::st_08C1B4D8::func_08C1B4D8, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C42Cu, gt::game::st_08C1B4D8::func_08C1C42C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C5E0u, gt::game::st_08C1B4D8::func_08C1C5E0, gt::ReturnKind::Word);
GT_DECOMP(0x08C1C89Cu, gt::game::st_08C1B4D8::func_08C1C89C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1CF0Cu, gt::game::st_08C1B4D8::func_08C1CF0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1ED4Cu, gt::game::st_08C1B4D8::func_08C1ED4C, gt::ReturnKind::Word);
GT_DECOMP(0x08C1F510u, gt::game::st_08C1B4D8::func_08C1F510, gt::ReturnKind::Word);
GT_DECOMP(0x08C1F830u, gt::game::st_08C1B4D8::func_08C1F830, gt::ReturnKind::Word);
GT_DECOMP(0x08C203C8u, gt::game::st_08C1B4D8::func_08C203C8, gt::ReturnKind::Word);
GT_DECOMP(0x08C211D0u, gt::game::st_08C1B4D8::func_08C211D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C213F0u, gt::game::st_08C1B4D8::func_08C213F0, gt::ReturnKind::Word);
