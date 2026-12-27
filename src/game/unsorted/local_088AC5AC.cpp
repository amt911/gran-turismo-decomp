// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The PSP multiply, keeping the velocity operand when both are NaN as the original's compiled expression does.
float multiply_component(float fraction, float velocity) {
    if ((std::isinf(fraction) && velocity == 0.0f) || (std::isinf(velocity) && fraction == 0.0f))
        return std::bit_cast<float>(0x7FC00000u);
    if (std::isnan(fraction) && std::isnan(velocity))
        return std::bit_cast<float>(std::bit_cast<u32>(fraction) | 0x00400000u);
    return fraction * velocity;
}

// The add, keeping the velocity operand when both are NaN as the original's compiled expression does.
float add_component(float position, float velocity) {
    if (std::isnan(position) && std::isnan(velocity))
        return std::bit_cast<float>(std::bit_cast<u32>(position) | 0x00400000u);
    return position + velocity;
}

// The frame and the caller's visible registers kept until restore() is called; the end of the scope does not restore them.
union KeptFrame {
    struct State {
        Frame frame;
        SavedAndReloaded callers;
        VisibleRegisters registers;
        State(Game &game, u32 size, std::initializer_list<std::pair<unsigned, u32>> slots)
            : frame(game, size), callers(game, frame, slots), registers(game) {}
    } state;
    KeptFrame(Game &game, u32 size, std::initializer_list<std::pair<unsigned, u32>> slots)
        : state(game, size, slots) {}
    ~KeptFrame() {}
    void restore() { state.~State(); }
};

} // namespace

// Moves the object `self` to the position `value` (f12): scales its velocity (+0x34/+0x38) by the fraction of the old
// position (+4) to end (+0x18) span covered, advances the point at +0x10 and ends in 0x088AB798(self, self+4, 1).
GT_FUNCTION(0x088AC5ACu, func_088AC5AC, Void, (Game &game, u32 self, float value)) {
    {
        Frame frame(game, 0x20u);
        const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const SavedFloats caller_float(game, frame, 0x10u, 1u);
        const u32 member = self + 0x2Cu;
        const float start = float_at(game, self + 4u);
        const float span = float_at(game, self + 0x18u) - start;
        float fraction = 0.0f;
        if (span != 0.0f) fraction = (value - start) / span;
        put_float(game, self + 4u, value);
        func_08B4A560(game, member, fraction);
        const float x = multiply_component(fraction, float_at(game, self + 0x34u));
        const float y = multiply_component(fraction, float_at(game, self + 0x38u));
        put_float(game, self + 0x34u, x);
        put_float(game, self + 0x38u, y);
        func_08B4AC0C(game, self + 8u, self + 8u, member);
        const float moved_x = add_component(float_at(game, self + 0x10u), float_at(game, self + 0x34u));
        const float moved_y = add_component(float_at(game, self + 0x38u), float_at(game, self + 0x14u));
        put_float(game, self + 0x10u, moved_x);
        put_float(game, self + 0x14u, moved_y);
    }
    return func_088AB798(game, self, self + 4u, 1u);
}

