// Structured rewrites of functions from 089A43E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A43E8 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `data` (header 0xC bytes before, count at data - 4) unless it is the shared empty one.
static void release_string_065(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// One step of the owner's sub-state (+0x1C) on the child at `child_offset`: starts it (virtual +0x1B0) once, then
// tells whether the sub-state is 1 and the child (if any) has flag 0x40000 of +0x60 clear.
static bool child_done_065(Runtime &rt, AllegrexContext &ctx, u32 owner, u32 child_offset) {
    if (word(rt, owner + 0x1Cu) == 0u) {
        const u32 child = word(rt, owner + child_offset);
        put(rt, owner + 0x1Cu, 1u);
        if (child != 0u) call_virtual(rt, ctx, child, 0x1B0u, {child});
    }
    if (word(rt, owner + 0x1Cu) != 1u) return false;
    const u32 child = word(rt, owner + child_offset);
    return child == 0u || (word(rt, child + 0x60u) & 0x40000u) == 0u;
}

} // namespace

} // namespace st_089A43E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089A43E8;

// Returns the word at `offset` of the object in a0, read while holding the lock at 0x08CF4994.
static u32 locked_field_065(Game &game, u32 object, u32 offset) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
    const u32 value = word(game, object + offset);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
    return value;
}

// When a2 > 0: asks the item held at *a3 (virtual +0xC) for a string, looks it up with the object 0x089A354C gives,
// wraps the answer in a new bool object and stores that in the holder a0.
GT_FUNCTION(0x089A43E8u, MRootWindow_existGpbBinary, Void, (Game &game, u32 owner, Ptr<Object_0880B184_2> a1, u32 count, Ptr<Object_089A43E8_3> holder)) {
    Frame frame(game, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 text = frame.at(0x4u);
    const u32 source = frame.at(0x8u);
    const u32 result = frame.at(0xCu);
    func_089A354C(game, source, a1);
    const Ptr<Object_0880BEB0_1> unit = word(game, source);
    if (unit == 0u) gt_core_null_object_check(game);
    const u32 item = holder->f0;
    if (item == 0u) gt_core_null_object_check(game);
    call_virtual(game, item, 0xCu, {text, item});
    const u32 found = func_089A32C4(game, unit, text);
    adhoc_new_bool_object(game, result, found);
    const u32 object = word(game, result);
    if (owner != result) gt_core_holder_reset(game, owner, object);
    gt_core_holder_destroy(game, result);
    release_string_065(game.rt, game.ctx, word(game, text), frame.at(0x0u));
    gt_core_holder_destroy(game, source);
}

// When a2 > 0: takes a string from the first argument object (*a3, virtual +0xC), looks it up in the unit made from a1,
// and stores in the holder a0 an object built from the result (0x08A44D9C) or, when there is none, from 0x08CF6ED8.
GT_FUNCTION(0x089A44F0u, MRootWindow_getGpbBinary, Void, (Game &game, u32 out, Ptr<Object_0880B184_2> source, u32 count, Ptr<Object_089A44F0_3> arguments)) {
    Frame frame(game, 0x40u);
    if (signed_of(count) <= 0) return;
    const u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 text = frame.at(0x10u);
    call_virtual(game, object, 0xCu, {text, object});
    const u32 unit_holder = frame.at(0xCu);
    func_089A354C(game, unit_holder, source);
    const Ptr<Object_0880BEB0_1> unit = word(game, unit_holder);
    if (unit == 0u) gt_core_null_object_check(game);
    const u32 kind = frame.at(0x1u);
    const u32 detail = frame.at(0x14u);
    const Ptr<Object_0880D054_2> found = func_089A3348(game, unit, text, kind, detail);
    gt_core_holder_destroy(game, unit_holder);
    const u32 detail_value = word(game, detail);
    u32 made;
    if (found == 0u) {
        made = frame.at(0x8u);
        func_08A44960(game, made, 0x08CF6ED8u);
    } else {
        made = frame.at(0x4u);
        func_08A44D9C(game, made, found, detail_value, u8_at(game, kind));
    }
    if (out != made) gt_core_holder_reset(game, out, Ptr<Object_08808608>(made)->f0[0u]);
    gt_core_holder_destroy(game, made);
    release_string_065(game.rt, game.ctx, word(game, text), frame.at(0x0u));
}

// When *a2 is set and the map at a0 + 0x16C passes the 0x08BF63A8 check: finds the string key a1 (inserting a default
// record if missing) and assigns *a2 to the holder at +0x14 of the record.
GT_FUNCTION(0x089A54A0u, func_089A54A0, Word, (Game &game, Ptr<Object_089A4250> self, Ptr<Object_08808608> key, Ptr<Object_089A54A0_2> output)) {
    Ptr<Object_08B5F174> result = 0u;
    Frame frame(game, 0x40u);
    const u32 wanted = output->f0;
    if (wanted == 0u) {
        return wanted;
    }
    const Ptr<Object_0896BF44> map = address_of(self->f16C);
    const u32 first = func_08BF63A8(game, map, key);
    const u32 end = self + 0x170u;
    if (first != end) return first;
    Ptr<Object_08B5F174> record = func_08BF6308(game, map, key); result = record;
    bool insert = record == end;
    if (!insert) {
        const Ptr<Object_08838DA8_1> text = key->f0[0u];
        const u32 length = word(game, text - 0xCu);
        const Ptr<Object_08838DA8_1> record_text = record->f10.f0;
        const u32 record_length = word(game, record_text - 0xCu);
        const u32 shorter = record_length < length ? record_length : length;
        s32 order = signed_of(length - record_length);
        const Ptr<Object_08B5F174> compared = gt_libc_memcmp(game, text, record->f10.f0, shorter); result = compared;
        if (compared != 0u) order = signed_of(compared);
        insert = order < 0;
    }
    if (insert) {
        const u32 fallback = frame.at(0x4u);
        const u32 entry = frame.at(0x10u);  // {key string, holder}
        const u32 built = frame.at(0x14u);
        gt_core_holder_copy_2(game, fallback, 0x08CF6ED8u);
        func_08B88F44(game, entry, key);
        func_089FE2F0(game, built, fallback);
        record = func_08BF76A8(game, map, record, entry);
        gt_core_holder_destroy(game, built);
        release_string_065(game.rt, game.ctx, word(game, entry), frame.at(0x0u));
        result = gt_core_holder_destroy(game, fallback);
    }
    const Ptr<Object_08808608> target = record + 0x14u;
    if (output != target) return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(target), output->f0);
    return result;
}

