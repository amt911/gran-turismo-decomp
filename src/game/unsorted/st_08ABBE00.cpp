// Structured rewrites of functions from 08ABBE00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the virtual method at +0x3C of the object held by `holder` (a0) with (object, holder, x) where x is a1;
// returns 0 when `holder` is null or holds a null object.
GT_FUNCTION(0x08ABBE00u, get_voice_from_holder, Word, (Game &game, Ptr<Object_08ABBE00> holder, u32 x)) {
    if (holder == 0u) {
        return 0u;
    }
    const u32 object = holder->held_voice;
    if (object == 0u) {
        return 0u;
    }
    return call_slot(game, object, 0x3Cu, {object, holder, x}).v0;
}

// Walks the list headed at 0x08D7718C (next at +0, object at +4); for each object calls its virtual slot 0x24 with
// (object, self = a0, key = key_word & 0xFF) and returns the first nonzero result, or 0 when none is.
GT_FUNCTION(0x08ABC318u, find_first_handler_result, Word, (Game &game, u32 self, u32 key_word)) {
    const u32 key = key_word & 0xFFu;
    GT_FRAME(0x10u);
    Ptr<Object_08ABC318_node> node = g_handlers_list_head;
    while (node != 0u) {
        const u32 object = node->f4;
        const u32 result = call_virtual(game, object, 0x24u, {object, self, key}).v0;
        if (result != 0u) {
            return result;
        }
        node = node->next;
    }
    return 0u;
}

// Returns the object cached at 0x08CFFADC, creating it with 0x08B1D7F0(0x08CB43D0, 0x08CB43E4) on first use; when the
// object is null or 0x08B35FD8(object, 0x08CB43E8) is 0 answers 0, else tail-calls 0x08B77BFC(object, 0x08CB43E8).
GT_FUNCTION(0x08ABD79Cu, get_svn_revision, Word, (Game &game)) {
    u32 result = 0u;
    bool ready = false;
    Ptr<u8> cached = 0u;
    {
        GT_FRAME(0x10u);
        Ptr<u8> object = g_svn_revision;
        if (object == 0u) {
            object = get_string_or_default(game, text_08CB43D0, data_svn_revision_default);
            g_svn_revision = object;
            cached = object;
            if (object == 0u) {
                return 0u;
            }
        }
        if ((result = gt_libc_strcmp(game, object, text_08CB43E8)) == 0u) {
            return 0u;
        }
        cached = object;
        ready = true;
    }
    if (ready) return func_08B77BFC(game, pointer_cast<s8>(cached));
    return result;
}

// Forwards `self` and `second` to the virtual slot 0x10 of *self, with a pointer to a block of the other six words (also passed as
// the first stack argument).
GT_FUNCTION(0x08ABDEECu, forward_args_as_block, Word, (Game &game, u32 self, u32 second, u32 word0, u32 word1, u32 word2, u32 word3, u32 word4, u32 word5)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, stack_argument, 0u);
    GT_LOCAL(u32[6], args, 0x28u);
    args[0] = word0;
    args[1] = word1;
    args[2] = word2;
    args[3] = word3;
    args[4] = word4;
    args[5] = word5;
    stack_argument = address_of(args[0]);
    return call_virtual(game, self, 0x10u, {self, second, address_of(args[0])}).v0;
}

// Formats the 64-bit seconds (a0:a1) into buffer (a2) of size (a3) bytes: zero copies `size` bytes of the text at 0x08C906BC
// (0x08B7C830); else the date/time from 0x08B1B740 (date: year low half, month/day high bytes; time: hour/minute low
// bytes) goes to 0x08B3767C with format 0x08CB468C (year, month, day, hour, minute) or, when 0x08B49688(word at
// 0x08D69524) is nonzero, 0x08CB46A8 (day, month, year, hour, minute).
GT_FUNCTION(0x08ABE778u, format_short_date_time, Void, (Game &game, u32 low, u32 high, Ptr<u8> buffer, u32 size)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    if ((low | high) == 0u) {
        frame.close();
        libc_strncpy(game, buffer, table_date_time_format, size);
        return;
    }
    const u64 both = convert_seconds_to_date_time(game, low, high);
    const u32 date = static_cast<u32>(both);
    const u32 time = static_cast<u32>(both >> 32);
    const u32 year = static_cast<u32>(static_cast<s32>(static_cast<s16>(date & 0xFFFFu)));
    const u32 month = (date >> 16u) & 0xFFu;
    const u32 day = date >> 24u;
    const u32 hour = time & 0xFFu;
    const u32 minute = (time >> 8u) & 0xFFu;
    local_0 = date;
    local_4 = time;
    local_10 = date;
    local_14 = time;
    if (func_08B49688(game, g_language_setting->language_index) != 0u)
        { frame.close(); gt_libc_snprintf(game, buffer, size, text_08CB46A8, day, month, year, hour, minute); }
    else
        { frame.close(); gt_libc_snprintf(game, buffer, size, text_08CB468C, year, month, day, hour, minute); }
}

