// Structured rewrites of functions from 08ADE5A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADE5A4 {

using namespace gt::game::structured;

namespace {

// The prologue's saves and the epilogue's reloads: the registers go to their frame slots (the calls see them there) and come back
// from those slots, so a callee that writes over one (the list below the frame may be empty) changes what the caller gets back.
class FrameRegisters_r496 {
public:
    struct Slot {
        unsigned reg;
        u32 offset;
    };
    FrameRegisters_r496(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<Slot> words,
                        std::initializer_list<Slot> floats = {})
        : rt_(rt), ctx_(ctx) {
        for (const Slot &slot : words) {
            words_[word_count_] = {slot.reg, frame.at(slot.offset)};
            put(rt, words_[word_count_++].offset, ctx.gpr[slot.reg]);
        }
        for (const Slot &slot : floats) {
            floats_[float_count_] = {slot.reg, frame.at(slot.offset)};
            put_float(rt, floats_[float_count_++].offset, ctx.fpr[slot.reg]);
        }
    }
    ~FrameRegisters_r496() {
        for (unsigned i = 0u; i < word_count_; ++i) ctx_.gpr[words_[i].reg] = word(rt_, words_[i].offset);
        for (unsigned i = 0u; i < float_count_; ++i) ctx_.fpr[floats_[i].reg] = float_at(rt_, floats_[i].offset);
    }
    FrameRegisters_r496(const FrameRegisters_r496 &) = delete;
    FrameRegisters_r496 &operator=(const FrameRegisters_r496 &) = delete;

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    Slot words_[9]{};
    Slot floats_[2]{};
    unsigned word_count_ = 0u;
    unsigned float_count_ = 0u;
};

} // namespace

} // namespace st_08ADE5A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADE5A4;

