// Structured rewrites of functions from 089A1F58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A1F58 {

using namespace gt::game::structured;

// List owner (argument 0), index (argument 1): an index below the count (virtual +0x1C8) erases that 40-byte element of the list at
// +0xA8. Any other index appends a new item built on the stack at the list's end.
void func_089A1F58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 list = self + 0xA8u;
    if (signed_of(index) >= 0) {
        const u32 count = call_virtual(rt, ctx, self, 0x1C8u, {self, index});
        if (signed_of(index) < signed_of(count)) {
            const u32 element = word(rt, list) + index * 40u;
            give(ctx, index * 40u);
            call(rt, ctx, 0x08BF5450u, {list, element, element});
            return;
        }
    }
    const u32 item = frame.at(0u);
    call(rt, ctx, 0x089D76A8u, {item});
    const u32 end = word(rt, list + 4u);
    const u32 capacity = word(rt, list + 8u);
    put(rt, item, 0x08CCE6E0u);
    put(rt, item + 0x20u, 0u);
    put(rt, item + 0x24u, 0u);
    if (end == capacity) {
        call(rt, ctx, 0x08BF5120u, {list, end, item});
    } else {
        if (end != 0u) {
            for (const u32 offset : {0xCu, 0x10u, 0x14u, 4u, 8u, 0x18u, 0x1Cu}) put(rt, end + offset, word(rt, item + offset));
            put(rt, end, 0x08CCE6E0u);
            put(rt, end + 0x24u, word(rt, item + 0x24u));
            put(rt, end + 0x20u, word(rt, item + 0x20u));
        }
        put(rt, list + 4u, end + 40u);
    }
    give(ctx, 0x08CCE6E0u);
    put(rt, item, 0x08CCE6E0u);
    call(rt, ctx, 0x089D6684u, {item});
}

// Object (argument 0), pointer to a name word (argument 1): answers 1 when the object at +0x150 accepts the name. Otherwise a holder is
// looked up through 0x089C9C34 and 0x089C677C answers for it.
void func_089A32C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, self + 0x150u);
    if (object != 0u && call(rt, ctx, 0x089F0B0Cu, {object, word(rt, name)}) != 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089C9C34u, {holder});
    const u32 found = word(rt, holder);
    if (found == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D1Cu});
    const u32 answer = call(rt, ctx, 0x089C677Cu, {found, name});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, answer);
}

// Argument 1 goes to 0x089A354C, argument 2 is a count, argument 3 a pair of objects: with a count of 2 or more, the float each object
// returns from virtual +0x54 is passed (by address) to 0x0896A9C4 together with two zeroed words.
void func_089A361C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 pair = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (count < 2) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089A354Cu, {holder, source, 0u, pair});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 first = word(rt, pair);
    if (first == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4BF4u});
    const float first_value = call_float(rt, ctx, word(rt, word(rt, first) + 0x54u), {first});
    const u32 second = word(rt, pair + 4u);
    if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4BF4u});
    const float second_value = call_float(rt, ctx, word(rt, word(rt, second) + 0x54u), {second});
    put_float(rt, frame.at(8u), first_value);
    put_float(rt, frame.at(4u), second_value);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x0896A9C4u, {object, frame.at(0x10u), frame.at(0xCu), frame.at(8u), frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Object holder (argument 0): replaces it with a new Adhoc integer holding bit 9 of the word at +0x138 of the object that 0x089A354C
// fetches.
void func_089A3FEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 value = frame.at(0u);
    const u32 source = frame.at(4u);
    call(rt, ctx, 0x089A354Cu, {source});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA4D28u});
    const u32 flag = bit_field(word(rt, object + 0x138u), 9u, 1u);
    call(rt, ctx, guest::new_integer_object, {value, flag});
    if (self != value) call(rt, ctx, guest::holder_reset, {self, word(rt, value)});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Object (argument 0), result holder (argument 1), key (argument 2): looks the key up in the map at +0x154. When the entry holds a live
