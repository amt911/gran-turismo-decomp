// Structured rewrites of functions from 08AEDD28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/globals/08D46.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEDD28 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_r497(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r497(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

// Tail jump with float arguments (f12 on).
static void tail_call_float_r497(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) ctx.fpr[reg++] = value;
    tail_call(ctx, address, arguments);
}

// Copies a vector of three words; all are read before the first is written (+8, +0, +4).
static void copy_vector_r497(Runtime &rt, u32 to, u32 from) {
    const u32 z = word(rt, from + 8u);
    const u32 x = word(rt, from);
    const u32 y = word(rt, from + 4u);
    put(rt, to + 8u, z);
    put(rt, to, x);
    put(rt, to + 4u, y);
}

} // namespace

} // namespace st_08AEDD28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AEDD28;

// Mixes the active voices' samples into the output buffer for `frames` frames: fetches each voice's samples (or resamples
// them into 0x08D46040), optionally passes them to the callback at block+0x490, scales by +0x40/+0x42 and mixes or
// overwrites the output, then 0x08AED010 ends the voice. Returns the caller's mode word from stack slot 8.
GT_FUNCTION(0x08AEDD28u, mix_active_voices, Word, (Game &game, Ptr<Object_08AEC210> output, u32 frames_in, u32 value)) {
    constexpr u32 kBlock = &g_08D41AD0;
    constexpr u32 kTable = data_voice_mix_table;
    constexpr u32 kMix = data_voice_mix_constant;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    local_0 = output;
    local_4 = frames_in;
    local_8 = value;
    if (signed_of(word(game, kBlock + 0x47Cu)) <= 0) {
        return local_8;
    }
    local_10 = frames_in - 1u;
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const Ptr<Object_08AECF9C> channel = word(game, kBlock + 0x478u) + offset;
        if (channel->f38 == 0u || channel->f3B != 0) {
            ++index;
            offset += 0x60B0u;
            if (signed_of(index) >= s32_at(game, kBlock + 0x47Cu)) break;
            continue;
        }
        const u32 samples = func_08AECF9C(game, channel);
        local_C = samples;
        if (signed_of(samples) <= 0) {
            channel->f39 = 0u;
            ++index;
            offset += 0x60B0u;
            if (signed_of(index) >= s32_at(game, kBlock + 0x47Cu)) break;
            continue;
        }
        channel->f39 = 1u;
        local_C = static_cast<u32>(signed_of(samples) >> 2);
        u32 frames = local_4;
        if (channel->f60A4 != 0x1000u) {
            const s32 rate = s16_at(game, channel + 0x60A4u);
            const s32 position = s16_at(game, channel + 0x60A6u);
            frames = static_cast<u32>((position + signed_of(local_10) * rate + 0xFFF) >> 12) + 1u;
        }
        const u32 available = get_contiguous_readable_size(game, channel, 0u);
        u32 filled = 0u;
        Ptr<Object_08AECFD4_result> source = kTable;
        bool direct = false;
        if (signed_of(available) >= signed_of(frames << 2) && channel->f60A4 == 0x1000u) {
            source = func_08AECFD4(game, channel);
            direct = true;
        } else {
            if (signed_of(frames) > 0) {
                for (;;) {
                    const u32 byte_offset = filled << 2;
                    const u32 want = frames - filled;
                    // What is still wanted, or less when the voice has less ready (asked again for the value).
                    u32 take = want;
                    if (!(signed_of(want) < signed_of(get_contiguous_readable_size(game, channel, byte_offset)) >> 2))
                        take = static_cast<u32>(signed_of(get_contiguous_readable_size(game, channel, byte_offset)) >> 2);
                    if (signed_of(take) <= 0) break;
                    filled += take;
                    const Ptr<u8> piece = get_ring_read_address(game, channel, byte_offset);
                    gt_libc_memcpy(game, kTable + byte_offset, piece, take << 2);
                    if (signed_of(filled) >= signed_of(frames)) break;
                }
            }
            if (signed_of(filled) < signed_of(frames))
                gt_libc_memset(game, kTable + (filled << 2), 0u, (frames - filled) << 2);
        }
        // From here the count is the caller's again; resampling below replaces it.
        frames = local_4;
        if (!direct && channel->f60A4 != 0x1000u) {
            const s32 rate = s16_at(game, channel + 0x60A4u);
            s32 position = s16_at(game, channel + 0x60A6u);
            s32 remaining = signed_of(local_4);
            if (remaining > 0) {
                Ptr<u16> out_at = kMix;
                do {
                    const s32 whole = position >> 12;
                    const s32 fraction = position & 0xFFF;
                    const Ptr<Object_08AEDD28_at_> at = kTable + (static_cast<u32>(whole) << 2);
                    const s32 near_left = at->near_left;
                    const s32 far_left = at->f4;
                    const s32 complement = 0x1000 - fraction;
                    *out_at = static_cast<u32>((near_left * complement + far_left * fraction) >> 12);
                    --remaining;
                    position += rate;
                    ++out_at;
                    const s32 far_right = at->far_right;
                    const s32 near_right = at->f2;
                    *out_at = static_cast<u32>((near_right * complement + far_right * fraction) >> 12);
                    ++out_at;
                } while (remaining > 0);
            }
            put16(game, channel + 0x60A6u, static_cast<u32>(position & 0xFFF));
            source = kMix;
            frames = static_cast<u32>(position >> 12);
        }
        if (word(game, kBlock + 0x490u) != 0u) {
            if ((get_entry_word_2(game, channel->entry_id) & 1u) != 0u)
                call_pointer(game, word(game, kBlock + 0x490u), {channel->entry_id, source, local_4});
        }
        const s32 left = channel->left;
        const s32 right = channel->right;
        Ptr<s16> out_at = local_0;
        s32 remaining = signed_of(local_4);
        if (local_8 == 0u) {
            while (remaining > 0) {
                const s32 in_left = source->left;
                const s32 in_right = source->right;
                ++source;
                --remaining;
                s32 mixed = *out_at + ((in_left * left) >> 12);
                if (mixed < -0x8000) mixed = -0x8000; else if (mixed > 0x7FFF) mixed = 0x7FFF;
                *out_at = static_cast<u32>(mixed);
                ++out_at;
                mixed = *out_at + ((in_right * right) >> 12);
                if (mixed < -0x8000) mixed = -0x8000; else if (mixed > 0x7FFF) mixed = 0x7FFF;
                *out_at = static_cast<u32>(mixed);
                ++out_at;
            }
        } else {
            while (remaining > 0) {
                const s32 in_left = source->left;
                const s32 in_right = source->right;
                ++source;
                --remaining;
                *out_at = static_cast<u32>((in_left * left) >> 12);
                ++out_at;
                *out_at = static_cast<u32>((in_right * right) >> 12);
                ++out_at;
            }
        }
        u32 finished = local_C;
        if (signed_of(frames) < signed_of(finished)) finished = frames;
        consume_ring_words(game, channel, finished);
        local_8 = 0u;
        ++index;
        offset += 0x60B0u;
        if (signed_of(index) >= s32_at(game, kBlock + 0x47Cu)) break;
    }
    return local_8;
}

