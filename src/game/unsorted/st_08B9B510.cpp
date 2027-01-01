// Structured rewrites of functions from 08B9B510 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B510u, Class_08CC0028_release_reference, Void, (Game &game, u32, Ptr<Object_08B9B510_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Decrements the count at object+0xC (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B56Cu, Class_08CC0D08_release_reference, Void, (Game &game, u32, Ptr<Object_08B9B56C_1> object)) {
    const u32 count = object->fC - 1u;
    object->fC = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B624u, Class_08CC0E88_release_reference, Void, (Game &game, u32, Ptr<Object_08B9B624_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B668u, Class_08CC0290_release_reference, Void, (Game &game, u32, Ptr<Object_08B9B668_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B6ACu, Class_08CBFFE0_release_reference, Void, (Game &game, u32, Ptr<Object_08B9B6AC_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Clears the 9-byte slot at self, then calls 0x08B9D7E0(self, base + object[0xC] + index * 0x74, 0); returns self.
GT_FUNCTION(0x08B9D834u, Class_08CC0B80_construct, Word, (Game &game, Ptr<Object_08B9B1D4> self, Ptr<Object_08B9D834_1> object, u32 base, u32 index, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 element = base + object->fC + index * 0x74u;
    self->method_table = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    construct_indexed_record_handle(game, pointer_cast<Object_08B9BD70>(self), element, 0u);
    return self;
}

// Allocates 0x400 bytes via 0x08B62344, stores vtable 0x08CBFF58, copies 0x3F4 bytes from source+4; returns the object.
GT_FUNCTION(0x08B9EAA8u, Class_08CBFF58_clone_object, Word, (Game &game, Ptr<Object_08B9C770> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C770> object = static_cast<u32>(operator_new(game, 0x400u));
    object->method_table = pointer_cast<Object_08B9C078_table>(methods_08CBFF58);
    u32 from = source + 4u;
    u32 to = object + 4u;
    const u32 end = source + 0x3F4u;
    do {
        const u32 word0 = word(game, from);
        const u32 word1 = word(game, from + 4u);
        const u32 word2 = word(game, from + 8u);
        const u32 word3 = word(game, from + 0xCu);
        put(game, to, word0);
        put(game, to + 4u, word1);
        put(game, to + 8u, word2);
        put(game, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail2 = word(game, from + 8u);
    const u32 tail0 = word(game, from);
    const u32 tail1 = word(game, from + 4u);
    put(game, to + 8u, tail2);
    put(game, to, tail0);
    put(game, to + 4u, tail1);
    return object;
}

// Allocates 0x3F0 bytes via 0x08B62344, stores vtable 0x08CC0200, copies 0x3E0 bytes from source+4; returns the object.
GT_FUNCTION(0x08B9EB88u, Class_08CC0200_clone_object, Word, (Game &game, Ptr<Object_08B9CA00> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9CA00> object = static_cast<u32>(operator_new(game, 0x3F0u));
    object->method_table = methods_08CC0200;
    Ptr<Object_08B9EB88_from> from = address_of(source->f4);
    Ptr<Object_08B9EB88_from> to = address_of(object->f4);
    const u32 end = source + 0x3E4u;
    do {
        const u32 word0 = from->f0;
        const u32 word1 = from->f4;
        const u32 word2 = from->f8;
        const u32 word3 = from->fC;
        to->f0 = word0;
        to->f4 = word1;
        to->f8 = word2;
        to->fC = word3;
        ++from;
        ++to;
    } while (from != end);
    const u32 tail2 = from->f8;
    const u32 tail0 = from->f0;
    const u32 tail1 = from->f4;
    to->f8 = tail2;
    to->f0 = tail0;
    to->f4 = tail1;
    return object;
}

// Allocates 0x78 bytes via 0x08B62344, stores vtable 0x08CC07F8, copies 0x70 bytes from source+4 plus the next word; returns the block.
GT_FUNCTION(0x08B9ECB4u, Class_08CC07F8_clone_object, Word, (Game &game, Ptr<Object_08B9C450> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C450> block = static_cast<u32>(operator_new(game, 0x78u));
    block->method_table = pointer_cast<Object_08B9F1E4_table>(methods_08CC07F8);
    Ptr<Object_08B9ECB4_from> from = address_of(source->f4);
    Ptr<Object_08B9ECB4_from> to = address_of(block->f4);
    const u32 end = source + 0x74u;
    do {
        const u32 word0 = from->f0;
        const u32 word1 = from->f4;
        const u32 word2 = from->f8;
        const u32 word3 = from->fC;
        to->f0 = word0;
        to->f4 = word1;
        to->f8 = word2;
        to->fC = word3;
        ++from;
        ++to;
    } while (from != end);
    to->f0 = from->f0;
    return block;
}

// Destroys the object in a1 if non-null: calls 0x08880980(object), then frees it via 0x08B64654.
GT_FUNCTION(0x08BA458Cu, Class_08CC1100_delete_object, Void, (Game &game, Ptr<Object_08BA458C>, Ptr<Object_08880468> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        Class_08CC12A0_destroy(game, object);
    }
    operator_delete(game, object);
}

// Finds node in self's tree: if node == wanted returns vtable[3](self, node, wanted, extra) + extra; else recurses into the children at node+4.
GT_FUNCTION(0x08BA4830u, find_tree_node_recursively, Word, (Game &game, u32 self, Ptr<Object_08BA4830_1> node, u32 wanted, u32 extra)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    if (node == wanted) {
        const u32 result = call_virtual(game, self, 0xCu, {self, node, wanted, extra}).v0;
        return result + extra;
    }
    Ptr<u32> children = node->children;
    if (children == 0u) {
        return 0u;
    }
    Ptr<u32> extras = node->f8;
    Ptr<Object_08BA4830_1> child = *children;
    if (child == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 result = find_tree_node_recursively(game, self, child, wanted, *extras + extra);
        if (result != 0u) {
            return result;
        }
        ++children;
        ++extras;
        child = *children;
        if (child == 0u) {
            return 0u;
        }
    }
}

// Destroys the object in a1 if non-null: calls 0x08880BAC(object), then frees it via 0x08B64654.
GT_FUNCTION(0x08BA50F0u, Class_08CC1378_destroy_and_delete_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08880874> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        destroy_object_before_free(game, object);
    }
    operator_delete(game, object);
}

} // namespace gt::game
