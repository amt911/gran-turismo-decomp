// Functions from 08BE4000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08BE4008 (a0 = object): empties the two node lists at +4 and +8 — each walked through 0x08B64654 for as long as the
// node's word at +8 is non-zero — then hands +0xC to 0x08B3457C (a tail call). The `beql` at 08BE4030 runs its delay
// slot (`a0 = word(self+8)`) only when it is taken, so the word is not read on the walk path.
GT_FUNCTION(0x08BE4008u, func_08BE4008, Void, (Game &game, u32 self)) {
    const u32 inner = self + 0xCu;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, inner);
    u32 node = word(game, self + 4u);
    if (node == 0u) {
        node = word(game, self + 8u);
    } else {
        for (;;) {
            const u32 next = word(game, node + 8u);
            func_08B64654(game, node);
            node = next;
            if (next == 0u) break;
        }
        node = word(game, self + 8u);
    }
    put(game, self + 4u, 0u);
    if (node != 0u) {
        for (;;) {
            const u32 next = word(game, node + 8u);
            func_08B64654(game, node);
            node = next;
            if (next == 0u) break;
        }
    }
    put(game, self + 8u, 0u);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, inner);
}

GT_FUNCTION(0x08BE4084u, func_08BE4084, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08BE4008(game, self);
    }
    return func_08B28DC4(game, self + 12u);
}

GT_FUNCTION(0x08BE41B0u, func_08BE41B0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6928u);
    {
        Frame frame(game, 0x10u);
        func_08BAEF88(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BE41E4u, func_08BE41E4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6928u);
    return func_08BAEF88(game, self);
}

GT_FUNCTION(0x08BE41F4u, func_08BE41F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6940u);
    {
        Frame frame(game, 0x10u);
        func_08BAEF88(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BE4228u, func_08BE4228, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6940u);
    return func_08BAEF88(game, self);
}

GT_FUNCTION(0x08BE4238u, func_08BE4238, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6958u);
    {
        Frame frame(game, 0x10u);
        func_08BAEF88(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BE426Cu, func_08BE426C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6958u);
    return func_08BAEF88(game, self);
}

GT_FUNCTION(0x08BE427Cu, func_08BE427C, Void, (Game &game, u32 sentinel)) {
    constexpr u32 kEmptyText = 0x08D75298u;
    Frame frame(game, 0x60u);

    u32 node = word(game, sentinel);
    if (node == sentinel) return;
    for (;;) {
        const u32 next = word(game, node);

        // Destroy the node's elements.
        u32 element = word(game, node + 0x18u);
        u32 previous = 0u;
        while (element != 0u) {
            const u32 following = word(game, element + 4u);
            put(game, frame.at(4u), element);
            put(game, frame.at(8u), previous);
            (void)func_08BBD1B8(game, node + 0x18u, frame.at(4u));
            call_pointer(game, word(game, word(game, element) + 4u), {element});
            previous = element;
            element = following;
        }
        // Drop the owner's use count; the last user makes the owner run its virtual slot 0xC.
        const u32 owner = word(game, node + 0x10u);
        if (owner != 0u) {
            const u32 before = word(game, owner + 8u);
            put(game, owner + 8u, before - 1u);
            // a1 still holds the use count the ll read (1) when the owner's virtual runs.
            if (before == 1u) (void)call_pointer(game, word(game, word(game, owner) + 0xCu), {owner, before});
        }
        const u32 text = word(game, node + 8u);
        const u32 rep = text - 0xCu;
        if (rep != kEmptyText) {
            const s32 count = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
            if (count <= 0) (void)func_08B93554(game, rep);
        }
        (void)gt_libc_free(game, node);
        if (next == sentinel) return;
        node = next;
    }
}

// func_08BE43B0(dest, src): dest = src (two words); the second is a counted object whose count (+4) is incremented; v0 = that word, or 1 after the
// increment.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null counted object (nothing incremented, v0 = 0).
GT_FUNCTION(0x08BE43B0u, func_08BE43B0, Void, (Game &game, u32 to, u32 from)) {
    put(game, to, word(game, from));
    const u32 counted = word(game, from + 4u);
    put(game, to + 4u, counted);
    if (counted == 0u) return;
    put(game, counted + 4u, word(game, counted + 4u) + 1u);
}

// func_08BE4458(this): nothing when this[3] is null; else func_08962A20(child), then operator delete (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (returns with v0 untouched).
GT_FUNCTION(0x08BE4458u, func_08BE4458, Void, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08962A20(game, child);
    }
    func_08B64654(game, child);
}

GT_FUNCTION(0x08BE4C0Cu, func_08BE4C0C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4C18u, func_08BE4C18, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4C20u, func_08BE4C20, Void, (Game &)) {
}

GT_FUNCTION(0x08BE4C28u, func_08BE4C28, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08965418(game);
    return value;
}

GT_FUNCTION(0x08BE4C44u, func_08BE4C44, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4C50u, func_08BE4C50, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4C58u, func_08BE4C58, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A1170C(game);
    return value;
}

GT_FUNCTION(0x08BE4C74u, func_08BE4C74, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BE4C7Cu, func_08BE4C7C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4C88u, func_08BE4C88, Word, (Game &)) {
    return 28u;
}

// Calls the function pointer at +0x14 with (a1, 0, 0).
GT_FUNCTION(0x08BE4C90u, func_08BE4C90, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 method = word(game, a0 + 0x14u);
    return call_address(game, method, {a1, 0u, 0u}).v0;
}

GT_FUNCTION(0x08BE4CA4u, func_08BE4CA4, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4CB0u, func_08BE4CB0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08BE4CB8u, func_08BE4CB8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4CC4u, func_08BE4CC4, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08BE4CCCu, func_08BE4CCC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0E844(game);
    return value;
}

GT_FUNCTION(0x08BE4CE8u, func_08BE4CE8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4CF4u, func_08BE4CF4, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4CFCu, func_08BE4CFC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0C918(game);
    return value;
}

GT_FUNCTION(0x08BE4D18u, func_08BE4D18, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4D24u, func_08BE4D24, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4D2Cu, func_08BE4D2C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0C4BC(game);
    return value;
}

GT_FUNCTION(0x08BE4D48u, func_08BE4D48, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4D54u, func_08BE4D54, Word, (Game &)) {
    return 52u;
}

GT_FUNCTION(0x08BE4D5Cu, func_08BE4D5C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0C060(game);
    return value;
}

GT_FUNCTION(0x08BE4D78u, func_08BE4D78, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4D84u, func_08BE4D84, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4D8Cu, func_08BE4D8C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A0B9B8(game);
    return value;
}

GT_FUNCTION(0x08BE4DA8u, func_08BE4DA8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4DB4u, func_08BE4DB4, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE4DBCu, func_08BE4DBC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A04BD0(game);
    return value;
}

