// Structured rewrites of functions from 08BC3114 on, in address order (each was a register-style body before; same address, same behaviour).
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
        const u32 first = word(rt, source + offset), second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u), fourth = word(rt, source + offset + 0xCu);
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
GT_FUNCTION(0x08BC3114u, func_08BC3114, Word, (Game &game, u32 original)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x4B0u));
    put(game, object, 0x08CC43E8u);
    copy_blocks_881(game, object + 4u, original + 4u, 0x4A0u);
    const u32 third = word(game, original + 0x4ACu);
    const u32 first = word(game, original + 0x4A4u);
    const u32 second = word(game, original + 0x4A8u);
    put(game, object + 0x4ACu, third);
    put(game, object + 0x4A4u, first);
    put(game, object + 0x4A8u, second);
    return object;
}

// Clones the object in a0: allocates 0x2C bytes, sets the vtable 0x08CC4590 and copies the 0x28 bytes after it. Returns the copy.
GT_FUNCTION(0x08BC3250u, func_08BC3250, Word, (Game &game, u32 original)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x2Cu));
    put(game, object, 0x08CC4590u);
    copy_blocks_881(game, object + 4u, original + 4u, 0x20u);
    const u32 second = word(game, original + 0x28u);
    const u32 first = word(game, original + 0x24u);
    put(game, object + 0x28u, second);
    put(game, object + 0x24u, first);
    return object;
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5190 and copies the words at +8 and +0xC.
GT_FUNCTION(0x08BC3328u, func_08BC3328, Word, (Game &game, u32 original)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, object, 0x08CC5190u);
    const u32 field_8 = word(game, original + 8u);
    const u32 field_C = word(game, original + 0xCu);
    put(game, object + 8u, field_8);
    put(game, object + 0xCu, field_C);
    return object;
}

// Clones the object in a0: allocates 0x10 bytes, sets the vtable 0x08CC5148 and copies the words at +8 and +0xC.
GT_FUNCTION(0x08BC336Cu, func_08BC336C, Word, (Game &game, u32 original)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, object, 0x08CC5148u);
    const u32 field_8 = word(game, original + 8u);
    const u32 field_C = word(game, original + 0xCu);
    put(game, object + 8u, field_8);
    put(game, object + 0xCu, field_C);
    return object;
}

// Makes a shared pointer in a0 (out): a 0xC-byte object {vtable, a1, *a2} and its 0x10-byte control block, both with counts of 1.
// 0x08B8E380 then links the two. Returns out.
GT_FUNCTION(0x08BC7744u, func_08BC7744, Void, (Game &game, u32 out, u32 value, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xCu));
    put(game, object + 4u, value);
    put(game, object, 0x08CC5270u);
    put(game, object + 8u, word(game, source));
    put(game, out, object);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, block + 4u, 1u);
    put(game, block + 0xCu, object);
    put(game, block, 0x08CC52A0u);
    put(game, block + 8u, 1u);
    put(game, out + 4u, block);
    func_08B8E380(game, out + 4u, object, object, 1u);
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x088FBACC. Returns the old word if it was zero.
GT_FUNCTION(0x08BD2CB8u, func_08BD2CB8, Void, (Game &game, u32 slot, u32 delta)) {
    const u32 value = word(game, slot);
    if (value == 0u) return;
    put(game, slot, value + delta);
    func_088FBACC(game);
}

// Adds a1 to the word at a0 when it is not zero and passes the new value to 0x08908F54. Returns the old word if it was zero.
GT_FUNCTION(0x08BD2D24u, func_08BD2D24, Void, (Game &game, u32 slot, u32 delta)) {
    const u32 value = word(game, slot);
    if (value == 0u) return;
    put(game, slot, value + delta);
    func_08908F54(game, value + delta);
}

// Passes a non-null object in a0 to 0x08AF8AB0, with 0 as the second argument.
GT_FUNCTION(0x08BD2D48u, func_08BD2D48, Void, (Game &game, u32 object)) {
    if (object == 0u) return;
    func_08AF8AB0(game, object);
}

// When a1 is negative, calls 0x08AF2954 with the word at a0 and a1. Returns a1 otherwise.
GT_FUNCTION(0x08BD2DDCu, func_08BD2DDC, Word, (Game &game, u32 handle, u32 value)) {
    if (signed_of(value) >= 0) return value;
    return func_08AF2954(game, word(game, handle));
}

// Calls 0x08BD3008 with the word at +4 of a0, a1 unchanged and the halfword at +8 of a0.
GT_FUNCTION(0x08BD307Cu, func_08BD307C, Void, (Game &game, u32 pair, u32 a1)) {
    const u32 kind = u16_at(game, pair + 8u);
    func_08BD3008(game, word(game, pair + 4u), a1, kind);
}

// Runs 0x08BD5B3C, then 0x08BD5B54(a0, &array[i]) for the a2 words of the array named by the pointer at a1, if it is not null.
GT_FUNCTION(0x08BD5B6Cu, func_08BD5B6C, Void, (Game &game, u32 target, u32 slot, u32 count)) {
    Frame frame(game, 0x20u);
    func_08BD5B3C(game, target, slot);
    u32 array = word(game, slot);
    if (array == 0u || count == 0u) return;
    u32 index = 0u;
    for (;;) {
        func_08BD5B54(game, target, array + index * 4u);
        ++index;
        if (index == count) break;
        array = word(game, slot);
    }
}

} // namespace gt::game

