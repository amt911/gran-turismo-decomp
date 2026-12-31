// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, destination): size = 0x088D4808(self); when size is above 0x60 the destination is zeroed over size bytes; then the 0x60
// bytes at *(self) are copied there, 16 at a time, at any alignment. v0 = destination + size.
GT_FUNCTION(0x088D5028u, write_header_to_buffer, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    const u32 size = func_088D4808(game);
    if (signed_of(size - 0x60u) > 0) gt_libc_memset(game, destination, 0u, size);
    const Ptr<Object_088D5AA8_result> source = self->inner;
    const bool unaligned = ((source | destination) & 3u) != 0u;
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<u32> from = source + offset + i * 4u;
            block[i] = unaligned ? unaligned_word(game, from) : u32(*from);
        }
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<u32> to = destination + offset + i * 4u;
            if (unaligned) {
                put_unaligned(game, to, block[i]);
            } else {
                *to = block[i];
            }
        }
    }
}

// Returns the byte-swapped halfword at +0x66 of the table behind object self, at entry index, sign-extended.
GT_FUNCTION(0x088D61C4u, get_big_endian_table_entry, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 index)) {
    const Ptr<Object_088D5AA8_result> table = self->inner;
    const u32 halfword = table->big_endian_table[index];
    const u32 swapped = ((halfword & 0xFFu) << 8) | (halfword >> 8);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(swapped)));
}

// Scans the indices below the count 0x088D9F80(self) returns (asked again before each check) for the first one
// 0x088DB2C8(self, index) accepts; returns that index, or -1 when the count runs out first.
GT_FUNCTION(0x088DB2E4u, find_first_masked_index, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    for (s32 index = 0;; ++index) {
        const s32 count = signed_of(func_088D9F80(game, self));
        if (index >= count) break;
        if (is_mask_bit_set_2(game, self, static_cast<u32>(index)) != 0u) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// Returns 1 when the object's slot at +0x640 is already set. Otherwise the slot is refilled from +0x63C under the heap lock;
// when it is then set, 0x088E58DC(slot) decides: 0 releases the slot (result 0), else it is finished and set up (result 1).
GT_FUNCTION(0x088DC1F0u, ensure_pending_object_ready, Word, (Game &game, Ptr<Object_08865F04_2> object)) {
    const Ptr<Object_08ACD7F4_1> pending = address_of(object->lock);
    u32 result = 1u;
    GT_FRAME(0x10u);
    if (object->race_session.channel.node.f4 == 0u) {
        object->online_link_ready = 1u;
        object->opened_flag = 0u;
        lock_global_mutex_2(game, 1u);
        gt_libc_page_heap_heap_lock(game, pending);
        const Ptr<Object_088DE24C_2> loaded = object->race_session.channel.node.f0;
        object->race_session.channel.node.f4 = loaded;
        gt_libc_page_heap_heap_unlock(game, pending);
        func_088E4160(game);
        const Ptr<Object_088DE24C_2> slot = object->race_session.channel.node.f4;
        result = 0u;
        if (slot != 0u) {
            if (activate_pending_object_pair(game, pointer_cast<u32>(slot)) == 0u) {
                const Ptr<Object_08891080_2> owner = word(game, object + 0x148u);
                const Ptr<Object_088DE24C_2> released = object->race_session.channel.node.f4;
                const u32 value = call_virtual(game, owner, 0x70u, {owner}).v0;
                func_088E49D0(game, released, value);
                object->race_session.channel.node.f4 = 0u;
            } else {
                set_callbacks_and_contexts(game, object->race_session.channel.node.f4, 0x088DE6F8u, 0x088DB990u, 0x088E15BCu, object, object->lock.channel.node.f8.count);
                func_088E4B34(game, object->race_session.channel.node.f4, 0x088DC128u, object);
                const Ptr<Object_08891080_2> owner = word(game, object + 0x148u);
                const Ptr<Object_088DE24C_2> finished = object->race_session.channel.node.f4;
                const Ptr<Object_088E49C8_1> value = call_virtual(game, owner, 0x70u, {owner}).v0;
                func_088E49C8(game, finished, value);
                set_halfword_data(game, object->race_session.channel.node.f4, 0u, 0u);
                func_088E4718(game, object->race_session.channel.node.f4, 0x088DCBD4u, object);
                result = 1u;
            }
        }
    }
    return result;
}

} // namespace gt::game