// value, stores what 0x089FE2E0 makes of it in the holder and answers 1, else 0.
void func_089A41A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 entry = call(rt, ctx, 0x08BF6204u, {self + 0x154u, key});
    if (entry == self + 0x158u) {
        give(ctx, 0u);
        return;
    }
    const u32 value = word(rt, entry + 0x14u);
    if (value == 0u || word(rt, value + 4u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 input = frame.at(0u);
    const u32 made = frame.at(4u);
    put(rt, input, value);
    call(rt, ctx, 0x089FE2E0u, {made, input});
    if (result != made) call(rt, ctx, guest::holder_reset, {result, word(rt, made)});
    call(rt, ctx, guest::holder_destroy, {made});
    give(ctx, 1u);
}

// Object (argument 0): answers whether 0x08BF63A8 on the container at +0x16C returns something other than the address at +0x170.
void func_089A4250(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08BF63A8u, {self + 0x16Cu});
    give(ctx, found != self + 0x170u ? 1u : 0u);
}

// Object (argument 0): empties the tree at +0x154: 0x08BF738C takes its root, then the header links point back at itself.
void func_089A5314(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 tree = self + 0x154u;
    const u32 header = self + 0x158u;
    call(rt, ctx, 0x08BF738Cu, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, header);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, header);
    put(rt, tree + 8u, 0u);
}

// Object (argument 0), a value (argument 1): when 0x089A717C accepts them, calls 0x089A7C80 and then waits while 0x089A6EA4 answers 2.
void func_089A7E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x089A717Cu, {object, value}) == 0u) return;
    call(rt, ctx, 0x089A7C80u, {object, value});
    while (call(rt, ctx, 0x089A6EA4u, {object}) == 2u) {
        call(rt, ctx, 0x08B1A844u);
        call(rt, ctx, 0x089C4558u, {1u});
    }
}

// Object (argument 0): once 0x089A8EA8 agrees, with no current element (+0x5C < 0) runs virtual +0x140; with an element whose floats +8
// and +0xC are both positive, runs virtual +0x13C and then virtual +0x144 with the element.
void func_089A8F34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    bool has_element = false;
    u32 current = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x089A8EA8u, {self}) == 0u) return;
        const s32 index = s32_at(rt, self + 0x5Cu);
        if (index >= 0) {
            const u32 element = word(rt, self + 0x58u) + static_cast<u32>(index) * 16u;
            give(ctx, element);
            if (!(0.0f < float_at(rt, element + 8u)) || !(0.0f < float_at(rt, element + 0xCu))) return;
            call_virtual(rt, ctx, self, 0x13Cu, {self});
            has_element = true;
        }
    }
    const u32 table = word(rt, self);
    give(ctx, table);
    if (has_element) {
        current = word(rt, self + 0x58u) + word(rt, self + 0x5Cu) * 16u;
        tail_call(ctx, word(rt, table + 0x144u), {self, current});
    } else {
        tail_call(ctx, word(rt, table + 0x140u), {self});
    }
}

// Mode (argument 0), id (argument 1): with id 0xFFFF, mode 1 runs 0x08B28DCC on seven names (last to first) and tail-calls 0x08A92114;
// mode 0 runs 0x08B28DC4 on the same names, first to last. Anything else does nothing.
void func_089A91D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (mode != 1u && mode != 0u) {
            give(ctx, 1u);
            return;
        }
        give(ctx, 0xFFFFu);
        if (id != 0xFFFFu) return;
        if (mode == 1u) {
            for (u32 text = 0x08CF4ACCu; text >= 0x08CF49DCu; text -= 0x28u) call(rt, ctx, 0x08B28DCCu, {text});
        } else {
            for (u32 text = 0x08CF49DCu; text != 0x08CF4ACCu; text += 0x28u) call(rt, ctx, 0x08B28DC4u, {text});
        }
    }
    if (mode == 1u) {
        tail_call(ctx, 0x08A92114u, {0x08CF49C0u, 0x08CA5070u, 0x180u, 0x089A88C4u, 0x089B2E88u, 0x089A88E8u});
    } else {
        tail_call(ctx, 0x08B28DC4u, {0x08CF4ACCu});
    }
}

