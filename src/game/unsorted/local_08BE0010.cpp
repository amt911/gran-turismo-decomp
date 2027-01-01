// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the children of `object`: the block at +0x10, then the block at +8.
// Returns the result v0 the original leaves and, in the high word, the block at +8 that still needs its destructor.
static u64 release_children_660(Game &game, u32 object, u32 initial) {
    u32 result = initial;
    const u32 first = word(game, object + 0x10u);
    if (first != 0u) {
        if (count_down(game, first + 4u)) {
            call_virtual(game, first, 8u, {first});
            if (count_down(game, first + 8u)) {
                result = call_virtual(game, first, 0xCu, {first}).v0;
            } else {
                result = 1u;
            }
        } else {
            result = 1u;
        }
    }
    const u32 block = word(game, object + 8u);
    if (block == 0u) return pair(result, 0u);
    if (!count_down(game, block + 4u)) return pair(1u, 0u);
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return pair(1u, 0u);
    return pair(result, block);
}

} // namespace

// Destructor of `object` (a0): releases what is at +0x18 (0x08B28DC4) and the shared blocks at +0x10 and +8.
GT_FUNCTION(0x08BE0010u, Class_08CC6838_destroy, Word, (Game &game, Ptr<Object_08961468> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CC6838;
    const u32 initial = LightMutex_delete_mutex(game, object + 0x18u);
    const u64 released = release_children_660(game, object, initial);
    const Ptr<Object_08BE0010_last_block> last_block = static_cast<u32>(released >> 32);
    if (last_block != 0u) {
        const Ptr<Object_08BE0010_vtable> vtable = last_block->method_table;
        frame.close();
        low_word_before(game, vtable);
        return call_address(game, vtable->destroy_method, {last_block}).v0;
    }
    return static_cast<u32>(released);
}

// Destructor of a derived `object` (a0): releases the shared block at +0x44, then does what 08BE0010 does.
GT_FUNCTION(0x08BE03BCu, Class_08CC6850_destroy, Word, (Game &game, Ptr<Object_0896147C> object)) {
    GT_FRAME(0x10u);
    const u32 extra_block = object->extra_block;
    object->method_table = methods_08CC6850;
    release_block(game, extra_block);
    object->method_table = methods_08CC6838;
    const u32 initial = LightMutex_delete_mutex(game, object + 0x18u);
    const u64 released = release_children_660(game, object, initial);
    const Ptr<Object_08BE03BC_last_block> last_block = static_cast<u32>(released >> 32);
    if (last_block != 0u) {
        const Ptr<Object_08BE03BC_vtable> vtable = last_block->method_table;
        frame.close();
        low_word_before(game, vtable);
        return call_address(game, vtable->destroy_method, {last_block}).v0;
    }
    return static_cast<u32>(released);
}

} // namespace gt::game
