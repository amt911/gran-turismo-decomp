// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The initializer's v0 and `second` become a three-word block at `out`. `initializer` is the typed function that gives the first word.
// The integers after `second` are stored in the frame, as the original's variadic prologue does.
void variadic_block_init(Game &game, u32 out, u32 second, u64 (*initializer)(Game &)) {
    GT_SHARED_FRAME(0x30u);
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    const u32 value = static_cast<u32>(initializer(game));
    put(game, out, value);
    put(game, out + 4u, second);
    put8(game, out + 8u, 0u);
}

} // namespace

// Creates the 0x210-byte object for `self` and makes it the current one (+0xE8, with its holder at +0xEC), dropping the
// old one, then passes the current one and `value` to 0x0880B5E8.
GT_FUNCTION(0x0880D478u, mSceneFace_replace_current_object, Word, (Game &game, Ptr<mSceneFace> self, u32 value)) {
    {
        GT_FRAME(0x20u);
        // 0x0880BF70 leads to a callee that keeps its callers' s-registers: they hold here what the original keeps in them.
        VisibleRegisters visible(game);
        visible.set(2u, self);
        visible.set(3u, value);
        mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), value);
        const u32 source = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        visible.set(0u, source);
        const Ptr<Object_0880B5E8> block = operator_new(game, 0x210u);
        visible.set(1u, block);
        construct_with_source(game, block, source);
        const Ptr<Object_0880B5E8> current = pointer_cast<Object_0880B5E8>(self->fE8.locked_member);
        visible.set(0u, self + 0xE8u);
        if (block != current) {
            const Ptr<Object_0880BE34_owner> holder = pointer_cast<Object_0880BE34_owner>(self->fE8.held_value);
            if (holder != 0u) {
                call_virtual(game, holder, 0u, {holder, current});
                self->fE8.held_value = 0u;
                self->fE8.locked_member = 0u;
            }
            self->fE8.locked_member = pointer_cast<Object_0880C020>(block);
            visible.set(1u, &g_scene_face_is_ready);
            if (g_scene_face_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_scene_face_is_ready)) != 0u) {
                g_scene_face_methods = methods_08CBCD90;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_scene_face_is_ready));
            }
            self->fE8.held_value = &g_scene_face_methods;
        }
    }
    return set_up_children_and_store_value(game, pointer_cast<Object_0880B5E8>(self->fE8.locked_member), value);
}

// Builds a three-word block at `out` out of the initializer 0x08BC50AC's v0 and `second`.
GT_FUNCTION(0x08BC5178u, init_block_with_static_pair, Void, (Game &game, u32 out, u32 second)) {
    variadic_block_init(game, out, second, get_static_pair_object);
}

// The same with the initializer 0x08BC6018.
GT_FUNCTION(0x08BC60E4u, init_block_with_static_pair_2, Void, (Game &game, u32 out, u32 second)) {
    variadic_block_init(game, out, second, func_08BC6018);
}

// Appends up to count characters of the string *other, from position on, to the string *string and returns string. A position past
// the end of the other throws (0x08B5AEDC); a too-small or shared buffer is grown first through 0x08C75840.
GT_FUNCTION(0x08C75C94u, append_substring, Word, (Game &game, Ptr<Object_08C75C94> string, Ptr<Object_08C75C94_1> other, u32 position, u32 count)) {
    // Both built in place: the throw path has no epilogue, so there sp stays lowered and the s-registers keep their values.
    alignas(VisibleRegisters) unsigned char storage[sizeof(VisibleRegisters)];
    VisibleRegisters &registers = *::new (storage) VisibleRegisters(game);
    alignas(Frame) unsigned char frame_storage[sizeof(Frame)];
    Frame &frame = *::new (frame_storage) Frame(game, 0x20u);
    const Saved callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    registers.set(4u, other);
    registers.set(3u, string);
    registers.set(1u, position);
    u32 source = other->source;
    const u32 other_length = word(game, source - 0xCu);
    registers.set(0u, count);
    if (other_length < position) {
        {
            // ra holds the address after the jal, which is where the code goes on: loaded through a slot below the frame.
            Frame scratch(game, 0x10u);
            SavedAndReloaded return_address(game, scratch, {{31u, 0u}});
            put(game, scratch.at(0u), 0x08C75D90u);
        }
        low_word_before(game, 1u);
        throw_out_of_range(game, text_08CB591C);
        // No epilogue: falls into the next function, with the argument registers as the call left them.
        return append_string_object(game, later_argument(game, 0u), later_argument(game, 1u));
    }
    const u32 rest = other_length - position;
    const u32 copied = count < rest ? count : rest;
    registers.set(0u, copied);
    if (copied == 0u) {
        frame.~Frame();
        registers.~VisibleRegisters();
        return string;
    }
    Ptr<u8> data = string->f0;
    const u32 new_length = copied + word(game, data - 0xCu);
    registers.set(2u, new_length);
    if (word(game, data - 8u) < new_length || s32_at(game, data - 4u) > 0) {
        reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(string), new_length);
        source = other->source;
        data = string->f0;
    }
    const Ptr<Object_0880D054_2> end = data + word(game, data - 0xCu);
    if (copied == 1u) {
        end->buffer[0u] = u8_at(game, source + position);
    } else {
        gt_libc_memcpy(game, end, source + position, copied);
    }
    data = string->f0;
    put(game, data - 4u, 0u);
    put(game, data - 0xCu, new_length);
    data[new_length] = g_text_terminator;
    frame.~Frame();
    registers.~VisibleRegisters();
    return string;
}

} // namespace gt::game
