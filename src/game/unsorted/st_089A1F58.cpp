// Structured rewrites of functions from 089A1F58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object (argument 0), pointer to a name word (argument 1): answers 1 when the object at +0x150 accepts the name. Otherwise a holder is
// looked up through 0x089C9C34 and 0x089C677C answers for it.
GT_FUNCTION(0x089A32C4u, func_089A32C4, Word, (Game &game, Ptr<Object_0880BEB0_1> self, Ptr<Object_089A32C4_1> name)) {
    Frame frame(game, 0x20u);
    const u32 object = self->f150;
    if (object != 0u && func_089F0B0C(game, object, name->f0) != 0u) {
        return 1u;
    }
    const u32 holder = frame.at(0u);
    func_089C9C34(game, holder);
    const Ptr<Object_089C677C> found = word(game, holder);
    if (found == 0u) gt_core_null_object_check(game);
    const u32 answer = func_089C677C(game, found, name);
    gt_core_holder_destroy(game, holder);
    return answer;
}

// Argument 1 goes to 0x089A354C, argument 2 is a count, argument 3 a pair of objects: with a count of 2 or more, the float each object
// returns from virtual +0x54 is passed (by address) to 0x0896A9C4 together with two zeroed words.
GT_FUNCTION(0x089A361Cu, func_089A361C, Void, (Game &game, u32, Ptr<Object_0880B184_2> source, s32 count, Ptr<Object_089A361C_3> pair)) {
    Frame frame(game, 0x40u);
    if (count < 2) return;
    const u32 holder = frame.at(0u);
    func_089A354C(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const float first_value = call_slot(game, first, 0x54u, {first}).f0;
    const Ptr<Object_089A361C_second> second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const float second_value = call_pointer(game, second->f0->f54, {second}).f0;
    put_float(game, frame.at(8u), first_value);
    put_float(game, frame.at(4u), second_value);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_0896A9C4(game, object, frame.at(0x10u), frame.at(0xCu), frame.at(8u), frame.at(4u));
    gt_core_holder_destroy(game, holder);
}

// Object (argument 0), result holder (argument 1), key (argument 2): looks the key up in the map at +0x154. When the entry holds a live
// value, stores what 0x089FE2E0 makes of it in the holder and answers 1, else 0.
GT_FUNCTION(0x089A41A8u, func_089A41A8, Word, (Game &game, Ptr<Object_089A41A8> self, Ptr<Object_08808608> result, Ptr<Object_08808608> key)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089A41A8_entry> entry = func_08BF6204(game, address_of(self->f154), key);
    if (entry == self + 0x158u) {
        return 0u;
    }
    const Ptr<Object_089A41A8_value> value = entry->f14;
    if (value == 0u || value->f4 == 0u) {
        return 0u;
    }
    const u32 input = frame.at(0u);
    const u32 made = frame.at(4u);
    put(game, input, value);
    func_089FE2E0(game, made, input);
    if (result != made) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), word(game, made));
    gt_core_holder_destroy(game, made);
    return 1u;
}

