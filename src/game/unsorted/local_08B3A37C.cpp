// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 bit_reverse(u32 value) {
    u32 result = 0u;
    for (unsigned i = 0; i < 32u; ++i) result |= ((value >> i) & 1u) << (31u - i);
    return result;
}

u32 byte_swap(u32 value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

void release_string(Game &game, u32 chars, u32 frame_address) {
    constexpr u32 kStringEmpty = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == kStringEmpty) return;
    const u32 count = exchange_and_add(game, chars - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(count) > 0) return;
    String_free_block(game, rep);
}

} // namespace

// generate_random_word(state): a generator step. The state word becomes next = state * 17 + 17; the answer mixes the byte-swapped bit reversal r of next: r ^ rotr(r * 257 + 0x101, 16)
// (r * 257 is (r << 8) + r). v1 = r as the instructions leave it.
GT_FUNCTION(0x08B3A37Cu, generate_random_word, Word, (Game &game, Ptr<Object_08B3A37C> state)) {
    const u32 current = state->state;
    const u32 next = (current << 4) + current + 0x11u;
    const u32 r = byte_swap(bit_reverse(next));
    u32 mixed = (r << 8) + r + 0x101u;
    mixed = (mixed >> 16) | (mixed << 16);
    const u32 result = r ^ mixed;
    state->state = next;
    return result;
}

// find_or_insert_string_key(map, key): map operator[] for a string key. write_name_index_lower_bound() answers the lower bound node; when it is not the header (map + 4) and the key does not compare below that node's key
// (gt_libc_memcmp on the lengths' minimum, the length difference breaking a tie) the answer is node + 0x14. Otherwise a temporary key string (String_copy(&temp, key), value word 0) is
// inserted by write_name_index_hinted_insert(map, node, &temp), the temporary is released and the answer is the new node + 0x14.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty temporary string (release_string returns at once) and a release that frees the string (exchange_and_add answering 0 or less: String_free_block(rep, &frame)).
GT_FUNCTION(0x08C338D4u, find_or_insert_string_key, Word, (Game &game, Ptr<Object_0896BF44> map, Ptr<u32> key)) {
    GT_FRAME(0x40u);
    const u32 temp = frame.at(0xCu);
    Ptr<Object_08B5F174> node = write_name_index_lower_bound(game, map, key);
    const Ptr<Object_08B5F174> found = node;
    if (map + 4u != found) {
        const Ptr<Object_08838DA8_1> data = *key;
        u32 difference = word(game, data - 0xCu);
        put(game, frame.at(4u), difference);
        const Ptr<Object_08838DA8_1> node_key = found->entry.f0;
        const u32 node_length = word(game, node_key - 0xCu);
        put(game, frame.at(8u), node_length);
        const u32 shorter = word(game, node_length < difference ? frame.at(8u) : frame.at(4u));
        difference -= node_length;
        const u32 result = gt_libc_memcmp(game, *key, found->entry.f0, shorter);
        if (result != 0u) difference = result;
        if (static_cast<s32>(difference) >= 0) {
            return found + 0x14u;
        }
    }
    String_copy(game, temp, key);
    put(game, frame.at(0x10u), 0u);
    node = write_name_index_hinted_insert(game, map, found, temp);
    release_string(game, word(game, temp), frame.at(0u));
    return node + 0x14u;
}

} // namespace gt::game
