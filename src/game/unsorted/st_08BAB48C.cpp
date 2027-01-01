// Structured rewrites of functions from 08BAB48C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BAB48C {

using namespace gt::game::structured;

namespace {

// The head block of a small-object pool's free list for `block_size`-byte blocks: the cached one at +0x34 when it has that
// size, else the one 0x08BB1D0C finds or makes, which is then cached. `size_slot` is the stack word that carries the size.
static u32 pool_head_433(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 block_size, u32 size_slot) {
    put(rt, size_slot, block_size);
    u32 head = word(rt, pool + 0x34u);
    if (head != 0u && word(rt, head + 0x10u) == block_size) return head;
    const u32 found = call(rt, ctx, 0x08BB1D0Cu, {word(rt, pool + 0x24u), word(rt, pool + 0x28u), size_slot, 0x08BB1B40u});
    head = word(rt, found);
    put(rt, pool + 0x34u, head);
    return head;
}

} // namespace

} // namespace st_08BAB48C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BAB48C;

// Destructor of the object in a0: releases its three 0x50-byte records (ending at +0x100), then destroys the member at +0xC
// through its virtual function 0 (with the word at +8) and leaves the base vtable.
GT_FUNCTION(0x08BAB48Cu, Class_08CC1A10_destroy, Word, (Game &game, Ptr<Object_088CE240> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC1A10;
    if (self + 0x10u != 0u) {
        u32 record = self + 0x100u;
        for (u32 remaining = 3u; remaining != 0u; --remaining) {
            record -= 0x50u;
            set_record_vtables(game, Ptr<Object_08B1C2BC>(record)->f40, Ptr<Object_08B1C2BC>(record)->f44);
            const u32 buffer = Ptr<Object_08B1C2BC>(record)->f40;
            if (buffer != 0u) gt_libc_free(game, buffer);
        }
    }
    const u32 member = self->f8.deleter;
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, self->f8.f0});
        self->f8.deleter = 0u;
        self->f8.f0 = 0u;
    }
    self->method_table = methods_08CBF368;
    return methods_08CBF368;
}

// Calls 0x08894CC8 with the difference of two signed byte values (third minus second argument).
GT_FUNCTION(0x08BABCA0u, func_08BABCA0, Void, (Game &game, Ptr<Object_08894B70> object, u32 current, u32 wanted)) {
    const s32 from = static_cast<s8>(current);
    const s32 to = static_cast<s8>(wanted);
    write_packed_halfword(game, object, static_cast<u32>(to - from));
}

// Finds the string key at *a1 in the tree map in self (root at +8, end node at +4): the node whose key is equal, else the end
// node. Each string keeps its length 0xC bytes before its characters; node: +8 / +0xC children, +0x10 key.
GT_FUNCTION(0x08BAED18u, find_equal_string_key, Word, (Game &game, Ptr<Object_08BAED18> self, Ptr<Object_08BAED18_1> key_ref)) {
    const Ptr<Object_08BAED18_result> end = address_of(self->end);
    GT_FRAME(0x30u);
    Ptr<Object_08BAED18_result> found = end;
    Ptr<Object_08BAED18_result> node = self->end.f4;
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = key_ref->key;
        do {
            const Ptr<Object_08838DA8_1> data = node->f10;
            const u32 node_length = word(game, data - 0xCu);
            put(game, frame.at(4u), node_length);
            const u32 key_length = word(game, key - 0xCu);
            put(game, frame.at(0u), key_length);
            const u32 shorter = word(game, key_length < node_length ? frame.at(0u) : frame.at(4u));
            s32 order = signed_of(node_length - key_length);
            const u32 compared = gt_libc_memcmp(game, node->f10, key, shorter);
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = node->fC;
            } else {
                const Ptr<Object_08BAED18_result> next = node->next;
                found = node;
                node = next;
            }
        } while (node != 0u);
    }
    Ptr<Object_08BAED18_result> result = end;
    if (found != end) {
        const Ptr<Object_08838DA8_1> key = key_ref->key;
        const u32 key_length = word(game, key - 0xCu);
        put(game, frame.at(0u), key_length);
        const Ptr<Object_08838DA8_1> data = found->f10;
        const u32 node_length = word(game, data - 0xCu);
        put(game, frame.at(4u), node_length);
        const u32 shorter = word(game, node_length < key_length ? frame.at(4u) : frame.at(0u));
        s32 order = signed_of(key_length - node_length);
        const u32 compared = gt_libc_memcmp(game, key, found->f10, shorter);
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    return result;
}