GT_FUNCTION(0x08BE4DD8u, func_08BE4DD8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4DE4u, func_08BE4DE4, Word, (Game &)) {
    return 156u;
}

GT_FUNCTION(0x08BE4DECu, func_08BE4DEC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE4DF4u, func_08BE4DF4, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 152u);
}

GT_FUNCTION(0x08BE4DFCu, func_08BE4DFC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_089B8DA0(game, a0 + 0x78u, a1, a2, a3);
}

GT_FUNCTION(0x08BE4E04u, func_08BE4E04, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B8BB4(game, a0 + 0x78u, a1, a2);
}

GT_FUNCTION(0x08BE4E0Cu, func_08BE4E0C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B8EDC(game, a0 + 0x78u, a1, a2);
}

GT_FUNCTION(0x08BE4E14u, func_08BE4E14, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_089B8E5C(game, a0 + 0x78u, a1, a2, a3);
}

GT_FUNCTION(0x08BE4E1Cu, func_08BE4E1C, Void, (Game &game, u32 a0, u32 a1)) {
    func_089B8C18(game, a0 + 0x78u, a1);
}

GT_FUNCTION(0x08BE4E24u, func_08BE4E24, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FF128(game);
    return value;
}

GT_FUNCTION(0x08BE4E40u, func_08BE4E40, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4E4Cu, func_08BE4E4C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4E54u, func_08BE4E54, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FEDFC(game);
    return value;
}

GT_FUNCTION(0x08BE4E70u, func_08BE4E70, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4E7Cu, func_08BE4E7C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4E84u, func_08BE4E84, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FDF80(game);
    return value;
}

GT_FUNCTION(0x08BE4EA0u, func_08BE4EA0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4EACu, func_08BE4EAC, Word, (Game &)) {
    return 108u;
}

GT_FUNCTION(0x08BE4EB4u, func_08BE4EB4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FC8BC(game);
    return value;
}

GT_FUNCTION(0x08BE4ED0u, func_08BE4ED0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4EDCu, func_08BE4EDC, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08BE4EE4u, func_08BE4EE4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FB8D4(game);
    return value;
}

GT_FUNCTION(0x08BE4F00u, func_08BE4F00, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4F0Cu, func_08BE4F0C, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE4F14u, func_08BE4F14, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F7860(game);
    return value;
}

GT_FUNCTION(0x08BE4F30u, func_08BE4F30, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4F3Cu, func_08BE4F3C, Word, (Game &)) {
    return 160u;
}

// func_08835150 with other constants:
GT_FUNCTION(0x08BE4F44u, func_08BE4F44, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x98u) ^ 0x1u;
}

GT_FUNCTION(0x08BE4F50u, func_08BE4F50, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F60E4(game);
    return value;
}

GT_FUNCTION(0x08BE4F6Cu, func_08BE4F6C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4F78u, func_08BE4F78, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4F80u, func_08BE4F80, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F5A90(game);
    return value;
}

GT_FUNCTION(0x08BE4F9Cu, func_08BE4F9C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4FA8u, func_08BE4FA8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE4FB0u, func_08BE4FB0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F543C(game);
    return value;
}

GT_FUNCTION(0x08BE4FCCu, func_08BE4FCC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE4FD8u, func_08BE4FD8, Word, (Game &)) {
    return 640u;
}

GT_FUNCTION(0x08BE4FE0u, func_08BE4FE0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089F16E8(game);
    return value;
}

GT_FUNCTION(0x08BE4FFCu, func_08BE4FFC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5008u, func_08BE5008, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE5010u, func_08BE5010, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089FE414(game);
    return value;
}

GT_FUNCTION(0x08BE502Cu, func_08BE502C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5038u, func_08BE5038, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE5040u, func_08BE5040, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089ED4C0(game);
    return value;
}

GT_FUNCTION(0x08BE505Cu, func_08BE505C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5068u, func_08BE5068, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE5070u, func_08BE5070, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08993234(game);
    return value;
}

GT_FUNCTION(0x08BE508Cu, func_08BE508C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5098u, func_08BE5098, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE50A0u, func_08BE50A0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089ECF9C(game);
    return value;
}

GT_FUNCTION(0x08BE50BCu, func_08BE50BC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE50C8u, func_08BE50C8, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x08BE50D0u, func_08BE50D0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08994488(game);
    return value;
}

GT_FUNCTION(0x08BE50ECu, func_08BE50EC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE50F8u, func_08BE50F8, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08BE5100u, func_08BE5100, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0899A8EC(game);
    return value;
}

GT_FUNCTION(0x08BE511Cu, func_08BE511C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5128u, func_08BE5128, Word, (Game &)) {
    return 496u;
}

GT_FUNCTION(0x08BE5130u, func_08BE5130, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE5138u, func_08BE5138, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089E4D18(game);
    return value;
}

GT_FUNCTION(0x08BE5154u, func_08BE5154, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5160u, func_08BE5160, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08BE5168u, func_08BE5168, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089D5B30(game);
    return value;
}

GT_FUNCTION(0x08BE5184u, func_08BE5184, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5190u, func_08BE5190, Word, (Game &)) {
    return 64u;
}

GT_FUNCTION(0x08BE5198u, func_08BE5198, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089D5458(game);
    return value;
}

GT_FUNCTION(0x08BE51B4u, func_08BE51B4, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE51C0u, func_08BE51C0, Word, (Game &)) {
    return 60u;
}

GT_FUNCTION(0x08BE51C8u, func_08BE51C8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089D4FF8(game);
    return value;
}

GT_FUNCTION(0x08BE51E4u, func_08BE51E4, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE51F0u, func_08BE51F0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE51F8u, func_08BE51F8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089D4CA0(game);
    return value;
}

GT_FUNCTION(0x08BE5214u, func_08BE5214, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5220u, func_08BE5220, Word, (Game &)) {
    return 304u;
}

GT_FUNCTION(0x08BE5228u, func_08BE5228, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08994F90(game);
    return value;
}

GT_FUNCTION(0x08BE5244u, func_08BE5244, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5250u, func_08BE5250, Word, (Game &)) {
    return 464u;
}

GT_FUNCTION(0x08BE5258u, func_08BE5258, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE5260u, func_08BE5260, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089CC898(game);
    return value;
}

GT_FUNCTION(0x08BE527Cu, func_08BE527C, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5288u, func_08BE5288, Word, (Game &)) {
    return 368u;
}

GT_FUNCTION(0x08BE5290u, func_08BE5290, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089CA6C0(game);
    return value;
}

GT_FUNCTION(0x08BE52ACu, func_08BE52AC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE52B8u, func_08BE52B8, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE52C0u, func_08BE52C0, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089C35F0(game);
    return value;
}

