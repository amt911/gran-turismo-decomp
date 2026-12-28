// Structured rewrites of functions from 088046AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088046AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088046AC;

// Static constructor / destructor of 21 script bindings: `initialize` (a0) 1 registers them, 0 destroys them; only for
// `priority` (a1) 0xFFFF.
GT_FUNCTION(0x088046ACu, func_088046AC, Void, (Game &game, u32 initialize, u32 priority)) {
    struct Binding {
        u32 object;
        u32 name;
        u32 label;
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
    if ((initialize != 1u && initialize != 0u) || priority != 0xFFFFu) {
        return;
    }
    if (initialize == 1u) {
        const Binding &last = bindings[kCount - 1u];
        {
            Frame frame(game, 0x10u);
            for (u32 index = 0u; index < kCount; ++index) {
                const Binding &binding = bindings[index];
                const Ptr<Object_08B1D4DC> value = binding.object + 0x18u;
                if (binding.name == 0u) func_08B1D4DC(game, value, 2u);
                else func_08B1D5B0(game, value, binding.name);
                // The last one is bound by the tail call.
                if (index + 1u < kCount) func_08B1DDEC(game, binding.object, kOwner, binding.label, value);
            }
        }
        func_08B1DDEC(game, last.object, kOwner, last.label, last.object + 0x18u);
    } else {
        {
            Frame frame(game, 0x10u);
              // the destructors write no v0
            for (u32 index = 0u; index + 1u < kCount; ++index) func_08B1DE1C(game);
        }
        func_08B1DE1C(game);
    }
}

// Takes a new item into the global holder 0x08CE28A0, then hands it one string per entry of the word array that
// 0x08B36284 returns (0x08B36278 entries).
GT_FUNCTION(0x08805578u, func_08805578, Void, (Game &game)) {
    constexpr u32 kItemHolder = 0x08CE28A0u;
    constexpr u32 kEmptyString = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    const u32 temporary = frame.at(0x8u);
    func_08A9DD14(game, temporary);
    gt_core_holder_reset(game, kItemHolder, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
    const s32 count = signed_of(func_08B36278(game));
    const Ptr<u32> list = func_08B36284(game);
    const u32 string = frame.at(0x4u);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_08A9C650> item = word(game, kItemHolder);
        if (item == 0u) gt_core_null_object_check(game);
        func_08B85EB8(game, string, list[index], frame.at(0x1u));
        func_08A9C650(game, item, string);
        const u32 text = word(game, string);
        const u32 header = text - 0xCu;
        if (header != kEmptyString && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header);
        }
    }
    func_08A5BCF4(game);
}

// (out, text, count, holder): adds the amount of the holder's object (virtual +0x3C) to the counter of the record for
// `text`, capped at 100, updates its level and stores the counter as an integer object in `out`. Nothing if count <= 0.
GT_FUNCTION(0x08806408u, adhoc_init_0021D8_addPoint, Void, (Game &game, u32 out, u32 text, s32 count, Ptr<Object_08806408_3> holder)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;
    const u32 source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 amount = call_virtual(game, source, 0x3Cu, {source}).v0;
    const Ptr<Object_08806408_record> record = find_record_000(game.rt, game.ctx, frame.at(0x4u), text);
    const u32 level = record->f0;
    u32 counter = record->f4;
    if (level != 0u) {
        counter += amount;
        record->f4 = counter;
        if (signed_of(counter) >= 100) {
            counter = 100u;
            record->f4 = counter;
            record->f0 = 0u;
        } else if (signed_of(counter) >= 60) {
            record->f0 = 1u;
        } else if (signed_of(counter) >= 30) {
            record->f0 = 2u;
        } else if (signed_of(counter) >= 15) {
            record->f0 = 3u;
        }
    }
    const u32 integer = frame.at(0x0u);
    adhoc_new_integer_object(game, integer, counter);
    if (out != integer) gt_core_holder_reset(game, out, word(game, integer));
    gt_core_holder_destroy(game, integer);
}

// (out, text, count, pair): with count >= 2, offers the values of the two objects in `pair` (virtual +0x3C) as new minima
// of the record for `text`; `out` receives what changed: 3 the first minimum, 1 only the second, 0 nothing.
GT_FUNCTION(0x08806730u, adhoc_init_0032F8_setResult, Void, (Game &game, u32 out, u32 text, s32 count, Ptr<Object_08806730_3> pair)) {
    Frame frame(game, 0x30u);
    if (count < 2) return;
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const s32 value = signed_of(call_virtual(game, first, 0x3Cu, {first}).v0);
    const u32 second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const s32 rank = signed_of(call_virtual(game, second, 0x3Cu, {second}).v0);
    const Ptr<Object_08806730_record> record = find_record_000(game.rt, game.ctx, frame.at(0x4u), text);
    const s32 best = signed_of(record->f0);
    const bool new_value = best < 0 || (value >= 0 && value < best);
    if (new_value) record->f0 = static_cast<u32>(value);
    const bool new_rank = rank < signed_of(record->f4);
    if (new_rank) record->f4 = static_cast<u32>(rank);
    u32 changes = new_value ? 3u : 0u;
    if (new_rank) changes |= 1u;
    const u32 integer = frame.at(0x0u);
    adhoc_new_integer_object(game, integer, changes);
    if (out != integer) gt_core_holder_reset(game, out, word(game, integer));
    gt_core_holder_destroy(game, integer);
}

} // namespace gt::game

