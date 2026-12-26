// Functions from 08924000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x08924268 (self = a0, src = a1): the orientation pass of func_08923E0C with its own coefficient tables
// (0x08CF2850 / 0x08CF2840) and without that function's 0x08CF3668 preamble. (src[0x50], src[0x54]) go to sp+0x60..;
// sp+0x68 / sp+0x6C are read without ever being written by this function (stack garbage the original reads too: both
// runs see the same RAM at the same address). self[0x2C] == 1 copies the pair and those two words to self+0xC..+0x18 and
// clears the flag. Then func_08B4A8D4 / the [-pi, pi] wrap / func_08B4A918 / func_08B4A8D4 / func_08B4A6A0
// (f12 = D_08CDDD68) / func_08B4A890 update the vector at self+0x1C and then the one at self+0xC, self[0xC] and
// self[0x10] are wrapped again, and the matrix at src+0xC0 is built from sp+0x80 (identity with the position
// src[0x40..0x48] in its last column) and turned by func_08B4F3B0 (f12 = self[0x10]) and func_08B4F2E4 (f12 = self[0xC]).
// v0 is the last callee's.
GT_FUNCTION(0x08924268u, func_08924268, Word, (Game &game, u32 self, u32 src)) {
    constexpr float kPi = 3.14159274101257324f;
    constexpr float kTwoPi = 6.28318548202514648f;
    Frame frame(game, 0xE0u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    const float x_in = float_at(game, src + 0x50u);
    const float y_in = float_at(game, src + 0x54u);
    const float z_extra = float_at(game, at(0x68u));
    const float w_extra = float_at(game, at(0x6Cu));
    put_float(game, at(0x60u), x_in);
    put_float(game, at(0x64u), y_in);
    const u32 vector = self + 0xCu;
    if (u8_at(game, self + 0x2Cu) == 1u) {
        put_float(game, self + 0x0Cu, x_in);
        put_float(game, vector + 0x4u, y_in);
        put_float(game, vector + 0x8u, z_extra);
        put_float(game, vector + 0xCu, w_extra);
        put8(game, self + 0x2Cu, 0u);
    }
    put_float(game, at(0x50u), x_in);
    put_float(game, at(0x54u), y_in);
    put_float(game, at(0x58u), z_extra);
    put_float(game, at(0x5Cu), w_extra);
    func_08B4A8D4(game, at(0x50u), at(0x50u), vector);
    // The four components wrapped into [-pi, pi], one by one (the branch targets skip the pair partner's reload).
    float x = float_at(game, at(0x50u));
    float y = float_at(game, at(0x54u));
    put_float(game, at(0x74u), y);
    const float z = float_at(game, at(0x58u));
    const float w = float_at(game, at(0x5Cu));
    put_float(game, at(0x70u), x);
    put_float(game, at(0x78u), z);
    put_float(game, at(0x7Cu), w);
    if (kPi < x) {
        put_float(game, at(0x70u), x - kTwoPi);
    } else if (x < -kPi) {
        put_float(game, at(0x70u), x + kTwoPi);
    }
    y = float_at(game, at(0x74u));
    if (kPi < y) {
        y = y - kTwoPi;
        put_float(game, at(0x74u), y);
    } else if (y < -kPi) {
        y = y + kTwoPi;
        put_float(game, at(0x74u), y);
    }
    const float wrapped_x = float_at(game, at(0x70u));
    put_float(game, at(0x34u), y);
    const float wrapped_w = float_at(game, at(0x7Cu));
    put_float(game, at(0x30u), wrapped_x);
    const u32 rotation = self + 0x1Cu;
    const float wrapped_z = float_at(game, at(0x78u));
    put_float(game, at(0x3Cu), wrapped_w);
    put_float(game, at(0x38u), wrapped_z);
    func_08B4A918(game, at(0x30u), at(0x30u), 0x08CF2850u);
    // The vector at self+0x1C through the second table, then the product of the two turns.
    put_float(game, at(0x28u), float_at(game, rotation + 8u));
    put_float(game, at(0x2Cu), float_at(game, rotation + 0xCu));
    put_float(game, at(0x20u), float_at(game, rotation));
    put_float(game, at(0x24u), float_at(game, rotation + 4u));
    func_08B4A918(game, at(0x20u), at(0x20u), 0x08CF2840u);
    put_float(game, at(0x40u), float_at(game, at(0x30u)));
    put_float(game, at(0x44u), float_at(game, at(0x34u)));
    put_float(game, at(0x48u), float_at(game, at(0x38u)));
    put_float(game, at(0x4Cu), float_at(game, at(0x3Cu)));
    func_08B4A8D4(game, at(0x40u), at(0x40u), at(0x20u));
    put_float(game, at(0x10u), float_at(game, at(0x40u)));
    put_float(game, at(0x14u), float_at(game, at(0x44u)));
    put_float(game, at(0x18u), float_at(game, at(0x48u)));
    put_float(game, at(0x1Cu), float_at(game, at(0x4Cu)));
    // The same four floats go back to sp+0x70..0x7C, where nothing reads them again.
    put_float(game, at(0x70u), float_at(game, at(0x40u)));
    put_float(game, at(0x74u), float_at(game, at(0x44u)));
    put_float(game, at(0x78u), float_at(game, at(0x48u)));
    put_float(game, at(0x7Cu), float_at(game, at(0x4Cu)));
    func_08B4A6A0(game, at(0x10u), float_at(game, 0x08CDDD68u));
    func_08B4A890(game, rotation, rotation, at(0x10u));
    put_float(game, at(0x4u), float_at(game, rotation + 4u));
    put_float(game, at(0x8u), float_at(game, rotation + 8u));
    put_float(game, at(0x0u), float_at(game, rotation));
    put_float(game, at(0xCu), float_at(game, rotation + 0xCu));
    func_08B4A6A0(game, at(0x0u), float_at(game, 0x08CDDD68u));
    func_08B4A890(game, vector, vector, at(0x0u));
    float angle_x = float_at(game, vector);
    if (kPi < angle_x) {
        put_float(game, vector, angle_x - kTwoPi);
    } else if (angle_x < -kPi) {
        put_float(game, vector, angle_x + kTwoPi);
    }
    float angle_y = float_at(game, vector + 4u);
    const u32 second = vector + 4u;
    if (kPi < angle_y) {
        put_float(game, second, angle_y - kTwoPi);
    } else if (angle_y < -kPi) {
        put_float(game, second, angle_y + kTwoPi);
    }
    // The translation matrix from the position at src+0x40..0x48 (identity, the position in the last column).
    const u32 matrix = src + 0xC0u;
    put_float(game, at(0xB0u), float_at(game, src + 0x40u));
    put_float(game, at(0xB4u), float_at(game, src + 0x44u));
    put_float(game, at(0xB8u), float_at(game, src + 0x48u));
    put_float(game, at(0xBCu), 1.0f);
    put_float(game, at(0x80u), 1.0f);
    put_float(game, at(0x94u), 1.0f);
    put_float(game, at(0xA8u), 1.0f);
    put(game, at(0x90u), 0u);
    put(game, at(0xA0u), 0u);
    put(game, at(0x84u), 0u);
    put(game, at(0xA4u), 0u);
    put(game, at(0x88u), 0u);
    put(game, at(0x98u), 0u);
    put(game, at(0x8Cu), 0u);
    put(game, at(0x9Cu), 0u);
    put(game, at(0xACu), 0u);
    func_08B4E9D4(game, matrix, at(0x80u));
    func_08B4F3B0(game, matrix, float_at(game, second));
    return func_08B4F2E4(game, matrix, float_at(game, vector));
}

// 0x089248A8 (a0 = object, a2 / a3 = two words kept at +8 / +0xC): constructor. Vtable 0x08CC5FC0, ten members of 0x2C bytes
// initialised by 0x089263EC (the vtable words 0x08CC61C0 / 0x08CC6198 / 0x08CC6150 stored after each call), two runs of
// three by 0x08926398, four bound to 0x08CDDC60 by 0x08926488, two more by 0x08926514 (0x08CDDC18 when a3 == 2, else
// 0x08CDDC30), then three iterations of two virtual slot-8 calls. v0 = object + 0x1D0.
GT_FUNCTION(0x089248A8u, func_089248A8, Word, (Game &game, u32 self, u32 a1, u32 at_eight, u32 at_twelve)) {
    Frame frame(game, 0x40u);
    const u32 member10 = self + 0x10u;
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC5FC0u);
    func_089263EC(game, member10);
    put(game, self + 0x10u, 0x08CC61C0u);
    func_089263EC(game, self + 0x3Cu);
    put(game, self + 0x3Cu, 0x08CC61C0u);
    func_089263EC(game, self + 0x68u);
    put(game, self + 0x68u, 0x08CC61C0u);
    func_089263EC(game, self + 0x94u);
    put(game, self + 0x94u, 0x08CC61C0u);
    func_089263EC(game, self + 0xC0u);
    put(game, self + 0xC0u, 0x08CC61C0u);
    func_089263EC(game, self + 0xECu);
    put(game, self + 0xECu, 0x08CC61C0u);
    func_089263EC(game, self + 0x118u);
    put(game, self + 0x118u, 0x08CC6198u);
    func_089263EC(game, self + 0x144u);
    put(game, self + 0x144u, 0x08CC6150u);
    func_089263EC(game, self + 0x174u);
    put(game, self + 0x174u, 0x08CC6198u);
    func_089263EC(game, self + 0x1A0u);
    put(game, self + 0x1A0u, 0x08CC6150u);
    for (u32 i = 0; i < 3u; ++i) func_08926398(game, self + 0x1E0u + i * 0x2Cu);
    for (u32 i = 0; i < 3u; ++i) func_08926398(game, self + 0x264u + i * 0x2Cu);
    put(game, self + 8u, at_eight);
    put(game, self + 0xCu, at_twelve);
    func_08926488(game, member10, 0x08CDDC60u, 1u);
    func_08926488(game, self + 0x3Cu, 0x08CDDC60u, 1u);
    func_08926488(game, self + 0xC0u, 0x08CDDC60u, 1u);
    func_08926488(game, self + 0xECu, 0x08CDDC60u, 1u);
    if (at_twelve == 2u) {
        func_08926514(game, self + 0x118u, 0x08CDDC18u, 1u);
        func_08926514(game, self + 0x174u, 0x08CDDC18u, 1u);
    } else {
        func_08926514(game, self + 0x118u, 0x08CDDC30u, 1u);
        func_08926514(game, self + 0x174u, 0x08CDDC30u, 1u);
    }
    for (u32 i = 0; i < 3u; ++i) {
        const u32 first = self + 0x1E0u + i * 0x2Cu;
        const u32 second = self + 0x264u + i * 0x2Cu;
        call_pointer(game, word(game, word(game, first) + 8u), {first, 0x08CDDC00u, 1u});
        call_pointer(game, word(game, word(game, second) + 8u), {second, 0x08CDDBE8u, 1u});
    }
    put(game, self + 0x1D0u, 0u);
    put(game, self + 0x1D4u, 0u);
    put(game, self + 0x1D8u, 0u);
    put(game, self + 0x1DCu, 0u);
    return self + 0x1D0u;
}

