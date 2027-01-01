// Structured rewrites of functions from 08B088F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D47.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B088F0 {

using namespace gt::game::structured;

namespace {

// Copies `size` bytes from source to destination, 16 bytes per step: word by word when both are 4-aligned, byte by byte otherwise.
static void copy_chunks_626(Runtime &rt, u32 destination, u32 source, u32 size) {
    const u32 end = source + size;
    const bool aligned = ((source | destination) & 3u) == 0u;
    do {
        if (aligned) {
            const u32 w0 = word(rt, source);
            const u32 w1 = word(rt, source + 4u);
            const u32 w2 = word(rt, source + 8u);
            const u32 w3 = word(rt, source + 0xCu);
            put(rt, destination, w0);
            put(rt, destination + 4u, w1);
            put(rt, destination + 8u, w2);
            put(rt, destination + 0xCu, w3);
        } else {
            const u32 w0 = unaligned_word(rt, source);
            const u32 w1 = unaligned_word(rt, source + 4u);
            const u32 w2 = unaligned_word(rt, source + 8u);
            const u32 w3 = unaligned_word(rt, source + 0xCu);
            put_unaligned(rt, destination, w0);
            put_unaligned(rt, destination + 4u, w1);
            put_unaligned(rt, destination + 8u, w2);
            put_unaligned(rt, destination + 0xCu, w3);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != end);
}

} // namespace

} // namespace st_08B088F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B088F0;

// Copies 0xC0 bytes from source (a1) to destination (self) + 0xE4, 16 bytes per step, word by word when both are 4-aligned and
// byte by byte otherwise; leaves the end addresses in a2/a3, the end in t0 and the last words in v0/v1/self/a1.
GT_FUNCTION(0x08B088F0u, copy_192_byte_block, Void, (Game &game, Ptr<Object_08B088F0> self, Ptr<Object_08B088F0_1> source)) {
    Ptr<Object_08B088F0_destination> destination = address_of(self->destination);
    const u32 end = source + 0xC0u;
    const bool aligned = ((source | destination) & 3u) == 0u;
    u32 from = source;
    u32 last0 = 0u;
    u32 last1 = 0u;
    u32 last2 = 0u;
    u32 last3 = 0u;
    do {
        if (aligned) {
            last0 = word(game, from);
            last1 = word(game, from + 4u);
            last2 = word(game, from + 8u);
            last3 = word(game, from + 0xCu);
            destination->f0 = last0;
            destination->f4 = last1;
            destination->f8 = last2;
            destination->fC = last3;
        } else {
            last0 = unaligned_word(game, from);
            last1 = unaligned_word(game, from + 4u);
            last2 = unaligned_word(game, from + 8u);
            last3 = unaligned_word(game, from + 0xCu);
            put_unaligned(game, destination, last0);
            put_unaligned(game, destination + 4u, last1);
            put_unaligned(game, destination + 8u, last2);
            put_unaligned(game, destination + 0xCu, last3);
        }
        from += 0x10u;
        ++destination;
    } while (from != end);
}

// Allocates a 0x1AC-byte block with 0x08B62344, initialises block+0x10 with 0x08B09F98, stores it at *this and tail-calls 0x08B08AE0(this).
GT_FUNCTION(0x08B09220u, allocate_network_game_information, Word, (Game &game, Ptr<Object_08B08AE0> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B08AE0_object> block = static_cast<u32>(operator_new(game, 0x1ACu));
        func_08B09F98(game, address_of(block->f10));
        self->block = block;
    }
    return clear_network_game_information(game, self);
}

// Copies 0x20 bytes from a1 to a0, then the two words that follow the source (at +0x20 / +0x24) to the destination (+0x20 / +0x24).
GT_FUNCTION(0x08B09298u, copy_ten_words, Word, (Game &game, u32 to, u32 from)) {
    const u32 end = from + 0x20u;
    do {
        const u32 w0 = word(game, from);
        const u32 w1 = word(game, from + 4u);
        const u32 w2 = word(game, from + 8u);
        const u32 w3 = word(game, from + 0xCu);
        put(game, to, w0);
        put(game, to + 4u, w1);
        put(game, to + 8u, w2);
        put(game, to + 0xCu, w3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 next_hi = word(game, from + 4u);
    const u32 next_lo = word(game, from);
    put(game, to + 4u, next_hi);
    put(game, to, next_lo);
    return next_hi;
}

// Locks 0x08D47420 with 0x08B344E0, calls the virtual method at +8 of every object in the list at 0x08D47418 (next at node+8),
// then tail-calls 0x08B3457C(0x08D47420).
GT_FUNCTION(0x08B093D4u, call_method_on_all_objects_2, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, data_all_objects_heap_lock);
        for (Ptr<Object_08B093D4_node> node = g_object_node_list_head; node != 0u; node = node->next) {
            const u32 object = node->f0;
            call_virtual(game, object, 8u, {object});
        }
    }
    gt_libc_page_heap_heap_unlock(game, data_all_objects_heap_lock);
}

