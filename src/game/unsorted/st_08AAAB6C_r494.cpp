// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r494 {

using namespace gt::game::structured;

namespace {

// Restores the callee-saved float register f20 (which 08AD56AC saves in its frame and uses for the scale).
struct SavedFloat_r494 {
    SavedFloat_r494(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) : ctx_(ctx), saved_(ctx.fpr[20]) {
        put_float(rt, frame.at(0x10u), saved_);
    }
    ~SavedFloat_r494() { ctx_.fpr[20] = saved_; }
    SavedFloat_r494(const SavedFloat_r494 &) = delete;
    SavedFloat_r494 &operator=(const SavedFloat_r494 &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_;
};

} // namespace

// Looks `key` (a1) up in the map at self+8 (0x08C31D6C), inserts a new node when absent or ordered before the node found,
// then hands the word at +4 of the node's value and the holder self+4 to 0x08A71B00; returns the value and releases the key.
void func_08AAAB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, self + 4u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB30B0u});
    const u32 name = frame.at(4u);
    const u32 map = self + 8u;
    call(rt, ctx, 0x08B85EB8u, {name, key, frame.at(2u)});
    const u32 found = call(rt, ctx, 0x08C31D6Cu, {map, name});

    u32 node = found;
    bool insert = self + 0xCu == found;
    if (!insert) {
        const u32 name_data = word(rt, name);
        const u32 name_length = word(rt, name_data - 0xCu);
        const u32 node_data = word(rt, found + 0x10u);
        const u32 node_length = word(rt, node_data - 0xCu);
        put(rt, frame.at(8u), name_length);
        put(rt, frame.at(0xCu), node_length);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = call(rt, ctx, 0x08B36170u, {name_data, node_data, shorter});
        if (order != 0u) difference = order;
        if (signed_of(difference) < 0) insert = true;
    }
    if (insert) {
        const u32 entry = frame.at(0x10u);
        call(rt, ctx, 0x08B88F44u, {entry, name});
        node = call(rt, ctx, 0x08C335FCu, {map, found, entry});
        put(rt, frame.at(0x14u), 0u);
        const u32 entry_string = word(rt, entry);
        const u32 entry_rep = entry_string - 0xCu;
        if (entry_rep != 0x08D74FD0u &&
            signed_of(call(rt, ctx, 0x08B60804u, {entry_string - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {entry_rep, frame.at(1u)});
        }
    }

    const u32 value = word(rt, node + 0x14u);
    call(rt, ctx, 0x08A71B00u, {holder, word(rt, value + 4u)});
    const u32 name_string = word(rt, name);
    const u32 name_rep = name_string - 0xCu;
    if (name_rep != 0x08D74FD0u &&
        signed_of(call(rt, ctx, 0x08B60804u, {name_string - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {name_rep, frame.at(0u)});
    }
}

// Advances the float level at object+0x25A0 by delta f12 against the up rate (+0x25A8) or down rate (+0x25AC), clamped to
// [0, 1]; returns the product of the floats at +0x2598, +0x259C, the level and +0x25A4.
void func_08AC4B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float delta = float_argument(ctx, 0);
    float level;
    const float up_rate = float_at(rt, object + 0x25A8u);
    if (0.0f < up_rate) {
        const float raised = float_at(rt, object + 0x25A0u) + psp_mul(up_rate, delta);
        if (!(1.0f <= raised)) {
            put_float(rt, object + 0x25A0u, raised);
            level = raised;
        } else {
            put_float(rt, object + 0x25A8u, 0.0f);
            put_float(rt, object + 0x25A0u, 1.0f);
            level = 1.0f;
        }
    } else {
        const float down_rate = float_at(rt, object + 0x25ACu);
        if (0.0f < down_rate) {
            const float lowered = float_at(rt, object + 0x25A0u) - psp_mul(down_rate, delta);
            if (!(lowered <= 0.0f)) {
                put_float(rt, object + 0x25A0u, lowered);
                level = lowered;
            } else {
                put_float(rt, object + 0x25ACu, 0.0f);
                put_float(rt, object + 0x25A0u, 0.0f);
                put8(rt, object + 0x25B2u, 0u);
                level = 0.0f;
            }
        } else {
            level = float_at(rt, object + 0x25A0u);
        }
    }
    const float a = float_at(rt, object + 0x2598u);
    const float b = float_at(rt, object + 0x259Cu);
    const float d = float_at(rt, object + 0x25A4u);
    give_float(ctx, psp_mul(psp_mul(psp_mul(a, b), level), d));
}

// Searches the entries of the array at word(table + 4) + 0x30 for the one whose range [running, running + count) holds index;
// copies the index-th element to destination with 0x08B7C830 and returns 1, or clears destination and returns 0.
void func_08AC972C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    const s32 index = signed_of(argument(ctx, 4));
    GuestVarFrame frame(ctx, 0x40u);
    const u32 array = word(rt, table + 4u);
    const u32 begin = array + 0x30u;
    const u32 end = word(rt, begin + 4u);
    const u32 end_byte = destination + size;
    s32 running = 0;
    for (u32 cursor = word(rt, begin); cursor != end; cursor += 4u) {
        const u32 element = word(rt, cursor);
        if (element == 0u) continue;
        const u32 inner = word(rt, element + 0x10u);
        const u32 count = call(rt, ctx, 0x08ADC988u, {inner, 0u});
        const s32 stop = static_cast<s32>(count) + running;
        if (index < running || index >= stop) {
            running = stop;
            continue;
        }
        const u32 buffer = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
        call(rt, ctx, 0x08ADC988u, {inner, buffer});
        const u32 chosen = word(rt, buffer + static_cast<u32>(index - running) * 4u);
        call(rt, ctx, 0x08B7C830u, {destination, chosen, size});
        put8(rt, end_byte - 1u, 0u);
        give(ctx, 1u);
        return;
    }
    put8(rt, destination, 0u);
    give(ctx, 0u);
}

// Passes the float triple at self+0x40 (f12-f14), its sum with the one at self+0x4C (f15-f17) and the triple at
// self+0x58 (f18, f19, the last one on the stack; also its address in a1) and calls 0x08B509EC (look-at matrix into self+0x40).
void func_08AD1040(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = self + 0x40u;
    const u32 second = self + 0x4Cu;
    const u32 tail = self + 0x58u;
    GuestFrame frame(ctx, 0x20u);
    const float first_x = float_at(rt, first);
    const float first_y = float_at(rt, first + 4u);
    const float first_z = float_at(rt, first + 8u);
    const float second_x = float_at(rt, second);
    const float second_y = float_at(rt, second + 4u);
    const float second_z = float_at(rt, second + 8u);
    const float sum_z = first_z + second_z;
    const float sum_x = first_x + second_x;
    const float sum_y = first_y + second_y;
    const float tail_x = float_at(rt, tail);
    const float tail_y = float_at(rt, tail + 4u);
    const float tail_z = float_at(rt, tail + 8u);
    put_float(rt, frame.at(0u), tail_z);
    call(rt, ctx, 0x08B509ECu, {self, tail}, {first_x, first_y, first_z, sum_x, sum_y, sum_z, tail_x, tail_y, tail_z});
}

// Scales (f12, f13): x clamped at 0 (an unordered c.lt.s leaves x as it is) times 1 / sqrt(x*x + 4*y*y), times
// self[0x258] * self[0x25C]; returned in f0.
void func_08AD23E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float squared_length = psp_mul(x, x) + psp_mul(psp_mul(y, y), 4.0f);
    const float length = std::sqrt(squared_length);
    float scale = psp_mul(x, 1.0f / length);
    if (scale < 0.0f) scale = 0.0f;
    const float factor = float_at(rt, self + 0x258u);
    const float weight = float_at(rt, self + 0x25Cu);
    give_float(ctx, psp_mul(scale, psp_mul(factor, weight)));
}

