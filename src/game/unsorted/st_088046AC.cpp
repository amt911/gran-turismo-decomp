// Structured rewrites of functions from 088046AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D74.hpp"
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
    if (node == 0u) call(rt, ctx, guest::null_object_check, {text_08C97DD8});
    u32 record = word(rt, node + 0x1Cu);
    if (record == 0u) {
        const u32 inner = word(rt, node + 0x18u);
        if (inner == 0u) call(rt, ctx, guest::null_object_check, {text_08C97DBC});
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
GT_FUNCTION(0x088046ACu, init_or_destroy_script_bindings, Void, (Game &game, u32 initialize, u32 priority)) {
    struct Binding {
        u32 object;
        u32 name;
        u32 label;
    };
    static constexpr Binding bindings[] = {
        {data_script_binding_entry_21, text_08C97760, text_08C97768}, {data_script_binding_entry_20, text_08C97760, text_08C97774},
        {data_script_binding_entry_19, text_08C97784, text_08C97788}, {data_script_binding_entry_18, text_08C977A0, text_08C977AC},
        {data_script_binding_entry_17, text_08C977A0, text_08C977C0}, {data_script_binding_entry_16, text_08C977A0, text_08C977D4},
        {data_script_binding_entry_15, text_08C977E8, text_08C977F4}, {data_script_binding_entry_14, text_08C977E8, text_08C9780C},
        {data_script_binding_entry_13, text_08C977E8, text_08C97824}, {data_script_binding_entry_12, text_08C9783C, text_08C97860},
        {data_script_binding_entry_11, text_08C9786C, text_08C97870}, {data_script_binding_entry_10, text_08C9786C, text_08C97880},
        {data_script_binding_entry_9, 0u, text_08C97890},          {data_script_binding_entry_8, text_08C978A0, text_08C978A4},
        {data_script_binding_entry_7, text_08C978B8, text_08C978C0}, {data_script_binding_entry_6, text_08C9786C, text_08C978D0},
        {data_script_binding_entry_5, text_08C978E0, text_08C978E4}, {data_script_binding_entry_4, text_08C978F4, text_08C978FC},
        {data_script_binding_entry_3, text_08C97910, text_08C97918}, {data_script_binding_entry_2, text_08C97928, text_08C97930},
        {data_script_binding_entry_1, text_08C9793C, text_08C97958},
    };
    constexpr u32 kCount = 21u;
    constexpr u32 kOwner = &g_global_tree;
    if ((initialize != 1u && initialize != 0u) || priority != 0xFFFFu) {
        return;
    }
    if (initialize == 1u) {
        const Binding &last = bindings[kCount - 1u];
        {
            GT_FRAME(0x10u);
            for (u32 index = 0u; index < kCount; ++index) {
                const Binding &binding = bindings[index];
                const Ptr<Object_08B1D4DC> value = binding.object + 0x18u;
                if (binding.name == 0u) func_08B1D4DC(game, value, 2u);
                else func_08B1D5B0(game, value, binding.name);
                // The last one is bound by the tail call.
                if (index + 1u < kCount) push_static_node_onto_global_list(game, binding.object, kOwner, binding.label, value);
            }
        }
        push_static_node_onto_global_list(game, last.object, kOwner, last.label, last.object + 0x18u);
    } else {
        {
            GT_FRAME(0x10u);
              // the destructors write no v0
            for (u32 index = 0u; index + 1u < kCount; ++index) func_08B1DE1C(game);
        }
        func_08B1DE1C(game);
    }
}

// Takes a new item into the global holder 0x08CE28A0, then hands it one string per entry of the word array that
// 0x08B36284 returns (0x08B36278 entries).
GT_FUNCTION(0x08805578u, append_strings_to_global_instance, Void, (Game &game)) {
    constexpr u32 kItemHolder = &g_global_holder;
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, temporary, 8u);
    acquire_initialized_instance(game, address_of(temporary));
    gt_core_holder_reset(game, kItemHolder, temporary);
    gt_core_holder_destroy(game, &temporary);
    const s32 count = signed_of(func_08B36278(game));
    const Ptr<u32> list = func_08B36284(game);
    GT_LOCAL(u32, string, 4u);
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_08A9C650> item = word(game, kItemHolder);
        if (item == 0u) gt_core_null_object_check(game);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&string), list[index], frame.at(0x1u));
        append_string_locked_2(game, item, address_of(string));
        const u32 text = string;
        const u32 header = text - 0xCu;
        if (header != kEmptyString && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header);
        }
    }
    func_08A5BCF4(game);
}

// (out, text, count, holder): adds the amount of the holder's object (virtual +0x3C) to the counter of the record for
// `text`, capped at 100, updates its level and stores the counter as an integer object in `out`. Nothing if count <= 0.
GT_FUNCTION(0x08806408u, adhoc_init_0021D8_addPoint, Void, (Game &game, u32 out, u32 text, s32 count, Ptr<Object_08806408_3> holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const u32 source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 amount = call_virtual(game, source, 0x3Cu, {source}).v0;
    const Ptr<Object_08806408_record> record = find_record_000(game.rt, game.ctx, frame.at(0x4u), text);
    const u32 level = record->level;
    u32 counter = record->counter;
    if (level != 0u) {
        counter += amount;
        record->counter = counter;
        if (signed_of(counter) >= 100) {
            counter = 100u;
            record->counter = counter;
            record->level = 0u;
        } else if (signed_of(counter) >= 60) {
            record->level = 1u;
        } else if (signed_of(counter) >= 30) {
            record->level = 2u;
        } else if (signed_of(counter) >= 15) {
            record->level = 3u;
        }
    }
    GT_LOCAL(u32, integer, 0u);
    adhoc_new_integer_object(game, address_of(integer), counter);
    if (out != address_of(integer)) gt_core_holder_reset(game, out, integer);
    gt_core_holder_destroy(game, &integer);
}

// (out, text, count, pair): with count >= 2, offers the values of the two objects in `pair` (virtual +0x3C) as new minima
// of the record for `text`; `out` receives what changed: 3 the first minimum, 1 only the second, 0 nothing.
GT_FUNCTION(0x08806730u, adhoc_init_0032F8_setResult, Void, (Game &game, u32 out, u32 text, s32 count, Ptr<Object_08806730_3> pair)) {
    GT_FRAME(0x30u);
    if (count < 2) return;
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const s32 value = signed_of(call_virtual(game, first, 0x3Cu, {first}).v0);
    const u32 second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const s32 rank = signed_of(call_virtual(game, second, 0x3Cu, {second}).v0);
    const Ptr<Object_08806730_record> record = find_record_000(game.rt, game.ctx, frame.at(0x4u), text);
    const s32 best = signed_of(record->best);
    const bool new_value = best < 0 || (value >= 0 && value < best);
    if (new_value) record->best = static_cast<u32>(value);
    const bool new_rank = rank < signed_of(record->rank);
    if (new_rank) record->rank = static_cast<u32>(rank);
    u32 changes = new_value ? 3u : 0u;
    if (new_rank) changes |= 1u;
    GT_LOCAL(u32, integer, 0u);
    adhoc_new_integer_object(game, address_of(integer), changes);
    if (out != address_of(integer)) gt_core_holder_reset(game, out, integer);
    gt_core_holder_destroy(game, &integer);
}

} // namespace gt::game