// Tree lookup in the list at self (a0) + 0x144 for key (a1): node = 0x08ABF868(list, key); no node ends in
// 0x08ABF770(list, node, key); key's halfword at +6 below node's +6 ends in 0x08ABF7D4(list, key); else the chain is
// walked with 0x08ABF6F0(list, node) until the next node is null or has its +6 above key's +6, ending in 0x08ABF770.
GT_FUNCTION(0x08ABEA40u, insert_node_sorted_3, Word, (Game &game, Ptr<Object_08ABEA40> self, Ptr<Object_08ABEA40_1> key)) {
    Ptr<Object_08ABEA40_1> result = 0u;
    const Ptr<Object_08ABF770> list = address_of(self->list);
    bool insert_after = false;
    Ptr<Object_08ABEA40_1> node = 0u;
    {
        GT_FRAME(0x10u);
        node = (result = func_08ABF868(game, pointer_cast<Object_08ABF6E0>(list)));
        if (node != 0u) {
            if (u32(key->sort_key) < u32(node->sort_key)) {
                frame.close();
                return func_08ABF7D4(game, list, key);
            }
            for (;;) {
                const Ptr<Object_08ABEA40_1> next = func_08ABF6F0(game, pointer_cast<Object_08ABF6E0>(list), node); result = next;
                if (next == 0u) break;
                if (u32(key->sort_key) < u32(next->sort_key)) break;
                node = next;
            }
        }
        insert_after = true;
    }
    if (insert_after) return insert_node_after(game, list, node, key);
    return result;
}

// Locks self+0xC (0x08B344E0), calls 0x08B1FBAC(self, arg); when nonzero also 0x08B1FA64(self, arg) and
// 0x08ABFDD0(self, arg); then unlocks self+0xC (0x08B3457C).
GT_FUNCTION(0x08ABFE9Cu, reposition_node_if_listed, Word, (Game &game, u32 self, Ptr<Object_0886B5A4> arg)) {
    const u32 lock = self + 0xCu;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (is_node_in_list(game, pointer_cast<Object_08B1FBAC>(Ptr<Object_08ABFE9C>(self)), arg) != 0u) {
            remove_node_locked(game, self, arg);
            insert_sorted_by_key(game, pointer_cast<Object_08ABFDD0>(Ptr<Object_08ABFE9C>(self)), arg);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Allocates 0x138 bytes (0x08B62344), constructs an object in them (0x08B0E008; vtable 0x08CD64B8, sub-object at +0xF8
// built by 0x08B0CDC8 with vtable 0x08CD64E8), sets up with 0x08B0EA48(object, self = a0). On success stores vtable
// 0x08AC0248 at +0x30, flag 1 at +0x68, a1 at +0x130 and a2 at +0x134 and returns the object; else calls slot 4 of
// the object and returns 0.
GT_FUNCTION(0x08AC0674u, create_and_open_object, Word, (Game &game, u32 self, u32 first, Ptr<Object_088AFBA4> second)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AC0248_1> object = static_cast<u32>(operator_new(game, 0x138u));
    Class_08CD7C38_construct(game, pointer_cast<Object_08B0DC34>(object));
    const Ptr<Object_08C3C65C> part = address_of(object->child_list);
    object->method_table = pointer_cast<Object_08B0E358_table>(methods_08CD64B8);
    Class_08CD7B68_construct_3(game, pointer_cast<Object_08B0C23C>(part));
    part->f18 = 0x08AC0290u;
    part->f1C = 0u;
    part->method_table = methods_08CD64E8;
    object->callback = 0u;
    object->callback_context = 0u;
    if (func_08B0EA48(game, object, self) != 0u) {
        object->lock.node.f0 = 0x08AC0248u;
        put8(game, object + 0x68u, 1u);
        object->callback = first;
        object->callback_context = second;
        object->lock.node.f4 = 0u;
        return object;
    }
    call_virtual(game, object, 4u, {object});
    return 0u;
}

// Forwards (a0, a1, a2) to 0x08AC2C8C with the global 0x08CFFB80 as its first argument.
GT_FUNCTION(0x08AC0880u, forward_with_global_object, Word, (Game &game, u32 first, u32 second, Ptr<Object_08AC0880_2> third)) {
    return func_08AC2C8C(game, &g_global_request_object, first, second, third);
}

// Forwards (a0, a1, a2, a3, fifth_word & 0xFF) to 0x08AC0F08 with the global 0x08CFFB80 as its first argument.
GT_FUNCTION(0x08AC0A14u, submit_global_request, Word, (Game &game, u32 first, Ptr<Object_08AC04B4_4> second, u32 third, Ptr<Object_08AC0880_2> fourth, u32 fifth_word)) {
    const u32 fifth = fifth_word & 0xFFu;
    return submit_request(game, &g_global_request_object, first, second, third, fourth, fifth);
}

} // namespace gt::game
