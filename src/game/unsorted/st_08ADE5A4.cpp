// Structured rewrites of functions from 08ADE5A4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Per-frame update of the listed entries by dt (f12): advances their timed fades, latches the pending state bytes, then runs
// the callbacks of each active entry's table (+0x90) according to its state and flag bits.
void func_08ADE5A4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const FrameRegisters_r496 saved(rt, ctx, frame,
                                    {{30u, 0x2Cu}, {31u, 0x30u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {22u, 0x28u}, {18u, 0x18u},
                                     {17u, 0x14u}, {16u, 0x10u}},
                                    {{21u, 0x44u}, {20u, 0x40u}});
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if (float_at(rt, entry + 0x34u) <= 0.0f) continue;
        if (s8_at(rt, entry + 0xE9u) <= 0 && (u8_at(rt, entry + 0x8Fu) & 4u) != 0u) continue;
        const s32 field_E9 = s8_at(rt, entry + 0xE9u);
        give(ctx, field_E9 > 0 ? static_cast<u32>(field_E9) : 0u);
        call(rt, ctx, 0x08AEB808u);
        const float elapsed = float_at(rt, entry + 0x30u) + dt;
        const float duration = float_at(rt, entry + 0x34u);
        put_float(rt, entry + 0x30u, elapsed);
        float ratio = elapsed / duration;
        if (duration <= elapsed) {
            put(rt, entry + 0x30u, 0u);
            put(rt, entry + 0x34u, 0u);
            ratio = float_at(rt, 0x08CB6074u);
        }
        const u32 start = u16_at(rt, entry + 0x2Eu);
        const s32 span = s16_at(rt, entry + 0x2Cu) - static_cast<s16>(start);
        const float progress = psp_mul(ratio, static_cast<float>(span));
        const u32 step = static_cast<u32>(gt::trunc_word(progress));
        put16(rt, entry + 0x2Au, start + step);
        give(ctx, step);
        call(rt, ctx, 0x08ADDF88u, {entry, 0u, static_cast<u32>(span)});
        call(rt, ctx, 0x08AEB82Cu);
    }

    call(rt, ctx, 0x08AEB808u);
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        call(rt, ctx, 0x08AD8DB4u, {entry + 0x70u, entry + 0x56u});
        const u32 state = u8_at(rt, entry + 0x8Cu);
        const u32 field_F8 = word(rt, entry + 0xF8u);
        const u32 flags = u8_at(rt, entry + 0x8Du);
        put8(rt, entry + 0x8Eu, state);
        put8(rt, entry + 0x8Fu, flags);
        put(rt, entry + 0xFCu, field_F8);
        put(rt, entry + 0xF8u, 0u);
        put16(rt, entry + 0x56u, 0u);
        put8(rt, entry + 0x8Cu, 0u);
    }
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        const u32 flags = static_cast<u32>(s8_at(rt, entry + 0x8Fu));
        const u32 state = static_cast<u32>(s8_at(rt, entry + 0x8Eu));
        if ((flags & 1u) == 0u) {
            give(ctx, 0u);
            continue;
        }
        if ((state & 1u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u));
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry});
        }
        if ((state & 2u) != 0u) {
            give(ctx, state & 8u);
            call(rt, ctx, 0x08ADE0E4u, {entry, bit_field(flags, 4, 1)});
            continue;
        }
        if ((state & 8u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x18u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, 0u});
        }
        if ((state & 4u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x10u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, bit_field(flags, 2, 1)});
        }
        const s32 field_EA = s16_at(rt, entry + 0xEAu);
        give(ctx, static_cast<u32>(field_EA));
        if (field_EA >= 0 && call(rt, ctx, 0x08ADE52Cu, {entry}, {dt}) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x14u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, static_cast<u32>(s8_at(rt, entry + 0xE8u))});
            if (callback == 0u) give(ctx, 0u);
            call(rt, ctx, 0x08AEB808u);
            const s32 field_E8 = s8_at(rt, entry + 0xE8u);
            give(ctx, static_cast<u32>(field_E8));
            if (field_E8 != 0) {
                const u32 cleared = word(rt, entry + 0xCu) & ~0x42u;
                put(rt, entry + 0xCu, cleared);
                give(ctx, cleared);
            }
            call(rt, ctx, 0x08AEB82Cu);
        }
        const u32 update = word(rt, word(rt, entry + 0x90u) + 8u);
        if (update != 0u) {
            call_pointer(rt, ctx, update, {entry}, {dt});
        } else {
            give(ctx, 0u);
        }
    }
}

