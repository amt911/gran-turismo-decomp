// Functions from 08BDC000 on, in address order.
#include "gt/functions/0892.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BDC854u, func_08BDC854, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CBF488u);
    return 0x08CBF488u;
}

GT_FUNCTION(0x08BDC864u, func_08BDC864, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF488u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC874u, func_08BDC874, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD7310u);
    {
        Frame frame(game, 0x10u);
        func_08AF484C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC8A8u, func_08BDC8A8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD7310u);
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08BDC8B8u, func_08BDC8B8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5A98u);
    return 0x08CC5A98u;
}

GT_FUNCTION(0x08BDC8C8u, func_08BDC8C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5A98u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC8D8u, func_08BDC8D8, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8E0u, func_08BDC8E0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8E8u, func_08BDC8E8, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8F0u, func_08BDC8F0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC8F8u, func_08BDC8F8, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BDC900u, func_08BDC900, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDC908u, func_08BDC908, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC910u, func_08BDC910, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC918u, func_08BDC918, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC920u, func_08BDC920, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC928u, func_08BDC928, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5990u);
    return func_08925AE4(game, self);
}

GT_FUNCTION(0x08BDC938u, func_08BDC938, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5990u);
    {
        Frame frame(game, 0x10u);
        func_08925AE4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC96Cu, func_08BDC96C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC974u, func_08BDC974, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC97Cu, func_08BDC97C, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC984u, func_08BDC984, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC98Cu, func_08BDC98C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC994u, func_08BDC994, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC99Cu, func_08BDC99C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC9A4u, func_08BDC9A4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDC9ACu, func_08BDC9AC, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BDC9B4u, func_08BDC9B4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5950u);
    return 0x08CC5950u;
}

GT_FUNCTION(0x08BDC9C4u, func_08BDC9C4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5950u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC9D4u, func_08BDC9D4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5A80u);
    return 0x08CC5A80u;
}

GT_FUNCTION(0x08BDC9E4u, func_08BDC9E4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5A80u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDC9F4u, func_08BDC9F4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDC9FCu, func_08BDC9FC, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCA04u, func_08BDCA04, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDCA0Cu, func_08BDCA0C, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08BDCA14u, func_08BDCA14, Word, (Game &)) {
    return 0u;
}

// func_0891A7CC with other constants:
GT_FUNCTION(0x08BDCA1Cu, func_08BDCA1C, Void, (Game &game, u32 a0, float f0, float f1)) {
    put(game, a0 + 0x88u, bits_of(f1));
    put(game, a0 + 0x84u, bits_of(f0));
}

GT_FUNCTION(0x08BDCA28u, func_08BDCA28, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA30u, func_08BDCA30, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5A28u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCA40u, func_08BDCA40, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5A28u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCA74u, func_08BDCA74, Word, (Game &)) {
    return 6u;
}

GT_FUNCTION(0x08BDCA7Cu, func_08BDCA7C, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA84u, func_08BDCA84, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA8Cu, func_08BDCA8C, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA94u, func_08BDCA94, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCA9Cu, func_08BDCA9C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCAA4u, func_08BDCAA4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCAACu, func_08BDCAAC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCAB4u, func_08BDCAB4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC59D0u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCAC4u, func_08BDCAC4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC59D0u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCAF8u, func_08BDCAF8, Word, (Game &)) {
    return 7u;
}

GT_FUNCTION(0x08BDCB00u, func_08BDCB00, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB08u, func_08BDCB08, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB10u, func_08BDCB10, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB18u, func_08BDCB18, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB20u, func_08BDCB20, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB28u, func_08BDCB28, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB30u, func_08BDCB30, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCB38u, func_08BDCB38, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5978u);
    return 0x08CC5978u;
}

GT_FUNCTION(0x08BDCB48u, func_08BDCB48, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5978u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCB58u, func_08BDCB58, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x4u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BDCB64u, func_08BDCB64, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

GT_FUNCTION(0x08BDCB6Cu, func_08BDCB6C, Word, (Game &game, u32 self)) {
    return word(game, self + 8u);
}

GT_FUNCTION(0x08BDCB74u, func_08BDCB74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB7Cu, func_08BDCB7C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCB84u, func_08BDCB84, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5950u);
    return 0x08CC5950u;
}

