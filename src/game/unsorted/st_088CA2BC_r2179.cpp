// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_088CA2BC_r2179
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CA2BC_r2179;

// Measures every candidate pair of object (+0x1C0 byte pairs, count in bits 25-29 of +0x1FC) against the two
// position sources and keeps the nearest one. a1 = target object, t0 = distance output, t1 = vector output,
// t2 = other float output. v0 = chosen pair index or -1.
GT_FUNCTION(0x08B036F8u, find_nearest_segment_pair, Word,
            (Game &game, Ptr<Object_08B036F8> object, u32 target_object, u32 source_a, Ptr<Object_08B036F8_3> source_b, u32 distance_out, u32 vector_out, u32 other_out)) {
    GT_FRAME(0x100u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(u32[4], local_14, 0x14u);
    GT_LOCAL(u32[6], local_24, 0x24u);
    GT_LOCAL(u32[3], local_3C, 0x3Cu);
    GT_LOCAL(float, local_54, 0x54u);
    GT_LOCAL(float, local_60, 0x60u);
    GT_LOCAL(u32, local_A0, 0xA0u);
    GT_LOCAL(u32, local_A4, 0xA4u);
    GT_LOCAL(u32, local_A8, 0xA8u);
    GT_LOCAL(u32, local_AC, 0xACu);
    GT_LOCAL(u32, local_B0, 0xB0u);
    local_A4 = target_object;
    local_A8 = distance_out;
    local_AC = vector_out;
    local_B0 = other_out;
    const Ptr<Object_08B036F8_entry> pairs = address_of(object->f1C0);
    const auto candidate_count = [&] { return (object->f1FC >> 25) & 0x1Fu; };
    float best = float_of(0x7F7FFFFFu);
    float best_other = 0.0f;
    local_A0 = 0xFFFFFFFFu;
    if (candidate_count() != 0u) {
        GT_LOCAL(Object_08B03448_1, first_vec, 0x48u);
        const u32 scratch = frame.at(0x78u);
        GT_LOCAL(Object_08BAE2B0, measured, 0x6Cu);
        Ptr<Object_08B036F8_entry> entry = pairs;
        u32 index = 0u;
        for (;;) {
            const u32 point_a = func_08C45D8C(game, object + (u32(entry->f0) << 4));
            const u32 point_b = func_08C45D8C(game, object + (u32(entry->f1) << 4));
            const u64 sums = func_08BAC270(game, point_b, point_a);
            local_24[4] = static_cast<u32>(sums);
            local_24[5] = static_cast<u32>(sums >> 32);
            put(game, frame.at(0x90u), static_cast<u32>(sums));
            put(game, frame.at(0x94u), static_cast<u32>(sums >> 32));
            subtract_vectors(game, &first_vec.first_vector.x, static_cast<u32>(sums), static_cast<u32>(sums >> 32));
            compute_closest_segment_parameters(game, point_a, &first_vec, source_a, address_of(source_b->f0), &local_4, frame.at(0x08u));
            const u64 part_a = func_08C45EA8(game, address_of(first_vec), local_4);
            local_24[0] = static_cast<u32>(part_a);
            local_24[1] = static_cast<u32>(part_a >> 32);
            put(game, frame.at(0x90u), static_cast<u32>(part_a));
            put(game, frame.at(0x94u), static_cast<u32>(part_a >> 32));
            const u64 shape_a = func_08C498A0(game, point_a, address_of(local_24[0]));
            local_24[3] = static_cast<u32>(shape_a >> 32);
            local_24[2] = static_cast<u32>(shape_a);
            put(game, frame.at(0x90u), static_cast<u32>(shape_a));
            put(game, frame.at(0x94u), static_cast<u32>(shape_a >> 32));
            scale_vector(game, scratch, word(game, static_cast<u32>(shape_a >> 32)), static_cast<u32>(shape_a >> 32) + 4u);
            add_vector3_2(game, &local_54, local_24[2], scratch);
            const u64 part_b = func_08C45EA8(game, source_b, float_at(game, frame.at(0x08u)));
            local_14[0] = static_cast<u32>(part_b);
            local_14[1] = static_cast<u32>(part_b >> 32);
            put(game, frame.at(0x90u), static_cast<u32>(part_b));
            put(game, frame.at(0x94u), static_cast<u32>(part_b >> 32));
            const u64 shape_b = func_08C498A0(game, source_a, address_of(local_14[0]));
            local_14[3] = static_cast<u32>(shape_b >> 32);
            local_14[2] = static_cast<u32>(shape_b);
            put(game, frame.at(0x90u), static_cast<u32>(shape_b));
            put(game, frame.at(0x94u), static_cast<u32>(shape_b >> 32));
            scale_vector(game, scratch, word(game, static_cast<u32>(shape_b >> 32)), static_cast<u32>(shape_b >> 32) + 4u);
            add_vector3_2(game, &local_60, local_14[2], scratch);
            const u64 joined = func_08BAC270(game, address_of(local_54), address_of(local_60));
            put(game, frame.at(0x0Cu), static_cast<u32>(joined));
            put(game, frame.at(0x10u), static_cast<u32>(joined >> 32));
            put(game, frame.at(0x90u), static_cast<u32>(joined));
            put(game, frame.at(0x94u), static_cast<u32>(joined >> 32));
            subtract_vectors(game, &measured.x, static_cast<u32>(joined), static_cast<u32>(joined >> 32));
            const float near = func_08BBBEC4(game, word(game, frame.at(0xA4u)), &measured);
            if (!(near <= 0.0f)) {
                const float candidate = func_08BBBEC4(game, &measured, &measured);
                if (candidate < best) {
                    local_3C[0] = bits(measured.x);
                    local_3C[1] = bits(measured.y);
                    local_3C[2] = bits(measured.z);
                    best = candidate;
                    best_other = float_at(game, frame.at(0x08u));
                    put(game, frame.at(0xA0u), index);
                }
            }
            index += 1u;
            ++entry;
            if (index >= candidate_count()) break;
        }
    }
    if (best == 0.0f) {
        local_A0 = 0xFFFFFFFFu;
        return 0xFFFFFFFFu;
    }
    const float root = std::sqrt(best);
    const Ptr<float> distance_target = local_A8;
    if (distance_target != 0u) *distance_target = root;
    const u32 vector_target = local_AC;
    Ptr<float> other_target = local_B0;
    if (vector_target != 0u) {
        const Ptr<Vector3> built = func_08BBBE8C(game, address_of(local_3C[0]));
        local_0 = built;
        normalize_vector(game, local_AC, built);
        other_target = local_B0;
    }
    if (other_target != 0u) *other_target = best_other;
    return local_A0;
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
GT_FUNCTION(0x08B08B60u, copy_game_information, Void, (Game &game, Ptr<Object_08B08B60> destination, Ptr<Object_0885E194_2> source)) {
    GT_FRAME(0x10u);
    const u32 byte_8 = source->f8;
    const u32 word_0 = source->f0;
    const u32 word_4 = source->f4;
    const u32 byte_9 = source->f9;
    const u32 byte_a = source->fA;
    const u32 word_c = source->fC;
    const u32 byte_38 = static_cast<u32>(source->f10.f28);
    const u32 byte_39 = static_cast<u32>(source->f10.f29);
    const u32 byte_3a = static_cast<u32>(source->f10.f2A);
    const u32 half_1a4 = source->f1A4;
    const u32 half_3c = static_cast<u32>(source->f10.f2C);
    destination->f8 = byte_8;
    destination->f0 = word_0;
    destination->f4 = word_4;
    destination->f9 = byte_9;
    destination->fA = byte_a;
    destination->fC = word_c;
    destination->f38 = byte_38;
    destination->f39 = byte_39;
    destination->f3A = byte_3a;
    destination->f1A4 = half_1a4;
    destination->f3C = half_3c;
    copy_ten_words(game, destination + 0x10u, source + 0x10u);
    destination->f40 = source->f40;
    copy_blocks_r2179(game, destination + 0x44u, source + 0x44u, 0xA0u);
    copy_blocks_r2179(game, destination + 0xE4u, source + 0xE4u, 0xC0u);
    const u32 last = source->f1A8;
    destination->f1A8 = last;
}

} // namespace gt::game