// Feeds the motion of the object (a0): its target at +0x10 receives +0x1C * +0x20 and +0x1C * +0x24 (0x08AE0520,
// 0x08AE0620), the hook at 0x08CDFA84 gets 0.25 * +0x14, then tail-jumps to 0x08AE06B8(target, f12 = +0x18).
void func_08AD56AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = word(rt, self + 0x10u);
    const float scale = float_at(rt, self + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const SavedFloat_r494 saved_float(rt, ctx, frame);
        call(rt, ctx, 0x08AE0520u, {target}, {psp_mul(scale, float_at(rt, self + 0x20u))});
        call(rt, ctx, 0x08AE0620u, {target}, {psp_mul(scale, float_at(rt, self + 0x24u))});
        const u32 hook = word(rt, 0x08CDFA84u);
        call_pointer(rt, ctx, hook, {target}, {psp_mul(float_at(rt, self + 0x14u), 0.25f)});
    }
    tail_call(ctx, 0x08AE06B8u, {target});
}

} // namespace st_08AAAB6C_r494
} // namespace gt::game

GT_DECOMP(0x08AAAB6Cu, gt::game::st_08AAAB6C_r494::func_08AAAB6C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC4B78u, gt::game::st_08AAAB6C_r494::func_08AC4B78, gt::ReturnKind::Float);
GT_DECOMP(0x08AC972Cu, gt::game::st_08AAAB6C_r494::func_08AC972C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1040u, gt::game::st_08AAAB6C_r494::func_08AD1040, gt::ReturnKind::Word);
GT_DECOMP(0x08AD23E4u, gt::game::st_08AAAB6C_r494::func_08AD23E4, gt::ReturnKind::Float);
GT_DECOMP(0x08AD56ACu, gt::game::st_08AAAB6C_r494::func_08AD56AC, gt::ReturnKind::Word);