GT_FUNCTION(0x08BDCB94u, func_08BDCB94, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5950u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCBA4u, func_08BDCBA4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5A80u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCBB4u, func_08BDCBB4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC5A80u);
    return 0x08CC5A80u;
}

GT_FUNCTION(0x08BDCBC4u, func_08BDCBC4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBCCu, func_08BDCBCC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBD4u, func_08BDCBD4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCBDCu, func_08BDCBDC, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCBE4u, func_08BDCBE4, Void, (Game &)) {
}

// 12 when the word at +0x400 is set, else 3.
GT_FUNCTION(0x08BDCBECu, func_08BDCBEC, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x400u) != 0u ? 0xCu : 0x3u;
}

GT_FUNCTION(0x08BDCC00u, func_08BDCC00, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCC08u, func_08BDCC08, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCC10u, func_08BDCC10, Word, (Game &game, u32 self)) {
    return word(game, self + 1040u);
}

GT_FUNCTION(0x08BDCC18u, func_08BDCC18, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCC20u, func_08BDCC20, Word, (Game &)) {
    return 9u;
}

GT_FUNCTION(0x08BDCC28u, func_08BDCC28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5B40u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCC38u, func_08BDCC38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5B40u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCC6Cu, func_08BDCC6C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08BDCC74u, func_08BDCC74, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08BDCC7Cu, func_08BDCC7C, Word, (Game &)) {
    return 10u;
}

GT_FUNCTION(0x08BDCC84u, func_08BDCC84, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

GT_FUNCTION(0x08BDCC98u, func_08BDCC98, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BDCCA0u, func_08BDCCA0, DoubleWord, (Game &, u32 a0, float f0)) {
    return pair(a0, bits_of(f0));
}

GT_FUNCTION(0x08BDCCB8u, func_08BDCCB8, DoubleWord, (Game &, u32 low, u32 high)) {
    return pair(low, high);
}

// Constructor: sets the vtables, then func_08925F98.
GT_FUNCTION(0x08BDCCCCu, func_08BDCCCC, Word, (Game &game, u32 self)) {
    put(game, self + 0x2Cu, 0x08CC6130u);
    put(game, self, 0x08CC5CA0u);
    put(game, self + 0x84u, 0x08CC6130u);
    put(game, self + 0x58u, 0x08CC6130u);
    return func_08925F98(game, self);
}

// Destructor: sets the four vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDCCF0u, func_08BDCCF0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CC5CA0u);
        put(game, self + 0x2Cu, 0x08CC6130u);
        put(game, self + 0x84u, 0x08CC6130u);
        put(game, self + 0x58u, 0x08CC6130u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCD38u, func_08BDCD38, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCD40u, func_08BDCD40, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5D18u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCD50u, func_08BDCD50, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5D18u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCD84u, func_08BDCD84, Word, (Game &)) {
    return 5u;
}

GT_FUNCTION(0x08BDCD8Cu, func_08BDCD8C, Word, (Game &game)) {
    return word(game, 0x08C8A87Cu);
}

GT_FUNCTION(0x08BDCD98u, func_08BDCD98, Word, (Game &)) {
    return 11u;
}

GT_FUNCTION(0x08BDCDA0u, func_08BDCDA0, Void, (Game &)) {
}

GT_FUNCTION(0x08BDCDA8u, func_08BDCDA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDCDB0u, func_08BDCDB0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BDCDB8u, func_08BDCDB8, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x248u, 4294967295u);
    return 4294967295u;
}

GT_FUNCTION(0x08BDCDC4u, func_08BDCDC4, Word, (Game &, u32 self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BDCDCCu, func_08BDCDCC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F60u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCDDCu, func_08BDCDDC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F60u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCE10u, func_08BDCE10, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08BDCE18u, func_08BDCE18, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6020u);
    return func_08925FF8(game, self);
}