// Per-frame update of the listed entries by dt (f12): advances their timed fades, latches the pending state bytes, then runs
// the callbacks of each active entry's table (+0x90) according to its state and flag bits.
GT_FUNCTION(0x08ADE5A4u, update_active_entries_2, Void, (Game &game, float dt)) {
    Frame frame(game, 0x50u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame,
                                    {{30u, 0x2Cu}, {31u, 0x30u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {22u, 0x28u}, {18u, 0x18u},
                                     {17u, 0x14u}, {16u, 0x10u}},
                                    {{21u, 0x44u}, {20u, 0x40u}});
    call_enter_hook(game);
    Frame list(game, (g_entry_capacity * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(copy_chain_to_array_2(game, entries));
    call_leave_hook(game);

    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08ADDF88> entry = word(game, entries + static_cast<u32>(i) * 4u);
        if (entry->duration <= 0.0f) continue;
        if (entry->stage <= 0 && (entry->node_flags[2u].f1 & 4u) != 0u) continue;
        call_enter_hook(game);
        const float elapsed = entry->elapsed + dt;
        const float duration = entry->duration;
        entry->elapsed = elapsed;
        float ratio = elapsed / duration;
        if (duration <= elapsed) {
            entry->elapsed = 0.0f;
            entry->duration = 0.0f;
            ratio = g_active_entry_ratio;
        }
        const u32 start = entry->start_level;
        const s32 span = entry->target_level - static_cast<s16>(start);
        const float progress = psp_mul(ratio, static_cast<float>(span));
        const u32 step = static_cast<u32>(gt::trunc_word(progress));
        entry->current_level = start + step;
        store_scaled_sine_values(game, entry, 0u);
        call_leave_hook(game);
    }

    call_enter_hook(game);
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08ADE5A4_entry> entry = word(game, entries + static_cast<u32>(i) * 4u);
        copy_common_masked_fields(game, address_of(entry->f70), address_of(entry->f56));
        const u32 state = entry->f8C;
        const u32 field_F8 = entry->fF8;
        const u32 flags = entry->f8D;
        entry->f8E = state;
        entry->f8F = flags;
        entry->fFC = field_F8;
        entry->fF8 = 0u;
        entry->f56 = 0u;
        entry->f8C = 0u;
    }
    call_leave_hook(game);

    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08ADDF88> entry = word(game, entries + static_cast<u32>(i) * 4u);
        const u32 flags = static_cast<u32>(s8(entry->node_flags[2u].f1));
        const u32 state = static_cast<u32>(entry->node_flags[2u].f0);
        if ((flags & 1u) == 0u) {
            continue;
        }
        if ((state & 1u) != 0u) {
            const u32 callback = entry->callback_table->f0;
            if (callback != 0u) call_pointer(game, callback, {entry});
        }
        if ((state & 2u) != 0u) {
            destroy_node_2(game, entry, bit_field(flags, 4, 1));
            continue;
        }
        if ((state & 8u) != 0u) {
            const Ptr<Object_08ADDF88> callback = entry->callback_table->f18;
            if (callback != 0u) call_pointer(game, callback, {entry, 0u});
        }
        if ((state & 4u) != 0u) {
            const u32 callback = entry->callback_table->f10;
            if (callback != 0u) call_pointer(game, callback, {entry, bit_field(flags, 2, 1)});
        }
        const s32 field_EA = entry->entry_kind;
        if (field_EA >= 0 && add_on_flag_rise(game, entry, dt) != 0u) {
            const u32 callback = entry->callback_table->f14;
            if (callback != 0u) call_pointer(game, callback, {entry, static_cast<u32>(entry->armed)});
            call_enter_hook(game);
            const s32 field_E8 = entry->armed;
            if (field_E8 != 0) {
                const u32 cleared = entry->flags & ~0x42u;
                entry->flags = cleared;
            }
            call_leave_hook(game);
        }
        const u32 update = entry->callback_table->f8;
        if (update != 0u) {
            call_pointer(game, update, {entry}, {dt});
        }
    }
}

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
GT_FUNCTION(0x08ADE8C4u, update_active_entries, Void, (Game &game, float dt)) {
    Frame frame(game, 0x40u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame,
                                    {{30u, 0x20u}, {31u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}, {18u, 0x18u}},
                                    {{20u, 0x30u}});
    call_enter_hook(game);
    constexpr Ptr<Object_08ADE8C4_table> table = pointer_cast<Object_08ADE8C4_table>(&g_settings_pool);
    Frame list(game, (table->count * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(copy_chain_to_array_2(game, entries));
    call_leave_hook(game);

    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08ADDF88> entry = word(game, entries + static_cast<u32>(i) * 4u);
        if ((s8(entry->node_flags[2u].f1) & 1) == 0) {
            continue;
        }
        const u32 callback = entry->callback_table->fC;
        if (callback != 0u) call_pointer(game, callback, {entry}, {dt});
        const u32 flags = entry->flags;
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = entry->tick_count;
            entry->fF0 = 0.0f;
            entry->tick_count = ticks + 1u;
        }
        const s32 kind = entry->entry_kind;
        if (kind >= 0) {
            const Ptr<Object_08ADE8C4_kinds> kinds = table->f24;
            const s32 ticks = signed_of(entry->tick_count);
            const s32 limit = kinds[kind].fEC;
            if (ticks < limit) entry->fF0 += dt;
        }
        if ((flags & 0x10u) != 0u && (entry->entry_flags & 1u) == 0u) {
            destroy_node_2(game, entry, 0u);
            continue;
        }
        const u32 stage = u8(entry->stage);
        const s32 signed_stage = static_cast<s8>(stage);
        if (signed_stage <= 0 || !(entry->duration <= entry->elapsed)) {
            entry->accumulator = 0.0f;
        } else if (signed_stage < 2) {
            entry->stage = stage + 1u;
            entry->accumulator = 0.0f;
        } else {
            destroy_node_2(game, entry, 0u);
            continue;
        }
        entry->sound_parameters[2u].f0 = 0u;
        entry->node_flags[2u].f0 = 0u;
    }
}

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
GT_FUNCTION(0x08ADFEA0u, set_flag_by_name, Void, (Game &game, Ptr<s8> key, u32 value)) {
    Frame frame(game, 0x20u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    call_enter_hook(game);
    Frame list(game, (g_entry_capacity * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = collect_nodes_matching_name(game, entries, key, 0u);
    call_leave_hook(game);
    set_flag_on_all_nodes(game, entries, count, value);
}

// (object, x, y): looks up the record for object; when its flag +0xC has 0x80, scales x and y by 0x16A2 / 4096, clamps each
// to -0x1000..0x1000 and stores them at +0x40 (x) and +0x42 (y).
GT_FUNCTION(0x08AEDB60u, set_record_xy, Void, (Game &game, u32 object, u32 input_x, u32 input_y)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEDA20_result> record = get_available_record(game, object, text_08C92358);
    if (record == 0u) return;
    s32 x = signed_of(input_x);
    s32 y = signed_of(input_y);
    const u32 flags = record->flags & 0x80u;
    if (flags != 0u) {
        x = static_cast<s32>(input_x * 0x16A2u) >> 12;
        y = static_cast<s32>(input_y * 0x16A2u) >> 12;
    }
    x = std::clamp(x, -0x1000, 0x1000);
    y = std::clamp(y, -0x1000, 0x1000);
    record->y = static_cast<u32>(y);
    record->x = static_cast<u32>(x);
      // v0 is left from the lower-bound test of x
}

} // namespace gt::game