// Object (argument 0): answers whether 0x08BF63A8 on the container at +0x16C returns something other than the address at +0x170.
GT_FUNCTION(0x089A4250u, func_089A4250, Word, (Game &game, Ptr<Object_089A4250> self, Ptr<Object_08808608> a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08BF63A8(game, address_of(self->f16C), a1);
    return found != self + 0x170u ? 1u : 0u;
}

// Object (argument 0): empties the tree at +0x154: 0x08BF738C takes its root, then the header links point back at itself.
GT_FUNCTION(0x089A5314u, func_089A5314, Void, (Game &game, Ptr<Object_08968668> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08BF738C> tree = self + 0x154u;
    const u32 header = self + 0x158u;
    func_08BF738C(game, tree, tree->f8);
    tree->f10 = header;
    tree->f14 = 0u;
    tree->fC = header;
    tree->f8 = 0u;
}

// Object (argument 0), a value (argument 1): when 0x089A717C accepts them, calls 0x089A7C80 and then waits while 0x089A6EA4 answers 2.
GT_FUNCTION(0x089A7E14u, func_089A7E14, Void, (Game &game, Ptr<Object_089A6C20> object, Ptr<Object_08809BB0_1> value)) {
    Frame frame(game, 0x10u);
    if (func_089A717C(game, object) == 0u) return;
    func_089A7C80(game, object, value);
    while (func_089A6EA4(game, object) == 2u) {
        func_08B1A844(game);
        func_089C4558(game, 1u);
    }
}

// Object (argument 0): once 0x089A8EA8 agrees, with no current element (+0x5C < 0) runs virtual +0x140; with an element whose floats +8
// and +0xC are both positive, runs virtual +0x13C and then virtual +0x144 with the element.
GT_FUNCTION(0x089A8F34u, func_089A8F34, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    u32 result = 0u;
    bool has_element = false;
    Ptr<Vector4> current = 0u;
    {
        Frame frame(game, 0x10u);
        if ((result = func_089A8EA8(game, self)) == 0u) return result;
        const s32 index = signed_of(bits(self->f18.f44));
        if (index >= 0) {
            const Ptr<Vector4> element = self->f18.f40 + static_cast<u32>(index) * 16u;
            if (!(0.0f < element->z) || !(0.0f < element->w)) return element;
            call_virtual(game, self, 0x13Cu, {self});
            has_element = true;
        }
    }
    const Ptr<Object_08988F44_answer> table = self->f0;
    if (has_element) {
        current = self->f18.f40 + bits(self->f18.f44) * 16u;
        return call_table(game, table, 0x144u, {self, current}).v0;
    } else {
        return call_table(game, table, 0x140u, {self}).v0;
    }
}

// Mode (argument 0), id (argument 1): with id 0xFFFF, mode 1 runs 0x08B28DCC on seven names (last to first) and tail-calls 0x08A92114;
// mode 0 runs 0x08B28DC4 on the same names, first to last. Anything else does nothing.
GT_FUNCTION(0x089A91D4u, func_089A91D4, Word, (Game &game, u32 mode, u32 id)) {
    {
        Frame frame(game, 0x10u);
        if (mode != 1u && mode != 0u) {
            return 1u;
        }
        if (id != 0xFFFFu) return 0xFFFFu;
        if (mode == 1u) {
            for (u32 text = 0x08CF4ACCu; text >= 0x08CF49DCu; text -= 0x28u) func_08B28DCC(game, text);
        } else {
            for (u32 text = 0x08CF49DCu; text != 0x08CF4ACCu; text += 0x28u) func_08B28DC4(game, text);
        }
    }
    if (mode == 1u) {
        return func_08A92114(game, 0x08CF49C0u, 0x08CA5070u, 0x180u, 0x089A88C4u, 0x089B2E88u, 0x089A88E8u);
    } else {
        return func_08B28DC4(game, 0x08CF4ACCu);
    }
}

// Argument 1 goes to 0x089AB370, argument 2 is a count, argument 3 goes to 0x089A6B34: with a count of exactly 1, passes the two objects
// they make to 0x089ABDCC and releases both holders.
GT_FUNCTION(0x089AC020u, MRenderContext_appendRootTransition, Word, (Game &game, u32, u32 source, u32 count, u32 extra)) {
    Frame frame(game, 0x20u);
    if (count != 1u) return 1u;
    const u32 target = frame.at(0u);
    const u32 input = frame.at(4u);
    func_089AB370(game, target, source);
    func_089A6B34(game, input, extra);
    const Ptr<Object_08809BB0_1> object = word(game, target);
    if (object == 0u) gt_core_null_object_check(game);
    func_089ABDCC(game, object, input);
    gt_core_holder_destroy(game, input);
    return gt_core_holder_destroy(game, target);
}

} // namespace gt::game