// (holder, vector): calls 0x08AF2724(*holder) for a vector and returns their dot product in f0 (0.0f when the result is null).
GT_FUNCTION(0x08AF2758u, dot_with_object_vector, Float, (Game &game, Ptr<Object_08909B30_1> holder, Ptr<Vector3> vector)) {
    GT_FRAME(0x10u);
    const Ptr<Vector3> other = forward_to_active_object(game, holder->f0);
    float dot = 0.0f;
    if (other != 0u) {
        const float product0 = mul_r497(vector->x, other->x);
        const float product1 = mul_r497(vector->y, other->y);
        const float sum = add_r497(product0, product1);
        dot = add_r497(sum, mul_r497(vector->z, other->z));
    }
    return dot;
}

// (container, out, key, group, two words, vector, kind; on the stack two words, a second vector and the position): gets or creates the group's
// entry in *out, then finds or builds the element for the key in it and writes its three vectors. Returns the element or 0.
GT_FUNCTION(0x08B01D1Cu, set_keyed_element_vectors, Word,
            (Game &game, Ptr<Object_08AFD994_1> container, Ptr<Object_08B01D1C_1> out, u32 key, u32 group, u32 first_word, u32 second_word, u32 first_vector, u32 kind)) {
    Frame frame(game, 0x40u);
    Ptr<Object_08B011F0> entry = out->f0;
    const u32 second_vector = word(game, frame.at(0x48u));
    const u32 position = word(game, frame.at(0x4Cu));
    put(game, frame.at(0u), key);
    if (entry == 0u) {
        entry = find_tagged_list_node_by_key(game, container, group, kind);
        out->f0 = entry;
        if (entry != 0u) {
            if ((entry->f0 & 1u) == 0u) {
                clear_chain_flags(game, pointer_cast<Object_08B01154>(entry), container);
                entry = out->f0;
            }
        } else {
            entry = add_tagged_record(game, container, group, kind);
            out->f0 = entry;
            if (entry == 0u) {
                return 0u;
            }
            const Ptr<Object_08AFD524> base = container->record_array.begin + group * 240u;
            entry->f6 = u16(base->chain_head);
            const s32 entry_index = signed_of(out->f0 - bits(container->record_array.rest_limit)) >> 3;
            base->chain_head = static_cast<u32>(entry_index);
            entry = out->f0;
        }
    }
    Ptr<Object_08B011F0_result> element = find_node_by_keys(game, entry, container, word(game, frame.at(0u)), first_word, second_word, word(game, frame.at(0x40u)), word(game, frame.at(0x44u)));
    if (element == 0u) {
        element = add_element(game, container, word(game, frame.at(0u)), first_word, second_word, word(game, frame.at(0x40u)), word(game, frame.at(0x44u)));
        if (element == 0u) {
            return 0u;
        }
        // The new element goes at the head of the entry's chain.
        const Ptr<Object_08B011F0> head_entry = out->f0;
        element->f52 = head_entry->index;
        const Ptr<Object_08C49C28_1> pool = pointer_cast<Object_08C49C28_1>(container->node_array.begin);
        const Ptr<Object_08B011F0> linked = out->f0;
        // Exact division of the byte offset by the element size 84 (the inverse of 21 modulo 2^32).
        const u32 number = static_cast<u32>(signed_of(element - pool) >> 2) * 0x3CF3CF3Du;
        linked->index = number;
    }
    element->f51 = 1u;
    // Copy the three vectors: first_vector/second_vector go to +0xC/+0x18, the position to +0.
    copy_vector_r497(game, element + 0xCu, first_vector);
    copy_vector_r497(game, element + 0x18u, second_vector);
    copy_vector_r497(game, element, position);
    return element;
}

} // namespace gt::game

