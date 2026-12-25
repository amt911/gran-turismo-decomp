// Structured rewrites of functions from 088046AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088046AC {

using namespace gt::game::structured;

namespace {

// The record 0x08A57854 finds for `text` (through the holder at `holder`): the node's +0x1C, or else the +0xC of its +0x18.
static u32 find_record_000(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 text) {
    call(rt, ctx, 0x08A57854u, {holder, text});
    const u32 node = word(rt, holder);
    if (node == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DD8u});
    u32 record = word(rt, node + 0x1Cu);
    if (record == 0u) {
        const u32 inner = word(rt, node + 0x18u);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DBCu});
        record = word(rt, inner + 0xCu);
    }
    call(rt, ctx, guest::holder_destroy, {holder});
    return record;
}

} // namespace

// Static constructor / destructor of 21 script bindings: `initialize` (a0) 1 registers them, 0 destroys them; only for
// `priority` (a1) 0xFFFF.
void func_088046AC(Runtime &rt, AllegrexContext &ctx) {
    struct Binding {
        u32 object, name, label;
    };
    static constexpr Binding bindings[] = {
        {0x08CE1770u, 0x08C97760u, 0x08C97768u}, {0x08CE1748u, 0x08C97760u, 0x08C97774u},
        {0x08CE1720u, 0x08C97784u, 0x08C97788u}, {0x08CE16F8u, 0x08C977A0u, 0x08C977ACu},
        {0x08CE16D0u, 0x08C977A0u, 0x08C977C0u}, {0x08CE16A8u, 0x08C977A0u, 0x08C977D4u},
        {0x08CE1680u, 0x08C977E8u, 0x08C977F4u}, {0x08CE1658u, 0x08C977E8u, 0x08C9780Cu},
        {0x08CE1630u, 0x08C977E8u, 0x08C97824u}, {0x08CE1608u, 0x08C9783Cu, 0x08C97860u},
        {0x08CE15E0u, 0x08C9786Cu, 0x08C97870u}, {0x08CE15B8u, 0x08C9786Cu, 0x08C97880u},
        {0x08CE1590u, 0u, 0x08C97890u},          {0x08CE1568u, 0x08C978A0u, 0x08C978A4u},
        {0x08CE1540u, 0x08C978B8u, 0x08C978C0u}, {0x08CE1518u, 0x08C9786Cu, 0x08C978D0u},
        {0x08CE14F0u, 0x08C978E0u, 0x08C978E4u}, {0x08CE14C8u, 0x08C978F4u, 0x08C978FCu},
        {0x08CE14A0u, 0x08C97910u, 0x08C97918u}, {0x08CE1478u, 0x08C97928u, 0x08C97930u},
        {0x08CE1450u, 0x08C9793Cu, 0x08C97958u},
    };
    constexpr u32 kCount = 21u;
    constexpr u32 kOwner = 0x08D68A94u;
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if ((initialize != 1u && initialize != 0u) || priority != 0xFFFFu) {
        give(ctx, 0xFFFFu);
        return;
    }
    if (initialize == 1u) {
        const Binding &last = bindings[kCount - 1u];
        {
            GuestFrame frame(ctx, 0x10u);
            give(ctx, 0xFFFFu);
            for (u32 index = 0u; index < kCount; ++index) {
                const Binding &binding = bindings[index];
                const u32 value = binding.object + 0x18u;
                if (binding.name == 0u) call(rt, ctx, 0x08B1D4DCu, {value, 2u});
                else call(rt, ctx, 0x08B1D5B0u, {value, binding.name});
                // The last one is bound by the tail call.
                if (index + 1u < kCount) call(rt, ctx, 0x08B1DDECu, {binding.object, kOwner, binding.label, value});
            }
        }
        tail_call(ctx, 0x08B1DDECu, {last.object, kOwner, last.label, last.object + 0x18u});
    } else {
        {
            GuestFrame frame(ctx, 0x10u);
            give(ctx, 0xFFFFu);  // the destructors write no v0
            for (u32 index = 0u; index + 1u < kCount; ++index) call(rt, ctx, 0x08B1DE1Cu, {0x08CE1450u + index * 0x28u});
        }
        tail_call(ctx, 0x08B1DE1Cu, {0x08CE1770u});
    }
}

// Takes a new item into the global holder 0x08CE28A0, then hands it one string per entry of the word array that
// 0x08B36284 returns (0x08B36278 entries).
void func_08805578(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kItemHolder = 0x08CE28A0u;
    constexpr u32 kEmptyString = 0x08D74FD0u;
    GuestFrame frame(ctx, 0x40u);
    const u32 temporary = frame.at(0x8u);
    call(rt, ctx, 0x08A9DD14u, {temporary});
    call(rt, ctx, guest::holder_reset, {kItemHolder, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
    const s32 count = signed_of(call(rt, ctx, 0x08B36278u));
    const u32 list = call(rt, ctx, 0x08B36284u);
    const u32 string = frame.at(0x4u);
    for (s32 index = 0; index < count; ++index) {
        const u32 item = word(rt, kItemHolder);
        if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08C97C9Cu});
        call(rt, ctx, 0x08B85EB8u, {string, word(rt, list + static_cast<u32>(index) * 4u), frame.at(0x1u)});
        call(rt, ctx, 0x08A9C650u, {item, string});
        const u32 text = word(rt, string);
        const u32 header = text - 0xCu;
        give(ctx, text);
        if (header != kEmptyString && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0x0u)});
        }
    }
    call(rt, ctx, 0x08A5BCF4u);
}