GT_FUNCTION(0x08BE52DCu, func_08BE52DC, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE52E8u, func_08BE52E8, Word, (Game &)) {
    return 224u;
}

GT_FUNCTION(0x08BE52F0u, func_08BE52F0, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0xC8u) ^ 0x1u;
}

GT_FUNCTION(0x08BE52FCu, func_08BE52FC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089C16E8(game);
    return value;
}

GT_FUNCTION(0x08BE5318u, func_08BE5318, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5324u, func_08BE5324, Word, (Game &)) {
    return 736u;
}

GT_FUNCTION(0x08BE532Cu, func_08BE532C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089BE7F0(game);
    return value;
}

GT_FUNCTION(0x08BE5348u, func_08BE5348, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5354u, func_08BE5354, Word, (Game &)) {
    return 128u;
}

GT_FUNCTION(0x08BE535Cu, func_08BE535C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_089B8DA0(game, a0 + 0x64u, a1, a2, a3);
}

GT_FUNCTION(0x08BE5364u, func_08BE5364, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B8BB4(game, a0 + 0x64u, a1, a2);
}

GT_FUNCTION(0x08BE536Cu, func_08BE536C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B8EDC(game, a0 + 0x64u, a1, a2);
}

GT_FUNCTION(0x08BE5374u, func_08BE5374, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_089B8E5C(game, a0 + 0x64u, a1, a2, a3);
}

GT_FUNCTION(0x08BE537Cu, func_08BE537C, Void, (Game &game, u32 a0, u32 a1)) {
    func_089B8C18(game, a0 + 0x64u, a1);
}

GT_FUNCTION(0x08BE5384u, func_08BE5384, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B92A4(game);
    return value;
}

GT_FUNCTION(0x08BE53A0u, func_08BE53A0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE53ACu, func_08BE53AC, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE53B4u, func_08BE53B4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08976CD0(game);
    return value;
}

GT_FUNCTION(0x08BE53D0u, func_08BE53D0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE53DCu, func_08BE53DC, Word, (Game &)) {
    return 384u;
}

GT_FUNCTION(0x08BE53E4u, func_08BE53E4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B57E4(game);
    return value;
}

GT_FUNCTION(0x08BE5400u, func_08BE5400, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE540Cu, func_08BE540C, Word, (Game &)) {
    return 160u;
}

GT_FUNCTION(0x08BE5414u, func_08BE5414, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B4FC4(game);
    return value;
}

GT_FUNCTION(0x08BE5430u, func_08BE5430, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE543Cu, func_08BE543C, Word, (Game &)) {
    return 216u;
}

GT_FUNCTION(0x08BE5444u, func_08BE5444, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A38A2C(game);
    return value;
}

GT_FUNCTION(0x08BE5460u, func_08BE5460, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE546Cu, func_08BE546C, Word, (Game &)) {
    return 576u;
}

GT_FUNCTION(0x08BE5474u, func_08BE5474, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089B47F4(game);
    return value;
}

GT_FUNCTION(0x08BE5490u, func_08BE5490, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE549Cu, func_08BE549C, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE54A4u, func_08BE54A4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089A06CC(game);
    return value;
}

GT_FUNCTION(0x08BE54C0u, func_08BE54C0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE54CCu, func_08BE54CC, Word, (Game &)) {
    return 368u;
}

GT_FUNCTION(0x08BE54D4u, func_08BE54D4, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0899D000(game);
    return value;
}

GT_FUNCTION(0x08BE54F0u, func_08BE54F0, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE54FCu, func_08BE54FC, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08BE5504u, func_08BE5504, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE550Cu, func_08BE550C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A5CF74(game);
    return value;
}

GT_FUNCTION(0x08BE5528u, func_08BE5528, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5534u, func_08BE5534, Word, (Game &)) {
    return 92u;
}

GT_FUNCTION(0x08BE553Cu, func_08BE553C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A61578(game);
    return value;
}

GT_FUNCTION(0x08BE5558u, func_08BE5558, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5564u, func_08BE5564, Word, (Game &)) {
    return 72u;
}

GT_FUNCTION(0x08BE556Cu, func_08BE556C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0899B8AC(game);
    return value;
}

GT_FUNCTION(0x08BE5588u, func_08BE5588, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5594u, func_08BE5594, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE559Cu, func_08BE559C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08999674(game);
    return value;
}

GT_FUNCTION(0x08BE55B8u, func_08BE55B8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE55C4u, func_08BE55C4, Word, (Game &)) {
    return 400u;
}

GT_FUNCTION(0x08BE55CCu, func_08BE55CC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08995C6C(game);
    return value;
}

GT_FUNCTION(0x08BE55E8u, func_08BE55E8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE55F4u, func_08BE55F4, Word, (Game &)) {
    return 320u;
}

GT_FUNCTION(0x08BE55FCu, func_08BE55FC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089922DC(game);
    return value;
}

GT_FUNCTION(0x08BE5618u, func_08BE5618, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5624u, func_08BE5624, Word, (Game &)) {
    return 164u;
}

GT_FUNCTION(0x08BE562Cu, func_08BE562C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08991ACC(game);
    return value;
}

GT_FUNCTION(0x08BE5648u, func_08BE5648, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5654u, func_08BE5654, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE565Cu, func_08BE565C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A11E30(game);
    return value;
}

GT_FUNCTION(0x08BE5678u, func_08BE5678, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5684u, func_08BE5684, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BE568Cu, func_08BE568C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089915F0(game);
    return value;
}

GT_FUNCTION(0x08BE56A8u, func_08BE56A8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE56B4u, func_08BE56B4, Word, (Game &)) {
    return 332u;
}

GT_FUNCTION(0x08BE56BCu, func_08BE56BC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A398B0(game);
    return value;
}

GT_FUNCTION(0x08BE56D8u, func_08BE56D8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE56E4u, func_08BE56E4, Word, (Game &)) {
    return 1232u;
}

GT_FUNCTION(0x08BE56ECu, func_08BE56EC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0898D810(game);
    return value;
}

GT_FUNCTION(0x08BE5708u, func_08BE5708, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5714u, func_08BE5714, Word, (Game &)) {
    return 576u;
}

GT_FUNCTION(0x08BE5760u, func_08BE5760, Float, (Game &game, u32 self)) {
    return float_at(game, self + 268u);
}

// func_08B88710 with other constants:
GT_FUNCTION(0x08BE5768u, func_08BE5768, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x100u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0xCu, f0);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BE577Cu, func_08BE577C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_0897E284(game);
    return value;
}

GT_FUNCTION(0x08BE5798u, func_08BE5798, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE57A4u, func_08BE57A4, Word, (Game &)) {
    return 336u;
}

GT_FUNCTION(0x08BE57ACu, func_08BE57AC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089767AC(game);
    return value;
}

