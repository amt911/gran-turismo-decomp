// Structured rewrites of functions from 08A954B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A954B8 {

using namespace gt::game::structured;

namespace {

// The object held at `operand`, asked through its virtual +0x3C; a null one is reported first.
static u32 operand_value_101(Runtime &rt, AllegrexContext &ctx, u32 operand) {
    const u32 object = word(rt, operand);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB2328u});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Copies an 8-byte value to `to`, leaving its two words in `low` and `high`.
static void copy_pair_101(Runtime &rt, u32 from, u32 to, u32 &low, u32 &high) {
    low = word(rt, from);
    high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}

} // namespace

} // namespace st_08A954B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A954B8;

// Allocates a 0x18-byte object, constructs it from the signed byte in a1 and hands it to `self` (a0) through 0x08A76AB4.
GT_FUNCTION(0x08A96060u, func_08A96060, Word, (Game &game, Ptr<Object_08808608> self, u32 a1)) {
    const u32 number = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    Frame frame(game, 0x20u);
    const Ptr<Object_08A95A6C> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A95AAC(game, block, number);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

// Method (result, -, args): makes a boolean object from what args[0] answers through virtual +0x30, hands it to `result`
// and returns `result`.
GT_FUNCTION(0x08A97ACCu, func_08A97ACC, Word, (Game &game, Ptr<Object_08A9737C> a0, u32, Ptr<Object_08A97ACC_2> a2)) {
    const Ptr<Object_08A9737C> result = a0;
    const Ptr<Object_08A97ACC_2> args = a2;
    Frame frame(game, 0x20u);
    const u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x30u, {object}).v0;
    const u32 holder = frame.at(0u);
    adhoc_new_bool_object(game, holder, answer);
    func_08A76ABC(game, result, holder);
    gt_core_holder_destroy(game, holder);
    return result;
}

// Sets up `object`: runs its virtual +0x108 with a temporary string, stores a new weakly held handle at +0x38, registers three
// handlers and then each entry of a constant table of 0xC-byte entries, up to the sentinel. Returns the sentinel.
GT_FUNCTION(0x08A97FF8u, func_08A97FF8, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x90u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CB2310u, frame.at(1u));
    call_address(game, method, {object, text});
    const u32 characters = word(game, text);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x08A97C30u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A978D4u);
    func_08B878E8(game, object, 0x08CB2318u, 0x08A974C8u, 0x08A974C8u);

    const u32 table = frame.at(8u);
    for (u32 offset = 0u; offset < 0x60u; offset += 4u) put(game, table + offset, word(game, 0x08C8F98Cu + offset));
    for (Ptr<Object_08A97FF8_entry> entry = table; word(game, entry->f0) != word(game, 0x08CF6FDCu); ++entry) {
        func_08C2DB60(game, object, entry->f0, address_of(entry->f4));
    }
    return word(game, 0x08CF6FDCu);
}

