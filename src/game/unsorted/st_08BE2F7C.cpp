// Structured rewrites of functions from 08BE2F7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE2F7C {

using namespace gt::game::structured;

namespace {

// Copy-assigns a shared pointer pair (value, control block); true when the control block changed.
static bool assign_pair_884(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 value, u32 block) {
    const u32 old_block = word(rt, pair + 4u);
    put(rt, pair, value);
    if (block == old_block) return false;
    retain_block(rt, ctx, block);
    release_block(rt, ctx, word(rt, pair + 4u));
    put(rt, pair + 4u, block);
    return true;
}
// Assigns the temporary pair to `pair`, then releases the temporary.
static void take_pair_884(Runtime &rt, AllegrexContext &ctx, u32 pair, u32 temporary) {
    const u32 value = word(rt, temporary);
    u32 block = word(rt, temporary + 4u);
    if (assign_pair_884(rt, ctx, pair, value, block)) block = word(rt, temporary + 4u);
    release_block(rt, ctx, block);
}
// Drops one use of a string (header 0xC bytes before its characters); the shared empty one is left alone.
static void release_string_884(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, allocator});
}

} // namespace

} // namespace st_08BE2F7C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE2F7C;

// Update step of an object (a0): after the virtual at +0xC, the state at +4 (0, 0xA1, 0xB3 or 0xCD) selects the work.
// A shared copy of the object is held on the stack meanwhile and released at the end.
GT_FUNCTION(0x08BE2F7Cu, update_load_state, Void, (Game &game, Ptr<Object_08AC032C> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B93CD8, local_8, 8u);
    GT_LOCAL(Object_08B93CD8, local_C, 0xCu);
    GT_LOCAL(Object_08B93CD8, local_10, 0x10u);
    GT_LOCAL(Object_08B93CD8, local_14, 0x14u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(Object_08BC728C, local_20, 0x20u);
    GT_LOCAL(Object_08BC7744, local_28, 0x28u);
    const u32 copy = frame.at(0x30u);
    lock_weak_pointer_2(game, copy, self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const u32 state = self->state;
    if (state == 0xA1u) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
        if (owner->busy_flag != 0u) {
        } else {
            self->f54.f14 = owner->request;
            const Ptr<Object_08BC728C_1> found = func_089624EC(game, self + 0x40u);
            String_construct_characters(game, &local_10, pointer_cast<u8>(self->f54.f0), frame.at(6u));
            replace_named_entry_block(game, &local_20, found, pointer_cast<Object_08BC728C_2>(&local_10), self->f54.f14, self->f54.f10);
            take_pair_884(game.rt, game.ctx, self + 0x78u, address_of(local_20));
            release_string_884(game.rt, game.ctx, local_10.string_data, frame.at(2u));
            self->state = 0xB3u;
            start_request_2(game, self, self->f78, self->f54.f14, copy);
        }
    } else if (signed_of(state) < 0xA2) {
        if (state != 0u) {
        } else {
            const Ptr<Object_08BBCFA0> made = func_089624EC(game, self + 0x40u);
            String_construct_characters(game, &local_14, pointer_cast<u8>(self->f54.f0), frame.at(7u));
            find_or_create_shared_entry(game, frame.at(0x44u), made, pointer_cast<Object_088B0AA0>(&local_14));
            put8(game, self + 0x6Cu, u8_at(game, frame.at(0x44u)));
            take_pair_884(game.rt, game.ctx, self + 0x70u, frame.at(0x48u));
            release_string_884(game.rt, game.ctx, local_14.string_data, frame.at(3u));
            if (u8_at(game, self + 0x6Cu) != 0u) {
                const Ptr<Object_08BBCFA0> found = func_089624EC(game, self + 0x40u);
                make_shared_pointer(game, &local_28, found, address_of(self->f54));
                take_pair_884(game.rt, game.ctx, self + 0x80u, address_of(local_28));
                start_keyed_request(game, self, 0u, self->key, 1u, 0u);
                self->state = 0xA1u;
                call_virtual(game, self, 0xCu, {self, copy});
                const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
                call_virtual(game, owner, 8u, {owner});
            } else {
                const u32 value = self->f54.f1C;
                if (value != 0u) {
                    assign_pair_884(game.rt, game.ctx, self + 0x78u, value, self->f54.f20);
                    call_pointer(game, self->f54.end, {self + 0x78u, self->f54.capacity});
                } else {
                    call_virtual(game, self, 0xCu, {self, copy});
                    self->state = 0xCDu;
                    const Ptr<Object_08BBCFA0> found = func_089624EC(game, self + 0x40u);
                    String_construct_characters(game, &local_C, pointer_cast<u8>(self->f54.f0), frame.at(5u));
                    local_18[0] = 0x08BE2F7Cu;
                    local_18[1] = 0u;
                    add_listener_or_call_2(game, found, address_of(local_C), address_of(local_18[0]), self);
                    release_string_884(game.rt, game.ctx, local_C.string_data, frame.at(1u));
                }
            }
        }
    } else if (state == 0xB3u) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
        if (owner->busy_flag != 0u) {
        } else {
            const u32 notify = self->f54.fC;
            if (notify != 0u) {
                call_pointer(game, notify, {self->f78});
            }
            const u32 block = self->f84.f0;
            self->f80 = 0u;
            self->f84.f0 = 0u;
            release_block(game, block);
            call_pointer(game, self->f54.end, {self + 0x78u, self->f54.capacity});
        }
    } else if (state == 0xCDu) {
        const Ptr<Object_08BBCFA0> made = func_089624EC(game, self + 0x40u);
        String_construct_characters(game, &local_8, pointer_cast<u8>(self->f54.f0), frame.at(4u));
        find_or_create_shared_entry(game, frame.at(0x38u), made, pointer_cast<Object_088B0AA0>(&local_8));
        put8(game, self + 0x6Cu, u8_at(game, frame.at(0x38u)));
        take_pair_884(game.rt, game.ctx, self + 0x70u, frame.at(0x3Cu));
        release_string_884(game.rt, game.ctx, local_8.string_data, frame.at(0u));
        const u32 mode = u8_at(game, self + 0x6Cu);
        if (mode == 0u) {
            const u32 value = self->f54.f1C;
            if (value != 0u) {
                assign_pair_884(game.rt, game.ctx, self + 0x78u, value, self->f54.f20);
                call_pointer(game, self->f54.end, {self + 0x78u, self->f54.capacity});
            }
        }
    }
    release_block(game, word(game, copy + 4u));
}