// Object (argument 0), rows of 8-byte entries (1), row count (2), a value for 0x08B4AC54 (3), a holder (4), a scale (float 0): draws the
// count - 1 strips between adjacent rows with 0x089A9E58, between virtual +0x150 and virtual +0x154.
void func_089AA1C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 rows = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 holder = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x80u);
    u32 block = 0u;
    const u32 resource = word(rt, holder);
    if (resource != 0u) {
        call(rt, ctx, 0x089E4BC4u, {resource, frame.at(0x10u), 0u});
        put8(rt, self + 0x118u, 1u);
        block = frame.at(0x10u);
        put(rt, self + 0x11Cu, word(rt, holder));
    }
    const s32 strips = signed_of(count - 1u);
    call_virtual(rt, ctx, self, 0x150u, {self});
    if (strips > 0) {
        u32 row = rows;
        s32 index = 0;
        do {
            for (u32 column = 0u; column != 2u; ++column) {
                if (index != 0 && column == 0u) {
                    // The first edge of this strip is the second edge of the previous one.
                    const u32 x = word(rt, frame.at(8u));
                    const u32 y = word(rt, frame.at(0xCu));
                    put(rt, frame.at(0u), x);
                    put(rt, frame.at(4u), y);
                } else {
                    call(rt, ctx, 0x08B4AC54u, {frame.at(column * 8u), row + column * 8u, value});
                }
            }
            call(rt, ctx, 0x089A9E58u, {self, frame.at(0u), block}, {scale});
            ++index;
            row += 8u;
        } while (index != strips);
    }
    call_virtual(rt, ctx, self, 0x154u, {self});
}

// Argument 1 goes to 0x089AB370, argument 2 is a count, argument 3 goes to 0x089A6B34: with a count of exactly 1, passes the two objects
// they make to 0x089ABDCC and releases both holders.
void func_089AC020(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (count != 1u) return;
    const u32 target = frame.at(0u);
    const u32 input = frame.at(4u);
    call(rt, ctx, 0x089AB370u, {target, source});
    call(rt, ctx, 0x089A6B34u, {input, extra});
    const u32 object = word(rt, target);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA50C4u});
    call(rt, ctx, 0x089ABDCCu, {object, input});
    call(rt, ctx, guest::holder_destroy, {input});
    call(rt, ctx, guest::holder_destroy, {target});
}

} // namespace st_089A1F58
} // namespace gt::game

GT_DECOMP(0x089A1F58u, gt::game::st_089A1F58::func_089A1F58, gt::ReturnKind::Word);
GT_DECOMP(0x089A32C4u, gt::game::st_089A1F58::func_089A32C4, gt::ReturnKind::Word);
GT_DECOMP(0x089A361Cu, gt::game::st_089A1F58::func_089A361C, gt::ReturnKind::Word);
GT_DECOMP(0x089A3FECu, gt::game::st_089A1F58::func_089A3FEC, gt::ReturnKind::Word);
GT_DECOMP(0x089A41A8u, gt::game::st_089A1F58::func_089A41A8, gt::ReturnKind::Word);
GT_DECOMP(0x089A4250u, gt::game::st_089A1F58::func_089A4250, gt::ReturnKind::Word);
GT_DECOMP(0x089A5314u, gt::game::st_089A1F58::func_089A5314, gt::ReturnKind::Word);
GT_DECOMP(0x089A7E14u, gt::game::st_089A1F58::func_089A7E14, gt::ReturnKind::Word);
GT_DECOMP(0x089A8F34u, gt::game::st_089A1F58::func_089A8F34, gt::ReturnKind::Word);
GT_DECOMP(0x089A91D4u, gt::game::st_089A1F58::func_089A91D4, gt::ReturnKind::Word);
GT_DECOMP(0x089AA1C0u, gt::game::st_089A1F58::func_089AA1C0, gt::ReturnKind::Word);
GT_DECOMP(0x089AC020u, gt::game::st_089A1F58::func_089AC020, gt::ReturnKind::Word);
