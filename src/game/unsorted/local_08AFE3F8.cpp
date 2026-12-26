// Functions that share the helpers of this file.
#include "gt/functions/08AF.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

float dot3(float a0, float b0, float a1, float b1, float a2, float b2) {
    float sum = hot::psp_mul(a0, b0);
    const float second = hot::psp_mul(a1, b1);
    sum += 0.0f;
    const float third = hot::psp_mul(a2, b2);
    sum += second;
    sum += third;
    return sum;
}

} // namespace

// --- 0x08AFE3F8 ---
// (a0 = object, a1 = output 3x3, a2 = a source). The math library returns two matrices (+0 and +4 of one record); their
// product (left columns 4 apart, right rows 0x10 apart) is built with the asm's three-term dot, then 0x08C467DC fills the
// second operand at sp+0xC0 from word(word(sp+0x74)) and the product of that with the first one is written to a1.
GT_FUNCTION(0x08AFE3F8u, func_08AFE3F8, Void, (Game &game, u32 object, u32 out, u32 a2)) {
    Frame frame(game, 0x150u);
    const u32 product_target = frame.at(0x9Cu);

    const u32 source = func_08C45EC0(game, a2);
    const u32 first = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 third = word(game, source + 8u);
    const u32 fourth = word(game, source + 0xCu);
    put(game, product_target, first);
    put(game, product_target + 4u, second);
    put(game, product_target + 8u, third);
    put(game, product_target + 0xCu, fourth);
    func_08C460E4(game, frame.at(0x78u), product_target);

    const u32 scene = func_08C45D74(game, word(game, object + 0xD8u) + 0x30u);
    const u64 pair = func_08C45FA4(game, frame.at(0x78u), scene);
    put(game, frame.at(0x68u), static_cast<u32>(pair));
    put(game, frame.at(0x6Cu), static_cast<u32>(pair >> 32));
    put(game, frame.at(0u), func_08C45F9C(game, frame.at(0x78u)));
    const u64 operands = func_08C45DAC(game, frame.at(0x68u), frame.at(0u));
    put(game, frame.at(0x70u), static_cast<u32>(operands));
    put(game, frame.at(0x74u), static_cast<u32>(operands >> 32));
    const u32 left = word(game, static_cast<u32>(operands));
    const u32 right = word(game, static_cast<u32>(operands) + 4u);

    // The product goes to a temporary when its target would overwrite one of its operands (sp+0x9C compared with both).
    const bool aliased = product_target == left || product_target == right;
    const u32 product = aliased ? frame.at(0xE4u) : product_target;
    for (u32 row = 0; row < 3u; ++row) {
        for (u32 column = 0; column < 3u; ++column) {
            const u32 a = left + row * 4u;
            const u32 b = right + column * 0x10u;
            put_float(game, product + row * 4u + column * 0xCu,
                      dot3(float_at(game, a), float_at(game, b), float_at(game, a + 0xCu), float_at(game, b + 4u),
                           float_at(game, a + 0x18u), float_at(game, b + 8u)));
        }
    }
    if (aliased) {
        for (u32 index = 0; index < 9u; ++index) put(game, product_target + index * 4u, word(game, product + index * 4u));
    }

    high_word_before(game, word(game, frame.at(0x74u)));
    func_08C467DC(game, frame.at(0xC0u), word(game, word(game, frame.at(0x74u))));

    // out = the first product times the matrix just built at sp+0xC0 (both packed: rows 0xC apart, columns 4).
    float result[9];
    for (u32 row = 0; row < 3u; ++row) {
        for (u32 column = 0; column < 3u; ++column) {
            const u32 a = product_target + row * 4u;
            const u32 b = frame.at(0xC0u) + column * 0xCu;
            result[row + column * 3u] = dot3(float_at(game, a), float_at(game, b), float_at(game, a + 0xCu), float_at(game, b + 4u),
                                             float_at(game, a + 0x18u), float_at(game, b + 8u));
        }
    }
    for (u32 row = 0; row < 3u; ++row) {
        for (u32 column = 0; column < 3u; ++column) {
            put_float(game, out + row * 4u + column * 0xCu, result[row + column * 3u]);
        }
    }
}

} // namespace gt::game
