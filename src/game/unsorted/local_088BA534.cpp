// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08B9.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_unaligned_word(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) | (u8_at(rt, address + 3u) << 24);
}

// buffer's virtual `slot` reads into a 0x18-byte block and the state bits it set are or-ed in.
u32 stream_extract(Game &game, u32 stream, u32 value, u32 slot) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u32[3], local_4, 4u);
    GT_LOCAL(u32[2], local_10, 0x10u);
    forward_locale_digit_step(game, &local_0, stream, 0u);
    if (local_0 == 0u) {
        return stream;
    }
    local_4[0] = 0u;
    const u32 base = stream + word(game, word(game, stream) - 0xCu);
    const u32 buffer = word(game, base + 0x84u);
    if (buffer == 0u) {
        high_word_before(game, 0xFFFFFFFFu);
        return static_cast<u32>(func_08B5A9FC(game));
    }
    put(game, frame.at(0x18), word(game, base + 0x78u));
    local_10[1] = 0xFFFFFFFFu;
    put(game, frame.at(0x1C), 0xFFFFFFFFu);
    local_10[0] = 0u;
    high_word_before(game, 0xFFFFFFFFu);
    const u32 target = word(game, word(game, buffer) + slot);
    const GuestResult result = call_pointer(game, target, {buffer, frame.at(0x18), address_of(local_10[0]), base, address_of(local_4[0]), value});
    local_4[1] = result.v0;
    local_4[2] = result.v1;
    put(game, frame.at(0x20), result.v0);
    put(game, frame.at(0x24), result.v1);
    const u32 state = local_4[0];
    if (state != 0u) {
        const u32 target_stream = stream + word(game, word(game, stream) - 0xCu);
        Ios_clear(game, target_stream, word(game, target_stream + 0x14u) | state);
    }
    return stream;
}

// `left` when the key is the smaller one or the parent is the header or `force` is set; `copy` is the second member's copy.
u32 tree_insert(Game &game, u32 tree, u32 force, u32 parent, u32 key, u32 copy) {
    const u32 header = tree + 4u;
    u32 left = 1u;
    if (force == 0u && parent != header) left = word(game, key) < word(game, parent + 0x10u) ? 1u : 0u;
    const u32 node = allocate_memory(game, 0x18u, 4u);
    const u32 payload = node + 0x10u;
    if (payload != 0u) {
        Symbol_copy(game, payload, key);
        call_address(game, copy, {node + 0x14u, key + 4u});
    }
    tree_insert_and_rebalance(game, left, node, parent, header);
    put(game, tree + 0x14u, word(game, tree + 0x14u) + 1u);
    return node;
}

// read directly (the 2 as two bytes, the 4 and 8 unaligned), anything else goes to the library copy 0x08B79A88.
void read_and_advance(Game &game, u32 cursor, u32 destination, u32 size) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    const u32 source = word(game, cursor);
    if (size == 2u) {
        put16(game, destination, (u8_at(game, source + 1u) << 8) | u8_at(game, source));
    } else if (size == 1u) {
        put8(game, destination, u8_at(game, source));
    } else if (size == 4u) {
        put(game, destination, (u8_at(game, source) | (u8_at(game, source + 1u) << 8) | (u8_at(game, source + 2u) << 16) | (u8_at(game, source + 3u) << 24)));
    } else if (size == 8u) {
        const u32 low = (u8_at(game, source) | (u8_at(game, source + 1u) << 8) | (u8_at(game, source + 2u) << 16) | (u8_at(game, source + 3u) << 24));
        const u32 high = own_unaligned_word(game, source + 4u);
        put(game, destination, low);
        put(game, destination + 4u, high);
    } else {
        gt_libc_memcpy(game, destination, word(game, cursor), size);
    }
    answer = word(game, cursor) + size;
    put(game, cursor, answer);
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

u32 release_string(Game &game, u32 text, u32 empty, u32 release, u32 block) {
    u32 result = 0u;
    const u32 rep = text - 0xCu;
    if (rep == empty) {
        return empty;
    }
    if (static_cast<s32>((result = exchange_and_add(game, text - 4u, 0xFFFFFFFFu))) <= 0) return call_address(game, release, {rep, block}).v0;
    return result;
}

} // namespace