GT_FUNCTION(0x08BDCE28u, func_08BDCE28, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6020u);
    {
        Frame frame(game, 0x10u);
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCE5Cu, func_08BDCE5C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6000u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCE6Cu, func_08BDCE6C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6000u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCEA0u, func_08BDCEA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5FE0u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCEB0u, func_08BDCEB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5FE0u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCEE4u, func_08BDCEE4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5FA0u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCEF4u, func_08BDCEF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5FA0u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCF28u, func_08BDCF28, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F60u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCF5Cu, func_08BDCF5C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F40u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCF6Cu, func_08BDCF6C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F40u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCFA0u, func_08BDCFA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F20u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCFB0u, func_08BDCFB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F20u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDCFE4u, func_08BDCFE4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F00u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDCFF4u, func_08BDCFF4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F00u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

// 0x08BDD140 (a0 = this): vtable 0x08CC5EE0 at *this, then three runs of three 0x2C-byte embedded objects destroyed
// through their own first vtable entry (a0 = the object), from the top down: this + 0x1A0 / 0x174 / 0x148, this + 0x11C
// / 0xF0 / 0xC4 and this + 0x98 / 0x6C / 0x40. The guards compare those ends with the next run's end (the values are
// distinct, so the runs always happen). 0x08925F98(this) runs and 0x08B64654(this) is the tail call.
GT_FUNCTION(0x08BDD140u, func_08BDD140, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        put(game, self, 0x08CC5EE0u);
        if (self + 0x148u != 0u && self + 0x1CCu != self + 0x148u) {
            for (u32 index = 0u; index < 3u; ++index) {
                const u32 slot = self + 0x1A0u - index * 0x2Cu;
                call_pointer(game, word(game, word(game, slot)), {slot});
            }
        }
        const u32 second_end = self + 0xC4u;
        if (second_end != 0u && second_end != self + 0x148u) {
            for (u32 index = 0u; index < 3u; ++index) {
                const u32 slot = self + 0x11Cu - index * 0x2Cu;
                call_pointer(game, word(game, word(game, slot)), {slot});
            }
        }
        const u32 third_end = self + 0x40u;
        if (third_end != 0u && third_end != second_end) {
            for (u32 index = 0u; index < 3u; ++index) {
                const u32 slot = self + 0x98u - index * 0x2Cu;
                call_pointer(game, word(game, word(game, slot)), {slot});
            }
        }
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD260u, func_08BDD260, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E80u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDD270u, func_08BDD270, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E80u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD2A4u, func_08BDD2A4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E60u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDD2B4u, func_08BDD2B4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E60u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD2E8u, func_08BDD2E8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E40u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDD2F8u, func_08BDD2F8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E40u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD32Cu, func_08BDD32C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E20u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDD33Cu, func_08BDD33C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5E20u);
    {
        Frame frame(game, 0x10u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD370u, func_08BDD370, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5F60u);
    return func_08925F98(game, self);
}

GT_FUNCTION(0x08BDD380u, func_08BDD380, Void, (Game &game, u32 self)) {
    put(game, self + 12u, 0x08CC6130u);
    put(game, self, 0x08CC5EA0u);
    func_08925F98(game, self);
}

// Destructor: sets both vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDD39Cu, func_08BDD39C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CC5EA0u);
        put(game, self + 0xCu, 0x08CC6130u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

// Sets the vtables of the object and its members, then 08925F98.
GT_FUNCTION(0x08BDD3DCu, func_08BDD3DC, Word, (Game &game, u32 self)) {
    put(game, self + 0x1Cu, 0x08CC6130u);
    put(game, self, 0x08CC5EC0u);
    put(game, self + 0xCCu, 0x08CC6130u);
    put(game, self + 0xA0u, 0x08CC6130u);
    put(game, self + 0x74u, 0x08CC6130u);
    put(game, self + 0x48u, 0x08CC6130u);
    return func_08925F98(game, self);
}

// Destructor: restores the vtables, destroys the base and frees the object.
GT_FUNCTION(0x08BDD408u, func_08BDD408, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC5EC0u);
        put(game, self + 0x1Cu, 0x08CC6130u);
        put(game, self + 0xCCu, 0x08CC6130u);
        put(game, self + 0xA0u, 0x08CC6130u);
        put(game, self + 0x74u, 0x08CC6130u);
        put(game, self + 0x48u, 0x08CC6130u);
        func_08925F98(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD660u, func_08BDD660, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6130u);
    return 0x08CC6130u;
}

GT_FUNCTION(0x08BDD670u, func_08BDD670, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD680u, func_08BDD680, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD690u, func_08BDD690, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6130u);
    return 0x08CC6130u;
}

