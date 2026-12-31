// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void construct_copies(Game &game, u32 dest, u32 count, u32 source, u32 construct, u32 step) {
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) call_address(game, construct, {dest, source});
        dest += step;
    } while (count != done);
}

// Shared body of 0x08C3FE50 and 0x08C40D84: a0 = table base, count = entry count (8-byte entries), key = key, which is stored at sp+0.
// `search` finds the first entry in [base, end) for the key; if that entry is not the end and the callee 0x08B35FD8 (entry, key)
// answers 0, the entry is the answer, else 0.
u32 find_keyed_entry(Game &game, u32 base, u32 count, u32 key, u32 search_context, u32 search) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 end = base + (count << 3);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = key;
    u32 result = 0u;
    if (base != 0u) {
        const u32 key_address = frame.at(0u);
        {
            const u32 result = call_address(game, search, {base, end, key_address, search_context}).v0;
            answer = result;
        }
        const u32 hit = answer;
        if (hit != end) {
            const u32 entry_key = word(game, hit);
            const u32 wanted_key = word(game, frame.at(0u));
            {
                const u32 result = gt_libc_strcmp(game, entry_key, wanted_key);
                answer_2 = result;
            }
            if (answer_2 == 0u) result = hit;
        }
    }
    return result;
}

} // namespace

// builds `count` elements of 4 bytes at `dest`, each one from `source`, with Holder_copy_3
GT_FUNCTION(0x08B85A28u, construct_holder_copies, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x08A76ABCu, 4u);
}

// builds `count` elements of 4 bytes at `dest`, each one from `source`, with func_08A1A718
GT_FUNCTION(0x08C02760u, construct_n_copies, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x08A1A718u, 4u);
}

// builds `count` elements of 4 bytes at `dest`, each one from `source`, with func_08A1A718
GT_FUNCTION(0x08C0282Cu, construct_n_copies_2, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x08A1A718u, 4u);
}

// builds `count` elements of 16 bytes at `dest`, each one from `source`, with copy_vec4_over_default_2
GT_FUNCTION(0x08C067F4u, construct_vector4_copies, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x0896418Cu, 0x10u);
}

// builds `count` elements of 16 bytes at `dest`, each one from `source`, with copy_vec4_over_default_2
GT_FUNCTION(0x08C068C0u, construct_vector4_copies_2, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x0896418Cu, 0x10u);
}

// builds `count` elements of 16 bytes at `dest`, each one from `source`, with copy_color_array_storage
GT_FUNCTION(0x08C123F0u, construct_element_copies, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x089FA280u, 0x10u);
}

// builds `count` elements of 16 bytes at `dest`, each one from `source`, with copy_color_array_storage
GT_FUNCTION(0x08C1251Cu, construct_element_copies_2, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x089FA280u, 0x10u);
}

// builds `count` elements of 4 bytes at `dest`, each one from `source`, with Symbol_copy
GT_FUNCTION(0x08C25104u, fill_construct_symbols, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x08A6972Cu, 4u);
}

// builds `count` elements of 4 bytes at `dest`, each one from `source`, with String_copy
GT_FUNCTION(0x08C30D44u, construct_string_copies, Void, (Game &game, u32 dest, u32 count, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    construct_copies(game, dest, count, source, 0x08B88F44u, 4u);
}

// 0x08C3FE50: find_keyed_entry over 0x08C3FDC4.
GT_FUNCTION(0x08C3FE50u, find_keyed_entry_2, Word, (Game &game, u32 base, u32 count, u32 key, u32 search_argument)) {
    return find_keyed_entry(game, base, count, key, search_argument, 0x08C3FDC4u);
}

// 0x08C40D84: find_keyed_entry over 0x08C40CF8.
GT_FUNCTION(0x08C40D84u, find_entry_by_string_key, Word, (Game &game, u32 base, u32 count, u32 key, Ptr<Object_08AF9544_3> search_context)) {
    return find_keyed_entry(game, base, count, key, search_context, 0x08C40CF8u);
}

} // namespace gt::game
