// Functions from 08C04000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C04484u, func_08C04484, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76E00u));
        put(game, 0x08D76E00u, node);
    }
    return word(game, 0x08D76E00u);
}

GT_FUNCTION(0x08C044A0u, func_08C044A0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C04484(game, self);
}

GT_FUNCTION(0x08C044BCu, func_08C044BC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76DF8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76DF8u)) != 0u) {
            put(game, 0x08D76E04u + 16u, 0x08D76E04u + 4u);
            put(game, 0x08D76E04u + 20u, 0u);
            put(game, 0x08D76E04u + 4u, 0u);
            put(game, 0x08D76E04u + 8u, 0u);
            put(game, 0x08D76E04u + 12u, 0x08D76E04u + 4u);
            (void)func_08B64494(game, 0x08D76DF8u);
            (void)func_08B77B1C(game, 0x089D7D04u);
        }
    }
    return 0x08D76E04u;
}

GT_FUNCTION(0x08C0453Cu, func_08C0453C, Word, (Game &, u32 self)) {
    return self + 120u;
}

GT_FUNCTION(0x08C04544u, func_08C04544, Word, (Game &game, u32 self)) {
    return word(game, self + 128u);
}

GT_FUNCTION(0x08C0454Cu, func_08C0454C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 128u, value);
}

GT_FUNCTION(0x08C04554u, func_08C04554, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 141u);
}

GT_FUNCTION(0x08C0455Cu, func_08C0455C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 156u);
}

GT_FUNCTION(0x08C04564u, func_08C04564, Float, (Game &game, u32 self)) {
    return float_at(game, self + 144u);
}

// Difference of the floats at +0x9C and +0x90.
GT_FUNCTION(0x08C0456Cu, func_08C0456C, Float, (Game &game, u32 a0)) {
    const float low = float_at(game, a0 + 0x90u);
    const float high = float_at(game, a0 + 0x9Cu);
    return high - low;
}

GT_FUNCTION(0x08C0457Cu, func_08C0457C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76E28u));
        put(game, 0x08D76E28u, node);
    }
    return word(game, 0x08D76E28u);
}

GT_FUNCTION(0x08C04598u, func_08C04598, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089D83B8(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C045A0u, func_08C045A0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C0457C(game, self);
}

GT_FUNCTION(0x08C045BCu, func_08C045BC, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C045C8u, func_08C045C8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C045D0u, func_08C045D0, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C045DCu, func_08C045DC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C045E4u, func_08C045E4, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C045F0u, func_08C045F0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C045F8u, func_08C045F8, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C04604u, func_08C04604, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0460Cu, func_08C0460C, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C04618u, func_08C04618, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C04620u, func_08C04620, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C0462Cu, func_08C0462C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C04634u, func_08C04634, Word, (Game &)) {
    return 0x08C8D18Cu;
}

GT_FUNCTION(0x08C04640u, func_08C04640, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C046E0u, func_08C046E0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08B855E0(game, a0 + 0x78u, a1);
}

GT_FUNCTION(0x08C046E8u, func_08C046E8, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C04730u, func_08C04730, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C04740u, func_08C04740, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0477Cu, func_08C0477C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0478Cu, func_08C0478C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C047C8u, func_08C047C8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C047D8u, func_08C047D8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C0491Cu, func_08C0491C, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8D1D8u + 4u), static_lo = word(game, 0x08C8D1D8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C04814(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C04F54u, func_08C04F54, Void, (Game &game, u32 a0)) {
    func_089D8C20(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04F5Cu, func_08C04F5C, Word, (Game &game, u32 a0)) {
    return func_089D8CB0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04F64u, func_08C04F64, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76E20u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76E20u)) != 0u) {
            put(game, 0x08D76E2Cu + 16u, 0x08D76E2Cu + 4u);
            put(game, 0x08D76E2Cu + 20u, 0u);
            put(game, 0x08D76E2Cu + 4u, 0u);
            put(game, 0x08D76E2Cu + 8u, 0u);
            put(game, 0x08D76E2Cu + 12u, 0x08D76E2Cu + 4u);
            (void)func_08B64494(game, 0x08D76E20u);
            (void)func_08B77B1C(game, 0x089D8EA8u);
        }
    }
    return 0x08D76E2Cu;
}

GT_FUNCTION(0x08C04FE4u, func_08C04FE4, Word, (Game &game, u32 a0)) {
    return func_089D8EB8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C04FECu, func_08C04FEC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C04FFCu, func_08C04FFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// Builds a holder object from the owner, text and two word pairs, stores it in the frame and passes it to the callbacks.
GT_FUNCTION(0x08C05038u, func_08C05038, Void, (Game &game, u32 self, u32 text, u32 pair_words, u32 third, u32 fourth)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), self);
    const u32 temporary = frame.at(8u);
    const u32 slot = frame.at(4u);
    const u32 first = word(game, pair_words);
    const u32 second = word(game, pair_words + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    func_08A69B3C(game, temporary, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, temporary);
    put(game, object, 0x08CCF4A8u);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);
    func_08A69D68(game, temporary);
    put(game, frame.at(0u), object);
    func_08A5D414(game, slot, frame.at(0u));
    func_08A7C5C8(game, word(game, frame.at(0x10u)), slot);
    gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08C051B4u, func_08C051B4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C051C4u, func_08C051C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C05200u, func_08C05200, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C05210u, func_08C05210, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C05354u, func_08C05354, Word, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8D208u + 4u), static_lo = word(game, 0x08C8D208u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C0524C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C0539Cu, func_08C0539C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C053ACu, func_08C053AC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C063D8u, func_08C063D8, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x140u) >> 3) & 1u;
}

