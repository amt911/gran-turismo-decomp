// Functions that share the helpers of this file.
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
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
        call_address(game, free_function, {block, scratch});
    return true;
}

} // namespace

// 0x08AA0134 (a0 = name, f12 = value): when the name is accepted, builds the object for it and stores the value.
GT_FUNCTION(0x08AA0134u, func_08AA0134, Word, (Game &game, Ptr<u8> name, float value)) {
    float kept_f20 = 0.0f;
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    Frame frame(game, 0x50u);
    // The original keeps `value` in $f20 across its calls and saves the caller's $f20 in the frame.
    const float saved_f20 = kept_f20;
    put(game, frame.at(0x40u), std::bit_cast<u32>(saved_f20));
    kept_f20 = value;
    func_08B85EB8(game, frame.at(8u), name, frame.at(1u));
    const u32 accepted = func_08A69530(game, frame.at(8u));
    release_string(game, word(game, frame.at(8u)), kEmptyRep, 0x08B8542Cu, frame.at(0u));
    u32 stored = 0u;
    if (accepted != 0u) {
        func_08A9DD14(game, frame.at(0xCu));
        adhoc_new_float_object(game, frame.at(0x10u), 0.0f);
        const u32 owner = word(game, frame.at(0xCu));
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08AA0134_found> found = func_08A9BD30(game, owner);
        const u32 container = found->f0;
        if (container == 0u) gt_core_null_object_check(game);
        func_08A69B3C(game, frame.at(4u), name);
        func_08A7BFD0(game, container, frame.at(0x10u), frame.at(4u));
        func_08A69D68(game, frame.at(4u));
        const Ptr<Object_08A87814> entry = word(game, frame.at(0x10u));
        if (entry != 0u) {
            func_08A87814(game, entry, value);
            stored = 1u;
        }
        gt_core_holder_destroy(game, frame.at(0x10u));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
    kept_f20 = saved_f20;
    return stored;
}

} // namespace gt::game
