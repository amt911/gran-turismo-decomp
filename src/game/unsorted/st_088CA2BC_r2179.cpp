// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Dispatches on the mode (a1): 0 calls 0x08B77D5C(0); 1 calls the object at *a2's vtable slot 0x3C and passes its
// result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const SavedRegisters_r2179 saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (argument(ctx, 1) == 0u) call(rt, ctx, 0x08B77D5Cu, {0u});
    give(ctx, 1u);
    if (argument(ctx, 1) != 1u) {
        saved.restore_all();
        return;
    }
    const u32 object = word(rt, argument(ctx, 2));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB28D0u});
    const u32 result = call_virtual(rt, ctx, object, 0x3Cu, {object});
    call(rt, ctx, 0x08B77D5Cu, {result});
    saved.restore(16u);
    leave_return_address_r2179(ctx, 0x08AA0D00u);
}

// Measures every candidate pair of object (+0x1C0 byte pairs, count in bits 25-29 of +0x1FC) against the two
// position sources and keeps the nearest one. a1 = target object, t0 = distance output, t1 = vector output,
// t2 = other float output. v0 = chosen pair index or -1.
void func_08B036F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target_object = argument(ctx, 1);
    const u32 source_a = argument(ctx, 2);
    const u32 source_b = argument(ctx, 3);
    const u32 distance_out = argument(ctx, 4);
    const u32 vector_out = argument(ctx, 5);
    const u32 other_out = argument(ctx, 6);
    GuestFrame frame(ctx, 0x100u);
    put(rt, frame.at(0xA4u), target_object);
    put(rt, frame.at(0xA8u), distance_out);
    put(rt, frame.at(0xACu), vector_out);
    put(rt, frame.at(0xB0u), other_out);
    const u32 pairs = object + 0x1C0u;
    const auto candidate_count = [&] { return (word(rt, object + 0x1FCu) >> 25) & 0x1Fu; };
    float best = float_of(0x7F7FFFFFu);
    float best_other = 0.0f;
    put(rt, frame.at(0xA0u), 0xFFFFFFFFu);
    if (candidate_count() != 0u) {
        const u32 first_vec = frame.at(0x48u);
        const u32 scratch = frame.at(0x78u);
        const u32 measured = frame.at(0x6Cu);
        u32 entry = pairs;
        u32 index = 0u;
        for (;;) {
            const u32 point_a = call(rt, ctx, 0x08C45D8Cu, {object + (u8_at(rt, entry) << 4)});
            const u32 point_b = call(rt, ctx, 0x08C45D8Cu, {object + (u8_at(rt, entry + 1u) << 4)});
            const GuestResult sums = call_full(rt, ctx, 0x08BAC270u, {point_b, point_a});
            put(rt, frame.at(0x34u), sums.v0);
            put(rt, frame.at(0x38u), sums.v1);
            put(rt, frame.at(0x90u), sums.v0);
            put(rt, frame.at(0x94u), sums.v1);
            call(rt, ctx, 0x08BAC428u, {first_vec, sums.v0, sums.v1});
            call(rt, ctx, 0x08B03448u, {point_a, first_vec, source_a, source_b, frame.at(0x04u), frame.at(0x08u)});
            const GuestResult part_a = call_full(rt, ctx, 0x08C45EA8u, {first_vec}, {float_at(rt, frame.at(0x04u))});
            put(rt, frame.at(0x24u), part_a.v0);
            put(rt, frame.at(0x28u), part_a.v1);
            put(rt, frame.at(0x90u), part_a.v0);
            put(rt, frame.at(0x94u), part_a.v1);
            const GuestResult shape_a = call_full(rt, ctx, 0x08C498A0u, {point_a, frame.at(0x24u)});
            put(rt, frame.at(0x30u), shape_a.v1);
            put(rt, frame.at(0x2Cu), shape_a.v0);
            put(rt, frame.at(0x90u), shape_a.v0);
            put(rt, frame.at(0x94u), shape_a.v1);
            call(rt, ctx, 0x08BBBECCu, {scratch, word(rt, shape_a.v1), shape_a.v1 + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0x54u), word(rt, frame.at(0x2Cu)), scratch});
            const GuestResult part_b = call_full(rt, ctx, 0x08C45EA8u, {source_b}, {float_at(rt, frame.at(0x08u))});
            put(rt, frame.at(0x14u), part_b.v0);
            put(rt, frame.at(0x18u), part_b.v1);
            put(rt, frame.at(0x90u), part_b.v0);
            put(rt, frame.at(0x94u), part_b.v1);
            const GuestResult shape_b = call_full(rt, ctx, 0x08C498A0u, {source_a, frame.at(0x14u)});
            put(rt, frame.at(0x20u), shape_b.v1);
            put(rt, frame.at(0x1Cu), shape_b.v0);
            put(rt, frame.at(0x90u), shape_b.v0);
            put(rt, frame.at(0x94u), shape_b.v1);
            call(rt, ctx, 0x08BBBECCu, {scratch, word(rt, shape_b.v1), shape_b.v1 + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0x60u), word(rt, frame.at(0x1Cu)), scratch});
            const GuestResult joined = call_full(rt, ctx, 0x08BAC270u, {frame.at(0x54u), frame.at(0x60u)});
            put(rt, frame.at(0x0Cu), joined.v0);
            put(rt, frame.at(0x10u), joined.v1);
            put(rt, frame.at(0x90u), joined.v0);
            put(rt, frame.at(0x94u), joined.v1);
            call(rt, ctx, 0x08BAC428u, {measured, joined.v0, joined.v1});
            const float near = call_float(rt, ctx, 0x08BBBEC4u, {word(rt, frame.at(0xA4u)), measured});
            if (!(near <= 0.0f)) {
                const float candidate = call_float(rt, ctx, 0x08BBBEC4u, {measured, measured});
                if (candidate < best) {
                    put(rt, frame.at(0x3Cu), word(rt, frame.at(0x6Cu)));
                    put(rt, frame.at(0x40u), word(rt, frame.at(0x70u)));
                    put(rt, frame.at(0x44u), word(rt, frame.at(0x74u)));
                    best = candidate;
                    best_other = float_at(rt, frame.at(0x08u));
                    put(rt, frame.at(0xA0u), index);
                }
            }
            index += 1u;
            entry += 2u;
            if (index >= candidate_count()) break;
        }
    }
    if (best == 0.0f) {
        put(rt, frame.at(0xA0u), 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const float root = std::sqrt(best);
    const u32 distance_target = word(rt, frame.at(0xA8u));
    if (distance_target != 0u) put_float(rt, distance_target, root);
    const u32 vector_target = word(rt, frame.at(0xACu));
    u32 other_target = word(rt, frame.at(0xB0u));
    if (vector_target != 0u) {
        const u32 built = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x3Cu)});
        put(rt, frame.at(0x00u), built);
        call(rt, ctx, 0x08BBBEF8u, {word(rt, frame.at(0xACu)), built});
        other_target = word(rt, frame.at(0xB0u));
    }
    if (other_target != 0u) put_float(rt, other_target, best_other);
    give(ctx, word(rt, frame.at(0xA0u)));
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
void func_08B08B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 byte_8 = u8_at(rt, source + 8u);
    const u32 word_0 = word(rt, source);
    const u32 word_4 = word(rt, source + 4u);
    const u32 byte_9 = u8_at(rt, source + 9u);
    const u32 byte_a = u8_at(rt, source + 0xAu);
    const u32 word_c = word(rt, source + 0xCu);
    const u32 byte_38 = static_cast<u32>(s8_at(rt, source + 0x38u));
    const u32 byte_39 = static_cast<u32>(s8_at(rt, source + 0x39u));
    const u32 byte_3a = static_cast<u32>(s8_at(rt, source + 0x3Au));
    const u32 half_1a4 = u16_at(rt, source + 0x1A4u);
    const u32 half_3c = static_cast<u32>(s16_at(rt, source + 0x3Cu));
    put8(rt, destination + 8u, byte_8);
    put(rt, destination, word_0);
    put(rt, destination + 4u, word_4);
    put8(rt, destination + 9u, byte_9);
    put8(rt, destination + 0xAu, byte_a);
    put(rt, destination + 0xCu, word_c);
    put8(rt, destination + 0x38u, byte_38);
    put8(rt, destination + 0x39u, byte_39);
    put8(rt, destination + 0x3Au, byte_3a);
    put16(rt, destination + 0x1A4u, half_1a4);
    put16(rt, destination + 0x3Cu, half_3c);
    call(rt, ctx, 0x08B09298u,
         {destination + 0x10u, source + 0x10u, word_4, byte_9, byte_a, word_c, byte_38, byte_39});
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    copy_blocks_r2179(rt, destination + 0x44u, source + 0x44u, 0xA0u);
    copy_blocks_r2179(rt, destination + 0xE4u, source + 0xE4u, 0xC0u);
    const u32 last = word(rt, source + 0x1A8u);
    put(rt, destination + 0x1A8u, last);
    give(ctx, last);
}

} // namespace st_088CA2BC_r2179
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC_r2179::func_088CA2BC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AA0CACu, gt::game::st_088CA2BC_r2179::func_08AA0CAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B036F8u, gt::game::st_088CA2BC_r2179::func_08B036F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B08B60u, gt::game::st_088CA2BC_r2179::func_08B08B60, gt::ReturnKind::Word);