// Sets or clears bit 4 of the flags at self + 0x8A (and the bit of `flag` in +0x8B that matches it) around
// 0x08AEB808 / 0x08AEB82C, then does the same on the word at +0xC with `flag` (nonzero sets the bit, zero clears it).
GT_FUNCTION(0x08ADFCECu, func_08ADFCEC, Word, (Game &game, u32 self, u32 flag)) {
    const u32 wanted = flag == 0u ? 0u : 4u;
    const u32 flags = self + 0x8Au;
    Frame frame(game, 0x20u);
    const SavedAndReloaded callers(game, frame,
        {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 current = static_cast<u32>(s8_at(game, flags + 1u)) & 4u;
    if (current != wanted) {
        func_08AEB808(game);
        put8(game, self + 0x8Au, u8_at(game, self + 0x8Au) | 4u);
        const u32 changed = (u8_at(game, flags + 1u) & ~4u) | wanted;
        put8(game, flags + 1u, changed);
        func_08AEB82C(game);
    }
    func_08AEB808(game);
    const u32 state = word(game, self + 0xCu);
    const u32 next = flag != 0u ? (state | 4u) : (state & ~4u);
    low_word_before(game, next);
    put(game, self + 0xCu, next);
    func_08AEB82C(game);
    return low_word_left(game);
}

// Lists the entries of `object` in a stack buffer (0x08ADE4AC) and hands them to 0x08AE0F64 with the amount, clamped to
// [-0x80, 0x80] and converted, and the float scale.
GT_FUNCTION(0x08AE1554u, func_08AE1554, Void, (Game &game, u32 object, u32 amount_bits, float scale)) {
    const s32 amount = signed_of(amount_bits);
    Frame frame(game, 0x40u);
    const SavedAndReloaded callers(game, frame,
        {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {30u, 0x1Cu}, {31u, 0x20u}});
    const SavedFloats caller_float(game, frame, 0x30u, 1u);
    func_08AEB808(game);
    VariableFrame alloca_frame(game, 0u);
    const u32 entries = alloca_frame.alloca_bytes(word(game, 0x08D4069Cu) * 4u, 0xFu, 4u);
    const u32 count = func_08ADE4AC(game, entries, object, 0u);
    func_08AEB82C(game);
    const s32 clamped = amount < -0x80 ? -0x80 : (amount < 0x80 ? amount : 0x80);
    const u32 converted = func_08ADFC5C(game, static_cast<u32>(clamped));
    func_08AE0F64(game, entries, static_cast<s32>(count), converted, scale);
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8 (7 is returned as is); else 0x08B77B04(target),
// then 0x08B75710, which runs with this frame and these registers still live (neither is put back on that path).
GT_FUNCTION(0x08B7564Cu, func_08B7564C, Word, (Game &game, u32 source, u32 target)) {
    KeptFrame kept(game, 0x9F0u,
        {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {31u, 0x9E4u}});
    VisibleRegisters &registers = kept.state.registers;
    Frame &frame = kept.state.frame;
    registers.set(4u, 7u);
    registers.set(3u, 8u);
    registers.set(2u, source);
    registers.set(1u, target);
    u32 mode;
    for (;;) {
        const u32 failed = func_08B7394C(game, target, frame.at(0u));
        mode = word(game, target + 0x4D0u) != word(game, source + 0x10u) ? 0u : 4u;
        registers.set(0u, mode);
        if (failed != 0u) {
            kept.restore();
            return 2u;
        }
        const u32 callback = word(game, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(game, callback,
                {1u, mode | 2u, word(game, source), word(game, source + 4u), source, target}).v0;
            if (answer == 7u) {
                kept.restore();
                return answer;
            }
            if (answer != 8u) {
                kept.restore();
                return 2u;
            }
        }
        if (mode != 0u) break;
        func_08B75204(game, target, frame.at(0u));
    }
    (void)func_08B77B04(game);
    {
        Frame scratch(game, 0x10u);
        const SavedAndReloaded return_address(game, scratch, {{31u, 0x0u}});
        put(game, scratch.at(0u), 0x08B75710u);
    }
    const u64 result = func_08B75710(game, target);
    return static_cast<u32>(result);
}

// (node = a tree node, index = a byte index): the signed byte at that index. A node whose +0x10 pointer is set answers
// the byte at pointer + index. Otherwise its kind byte at +0xC picks: 0 reads the byte at [+0x18] + index; 1 has two
// children ([+0x18] holds the first, whose length is its word +0 and [+0x1C] the second): the walk continues in the
// first child while the index is below that length, else in the second with the index reduced; 2 and up ask the object
// at +0x18 through its virtual slot 2 (+8) to write the byte into the frame (the original loops for ever from 4 on,
// but the test's optimized original falls through to the virtual call). v0 = the signed byte.
GT_FUNCTION(0x08C53ED0u, func_08C53ED0, Word, (Game &game, u32 node, u32 index)) {
    Frame frame(game, 0x20u);
    const Saved callers(game, frame, {{31u, 0x10u}});
    const u32 direct = word(game, node + 0x10u);
    if (direct != 0u) return static_cast<u32>(s8_at(game, direct + index));
    for (;;) {
        const u32 kind = u8_at(game, node + 0xCu);
        if (kind == 1u) {
            const u32 first = word(game, node + 0x18u);
            const u32 length = word(game, first);
            if (index < length) {
                node = first;
            } else {
                node = word(game, node + 0x1Cu);
                index -= length;
            }
        } else if (kind == 0u) {
            return static_cast<u32>(s8_at(game, word(game, node + 0x18u) + index));
        } else {
            const u32 object = word(game, node + 0x18u);
            call_virtual(game, object, 8u, {object, index, 1u, frame.at(0u)});
            return static_cast<u32>(s8_at(game, frame.at(0u)));
        }
    }
}

} // namespace gt::game
