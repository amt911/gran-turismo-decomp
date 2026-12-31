// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Pair {
    u32 low;
    u32 high;
};

Pair call_pair(Game &game, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_address(game, target, arguments, {});
    return {result.v0, result.v1};
}

u32 call_keep(Game &game, u32 target, std::initializer_list<u32> arguments) {
    return call_pair(game, target, arguments).low;
}

Pair call_checked_slot(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    constexpr u32 kNullText = text_08C9BD48;
    if (object == 0u) call_keep(game, 0x08A5BB7Cu, {kNullText});
    const u32 table = word(game, object);
    const u32 method = word(game, table + slot);
    return call_pair(game, method, arguments);
}

void release_string(Game &game, u32 slot, u32 flag) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 characters = word(game, slot);
    const u32 rep = characters - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_keep(game, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) > 0) return;
    call_keep(game, 0x08B8542Cu, {rep, flag});
}

} // namespace

GT_FUNCTION(0x0883ED54u, MSpecDB_createCarsRandomly, Void, (Game &game, u32 result_slot, s32 argc, Ptr<Object_0883ED54_2> argv)) {
    constexpr u32 kNullText = text_08C9BD48;
    GT_FRAME(0x60u);
    if (argc < 2) return;

    GT_LOCAL(u32, picks_ref, 8u);
    const u32 pick_count = call_checked_slot(game, argv->f4, 0x3Cu, {argv->f4}).low;
    call_keep(game, 0x08A98C1Cu, {address_of(picks_ref), pick_count});
    const u32 source = argv->source;
    const s32 size = static_cast<s32>(call_checked_slot(game, source, 0x7Cu, {source}).low);
    const Ptr<Object_0883ED54_cursor> pairs = call_keep(game, 0x08B6461Cu, {static_cast<u32>(size) << 3});
    u32 kept = 0u;

    Ptr<Object_0883ED54_cursor> cursor = pairs;
    for (s32 index = 0; index < size; ++index) {
        GT_LOCAL(u32, element_ref, 0xCu);
        const u32 list = argv->source;
        call_checked_slot(game, list, 0x84u, {address_of(element_ref), list, static_cast<u32>(index)});
        u32 element = element_ref;
        if (element == 0u) call_keep(game, 0x08A5BB7Cu, {kNullText});
        const u32 string_class = call_keep(game, 0x08A6BF34u, {});
        Pair key{};
        if (call_keep(game, 0x08A76F20u, {element, string_class}) == 0u) {
            element = element_ref;
            key = call_checked_slot(game, element, 0x50u, {element});
        } else {
            element = element_ref;
            GT_LOCAL(u32, text_ref, 0x10u);
            call_checked_slot(game, element, 0x0Cu, {address_of(text_ref), element});
            key = {0xFFFFFFFFu, 0xFFFFFFFFu};
            if (word(game, text_ref - 0xCu) != 0u) {
                const u32 owner = argv->source;
                const u32 owner_text_ref = frame.at(0x14u);
                call_checked_slot(game, owner, 0x0Cu, {owner_text_ref, owner});
                key = call_pair(game, 0x08930170u, {word(game, owner_text_ref)});
                release_string(game, owner_text_ref, frame.at(1u));
            }
            release_string(game, address_of(text_ref), frame.at(0u));
        }
        if (key.low != 0xFFFFFFFFu || key.high != 0xFFFFFFFFu) {
            cursor->low = key.low;
            cursor->high = key.high;
            ++cursor;
            ++kept;
        }
        call_keep(game, 0x08A5B9ECu, {address_of(element_ref)});
    }

    const u32 count = static_cast<u32>(pick_count);
    const Ptr<Object_0883ED54_chosen> chosen = call_keep(game, 0x08B6461Cu, {count << 3});
    const Ptr<u32> weights = call_keep(game, 0x08B6461Cu, {count << 2});
    const u32 drawn = call_keep(game, 0x0893156Cu, {pairs, kept, chosen, weights, count, 0u});
    if (drawn != 0u) {
        for (s32 index = 0; index < static_cast<s32>(count); ++index) {
            const Ptr<Object_0883ED54_array> array = picks_ref;
            const u32 slot = array->elements + 4u * static_cast<u32>(index);
            GT_LOCAL(u32, object_ref, 4u);
            call_keep(game, 0x0884CC18u, {address_of(object_ref), 0u, chosen[index].f0,
                       chosen[index].f4, weights[index]});
            if (slot != address_of(object_ref)) call_keep(game, 0x08A5BAD8u, {slot, object_ref});
            call_keep(game, 0x08A5B9ECu, {address_of(object_ref)});
        }
    }
    if (weights != 0u) call_keep(game, 0x08B61FC0u, {weights});
    if (chosen != 0u) call_keep(game, 0x08B61FC0u, {chosen});
    if (pairs != 0u) call_keep(game, 0x08B61FC0u, {pairs});
    if (result_slot != address_of(picks_ref)) call_keep(game, 0x08A5BAD8u, {result_slot, picks_ref});
    call_keep(game, 0x08A5B9ECu, {address_of(picks_ref)});
}

} // namespace gt::game
