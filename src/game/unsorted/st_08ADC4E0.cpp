// Structured rewrites of functions from 08ADC4E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADC4E0 {

using namespace gt::game::structured;

namespace {

// The frame slots of the saved registers: written like the prologue does and, unlike Saved, read back at the end like the
// epilogue does, for a function whose callees write over them.
class SavedSlots_r2067 {
public:
    SavedSlots_r2067(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : rt_(rt), ctx_(ctx) {
        for (const auto &[reg, offset] : slots) {
            registers_[count_] = reg;
            addresses_[count_] = frame.at(offset);
            put(rt, addresses_[count_++], ctx.gpr[reg]);
        }
    }
    ~SavedSlots_r2067() {
        for (unsigned i = 0u; i < count_; ++i) ctx_.gpr[registers_[i]] = word(rt_, addresses_[i]);
    }
    SavedSlots_r2067(const SavedSlots_r2067 &) = delete;
    SavedSlots_r2067 &operator=(const SavedSlots_r2067 &) = delete;

private:
    Runtime &rt_;
    AllegrexContext &ctx_;
    unsigned count_ = 0u;
    unsigned registers_[10] = {};
    u32 addresses_[10] = {};
};

static float unsigned_to_float_zr469(u32 factor) {
    if (static_cast<s32>(factor) >= 0) return static_cast<float>(static_cast<s32>(factor));
    return static_cast<float>(static_cast<s32>(factor >> 1 | (factor & 1u))) * 2.0f;
}

static u32 scaled_to_unsigned_zr469(float scale, u32 factor) {
    const float product = psp_mul(scale, unsigned_to_float_zr469(factor));
    if (!(2147483648.0f <= product)) return static_cast<u32>(gt::trunc_word(product));  // also for NaN, as `bc1f` does
    return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
}

} // namespace

// owner = a0, key = a1, out1 = a2, out2 = a3, out3 = t0: looks a name up in a sorted table. An empty key (null or zero
// first byte) returns 0 at once. 0x08ADC1CC(owner, key) must answer non-zero and 0x08ADB278(owner, 0x08C90EEC) must give
// a block whose table +0x3C is not null; then out1 = -1 and out2 / out3 = 0 (when not null) and a binary search over
// block[+0x40] entries of 8 bytes (name = block[+0x14] + entry[+4], compared with strcmp) finds the key; the entry's
// type nibble picks the answer: types 3-6 store 0 / 0x10 / 0x11 / 0x12 in out1 and the halfword +0 in out2; types 1-2
// store the type in out1, the low 12 bits of the signed halfword +2 in out2 and the halfword +0 in out3; flag = 1.
// 0x08ADC230(owner) always runs; v0 = the flag.
void func_08ADC4E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 out1 = argument(ctx, 2);
    const u32 out2 = argument(ctx, 3);
    const u32 out3 = argument(ctx, 4);
    put(rt, frame.at(4u), out2);
    put(rt, frame.at(8u), out3);
    put(rt, frame.at(0u), owner);
    put(rt, frame.at(0xCu), 0u);  // the answer
    if (key == 0u || u8_at(rt, key) == 0u) {
        give(ctx, 0u);
        return;
    }
    const auto finish = [&]() {
        call(rt, ctx, 0x08ADC230u, {word(rt, frame.at(0u))});
        give(ctx, word(rt, frame.at(0xCu)));
    };
    if (call(rt, ctx, 0x08ADC1CCu, {owner, key}) == 0u) return finish();
    const u32 block = call(rt, ctx, 0x08ADB278u, {word(rt, frame.at(0u)), 0x08C90EECu});
    if (block == 0u || word(rt, block + 0x3Cu) == 0u) return finish();
    if (out1 != 0u) put(rt, out1, 0xFFFFFFFFu);
    // out2 and out3 live in the frame, where the callees may change them: read them again at every use.
    if (word(rt, frame.at(4u)) != 0u) put(rt, word(rt, frame.at(4u)), 0u);
    if (word(rt, frame.at(8u)) != 0u) put(rt, word(rt, frame.at(8u)), 0u);
    s32 high = signed_of(word(rt, block + 0x40u)) - 1;
    if (high < 0) return finish();
    s32 low = 0;
    u32 middle = 0u;
    u32 entry = 0u;
    u32 entry_field = 0u;
    for (;;) {
        middle = static_cast<u32>(low) + static_cast<u32>((high - low) >> 1);
        entry = word(rt, block + 0x3Cu) + middle * 8u;
        entry_field = entry + 8u;
        const s32 order = signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, entry_field + 4u), key}));
        if (order > 0) {
            high = static_cast<s32>(middle) - 1;
        } else {
            low = static_cast<s32>(middle) + 1;
            if (order == 0) break;
        }
        if (high < low) return finish();
    }
    u32 field = entry_field;
    u32 kind = word(rt, field) >> 28;
    if (kind == 0u) {
        bool found = false;
        if (static_cast<s32>(middle) > 0) {
            const u32 previous = word(rt, block + 0x3Cu) + middle * 8u;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, previous + 4u), key})) == 0) {
                field = previous;
                kind = word(rt, field) >> 28;
                found = true;
            }
        }
        if (!found) {
            if (!(static_cast<s32>(middle) < signed_of(word(rt, block + 0x40u)) - 1)) return finish();
            field = word(rt, block + 0x3Cu) + middle * 8u + 0x10u;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, block + 0x14u) + word(rt, field + 4u), key})) != 0) return finish();
            kind = word(rt, field) >> 28;
        }
    }
    if (kind >= 7u) return finish();
    if (kind == 1u || kind == 2u) {
        if (out1 != 0u) put(rt, out1, kind == 1u ? 1u : 2u);
        if (word(rt, frame.at(4u)) != 0u) put(rt, word(rt, frame.at(4u)), static_cast<u32>(s16_at(rt, field + 2u)) & 0xFFFu);
        if (word(rt, frame.at(8u)) != 0u) put(rt, word(rt, frame.at(8u)), u16_at(rt, field));
        put(rt, frame.at(0xCu), 1u);
    } else if (kind >= 3u && kind <= 6u) {
        if (out1 != 0u) put(rt, out1, kind == 3u ? 0u : 0xCu + kind);
        if (word(rt, frame.at(4u)) != 0u) put(rt, word(rt, frame.at(4u)), u16_at(rt, field));
        put(rt, frame.at(0xCu), 1u);
    }
    finish();
}

