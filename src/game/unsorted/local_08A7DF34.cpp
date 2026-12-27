// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 checked(Game &game, u32 pointer, u32 message) {
    if (pointer == 0u) gt_core_null_object_check(game);
    return pointer;
}

} // namespace

// 0x08A7DF34 (result = a0, source = a1): joins one or more values of `source` into `result`. The word pair at
// source->+0 / +4 is a vector of pointers whose element count (difference >> 2) decides: fewer than 2 (the small
// path) builds a temporary with func_08A5D438(sp + 0x14) and func_08A7D710(sp + 0x18, result, sp + 0x14, source)
// and, when the temporary at sp + 0x14 exists, hands it (func_08A5D444) to func_08A7DE18 with the value at
// sp + 0x18; a count of exactly 1 uses func_08A7DA34 into sp + 0x14 with the temporary at sp + 0x18 instead.
// Otherwise func_08A759BC(source) gives the count: a vector of that many pointers is allocated
// (func_08A5BC20, page 0x08A696E4), filled by func_08C251D0 and defaulted to 0x08CF6FDC, its elements 1..n-1
// built from source 0..n-2 by func_08A759E0 / func_08A6A23C; func_08A76744(sp + 0x28) and func_08A76AA0(sp + 0x14)
// wrap it, func_08A7DBB0 writes `result`, func_08A76AB4(sp + 0x18, 0x08CF6ED8) and func_08A7C28C decide whether the
// last value (func_08A759E0(sp + 0xC)) equals the global at 0x08CF6FA0 (func_08A7D24C on the value at sp + 0x18) or must
// be built again from source and assigned to the value at sp + 0x18 (func_08A7DE18), then every temporary and
// the vector are released and v0 is the last call's result (the vector's word count when its begin pointer is null).
GT_FUNCTION(0x08A7DF34u, func_08A7DF34, Void, (Game &game, Ptr<Object_08808D54> result, Ptr<Object_08808608> source)) {
    Frame frame(game, 0x70u);

    const u32 temporary = frame.at(0x14u);
    const u32 other = frame.at(0x18u);
    const s32 elements = (static_cast<s32>(source->f0[1u]) - static_cast<s32>(source->f0[0u])) >> 2;
    if (static_cast<u32>(elements) < 2u) {
        func_08A5D438(game, temporary);
        func_08A7D710(game, other, result, temporary, source);
        u32 first = word(game, temporary);
        const Ptr<Object_08808D54> second = word(game, other);
        if (first != 0u) {
            if (second == 0u) {
                gt_core_null_object_check(game);
                first = word(game, temporary);
            }
            const u32 value = func_08A5D444(game, checked(game, first, 0x08CB1358u));
            func_08A7DE18(game, second, value);
        }
        gt_core_holder_destroy(game, other);
        gt_core_holder_destroy(game, temporary);
        return;
    }

    const u32 size = func_08A759BC(game, pointer_cast<Object_08A759BC>(source));
    const u32 bytes = size * 4u;
    if (size == 1u) {
        // The one-element shape: the same join with the temporaries in the other order.
        func_08A5D438(game, other);
        func_08A7DA34(game, temporary, result, other, source);
        u32 first = word(game, other);
        const Ptr<Object_08808D54> second = word(game, temporary);
        if (first != 0u) {
            if (second == 0u) {
                gt_core_null_object_check(game);
                first = word(game, other);
            }
            const u32 value = func_08A5D444(game, checked(game, first, 0x08CB1358u));
            func_08A7DE18(game, second, value);
        }
        gt_core_holder_destroy(game, temporary);
        gt_core_holder_destroy(game, other);
        return;
    }

    const u32 scratch = frame.at(4u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    const u32 block = func_08A5BC20(game, bytes, 4u);
    put(game, frame.at(0x24u), block + bytes);
    put(game, frame.at(0x1Cu), block);
    put(game, frame.at(0x20u), block);
    func_08A696E4(game, scratch);
    func_08C251D0(game, block, size, scratch);
    func_08A69D68(game, scratch);
    const Ptr<Object_08808608> begin_built = word(game, frame.at(0x1Cu));
    put(game, frame.at(0x20u), begin_built + bytes);
    func_08A6A23C(game, begin_built, 0x08CF6FDCu);

    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(size - 1u); ++index) {
        const Ptr<Object_08808608> element = word(game, frame.at(0x1Cu)) + (index + 1u) * 4u;
        func_08A759E0(game, frame.at(0x10u), pointer_cast<Object_08A759E0_1>(source), index);
        func_08A6A23C(game, element, frame.at(0x10u));
        func_08A69D68(game, frame.at(0x10u));
    }

    const u32 range = frame.at(0x28u);
    func_08A76744(game, range, frame.at(0x1Cu));
    func_08A76AA0(game, temporary);
    func_08A7DBB0(game, result, temporary, range);
    func_08A76AB4(game, other, 0x08CF6ED8u);
    if (func_08A7C28C(game, other, temporary) != 0u) {
        func_08A759E0(game, frame.at(0xCu), pointer_cast<Object_08A759E0_1>(source), size - 1u);
        const u32 shared = word(game, 0x08CF6FA0u);
        const u32 built = word(game, frame.at(0xCu));
        func_08A69D68(game, frame.at(0xCu));
        if (built != shared) {
            const Ptr<Object_08808D54> target = checked(game, word(game, other), 0x08CB1360u);
            func_08A759E0(game, frame.at(8u), pointer_cast<Object_08A759E0_1>(source), size - 1u);
            func_08A7DE18(game, target, frame.at(8u));
            func_08A69D68(game, frame.at(8u));
        } else {
            func_08A7D24C(game, checked(game, word(game, frame.at(0x18u)), 0x08CB1360u));
        }
    }

    gt_core_holder_destroy(game, other);
    gt_core_holder_destroy(game, temporary);
    func_08A75A88(game, range);
    func_08C24F04(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));

    const u32 begin = word(game, frame.at(0x1Cu));
    if (begin != 0u) func_08A5BC54(game, begin);
}

} // namespace gt::game
