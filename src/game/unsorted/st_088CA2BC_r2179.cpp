// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC_r2179 {

using namespace gt::game::structured;

namespace {

// The epilogue's reload: the saved registers come back from their frame slots, which a callee may have rewritten.
// The constructor stores them as the prologue does.
class SavedRegisters_r2179 {
public:
    SavedRegisters_r2179(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                         std::initializer_list<std::pair<unsigned, u32>> slots)
        : rt_(rt), ctx_(ctx) {
        for (const auto &[reg, offset] : slots) {
            regs_[count_] = reg;
            addresses_[count_] = frame.at(offset);
            put(rt, addresses_[count_], ctx.gpr[reg]);
            ++count_;
        }
    }
    void restore(unsigned reg) const {
        for (unsigned i = 0u; i < count_; ++i)
            if (regs_[i] == reg) ctx_.gpr[reg] = word(rt_, addresses_[i]);
    }
    void restore_all() const {
        for (unsigned i = 0u; i < count_; ++i) ctx_.gpr[regs_[i]] = word(rt_, addresses_[i]);
    }

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    unsigned regs_[10] = {};
    u32 addresses_[10] = {};
    unsigned count_ = 0u;
};
// ra as the last `jal` of a function leaves it, when the epilogue loaded ra before that call.
static void leave_return_address_r2179(AllegrexContext &ctx, u32 address) { ctx.gpr[31] = address; }
// The caller's f20-f23, reloaded from the frame.
static void reload_floats_r2179(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 4u; ++i) ctx.fpr[20u + i] = float_at(rt, frame.at(0xD0u + i * 4u));
}
// Copies size bytes in blocks of 16: four words are read before any of them is written.
static void copy_blocks_r2179(Runtime &rt, u32 destination, u32 source, u32 size) {
    const bool unaligned = ((destination | source) & 3u) != 0u;
    for (u32 offset = 0u; offset < size; offset += 0x10u) {
        u32 block[4];
        for (u32 part = 0u; part < 4u; ++part) {
            const u32 from = source + offset + part * 4u;
            block[part] = unaligned ? unaligned_word(rt, from) : word(rt, from);
        }
        for (u32 part = 0u; part < 4u; ++part) {
            const u32 to = destination + offset + part * 4u;
            if (unaligned) put_unaligned(rt, to, block[part]);
            else put(rt, to, block[part]);
        }
    }
}

} // namespace

// Contact probe of the world object at self + 0xC, offered to the listener at self + 0x14 with up to three candidate pairs (low/high first).
// On acceptance point_out (and normal_out, when given) receive the hit; returns the last candidate pair in v0:v1.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const SavedRegisters_r2179 saved(rt, ctx, frame,
                                     {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                                      {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    // The caller's f20-f23 (float argument n is f12 + n), saved in the frame.
    put_float(rt, frame.at(0xD0u), float_argument(ctx, 8u));
    put_float(rt, frame.at(0xD4u), float_argument(ctx, 9u));
    put_float(rt, frame.at(0xD8u), float_argument(ctx, 10u));
    put_float(rt, frame.at(0xDCu), float_argument(ctx, 11u));
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    put(rt, frame.at(0x94u), first_high);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            const u32 saved_low = word(rt, frame.at(0x90u));
            const u32 saved_high = word(rt, frame.at(0x94u));
            put(rt, frame.at(0x30u), saved_low);
            put(rt, frame.at(0x34u), saved_high);
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                const u32 normal_y = word(rt, frame.at(0x1Cu));
                const u32 normal_x = word(rt, frame.at(0x18u));
                put(rt, frame.at(0x3Cu), normal_y);
                const u32 normal_z = word(rt, frame.at(0x20u));
                put(rt, frame.at(0x38u), normal_x);
                put(rt, frame.at(0x40u), normal_z);
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                const float unit_y = float_at(rt, frame.at(0x3Cu));
                const float unit_z = float_at(rt, frame.at(0x40u));
                const float unit_x = float_at(rt, frame.at(0x38u));
                put_float(rt, normal_out + 4u, unit_y);
                put_float(rt, normal_out, unit_x);
                put_float(rt, normal_out + 8u, unit_z);
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
    saved.restore_all();
    reload_floats_r2179(rt, ctx, frame);
}

} // namespace st_088CA2BC_r2179
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CA2BC_r2179;