GT_FUNCTION(0x08BE57C8u, func_08BE57C8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE57D4u, func_08BE57D4, Word, (Game &)) {
    return 184u;
}

GT_FUNCTION(0x08BE57DCu, func_08BE57DC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089742A4(game);
    return value;
}

GT_FUNCTION(0x08BE57F8u, func_08BE57F8, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5804u, func_08BE5804, Word, (Game &)) {
    return 608u;
}

GT_FUNCTION(0x08BE580Cu, func_08BE580C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089C40F4(game);
    return value;
}

GT_FUNCTION(0x08BE5828u, func_08BE5828, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5834u, func_08BE5834, Word, (Game &)) {
    return 1232u;
}

GT_FUNCTION(0x08BE583Cu, func_08BE583C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_089C4100(game);
    return value;
}

GT_FUNCTION(0x08BE5858u, func_08BE5858, Word, (Game &)) {
    return 0x08C8B5B4u;
}

GT_FUNCTION(0x08BE5864u, func_08BE5864, Word, (Game &)) {
    return 124u;
}

GT_FUNCTION(0x08BE586Cu, func_08BE586C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A8BF84(game);
    return value;
}

GT_FUNCTION(0x08BE5888u, func_08BE5888, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x20u;
}

GT_FUNCTION(0x08BE58B0u, func_08BE58B0, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + (a1 << 6);
}

// func_08BE58F0 / func_08BE5988 / func_08BE59D4(first, last): the virtual call vtable[0](element) on each element of [first, last), strides 0x30 / 0x40 / 0x60.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): every range the routes pass is empty (returns at once, v0 untouched): the loop (vtable[0](element) with the vtable loaded in
// the branch-likely's delay slot, the element advancing by the stride, back while it differs from last) is checked against the asm only.
GT_FUNCTION(0x08BE58F0u, func_08BE58F0, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 0x30u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE593Cu, func_08BE593C, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 40u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5988u, func_08BE5988, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 0x40u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE59D4u, func_08BE59D4, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 0x60u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5A50u, func_08BE5A50, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + (a1 << 6);
}

// 0x08BE5A78 (a0 = a vector {begin, end, ...}, a1 = the destination, a2 = the source): removes the elements of 0x30 bytes
// between the source and the destination — the count is ((end - source) >> 4) * 0xAAAAAAAB (the low word of the product,
// exact because the distance is a multiple of 0x30) — moves them up with a word-by-word copy of offsets 4..0x2C, calls
// 0x08BE58F0(destination advanced by 0x30 per element, old end, frame) and lowers the vector's end by
// (source - destination) with its low 4 bits cleared. v0 = the destination.
GT_FUNCTION(0x08BE5A78u, func_08BE5A78, Void, (Game &game, u32 vector, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 words = static_cast<u32>(static_cast<s32>(word(game, vector + 4u) - source) >> 4);
    const u32 elements = words * 0xAAAAAAABu;
    // a0 walks the destination inside the loop and is the pointer 0x08BE58F0 is given afterwards; with a count <= 0 it stays
    // at the destination, as the `blez` delay slot leaves it.
    u32 destination_end = destination;
    if (static_cast<s32>(elements) > 0) {
        for (s32 i = 0; i < static_cast<s32>(elements); ++i) {
            const u32 from = source + static_cast<u32>(i) * 0x30u;
            const u32 to = destination + static_cast<u32>(i) * 0x30u;
            for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
            destination_end = to + 0x30u;
        }
    }
    func_08BE58F0(game, destination_end, word(game, vector + 4u), frame.at(0u));
    const u32 removed = (source - destination) & 0xFFFFFFF0u;
    put(game, vector + 4u, word(game, vector + 4u) - removed);
}

// func_XXXXXXXX (destroy range): see destroy_range.
GT_FUNCTION(0x08BE5B74u, func_08BE5B74, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 64u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5BC0u, func_08BE5BC0, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 48u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

// func_08BE5C0C & co. (first, last): vtable[0](element) on each element of [first, last), the elements `stride` bytes apart (40 / 48).
GT_FUNCTION(0x08BE5C0Cu, func_08BE5C0C, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 40u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5C58u, func_08BE5C58, Void, (Game &game, u32 element, u32 last, u32 a2)) {
    if (element == last) return;
    Frame frame(game, 0x10u);
    do {
        const u32 current = element;
        const u32 function = word(game, word(game, current));
        element += 96u;
        call_pointer(game, function, {current, last, a2});
    } while (last != element);
}

GT_FUNCTION(0x08BE5CA4u, func_08BE5CA4, Word, (Game &game, u32 a0, float f0)) {
    const u32 member = a0 + 0x140u;
    put(game, member + 0x10u, 0xFFFFFFFFu);
    put_float(game, member + 0xCu, f0);
    return 0xFFFFFFFFu;
}

// 0x08BE5DC0 (a0 = container, a1 = destination, a2 = source): copes `count` 0x28-byte records from a2 into a1, where
// count = (*(a0+4) - a2) / 0x28, then finishes the tail with 0x08BE593C; v0 = a1.
GT_FUNCTION(0x08BE5DC0u, func_08BE5DC0, Void, (Game &game, u32 self, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const s32 difference = static_cast<s32>(word(game, self + 4u) - source);
    const s32 count = static_cast<s32>(static_cast<u32>(difference >> 3) * 0xCCCCCCCDu);
    u32 out = destination;
    if (count > 0) {
        u32 in = source;
        s32 index = 0;
        do {
            put(game, out + 4u, word(game, in + 4u));
            put(game, out + 8u, word(game, in + 8u));
            put_float(game, out + 0xCu, float_at(game, in + 0xCu));
            put_float(game, out + 0x10u, float_at(game, in + 0x10u));
            put_float(game, out + 0x14u, float_at(game, in + 0x14u));
            put_float(game, out + 0x18u, float_at(game, in + 0x18u));
            put_float(game, out + 0x1Cu, float_at(game, in + 0x1Cu));
            put_float(game, out + 0x20u, float_at(game, in + 0x20u));
            put_float(game, out + 0x24u, float_at(game, in + 0x24u));
            ++index;
            in += 0x28u;
            out += 0x28u;
        } while (index != count);
    }
    func_08BE593C(game, out, word(game, self + 4u), sp);
    const u32 delta = (source - destination) & ~7u;
    put(game, self + 4u, word(game, self + 4u) - delta);
}

GT_FUNCTION(0x08BE5F80u, func_08BE5F80, Float, (Game &game, u32 self)) {
    return float_at(game, self + 332u);
}

// func_XXXXXXXX (call slot with flag): see call_slot_with_flag.
GT_FUNCTION(0x08BE5F88u, func_08BE5F88, Word, (Game &game, u32 self, u32, u32 argument)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)call_pointer(game, word(game, self + 0x00000018u), {frame.at(0u), 1u, argument});
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08BE5FD8u, func_08BE5FD8, Word, (Game &game, u32 self, u32, u32 argument)) {
    Frame frame(game, 0x20u);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)call_pointer(game, word(game, self + 0x00000014u), {frame.at(0u), 1u, argument});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08BE6028(dest, count, source): `count` times (a non-null dest) func_0896418C(dest, source) and then dest[+16] = source[+16], dest advancing by 32;
// v0 = the word read from source + 16 last.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): count 0 (nothing changes), a null dest (skipped, dest still advances).
GT_FUNCTION(0x08BE6028u, func_08BE6028, Void, (Game &game, u32 p, u32 count, u32 source)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) {
            (void)func_0896418C(game, p, source);
            answer = word(game, source + 16u);
            put(game, p + 16u, answer);
        }
        p += 32u;
    } while (count != done);
}