// 0x08924DB8 (a0 = the object): the constructor of a 0x2E8-byte scene sub-object. 0x08926D60 builds the base, then the
// vtable (0x08CC5DC8) and every field up to +0x284 are written (the two float defaults 50.0f at +0x218 / +0x238 and
// 33.0f at +0x1F8, the 13 zeroed words +0x250..+0x280), and 36 sub-objects are allocated (0x08B62344) and built by
// their constructors; the ones at +0x250..+0x280 are the 13 wired here. v0 = the last constructor's answer.
GT_FUNCTION(0x08924DB8u, func_08924DB8, Void, (Game &game, u32 self)) {
    constexpr u32 kSmallVtable = 0x08CC5E20u;
    constexpr u32 kSmallVtable2 = 0x08CC5E40u;
    constexpr u32 kSmallVtable3 = 0x08CC5E60u;
    Frame frame(game, 0x20u);
    const u32 tail = self + 0x200u;
    const u32 second_tail = self + 0x220u;
    const u32 first_quad = self + 0x20Cu;
    const u32 second_quad = self + 0x22Cu;

    func_08926D60(game, self);
    put(game, self, 0x08CC5DC8u);
    put(game, self + 0x248u, 0xFFFFFFFFu);
    put(game, self + 0x244u, 0u);
    put8(game, self + 0x24Cu, 0u);
    put8(game, self + 0x24Du, 0u);
    put8(game, self + 0x24Eu, 0u);
    put8(game, self + 0x24Fu, 0u);
    put(game, self + 0x1FCu, 0u);
    put(game, tail, 0u);
    put(game, tail + 4u, 0u);
    put(game, tail + 8u, 0u);
    put(game, first_quad, 0u);
    put(game, first_quad + 4u, 0u);
    put(game, first_quad + 8u, 0u);
    put_float(game, tail + 0x18u, 50.0f);
    put(game, tail + 0x1Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, second_tail, 0u);
    put(game, second_tail + 4u, 0u);
    put(game, second_tail + 8u, 0u);
    put(game, second_quad, 0u);
    put(game, second_quad + 4u, 0u);
    put(game, second_quad + 8u, 0u);
    put_float(game, second_tail + 0x18u, 50.0f);
    put(game, second_tail + 0x1Cu, 0u);
    put_float(game, self + 0x1F8u, 33.0f);
    for (u32 i = 0u; i < 13u; ++i) put(game, self + 0x250u + 4u * i, 0u);
    put(game, self + 0x284u, 0u);

    // The sub-object sequence, in the constructor's order. The original keeps three scratch pointers: s0 = the object
    // just allocated (`built`), s1 = the one the next step takes (`holder`), s2 = the holder the +0x25C pair_value keeps
    // (`pair_value`). Each small object gets its vtable word and a zero at +4 straight after its allocation.
    u32 built = 0u;
    u32 holder = 0u;
    u32 pair_value = 0u;

    // +0x250: 0x0891FC34 pair_value (1) under a 0x08922B98 / 0x08924B30 / 0x08920E78 / 0x0891FC94 chain.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, holder, built, tail, self, 1u);
    built = static_cast<u32>(func_08B62344(game, 0x38u));
    func_08922B98(game, built, holder, self);
    holder = static_cast<u32>(func_08B62344(game, 0x2E8u));
    func_08924B30(game, holder, built, self, 0u);
    built = static_cast<u32>(func_08B62344(game, 0x1D4u));
    func_08920E78(game, built, holder, self, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08920218(game, built, holder, self);
    put(game, self + 0x250u, built);

    // +0x254: the same chain with the 0x0891FC34 index 7 and 0x08922CF8 / 0x08924B30 / 0x08920E78 at 1.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, holder, built, tail, self, 7u);
    built = static_cast<u32>(func_08B62344(game, 0xF8u));
    func_08922CF8(game, built, holder, self);
    holder = static_cast<u32>(func_08B62344(game, 0x2E8u));
    func_08924B30(game, holder, built, self, 1u);
    built = static_cast<u32>(func_08B62344(game, 0x1D4u));
    func_08920E78(game, built, holder, self, 1u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08922B04(game, built, holder, self);
    put(game, self + 0x254u, built);

    // +0x25C: 0x089211D4 against a null first argument, then 0x0891FCD8 over the 0x0891FC34 holder of index 9.
    built = static_cast<u32>(func_08B62344(game, 0x30u));
    func_089211D4(game, built, 0u, self);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    pair_value = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, pair_value, holder, tail, self, 9u);
    built = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FCD8(game, built, pair_value, tail, self);
    put(game, self + 0x25Cu, built);

    // +0x260 and +0x264: two 0x0891FC34 holders of index 0x25.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, built, holder, tail, self, 0x25u);
    put(game, self + 0x260u, built);

    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, built, holder, tail, self, 0x25u);
    put(game, self + 0x264u, built);

    // +0x268: the 0x0891FC34 holder of index 0x25 and its 0x08920218 wrapper.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    pair_value = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, pair_value, holder, tail, self, 0x25u);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_08920218(game, built, pair_value, self);
    put(game, self + 0x268u, built);

    // +0x26C: the 0x0891FC34 holder of index 0x27; its 0x2E8 body is the one at +0x258.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, holder, built, tail, self, 0x27u);
    put(game, self + 0x26Cu, holder);

    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, holder, built, tail, self, 7u);
    built = static_cast<u32>(func_08B62344(game, 0x2E8u));
    func_08924B30(game, built, holder, self, 2u);
    put(game, self + 0x258u, built);

    // +0x278: the 0x0891FD28 pair_value under a 0x0891FC34 holder of index 0x27 against the second tail.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0xCu));
    func_0891FD28(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 0x14u));
    func_0891FC34(game, built, holder, second_tail, self, 0x27u);
    put(game, self + 0x278u, built);

    // +0x270: 0x08CC5E40 object under 0x0891FC94, then the 0x08925FE4 object with vtable 0x08CC5E60.
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable2);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x10u));
    func_0891FC94(game, holder, built, self);
    built = static_cast<u32>(func_08B62344(game, 8u));
    func_08925FE4(game, built, holder);
    put(game, built, kSmallVtable3);
    put(game, self + 0x270u, built);

    // +0x280 / 0x274 / 0x27C: the 0x089214F0 holder (0) over the 0x2E8 body of index 2, then two more holders (0, 1).
    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x38u));
    func_089214F0(game, holder, built, self, 0u);
    built = static_cast<u32>(func_08B62344(game, 0x2E8u));
    func_08924B30(game, built, holder, self, 2u);
    put(game, self + 0x280u, built);

    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x38u));
    func_089214F0(game, holder, built, self, 0u);
    put(game, self + 0x274u, holder);

    built = static_cast<u32>(func_08B62344(game, 8u));
    put(game, built, kSmallVtable);
    put(game, built + 4u, 0u);
    holder = static_cast<u32>(func_08B62344(game, 0x38u));
    func_089214F0(game, holder, built, self, 1u);
    put(game, self + 0x27Cu, holder);
}