GT_FUNCTION(0x08BDD6A0u, func_08BDD6A0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD6B0u, func_08BDD6B0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6130u);
    return 0x08CC6130u;
}

GT_FUNCTION(0x08BDD6C0u, func_08BDD6C0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD6D0u, func_08BDD6D0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6130u);
    return 0x08CC6130u;
}

GT_FUNCTION(0x08BDD6E0u, func_08BDD6E0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD6F0u, func_08BDD6F0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6130u);
    return 0x08CC6130u;
}

// Points both table slots at 08CC6130.
GT_FUNCTION(0x08BDD700u, func_08BDD700, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    put(game, self + 0x2Cu, 0x08CC6130u);
    return 0x08CC6130u;
}

// Points both table slots at 08CC6130 and goes on in 08B64654.
GT_FUNCTION(0x08BDD714u, func_08BDD714, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6130u);
    put(game, self + 0x2Cu, 0x08CC6130u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD728u, func_08BDD728, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2760u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD738u, func_08BDD738, Void, (Game &game, u32 a0, u32 a1)) {
    func_08929610(game, a0 + 0xFFFFFFFCu, a1);
}

GT_FUNCTION(0x08BDD740u, func_08BDD740, Void, (Game &game, u32)) {
    func_08929618(game);
}

GT_FUNCTION(0x08BDD748u, func_08BDD748, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2760u);
    return 0x08CC2760u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BDD758u, func_08BDD758, Word, (Game &game, u32 a0)) {
    return func_08BDD760(game, a0 - 0x4u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BDD788u, func_08BDD788, Void, (Game &game, u32 a0)) {
    func_08BDD790(game, a0 - 0x4u);
}

// Adjustor thunk (this - 4): sets the three vtables, then 08B64654.
GT_FUNCTION(0x08BDD790u, func_08BDD790, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBF428u);
    put(game, self + 0xCu, 0x08CC2760u);
    put(game, self + 0x4u, 0x08CC5978u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDD7B8u, func_08BDD7B8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

GT_FUNCTION(0x08BDD7C8u, func_08BDD7C8, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08BDD7D8 (a0 = first record, a1 = one past the last): destroy the 0x1C-byte records of [first, last). For each
// record, with s0 = record + 4: 0x08BDD7C8(s0->+0xC, s0->+0x10, sp+1), release s0->+0xC when not null (0x08B35254),
// 0x08BDD7B8(s0->+0, s0->+4, sp) and release s0->+0 when not null. An empty range does nothing and leaves v0 alone.
// v0 = the last 0x08B35254 result (or the last 0x08BDD7B8 when the final head word is null).
GT_FUNCTION(0x08BDD7D8u, func_08BDD7D8, Void, (Game &game, u32 first, u32 last)) {
    if (first == last) return;
    Frame frame(game, 0x30u);
    u32 cursor = first;
    u32 slot = first + 4u;
    for (;;) {
        func_08BDD7C8(game, word(game, slot + 0xCu), word(game, slot + 0x10u));
        cursor += 0x1Cu;
        const u32 second = word(game, slot + 0xCu);
        if (second != 0u) gt_libc_free(game, second);
        func_08BDD7B8(game, word(game, slot), word(game, slot + 4u));
        const u32 head = word(game, slot);
          // lw v0, 0(s0): a null head leaves v0 = 0, not the 0x08BDD7B8 result
        slot += 0x1Cu;
        if (head != 0u) gt_libc_free(game, head);
        if (cursor == last) return;
    }
}

GT_FUNCTION(0x08BDD878u, func_08BDD878, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 cursor = a0;
        const u32 last = a1;
        while (cursor != last) {
            func_08BDD7D8(game, word(game, cursor + 4u), word(game, cursor + 8u));
            const u32 member = word(game, cursor + 4u);
            cursor += 0x10u;
            if (member != 0u) gt_libc_free(game, member);
        }
    }
}

// 0x08BDD8D8: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDD8D8u, func_08BDD8D8, Word, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = u8_at(game, src);
            put8(game, dst, first);
            const u32 second = u8_at(game, src + 1u);
            put8(game, dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    return dst;
}

// 0x08BDD910: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDD910u, func_08BDD910, Word, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = u8_at(game, src);
            put8(game, dst, first);
            const u32 second = u8_at(game, src + 1u);
            put8(game, dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
    return dst;
}

// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BDD978u, func_08BDD978, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        if (dst != 0u) {
            put8(game, dst, u8_at(game, src));
            put8(game, dst + 1u, u8_at(game, src + 1u));
        }
        src += 2u;
        dst += 2u;
    }
}