// func_08BE6098(target, a1, a2, a3): a holder on the frame (func_08A69B3C), a 0x1C-byte object from func_08A5BC20(0x1C, 4) built by func_08A725A0(object, &holder) gets the vtable D_08CCD5D8,
// object[5] = a2 and object[6] = a3; the holder is destroyed (func_08A69D68), the object goes into a smart pointer (func_08A5D414(&p, &object)), func_08A7C5C8(target, &p) takes it and
// func_08A5B9EC(&p) ends.
GT_FUNCTION(0x08BE6098u, func_08BE6098, Void, (Game &game, u32 target, u32 a1, u32 third, u32 fourth)) {
    Frame frame(game, 0x30u);
    const u32 holder = frame.at(8u), pointer = frame.at(4u), slot = frame.at(0u);
    func_08A69B3C(game, holder, a1);
    const u32 object = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A725A0(game, object, holder);
    put(game, object, 0x08CCD5D8u);
    put(game, object + 0x14u, third);
    put(game, object + 0x18u, fourth);
    func_08A69D68(game, holder);
    put(game, slot, object);
    func_08A5D414(game, pointer, slot);
    func_08A7C5C8(game, target, pointer);
    gt_core_holder_destroy(game, pointer);
}

GT_FUNCTION(0x08BE6154u, func_08BE6154, Void, (Game &game, u32 target, u32 a1, u32, u32 extra)) {
    Frame frame(game, 0x30u);
    func_08A69B3C(game, frame.at(8u), a1);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    func_08A725A0(game, object, frame.at(8u));
    put(game, object, 0x08CCD598u);
    put(game, object + 0x14u, extra);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, target, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

// Element count of the vector at +0xA8 (40-byte elements).
GT_FUNCTION(0x08BE63ACu, func_08BE63AC, Word, (Game &game, u32 self)) {
    const u32 begin = word(game, self + 0xA8u);
    const u32 end = word(game, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    return units * 0xCCCCCCCDu;
}

// Element count of the vector at +0xA8 (48-byte elements).
GT_FUNCTION(0x08BE63D0u, func_08BE63D0, Word, (Game &game, u32 self)) {
    const u32 begin = word(game, self + 0xA8u);
    const u32 end = word(game, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    return units * 0xAAAAAAABu;
}

// Element count of the vector at +0xA8 (96-byte elements).
GT_FUNCTION(0x08BE63F4u, func_08BE63F4, Word, (Game &game, u32 self)) {
    const u32 begin = word(game, self + 0xA8u);
    const u32 end = word(game, self + 0xACu);
    const u32 units = static_cast<u32>(static_cast<s32>(end - begin) >> 5);
    return units * 0xAAAAAAABu;
}

// Number of 64-byte elements between +0xA8 and +0xAC.
GT_FUNCTION(0x08BE6418u, func_08BE6418, Word, (Game &game, u32 a0)) {
    const u32 begin = word(game, a0 + 0xA8u);
    const u32 end = word(game, a0 + 0xACu);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 6);
}

// 0x08BE642C (a0 = first, a1 = last, a2 = destination): copies 0x30-byte records from first to last into the
// destination (a null destination skips the copy but still advances) and returns the advanced destination.
GT_FUNCTION(0x08BE642Cu, func_08BE642C, Void, (Game &game, u32 first, u32 last, u32 destination)) {
    if (first == last) {
        return;
    }
    u32 source = first;
    u32 field = first + 0x2Cu;
    do {
        source += 0x30u;
        if (destination != 0u) {
            put(game, destination + 4u, word(game, field - 0x28u));
            put(game, destination + 8u, word(game, field - 0x24u));
            put_float(game, destination + 0xCu, float_at(game, field - 0x20u));
            put_float(game, destination + 0x10u, float_at(game, field - 0x1Cu));
            put_float(game, destination + 0x14u, float_at(game, field - 0x18u));
            put_float(game, destination + 0x18u, float_at(game, field - 0x14u));
            put_float(game, destination + 0x1Cu, float_at(game, field - 0x10u));
            put(game, destination, 0x08CCDE00u);
            put_float(game, destination + 0x20u, float_at(game, field - 0xCu));
            put_float(game, destination + 0x24u, float_at(game, field - 8u));
            put_float(game, destination + 0x28u, float_at(game, field - 4u));
            put_float(game, destination + 0x2Cu, float_at(game, field));
        }
        field += 0x30u;
        destination += 0x30u;
    } while (last != source);
}

//REG HOT116(0x08BDFB84u, func_08BDFB84, Word);
// func_08BE6708(vector, position, count, value): the libstdc++ vector<48-byte element>::insert(position, count, value) for an element
// {vtable word +0 (0x08CCDE00), words +4 / +8, floats +0xC..+0x2C}. Nothing when count == 0. With room: the value is copied to a frame
// element (frame +0xC, vtable word + 11 words); the elements after the position move up by count (func_08BE642C for the tail,
// then the 11 words backwards) or, when fewer follow, func_08BE6674 / func_08BE65E0; func_08BE5F04 fills; the frame element's vtable
// word is rewritten and it is destroyed (func_089D6684). Full: size + max(size, count) elements (maximum 0x05555555,
// func_08B5ADDC(0x08CA2338) beyond; func_08B35840(0x10, bytes) allocates), func_08BE64BC / func_08BE654C / func_08BE64BC build the
// new range, func_08BE5BC0 destroys the old one, func_08B35254 frees it and begin / end / capacity are updated.
GT_FUNCTION(0x08BE6708u, func_08BE6708, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x80u);
    constexpr u32 kVtable = 0x08CCDE00u;
    put(game, frame.at(0x40u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 4) * 0xAAAAAAABu;
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 4);
        const u32 after = before * 0xAAAAAAABu;
        const u32 temp = frame.at(0xCu);
        for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(game, temp + offset, word(game, value + offset));
        put(game, temp, kVtable);
        if (count < after) {
            const u32 bytes = count * 48u;
            func_08BE642C(game, end - bytes, end, end);
            const u32 source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 4) * 0xAAAAAAABu;
            put(game, vector + 4u, word(game, vector + 4u) + bytes);
            if (signed_of(middle) > 0) {
                u32 source = source_end;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    source -= 0x30u;
                    destination -= 0x30u;
                    u32 words[11];
                    for (u32 k = 0u; k < 11u; ++k) words[k] = word(game, source + 4u + k * 4u);
                    for (u32 k = 0u; k < 11u; ++k) put(game, destination + 4u + k * 4u, words[k]);
                }
            }
            func_08BE5F04(game, position, position + bytes, temp);
        } else {
            func_08BE6674(game, end, count - after, temp);
            const u32 new_end = word(game, vector + 4u) + (count - after) * 48u;
            put(game, vector + 4u, new_end);
            func_08BE65E0(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (before << 4));
            func_08BE5F04(game, position, end, temp);
        }
        put(game, temp, kVtable);
        func_089D6684(game, temp);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4) * 0xAAAAAAABu;
    put(game, frame.at(8u), size);
    if (0x05555555u - size < count) func_08B5ADDC(game, 0x08CA2338u);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) bytes = total * 48u;
    const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    const u32 front = func_08BE64BC(game, word(game, vector), position, block);
    func_08BE654C(game, front, count, value);
    const u32 back = func_08BE64BC(game, position, word(game, vector + 4u), front + count * 48u);
    func_08BE5BC0(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) gt_libc_free(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

GT_FUNCTION(0x08BE6CC4u, func_08BE6CC4, Void, (Game &game, u32 source, u32 end, u32 out)) {
    constexpr u32 kRecord = 0x28u;
    constexpr u32 kVtable = 0x08CCE6E0u;
    if (source == end) {
        return;
    }
    for (;;) {
        if (out != 0u) {
            const u32 word_4 = word(game, source + 0x4u);
            const u32 word_8 = word(game, source + 0x8u);
            const u32 words_c_to_1c[5] = {word(game, source + 0xCu), word(game, source + 0x10u), word(game, source + 0x14u),
                                          word(game, source + 0x18u), word(game, source + 0x1Cu)};
            put(game, out + 0x4u, word_4);
            put(game, out + 0x8u, word_8);
            for (u32 i = 0u; i < 5u; ++i) put(game, out + 0xCu + 4u * i, words_c_to_1c[i]);
            const u32 tail_24 = word(game, source + 0x24u);
            const u32 tail_20 = word(game, source + 0x20u);
            put(game, out, kVtable);
            put(game, out + 0x20u, tail_20);
            put(game, out + 0x24u, tail_24);
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
}

//REG HOT116(0x08BE6708u, func_08BE6708, Word);
// func_08BE6DB8(vector, position, count, value): the libstdc++ vector<40-byte element>::insert(position, count, value) for an element
// {vtable word +0 (0x08CCE6E0), words +4 / +8, five floats +0xC..+0x1C, words +0x20 / +0x24}. Nothing when count == 0. With room: the
// value is copied to a frame element (frame +0xC); the elements after the position move up by count (func_08BE6B5C for the
// tail, then word / float copies backwards, without the vtable word) or, when fewer follow, func_08BE6D44 / func_08BE6CC4;
// func_08BE5EA0 fills; the frame element's vtable word is rewritten and it is destroyed (func_089D6684). Full: size + max(size,
// count) elements (maximum 0x06666666, func_08B5ADDC(0x08CA2338) beyond; func_08A5BC20 allocates), func_08BE6BD4 / func_08BE6C50 /
// func_08BE6BD4 build the new range, func_08BE5C0C destroys the old one, func_08A5BC54 frees it and begin / end / capacity are
// updated.
GT_FUNCTION(0x08BE6DB8u, func_08BE6DB8, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0x80u);
    constexpr u32 kVtable = 0x08CCE6E0u;
    put(game, frame.at(0x40u), count);
    if (count == 0u) return;
    const u32 end = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end) >> 3) * 0xCCCCCCCDu;
    if (!(room < count)) {
        const u32 before = static_cast<u32>(signed_of(end - position) >> 3);
        const u32 after = before * 0xCCCCCCCDu;
        const u32 temp = frame.at(0xCu);
        put(game, temp + 4u, word(game, value + 4u));
        put(game, temp + 8u, word(game, value + 8u));
        for (u32 offset = 0xCu; offset <= 0x24u; offset += 4u) put(game, temp + offset, word(game, value + offset));
        put(game, temp, kVtable);
        if (count < after) {
            const u32 bytes = count * 40u;
            func_08BE6B5C(game, end - bytes, end, end);
            const u32 source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 3) * 0xCCCCCCCDu;
            put(game, vector + 4u, word(game, vector + 4u) + bytes);
            if (signed_of(middle) > 0) {
                u32 source = source_end;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    source -= 0x28u;
                    destination -= 0x28u;
                    u32 words[9];
                    for (u32 k = 0u; k < 9u; ++k) words[k] = word(game, source + 4u + k * 4u);
                    for (u32 k = 0u; k < 9u; ++k) put(game, destination + 4u + k * 4u, words[k]);
                }
            }
            func_08BE5EA0(game, position, position + bytes, temp);
        } else {
            func_08BE6D44(game, end, count - after, temp);
            const u32 new_end = word(game, vector + 4u) + (count - after) * 40u;
            put(game, vector + 4u, new_end);
            func_08BE6CC4(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (before << 3));
            func_08BE5EA0(game, position, end, temp);
        }
        put(game, temp, kVtable);
        func_089D6684(game, temp);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3) * 0xCCCCCCCDu;
    put(game, frame.at(8u), size);
    if (0x06666666u - size < count) func_08B5ADDC(game, 0x08CA2338u);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFF0u;
    if (!(total < size)) bytes = total * 40u;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 front = func_08BE6BD4(game, word(game, vector), position, block);
    func_08BE6C50(game, front, count, value);
    const u32 back = func_08BE6BD4(game, position, word(game, vector + 4u), front + count * 40u);
    func_08BE5C0C(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_block = word(game, vector);
    if (old_block != 0u) func_08A5BC54(game, old_block);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

GT_FUNCTION(0x08BE71FCu, func_08BE71FC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCD5D8u);
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08BE720Cu, func_08BE720C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCD5D8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE7248u, func_08BE7248, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCD598u);
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08BE7258u, func_08BE7258, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCD598u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE7294u, func_08BE7294, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC6CE0u);
    return func_08965A3C(game, self);
}