// 0x08925A90: initialises the object at a0: the vtable 0x08CC6078 at +0, 0.1f at +0x20, and zero at +0x2C, +4, +8, +0xC, +0x10,
// +0x14, +0x18, +0x30, +0x34, +0x38, +0x1C, +0x24 and +0x28 (in that order); v0 = the vtable.
GT_FUNCTION(0x08925A90u, func_08925A90, Void, (Game &game, u32 object)) {
    float kept_f0 = 0.0f;
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    kept_f0 = std::bit_cast<float>(0x3DCCCCCDu);
    put(game, object, 0x08CC6078u);
    put_float(game, object + 0x20u, kept_f0);
    for (const u32 offset : zeroed) put(game, object + offset, 0u);
}

GT_FUNCTION(0x08925AE4u, func_08925AE4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6078u);
    return 0x08CC6078u;
}

// 0x08925AF4: the same as 0x08925A90 (the object at a0 reset to the vtable 0x08CC6078, 0.1f at +0x20 and zeroes).
GT_FUNCTION(0x08925AF4u, func_08925AF4, Void, (Game &game, u32 object)) {
    float kept_f0 = 0.0f;
    static constexpr u32 zeroed[] = {0x2Cu, 0x8u, 0x4u, 0xCu, 0x10u, 0x14u, 0x18u, 0x30u, 0x34u, 0x38u, 0x1Cu, 0x24u, 0x28u};
    kept_f0 = std::bit_cast<float>(0x3DCCCCCDu);
    put(game, object, 0x08CC6078u);
    put_float(game, object + 0x20u, kept_f0);
    for (const u32 offset : zeroed) put(game, object + offset, 0u);
}

GT_FUNCTION(0x08925B48u, func_08925B48, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6078u);
    return 0x08CC6078u;
}

GT_FUNCTION(0x08925B58u, func_08925B58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6078u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08925B68u, func_08925B68, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 12u, value);
}

GT_FUNCTION(0x08925B70u, func_08925B70, Void, (Game &game, u32 self, u32 a1, u32 extra)) {
    Frame frame(game, 0x10u);
    func_08925B68(game, self, a1);
    put(game, self + 4u, extra);
}

GT_FUNCTION(0x08925BA4u, func_08925BA4, Void, (Game &)) {
}

// Whether the word at a0+0x30 has any bit of a1.
GT_FUNCTION(0x08925BACu, func_08925BAC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x30u);
    return (flags & a1) != 0u ? 1u : 0u;
}

// func_08925BAC with other constants:
GT_FUNCTION(0x08925BBCu, func_08925BBC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x38u);
    return (flags & a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925BECu, func_08925BEC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x10u);
    return (flags & a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925BFCu, func_08925BFC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x24u);
    return (flags & a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925C0Cu, func_08925C0C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x18u);
    return (flags & a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08925C1Cu, func_08925C1C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 flags = word(game, a0 + 0x2Cu);
    return (flags & a1) != 0u ? 1u : 0u;
}

// 0x08925C2C (a0 = an object; returns a float): the record at word(+4) + 0x268 * word(+0xC) gives, through its word at +0x60,
// 0x08B21590(that + 4); the answer minus 0x80 is scaled by 1/128 (f0, and v0 = the integer).
GT_FUNCTION(0x08925C2Cu, func_08925C2C, Float, (Game &game, u32 self, u32 a1)) {
    const u32 record = word(game, self + 4u) + word(game, self + 0xCu) * 0x268u;
    u32 level = 0u;
    {
        Frame frame(game, 0x10u);
        level = func_08B21590(game, word(game, record + 0x60u) + 4u, a1) - 0x80u;
    }
    return static_cast<float>(static_cast<s32>(level)) * float_of(0x3C000000u);
}

GT_FUNCTION(0x08925C7Cu, func_08925C7C, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, self + 0x10u) & ~a1;
    put(game, self + 0x10u, answer);
}

GT_FUNCTION(0x08925C90u, func_08925C90, Float, (Game &game, u32 self)) {
    return float_at(game, self + 28u);
}

GT_FUNCTION(0x08925C98u, func_08925C98, Float, (Game &game, u32 self)) {
    return float_at(game, self + 32u);
}