// Forwards to 0x08B01D1C with eight register and four stack arguments; when group (a3) >= other group (t3) the two ends
// are passed swapped, with the side flipped (unless it is 2) and a vector built from the fourth stack word.
void func_08B01F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 side = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 position = argument(ctx, 6);
    const u32 other_group = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    // The epilogue reloads the saved registers from the frame, so what a callee writes over these slots is what comes back.
    const SavedSlots_r2067 saved(rt, ctx, frame,
                                 {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                  {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    const u32 other_first_word = word(rt, frame.at(0x50u));
    const u32 source = word(rt, frame.at(0x5Cu));
    if (signed_of(group) < signed_of(other_group)) {
        put(rt, frame.at(0u), other_first_word);
        put(rt, frame.at(4u), word(rt, frame.at(0x54u)));
        const u32 other_position = word(rt, frame.at(0x58u));
        put(rt, frame.at(0xCu), source);
        put(rt, frame.at(8u), other_position);
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, side, group, first_word, second_word, position, other_group});
    } else {
        const u32 converted = call(rt, ctx, 0x08C46D64u, {source});
        put(rt, frame.at(0x10u), converted);
        call(rt, ctx, 0x08BAE364u, {frame.at(0x14u), converted});
        const u32 other_second_word = word(rt, frame.at(0x54u));
        const u32 other_position = word(rt, frame.at(0x58u));
        const u32 swapped_side = side != 2u ? side ^ 1u : side;
        put(rt, frame.at(0u), first_word);
        put(rt, frame.at(4u), second_word);
        put(rt, frame.at(8u), position);
        put(rt, frame.at(0xCu), frame.at(0x14u));
        call(rt, ctx, 0x08B01D1Cu,
             {container, out, swapped_side, other_group, other_first_word, other_second_word, other_position, group});
    }
}

// Merges the sorted ranges of 8-byte {object, order} elements [a0, a1) and [a2, a3) into `out` (t0), by the signed key at
// object+0x134 and then the order word, the first range winning ties. Returns the end of the output.
void func_08BF9F3C(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 first_end = argument(ctx, 1);
    u32 second = argument(ctx, 2);
    const u32 second_end = argument(ctx, 3);
    u32 out = argument(ctx, 4);
    if (second != second_end) {
        // The merge loop sits before this entry point and comes back here for its end test.
        give(ctx, first_end - first);
        tail_call(ctx, 0x08BF9ED4u, {first, first_end, second, second_end, out});
        return;
    }
    for (s32 count = static_cast<s32>(first_end - first) >> 3; count > 0; --count) {
        const u32 low = word(rt, first), high = word(rt, first + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        first += 8u;
        out += 8u;
    }
    for (s32 count = static_cast<s32>(second_end - second) >> 3; count > 0; --count) {
        const u32 low = word(rt, second), high = word(rt, second + 4u);
        put(rt, out, low);
        put(rt, out + 4u, high);
        second += 8u;
        out += 8u;
    }
    give(ctx, out);
}

} // namespace st_08ADC4E0
} // namespace gt::game

GT_DECOMP(0x08ADC4E0u, gt::game::st_08ADC4E0::func_08ADC4E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B01F0Cu, gt::game::st_08ADC4E0::func_08B01F0C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF9F3Cu, gt::game::st_08ADC4E0::func_08BF9F3C, gt::ReturnKind::Word);