// Empties the tree at a0 + 0x16C: destroys the nodes from the root and resets the header.
GT_FUNCTION(0x089A56E0u, func_089A56E0, Void, (Game &game, Ptr<Object_08968668> a0)) {
    const Ptr<Object_08BF7980> tree = address_of(a0->f16C);
    const u32 header = a0 + 0x170u;
    Frame frame(game, 0x10u);
    func_08BF7980(game, tree, tree->f8);
    tree->f10 = header;
    tree->f14 = 0u;
    tree->fC = header;
    tree->f8 = 0u;
}

// Constructor of the object in a0: base init, vtables, flags at +0x138, an empty list at +0x13C and two empty trees
// at +0x154 and +0x16C.
GT_FUNCTION(0x089A5BCCu, func_089A5BCC, Void, (Game &game, Ptr<Object_08968668> object)) {
    Frame frame(game, 0x20u);
    func_089A2528(game, pointer_cast<Object_089A2528>(object));
    object->f0 = 0x08CBAD20u;
    object->f38 = 0x08CBAF78u;
    object->f120 = 0u;
    object->f124 = 0u;
    func_08B85EB8(game, object + 0x128u, 0x08CA4F10u, frame.at(0x0u));

    const u32 empty_text = 0x08D74FDCu;
    u32 flags = word(game, object + 0x138u);
    flags = with_bit_field(flags, 0u, 0u, 4u) | 0x10u;
    flags = with_bit_field(flags, 0u, 5u, 2u);
    put(game, object + 0x138u, flags);
    object->f128.f8 = empty_text;
    const Ptr<Object_08BF5ADC> list = address_of(object->f13C);
    object->f128.f0[1u] = empty_text;
    put(game, object + 0x134u, 0u);
    const u32 option = u8_at(game, 0x08CF38F0u);
    list->f0 = list;
    flags = with_bit_field(flags, option, 7u, 1u) | 0x100u;
    flags = with_bit_field(flags, 0u, 9u, 1u);
    put(game, object + 0x138u, flags);
    list->f4 = list;
    object->f144 = 0u;
    object->f148 = 0u;
    object->f14C = 0u;
    func_089F09DC(game, address_of(object->f150), 0x08CF6ED8u);

    const Ptr<Object_08BF738C> first_tree = object + 0x154u;
    const Ptr<Object_08BF7980> second_tree = address_of(object->f16C);
    const u32 first_header = object + 0x158u;
    const u32 second_header = object + 0x170u;
    first_tree->f14 = 0u;
    first_tree->f10 = first_header;
    first_tree->f4 = 0u;
    first_tree->f8 = 0u;
    first_tree->fC = first_header;
    second_tree->f10 = second_header;
    second_tree->f4 = 0u;
    second_tree->f14 = 0u;
    second_tree->f8 = 0u;
    second_tree->fC = second_header;
    const u32 state = object->f110 | 1u;
    object->f110 = state;
    func_0896A824(game, pointer_cast<Object_08808D54>(object), 0u);
    const u32 options = object->f60 | 8u;
    object->f60 = options;
}

// Returns the word at +0x18 of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A6EA4u, func_089A6EA4, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x18u);
}

// Returns the word at +0x1C of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A6F38u, func_089A6F38, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x1Cu);
}

// Returns the word at +0x14 of the object in a0, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A70D4u, func_089A70D4, Word, (Game &game, u32 object)) {
    return locked_field_065(game, object, 0x14u);
}

// Under the lock, advances the state (+0x18) of the owner a0 when the child being waited on (+0x20, then +0x24) is
// done, mirrors it to +0x38 and, unless it reached 3, calls 0x089A8978(a1, the object 0x089A717C gave).
GT_FUNCTION(0x089A7414u, func_089A7414, Void, (Game &game, Ptr<Object_089A6C20> owner, Ptr<Object_08809BB0_1> context)) {
    {
        Frame frame(game, 0x20u);
        const Ptr<Object_08808D54> object = func_089A717C(game, owner);
        if (object == 0u) return;
        gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
        u32 state = owner->f18;
        if (state == 0u) {
            if (child_done_065(game.rt, game.ctx, owner, 0x20u)) {
                state = 1u;
                owner->f18 = state;
                owner->f1C = 0u;
            } else {
                state = owner->f18;
            }
        } else if (state == 2u) {
            if (child_done_065(game.rt, game.ctx, owner, 0x24u)) {
                state = 3u;
                owner->f1C = 2u;
                owner->f18 = state;
            } else {
                state = owner->f18;
            }
        }
        owner->f38 = state;
        if (state != 3u) func_089A8978(game, context, object);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
}

} // namespace gt::game
