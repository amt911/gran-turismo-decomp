// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

bool release_string(Game &game, u32 text, u32 empty, u32 free_function, u32 scratch) {
    const u32 block = text - 0xCu;
    if (block == empty) return false;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

} // namespace

// 0x08AA0134 (a0 = name, f12 = value): when the name is accepted, builds the object for it and stores the value.
GT_FUNCTION(0x08AA0134u, set_float_global_by_name, Word, (Game &game, u32 name, float value)) {
    float preserved_value = 0.0f;
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    // The original keeps `value` in $f20 across its calls and saves the caller's $f20 in the frame.
    const float caller_preserved_value = preserved_value;
    put(game, frame.at(0x40u), std::bit_cast<u32>(caller_preserved_value));
    preserved_value = value;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&local_8), name, frame.at(1u));
    const u32 accepted = forward_to_global_object(game, &local_8);
    release_string(game, local_8, kEmptyRep, 0x08B8542Cu, frame.at(0u));
    u32 stored = 0u;
    if (accepted != 0u) {
        acquire_initialized_instance(game, address_of(local_C));
        adhoc_new_float_object(game, frame.at(0x10u), 0.0f);
        const u32 owner = local_C;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08AA0134_found> found = get_third_member_after_lock_2(game, owner);
        const u32 container = found->f0;
        if (container == 0u) gt_core_null_object_check(game);
        Symbol_from_text(game, &local_4, name);
        lookup_named_value_by_key(game, container, frame.at(0x10u), address_of(local_4));
        Symbol_release(game, &local_4.symbol);
        const Ptr<Object_08A87814> entry = word(game, frame.at(0x10u));
        if (entry != 0u) {
            func_08A87814(game, entry, value);
            stored = 1u;
        }
        gt_core_holder_destroy(game, frame.at(0x10u));
        gt_core_holder_destroy(game, &local_C);
    }
    preserved_value = caller_preserved_value;
    return stored;
}

} // namespace gt::game