// Calls 0x08B09264(a0), then tail-calls 0x08B0957C(a0, a1).
GT_FUNCTION(0x08B09618u, reset_and_copy_nine_words, Word, (Game &game, Ptr<Object_088D4768_1> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        clear_ten_words(game, self);
    }
    return copy_nine_words(game, self, value);
}

// While the word at 0x08D4744C is non-zero: calls 0x08B2EFDC(-1, -1), re-reads the word and, if still non-zero, calls 0x08B09824(a0).
// Returns that word (v0).
GT_FUNCTION(0x08B098A8u, wait_until_flag_clears_2, Word, (Game &game, Ptr<Object_08B09824> handle)) {
    constexpr u32 kFlag = &g_thread_flag;
    GT_FRAME(0x10u);
    u32 flag = word(game, kFlag);
    while (flag != 0u) {
        func_08B2EFDC(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
        flag = word(game, kFlag);
        if (flag == 0u) break;
        update_session_under_lock(game, handle);
        flag = word(game, kFlag);
    }
    return flag;
}

// Builds a record from a1 into a frame buffer with 0x08B09F98(buffer, a1), tests 0x08B09438(a0, buffer), and if it is non-zero
// returns 0x08B096DC(a1, buffer); otherwise returns 0.
GT_FUNCTION(0x08B0A034u, is_local_user_id, Word, (Game &game, u32 self, Ptr<Object_08838DA8_1> other)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D4768_1, buffer, 0u);
    func_08B09F98(game, &buffer);
    const u32 found = func_08B09438(game);
    u32 result = 0u;
    if (found != 0u) result = is_equal_to_3(game, other, pointer_cast<Object_08838DA8_1>(&buffer));
    return result;
}

// Calls 0x08B09DE4(a0, a2). When the flag at 0x08D47348 is set, fills a record {5, a1, 0, -1, -1, 0, 0, 0} in the frame and
// calls 0x08B09538(record). v0 is the flag, or the record call's answer when it ran.
GT_FUNCTION(0x08B0A340u, clear_flag_and_send_event, Void, (Game &game, Ptr<Object_08B09DE4> self, u32 value, u32 a2)) {
    GT_FRAME(0x30u);
    clear_flag_if_value_matches(game, self, a2);
    const u32 flag = g_08D47348;
    if (flag != 0u) {
        const u32 record = frame.at(0u);
        put(game, record, 5u);
        put(game, record + 4u, value);
        put(game, record + 8u, 0u);
        put(game, record + 0xCu, 0xFFFFFFFFu);
        put(game, record + 0x10u, 0xFFFFFFFFu);
        put(game, record + 0x14u, 0u);
        put(game, record + 0x18u, 0u);
        put(game, record + 0x1Cu, 0u);
        invoke_global_handler(game, record);
    }
}

// Under the lock at 0x08D473E8 (0x08B344E0 / 0x08B3457C), returns the object at *(*(a0)+0x110) when non-null with byte +0xAC non-zero,
// else 0.
GT_FUNCTION(0x08B0A5F0u, get_object_if_flagged, Word, (Game &game, Ptr<Object_08B0A5F0> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_session_mutex);
    const Ptr<Object_08B0A5F0_result> object = self->owner->f110;
    Ptr<Object_08B0A5F0_result> result = 0u;
    if (object != 0u && object->is_flagged != 0u) result = object;
    gt_libc_page_heap_heap_unlock(game, &g_session_mutex);
    return result;
}

// Allocates 0x10 bytes with 0x08B2B4D8(0x10, a2) into a0+0xC, calls 0x08B79A88(block, a1, a2), sets byte a0+8 to 1 and word a0+0x10 to a2;
// returns the 0x08B79A88 result.
GT_FUNCTION(0x08B0B154u, copy_into_new_buffer, Void, (Game &game, Ptr<Object_08B0B154> self, Ptr<u8> source, u32 size)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> block = allocate_aligned_with_retry(game, 0x10u, size);
    self->block = block;
    gt_libc_memcpy(game, block, source, size);
    self->f8 = 1u;
    self->size = size;
}

} // namespace gt::game
