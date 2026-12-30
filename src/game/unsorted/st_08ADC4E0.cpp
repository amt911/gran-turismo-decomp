// Structured rewrites of functions from 08ADC4E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08ADC4E0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADC4E0;

// Forwards to 0x08B01D1C with eight register and four stack arguments; when group (a3) >= other group (t3) the two ends
// are passed swapped, with the side flipped (unless it is 2) and a vector built from the fourth stack word.
GT_FUNCTION(0x08B01F0Cu, set_element_vectors_in_group_order, Word,
            (Game &game, Ptr<Object_08AFD994_1> container, u32 out, u32 side, u32 group, u32 first_word, u32 second_word, u32 position, u32 other_group)) {
    Frame frame(game, 0x50u);
    // The epilogue reloads the saved registers from the frame, so what a callee writes over these slots is what comes back.
    const SavedSlots_r2067 saved(game.rt, game.ctx, frame,
                                 {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                  {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    const u32 other_first_word = word(game, frame.at(0x50u));
    const u32 source = word(game, frame.at(0x5Cu));
    if (signed_of(group) < signed_of(other_group)) {
        put(game, frame.at(0u), other_first_word);
        put(game, frame.at(4u), word(game, frame.at(0x54u)));
        const u32 other_position = word(game, frame.at(0x58u));
        put(game, frame.at(0xCu), source);
        put(game, frame.at(8u), other_position);
        return set_keyed_element_vectors(game, container, out, side, group, first_word, second_word, position, other_group);
    } else {
        const Ptr<float> converted = func_08C46D64(game, source);
        put(game, frame.at(0x10u), converted);
        negate_vector3(game, frame.at(0x14u), converted);
        const u32 other_second_word = word(game, frame.at(0x54u));
        const u32 other_position = word(game, frame.at(0x58u));
        const u32 swapped_side = side != 2u ? side ^ 1u : side;
        put(game, frame.at(0u), first_word);
        put(game, frame.at(4u), second_word);
        put(game, frame.at(8u), position);
        put(game, frame.at(0xCu), frame.at(0x14u));
        return set_keyed_element_vectors(game, container, out, swapped_side, other_group, other_first_word, other_second_word, other_position, group);
    }
}

} // namespace gt::game