// Copies bytes in pairs from [a0, a1) to a2, advancing the destination even when a2 is null; v0 = the end destination.
GT_FUNCTION(0x08BDD9DCu, func_08BDD9DC, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        if (dst != 0u) {
            put8(game, dst, u8_at(game, src));
            put8(game, dst + 1u, u8_at(game, src + 1u));
        }
        src += 2u;
        dst += 2u;
    }
}

GT_FUNCTION(0x08BDDA10u, func_08BDDA10, Void, (Game &game, u32 dest, u32 end, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    while (dest != end) {
        answer = u8_at(game, source);
        put8(game, dest, answer);
        kept_v1 = u8_at(game, source + 1u);
        put8(game, dest + 1u, kept_v1);
        dest += 2u;
    }
}

// 0x08BDDA3C: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDDA3Cu, func_08BDDA3C, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = u8_at(game, src);
            put8(game, dst, first);
            const u32 second = u8_at(game, src + 1u);
            put8(game, dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
}

GT_FUNCTION(0x08BDDA74u, func_08BDDA74, Void, (Game &game, u32 dest, u32 end, u32 source)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    while (dest != end) {
        answer = u8_at(game, source);
        put8(game, dest, answer);
        kept_v1 = u8_at(game, source + 1u);
        put8(game, dest + 1u, kept_v1);
        dest += 2u;
    }
}

// 0x08BDDAA0: copies 2-byte pairs from [a0, a1) to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08BDDAA0u, func_08BDDAA0, Void, (Game &game, u32 src, u32 end, u32 dst)) {
    while (src != end) {
        const u32 next = src + 2u;
        if (dst != 0u) {
            const u32 first = u8_at(game, src);
            put8(game, dst, first);
            const u32 second = u8_at(game, src + 1u);
            put8(game, dst + 1u, second);
        }
        src = next;
        dst += 2u;
    }
}