GT_FUNCTION(0x08BE72A4u, func_08BE72A4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6CE0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE731Cu, func_08BE731C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC75A8u);
    return func_08965A3C(game, self);
}

GT_FUNCTION(0x08BE732Cu, func_08BE732C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC75A8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

// Thunk: adjusts this by -0x38.
GT_FUNCTION(0x08BE7368u, func_08BE7368, Word, (Game &game, u32 a0)) {
    return func_08BE7370(game, a0 - 0x38u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08BE7370u, func_08BE7370, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CC800Cu);
    put(game, self, 0x08CC7E40u);
    return func_08A101F8(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BE738Cu, func_08BE738C, Void, (Game &game, u32 a0)) {
    func_08BE7394(game, a0 - 0x38u);
}

// Thunk (this - 0x38) of a destructor: vtables, base destructor, then release of 0xA0 bytes.
GT_FUNCTION(0x08BE7394u, func_08BE7394, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC7E40u);
        put(game, self + 0x38u, 0x08CC800Cu);
        func_08A101F8(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE7420u, func_08BE7420, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC9628u);
        const u32 member = word(game, self + 0x24u);
        if (member != 0u) gt_core_object_release_weak(game, member);
        func_08965A3C(game, self);
    }
    func_08A5BC54(game, self);
}

