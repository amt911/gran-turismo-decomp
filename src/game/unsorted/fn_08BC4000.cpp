// Functions from 08BC4000 on, in address order.
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BC40E8u, func_08BC40E8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 16u));
    put(game, object + 8u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC4094(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC413Cu, func_08BC413C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC414Cu, func_08BC414C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4260u, func_08BC4260, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 16u));
    put(game, object + 8u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC420C(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC42B4u, func_08BC42B4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC42C4u, func_08BC42C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC43D8u, func_08BC43D8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC4384(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC442Cu, func_08BC442C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC443Cu, func_08BC443C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4550u, func_08BC4550, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC44FC(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC45A4u, func_08BC45A4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC45B4u, func_08BC45B4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC46C8u, func_08BC46C8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC4674(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC471Cu, func_08BC471C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC472Cu, func_08BC472C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4840u, func_08BC4840, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC47EC(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC4894u, func_08BC4894, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC48A4u, func_08BC48A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

// 0x08BC48B4: the function-local static at 0x08D765D4 with its guard byte at 0x08D76190: when the byte is set
// the address answers at once; otherwise func_08B6441C(0x08D76190) must answer non-zero, the block's vtable
// (0x08CC4FB0), the two vtables (0x08C8A47C at +8, 0) and its counted words are stored, func_08B64494 ends the
// construction and v0 = 0x08D765D4 on every path.
GT_FUNCTION(0x08BC48B4u, func_08BC48B4, Word, (Game &game)) {
    constexpr u32 kStatic = 0x08D765D4u;
    Frame frame(game, 0x10u);
    if (s8_at(game, 0x08D76190u) == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D76190u)) != 0u) {
            put(game, kStatic + 8u, 0x08C8A47Cu);
            put(game, kStatic + 4u, 0u);
            put(game, kStatic + 0xCu, 0u);
            put(game, kStatic + 0x14u, 0u);
            put(game, kStatic + 0x24u, 0u);
            put(game, kStatic + 0x10u, 0u);
            put(game, kStatic + 0x20u, 0u);
            put(game, kStatic + 0x1Cu, 0u);
            put(game, kStatic + 0x2Cu, 0u);
            put(game, kStatic, 0x08CC4FB0u);
            put(game, kStatic + 0x30u, 0u);
            func_08B64494(game, 0x08D76190u);
        }
    }
    return kStatic;
}

GT_FUNCTION(0x08BC49B8u, func_08BC49B8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC4964(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC4A0Cu, func_08BC4A0C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC4A1Cu, func_08BC4A1C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4B30u, func_08BC4B30, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    put(game, object + 4u, 0u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put8(game, out + 8u, 0u);
    func_08BC4ADC(game, out, object, 0u);
    put8(game, out + 8u, 1u);
    return out;
}

GT_FUNCTION(0x08BC4B84u, func_08BC4B84, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC4B94u, func_08BC4B94, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4CA8u, func_08BC4CA8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 holder = static_cast<u32>(func_08B62344(game, 8u));
        put(game, holder, 0x08D77498u + 0xCu);
        put(game, holder + 4u, 0u);
        put(game, self, 0u);
        put(game, self + 4u, 0u);
        put8(game, self + 8u, 0u);
        func_08BC4C54(game, self, holder, 0u);
        put8(game, self + 8u, 1u);
        return self;
    }
}

GT_FUNCTION(0x08BC4D0Cu, func_08BC4D0C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC4D1Cu, func_08BC4D1C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC4E30u, func_08BC4E30, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 holder = static_cast<u32>(func_08B62344(game, 8u));
        put(game, holder, 0x08D75298u + 0xCu);
        put(game, holder + 4u, 0u);
        put(game, self, 0u);
        put(game, self + 4u, 0u);
        put8(game, self + 8u, 0u);
        func_08BC4DDC(game, self, holder, 0u);
        put8(game, self + 8u, 1u);
        return self;
    }
}

GT_FUNCTION(0x08BC4E94u, func_08BC4E94, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC4EA4u, func_08BC4EA4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC5010u, func_08BC5010, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC5020u, func_08BC5020, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

// func_08B9D608 with other constants:
GT_FUNCTION(0x08BC5030u, func_08BC5030, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08B9CF6C(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5070u, func_08BC5070, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9CEBC(game);
}

GT_FUNCTION(0x08BC508Cu, func_08BC508C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC509Cu, func_08BC509C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC515Cu, func_08BC515C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC50AC(game);
}

GT_FUNCTION(0x08BC51CCu, func_08BC51CC, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BC5178(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC567Cu, func_08BC567C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC50AC(game);
}

GT_FUNCTION(0x08BC5698u, func_08BC5698, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB992C(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC56D8u, func_08BC56D8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB9860(game);
}

GT_FUNCTION(0x08BC56F4u, func_08BC56F4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5734u, func_08BC5734, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5774u, func_08BC5774, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC57B4u, func_08BC57B4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC57F4u, func_08BC57F4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5834u, func_08BC5834, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BB9718(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5874u, func_08BC5874, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC5890u, func_08BC5890, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58ACu, func_08BC58AC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58C8u, func_08BC58C8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC58E4u, func_08BC58E4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC5900u, func_08BC5900, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BB964C(game);
}

GT_FUNCTION(0x08BC591Cu, func_08BC591C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC592Cu, func_08BC592C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC59ECu, func_08BC59EC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC593C(game);
}

GT_FUNCTION(0x08BC5A5Cu, func_08BC5A5C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BC5A08(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5D6Cu, func_08BC5D6C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC593C(game);
}

GT_FUNCTION(0x08BC5D88u, func_08BC5D88, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC5D98u, func_08BC5D98, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC5E58u, func_08BC5E58, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC5DA8(game);
}

GT_FUNCTION(0x08BC5EC8u, func_08BC5EC8, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BC5E74(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC5FDCu, func_08BC5FDC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC5DA8(game);
}

GT_FUNCTION(0x08BC5FF8u, func_08BC5FF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBFF88u);
    return 0x08CBFF88u;
}

GT_FUNCTION(0x08BC6008u, func_08BC6008, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBFF88u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC60C8u, func_08BC60C8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC6018(game);
}

GT_FUNCTION(0x08BC6138u, func_08BC6138, Word, (Game &game, u32 self, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 offset = word(game, a1 + 12u);
    put(game, self, 0u);
    const u32 where = a2 + offset;
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BC60E4(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08BC6374u, func_08BC6374, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08BC6018(game);
}

GT_FUNCTION(0x08BC6390u, func_08BC6390, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC63ACu, func_08BC63AC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC63C8u, func_08BC63C8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC63E4u, func_08BC63E4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6400u, func_08BC6400, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC641Cu, func_08BC641C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6438u, func_08BC6438, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6454u, func_08BC6454, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6470u, func_08BC6470, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC648Cu, func_08BC648C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC64A8u, func_08BC64A8, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC64C4u, func_08BC64C4, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC64E0u, func_08BC64E0, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC64FCu, func_08BC64FC, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6518u, func_08BC6518, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

GT_FUNCTION(0x08BC6534u, func_08BC6534, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    return func_08B9DDB0(game);
}

// func_08BC6550(): a function-local static built once: the guard byte at 0x08D76288 non-zero returns (v0 = the lui of the address pair); func_08B6441C(guard) answering zero returns 0 (another thread builds it); else s1 = func_08B9E208(), s0 = func_08BBD034(), v = func_08BBD42C(); s0[0x30] = s1, s0[8] = 0x08CA0ED8, s0[0x2C] = v; func_08B18DFC(func_08BBD034()) and the tail jump func_08B64494(guard) (the release).
// Branches the routes do not take (checked against the asm by hand): the contended guard (func_08B6441C answering zero).
GT_FUNCTION(0x08BC6550u, func_08BC6550, Void, (Game &game)) {
    const Frame original_frame(game, 0x10u);
    constexpr u32 kGuard = 0x08D76288u;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, kGuard)))) != 0u) return;
    if (static_cast<u32>(func_08B6441C(game, kGuard)) == 0u) return;
    const u32 s1 = static_cast<u32>(func_08B9E208(game));
    const u32 s0 = static_cast<u32>(func_08BBD034(game));
    const u32 made = func_08BBD42C(game);
    put(game, s0 + 0x30u, s1);
    put(game, s0 + 8u, 0x08CA0ED8u);
    put(game, s0 + 0x2Cu, made);
    const u32 again = static_cast<u32>(func_08BBD034(game));
    func_08B18DFC(game, again);
    func_08B64494(game, kGuard);
}

GT_FUNCTION(0x08BC7724u, func_08BC7724, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF488u);
    return 0x08CBF488u;
}

GT_FUNCTION(0x08BC7734u, func_08BC7734, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF488u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BC789Cu, func_08BC789C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 shared = word(game, self + 0x14u);
        put(game, self, 0x08CC5258u);
        if (shared != 0u) {
                              const u32 uses = word(game, shared + 4u);
                              put(game, shared + 4u, uses - 1u);
                              if (uses == 1u) {
                                  call_pointer(game, word(game, word(game, shared) + 8u), {shared});
                                  const u32 weak = word(game, shared + 8u);
                                  put(game, shared + 8u, weak - 1u);
                                  if (weak == 1u) call_pointer(game, word(game, word(game, shared) + 0xCu), {shared});
                              }
                          }
        put(game, self, 0x08CBF488u);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