// func_08BDF434(vector, position, count, value): the libstdc++ vector::insert(position, count, value) for 0x1C-byte
// elements {word +0, halfword vector +4..+0xC, halfword vector +0x10..+0x18}. Nothing for count 0. The value is first copied
// to a frame element (frame +0x10; each halfword vector gets a block from func_08B35DA0 and func_08BDD8D8 / func_08BDD910
// copy into it). With room: when more than `count` elements follow the position the last `count` move up (func_08BDE70C),
// the middle ones are assigned backwards (word, then func_08BDDFDC and func_08BDEC3C on the two vectors) and func_08BDEDEC
// fills; otherwise func_08BDE5B0 fills the overflow, func_08BDE44C moves the tail and func_08BDEDEC fills the rest. Without
// room a block of size + max(size, count) elements (func_08B5ADDC(0x08CA1ABC) beyond 0x09249249) takes the prefix
// (func_08BDE18C), the new elements (func_08BDE2F0) and the suffix (func_08BDE18C); the old range is destroyed
// (func_08BDD7D8), freed (func_08B35254) and begin / end / capacity updated. The frame element's vectors are destroyed
// (func_08BDD7C8 / func_08BDD7B8) and freed at the end of the room paths.
GT_FUNCTION(0x08BDF434u, func_08BDF434, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x60u);
    put(game, frame.at(0x30u), count);
    if (count == 0u) return;
    constexpr u32 kInverse = 0xB6DB6DB7u;
    const u32 end_in = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end_in) >> 2) * kInverse;
    if (!(room < count)) {
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x10u), word(game, value));
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        const u32 half_count = static_cast<u32>(signed_of(word(game, value + 8u) - word(game, value + 4u)) >> 1);
        u32 bytes = 0u;
        u32 block = 0u;
        if (half_count != 0u) {
            bytes = half_count << 1;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, frame.at(0x14u), block);
        put(game, frame.at(0x18u), block);
        put(game, frame.at(0x1Cu), block + bytes);
        const u32 copied = func_08BDD8D8(game, word(game, value + 4u), word(game, value + 8u), block);
        put(game, frame.at(0x20u), 0u);
        put(game, frame.at(0x18u), copied);
        put(game, frame.at(0x24u), 0u);
        put(game, frame.at(0x28u), 0u);
        const u32 second_count = static_cast<u32>(signed_of(word(game, value + 0x14u) - word(game, value + 0x10u)) >> 1);
        u32 second_bytes = 0u;
        u32 second_block = 0u;
        if (second_count != 0u) {
            second_bytes = second_count << 1;
            second_block = static_cast<u32>(gt_libc_malloc(game, second_bytes));
        }
        put(game, frame.at(0x28u), second_block + second_bytes);
        put(game, frame.at(0x20u), second_block);
        put(game, frame.at(0x24u), second_block);
        const u32 second_copied =
            func_08BDD910(game, word(game, value + 0x10u), word(game, value + 0x14u), second_block);
        const u32 end = word(game, vector + 4u);
        const u32 after_raw = static_cast<u32>(signed_of(end - position) >> 2);
        put(game, frame.at(0x24u), second_copied);
        const u32 after = after_raw * kInverse;
        const u32 temp = frame.at(0x10u);
        if (count < after) {
            func_08BDE70C(game, end - count * 0x1Cu, end, end);
            const u32 moved_bytes = count * 0x1Cu;
            const u32 source_end = end - moved_bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 2) * kInverse;
            put(game, vector + 4u, word(game, vector + 4u) + moved_bytes);
            if (signed_of(middle) > 0) {
                u32 source = source_end - 0x1Cu;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    const u32 moved = word(game, source);
                    destination -= 0x1Cu;
                    put(game, destination, moved);
                    func_08BDDFDC(game, destination + 4u, source + 4u);
                    func_08BDEC3C(game, destination + 0x10u, source + 0x10u);
                    source -= 0x1Cu;
                }
            }
              // 0x08BDF638
            func_08BDEDEC(game, position, position + moved_bytes, temp);
        } else {
            func_08BDE5B0(game, end, count - after, temp);
            const u32 new_end = word(game, vector + 4u) + (count - after) * 0x1Cu;
            put(game, vector + 4u, new_end);
            func_08BDE44C(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (after_raw << 2));
              // 0x08BDF6AC
            func_08BDEDEC(game, position, end, temp);
        }
        func_08BDD7C8(game, word(game, frame.at(0x20u)), word(game, frame.at(0x24u)));
        if (word(game, frame.at(0x20u)) != 0u) gt_libc_free(game, word(game, frame.at(0x20u)));
        func_08BDD7B8(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
        if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
        return;
    }
    const u32 begin_in = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end_in - begin_in) >> 2) * kInverse;
    put(game, frame.at(0xCu), size);
    if (0x09249249u - size < count) func_08B5ADDC(game, 0x08CA1ABCu);
    const u32 larger = size < count ? count : size;
    const u32 total = size + larger;
    u32 bytes = 0xFFFFFFFCu;
    u32 block = 0u;
    u32 begin = begin_in;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total * 0x1Cu;
    }
    if (total < size || total != 0u) {
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
        begin = word(game, vector);
    }
    const u32 front = func_08BDE18C(game, begin, position, block);
    func_08BDE2F0(game, front, word(game, frame.at(0x30u)), value);
    const u32 back =
        func_08BDE18C(game, position, word(game, vector + 4u), front + word(game, frame.at(0x30u)) * 0x1Cu);
    func_08BDD7D8(game, word(game, vector), word(game, vector + 4u));
    if (word(game, vector) != 0u) gt_libc_free(game, word(game, vector));
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

