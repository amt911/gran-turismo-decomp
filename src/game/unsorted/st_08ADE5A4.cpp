// Structured rewrites of functions from 08ADE5A4 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08ADE5A4u, func_08ADE5A4, Void, (Game &game, float dt)) {
    Frame frame(game, 0x50u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame,
                                    {{30u, 0x2Cu}, {31u, 0x30u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {22u, 0x28u}, {18u, 0x18u},
                                     {17u, 0x14u}, {16u, 0x10u}},
                                    {{21u, 0x44u}, {20u, 0x40u}});
    func_08AEB808(game);
    Frame list(game, (word(game, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(func_08ADE268(game, entries));
    func_08AEB82C(game);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(game, entries + static_cast<u32>(i) * 4u);
        if (float_at(game, entry + 0x34u) <= 0.0f) continue;
        if (s8_at(game, entry + 0xE9u) <= 0 && (u8_at(game, entry + 0x8Fu) & 4u) != 0u) continue;
        func_08AEB808(game);
        const float elapsed = float_at(game, entry + 0x30u) + dt;
        const float duration = float_at(game, entry + 0x34u);
        put_float(game, entry + 0x30u, elapsed);
        float ratio = elapsed / duration;
        if (duration <= elapsed) {
            put(game, entry + 0x30u, 0u);
            put(game, entry + 0x34u, 0u);
            ratio = float_at(game, 0x08CB6074u);
        }
        const u32 start = u16_at(game, entry + 0x2Eu);
        const s32 span = s16_at(game, entry + 0x2Cu) - static_cast<s16>(start);
        const float progress = psp_mul(ratio, static_cast<float>(span));
        const u32 step = static_cast<u32>(gt::trunc_word(progress));
        put16(game, entry + 0x2Au, start + step);
        func_08ADDF88(game, entry, 0u);
        func_08AEB82C(game);
    }

    func_08AEB808(game);
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(game, entries + static_cast<u32>(i) * 4u);
        func_08AD8DB4(game, entry + 0x70u, entry + 0x56u);
        const u32 state = u8_at(game, entry + 0x8Cu);
        const u32 field_F8 = word(game, entry + 0xF8u);
        const u32 flags = u8_at(game, entry + 0x8Du);
        put8(game, entry + 0x8Eu, state);
        put8(game, entry + 0x8Fu, flags);
        put(game, entry + 0xFCu, field_F8);
        put(game, entry + 0xF8u, 0u);
        put16(game, entry + 0x56u, 0u);
        put8(game, entry + 0x8Cu, 0u);
    }
    func_08AEB82C(game);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(game, entries + static_cast<u32>(i) * 4u);
        const u32 flags = static_cast<u32>(s8_at(game, entry + 0x8Fu));
        const u32 state = static_cast<u32>(s8_at(game, entry + 0x8Eu));
        if ((flags & 1u) == 0u) {
            continue;
        }
        if ((state & 1u) != 0u) {
            const u32 callback = word(game, word(game, entry + 0x90u));
            if (callback != 0u) call_pointer(game, callback, {entry});
        }
        if ((state & 2u) != 0u) {
            func_08ADE0E4(game, entry, bit_field(flags, 4, 1));
            continue;
        }
        if ((state & 8u) != 0u) {
            const u32 callback = word(game, word(game, entry + 0x90u) + 0x18u);
            if (callback != 0u) call_pointer(game, callback, {entry, 0u});
        }
        if ((state & 4u) != 0u) {
            const u32 callback = word(game, word(game, entry + 0x90u) + 0x10u);
            if (callback != 0u) call_pointer(game, callback, {entry, bit_field(flags, 2, 1)});
        }
        const s32 field_EA = s16_at(game, entry + 0xEAu);
        if (field_EA >= 0 && func_08ADE52C(game, entry, dt) != 0u) {
            const u32 callback = word(game, word(game, entry + 0x90u) + 0x14u);
            if (callback != 0u) call_pointer(game, callback, {entry, static_cast<u32>(s8_at(game, entry + 0xE8u))});
            func_08AEB808(game);
            const s32 field_E8 = s8_at(game, entry + 0xE8u);
            if (field_E8 != 0) {
                const u32 cleared = word(game, entry + 0xCu) & ~0x42u;
                put(game, entry + 0xCu, cleared);
            }
            func_08AEB82C(game);
        }
        const u32 update = word(game, word(game, entry + 0x90u) + 8u);
        if (update != 0u) {
            call_pointer(game, update, {entry}, {dt});
        }
    }
}

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
GT_FUNCTION(0x08ADE8C4u, func_08ADE8C4, Void, (Game &game, float dt)) {
    Frame frame(game, 0x40u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame,
                                    {{30u, 0x20u}, {31u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}, {18u, 0x18u}},
                                    {{20u, 0x30u}});
    func_08AEB808(game);
    constexpr u32 table = 0x08D40674u;
    Frame list(game, (word(game, table + 0x28u) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(func_08ADE268(game, entries));
    func_08AEB82C(game);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(game, entries + static_cast<u32>(i) * 4u);
        if ((s8_at(game, entry + 0x8Fu) & 1) == 0) {
            continue;
        }
        const u32 callback = word(game, word(game, entry + 0x90u) + 0xCu);
        if (callback != 0u) call_pointer(game, callback, {entry}, {dt});
        const u32 flags = word(game, entry + 0xCu);
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = word(game, entry + 0xECu);
            put(game, entry + 0xF0u, 0u);
            put(game, entry + 0xECu, ticks + 1u);
        }
        const s32 kind = s16_at(game, entry + 0xEAu);
        if (kind >= 0) {
            const u32 kinds = word(game, table + 0x24u);
            const s32 ticks = s32_at(game, entry + 0xECu);
            const s32 limit = s32_at(game, kinds + static_cast<u32>(kind) * 0x100u + 0xECu);
            if (ticks < limit) put_float(game, entry + 0xF0u, float_at(game, entry + 0xF0u) + dt);
        }
        if ((flags & 0x10u) != 0u && (u8_at(game, entry + 0x11u) & 1u) == 0u) {
            func_08ADE0E4(game, entry, 0u);
            continue;
        }
        const u32 stage = u8_at(game, entry + 0xE9u);
        const s32 signed_stage = static_cast<s8>(stage);
        if (signed_stage <= 0 || !(float_at(game, entry + 0x34u) <= float_at(game, entry + 0x30u))) {
            put(game, entry + 0xFCu, 0u);
        } else if (signed_stage < 2) {
            put8(game, entry + 0xE9u, stage + 1u);
            put(game, entry + 0xFCu, 0u);
        } else {
            func_08ADE0E4(game, entry, 0u);
            continue;
        }
        put16(game, entry + 0x70u, 0u);
        put8(game, entry + 0x8Eu, 0u);
    }
}

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
GT_FUNCTION(0x08ADFEA0u, func_08ADFEA0, Void, (Game &game, u32 key, u32 value)) {
    Frame frame(game, 0x20u);
    const FrameRegisters_r496 saved(game.rt, game.ctx, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    func_08AEB808(game);
    Frame list(game, (word(game, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = func_08ADE3A8(game, entries, key, 0u);
    func_08AEB82C(game);
    func_08ADFD8C(game, entries, count, value);
}

// (object, x, y): looks up the record for object; when its flag +0xC has 0x80, scales x and y by 0x16A2 / 4096, clamps each
// to -0x1000..0x1000 and stores them at +0x40 (x) and +0x42 (y).
GT_FUNCTION(0x08AEDB60u, func_08AEDB60, Void, (Game &game, u32 object, u32 input_x, u32 input_y)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08AEDA20(game, object, 0x08C92358u);
    if (record == 0u) return;
    s32 x = signed_of(input_x);
    s32 y = signed_of(input_y);
    const u32 flags = word(game, record + 0xCu) & 0x80u;
    if (flags != 0u) {
        x = static_cast<s32>(input_x * 0x16A2u) >> 12;
        y = static_cast<s32>(input_y * 0x16A2u) >> 12;
    }
    x = std::clamp(x, -0x1000, 0x1000);
    y = std::clamp(y, -0x1000, 0x1000);
    put16(game, record + 0x42u, static_cast<u32>(y));
    put16(game, record + 0x40u, static_cast<u32>(x));
      // v0 is left from the lower-bound test of x
}

} // namespace gt::game