// func_08925D10(self): refresh a scene object's state from its record. The record's index is
// self[+4] + self[+0xC] * 0x268 (a zero index returns at once); 0x0892BB10 turns an index into the record.
// Its word +0x28 and +0x24 are kept with the previous ones (the +0x14 / +0x28 words say which bits were already
// seen), the floats at the record's +0x2C block come from 0x089299C8 / 0x089299D0, and the object's own virtual
// slots (0x18 with 1, 2, 0x20, 4, 8 — or 0x28 with 8, 0xA, 0xC and 0x1C with 0x12 when self[+8] is set) answer
// a feature mask at +0x30. +0x38 is the mask with the +0x34 bits cleared.
GT_FUNCTION(0x08925D10u, func_08925D10, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const auto record_index = [&] { return word(game, self + 4u) + word(game, self + 0xCu) * 0x268u; };
    const auto query = [&](u32 slot, u32 argument) {
        return call_virtual(game, self, slot, {self, argument}).v0 != 0u;
    };
    if (record_index() == 0u) return;
    put(game, self + 0x14u, word(game, self + 0x10u));
    const u32 first_field = word(game, func_0892BB10(game, record_index()) + 0x28u);
    put(game, self + 0x10u, first_field);
    put(game, self + 0x18u, first_field & ~word(game, self + 0x14u));
    const u32 seconds = func_0892BB10(game, record_index());
    put_float(game, self + 0x1Cu, func_089299C8(game, seconds + 0x2Cu));
    const u32 thirds = func_0892BB10(game, record_index());
    put_float(game, self + 0x20u, func_089299D0(game, thirds + 0x2Cu));
    put(game, self + 0x28u, word(game, self + 0x24u));
    const u32 fourth_field = word(game, func_0892BB10(game, record_index()) + 0x24u);
    put(game, self + 0x2Cu, fourth_field & ~word(game, self + 0x28u));
    put(game, self + 0x34u, word(game, self + 0x30u));
    put(game, self + 0x24u, fourth_field);
    put(game, self + 0x30u, 0u);
    if (word(game, self + 8u) == 0u) {
        if (query(0x18u, 1u)) put(game, self + 0x30u, word(game, self + 0x30u) | 1u);
        if (query(0x18u, 2u)) put(game, self + 0x30u, word(game, self + 0x30u) | 2u);
        if (query(0x18u, 0x20u)) put(game, self + 0x30u, word(game, self + 0x30u) | 4u);
        const u32 flags = word(game, self + 0x30u);
        if ((flags & 6u) == 0u) {
            if (query(0x18u, 4u)) put(game, self + 0x30u, word(game, self + 0x30u) | 8u);
            if (query(0x18u, 8u)) put(game, self + 0x30u, word(game, self + 0x30u) | 0x10u);
        }
    } else {
        if (query(0x28u, 8u)) put(game, self + 0x30u, word(game, self + 0x30u) | 1u);
        if (query(0x1Cu, 0x12u)) put(game, self + 0x30u, word(game, self + 0x30u) | 2u);
        if (query(0x28u, 0xAu)) put(game, self + 0x30u, word(game, self + 0x30u) | 0x20u);
        if (query(0x28u, 0xCu)) put(game, self + 0x30u, word(game, self + 0x30u) | 0x80u);
    }
    put(game, self + 0x38u, word(game, self + 0x30u) & ~word(game, self + 0x34u));
}

GT_FUNCTION(0x08925F98u, func_08925F98, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 4u);
    put(game, self, 0x08CC6110u);
    result = 0x08CC6110u;
    if (object != 0u) {
        result = call_pointer(game, word(game, word(game, object) + 4u), {object}).v0;
        put(game, self + 4u, 0u);
    }
    return result;
}

GT_FUNCTION(0x08925FE4u, func_08925FE4, Void, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kVtable6110 = 0x08CC6110u;
    put(game, a0 + 0x4u, a1);
    {
        put(game, a0, kVtable6110);
    }
}

GT_FUNCTION(0x08925FF8u, func_08925FF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC60B8u);
    return 0x08CC60B8u;
}

// Advances a counter, held at 3; false when it was held.
GT_FUNCTION(0x0892607Cu, func_0892607C, Word, (Game &game, u32 self)) {
    const u32 next = word(game, self + 0x1C0u) + 1u;
    u32 advanced = 1u;
    const bool below = static_cast<s32>(next) < 4;
    put(game, self + 0x1C0u, next);
    if (!below) {
        put(game, self + 0x1C0u, 3u);
        advanced = 0u;
    }
    return advanced;
}

GT_FUNCTION(0x089260A8u, func_089260A8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC60B8u);
    return 0x08CC60B8u;
}

GT_FUNCTION(0x089260B8u, func_089260B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC60B8u);
    func_08B64654(game, self);
}

// func_089260D8(this): +0x1F4 = 0, then the virtual +0x44 (tail call).
GT_FUNCTION(0x089260D8u, func_089260D8, Word, (Game &game, u32 self)) {
    const u32 target = word(game, word(game, self) + 68u);
    put(game, self + 500u, 0u);
    return call_address(game, target, {self}).v0;
}

GT_FUNCTION(0x089260ECu, func_089260EC, Word, (Game &game, u32 self)) {
    return func_089273D8(game, word(game, self + 480u));
}

// func_089260FC(..., y, z) -> func_08B662C4(...) * (y * 0.5) * z (PSP float products).
GT_FUNCTION(0x089260FCu, func_089260FC, Float, (Game &game, float f0, float y, float z)) {
    Frame frame(game, 0x20u);
    const float r = func_08B662C4(game, f0);
    return hot::psp_mul(hot::psp_mul(r, hot::psp_mul(y, 0.5f)), z);
}

// 0x08926140 (f12 = x): calls 0x08B66604 with x / 2 * 0x3C8EFA35 (pi / 180); takes 1 / its result, times 0x3ED1F42C and
// 0x4013CD46, as 1 / that, the argument of 0x08B65F0C; answers twice that result times 0x42652EE1 (180 / pi).
GT_FUNCTION(0x08926140u, func_08926140, Float, (Game &game, float f0)) {
    float answer_2 = 0.0f;
    float answer = 0.0f;
    Frame frame(game, 0x10u);
    const float half_input = f0 * 0.5f;
    const float next_f0 = half_input * std::bit_cast<float>(0x3C8EFA35u);
    {
        const float result = func_08B66604(game, next_f0);
        answer = result;
    }
    const float inverse = 1.0f / answer;
    const float scale = (inverse * std::bit_cast<float>(0x3ED1F42Cu)) * std::bit_cast<float>(0x4013CD46u);
    const float next_f0_2 = 1.0f / scale;
    {
        const float result = func_08B65F0C(game, next_f0_2);
        answer_2 = result;
    }
    const float doubled = answer_2 + answer_2;
    return doubled * std::bit_cast<float>(0x42652EE1u);
}

GT_FUNCTION(0x0892623Cu, func_0892623C, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC6110u);
    return 0x08CC6110u;
}

GT_FUNCTION(0x08926250u, func_08926250, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 object = word(game, self + 4u);
    put(game, self, 0x08CC6110u);
    result = 0x08CC6110u;
    if (object != 0u) {
        result = call_pointer(game, word(game, word(game, object) + 4u), {object}).v0;
        put(game, self + 4u, 0u);
    }
    return result;
}

GT_FUNCTION(0x0892629Cu, func_0892629C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 4u);
        put(game, self, 0x08CC6110u);
        if (member != 0u) {
            call_pointer(game, word(game, word(game, member) + 4u), {member});
            put(game, self + 4u, 0u);
        }
    }
    func_08B64654(game, self);
}

