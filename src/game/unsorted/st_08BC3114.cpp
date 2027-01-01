// Structured rewrites of functions from 08BC3114 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC3114 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes (a multiple of 16) in blocks of four words: each block is read whole before it is written.
static void copy_blocks_881(Runtime &rt, u32 destination, u32 source, u32 size) {
    for (u32 offset = 0u; offset != size; offset += 0x10u) {
        const u32 first = word(rt, source + offset);
        const u32 second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u);
        const u32 fourth = word(rt, source + offset + 0xCu);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 0xCu, fourth);
    }
}

// Assigns a shared control block to the slot: the new one is retained, the one the slot holds then is released.
static void assign_block_881(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 block) {
    if (block == word(rt, slot)) return;
    retain_block(rt, ctx, block);
    release_block(rt, ctx, word(rt, slot));
    put(rt, slot, block);
}

} // namespace

} // namespace st_08BC3114
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC3114;

// Clones the object in a0: allocates 0x4B0 bytes, sets the vtable 0x08CC43E8 and copies the 0x4AC bytes after it. Returns the copy.
GT_FUNCTION(0x08BC3114u, Class_08CC43E8_clone, Word, (Game &game, Ptr<Object_08BBE1A4> original)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE1A4> object = static_cast<u32>(operator_new(game, 0x4B0u));
    object->method_table = methods_08CC43E8;
    copy_blocks_881(game, object + 4u, original + 4u, 0x4A0u);
    const u32 third = original->f4AC;
    const u32 first = original->f4A4;
    const u32 second = original->f4A8;
    object->f4AC = third;
    object->f4A4 = first;
    object->f4A8 = second;
    return object;
}

// Clones the object in a0: allocates 0x2C bytes, sets the vtable 0x08CC4590 and copies the 0x28 bytes after it. Returns the copy.
GT_FUNCTION(0x08BC3250u, Class_08CC4590_clone, Word, (Game &game, Ptr<Object_08BBE498> original)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE498> object = static_cast<u32>(operator_new(game, 0x2Cu));
    object->method_table = pointer_cast<Object_08BC3E48_table>(methods_08CC4590);
    copy_blocks_881(game, object + 4u, original + 4u, 0x20u);
    const u32 second = original->f28;
    const u32 first = original->f24;
    object->f28 = second;
    object->f24 = first;
    return object;
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5190 and copies the words at +8 and +0xC.
GT_FUNCTION(0x08BC3328u, Class_08CC5190_clone, Word, (Game &game, Ptr<Object_08BBD9D4> original)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBD9D4> object = static_cast<u32>(operator_new(game, 0x10u));
    object->method_table = methods_08CC5190;
    const u32 field_8 = original->f8;
    const u32 field_C = original->fC;
    object->f8 = field_8;
    object->fC = field_C;
    return object;
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5148 and copies the words at +8 and +0xC.
GT_FUNCTION(0x08BC336Cu, Class_08CC5148_clone, Word, (Game &game, Ptr<Object_08BBE0DC> original)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BBE0DC> object = static_cast<u32>(operator_new(game, 0x10u));
    object->method_table = methods_08CC5148;
    const u32 field_8 = original->f8;
    const u32 field_C = original->fC;
    object->f8 = field_8;
    object->fC = field_C;
    return object;
}

// Makes a shared pointer in a0 (out): a 0xC-byte object {vtable, a1, *a2} and its 0x10-byte control block, both with counts of 1.
// 0x08B8E380 then links the two. Returns out.
GT_FUNCTION(0x08BC7744u, make_shared_pointer, Void, (Game &game, Ptr<Object_08BC7744> out, Ptr<Object_08BBCFA0> value, Ptr<Object_088B0AA0> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BC1DFC> object = static_cast<u32>(operator_new(game, 0xCu));
    object->f4 = value;
    object->method_table = pointer_cast<Object_08BBD540_table>(methods_08CC5270);
    object->string_data = source->f0;
    out->f0 = object;
    const Ptr<Object_08BBD540> block = static_cast<u32>(operator_new(game, 0x10u));
    block->f4 = 1u;
    block->child = object;
    block->method_table = methods_08CC52A0;
    block->f8 = 1u;
    out->block = block;
    ignore_variadic_arguments(game, out + 4u, object, object, 1u);
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x088FBACC. Returns the old word if it was zero.
GT_FUNCTION(0x08BD2CB8u, offset_nonzero_word, Void, (Game &game, Ptr<Object_08BD2CB8> slot, u32 delta)) {
    const u32 value = slot->f0;
    if (value == 0u) return;
    slot->f0 = value + delta;
    func_088FBACC(game);
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x08908F54. Returns the old word if it was zero.
GT_FUNCTION(0x08BD2D24u, relocate_table_pointer, Void, (Game &game, Ptr<Object_08BD2D24> slot, u32 delta)) {
    const u32 value = slot->table_pointer;
    if (value == 0u) return;
    slot->table_pointer = value + delta;
    relocate_table_entries(game, value + delta);
}

// Passes a non-null object in a0 to 0x08AF8AB0, with 0 as the second argument.
GT_FUNCTION(0x08BD2D48u, func_08BD2D48, Void, (Game &game, Ptr<Object_088853F0_1> object)) {
    if (object == 0u) return;
    release_loaded_resources(game, object);
}

// When a1 is negative, calls 0x08AF2954 with the word at a0 and a1. Returns a1 otherwise.
GT_FUNCTION(0x08BD2DDCu, func_08BD2DDC, Word, (Game &game, Ptr<Object_08909B30_1> handle, u32 value)) {
    if (signed_of(value) >= 0) return value;
    return func_08AF2954(game, pointer_cast<Object_08AF2954>(handle->f0));
}

// Calls 0x08BD3008 with the word at +4 of a0, a1 unchanged and the halfword at +8 of a0.
GT_FUNCTION(0x08BD307Cu, func_08BD307C, Void, (Game &game, Ptr<Object_08BD2F04> pair, u32 a1)) {
    const u32 kind = pair->f8;
    forward_pair_to_table(game, pair->owner, a1, kind);
}

// Runs 0x08BD5B3C, then 0x08BD5B54(a0, &array[i]) for the a2 words of the array named by the pointer at a1, if it is not null.
GT_FUNCTION(0x08BD5B6Cu, apply_to_each_array_word, Void, (Game &game, u32 target, Ptr<Object_08BD5B3C_1> slot, u32 count)) {
    GT_FRAME(0x20u);
    func_08BD5B3C(game, target, slot);
    Ptr<Object_08BD5B54_1> array = slot->array;
    if (array == 0u || count == 0u) return;
    u32 index = 0u;
    for (;;) {
        func_08BD5B54(game, target, array + index * 4u);
        ++index;
        if (index == count) break;
        array = slot->array;
    }
}

} // namespace gt::game