// Steps the listed active entries by dt (f12): runs their table's +0xC callback, counts ticks and time, and advances the
// state byte +0xE9 or releases the entry through 0x08ADE0E4.
void func_08ADE8C4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const FrameRegisters_r496 saved(rt, ctx, frame,
                                    {{30u, 0x20u}, {31u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {19u, 0x1Cu}, {18u, 0x18u}},
                                    {{20u, 0x30u}});
    call(rt, ctx, 0x08AEB808u);
    constexpr u32 table = 0x08D40674u;
    GuestFrame list(ctx, (word(rt, table + 0x28u) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if ((s8_at(rt, entry + 0x8Fu) & 1) == 0) {
            give(ctx, 0u);
            continue;
        }
        const u32 callback = word(rt, word(rt, entry + 0x90u) + 0xCu);
        if (callback != 0u) call_pointer(rt, ctx, callback, {entry}, {dt});
        const u32 flags = word(rt, entry + 0xCu);
        if ((flags & 0x100u) != 0u) {
            const u32 ticks = word(rt, entry + 0xECu);
            put(rt, entry + 0xF0u, 0u);
            put(rt, entry + 0xECu, ticks + 1u);
        }
        const s32 kind = s16_at(rt, entry + 0xEAu);
        if (kind >= 0) {
            const u32 kinds = word(rt, table + 0x24u);
            const s32 ticks = s32_at(rt, entry + 0xECu);
            const s32 limit = s32_at(rt, kinds + static_cast<u32>(kind) * 0x100u + 0xECu);
            if (ticks < limit) put_float(rt, entry + 0xF0u, float_at(rt, entry + 0xF0u) + dt);
        }
        if ((flags & 0x10u) != 0u && (u8_at(rt, entry + 0x11u) & 1u) == 0u) {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        const u32 stage = u8_at(rt, entry + 0xE9u);
        const s32 signed_stage = static_cast<s8>(stage);
        if (signed_stage <= 0 || !(float_at(rt, entry + 0x34u) <= float_at(rt, entry + 0x30u))) {
            give(ctx, static_cast<u32>(signed_stage));
            put(rt, entry + 0xFCu, 0u);
        } else if (signed_stage < 2) {
            give(ctx, stage + 1u);
            put8(rt, entry + 0xE9u, stage + 1u);
            put(rt, entry + 0xFCu, 0u);
        } else {
            give(ctx, 0u);
            call(rt, ctx, 0x08ADE0E4u, {entry, 0u});
            continue;
        }
        put16(rt, entry + 0x70u, 0u);
        put8(rt, entry + 0x8Eu, 0u);
    }
}

// Lists the entries matching a0 through 0x08ADE3A8 into a stack array and passes it to 0x08ADFD8C with a1.
void func_08ADFEA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const FrameRegisters_r496 saved(rt, ctx, frame, {{30u, 0x18u}, {31u, 0x1Cu}, {17u, 0x14u}, {16u, 0x10u}});
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu);
    const u32 entries = list.at(0u);
    const u32 count = call(rt, ctx, 0x08ADE3A8u, {entries, key, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {entries, count, value});
}

// (object, x, y): looks up the record for object; when its flag +0xC has 0x80, scales x and y by 0x16A2 / 4096, clamps each
// to -0x1000..0x1000 and stores them at +0x40 (x) and +0x42 (y).
void func_08AEDB60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 input_x = argument(ctx, 1);
    const u32 input_y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08AEDA20u, {object, 0x08C92358u, input_y});
    if (record == 0u) return;
    s32 x = signed_of(input_x);
    s32 y = signed_of(input_y);
    const u32 flags = word(rt, record + 0xCu) & 0x80u;
    if (flags != 0u) {
        x = static_cast<s32>(input_x * 0x16A2u) >> 12;
        y = static_cast<s32>(input_y * 0x16A2u) >> 12;
    }
    const bool x_below = x < -0x1000;
    x = std::clamp(x, -0x1000, 0x1000);
    y = std::clamp(y, -0x1000, 0x1000);
    put16(rt, record + 0x42u, static_cast<u32>(y));
    put16(rt, record + 0x40u, static_cast<u32>(x));
    give(ctx, x_below ? 1u : 0u);  // v0 is left from the lower-bound test of x
}

} // namespace st_08ADE5A4
} // namespace gt::game

GT_DECOMP(0x08ADE5A4u, gt::game::st_08ADE5A4::func_08ADE5A4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADE8C4u, gt::game::st_08ADE5A4::func_08ADE8C4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFEA0u, gt::game::st_08ADE5A4::func_08ADFEA0, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDB60u, gt::game::st_08ADE5A4::func_08AEDB60, gt::ReturnKind::Word);