// func_089262EC(this): func_089262EC(the child +0x4) first when set, then the virtual +0xC(this) (tail call).
GT_FUNCTION(0x089262ECu, func_089262EC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 child = word(game, self + 4u);
        if (child != 0u) (void)func_089262EC(game, child);
    }
    low_word_before(game, word(game, self));   // v0 holds the vtable when the tail call starts
    return call_address(game, word(game, word(game, self) + 12u), {self}).v0;
}

// func_0892632C(this, x): recursively on the child at +0x4 first, then the virtual +0x10 (this, x).
GT_FUNCTION(0x0892632Cu, func_0892632C, Word, (Game &game, u32 self, u32 x)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, self + 0x4u);
    if (answer != 0u) {
        Frame frame(game, 0x10u);
        (void)func_0892632C(game, answer, x);
    }
    low_word_before(game, word(game, self)); answer_2 = word(game, self);
    low_word_before(game, answer_2);
    return call_address(game, word(game, answer_2 + 0x10u), {self, x}).v0;
}

GT_FUNCTION(0x0892637Cu, func_0892637C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0892632C(game, a0, a1);
}

GT_FUNCTION(0x08926384u, func_08926384, Void, (Game &game, u32 a0, float f0)) {
    const u32 value = std::bit_cast<u32>(f0);
    put(game, a0 + 0xCu, 0u);
    for (const u32 offset : {0x10u, 0x4u, 0x8u}) put(game, a0 + offset, value);
}

// func_08926398(this): the vtable, func_08926384(this, 0.0), then the scales +0x14 / +0x1C = 1.0 and the
// rest cleared.
GT_FUNCTION(0x08926398u, func_08926398, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    {
        Frame frame(game, 0x10u);
        func_08926384(game, self, 0.0f);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, self + 0x1Cu, one);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x14u, one);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
}

// func_089263EC(this): constructor — vtable 0x08CC6130, func_08926384(this, 0), scales +0x14 / +0x1C = 1, the
// rest cleared.
GT_FUNCTION(0x089263ECu, func_089263EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    {
        Frame frame(game, 0x10u);
        (void)func_08926384(game, self, 0.0f);
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, self + 28u, one);
    put(game, self + 32u, 0u);
    put(game, self + 20u, one);
    for (const u32 at : {24u, 36u, 40u}) put(game, self + at, 0u);
}

// func_08926440(this, a, b): +0x4 = a, +0x10 = +0x8 = b, +0xC = 0.
GT_FUNCTION(0x08926440u, func_08926440, Void, (Game &game, u32 a0, float f0, float f1)) {
    put(game, a0 + 0x4u, std::bit_cast<u32>(f0));
    put(game, a0 + 0x10u, std::bit_cast<u32>(f1));
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x8u, std::bit_cast<u32>(f1));
}

// Static initialiser: seeds a global with 0x12345678.
GT_FUNCTION(0x08926454u, func_08926454, Word, (Game &game, u32 initialise, u32 priority)) {
    u32 result = 0u;
    result = 0xFFFFu;
    if (initialise == 1u) {
        result = 0x12340000u;
        if (priority == 0xFFFFu) {
            result = 0x12345678u;
            put(game, 0x08CF28A8u, 0x12345678u);
        }
    }
    return result;
}

// func_08926488(this, float src[6], notify): copies the six floats (the fourth scaled by the factor at
// 0x08CDDD68), then the virtual +0x10 when notify.
GT_FUNCTION(0x08926488u, func_08926488, Word, (Game &game, u32 self, u32 src, u32 a2)) {
    u32 answer = 0u;
    for (u32 i = 0; i < 3u; ++i) put(game, self + 0x14u + 4u * i, word(game, src + 4u * i));
    const u32 next_a2 = a2 & (0xFFu);
    const float next_f0 = 0.0f;
    put(game, self + 0x24u, word(game, src + 0x10u));
    const float scaled = hot::psp_mul(float_at(game, src + 0xCu), float_at(game, 0x08CDDD68u));
    put(game, self + 0x20u, std::bit_cast<u32>(scaled));
    put(game, self + 0x28u, word(game, src + 0x14u));
    if (next_a2 == 0u) return 0x08CE0000u;
    low_word_before(game, word(game, self)); answer = word(game, self);
    low_word_before(game, answer);
    return call_address(game, word(game, answer + 0x10u), {self, src, next_a2}, {next_f0}).v0;
}

// func_08926514(this, x, flag): func_08926488(this, x, flag), then func_089264E8(this + 0x2C, the
// table at 0x08CDDD50).
GT_FUNCTION(0x08926514u, func_08926514, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        func_08926488(game, self, a1, a2 & 0xFFu);
    }
    return func_089264E8(game, self + 0x2Cu, 0x08CDDD50u);
}

// Stores three floats, the first scaled by a global factor.
GT_FUNCTION(0x08926548u, func_08926548, Void, (Game &game, u32 self, float f0, float f1, float f2)) {
    float kept_f0 = 0.0f;
    const float factor = float_at(game, 0x08CDDD68u);
    put_float(game, self + 0x28u, f1);
    kept_f0 = hot::psp_mul(factor, f0);
    put_float(game, self + 0x24u, f2);
    put_float(game, self + 0x20u, kept_f0);
}

// Newton-style refinement of the value at +0xC of the object at a0: at most five rounds (v0 counts the rounds left) of a step taken from the
// remainder that starts at the float at 0x08CDDD68 (the step is 0x3C88AB7C while the remainder is at least that, else the remainder itself)
// and shrinks by it; the value is rewritten each round, and the loop stops when the remainder falls below 0x3727C5AC. f0 = the last value.
GT_FUNCTION(0x08926564u, func_08926564, Void, (Game &game, u32 self, float scale)) {
    const float start = float_at(game, self + 0xCu);
    const float a = float_at(game, self + 0x14u);
    const float term = hot::psp_mul(a, scale);
    const float factor = float_at(game, self + 0x18u);
    const float divisor = float_at(game, self + 0x1Cu);
    const float epsilon = std::bit_cast<float>(0x3C88AB7Cu);
    const float tiny = std::bit_cast<float>(0x3727C5ACu);
    float remaining = float_at(game, 0x08CDDD68u);
    float ratio = 1.0f;
    float value = start;
    u32 rounds = 5u;
    for (;;) {
        const bool big = epsilon <= remaining;
        const float factor_value = hot::psp_mul(factor, value);
        float step = epsilon;
        --rounds;
        if (!big) step = remaining;
        if (0.0f < remaining) ratio = step / remaining;
        float next = hot::psp_mul(ratio, term);
        remaining = remaining - step;
        next = next + factor_value;
        const bool done = remaining < tiny;
        next = next / divisor;
        next = hot::psp_mul(step, next);
        next = value + next;
        value = next;
        put_float(game, self + 0xCu, value);
        if (done || rounds == 0u) break;
    }
}