// Allocates a 0x1C-byte node holding x (a1) and y (a2) and, under the lock at list+0xC, puts it at the head of the
// list (a0). Returns 1, or 0 when the allocation fails.
GT_FUNCTION(0x08BE3F0Cu, add_free_block, Void, (Game &game, Ptr<Object_08BE3F0C> list, u32 x, u32 y)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(list->lock);
    const Ptr<Object_08BE3F0C_head> node = static_cast<u32>(operator_new(game, 0x1Cu));
    if (node == 0u) return;
    node->f14 = x;
    node->f18 = y;
    node->fC = 0u;
    node->f10 = 0u;
    gt_libc_page_heap_heap_lock(game, lock);
    node->f0 = list + 4u;
    node->f4 = 0u;
    node->f8 = list->free_head;
    const Ptr<Object_08BE3F0C_head> head = list->free_head;
    if (head != 0u) head->f4 = node;
    list->free_head = node;
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Empties the list at a0 (head and +8), sets up its lock at +0xC and pushes the first node (a1, a2) with 0x08BE3F0C.
GT_FUNCTION(0x08BE3FB4u, initialize_block_lists, Void, (Game &game, Ptr<Object_08BE3F0C> list, u32 x, u32 y)) {
    {
        GT_FRAME(0x10u);
        list->free_head = 0u;
        list->f8 = 0u;
        LightMutex_create(game, address_of(list->lock));
    }
    add_free_block(game, list, x, y);
}

// Sets the shared pointer at a0 to the object a1: a new 0x14-byte control block (both counts 1, a1, a2), then
// 0x08B8E380 on the pair.
GT_FUNCTION(0x08BE43E4u, construct_shared_pointer, Void, (Game &game, Ptr<Object_08BE43E4> pair, u32 object, u32 extra)) {
    {
        GT_FRAME(0x10u);
        pair->f0 = object;
        const Ptr<Object_08BE3BC0> block = static_cast<u32>(operator_new(game, 0x14u));
        block->f4 = 1u;
        block->method_table = methods_08CC6958;
        block->method = extra;
        block->f8 = 1u;
        block->fC = object;
        pair->f4 = block;
    }
    ignore_variadic_arguments(game, pair + 4u, object, object, 1u);
}

// Assigns the source (a1) to the member at owner+0x100 (0x089641C4, then the word at +0x10), unless it is that member.
GT_FUNCTION(0x08BE571Cu, mToolTipFace_set_vector_and_word, Void, (Game &game, Ptr<mToolTipFace> owner, Ptr<Object_08BE571C_1> source)) {
    const Ptr<Object_08BE571C_member> member = owner + 0x100u;
    GT_FRAME(0x10u);
    if (source == member) return;
    Vector4_assign(game, member, source);
    member->f10 = source->f10;
}

// Address of element index (96 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE5898u, func_08BE5898, Word, (Game &game, Ptr<mColorInterpolator> self, u32 index)) {
    return self->elements.begin + index * 96u;
}

// Address of element index (40 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE58C0u, func_08BE58C0, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    return self->records.begin + index * 40u;
}

// Address of element index (48 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE58D8u, func_08BE58D8, Word, (Game &game, Ptr<mVectorInterpolator> self, u32 index)) {
    return self->elements.begin + index * 48u;
}

// Address of element index (48 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE5A20u, func_08BE5A20, Word, (Game &game, Ptr<mVectorInterpolator> self, u32 index)) {
    return self->elements.begin + index * 48u;
}

// Address of element index (40 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE5A38u, func_08BE5A38, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    return self->records.begin + index * 40u;
}

// Address of element index (96 bytes each) in the array at self+0xA8.
GT_FUNCTION(0x08BE5A60u, func_08BE5A60, Word, (Game &game, Ptr<mColorInterpolator> self, u32 index)) {
    return self->elements.begin + index * 96u;
}

// Fills the 0x28-byte records in [position, a1) with the one at a2; the first word of each record is not written.
GT_FUNCTION(0x08BE5EA0u, fill_40_byte_records, Void, (Game &game, Ptr<Object_08BE5DC0_2> position, Ptr<Object_08BE5EA0_1> end, Ptr<Object_08BE5EA0_2> source)) {
    for (Ptr<Object_08BE5DC0_2> record = position; record != end; ++record) {
        u32 fields[7];
        for (u32 i = 0; i < 7u; ++i) fields[i] = source->f4[i];
        for (u32 i = 0; i < 7u; ++i) record->f4[i] = fields[i];
        const u32 field_20 = source->f20;
        const u32 field_24 = source->f24;
        bits(record->f20) = field_20;
        bits(record->f24) = field_24;
    }
}

} // namespace gt::game