GT_FUNCTION(0x088BA534u, read_bytes_and_advance, Void, (Game &game, u32 cursor, Ptr<Object_088BA534_1> destination, u32 size)) {
    read_and_advance(game, cursor, destination, size);
}

GT_FUNCTION(0x088F19DCu, read_bytes_and_advance_2, Void, (Game &game, u32 cursor, Ptr<Object_088BA534_1> destination, u32 size)) {
    read_and_advance(game, cursor, destination, size);
}

// 0x08A37510 (a0, source, a2 = a count, a3 = a holder): a2 > 0: a scope 0x08A36FD0(scope, source, a2, a3) gives an object (null-checked), the
// holder's object (+0, null-checked) answers its virtual slot 0xC into a string on the frame (a0 = the string, source = the object),
// 0x08A36E44(scope object, string) takes it, the string is released (empty rep 0x08D74FD0, freed by 0x08B8542C) and the scope closed.
// a2 <= 0 does nothing.
GT_FUNCTION(0x08A37510u, MRText_load, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    GT_FRAME(0x30u);
    if (static_cast<s32>(count) <= 0) return;
    GT_LOCAL(u32, scope, 8u);
    GT_LOCAL(Object_08A36E44_1, text, 4u);
    mRText_holder_from_2(game, &scope, source);
    const Ptr<Object_08A36E44> scoped = scope;
    if (scoped == 0u) gt_core_null_object_check(game);
    holder = Ptr<Object_08A37510_3>(holder)->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {address_of(text), holder});
    func_08A36E44(game, scoped, &text);
    release_string(game, text.string, &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0));
    gt_core_holder_destroy(game, &scope);
}

// 0x08B9355C (a0 = the owner, a1 = a tree node): like 0x08B95120 but each node also releases a shared holder (+0x18): the weak count
// (+8) goes down and at the last one its virtual slot 0xC runs; then the string at +0x10 (empty rep 0x08D75298, freed by 0x08B93554) and
// the node (0x08B35254); the left child (+8) goes on, the right child (+0xC) by recursion first.
GT_FUNCTION(0x08B9355Cu, erase_tree_releasing_shared_holders, Void, (Game &game, Ptr<Object_08B9355C> owner, Ptr<Object_08B9355C_1> node)) {
    GT_FRAME(0x30u);
    while (node != 0u) {
        erase_tree_releasing_shared_holders(game, owner, node->fC);
        const u32 shared = node->f18;
        const Ptr<Object_08B9355C_1> left = node->f8;
        if (shared != 0u && own_count_down(game, shared + 8u)) call_virtual(game, shared, 0xCu, {shared});
        release_string(game, node->f10, data_shared_empty_cell, 0x08B93554u, frame.at(0));
        gt_libc_free(game, node);
        node = left;
    }
}

// The two tree-to-vector walks, the two scope-flag lookups, the two tree inserts, the two member pairs, the two readers, the three float attributes.
GT_FUNCTION(0x08BFE808u, insert_node_for_find_or_insert, Word, (Game &game, Ptr<Object_08BFE808> tree, u32 force, Ptr<Object_08BFE808_2> parent, u32 key)) {
    return tree_insert(game, tree, force, parent, key, 0x08A5D424u);
}

GT_FUNCTION(0x08C25B2Cu, insert_tree_node, Word, (Game &game, Ptr<Object_08BFE808> tree, u32 force, Ptr<Object_08BFE808_2> parent, u32 key)) {
    return tree_insert(game, tree, force, parent, key, 0x08A76ABCu);
}

// 0x08C576B4 .. 0x08C57F58: the stream extraction with the buffer's virtual slot 0x30 / 0x2C / 0x28 / 0x24 / 0x20 / 0x1C / 0x18 / 0x0C.
GT_FUNCTION(0x08C577F0u, extract_from_stream, Word, (Game &game, u32 stream, u32 value)) {
    return stream_extract(game, stream, value, 0x2Cu);
}

GT_FUNCTION(0x08C57E1Cu, extract_from_stream_2, Word, (Game &game, u32 stream, u32 value)) {
    return stream_extract(game, stream, value, 0x18u);
}

GT_FUNCTION(0x08C57F58u, extract_from_stream_3, Word, (Game &game, u32 stream, u32 value)) {
    return stream_extract(game, stream, value, 0x0Cu);
}

} // namespace gt::game