// func_08BE7474(this): vtable 0x08CC9628, the weak release of this[9] when set (func_08A5B930), func_08965A3C(this), the free of 60 bytes.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[9] == 0 (no weak release).
GT_FUNCTION(0x08BE7474u, func_08BE7474, Void, (Game &game, u32 self)) {
    const u32 held = word(game, self + 36u);
    put(game, self, 0x08CC9628u);
    {
        Frame frame(game, 0x10u);
        if (held != 0u) (void)gt_core_object_release_weak(game, held);
        (void)func_08965A3C(game, self);
    }
    func_08A5BC54(game, self);
}

// func_08BE74C8(this): vtable 0x08CC75A8, func_08965A3C(this), the free of 36 bytes.
GT_FUNCTION(0x08BE74C8u, func_08BE74C8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC75A8u);
    {
        Frame frame(game, 0x10u);
        (void)func_08965A3C(game, self);
    }
    func_08A5BC54(game, self);
}

// Thunk: adjusts this by -0x38.
GT_FUNCTION(0x08BE7504u, func_08BE7504, Word, (Game &game, u32 a0)) {
    return func_08BE750C(game, a0 - 0x38u);
}

// Destructor: leaves the base's tables and destroys the base.
GT_FUNCTION(0x08BE750Cu, func_08BE750C, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCA54Cu);
    put(game, self, 0x08CCA380u);
    return func_08A101F8(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BE7528u, func_08BE7528, Void, (Game &game, u32 a0)) {
    func_08BE7530(game, a0 - 0x38u);
}