// Binary search over the items at table+0x14, indices [t0, t1), for the 64-bit key a3:a2 that each item answers through
// virtual +0x50. Returns the index, or -1.
GT_FUNCTION(0x08A986F4u, func_08A986F4, Word, (Game &game, Ptr<Object_08A986F4> table, Ptr<Object_08A986F4>, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 key_low = a2;
    const u32 key_high = a3;
    u32 first = a4;
    u32 last = a5;
    Frame frame(game, 0x30u);
    while (first != last) {
        const u32 middle = first + static_cast<u32>(signed_of(last - first) / 2);
        const u32 item = table->f14[middle];
        if (item == 0u) gt_core_null_object_check(game);
        const GuestResult both = call_virtual(game, item, 0x50u, {item});
        const u32 low = both.v0;
        const u32 high = both.v1;
        if (low == key_low && high == key_high) {
            return middle;
        }
        if (key_high < high || (key_high == high && key_low < low)) {
            last = middle;
        } else {
            first = middle + 1u;
        }
    }
    return 0xFFFFFFFFu;
}

// Method (out, -, mode, args): calls 0x08A99CB0 on a temporary object with up to two numbers taken from args[1] and args[2]
// as `mode` (1-3) says, and gives `out` an integer object with the result (-1 for any other mode).
GT_FUNCTION(0x08A99E1Cu, Array_indexOf, Word, (Game &game, u32 a0, Ptr<Object_0881E0AC_3> a1, u32 a2, Ptr<Object_08808608> a3)) {
    const u32 out = a0;
    const u32 mode = a2;
    const Ptr<Object_08808608> args = a3;
    Frame frame(game, 0x30u);
    u32 value = 0xFFFFFFFFu;
    if (mode == 2u) {
        const u32 source = frame.at(8u);
        func_08A98674(game, source, a1);
        const Ptr<Object_08A99CB0> target = word(game, source);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 first = operand_value_101(game.rt, game.ctx, args + 4u);
        value = func_08A99CB0(game, target, args, first, 0xFFFFFFFFu);
        gt_core_holder_destroy(game, source);
    } else if (mode == 3u) {
        const u32 source = frame.at(4u);
        func_08A98674(game, source, a1);
        const Ptr<Object_08A99CB0> target = word(game, source);
        if (target == 0u) gt_core_null_object_check(game);
        const u32 first = operand_value_101(game.rt, game.ctx, args + 4u);
        const u32 second = operand_value_101(game.rt, game.ctx, args + 8u);
        value = func_08A99CB0(game, target, args, first, second);
        gt_core_holder_destroy(game, source);
    } else if (mode == 1u) {
        const u32 source = frame.at(0xCu);
        func_08A98674(game, source, a1);
        const Ptr<Object_08A99CB0> target = word(game, source);
        if (target == 0u) gt_core_null_object_check(game);
        value = func_08A99CB0(game, target, args, 0u, 0xFFFFFFFFu);
        gt_core_holder_destroy(game, source);
    }
    const u32 holder = frame.at(0u);
    adhoc_new_integer_object(game, holder, value);
    if (out != holder) gt_core_holder_reset(game, out, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

// Refills the vector of smart pointers at self+0x14 from the object at *a1: resizes it to the count of virtual +0x7C, then
// sets each element to what virtual +0x84 makes for its index.
GT_FUNCTION(0x08A9ACC8u, func_08A9ACC8, Word, (Game &game, Ptr<Object_08A987EC> a0, Ptr<Object_08A9ACC8_1> a1)) {
    u32 result = 0u;
    const Ptr<Object_08A987EC> self = a0;
    const Ptr<Object_08A9ACC8_1> source = a1;
    Frame frame(game, 0x30u);
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, object, 0x7Cu, {object}).v0;
    const Ptr<Object_089E8408_current> elements = address_of(self->f14);
    const u32 blank = frame.at(0u);
    func_08A76AA0(game, blank);
    const Ptr<Object_08BF0C9C_1> begin = elements->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = elements->f0[1u];
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (count < size) {
        func_08B85798(game, elements, begin + count * 4u, address_of(end->f0[0u].f0));
    } else {
        func_08B85F30(game, elements, end, count - size, blank);
    }
    result = gt_core_holder_destroy(game, blank);

    const u32 item = frame.at(4u);
    for (u32 index = 0u; index != count; ++index) {
        object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x84u, {item, object, index});
        const Ptr<Object_08A9ACC8_element> element = elements->f0[0u] + index * 4u;
        if (element != item) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(element), word(game, item));
        result = gt_core_holder_destroy(game, item);
    }
    return result;
}

// (destination, owner, target*, source*, three more): if the object at target's +0x30 has a non-empty list, links the two objects
// and has 0x08A64008 build a result that is assigned to `destination`, which is returned.
GT_FUNCTION(0x08A9C1C0u, func_08A9C1C0, Void, (Game &game, u32 a0, Ptr<Object_08A9BED4> a1, Ptr<Object_08808608> a2, Ptr<Object_08A9C1C0_3> a3, u32 a4, u32 a5, u32 a6)) {
    const u32 destination = a0;
    const Ptr<Object_08A9BED4> owner = a1;
    const Ptr<Object_08808608> target = a2;
    const Ptr<Object_08A9C1C0_3> source = a3;
    const u32 first_extra = a4;
    const u32 second_extra = a5;
    const u32 third_extra = a6;
    Frame frame(game, 0x40u);
    func_08A76AA0(game, destination);
    Ptr<Object_08A90BF4> receiver = target->f0[0u];
    if (receiver == 0u) {
        return;
    }
    const Ptr<Object_08A9C1C0_list_owner> list_owner = receiver->f30;
    if (list_owner == 0u) gt_core_null_object_check(game);
    const u32 list_begin = list_owner->f1C;
    const u32 list_end = list_owner->f20;
    if ((signed_of(list_end - list_begin) >> 2) == 0) {
        return;
    }
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if (func_08A7BDBC(game, object) == 0u) {
        object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        func_08A7BE18(game, object, owner->f34);
    }
    receiver = target->f0[0u];
    if (receiver == 0u) gt_core_null_object_check(game);
    func_08A90BF4(game, receiver, source->f0);

    const u32 context = frame.at(4u);
    func_08A62AB8(game, context);
    const Ptr<Object_08A61584> block = word(game, context);
    if (block == 0u) gt_core_null_object_check(game);
    const u32 built = frame.at(0u);
    func_08A64008(game, built, block, target, first_extra, second_extra, third_extra);
    if (destination != built) gt_core_holder_reset(game, destination, word(game, built));
    gt_core_holder_destroy(game, built);
    gt_core_holder_destroy(game, context);
}

} // namespace gt::game