// Under the lock at +0x6C of the owner (a0 +0x10), runs 0x08B2CE7C on the owner's table (+8) with the key at a0 +0xC; calls
// 0x08B34CA0 on the lock when the table's count then equals the owner's word +0x68, and ends in 0x08B34B24 on the lock.
GT_FUNCTION(0x08BAEEBCu, Class_08CC2F90_free_block_locked, Word, (Game &game, Ptr<Object_08BAEEBC> object)) {
    u32 lock;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08BBD3B4> owner = object->f10;
        const u32 key = object->fC;
        lock = owner + 0x6Cu;
        const Ptr<Object_08B2C2E0> table = address_of(owner->allocator);
        RecursiveLock_acquire(game, lock);
        free_block_3(game, table, key);
        const u32 count = get_largest_free_block_size(game, table);
        if (count == owner->capacity) move_pending_nodes_to_list(game, lock);
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

// Shared-pointer assignment: a0 = the pointer, object = the source. Retains the new block, releases the old one, stores the new
// one and returns a0.
GT_FUNCTION(0x08BAEF98u, assign_shared_pointer_retain_release, Void, (Game &game, Ptr<Object_08BAEF98> self, Ptr<Object_08BAEF98> object)) {
    GT_FRAME(0x10u);
    const u32 incoming = object->f0;
    if (incoming != self->f0) {
        retain_block(game, incoming);
        release_block(game, self->f0);
        self->f0 = incoming;
    }
}

// Destructor of the object in a0: lets go of the string at +0x58, the shared pointers at +0x54, +0x4C, +0x3C and +0x2C and
// the weak pointer at +0x24, stepping down through its three vtables.
GT_FUNCTION(0x08BB0608u, Class_08CC2FC0_destroy, Word, (Game &game, Ptr<Object_088B0418> self)) {
    GT_FRAME(0x20u);
    const u32 text = self->text;
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC2FC0);
    if (text - 0xCu != data_shared_empty_cell) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) free_memory_3(game, text - 0xCu);
    }
    release_block(game, self->additional_block);
    release_block(game, self->second_block);
    release_block(game, self->first_block);
    const u32 block = self->block;
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC2FE0);
    release_block(game, block);
    const u32 weak = self->weak_count;
    if (weak != 0u && count_down(game, weak + 8u)) call_virtual(game, weak, 0xCu, {weak});
    self->method_table = pointer_cast<Object_08B97770_answer>(methods_08CC3000);
    return methods_08CC3000;
}

// One-time setup of the static block at 0x08D75F5C, guarded by the flag byte at 0x08D75F50; registers 0x088B276C with
// 0x08B77B1C. Returns the block.
GT_FUNCTION(0x08BB1544u, get_heap_state, Word, (Game &game)) {
    const Ptr<s8> guard = pointer_cast<s8>(&g_pool_state_is_ready);
    const Ptr<Object_08BB13D4> block = &g_pool_state;
    const Ptr<Object_08BB1544_name> name = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        block->f18 = 0x1001u;
        block->name = name;
        block->f10 = 0u;
        block->end = 0u;
        block->capacity = 0u;
        block->f14 = name;
        block->f1C = 0u;
        block->f20 = 0u;
        block->f24 = 0u;
        block->begin = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        libc_atexit(game, 0x088B276Cu);
    }
    return block;
}

// Fills the bytes of [a0, a1) with the byte at object.
GT_FUNCTION(0x08BB16ECu, fill_bytes_2, Void, (Game &game, Ptr<u8> a0, u32 end, Ptr<Object_08BB16EC_2> object)) {
    const u32 value = object->fill_value;
    for (u32 cursor = a0; cursor != end; ++cursor) *Ptr<u8>{cursor} = value;
}

// Frees the two buffers (+8 and +0) of the object in a1 through 0x08B61FC0, clears its four words and ends in 0x08B64654 on
// it. A null object does nothing.
GT_FUNCTION(0x08BB8C5Cu, Class_08CC3B00_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08BB8C5C_1> object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        const u32 upper = object->upper;
        if (upper != 0u) operator_delete_array(game, upper);
        object->fC = 0u;
        const u32 lower = object->lower;
        object->upper = 0u;
        if (lower != 0u) operator_delete_array(game, lower);
        object->lower = 0u;
        object->f4 = 0u;
    }
    operator_delete(game, object);
}

// Destructor of the object in a0: destroys the member at +0xC through its virtual function 0 (with the word at +8), leaves
// the base vtable and ends in 0x08B64654 on the object.
GT_FUNCTION(0x08BB922Cu, Class_08CC3BF8_destroy_and_free, Void, (Game &game, Ptr<Object_088F27F0> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC3BF8;
        const u32 member = self->fC;
        if (member != 0u) {
            call_virtual(game, member, 0u, {member, self->renderer.f0});
            self->fC = 0u;
            self->renderer.f0 = 0u;
        }
        self->method_table = methods_08CBF518;
    }
    operator_delete(game, self);
}

} // namespace gt::game