GT_FUNCTION(0x08BDF848u, func_08BDF848, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x30u);
    if (other == self) {
        return;
    }
    const s32 magic = static_cast<s32>((0xB6DBu << 16) | 0x6DB7u);  // `lui` and `ori` into different registers
    const u32 capacity_count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(word(game, self + 8u) - word(game, self))) >> 2))) * static_cast<s64>(magic));
    const u32 other_count = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(word(game, other + 4u) - word(game, other))) >> 2))) * static_cast<s64>(magic));
    if (capacity_count < other_count) {
        // Not enough room: construct the whole source in a fresh buffer and destroy the old one.
        const u32 other_begin = word(game, other);
        const u32 other_end = word(game, other + 4u);
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (other_count != 0u) {
            bytes = (other_end - other_begin) & ~3u;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        func_08BDEAD8(game, other_begin, other_end, buffer);
        func_08BDD7D8(game, word(game, self), word(game, self + 4u));
        const u32 old = word(game, self);  // read again: the destroy call may have written it
        if (old != 0u) gt_libc_free(game, old);
        put(game, self + 8u, buffer + bytes);
        put(game, self, buffer);
        put(game, self + 4u, word(game, self) + bytes);
        return;
    }
    // In place: the elements the two vectors share are copy-assigned from the source's start.
    const u32 in_use = static_cast<u32>(static_cast<s64>((static_cast<s32>((static_cast<s32>(word(game, self + 4u) - word(game, self))) >> 2))) * static_cast<s64>(magic));
    u32 target = word(game, self);
    const u32 shared = in_use < other_count ? in_use : other_count;
    u32 source = word(game, other);
    for (s32 copied = 0; copied < static_cast<s32>(shared); ++copied) {
        {
            // The first word is stored before the calls (the asm's `jal` delay slot), then the two sub-objects are copied.
            put(game, target, word(game, source));
            func_08BDDFDC(game, target + 4u, source + 4u);
            func_08BDEC3C(game, target + 0x10u, source + 0x10u);
        }
        source += 0x1Cu;
        target += 0x1Cu;
    }
    if (in_use < other_count) {
        // The source has more elements: construct its remainder after the ones just assigned.
        const u32 destination = word(game, other) + ((word(game, self + 4u) - word(game, self)) & ~3u);
        func_08BDEAD8(game, destination, word(game, other + 4u), word(game, self + 4u));
    } else {
        // The source is not longer: destroy whatever the destination held beyond it.
        func_08BDDCC8(game, target, word(game, self + 4u));
    }
    put(game, self + 4u, word(game, self) + 0x1Cu * other_count);
}

// 0x08BDFA4C (a0 = a vector with the end pointer at +4, a1 = destination, a2 = source; elements of 0x10 bytes): erase-shaped move:
// each element's half at +0 is copied and its +4 part with 0x08BDF848; 0x08BDDC68(dest end, vector end, frame) closes the range
// and the end pointer drops by the moved span rounded to 0x10; v0 = the destination.
GT_FUNCTION(0x08BDFA4Cu, func_08BDFA4C, Void, (Game &game, u32 vector, u32 destination, u32 source)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(word(game, vector + 4u) - source) >> 4;
    u32 to = destination;
    u32 from = source;
    if (count > 0) {
        for (s32 index = 0; index != count;) {
            put16(game, to, u16_at(game, from));
            func_08BDF848(game, to + 4u, from + 4u);
            ++index;
            from += 0x10u;
            to += 0x10u;
        }
    }
    func_08BDDC68(game, to, word(game, vector + 4u));
    const u32 span = (source - destination) & (~0u << 4);
    put(game, vector + 4u, word(game, vector + 4u) - span);
}