// func_08BE738C with other constants:
GT_FUNCTION(0x08BE7530u, func_08BE7530, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCA380u);
        put(game, self + 0x38u, 0x08CCA54Cu);
        func_08A101F8(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE7578u, func_08BE7578, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCB088u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08BE7588u, func_08BE7588, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCB088u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BE76E4u, func_08BE76E4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCC510u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08BE76F4u, func_08BE76F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCC510u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// Copies the 0x20-byte record at a2 (words +4/+8, floats +0xC..+0x1C) into each 0x40-byte slot from a0 up to a1, then calls
// func_089FB570 on each half of the slot (+0x20 and +0x30 against the record's +0x20 and +0x30).
GT_FUNCTION(0x08BE7828u, func_08BE7828, Void, (Game &game, u32 dest_begin, u32 dest_end, u32 source)) {
    Frame frame(game, 0x20u);
    if (dest_end == dest_begin) return;
    u32 cursor = dest_begin;
    do {
        const u32 w4 = word(game, source + 4u);
        const u32 w8 = word(game, source + 8u);
        const float f0 = float_at(game, source + 0xCu);
        const float f1 = float_at(game, source + 0x10u);
        const float f2 = float_at(game, source + 0x14u);
        const float f3 = float_at(game, source + 0x18u);
        const float f4 = float_at(game, source + 0x1Cu);
        put(game, cursor + 4u, w4);
        put(game, cursor + 8u, w8);
        put_float(game, cursor + 0xCu, f0);
        put_float(game, cursor + 0x10u, f1);
        put_float(game, cursor + 0x14u, f2);
        put_float(game, cursor + 0x18u, f3);
        put_float(game, cursor + 0x1Cu, f4);
        func_089FB570(game, cursor + 0x20u, source + 0x20u);
        func_089FB570(game, cursor + 0x30u, source + 0x30u);
        cursor += 0x40u;
    } while (dest_end != cursor);
}

// 0x08BE78E8 (a0 = dst, a1 = count, a2 = source element): each destination element is 0x60 bytes. Non-null elements get the
// source's two words and five floats, the vtable 0x08CCFF88, then two 0x0896418C copies (at +0x20 and +0x40) with the words
// at +0x30 and +0x50 copied from the source.
GT_FUNCTION(0x08BE78E8u, func_08BE78E8, Void, (Game &game, u32 dst, u32 count, u32 src)) {
    if (count == 0u) {
        return;
    }
    Frame frame(game, 0x30u);
    const u32 vtable = 0x08CCFF88u;
    u32 i = 0;
    do {
        const u32 element = dst;
        i += 1u;
        if (element != 0u) {
            put(game, element + 4u, word(game, src + 4u));
            put(game, element + 8u, word(game, src + 8u));
            put_float(game, element + 0xCu, float_at(game, src + 0xCu));
            put_float(game, element + 0x10u, float_at(game, src + 0x10u));
            put_float(game, element + 0x14u, float_at(game, src + 0x14u));
            put_float(game, element + 0x18u, float_at(game, src + 0x18u));
            put_float(game, element + 0x1Cu, float_at(game, src + 0x1Cu));
            put(game, element, vtable);
            func_0896418C(game, element + 0x20u, src + 0x20u);
            put(game, element + 0x20u + 0x10u, word(game, src + 0x20u + 0x10u));
            func_0896418C(game, element + 0x40u, src + 0x40u);
            put(game, element + 0x40u + 0x10u, word(game, src + 0x40u + 0x10u));
        }
        dst += 0x60u;
    } while (i != count);
}

// 0x08BE7BDC (a0 = source records, a1 = their end, a2 = destination records, 0x60 bytes each): as 0x08BE79E4 (copy_record per record, null
// destinations skipped), but the source cursor lags one record behind the loop's own cursor. Returns the destination cursor after the last record.
GT_FUNCTION(0x08BE7BDCu, func_08BE7BDC, Word, (Game &game, u32 begin, u32 end, u32 to)) {
    Frame frame(game, 0x30u);
    if (begin != end) {
        u32 from = begin;
        u32 cursor = begin;
        do {
            cursor += 0x60u;
            if (to != 0u) {
                              u32 header[7];  // words +4 and +8, then the five floats +0xC..+0x1C, all read before the first write
                              for (unsigned i = 0; i < 7; ++i) header[i] = word(game, from + 4u + 4u * i);
                              for (unsigned i = 0; i < 7; ++i) put(game, to + 4u + 4u * i, header[i]);
                              put(game, to, 0x08CCFF88u);
                              func_0896418C(game, to + 0x20u, from + 0x20u);
                              put(game, to + 0x30u, word(game, from + 0x30u));
                              func_0896418C(game, to + 0x40u, from + 0x40u);
                              const u32 last = word(game, from + 0x50u);
                              put(game, to + 0x50u, last);
                          }
            from = cursor;
            to += 0x60u;
        } while (cursor != end);
    }
    return to;
}

// func_08BE7DCC(vector, position, count, value): the libstdc++ vector::insert(position, count, value) for 0x60-byte
// elements {constant word +0, words +4 / +8, five floats +0xC..+0x1C, a copyable sub-object at +0x20 (copied by
// func_0896418C / assigned by func_089641C4, then its word at +0x30), another at +0x40 (word at +0x50)}. Nothing for count 0.
// The value is first copied to a frame element (frame +0x10, constant 0x08CCFF88); with room (capacity - end >= count) the
// last `count` elements are moved up (func_08BE7CD8) and the middle ones assigned backwards, func_08BE7730 fills; with
// fewer than count after the position func_08BE78E8 fills the overflow, func_08BE79E4 moves the tail and func_08BE7730
// fills the rest. Without room a block of size + max(size, count) elements (func_08B5ADDC(0x08CA2338) beyond 0x02AAAAAA;
// func_08A5BC20 allocates) takes the prefix (func_08BE7BDC), the new elements (func_08BE7AE0) and the suffix
// (func_08BE7BDC); the old range is destroyed (func_08BE5C58), freed (func_08A5BC54) and begin / end / capacity updated.
// The frame element ends with func_089D6684(frame +0x10).
GT_FUNCTION(0x08BE7DCCu, func_08BE7DCC, Void, (Game &game, u32 vector, u32 position, u32 count, u32 value)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0x70u), count);
    if (count == 0u) return;
    constexpr u32 kInverse = 0xAAAAAAABu;
    constexpr u32 kConstant = 0x08CCFF88u;
    const u32 temp = frame.at(0x10u);
    const u32 end_in = word(game, vector + 4u);
    const u32 room = static_cast<u32>(signed_of(word(game, vector + 8u) - end_in) >> 5) * kInverse;
    if (!(room < count)) {
        const u32 word4 = word(game, value + 4u);
        const u32 word8 = word(game, value + 8u);
        u32 floats[5];
        for (u32 index = 0u; index < 5u; ++index) floats[index] = word(game, value + 0xCu + index * 4u);
        const u32 first = value + 0x20u;
        const u32 second = value + 0x40u;
        put(game, frame.at(0x14u), word4);
        put(game, frame.at(0x18u), word8);
        for (u32 index = 0u; index < 5u; ++index) put(game, frame.at(0x1Cu) + index * 4u, floats[index]);
        put(game, temp, kConstant);
        func_0896418C(game, frame.at(0x30u), first);
        put(game, frame.at(0x40u), word(game, first + 0x10u));
        func_0896418C(game, frame.at(0x50u), second);
        const u32 end = word(game, vector + 4u);
        put(game, frame.at(0x60u), word(game, second + 0x10u));
        const u32 after_raw = static_cast<u32>(signed_of(end - position) >> 5);
        const u32 after = after_raw * kInverse;
        u32 destination = end;
        if (count < after) {
            const u32 bytes = count * 0x60u;
            func_08BE7CD8(game, end - bytes, end, end);
            const u32 source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 5) * kInverse;
            put(game, vector + 4u, word(game, vector + 4u) + bytes);
            u32 source = source_end;
            if (signed_of(middle) > 0) {
                for (u32 index = 0u; index != middle; ++index) {
                    const u32 from = source - 0x60u;
                    const u32 word4_in = word(game, from + 4u);
                    const u32 word8_in = word(game, from + 8u);
                    u32 moved[5];
                    for (u32 k = 0u; k < 5u; ++k) moved[k] = word(game, from + 0xCu + k * 4u);
                    destination -= 0x60u;
                    const u32 sub_to = destination + 0x20u;
                    const u32 sub_from = from + 0x20u;
                    put(game, destination + 4u, word4_in);
                    source = from;
                    put(game, destination + 8u, word8_in);
                    for (u32 k = 0u; k < 5u; ++k) put(game, destination + 0xCu + k * 4u, moved[k]);
                    if (sub_to != sub_from) {
                        func_089641C4(game, sub_to, sub_from);
                        put(game, sub_to + 0x10u, word(game, sub_from + 0x10u));
                    }
                    const u32 sub2_from = from + 0x40u;
                    const u32 sub2_to = destination + 0x40u;
                    if (sub2_to != sub2_from) {
                        func_089641C4(game, sub2_to, sub2_from);
                        put(game, sub2_to + 0x10u, word(game, sub2_from + 0x10u));
                    }
                }
            }
            func_08BE7730(game, position, position + count * 0x60u, temp);
        } else {
            func_08BE78E8(game, end, count - after, temp);
            const u32 new_end = word(game, vector + 4u) + (count - after) * 0x60u;
            put(game, vector + 4u, new_end);
            func_08BE79E4(game, position, end, new_end);
            put(game, vector + 4u, word(game, vector + 4u) + (after_raw << 5));
            func_08BE7730(game, position, end, temp);
        }
        put(game, temp, kConstant);
        func_089D6684(game, temp);
        return;
    }
    const u32 begin = word(game, vector);
    const u32 size = static_cast<u32>(signed_of(end_in - begin) >> 5) * kInverse;
    put(game, frame.at(8u), size);
    if (0x02AAAAAAu - size < count) func_08B5ADDC(game, 0x08CA2338u);
    const u32 larger = size < count ? count : size;
    const u32 total = size + larger;
    u32 bytes = 0xFFFFFFC0u;
    if (!(total < size)) bytes = total * 0x60u;
    const u32 block = func_08A5BC20(game, bytes, 4u);
    const u32 front = func_08BE7BDC(game, word(game, vector), position, block);
    func_08BE7AE0(game, front, word(game, frame.at(0x70u)), value);
    const u32 back = func_08BE7BDC(game, position, word(game, vector + 4u), front + word(game, frame.at(0x70u)) * 0x60u);
    func_08BE5C58(game, word(game, vector), word(game, vector + 4u), frame.at(0u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) func_08A5BC54(game, old_begin);
    put(game, vector + 8u, block + bytes);
    put(game, vector + 4u, back);
    put(game, vector, block);
}

} // namespace gt::game
