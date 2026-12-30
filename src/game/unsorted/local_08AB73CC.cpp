// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 string, u32 scratch) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    const u32 data = word(game, string);
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

u32 element_at(Game &game, u32 begin, u32 index, u32 name) {
    const u32 element = word(game, begin + index * 4u);
    if (element == 0u) gt_core_null_object_check(game);
    return element;
}

} // namespace

GT_FUNCTION(0x08AB73CCu, Class_08CD5E80_print_member_tree, Void, (Game &game, Ptr<Object_08AB70A4> node, Ptr<Object_08A62908_1> log)) {
    constexpr u32 kFormatNode = text_08CB42B0;
    constexpr u32 kFormatOpen = data_format_open;
    constexpr u32 kChildName = text_08CB4274;
    constexpr u32 kFormatClose = text_08CB42C0;
    constexpr u32 kChainName = text_08CB4250;
    constexpr u32 kFormatChain = text_08CB42C4;
    GT_FRAME(0x60u);

    if (u8_at(game, node + 0x10u) != 0u) {
        GT_LOCAL(u32, name, 0x14u);
        GT_LOCAL(u32, text, 0x10u);
        get_member_type_name(game, address_of(name), pointer_cast<Object_08AB7054_1>(node));
        const u32 name_data = name;
        quote_member_name_if_needed(game, address_of(text), pointer_cast<Object_08AB7004_1>(node));
        print_indented_format(game, log, kFormatNode, name_data, static_cast<u32>(text));
        release(game, address_of(text), frame.at(4u));
        release(game, address_of(name), frame.at(3u));
        if (node->f14 != word(game, node + 0x18u)) {
            print_indented_format(game, log, kFormatOpen);
            func_08A768CC(game, log);
            for (u32 index = 0u; index < ((word(game, node + 0x18u) - node->f14) >> 2); ++index) {
        const Ptr<Object_08AB73CC_child> child = element_at(game, node->f14, index, kChildName);
        const u32 target = child->f0->f18;
        call_pointer(game, target, {child, log});
    }
            func_08A768E0(game, log);
        }
        print_indented_format(game, log, kFormatClose);
        return;
    }

    const u32 chain = frame.at(0x18u);  // begin, end, capacity
    put(game, chain, 0u);
    put(game, chain + 4u, 0u);
    put(game, chain + 8u, 0u);
    forward_to_member_object_2(game, node, chain);
    for (u32 index = 0u; index < ((word(game, chain + 4u) - word(game, chain)) >> 2); ++index) {
        const Ptr<Object_08AAE2D4_1> link = element_at(game, word(game, chain), index, kChainName);
        const u32 name = frame.at(0xCu);
        get_type_name(game, name, link);
        const u32 name_data = word(game, name);
        const Ptr<Object_08AAE224_1> link_again = element_at(game, word(game, chain), index, kChainName);
        GT_LOCAL(u32, text, 8u);
        quote_member_identifier_if_needed(game, address_of(text), link_again);
        print_indented_format(game, log, kFormatChain, name_data, static_cast<u32>(text));
        release(game, address_of(text), frame.at(2u));
        release(game, name, frame.at(1u));
        func_08A768CC(game, log);
    }
    for (u32 index = 0u; index < ((word(game, node + 0x18u) - node->f14) >> 2); ++index) {
        const Ptr<Object_08AB73CC_child_v2> child = element_at(game, node->f14, index, kChildName);
        const u32 target = child->f0->f18;
        call_pointer(game, target, {child, log});
    }
    for (u32 index = 0u; index < ((word(game, chain + 4u) - word(game, chain)) >> 2); ++index) {
        func_08A768E0(game, log);
        print_indented_format(game, log, kFormatClose);
    }
    destroy_four_byte_holder_range(game, word(game, chain), word(game, chain + 4u), frame.at(0u));
    const u32 storage = word(game, chain);
    if (storage != 0u) free_memory(game, storage);
}

} // namespace gt::game
