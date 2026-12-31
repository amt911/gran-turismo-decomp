// Functions that share the helpers of this file.
#include "gt/globals/08D40.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08C5.hpp"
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
GT_FUNCTION(0x088AC5ACu, move_to_time, Void, (Game &game, Ptr<Object_088AB42C> self, float value)) {
    {
        GT_FRAME(0x20u);
        const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const SavedFloats caller_float(game, frame, 0x10u, 1u);
        const Ptr<Object_088AC5AC_member> member = address_of(self->f2C);
        const float start = self->pose.f0;
        const float span = self->wheel_pose.f0 - start;
        float fraction = 0.0f;
        if (span != 0.0f) fraction = (value - start) / span;
        self->pose.f0 = value;
        scale_vector2(game, address_of(member->x), fraction);
        const float x = multiply_component(fraction, self->extent_x);
        const float y = multiply_component(fraction, self->extent_y);
        self->extent_x = x;
        self->extent_y = y;
        add_vector2(game, address_of(self->pose.x), address_of(self->pose.x), address_of(member->x));
        const float moved_x = add_component(self->pose.fC, self->extent_x);
        const float moved_y = add_component(self->extent_y, self->pose.angle);
        self->pose.fC = moved_x;
        self->pose.angle = moved_y;
    }
    return place_wheel_points_at_pose(game, self, address_of(self->pose), 1u);
}

// Sets or clears bit 4 of the flags at self + 0x8A (and the bit of `flag` in +0x8B that matches it) around
// 0x08AEB808 / 0x08AEB82C, then does the same on the word at +0xC with `flag` (nonzero sets the bit, zero clears it).
GT_FUNCTION(0x08ADFCECu, set_node_flag, Word, (Game &game, Ptr<Object_08ADDF88> self, u32 flag)) {
    const u32 wanted = flag == 0u ? 0u : 4u;
    const Ptr<Object_08ADF670_bits> flags = self + 0x8Au;
    GT_FRAME(0x20u);
    const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 current = static_cast<u32>(s8(flags->node_flags)) & 4u;
    if (current != wanted) {
        call_enter_hook(game);
        self->node_flags[0u].f0 = u8(self->node_flags[0u].f0) | 4u;
        const u32 changed = (flags->node_flags & ~4u) | wanted;
        flags->node_flags = changed;
        call_leave_hook(game);
    }
    call_enter_hook(game);
    const u32 state = self->flags;
    const u32 next = flag != 0u ? (state | 4u) : (state & ~4u);
    low_word_before(game, next);
    self->flags = next;
    call_leave_hook(game);
    return low_word_left(game);
}

// Lists the entries of `object` in a stack buffer (0x08ADE4AC) and hands them to 0x08AE0F64 with the amount, clamped to
// [-0x80, 0x80] and converted, and the float scale.
GT_FUNCTION(0x08AE1554u, set_matching_levels, Void, (Game &game, u32 object, u32 amount_bits, float scale)) {
    const s32 amount = signed_of(amount_bits);
    GT_FRAME(0x40u);
    const SavedAndReloaded callers(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {30u, 0x1Cu}, {31u, 0x20u}});
    const SavedFloats caller_float(game, frame, 0x30u, 1u);
    call_enter_hook(game);
    VariableFrame alloca_frame(game, 0u);
    const Ptr<u32> entries = alloca_frame.alloca_bytes(g_entry_capacity * 4u, 0xFu, 4u);
    const u32 count = collect_matching_nodes_2(game, entries, object, 0u);
    call_leave_hook(game);
    const s32 clamped = amount < -0x80 ? -0x80 : (amount < 0x80 ? amount : 0x80);
    const u32 converted = func_08ADFC5C(game, static_cast<u32>(clamped));
    set_levels_over_time(game, entries, static_cast<s32>(count), converted, scale);
}

// Runs rounds of 0x08B7394C / 0x08B75204 on the target (a1) until the round's mode or the optional callback ends it.
// a0 = source. Returns 2 on failure or a callback answer other than 7 or 8 (7 is returned as is); else 0x08B77B04(target),
// then 0x08B75710, which runs with this frame and these registers still live (neither is put back on that path).
GT_FUNCTION(0x08B7564Cu, run_unwind_cleanup_phase, Word, (Game &game, Ptr<Object_08B7564C> source, Ptr<Object_08B63574_1> target)) {
    KeptFrame kept(game, 0x9F0u, {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {31u, 0x9E4u}});
    VisibleRegisters &registers = kept.state.registers;
    Frame &frame = kept.state.frame;
    registers.set(4u, 7u);
    registers.set(3u, 8u);
    registers.set(2u, source);
    registers.set(1u, target);
    u32 mode;
    for (;;) {
        const u32 failed = build_frame_state(game, target, frame.at(0u));
        mode = target->index != source->index ? 0u : 4u;
        registers.set(0u, mode);
        if (failed != 0u) {
            kept.restore();
            return 2u;
        }
        const u32 callback = word(game, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 answer = call_pointer(game, callback, {1u, mode | 2u, source->f0, source->f4, source, target}).v0;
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
        update_unwind_return_address(game, target, frame.at(0u));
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
GT_FUNCTION(0x08C53ED0u, get_byte_at_index, Word, (Game &game, Ptr<Object_08C53ED0> node, u32 index)) {
    GT_FRAME(0x20u);
    const Saved callers(game, frame, {{31u, 0x10u}});
    const u32 direct = node->direct;
    if (direct != 0u) return static_cast<u32>(s8_at(game, direct + index));
    for (;;) {
        const u32 kind = node->fC;
        if (kind == 1u) {
            const Ptr<Object_08C53ED0> first = node->f18;
            const u32 length = first->f0;
            if (index < length) {
                node = first;
            } else {
                node = node->next;
                index -= length;
            }
        } else if (kind == 0u) {
            return static_cast<u32>(s8_at(game, node->f18 + index));
        } else {
            const Ptr<Object_08C53ED0> object = node->f18;
            call_virtual(game, object, 8u, {object, index, 1u, frame.at(0u)});
            return static_cast<u32>(s8_at(game, frame.at(0u)));
        }
    }
}

} // namespace gt::game
