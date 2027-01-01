// Structured rewrites of functions from 088AB1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AB1F0 {

using namespace gt::game::structured;

} // namespace st_088AB1F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088AB1F0;

// Resets the object `a0`: clears its words +0..+0x1C and +0x4C..+0x58, runs 0x08B28DCC on the sub-object at +0x20, sets +0x48 to -1 and
// byte +0x2DC to 0. v0 ends as -1.
GT_FUNCTION(0x088AB1F0u, reset_object_with_light_mutex, Void, (Game &game, Ptr<Object_088AB1F0> object)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    object->f0 = 0u;
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(game, object + offset, 0u);
    LightMutex_create(game, address_of(object->light_mutex));
    object->light_mutex.channel.waiters = 0xFFFFFFFFu;
    object->f2DC = 0u;
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(game, object + offset, 0u);
}

// Walks the node list starting at word(object + 0x14) with sentinel object + 0xC: stops at the first node whose next node (+0x18) is null
// or whose next node's word +4 is null, or when 0x08B5F100(node, node) returns the sentinel; returns that node (or the sentinel) in v0 and
// v1.
GT_FUNCTION(0x088AFB3Cu, find_first_unlinked_node, Word, (Game &game, Ptr<Object_08869D10_1> object)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const Ptr<Object_08B5F174> sentinel = address_of(object->list_sentinel);
    Ptr<Object_08B5F174> node = object->list_sentinel.leftmost.leftmost;
    Ptr<Object_08B5F174> result = sentinel;
    if (node != sentinel) {
        for (;;) {
            const Ptr<Object_088AFB3C_next> next = node->entry.f8;
            if (next == 0u) {
                result = node;
                break;
            }
            if (next->f4 == 0u) {
                result = node;
                break;
            }
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
            if (node == sentinel) break;
        }
    }
    return result;
}

// Constructs the object at a0 with 0x08AC0640(self, a1, a2), sets the vtables +0x30 and +0, clears +0x20..+0x2C and +0x34, stores a1's
// words +0/+4 at +0x38/+0x3C and a2's at +0x48/+0x4C (retaining each non-null block at +4), and stores 0x08D752A4 at +0x58 with
// +0x5C/+0x50/+0x54 cleared; v0 = 0x08D752A4.
GT_FUNCTION(0x088B0418u, Class_08CC2FC0_construct, Void, (Game &game, Ptr<Object_088B0418> self, Ptr<Object_088B0418_1> first, Ptr<Object_088B0418_2> second)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(self));
    self->f30 = 0x088B0C18u;
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC2FC0);
    self->f20 = 0u;
    self->weak_count = 0u;
    self->f28 = 0u;
    self->block = 0u;
    self->f34 = 0u;
    self->f38 = first->f0;
    const Ptr<Object_088B0418_first_block> first_block = first->first_block;
    self->first_block = first_block;
    if (first_block != 0u) count_up(game, first_block + 4u);
    self->f48 = second->f0;
    const Ptr<Object_088B0418_second_block> second_block = second->second_block;
    self->second_block = second_block;
    if (second_block != 0u) count_up(game, second_block + 4u);
    self->text = table_shared_text;
    self->f5C = 0u;
    self->f50 = 0u;
    self->additional_block = 0u;
}

// Sets up the object at a0: 0x08B34888 on the sub-object at +0x20, 0x08B9355C on self + 8 with its word +8, the four words at self +
// 0x14..+0x20 make an empty buffer pointing at self + 0xC, then 0x08B34B24(self + 0x20) is tail-called.
GT_FUNCTION(0x088B0754u, clear_tree_under_lock, Void, (Game &game, Ptr<Object_088B0754> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        const Ptr<Object_08B9355C> base = address_of(self->base);
        RecursiveLock_acquire(game, address_of(self->lock));
        erase_tree_releasing_shared_holders(game, base, base->node);
        base->f10 = self + 0xCu;
        base->f14 = 0u;
        base->fC = self + 0xCu;
        base->node = 0u;
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// Replaces the shared text of the object a0 with the shared empty text, or builds it from a1 (0x088B04F4 / 0x08B957D8, releasing the
// temporary block) and normalizes it: refreshes the text while its header says shared, skips the '~' rewrite when it starts with '/', trims
// trailing '/' and ' ' with 0x08B99E48 until the last character is neither; returns the object in v0.
GT_FUNCTION(0x088B0AA0u, construct_normalized_path, Void, (Game &game, Ptr<Object_088B0AA0> self, u32 source)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = data_shared_empty_cell;
    self->f0 = kEmptyText + 0xCu;
    if (source == 0u) {
        return;
    }
    construct_string_2(game, frame.at(4u), source);
    assign_shared_string(game, self, frame.at(4u));
    const u32 block = word(game, frame.at(4u));
    const u32 header = block - 0xCu;
    if (header != kEmptyText) {
        if (signed_of(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, header);
    }
    Ptr<Object_08838DA8_1> text = self->f0;
    if (signed_of(word(game, text - 4u)) >= 0) {
        make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
        text = self->f0;
    }
    if (s8_at(game, text) != '/') {
        if (signed_of(word(game, text - 4u)) >= 0) {
            make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
            text = self->f0;
        }
        if (s8_at(game, text) != '~') {
            replace_string_bytes(game, self, 0u, text_08CA0A24, 0xAu);
            text = self->f0;
        }
    }
    u32 last = word(game, text - 0xCu) - 1u;
    if (signed_of(word(game, text - 4u)) >= 0) {
        make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
        text = self->f0;
    }
    for (;;) {
        const s32 character = s8_at(game, text + last);
        if (character != '/' && character != ' ') {
            return;
        }
        resize_with_character(game, pointer_cast<u32>(self), word(game, text - 0xCu) - 1u, 0u);
        text = self->f0;
        last = word(game, text - 0xCu) - 1u;
        if (signed_of(word(game, text - 4u)) >= 0) {
            make_string_unshareable(game, pointer_cast<Object_08BAFF30>(self));
            text = self->f0;
        }
    }
}

// Calls the virtual slot +0x30 of the object at word(self) with (object, word(self + 4), &{0x08CC3040, 6, value}) and also leaves self in
// t0.
GT_FUNCTION(0x088B1658u, send_kind_six_message, Word, (Game &game, Ptr<Object_088B1658> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), methods_08CC3040);
    put(game, frame.at(4u), 6u);
    put(game, frame.at(8u), value);
    const Ptr<Object_088B1658_object> object = self->f0;
    const u32 holder = self->holder;
    const u32 method = object->method_table->f30;
    return call_pointer(game, method, {object, holder, frame.at(0u), object, self}).v0;
}

// Sets the vtable of the object a0 to 0x08CC30D0, calls the virtual +4 of the member at +4 when set, clears +4, sets the vtable 0x08CC3138
// and tail-calls 0x08B64654(self) with v0 = 0x08CC3138.
GT_FUNCTION(0x088B1938u, Class_08CC30D0_destroy_and_free, Void, (Game &game, Ptr<Object_088984E4> self)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        self->method_table = pointer_cast<Object_08898570_vtable>(methods_08CC30D0);
        const Ptr<Object_088B16E0> member = self->member;
        if (member != 0u) call_virtual(game, member, 4u, {member});
        self->member = 0u;
        self->method_table = pointer_cast<Object_08898570_vtable>(methods_08CC3138);
    }
    operator_delete(game, self);
}

} // namespace gt::game

