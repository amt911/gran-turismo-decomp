// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct Registration {
    u32 factory;
    u32 value_source;
    u32 table;
};

u32 call_factory(Game &game, u32 address) {
    switch (address) {
    case 0x08B9BFC0u: return func_08B9BFC0(game);
    case 0x08B9BED0u: return func_08B9BED0(game);
    case 0x08BB9194u: return func_08BB9194(game);
    case 0x08BBD42Cu: return func_08BBD42C(game);
    default: return func_08BBD4A4(game);
    }
}

u32 call_value_source(Game &game, u32 address) {
    switch (address) {
    case 0x08B9BF48u: return func_08B9BF48(game);
    case 0x08B9BFC0u: return func_08B9BFC0(game);
    default: return func_08BBD4A4(game);
    }
}

u32 register_chain(Game &game, const Registration (&chain)[5], u32 mode, u32 selector) {
    if (mode != 1u) return 1u;
    if (selector != 0xFFFFu) return 0xFFFFu;
    u32 last_table = 0u;
    for (const Registration &entry : chain) {
        const u32 object = call_factory(game, entry.factory);
        const u32 value = call_value_source(game, entry.value_source);
        put(game, object + 8u, value);
        last_table = entry.table;
        put(game, object + 4u, last_table);
    }
    return last_table;
}

void scan_records(Game &game, u32 self, u32 owner, u32 key, u32 target) {
    const u32 pending = word(game, self + 0x18u);
    if (pending != 0u) return;
    const u32 record = get_slot_selected_object(game, owner, key);
    if (record == 0u) return;
    const u32 count = word(game, record + 0x10u);
    if (static_cast<s32>(count) <= 0) return;
    const float status = get_wrapped_difference_2(game, target, 0u, 0.0f, float_at(game, self));
    const float scaled = (static_cast<float>(static_cast<s32>(word(game, record + 0x10u))) / 3.6f) * 3.0f;
    if (!(status <= scaled)) return;
    const u32 first = RaceParameter_start_type(game, owner + 4u);
    if (first == 1u) {
        put(game, record + 0x10u, 0u);
        return;
    }
    const u32 second = RaceParameter_start_type(game, owner + 4u);
    if (second != 6u) return;
    if (is_mask_bit_set_2(game, owner, key) == 0u) return;
    const u32 n = func_088D9F80(game, owner);
    if (static_cast<s32>(n) <= 0) return;
    for (u32 i = 0u; i < n; ++i) {
        const u32 last = get_slot_selected_object(game, owner, i);
        if (last != 0u) put(game, last + 0x10u, 0u);
    }
}

} // namespace

// 0x088D12AC (a0 = self, a1 = owner, a2 = key, a3 = target): see scan_records.
GT_FUNCTION(0x088D12ACu, scan_records_2, Void, (Game &game, Ptr<Object_0888C228_1> self, Ptr<Object_08865F04_2> owner, u32 key, Ptr<Object_08898918_1> target)) {
    GT_FRAME(0x20u);
    scan_records(game, self, owner, key, target);
}

// Registers the five factories when mode is 1 and selector is 0xFFFF; returns the last table or the failed check value.
GT_FUNCTION(0x088FBE8Cu, register_five_factories, Word, (Game &game, u32 mode, u32 selector)) {
    GT_FRAME(0x10u);
    static constexpr Registration kChain[5] = {
        {0x08B9BFC0u, 0x08B9BF48u, text_08CA0D30},
        {0x08B9BED0u, 0x08B9BFC0u, text_08CA0D3C},
        {0x08BB9194u, 0x08B9BF48u, text_08CA0D58},
        {0x08BBD4A4u, 0x08B9BF48u, text_08CA0D64},
        {0x08BBD42Cu, 0x08BBD4A4u, text_08CA0D70}};
    return register_chain(game, kChain, mode, selector);
}

// Registers the five factories when mode is 1 and selector is 0xFFFF; returns the last table or the failed check value.
GT_FUNCTION(0x089004E4u, register_five_factories_2, Word, (Game &game, u32 mode, u32 selector)) {
    GT_FRAME(0x10u);
    static constexpr Registration kChain[5] = {
        {0x08B9BFC0u, 0x08B9BF48u, text_08CA1264},
        {0x08B9BED0u, 0x08B9BFC0u, text_08CA1270},
        {0x08BB9194u, 0x08B9BF48u, text_08CA128C},
        {0x08BBD4A4u, 0x08B9BF48u, text_08CA1298},
        {0x08BBD42Cu, 0x08BBD4A4u, text_08CA12A4}};
    return register_chain(game, kChain, mode, selector);
}

// Registers the five factories when mode is 1 and selector is 0xFFFF; returns the last table or the failed check value.
GT_FUNCTION(0x08906670u, register_five_factories_3, Word, (Game &game, u32 mode, u32 selector)) {
    GT_FRAME(0x10u);
    static constexpr Registration kChain[5] = {
        {0x08B9BFC0u, 0x08B9BF48u, text_08CA166C},
        {0x08B9BED0u, 0x08B9BFC0u, text_08CA1678},
        {0x08BB9194u, 0x08B9BF48u, text_08CA1694},
        {0x08BBD4A4u, 0x08B9BF48u, text_08CA16A0},
        {0x08BBD42Cu, 0x08BBD4A4u, text_08CA16AC}};
    return register_chain(game, kChain, mode, selector);
}

} // namespace gt::game
