// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 address, u32 pad) {
    constexpr u32 kStringEmpty = &g_empty_string_sentinel;
    const u32 representation = word(game, address);
    const u32 block = representation - 0xCu;
    if (block == kStringEmpty) return;
    const u32 left = exchange_and_add(game, representation - 4u, 0xFFFFFFFFu);
    if (signed_of(left) > 0) return;
    String_free_block(game, block);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0897A588 / 0x089C9238: the same body with four different constants
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Both are Adhoc natives (config/symbol_addrs.txt: MUpdateContext::unloadGpb and MManager::unloadGpb, registrar 0x08B87108), and
// the two listings differ only in the addresses passed here (a diff of the two `tools.disasm` outputs with the immediates
// masked leaves eight lines, all of them the pair constructor and three constants).
//
// a2 is the mode: 1 takes the first object of the array at a3 (word(a3)), 2 takes both (word(a3) and word(a3 + 4)), anything else
// answers v0 = 2 and touches nothing. Each mode makes a pair (the constructor), a key holder (0x08B85EB8(holder, name, sp + 4)) and
// one smart pointer per object through the object's virtual slot 0xC, merges them with 0x089C9024(pair, first, second), releases
// both strings and destroys the pair (0x08A5B9EC). A null object or pair reports through 0x08A5BB7C and the code goes on.
// v0: the mode that does nothing answers 2, any other mode answers the last callee's v0 (the `addiu v0, zero, 1` at the top is
// overwritten by the pair constructor), so the return contract here is Void, as the commented registration line says.
void unload_gpb(Game &game, u32 source, u32 mode, u32 objects, u32 pair_ctor, u32 empty_pair_message, u32 null_object_message, u32 name) {
    GT_FRAME(0x40u);
    u32 pair_value;
    if (mode == 1u) {
        pair_value = frame.at(0x1Cu);
        GT_LOCAL(Object_08B85EB8, holder, 0x18u);
        GT_LOCAL(u32, result, 0x14u);
        call_address(game, pair_ctor, {pair_value, source});
        const u32 first = word(game, pair_value);
        if (first == 0u) (void)gt_core_null_object_check(game);
        String_from_text(game, &holder, name, frame.at(4u));
        const u32 object = word(game, objects);
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0xCu), {address_of(result), object});
        remove_entry_by_key_parts(game, first, pointer_cast<u32>(&holder), &result);
        release_string(game, address_of(result), frame.at(3u));
        release_string(game, address_of(holder), frame.at(2u));
    } else if (mode == 2u) {
        pair_value = frame.at(0x10u);
        GT_LOCAL(u32, first_holder, 0xCu);
        GT_LOCAL(u32, second_holder, 8u);
        call_address(game, pair_ctor, {pair_value, source});
        const u32 pair_word = word(game, pair_value);
        if (pair_word == 0u) (void)gt_core_null_object_check(game);
        const u32 first = word(game, objects);
        if (first == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, first) + 0xCu), {address_of(first_holder), first});
        const u32 second = word(game, objects + 4u);
        if (second == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, second) + 0xCu), {address_of(second_holder), second});
        remove_entry_by_key_parts(game, pair_word, &first_holder, &second_holder);
        release_string(game, address_of(second_holder), frame.at(1u));
        release_string(game, address_of(first_holder), frame.at(0u));
    } else {
        return;
    }
    gt_core_holder_destroy(game, pair_value);
}

} // namespace

GT_FUNCTION(0x0897A588u, MUpdateContext_unloadGpb, Void, (Game &game, u32, u32 source, u32 mode, u32 objects)) {
    unload_gpb(game, source, mode, objects, 0x089C9C34u, text_08CA3268, text_08CA2F84, table_08C8BDBC);
}

