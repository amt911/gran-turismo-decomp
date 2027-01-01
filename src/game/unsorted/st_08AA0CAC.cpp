// Structured rewrites of functions from 08AA0CAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA0CAC {

using namespace gt::game::structured;

namespace {

// The epilogue of the original loads ra and the s-registers back from the frame, so a callee that writes over those slots changes
// what the caller gets: this stores them where the prologue does and reads them back when it goes out of scope.
class FrameRegisters_r2146 {
public:
    FrameRegisters_r2146(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                         std::initializer_list<std::pair<unsigned, u32>> slots)
        : rt_(rt), ctx_(ctx) {
        for (const auto &[reg, offset] : slots) {
            regs_[count_] = reg;
            addresses_[count_] = frame.at(offset);
            put(rt, addresses_[count_], ctx.gpr[reg]);
            ++count_;
        }
    }
    ~FrameRegisters_r2146() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.gpr[regs_[i]] = word(rt_, addresses_[i]);
    }
    FrameRegisters_r2146(const FrameRegisters_r2146 &) = delete;
    FrameRegisters_r2146 &operator=(const FrameRegisters_r2146 &) = delete;

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    unsigned regs_[10] = {};
    u32 addresses_[10] = {};
    unsigned count_ = 0u;
};

// Drops one reference to the string whose characters are at `data` (header 0xC bytes before; the shared empty string is
// never freed). `allocator` is the scratch address the free helper gets.
static void release_string_r2146(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

} // namespace st_08AA0CAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA0CAC;

// `self` (a0) and `ref` (a1, a pointer to an object): with a null *ref tail-calls 0x08AAAB6C(self, word(0x08CDF804)).
// Otherwise gets r = (*ref)->vtable[0xEC](*ref), handler = 0x08AA9AC8(self, r), calls *ref's vtable +0xEC again
// (reporting a null *ref through 0x08A5BB7C with 0x08CB30B8), hands that to 0x08AAAB6C(self, r2), and tail-calls
// handler->vtable[8](handler, self, ref).
GT_FUNCTION(0x08AAACF4u, dispatch_to_type_handler, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<u32> ref)) {
    if (*ref == 0u) {
        write_name_index(game, self, g_named_entry_kind_15);
        return;
    }
    u32 target;
    u32 handler;
    {
        Frame frame(game, 0x20u);
        const FrameRegisters_r2146 saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        const Ptr<Object_0897783C_object> first = *ref;
        const u32 value = call_virtual(game, first, 0xECu, {first}).v0;
        handler = find_named_entry_value(game, self, value);
        const Ptr<Object_0897783C_object> second = *ref;
        if (second == 0u) gt_core_null_object_check(game);
        const u32 again = call_virtual(game, second, 0xECu, {second}).v0;
        write_name_index(game, self, again);
        const Ptr<Object_08AAACF4_table> table = Ptr<Object_08AAACF4_handler>(handler)->f0;
        target = table->type_handler;
    }
    call_address(game, target, {handler, self, ref});
}

// Looks up slot `index` (a0) in the pool table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a
// valid index whose slot has bit 0 of +0xC set and bit 1 of +0x8B clear is returned. Otherwise reports through
// 0x08AD83B8 when `report` (a1) is set and the flag word at 0x08CDFB3C has bit 1, then returns 0.
GT_FUNCTION(0x08ADDD88u, get_active_slot, Word, (Game &game, u32 index, u32 report)) {
    constexpr u32 kPool = &g_settings_pool;
    Frame frame(game, 0x10u);
    const FrameRegisters_r2146 saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    if (signed_of(index) >= 0 && signed_of(word(game, kPool + 0x28u) - 1u) >= signed_of(index)) {
        const Ptr<Object_08ADDF88> slot = word(game, kPool + 0x24u) + index * 0x100u;
        if ((slot->flags & 1u) != 0u && (slot->node_flags[0u].f1 & 2u) == 0u) {
            return slot;
        }
    }
    if (report != 0u && (g_log_flags->flags & 2u) != 0u) {
        log_formatted_message(game, g_log_target, text_08C90FE4, 0x6Au, text_08C90FF0, report, index);
    }
    return 0u;
}