// (out, source, count, args): asks args[0] (virtual +0x50) for a kind below 0x5A, builds an object for it through the
// virtual +0x9C / +0x84 methods and stores it in the holder `out`. Nothing happens when count <= 0.
void func_0880602C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (count <= 0) return;
    const u32 provider = word(rt, args);
    if (provider == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const u32 table = word(rt, provider);
    const u32 get_key = word(rt, table + 0x50u);
    give_pair(ctx, get_key, table);
    const u64 key = call_wide(rt, ctx, get_key, {provider});
    const s32 kind = signed_of(call(rt, ctx, 0x08930204u, {static_cast<u32>(key), static_cast<u32>(key >> 32)}));
    if (kind < 0) return;
    if (kind >= 0x5A) {
        give(ctx, 0u);
        return;
    }
    const u32 name = frame.at(0x0u);
    const u32 pointer = frame.at(0x4u);
    const u32 wrapper = frame.at(0x8u);
    const u32 unit_holder = frame.at(0xCu);
    const u32 made_holder = frame.at(0x10u);
    const u32 result_holder = frame.at(0x14u);
    give(ctx, 1u);
    call(rt, ctx, 0x08A57854u, {unit_holder, source});
    const u32 unit = word(rt, unit_holder);
    if (unit == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DD8u});
    const u32 unit_table = word(rt, unit);
    const u32 make = word(rt, unit_table + 0x9Cu);
    give(ctx, unit_table);
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08C97DE4u});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A76ACCu, {block});
    put(rt, block, 0x08CB6B88u);
    give(ctx, 0x08CB6B88u);
    call(rt, ctx, 0x08A6972Cu, {block + 0x14u, name});
    put(rt, pointer, block);
    call(rt, ctx, 0x08A76AB4u, {wrapper, pointer});
    call(rt, ctx, 0x08A69D68u, {name});
    call(rt, ctx, make, {made_holder, unit, wrapper});
    const u32 made = word(rt, made_holder);
    if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const u32 made_table = word(rt, made);
    const u32 build = word(rt, made_table + 0x84u);
    give_pair(ctx, made_table, build);
    call(rt, ctx, build, {result_holder, made, static_cast<u32>(kind)});
    if (out != result_holder) call(rt, ctx, guest::holder_reset, {out, word(rt, result_holder)});
    call(rt, ctx, guest::holder_destroy, {result_holder});
    call(rt, ctx, guest::holder_destroy, {made_holder});
    call(rt, ctx, guest::holder_destroy, {wrapper});
    call(rt, ctx, guest::holder_destroy, {unit_holder});
}

// (out, text, count, holder): adds the amount of the holder's object (virtual +0x3C) to the counter of the record for
// `text`, capped at 100, updates its level and stores the counter as an integer object in `out`. Nothing if count <= 0.
void func_08806408(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    const u32 source = word(rt, holder);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const u32 amount = call_virtual(rt, ctx, source, 0x3Cu, {source});
    const u32 record = find_record_000(rt, ctx, frame.at(0x4u), text);
    const u32 level = word(rt, record);
    u32 counter = word(rt, record + 4u);
    if (level != 0u) {
        counter += amount;
        put(rt, record + 4u, counter);
        if (signed_of(counter) >= 100) {
            counter = 100u;
            put(rt, record + 4u, counter);
            put(rt, record, 0u);
        } else if (signed_of(counter) >= 60) {
            put(rt, record, 1u);
        } else if (signed_of(counter) >= 30) {
            put(rt, record, 2u);
        } else if (signed_of(counter) >= 15) {
            put(rt, record, 3u);
        }
    }
    const u32 integer = frame.at(0x0u);
    call(rt, ctx, guest::new_integer_object, {integer, counter});
    if (out != integer) call(rt, ctx, guest::holder_reset, {out, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});
}

// (out, text, count, pair): with count >= 2, offers the values of the two objects in `pair` (virtual +0x3C) as new minima
// of the record for `text`; `out` receives what changed: 3 the first minimum, 1 only the second, 0 nothing.
void func_08806730(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const s32 value = signed_of(call_virtual(rt, ctx, first, 0x3Cu, {first}));
    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08C97DA8u});
    const s32 rank = signed_of(call_virtual(rt, ctx, second, 0x3Cu, {second}));
    const u32 record = find_record_000(rt, ctx, frame.at(0x4u), text);
    const s32 best = s32_at(rt, record);
    const bool new_value = best < 0 || (value >= 0 && value < best);
    if (new_value) put(rt, record, static_cast<u32>(value));
    const bool new_rank = rank < s32_at(rt, record + 4u);
    if (new_rank) put(rt, record + 4u, static_cast<u32>(rank));
    u32 changes = new_value ? 3u : 0u;
    if (new_rank) changes |= 1u;
    const u32 integer = frame.at(0x0u);
    call(rt, ctx, guest::new_integer_object, {integer, changes});
    if (out != integer) call(rt, ctx, guest::holder_reset, {out, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});
}

} // namespace st_088046AC
} // namespace gt::game

GT_DECOMP(0x088046ACu, gt::game::st_088046AC::func_088046AC, gt::ReturnKind::Word);
GT_DECOMP(0x08805578u, gt::game::st_088046AC::func_08805578, gt::ReturnKind::Word);
GT_DECOMP(0x0880602Cu, gt::game::st_088046AC::func_0880602C, gt::ReturnKind::Word);
GT_DECOMP(0x08806408u, gt::game::st_088046AC::func_08806408, gt::ReturnKind::Word);
GT_DECOMP(0x08806730u, gt::game::st_088046AC::func_08806730, gt::ReturnKind::Word);