// Steps a damped value towards the target f12 (step limit, velocity cap and floor) and returns it.
GT_FUNCTION(0x08926610u, func_08926610, Float, (Game &game, u32 self, float f0)) {
    const u32 frozen = u8_at(game, 0x08CF28ACu);
    if (frozen != 0u) {
        return float_at(game, self + 0x4u);
    }
    const float previous = float_at(game, self + 0x8u);
    const float limit = float_at(game, self + 0x20u);
    float delta = f0 - previous;
    put_float(game, self + 0x10u, previous);
    if (0.0f < limit) {
        const float low = -limit;
        if (delta < low) delta = low;
        if (limit < delta) delta = limit;
    }
    const float goal = previous + delta;
    float position = float_at(game, self + 0x4u);
    float velocity = float_at(game, self + 0xCu);
    const float stiffness = float_at(game, self + 0x14u);
    const float error = goal - position;
    const float damping = float_at(game, self + 0x18u);
    const float mass = float_at(game, self + 0x1Cu);
    put_float(game, self + 0x8u, goal);
    const float drag = hot::psp_mul(damping, velocity);
    const float spring = hot::psp_mul(stiffness, error);
    const float step = float_at(game, 0x08CDDD68u);
    const float cap = float_at(game, self + 0x24u);
    const float acceleration = hot::psp_mul((spring + drag) / mass, step);
    velocity = velocity + acceleration;
    put_float(game, self + 0xCu, velocity);
    if (0.0f < cap && cap < velocity) put_float(game, self + 0xCu, cap);
    const float floor = float_at(game, self + 0x28u);
    if (0.0f < floor) {
        const float low = -floor;
        if (float_at(game, self + 0xCu) < low) put_float(game, self + 0xCu, low);
    }
    const float current = float_at(game, self + 0x8u);
    if (0.0f < current - position) {
        const float rate = float_at(game, 0x08CDDD68u);
        position += hot::psp_mul(float_at(game, self + 0xCu), rate);
        put_float(game, self + 0x4u, position);
    } else {
        put_float(game, self + 0xCu, 0.0f);
        position = hot::psp_mul(position, std::bit_cast<float>(0x3F4CCCCDu));
        put_float(game, self + 0x4u, position);
        if (position < current) put_float(game, self + 0x4u, current);
    }
    return float_at(game, self + 0x4u);
}

// Copies four floats into the vector at +0x1E4.
GT_FUNCTION(0x0892675Cu, func_0892675C, Word, (Game &game, u32 a0, u32 source)) {
    const u32 destination = a0 + 0x1E4u;
    put(game, destination, word(game, source));
    put(game, destination + 0x4u, word(game, source + 0x4u));
    put(game, destination + 0x8u, word(game, source + 0x8u));
    put(game, destination + 0xCu, word(game, source + 0xCu));
    return destination;
}

// Turns the object's heading (+4) by its turn step (+0xC) times a global rate, after noting the new target angle (+8, old one to +0x10).
// The difference between target and heading, wrapped to +-pi, goes to func_08926564. Returns the heading; a global byte freezes it.
GT_FUNCTION(0x08926784u, func_08926784, Float, (Game &game, u32 self, float angle)) {
    Frame frame(game, 0x10u);
    constexpr float kPi = float_of(0x40490FDBu);
    constexpr float kTwoPi = float_of(0x40C90FDBu);
    if (u8_at(game, 0x08CF28ACu) != 0u) return float_at(game, self + 4u);
    const float previous = float_at(game, self + 8u);
    float delta = angle - float_at(game, self + 4u);
    put_float(game, self + 8u, angle);
    put_float(game, self + 0x10u, previous);
    bool wrapped = false;
    if (kPi < delta) {
        delta -= kTwoPi;
        wrapped = true;
    } else if (delta < -kPi) {
        delta += kTwoPi;
        wrapped = true;
    }
    if (wrapped) {
        if (kPi < delta) delta -= kTwoPi;
        else if (delta < -kPi) delta += kTwoPi;
    }
    func_08926564(game, self, delta);
    const float rate = float_at(game, 0x08CDDD68u);
    const float turn = float_at(game, self + 0xCu);
    const float step = std::isnan(turn) ? turn + turn : psp_mul(turn, rate);
    const float base = float_at(game, self + 4u);
    // With two NaNs the sum keeps the one of the step, as the original does.
    float heading = std::isnan(step) ? step + step : base + step;
    put_float(game, self + 4u, heading);
    if (kPi < heading) {
        heading -= kTwoPi;
        put_float(game, self + 4u, heading);
    } else if (heading < -kPi) {
        heading += kTwoPi;
        put_float(game, self + 4u, heading);
    }
    return heading;
}

// func_0892690C(this, target) -> this's +0x4 after one step: unless the pause flag (0x08CF28AC) is set, +0x8
// moves towards target by at most +0x20 (saved first in +0x10) and func_08926564(this, the move from +0x4);
// then the rate +0xC is clamped to [-(+0x28), +0x24] (each bound when > 0) and +0x4 += rate * 0x08CDDD68.
GT_FUNCTION(0x0892690Cu, func_0892690C, Float, (Game &game, u32 self, float f0)) {
    if (u8_at(game, 0x08CF28ACu) != 0u) {
        return float_at(game, self + 4u);
    }
    const float limit = float_at(game, self + 32u);
    const float current = float_at(game, self + 8u);
    put(game, self + 16u, std::bit_cast<u32>(current));
    float step = f0 - current;
    float next;
    if (0.0f < limit) {
        if (step < -limit) step = -limit;
        next = limit < step ? current + limit : current + step;
    } else {
        next = current + step;
    }
    put_float(game, self + 8u, next);
    {
        Frame frame(game, 0x10u);
        (void)func_08926564(game, self, next - float_at(game, self + 4u));
    }
    float rate = float_at(game, self + 12u);
    if (const float high = float_at(game, self + 36u); 0.0f < high && high < rate) {
        rate = high;
        put_float(game, self + 12u, high);
    }
    if (const float low = float_at(game, self + 40u); 0.0f < low && rate < -low) {
        rate = -low;
        put_float(game, self + 12u, rate);
    }
    const float moved = float_at(game, self + 4u) + hot::psp_mul(rate, float_at(game, 0x08CDDD68u));
    put_float(game, self + 4u, moved);
    return moved;
}

// func_08926A14(this, t) -> +0x4 clamped to [-1, 1] (+0x4 itself unclamped): unless the flag at
// 0x08CF28AC freezes it, func_08926564(this, t - last) runs, last = t and +0x4 grows by +0xC times the
// step at 0x08CDDD68.
GT_FUNCTION(0x08926A14u, func_08926A14, Float, (Game &game, u32 self, float t)) {
    if (u8_at(game, 0x08CF28ACu) != 0u) {
        return float_at(game, self + 0x4u);
    }
    {
        Frame frame(game, 0x20u);
        (void)func_08926564(game, self, t - float_at(game, self + 0x10u));
    }
    const float value = float_at(game, self + 0x4u) + hot::psp_mul(float_at(game, self + 0xCu), float_at(game, 0x08CDDD68u));
    put(game, self + 0x10u, std::bit_cast<u32>(t));
    put(game, self + 0x4u, std::bit_cast<u32>(value));
    return value < -1.0f ? -1.0f : (1.0f < value ? 1.0f : value);
}

// 0x08926AB8: copies the four floats at self+0x1E4 into dest (f0 = the last float).
GT_FUNCTION(0x08926AB8u, func_08926AB8, Void, (Game &game, u32 a0, u32 dest)) {
    const u32 source = a0 + 0x1E4u;
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const float w = float_at(game, source + 0xCu);
    put(game, dest, bits_of(x));
    put(game, dest + 4u, bits_of(y));
    put(game, dest + 8u, bits_of(z));
    put(game, dest + 0xCu, bits_of(w));
}

// func_08926D60 with other constants:
GT_FUNCTION(0x08926D3Cu, func_08926D3C, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable60B8 = 0x08CC60B8u;
    put(game, a0, kVtable60B8);
    return func_08926C2C(game, a0);
}