//REG HOT116(0x08BDC338u, func_08BDC338, Word);
// func_08BDFB84(vector, position, count, value): the libstdc++ vector<16-byte element>::insert(position, count, value) for an
// element {halfword +0, inner vector of 28-byte records at +4 (begin, end, capacity)}. Nothing when count == 0. The value is
// first copied to a frame element (halfword at frame +0x10, inner vector at +0x14 duplicated by func_08B35DA0 /
// func_08BDEAD8). With room: the elements after the position move up by count (func_08BDEF64 for the tail, then halfword copy
// + func_08BDF848 inner-vector assignment backwards) or, when fewer follow, func_08BDF33C / func_08BDF244; func_08BDFB18 fills;
// the frame copy is destroyed (func_08BDD7D8) and freed (func_08B35254). Full: size + max(size, count) elements (maximum
// 0x0FFFFFFF, func_08B5ADDC(0x08CA1ABC) beyond; func_08B35DA0 allocates), func_08BDF054 / func_08BDF14C / func_08BDF054 build the
// new range, func_08BDD878 destroys the old one, func_08B35254 frees it and begin / end / capacity are updated.
GT_FUNCTION(0x08BDFB84u, func_08BDFB84, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    u32 answer = 0u;
    Frame frame(game, 0x50u);
    put(game, frame.at(0x20u), count);
    if (count == 0u) return;
    const u32 free_elements = static_cast<u32>(signed_of(word(game, vector + 8u) - word(game, vector + 4u)) >> 4);
    if (!(free_elements < count)) {
        const u32 inner = value + 4u;
        const u32 inner_begin = word(game, value + 4u);
        const u32 inner_end = word(game, inner + 4u);
        const u32 words = static_cast<u32>(signed_of(inner_end - inner_begin) >> 2);
        const u32 records = words * 0xB6DB6DB7u;
        put16(game, frame.at(0x10u), u16_at(game, value));
        put(game, frame.at(0x14u), 0u);
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        u32 bytes = 0u;
        u32 block = 0u;
        if (records != 0u) {
            bytes = words << 2;
            block = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, frame.at(0x1Cu), block + bytes);
        put(game, frame.at(0x14u), block);
        put(game, frame.at(0x18u), block);
        const u32 copied = func_08BDEAD8(game, word(game, inner), word(game, inner + 4u), block);
        put(game, frame.at(0x18u), copied);
        const u32 end = word(game, vector + 4u);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 4);
        const u32 element = frame.at(0x10u);
        if (count < after) {
            func_08BDEF64(game, end - (count << 4), end, end);
            const u32 shift = count << 4;
            const u32 middle_end = end - shift;
            put(game, vector + 4u, word(game, vector + 4u) + shift);
            const s32 middle = signed_of(middle_end - position) >> 4;
            u32 source = middle_end - 0x10u;
            u32 destination = end - 0x10u;
              // 0x08BDFC9C: the new end is still in v0 when nothing moves
            for (s32 index = 0; index < middle; ++index) {
                answer = u16_at(game, source);
                put16(game, destination, answer);
                func_08BDF848(game, destination + 4u, source + 4u);
                source -= 0x10u;
                destination -= 0x10u;
            }
            func_08BDFB18(game, position, position + (count << 4), element);
        } else {
            func_08BDF33C(game, end, count - after, element);
            const u32 new_end = word(game, vector + 4u) + ((count - after) << 4);
            put(game, vector + 4u, new_end);
            func_08BDF244(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (after << 4));
              // 0x08BDFD54
            func_08BDFB18(game, position, end, element);
        }
        func_08BDD7D8(game, word(game, frame.at(0x14u)), word(game, frame.at(0x18u)));
        if (word(game, frame.at(0x14u)) != 0u) gt_libc_free(game, word(game, frame.at(0x14u)));
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(word(game, vector + 4u) - begin) >> 4);
    put(game, frame.at(0xCu), size);
    if (0x0FFFFFFFu - size < count) func_08B5ADDC(game, 0x08CA1ABCu);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 block = 0u;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) {
        bytes = 0u;
        if (total != 0u) bytes = total << 4;
    }
    if (total < size || total != 0u) block = static_cast<u32>(gt_libc_malloc(game, bytes));
    const u32 front = func_08BDF054(game, word(game, vector), position, block);
    func_08BDF14C(game, front, count, value);
    const u32 back = func_08BDF054(game, position, word(game, vector + 4u), front + (count << 4));
    func_08BDD878(game, word(game, vector), word(game, vector + 4u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) gt_libc_free(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

GT_FUNCTION(0x08BDFEB4u, func_08BDFEB4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6780u);
    return 0x08CC6780u;
}

GT_FUNCTION(0x08BDFEC4u, func_08BDFEC4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6780u);
    func_08B64654(game, self);
}

// func_08BABA0C with other constants:
GT_FUNCTION(0x08BDFED4u, func_08BDFED4, Void, (Game &game, u32, u32 object)) {
    {
        Frame frame(game, 0x10u);
        if (object == 0u) return;
        func_08929978(game);
    }
    func_08B64654(game, object);
}

GT_FUNCTION(0x08BDFF90u, func_08BDFF90, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6780u);
    return 0x08CC6780u;
}

GT_FUNCTION(0x08BDFFA0u, func_08BDFFA0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6780u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDFFB0u, func_08BDFFB0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6828u);
    return 0x08CC6828u;
}

GT_FUNCTION(0x08BDFFC0u, func_08BDFFC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6828u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BDFFD0u, func_08BDFFD0, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B5C094(game, object);
    gt_libc_free(game, object);
}

} // namespace gt::game