GT_FUNCTION(0x089C9238u, MManager_unloadGpb, Void, (Game &game, u32, u32 source, u32 mode, u32 objects)) {
    unload_gpb(game, source, mode, objects, 0x089C5850u, text_08CA63A0, text_08CA6304, table_08C8CC2C);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089C9CE4: erase by key over the container at a0, with the out-parameter at a1
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the out-parameter (a smart pointer). 0x08A894C8(sp + 0xC, sp + 0x58) makes the iterator at sp + 0xC
// (a null one reports 0x08CA6674) and 0x08A8917C(it, a0, 1) asks whether the key is present: zero jumps straight to the fallback.
// Otherwise 0x08985F2C(sp + 0x20, sp + 0xC) fills the search record; a four-word iterator is built at sp + 0x10
// (0x08CCED90, 0x08D74FDC, -1, a1) and the record's virtual slot 8 runs with (sp + 0x20, sp + 0x10); the string at sp + 0x14 is
// released and 0x08CCD990 stored at sp + 0x10 instead.
//   - word(a1) == 0: nothing is erased and the fallback runs (the result stays 0);
//   - else when the byte at sp + 0x4C is zero: the result is 1 and nothing is erased;
//   - else 0x08AA46C4(sp + 0x10, a0), a key is made at sp + 8 (0x089C9C34; a null one reports 0x08CA63A0) and
//     0x089C8680(key, word(a1), sp + 0x10) erases; the key and the string at sp + 0x10 are released and the result is 1.
// Then the container's virtual slot 0x11C runs (a null container reports 0x08CA6674) and 0x08985FE4(sp + 0x20).
// The fallback: a default is made at sp + 4 (0x089BAC3C(sp + 4, 0x08CF6ED8)), assigned to the out-parameter
// (0x08A5BAD8(a1, word(sp + 4)) unless a1 IS sp + 4) and destroyed, and the result becomes 0. At the end the iterator at sp + 0xC
// is destroyed (the delay slot of the jump to the epilogue sets s0 = sp + 4, unused afterwards) and v0 is the result.
GT_FUNCTION(0x089C9CE4u, load_object_from_file, Word, (Game &game, Ptr<u32> container, Ptr<Object_089C9CE4_1> out)) {
    GT_FRAME(0x1090u);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32[3], local_14, 0x14u);
    GT_LOCAL(u32, iterator, 0xCu);
    const u32 record = frame.at(0x20u);
    u32 result = 0u;   // s1
    u32 settled = 0u;  // s3: the fallback is skipped when this is set
    hFileStream_new_object_for(game, address_of(iterator), frame.at(0x58u));
    const Ptr<Object_08A8917C> it = iterator;
    if (it == 0u) (void)gt_core_null_object_check(game);
    if (open_file_stream_from_path(game, it, container, 1u) != 0u) {
        Class_08CCE1A8_construct_2(game, record, pointer_cast<Object_08985EE8_1>(&iterator));
        local_14[1] = 0xFFFFFFFFu;
        local_10 = methods_08CCED90;
        local_14[0] = &g_empty_string_table;  // `addiu v1, s7, 0xC`
        local_14[2] = out;
        const Ptr<Object_089C9CE4_object> object = word(game, record);
        call_pointer(game, object->callback, {record, address_of(local_10)});
        local_10 = methods_08CCD990;  // the delay slot of the release's first test
        release_string(game, address_of(local_14[0]), frame.at(1u));
        if (out->f0 != 0u) {
            if (u8_at(game, frame.at(0x4Cu)) != 0u) {
                remove_file_extension(game, address_of(local_10), container);
                GT_LOCAL(u32, key, 8u);
                get_shared_manager_singleton(game, address_of(key));
                const Ptr<Object_089C8680> made = key;
                if (made == 0u) (void)gt_core_null_object_check(game);
                set_string_by_key(game, made, out->f0, &local_10);
                gt_core_holder_destroy(game, &key);
                release_string(game, address_of(local_10), frame.at(0u));
            }
            result = 1u;
            settled = 1u;
        }
        const Ptr<Object_089C9CE4_lock> lock = iterator;
        if (lock == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, lock->method_table->f11C, {lock});
        Class_08CCE1A8_destroy(game, record);
    }
    if (settled == 0u) {
        GT_LOCAL(u32, fallback, 4u);
        func_089BAC3C(game, &fallback, &g_empty_holder);
        if (out != address_of(fallback)) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), fallback);
        gt_core_holder_destroy(game, &fallback);
        result = 0u;
    }
    gt_core_holder_destroy(game, &iterator);
    return result;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08A7ED20: insert one record into the map at dest[0x10] from the tree node at word(a3)
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the value handed to the virtual insert, a2 = an argument of the slot-0x100 call, a3 = a pointer whose
// word is the source tree node. When that word is the pointer itself (the empty map's end node) the work is 0x08A7D1F8(container,
// a2) and the function returns its v0.
// Otherwise the node's payload at +8 becomes the key holder at sp + 8 (0x08B88F44), a temporary (0x08A5D438), a pair
// (0x08A69654(pair, key)) inserted with 0x08A7D5FC(container, temporary, pair) and the pair destroyed (0x08A69D68). When
// word(temporary) is zero the rest is skipped. Otherwise a hint holder at sp + 0x10 is made (0x08A76AA0), the temporary is
// dereferenced (its vtable slot 0x1C runs with (temporary, holder, a1)) and, when that holder is non-zero, the destination
// value is assigned (0x08A5BAD8(a1, word(holder)) unless a1 IS the holder), the source node's string is released
// (0x08B60804 / 0x08B8542C) and its 0xC-byte block freed (0x08A5BC54), then the node the slot-0x100 call returns is filled: a
// 0xC-byte block (0x08A5BC20) whose +8 is a copy of the key (0x08B88F44) and whose head goes to 0x08B5C078(block, word(a3)). The
// hint holder is destroyed and the temporary too, and the key holder at sp + 8 is released at the end.
// v0 is the last callee's on every path (call_keep keeps it), which is why the registration below asks for Word.
GT_FUNCTION(0x08A7ED20u, hModule_insert_entries_from_head_node, Void, (Game &game, Ptr<Object_08808D54> self, u32 value_argument, Ptr<Object_089BA6E8_2> second_argument, Ptr<Object_08A7ED20_3> node_pointer)) {
    GT_FRAME(0x50u);
    const Ptr<Object_089613A8> node = node_pointer->node;
    if (node == node_pointer) {  // the empty map's node is the pointer itself
        insert_entries_under_lock(game, self, second_argument);
        return;
    }
    GT_LOCAL(Object_08B88F44, key, 8u);
    GT_LOCAL(u32, temporary, 0xCu);
    GT_LOCAL(Object_08A69654, pair_value, 4u);
    String_copy(game, &key, address_of(node->f8));
    func_08A5D438(game, &temporary);
    set_interned_name(game, &pair_value, address_of(key));
    find_value_through_cache(game, self, address_of(temporary), &pair_value.name);
    Symbol_release(game, &pair_value.name);
    if (temporary != 0u) {
        GT_LOCAL(u32, holder, 0x10u);
        Holder_make_empty(game, address_of(holder));
        const Ptr<Object_08A7ED20_object> object = temporary;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->method_table->f1C, {object, address_of(holder), value_argument});
        if (holder != 0u) {
            if (value_argument != address_of(holder)) (void)gt_core_holder_reset(game, value_argument, holder);
            const Ptr<Object_089613A8> node = node_pointer->node;
            func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            release_string(game, node + 8u, frame.at(1u));
            free_memory(game, node);
            const Ptr<Object_08A7ED20_inserted> inserted = holder;
            if (inserted == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, inserted->method_table->f100, {inserted, value_argument, second_argument, node_pointer});
            const Ptr<Object_089613A8> payload = node_pointer->node;
            const u32 block = allocate_memory(game, 0xCu, 4u);
            if (block + 8u != 0u) (void)String_copy(game, block + 8u, pointer_cast<u32>(&key));
            ListNode_hook(game, block, payload);
        }
        gt_core_holder_destroy(game, &holder);
    }
    gt_core_holder_destroy(game, &temporary);
    release_string(game, address_of(key), frame.at(0u));
}

} // namespace gt::game