GT_FUNCTION(0x08926D60u, func_08926D60, Void, (Game &game, u32 a0)) {
    constexpr u32 kVtable60B8 = 0x08CC60B8u;
    put(game, a0, kVtable60B8);
    func_08926C2C(game, a0);
}

// func_08926EA0(self, f12 = angle, f13 = blend) -> f0: a follower of an angle. When the byte at D_08CF28AC + 0 (0x08CF28AC) is non-zero nothing happens and f0 = self[4]. Otherwise k = 1.0f, or with blend <= 1.0f k = func_08926D84(self + 0x2C, f12 = blend) * 0x3F666666 + 0x3F19999A; self[0x10] = the old self[8] and self[8] = angle; delta = angle - old self[8] wrapped once into [-pi, pi] (pi = 0x40490FDB, 2 pi = 0x40C90FDB) and
// d = angle - self[4] wrapped twice the same way (each wrap is one subtraction or addition of 2 pi when the value is beyond +-pi); g = (delta * 5.0f + d) * clamp(blend, 0, 1) (blend < 0 gives 0 * (delta * 5.0f + d)); func_08926564(self, f12 = k * g) runs; then self[4] += self[0xC] * D_08CDDD68 (the float at 0x08CDDD68) wrapped once into [-pi, pi] and stored; f0 = self[4].
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, 0x08CF28ACu) != 0u) {`; `if (blend <= 1.0f) {`; `if (pi < value) return value - two_pi;`; `if (value < -pi) return value + two_pi;`; `if (blend < 0.0f) {`; `if (!(1.0f < blend)) g = blend;`; `if (pi < heading) {`; `} else if (heading < -pi) {`
GT_FUNCTION(0x08926EA0u, func_08926EA0, Float, (Game &game, u32 self, float angle, float blend)) {
    if (u8_at(game, 0x08CF28ACu) != 0u) {
        return float_at(game, self + 4u);
    }
    const float pi = std::bit_cast<float>(0x40490FDBu), two_pi = std::bit_cast<float>(0x40C90FDBu);
    float k = 1.0f;
    if (blend <= 1.0f) {
        const float shaped = func_08926D84(game, self + 0x2Cu, blend);
        k = hot::psp_mul(shaped, std::bit_cast<float>(0x3F666666u)) + std::bit_cast<float>(0x3F19999Au);
    }
    const float old_angle = float_at(game, self + 8u);
    put_float(game, self + 8u, angle);
    put_float(game, self + 0x10u, old_angle);
    const auto wrap = [&](float value) {
        if (pi < value) return value - two_pi;
        if (value < -pi) return value + two_pi;
        return value;
    };
    const float scaled = hot::psp_mul(wrap(angle - old_angle), 5.0f);
    const float d = wrap(wrap(angle - float_at(game, self + 4u)));  // the second wrap changes nothing when the first did not
    {
        const float sum = scaled + d;
        float g;
        if (blend < 0.0f) {
            g = hot::psp_mul(0.0f, sum);
        } else {
            g = 1.0f;
            if (!(1.0f < blend)) g = blend;
            g = hot::psp_mul(g, sum);
        }
        const float next_f0 = hot::psp_mul(k, g);
        func_08926564(game, self, next_f0);
        float heading = float_at(game, self + 4u) + hot::psp_mul(float_at(game, self + 0xCu), float_at(game, 0x08CDDD68u));
        put_float(game, self + 4u, heading);
        if (pi < heading) {
            heading -= two_pi;
            put_float(game, self + 4u, heading);
        } else if (heading < -pi) {
            heading += two_pi;
            put_float(game, self + 4u, heading);
        }
        return heading;
    }
}

GT_FUNCTION(0x08927120u, func_08927120, Word, (Game &game, u32 self)) {
    return word(game, self + 8100u);
}

// Stores the byte a0 at 0x08CF28B4.
GT_FUNCTION(0x0892713Cu, func_0892713C, Word, (Game &game, u32 a0)) {
    put8(game, 0x08CF28B4u, static_cast<u8>(a0));
    return 0x08CF0000u;
}

// func_089271E8(this): for each of the 13 objects +0x1F70..: its virtual +0xC(object), then its +0x1E0 = this; +0x12FC = 1, +0xEFC = this +
// 0x4E0, func_08927148(this, 0), byte +0x1FCE = 1 and the state words cleared.
GT_FUNCTION(0x089271E8u, func_089271E8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    for (u32 k = 0u; k < 13u; ++k) {
        const u32 object = word(game, self + 8048u + 4u * k);
        call_pointer(game, word(game, word(game, object) + 12u), {object, a1});
        put(game, word(game, self + 8048u + 4u * k) + 480u, self);
    }
    put(game, self + 4864u, 1u);
    put(game, self + 3836u, self + 1248u);
    (void)func_08927148(game, self, 0u);
    put8(game, self + 8142u, 1u);
    put(game, self + 8120u, 0u);
    put(game, self + 8112u, 0u);
    put(game, self + 8136u, 0u);
    put8(game, self + 8140u, 0u);
    put8(game, self + 8141u, 0u);
}

GT_FUNCTION(0x089272ECu, func_089272EC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08925B70(game, a0 + 8148u, a1, a2);
}

GT_FUNCTION(0x089272FCu, func_089272FC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08925B68(game, a0 + 8148u, a1);
}

// Runs 0x089191DC on the two sub-objects at +0x4E0 and +0xF00.
GT_FUNCTION(0x08927304u, func_08927304, Word, (Game &game, u32 self, u32 first, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_089191DC(game, self + 0x4E0u, first, second);
    }
    return func_089191DC(game, self + 0xF00u, first, second);
}

// func_08927350(this, i, list) -> the word +0xC of record i (16 bytes at +0x2180): it takes list (+0x4) and the
// count of entries of `list` (8-byte entries from +0x4 until a -1 word) at +0x8; +0xC is cleared when the list
// changed; +0x10 = +0xC (the result).
GT_FUNCTION(0x08927350u, func_08927350, Void, (Game &game, u32 a0, u32 a1, u32 list)) {
    u32 answer = 0u;
    const u32 record = a0 + (a1 << 4) + 8576u;
    put(game, record + 8u, 0u);
    const u32 previous = word(game, record + 4u);
    put(game, record + 4u, list);
    if (word(game, list + 4u) != 0xFFFFFFFFu) {
        u32 count = 1u;
        u32 entry = list + 4u;
        for (;;) {
            entry += 8u;
            put(game, record + 8u, count);
            if (word(game, entry) == 0xFFFFFFFFu) break;
            ++count;
        }
    }
    if (previous != list) put(game, record + 12u, 0u);
    answer = word(game, record + 12u);
    put(game, record + 16u, answer);
}

// func_089273B4(this) -> 1 when neither byte at +0x1FBC nor +0x1FBD is set.
GT_FUNCTION(0x089273B4u, func_089273B4, Word, (Game &game, u32 self)) {
    return (u8_at(game, self + 0x1FBCu) == 0u && u8_at(game, self + 0x1FBDu) == 0u) ? 1u : 0u;
}

// func_089273F0(this): func_089260D8 on each of the 13 objects +0x1F70..
GT_FUNCTION(0x089273F0u, func_089273F0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (u32 k = 0u; k < 13u; ++k) (void)func_089260D8(game, word(game, self + 8048u + 4u * k));
}

// func_08927440(this, v): when v differs from +0x1FB0, byte +0x1FC5 = 1 and the virtual +0x1C of each of the 13
// objects +0x1F70.. runs; then +0x1FB0 = +0x20C8 = v.
GT_FUNCTION(0x08927440u, func_08927440, Void, (Game &game, u32 self, u32 value)) {
    if (word(game, self + 8112u) != value) {
        put8(game, self + 8133u, 1u);
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 13u; ++k) {
            const u32 object = word(game, self + 8048u + 4u * k);
            call_pointer(game, word(game, word(game, object) + 28u), {object});
        }
    }
    put(game, self + 8112u, value);
    put(game, self + 8392u, value);
}

// Byte self+0x1FCF set: nothing (returns that byte). Otherwise a record (entry word +0 plus word +8 << 3) feeds
// self+0x1FB4 / self+0x1FA4 and the table at self+0x1F70 (indexed by the record's first word): the slot's
// vtable +0x18 is called with (object, word record+4); then self+0x1FC5 = 1, self+0x1FAC / +0x1FA8 take the record.
// Returns word record+4 on that path.
GT_FUNCTION(0x089274C8u, func_089274C8, Word, (Game &game, u32 self, u32 entry)) {
    Frame frame(game, 0x10u);
    const u32 done = u8_at(game, self + 0x1FCFu);
    if (done != 0u) return done;
    const u32 record = word(game, entry) + (word(game, entry + 8u) << 3);
    put(game, self + 0x1FB4u, word(game, self + 0x1FA4u));
    const u32 object = word(game, (word(game, record) << 2) + self + 0x1F70u);
    put(game, self + 0x1FA4u, object);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x18u);
    call_pointer(game, method, {object, word(game, record + 4u), table});
    put8(game, self + 0x1FC5u, 1u);
    const u32 second = word(game, record + 4u);
    const u32 first = word(game, record);
    put(game, self + 0x1FACu, second);
    put(game, self + 0x1FA8u, first);
    return second;
}

GT_FUNCTION(0x089275A8u, func_089275A8, Word, (Game &game, u32 self)) {
    return word(game, self + 8112u);
}

// 0x089275B0 (a0 = object, a1 = list): picks the next entry of the list `a1` for the object: the position is the one 0x088DA1C8 answers
// for 0x089275A8(object), moved by the sum of two virtual answers (slot 0x28 of two members of 0x089273D8(object), arguments 1 and 2:
// -1 / +1) and wrapped into [0, count-1], and moved on while 0x088E1ADC refuses the entry; when the position changed
// the entry is handed to 0x08927440 and the byte at +0x1FC5 becomes 1. v0 = 1 when it changed, else 0.
GT_FUNCTION(0x089275B0u, func_089275B0, Word, (Game &game, u32 self, u32 list)) {
    Frame frame(game, 0x20u);
    s32 step = 0;
    const u32 current = func_089275A8(game, self);
    s32 position = static_cast<s32>(func_088DA1C8(game, list, current));
    const u32 first = func_089273D8(game, self);
    func_08925C7C(game, first, 0x20u);
    const u32 second = func_089273D8(game, self);
    func_08925BCC(game, second, 4u);
    const u32 third = func_089273D8(game, self);
    const u32 backward = call_virtual(game, third, 0x28u, {third, 1u}).v0;
    if (backward != 0u) step = -1;
    const u32 fourth = func_089273D8(game, self);
    const u32 forward = call_virtual(game, fourth, 0x28u, {fourth, 2u}).v0;
    if (forward != 0u) step = 1;
    position = static_cast<s32>(static_cast<u32>(position) + static_cast<u32>(step));
    if (position < 0) position = static_cast<s32>(func_088DA168(game, list) - 1u);
    if (static_cast<s32>(func_088DA168(game, list) - 1u) < position) position = 0;
    const u32 now = func_089275A8(game, self);
    if (static_cast<s32>(func_088DA1C8(game, list, now)) == position) {
        return 0u;
    }
    for (;;) {
        const u32 entry = func_088DA170(game, list, static_cast<u32>(position));
        if (func_088E1ADC(game, list, entry) == 0u) break;
        position = static_cast<s32>(static_cast<u32>(position) + static_cast<u32>(step));
        if (position < 0) position = static_cast<s32>(func_088DA168(game, list) - 1u);
        if (static_cast<s32>(func_088DA168(game, list) - 1u) < position) position = 0;
    }
    const u32 again = func_089275A8(game, self);
    if (static_cast<s32>(func_088DA1C8(game, list, again)) == position) {
        return 0u;
    }
    const u32 entry = func_088DA170(game, list, static_cast<u32>(position));
    func_08927440(game, self, entry);
    put8(game, self + 0x1FC5u, 1u);
    return 1u;
}

GT_FUNCTION(0x0892778Cu, func_0892778C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a1 = (a1 << 2) + a0;
    return word(game, next_a1 + 8048u);
}

GT_FUNCTION(0x0892779Cu, func_0892779C, Word, (Game &, u32 self)) {
    return self + 8148u;
}

GT_FUNCTION(0x089277A4u, func_089277A4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 next_a1 = (a1 << 2) + a0;
    return word(game, next_a1 + 8048u);
}

GT_FUNCTION(0x089277B4u, func_089277B4, Word, (Game &game, u32 self)) {
    return word(game, self + 8100u);
}

GT_FUNCTION(0x0892795Cu, func_0892795C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = func_089277B4(game, self);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x28u), {object}).v0;
    return value & ~word(game, 0x08CDDD6Cu + word(game, self + 0x1FC0u) * 4u);
}

// Unless the time is below 1e-6, forwards the float to the child object's method at +0x40.
GT_FUNCTION(0x08927B04u, func_08927B04, Word, (Game &game, u32 self, float amount)) {
    u32 result = 0u;
    u32 child = 0u;
    u32 method = 0u;
    {
        const Frame frame(game, 0x20u);
        const u64 both = func_08B70F28(game, amount);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        const s32 order = static_cast<s32>((result = func_08B71BD0(game, low, high, 0xA0B5ED8Du, 0x3EB0C6F7u)));
        if (order < 0) return result;
        child = func_08927120(game, self);
        method = word(game, word(game, child) + 0x40u);
    }
    return call_address(game, method, {child}, {amount}).v0;
}

GT_FUNCTION(0x08927BC8u, func_08927BC8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_0892074C(game, a0, a1);
}

// func_08927E44(this) -> this + 0x2058; func_08917848(this, i) -> the word at +0x70 of
// func_08927E44(the object i at +0x8).
GT_FUNCTION(0x08927E44u, func_08927E44, Word, (Game &, u32 a0)) {
    return a0 + 0x2058u;
}

// 0x08927ED8: a chain of three virtual tests on the objects of a0; returns 1 when all pass and the final steps ran, else 0.
GT_FUNCTION(0x08927ED8u, func_08927ED8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 first = func_089273D8(game, self);
    const u32 r1 = call_virtual(game, first, 0x28u, {first, 8u}).v0;
    if (r1 == 0u) {
        return 0u;
    }
    const u32 second = func_089273D8(game, self);
    const u32 r2 = call_virtual(game, second, 0x1Cu, {second, 0x13u}).v0;
    if (r2 == 0u) {
        return 0u;
    }
    const u32 kind = func_089277BC(game, self);
    if (kind == 2u) {
        func_08927148(game, self, word(game, self + 0x1FD0u));
    } else {
        // The kind is asked for again; that answer is the one kept.
        put(game, self + 0x1FD0u, func_089277BC(game, self));
        func_08927148(game, self, 2u);
    }
    const u32 obj = func_089273D8(game, self);
    func_08925BCC(game, obj, 1u);
    return 1u;
}

} // namespace gt::game