// Measures every candidate pair of object (+0x1C0 byte pairs, count in bits 25-29 of +0x1FC) against the two
// position sources and keeps the nearest one. a1 = target object, t0 = distance output, t1 = vector output,
// t2 = other float output. v0 = chosen pair index or -1.
GT_FUNCTION(0x08B036F8u, func_08B036F8, Word,
            (Game &game, u32 object, u32 target_object, u32 source_a, u32 source_b, u32 distance_out, u32 vector_out, u32 other_out)) {
    Frame frame(game, 0x100u);
    put(game, frame.at(0xA4u), target_object);
    put(game, frame.at(0xA8u), distance_out);
    put(game, frame.at(0xACu), vector_out);
    put(game, frame.at(0xB0u), other_out);
    const u32 pairs = object + 0x1C0u;
    const auto candidate_count = [&] { return (word(game, object + 0x1FCu) >> 25) & 0x1Fu; };
    float best = float_of(0x7F7FFFFFu);
    float best_other = 0.0f;
    put(game, frame.at(0xA0u), 0xFFFFFFFFu);
    if (candidate_count() != 0u) {
        const u32 first_vec = frame.at(0x48u);
        const u32 scratch = frame.at(0x78u);
        const u32 measured = frame.at(0x6Cu);
        u32 entry = pairs;
        u32 index = 0u;
        for (;;) {
            const u32 point_a = func_08C45D8C(game, object + (u8_at(game, entry) << 4));
            const u32 point_b = func_08C45D8C(game, object + (u8_at(game, entry + 1u) << 4));
            const u64 sums = func_08BAC270(game, point_b, point_a);
            put(game, frame.at(0x34u), static_cast<u32>(sums));
            put(game, frame.at(0x38u), static_cast<u32>(sums >> 32));
            put(game, frame.at(0x90u), static_cast<u32>(sums));
            put(game, frame.at(0x94u), static_cast<u32>(sums >> 32));
            func_08BAC428(game, first_vec, static_cast<u32>(sums), static_cast<u32>(sums >> 32));
            func_08B03448(game, point_a, first_vec, source_a, source_b, frame.at(0x04u), frame.at(0x08u));
            const u64 part_a = func_08C45EA8(game, first_vec, float_at(game, frame.at(0x04u)));
            put(game, frame.at(0x24u), static_cast<u32>(part_a));
            put(game, frame.at(0x28u), static_cast<u32>(part_a >> 32));
            put(game, frame.at(0x90u), static_cast<u32>(part_a));
            put(game, frame.at(0x94u), static_cast<u32>(part_a >> 32));
            const u64 shape_a = func_08C498A0(game, point_a, frame.at(0x24u));
            put(game, frame.at(0x30u), static_cast<u32>(shape_a >> 32));
            put(game, frame.at(0x2Cu), static_cast<u32>(shape_a));
            put(game, frame.at(0x90u), static_cast<u32>(shape_a));
            put(game, frame.at(0x94u), static_cast<u32>(shape_a >> 32));
            func_08BBBECC(game, scratch, word(game, static_cast<u32>(shape_a >> 32)), static_cast<u32>(shape_a >> 32) + 4u);
            func_08BAE2FC(game, frame.at(0x54u), word(game, frame.at(0x2Cu)), scratch);
            const u64 part_b = func_08C45EA8(game, source_b, float_at(game, frame.at(0x08u)));
            put(game, frame.at(0x14u), static_cast<u32>(part_b));
            put(game, frame.at(0x18u), static_cast<u32>(part_b >> 32));
            put(game, frame.at(0x90u), static_cast<u32>(part_b));
            put(game, frame.at(0x94u), static_cast<u32>(part_b >> 32));
            const u64 shape_b = func_08C498A0(game, source_a, frame.at(0x14u));
            put(game, frame.at(0x20u), static_cast<u32>(shape_b >> 32));
            put(game, frame.at(0x1Cu), static_cast<u32>(shape_b));
            put(game, frame.at(0x90u), static_cast<u32>(shape_b));
            put(game, frame.at(0x94u), static_cast<u32>(shape_b >> 32));
            func_08BBBECC(game, scratch, word(game, static_cast<u32>(shape_b >> 32)), static_cast<u32>(shape_b >> 32) + 4u);
            func_08BAE2FC(game, frame.at(0x60u), word(game, frame.at(0x1Cu)), scratch);
            const u64 joined = func_08BAC270(game, frame.at(0x54u), frame.at(0x60u));
            put(game, frame.at(0x0Cu), static_cast<u32>(joined));
            put(game, frame.at(0x10u), static_cast<u32>(joined >> 32));
            put(game, frame.at(0x90u), static_cast<u32>(joined));
            put(game, frame.at(0x94u), static_cast<u32>(joined >> 32));
            func_08BAC428(game, measured, static_cast<u32>(joined), static_cast<u32>(joined >> 32));
            const float near = func_08BBBEC4(game, word(game, frame.at(0xA4u)), measured);
            if (!(near <= 0.0f)) {
                const float candidate = func_08BBBEC4(game, measured, measured);
                if (candidate < best) {
                    put(game, frame.at(0x3Cu), word(game, frame.at(0x6Cu)));
                    put(game, frame.at(0x40u), word(game, frame.at(0x70u)));
                    put(game, frame.at(0x44u), word(game, frame.at(0x74u)));
                    best = candidate;
                    best_other = float_at(game, frame.at(0x08u));
                    put(game, frame.at(0xA0u), index);
                }
            }
            index += 1u;
            entry += 2u;
            if (index >= candidate_count()) break;
        }
    }
    if (best == 0.0f) {
        put(game, frame.at(0xA0u), 0xFFFFFFFFu);
        return 0xFFFFFFFFu;
    }
    const float root = std::sqrt(best);
    const u32 distance_target = word(game, frame.at(0xA8u));
    if (distance_target != 0u) put_float(game, distance_target, root);
    const u32 vector_target = word(game, frame.at(0xACu));
    u32 other_target = word(game, frame.at(0xB0u));
    if (vector_target != 0u) {
        const u32 built = func_08BBBE8C(game, frame.at(0x3Cu));
        put(game, frame.at(0x00u), built);
        func_08BBBEF8(game, word(game, frame.at(0xACu)), built);
        other_target = word(game, frame.at(0xB0u));
    }
    if (other_target != 0u) put_float(game, other_target, best_other);
    return word(game, frame.at(0xA0u));
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
GT_FUNCTION(0x08B08B60u, func_08B08B60, Void, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 byte_8 = u8_at(game, source + 8u);
    const u32 word_0 = word(game, source);
    const u32 word_4 = word(game, source + 4u);
    const u32 byte_9 = u8_at(game, source + 9u);
    const u32 byte_a = u8_at(game, source + 0xAu);
    const u32 word_c = word(game, source + 0xCu);
    const u32 byte_38 = static_cast<u32>(s8_at(game, source + 0x38u));
    const u32 byte_39 = static_cast<u32>(s8_at(game, source + 0x39u));
    const u32 byte_3a = static_cast<u32>(s8_at(game, source + 0x3Au));
    const u32 half_1a4 = u16_at(game, source + 0x1A4u);
    const u32 half_3c = static_cast<u32>(s16_at(game, source + 0x3Cu));
    put8(game, destination + 8u, byte_8);
    put(game, destination, word_0);
    put(game, destination + 4u, word_4);
    put8(game, destination + 9u, byte_9);
    put8(game, destination + 0xAu, byte_a);
    put(game, destination + 0xCu, word_c);
    put8(game, destination + 0x38u, byte_38);
    put8(game, destination + 0x39u, byte_39);
    put8(game, destination + 0x3Au, byte_3a);
    put16(game, destination + 0x1A4u, half_1a4);
    put16(game, destination + 0x3Cu, half_3c);
    func_08B09298(game, destination + 0x10u, source + 0x10u);
    put(game, destination + 0x40u, word(game, source + 0x40u));
    copy_blocks_r2179(game, destination + 0x44u, source + 0x44u, 0xA0u);
    copy_blocks_r2179(game, destination + 0xE4u, source + 0xE4u, 0xC0u);
    const u32 last = word(game, source + 0x1A8u);
    put(game, destination + 0x1A8u, last);
}

} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC_r2179::func_088CA2BC, gt::ReturnKind::DoubleWord);