// Builds a 3-word block {kind, a1, 0} (kind 9 when kind_selector is zero, else 6) at the bottom of the frame: a nonzero a3 sends it to
// 0x08AE4568(object, block, a1, a3), otherwise to 0x08AE85E8(signed half at object+0x1A, block, a1).
GT_FUNCTION(0x08AE4634u, send_value_message, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value, u32 kind_selector, u32 direct)) {
    const u32 kind = kind_selector == 0u ? 9u : 6u;
    Frame frame(game, 0x50u);
    const FrameRegisters_r2146 saved(game.rt, game.ctx, frame, {{31u, 0x40u}});
    const u32 block = frame.at(0u);
    put(game, block, kind);
    put(game, block + 4u, value);
    put(game, block + 8u, 0u);
    if (direct != 0u) {
        send_to_same_id_voices(game, object, block);
    } else {
        dispatch_record_message(game, static_cast<u32>(object->message_id), block);
    }
}

// (group, index, column, key, sub, t1, t2, flag): finds (0x08AE991C when sub and flag == 0 and key >= 0, else 0x08AE9798) and fills
// the 56-byte table entry (pointer at 0x08D40A3C) for the header at 0x08D40AC4 + (group*32 + column)*16; -1 when the index is negative.
GT_FUNCTION(0x08AE9CD8u, claim_table_entry, Word,
            (Game &game, u32 group, u32 index, u32 column, u32 key, u32 sub_id, u32 extra5, u32 extra6, u32 flag)) {
    Frame frame(game, 0x30u);
    const FrameRegisters_r2146 saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {30u, 0x20u}, {31u, 0x24u}});
    const Ptr<Object_08AE9798> header = ((group * 32u) + column) * 16u + data_table_entry_base;
    u32 sub = sub_id;
    if (flag != 0u || signed_of(key) < 0) sub = 0u;
    u32 found;
    if (sub != 0u) {
        found = pick_record_by_level(game, header, key, sub, extra5, extra6, extra5, extra6, flag);
    } else {
        found = pick_record_by_priority_2(game, header, key);
    }
    if (signed_of(found) < 0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08AE9CD8_table> table = g_level_record_table;
    u32 entry = table + (found * 8u - found) * 8u;
    const u32 id = word(game, entry);
    header->fC = signed_of(header->last) < signed_of(id + 1u) ? u32(header->f0) : id + 1u;
    u32 flags = u8_at(game, entry + 4u);
    u32 merged = flags | 1u;
    if ((flags & 1u) != 0u) {
        u32 function = word(game, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) {
                replacement = signed_of(pick_record_by_priority_2(game, header, key));
                function = word(game, entry + 0x10u);
            }
            call_pointer(game, function, {word(game, entry), word(game, entry + 0x14u), static_cast<u32>(~replacement) >> 31});
            if (replacement >= 0) entry = g_level_record_table + (static_cast<u32>(replacement) * 8u - static_cast<u32>(replacement)) * 8u;
            flags = u8_at(game, entry + 4u);
            merged = flags | 1u;
        }
    }
    put8(game, entry + 4u, merged);
    put(game, entry + 0x28u, 0u);
    put(game, entry + 0x2Cu, 0u);
    put(game, entry + 0x30u, 0u);
    put(game, entry + 0x34u, 0u);
    put16(game, entry + 6u, key);
    put(game, entry + 8u, sub);
    put(game, entry + 0x18u, group);
    put16(game, entry + 0x20u, index);
    put16(game, entry + 0x22u, flag);
    put(game, entry + 0xCu, 0u);
    put(game, entry + 0x10u, 0u);
    put(game, entry + 0x14u, 0u);
    return word(game, entry);
}

} // namespace gt::game