GT_FUNCTION(0x08C063E4u, func_08C063E4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x140u) & ~(1u << 3u)) | ((a1 & 1u) << 3u);
    put(game, self + 0x140u, flags);
    return flags;
}

GT_FUNCTION(0x08C063F8u, func_08C063F8, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x140u);
    return (flags >> 4u) & 0x1u;
}

GT_FUNCTION(0x08C06404u, func_08C06404, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x140u) & ~(1u << 4)) | (bit << 4);
    put(game, self + 0x140u, value);
    return value;
}

GT_FUNCTION(0x08C06418u, func_08C06418, Float, (Game &game, u32 self)) {
    return float_at(game, self + 432u);
}

GT_FUNCTION(0x08C06420u, func_08C06420, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000001B0u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C06428u, func_08C06428, Float, (Game &game, u32 self)) {
    return float_at(game, self + 436u);
}

GT_FUNCTION(0x08C06430u, func_08C06430, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000001B4u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C06438u, func_08C06438, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76E50u));
        put(game, 0x08D76E50u, node);
    }
    return word(game, 0x08D76E50u);
}

GT_FUNCTION(0x08C06454u, func_08C06454, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089DA950(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C06478u, func_08C06478, Word, (Game &)) {
    return 0x08C8D300u;
}

GT_FUNCTION(0x08C06484u, func_08C06484, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0648Cu, func_08C0648C, Word, (Game &)) {
    return 0x08C8D300u;
}

GT_FUNCTION(0x08C06498u, func_08C06498, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C064A0u, func_08C064A0, Word, (Game &)) {
    return 0x08C8D300u;
}

GT_FUNCTION(0x08C064ACu, func_08C064AC, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C064B4u, func_08C064B4, Word, (Game &)) {
    return 0x08C8D300u;
}

GT_FUNCTION(0x08C064C0u, func_08C064C0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C06560u, func_08C06560, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08C06684u, func_08C06684, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

GT_FUNCTION(0x08C06694u, func_08C06694, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 0x10u;
                if (dest != 0u) func_0896418C(game, dest, element);
                dest += 0x10u;
            } while (source != last);
        }
    }
}

// 0x08C066F4: copies 8-byte float pairs from [a0, a1) to a2, moving the words through f0/f1; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C066F4u, func_08C066F4, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    while (src != end) {
        if (dst != 0u) {
            kept_f0 = float_at(game, src);
            put(game, dst, bits_of(kept_f0));
            kept_f1 = float_at(game, src + 4u);
            put(game, dst + 4u, bits_of(kept_f1));
        }
        src += 8u;
        dst += 8u;
    }
}

GT_FUNCTION(0x08C0672Cu, func_08C0672C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 0x10u;
                if (dest != 0u) func_0896418C(game, dest, element);
                dest += 0x10u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C0685Cu, func_08C0685C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 0x10u;
                if (dest != 0u) func_0896418C(game, dest, element);
                dest += 0x10u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C06928u, func_08C06928, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C06A78u, func_08C06A78, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8D37Cu + 4u), static_lo = word(game, 0x08C8D37Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C06970(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C06F34u, func_08C06F34, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06F44u, func_08C06F44, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C06F80u, func_08C06F80, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06F90u, func_08C06F90, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C06FCCu, func_08C06FCC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C06FDCu, func_08C06FDC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C07018u, func_08C07018, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C07028u, func_08C07028, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C07064u, func_08C07064, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76E48u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76E48u)) != 0u) {
            put(game, 0x08D76E54u + 16u, 0x08D76E54u + 4u);
            put(game, 0x08D76E54u + 20u, 0u);
            put(game, 0x08D76E54u + 4u, 0u);
            put(game, 0x08D76E54u + 8u, 0u);
            put(game, 0x08D76E54u + 12u, 0x08D76E54u + 4u);
            (void)func_08B64494(game, 0x08D76E48u);
            (void)func_08B77B1C(game, 0x089DB73Cu);
        }
    }
    return 0x08D76E54u;
}

GT_FUNCTION(0x08C070E4u, func_08C070E4, Word, (Game &game, u32 a0)) {
    return func_089DB74C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C070ECu, func_08C070EC, Void, (Game &game, u32 a0)) {
    func_089DBB68(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C070F4u, func_08C070F4, Word, (Game &game, u32 a0)) {
    return func_089DBCE8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C07FC0u, func_08C07FC0, Word, (Game &, u32 self)) {
    return self + 448u;
}

GT_FUNCTION(0x08C07FC8u, func_08C07FC8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 480u);
}

GT_FUNCTION(0x08C07FD0u, func_08C07FD0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000001E0u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C07FD8u, func_08C07FD8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 484u);
}

GT_FUNCTION(0x08C07FE0u, func_08C07FE0, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000001E4u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08C07FE8u, func_08C07FE8, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76E78u));
        put(game, 0x08D76E78u, node);
    }
    return word(game, 0x08D76E78u);
}

} // namespace gt::game
