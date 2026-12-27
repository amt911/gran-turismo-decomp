// Functions from 08A30000 on, in address order.
#include "gt/types/0881.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Reads up to 16 member records (0x98 bytes each) of the ad hoc matching, stores four fields of each (64-bit id, text, integer, bool)
// in a new object per member through its names, and assigns the list to `result`. Returns the count when there is no member.
GT_FUNCTION(0x08A3013Cu, MPDINetwork_getAdHocMatchingMemberList, Word, (Game &game, u32 result)) {
    Frame frame(game, 0xA00u);
    const u32 base = frame.at(0u);
    put(game, frame.at(0x9A8u), result);
    put(game, frame.at(0x9A0u), base);
    const Ptr<Object_08B2F44C> matching = func_08B09A04(game, word(game, 0x08CF6648u));
    const u32 count = func_08B2FC48(game, matching, base + 0x20u, 0x10u, 1u, 1u);
    if (static_cast<s32>(count) <= 0) return count;
    const Ptr<Object_08808608> list = base + 0x1Cu;
    func_08A98C1C(game, list, count);

    const u32 last = count - 1u;
    put(game, frame.at(0x9A4u), last * 4u);
    Frame entries_frame(game, (last * 4u + 0x22u) & ~0xFu);
    const u32 entries = entries_frame.at(0u);
    put(game, frame.at(0x9ACu), entries);
    if (last != 0xFFFFFFFFu) {
        for (u32 i = 0u; i < count; ++i) func_08A6BA44(game, entries + i * 4u);
    }

    const Ptr<Object_08808608> boolean_value = base + 8u;
    const Ptr<Object_08808608> element_value = base + 4u;
    u32 index = 0u;
    do {
        const u32 offset = index * 4u;
        const Ptr<Object_08808608> entry = entries + offset;
        const Ptr<Object_08A3013C_record> record = base + 0x20u + index * 0x98u;

        const u32 id_member = func_08A6BBE8(game, entry, 0x08CAC7BCu);
        const Ptr<Object_08808608> id_value = base + 0x18u;
        put(game, frame.at(0x9B0u), offset);
        adhoc_new_long_object(game, id_value, 0u, record->f0, record->f4);
        if (id_member != id_value) gt_core_holder_reset(game, id_member, id_value->f0[0u]);
        gt_core_holder_destroy(game, id_value);

        const u32 name_member = func_08A6BBE8(game, entry, 0x08CAC7C4u);
        const Ptr<Object_08A3013C_text> text = base + 0x10u;
        const Ptr<Object_08808608> name_value = base + 0x14u;
        func_08B85EB8(game, pointer_cast<Object_08B85EB8>(text), address_of(record->f10), base + 1u);
        func_08A6D2D4(game, name_value, pointer_cast<Object_08808608>(text));
        if (name_member != name_value) gt_core_holder_reset(game, name_member, name_value->f0[0u]);
        gt_core_holder_destroy(game, name_value);

        const u32 characters = text->f0;
        const u32 string_header = characters - 0xCu;
        if (string_header != 0x08D74FD0u) {
            if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, string_header);
        }

        const u32 number_member = func_08A6BBE8(game, entry, 0x08CAC7D0u);
        const Ptr<Object_08808608> number_value = base + 0x0Cu;
        adhoc_new_integer_object(game, number_value, record->f8);
        if (number_member != number_value) gt_core_holder_reset(game, number_member, number_value->f0[0u]);
        gt_core_holder_destroy(game, number_value);

        const u32 flag_member = func_08A6BBE8(game, entry, 0x08CAC7D8u);
        adhoc_new_bool_object(game, boolean_value, record->f90);
        if (flag_member != boolean_value) gt_core_holder_reset(game, flag_member, boolean_value->f0[0u]);
        gt_core_holder_destroy(game, boolean_value);

        const Ptr<Object_0881B068> holder = list->f0[0u];
        const u32 element = holder->f0[1u].f0 + word(game, frame.at(0x9B0u));
        func_08A76ABC(game, element_value, entry);
        if (element != element_value) gt_core_holder_reset(game, element, element_value->f0[0u]);
        gt_core_holder_destroy(game, element_value);

        ++index;
    } while (index != count);

    const u32 target = word(game, frame.at(0x9A8u));
    if (target != list) gt_core_holder_reset(game, target, list->f0[0u]);
    const u32 first = word(game, frame.at(0x9ACu));
    const u32 end = first + word(game, frame.at(0x9A4u)) + 4u;
    if (first != end) {
        u32 at = end - 4u;
        while (true) {
            gt_core_holder_destroy(game, at);
            if (word(game, frame.at(0x9ACu)) == at) break;
            at -= 4u;
        }
    }
    return gt_core_holder_destroy(game, list);
}

// Builds an object describing the ad-hoc matching object held at *holder_pointer (name looked up in the engine) and stores it in the
// shared holder `out`. Nothing is done when count is not positive or the lookup fails.
GT_FUNCTION(0x08A30594u, MPDINetwork_getAdHocMatchingSharedObject, Void, (Game &game, u32 out, u32, u32 count, Ptr<Object_08A30594_3> holder_pointer)) {
    Frame frame(game, 0x200u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08B2F44C> engine = func_08B09A04(game, word(game, 0x08CF6648u));
    const u32 holder = holder_pointer->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 name = call_virtual(game, holder, 0x3Cu, {holder}).v0;
    if (func_08B2F8A4(game, engine, name, frame.at(0x30u)) == 0u) return;
    const u32 builder = frame.at(0x28u);
    func_08A6BA44(game, builder);

    const auto store_member = [&game](u32 slot, Ptr<Object_08808608> temporary) {
        if (slot != temporary) gt_core_holder_reset(game, slot, temporary->f0[0u]);
        gt_core_holder_destroy(game, temporary);
    };

    u32 slot = func_08A6BBE8(game, builder, 0x08CAC7ECu);
    adhoc_new_integer_object(game, frame.at(0x24u), word(game, frame.at(0x30u)));
    store_member(slot, frame.at(0x24u));

    const u32 nickname = word(game, frame.at(0x34u));  // reloaded at each use, as the original does
    if (nickname != 0u) {
        slot = func_08A6BBE8(game, builder, 0x08CAC7F0u);
        func_08A950D0(game, frame.at(0x20u), frame.at(0xD8u), word(game, frame.at(0x34u)), 0x10u);
        store_member(slot, frame.at(0x20u));
    } else {
        slot = func_08A6BBE8(game, builder, 0x08CAC7F0u);
        func_08A76AAC(game, frame.at(0x1Cu), 0x08CF6ED8u);
        store_member(slot, frame.at(0x1Cu));
    }

    slot = func_08A6BBE8(game, builder, 0x08CAC7F8u);
    adhoc_new_integer_object(game, frame.at(0x18u), word(game, frame.at(0x34u)));
    store_member(slot, frame.at(0x18u));

    slot = func_08A6BBE8(game, builder, 0x08CAC800u);
    const u32 made = frame.at(0x10u);
    const u32 part = frame.at(0x14u);
    func_08B85EB8(game, made, frame.at(0x48u), frame.at(1u));
    func_08A6D2D4(game, part, made);
    store_member(slot, part);
    const u32 data = word(game, made);
    if (data - 0xCu != 0x08D74FD0u) {
        const u32 references = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, data - 0xCu);
    }

    slot = func_08A6BBE8(game, builder, 0x08CAC80Cu);
    adhoc_new_long_object(game, frame.at(0xCu), 0u, word(game, frame.at(0x38u)), word(game, frame.at(0x3Cu)));
    store_member(slot, frame.at(0xCu));

    slot = func_08A6BBE8(game, builder, 0x08CAC820u);
    func_08A83160(game, frame.at(8u), 0u, word(game, frame.at(0xD0u)), word(game, frame.at(0xD4u)));
    store_member(slot, frame.at(8u));

    const u32 copy = frame.at(4u);
    func_08A76ABC(game, copy, builder);
    if (out != copy) gt_core_holder_reset(game, out, word(game, copy));
    gt_core_holder_destroy(game, copy);
    gt_core_holder_destroy(game, builder);
}

GT_FUNCTION(0x08A308C0u, MPDINetwork_isAdHocMatchingRunning, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const Ptr<Object_08A308C0_record> record = func_08B09A04(game, word(game, 0x08CF6648u));
    adhoc_new_bool_object(game, slot, ~record->fC >> 31);
    {
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A30D18u, MNetworkInterface_isCableConnected, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0;
        u32 slot = frame.at(0x0u);
        adhoc_new_bool_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A30E48u, MNetworkInterface_isWirelessSwitchOn, Word, (Game &game, u32 slot)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 value = func_08B31960(game);
    adhoc_new_bool_object(game, sp, value);
    if (slot != sp) gt_core_holder_reset(game, slot, word(game, sp));
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A30EE0u, MNetworkInterface_getUPnPConfig, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0;
        u32 slot = frame.at(0x0u);
        adhoc_new_bool_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

// --- 0x08A30F24 (frame 0x70): a0 = a scope object (compared with the frame slot 0x2C). Looks a name up in a table (0x08B31D40); the three members of the
// record at +0x14 of the object built at sp + 0x2C get a flag/string pair (found) or empty values (not found), each assigned through a frame temporary.
GT_FUNCTION(0x08A30F24u, MNetworkInterface_getProxy, Word, (Game &game, u32 scope)) {
    Frame frame(game, 0x70u);
    put8(game, frame.at(0x4), 0u);
    put(game, frame.at(0x28), 0u);
    const u32 found = func_08B31D40(game, 0x08D69170u, frame.at(4), frame.at(0x30), 0x20u, frame.at(0x28));
    func_08A98C1C(game, frame.at(0x2C), 3u);
    // assignment of a member through a frame temporary
    auto assign = [&](u32 member, u32 slot, auto &&fill) {
        fill();
        if (member != frame.at(slot)) gt_core_holder_reset(game, member, word(game, frame.at(slot)));
    };
    // drop one reference of the string whose data pointer is on the frame
    auto release_string = [&](u32 slot, u32 free_argument) {
        const u32 data = word(game, frame.at(slot));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 refs = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
            if (!(static_cast<s32>(refs) > 0)) func_08B8542C(game, header);
        }
    };
    u32 last_slot;
    if (found != 0u) {
        const u32 flag = u8_at(game, frame.at(4));
        const u32 first_member = word(game, word(game, frame.at(0x2C)) + 0x14u);
        assign(first_member, 0x24u, [&] { adhoc_new_bool_object(game, frame.at(0x24), flag); });
        gt_core_holder_destroy(game, frame.at(0x24));
        const Ptr<Object_08A30F24_record> record = word(game, frame.at(0x2C));
        const u32 flag_again = u8_at(game, frame.at(4));
        const u32 second_member = record->f14 + 4u;
        const Ptr<u8> text = flag_again != 0u ? frame.at(0x30) : 0x08C8E67Cu;
        assign(second_member, 0x20u, [&] {
            func_08B85EB8(game, frame.at(0x1C), text, frame.at(3));
            func_08A6D2D4(game, frame.at(0x20), frame.at(0x1C));
        });
        gt_core_holder_destroy(game, frame.at(0x20));
        release_string(0x1Cu, frame.at(1));
        const u32 flag_last = u8_at(game, frame.at(4));
        const u32 last_value = word(game, frame.at(0x28));
        const u32 third_member = word(game, word(game, frame.at(0x2C)) + 0x14u) + 8u;
        assign(third_member, 0x18u, [&] { adhoc_new_integer_object(game, frame.at(0x18), flag_last == 0u ? 0u : last_value); });
        last_slot = 0x18u;
    } else {
        const u32 first_member = word(game, word(game, frame.at(0x2C)) + 0x14u);
        assign(first_member, 0x14u, [&] { adhoc_new_bool_object(game, frame.at(0x14), 0u); });
        gt_core_holder_destroy(game, frame.at(0x14));
        const u32 second_member = word(game, word(game, frame.at(0x2C)) + 0x14u) + 4u;
        assign(second_member, 0x10u, [&] {
            func_08B85EB8(game, frame.at(0xC), 0x08C8E67Cu, frame.at(2));
            func_08A6D2D4(game, frame.at(0x10), frame.at(0xC));
        });
        gt_core_holder_destroy(game, frame.at(0x10));
        release_string(0xCu, frame.at(0));
        const u32 third_member = word(game, word(game, frame.at(0x2C)) + 0x14u) + 8u;
        assign(third_member, 0x08u, [&] { adhoc_new_integer_object(game, frame.at(0x08), 0u); });
        last_slot = 0x08u;
    }
    gt_core_holder_destroy(game, frame.at(last_slot));
    if (scope != frame.at(0x2C)) gt_core_holder_reset(game, scope, word(game, frame.at(0x2C)));
    return gt_core_holder_destroy(game, frame.at(0x2C));
}

GT_FUNCTION(0x08A315F0u, func_08A315F0, Word, (Game &game)) {
    return word(game, 0x08CF6668u);
}

GT_FUNCTION(0x08A315FCu, func_08A315FC, Word, (Game &game)) {
    return func_08A315F0(game);
}

GT_FUNCTION(0x08A31604u, func_08A31604, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6668u, answer);
    return result;
}

GT_FUNCTION(0x08A31628u, func_08A31628, Word, (Game &game)) {
    put(game, 0x08CF6668u, 0u);
    return ((0x08CF6668u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A31634u, func_08A31634, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6654u, 0x08CAC9CCu, 0x1Cu, 0x08A31604u, 0x08A31CB0u, 0x08A31628u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A31690u, func_08A31690, Word, (Game &game, u32 out, Ptr<Object_08A31690_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A315FC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A316FCu, func_08A316FC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A31704u, func_08A31704, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A3170Cu, func_08A3170C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A31714u, func_08A31714, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

// 0x08A317C8: jal 0x08A76AB4(a0, 0x08CF6ED8); then tail 0x08A3171C(a0, a1).
GT_FUNCTION(0x08A317C8u, func_08A317C8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, a0, 0x08CF6ED8u);
    }
    return func_08A3171C(game, a0, a1);
}

// 0x08A31808 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A3171C(a0, a1).
GT_FUNCTION(0x08A31808u, func_08A31808, Word, (Game &game, Ptr<Object_08808608> object, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A3171C(game, object, second);
}

GT_FUNCTION(0x08A31880u, func_08A31880, Void, (Game &game, Ptr<Object_08A31880> self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CD14C0u;
    }
    self->f18 = 0u;
    self->f14 = 0u;
}

GT_FUNCTION(0x08A31908u, func_08A31908, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A31880> object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08A31880(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A31A88u, func_08A31A88, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A31908(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A31AC8u, MHttp3_init, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        u32 out = a0;
        u32 slot = frame.at(0x0u);
        adhoc_new_integer_object(game, slot, 0u);
        if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
        return gt_core_holder_destroy(game, slot);
    }
}

GT_FUNCTION(0x08A31CBCu, func_08A31CBC, Word, (Game &game)) {
    return word(game, 0x08CF6684u);
}

GT_FUNCTION(0x08A31CC8u, func_08A31CC8, Word, (Game &game)) {
    return func_08A31CBC(game);
}

GT_FUNCTION(0x08A31CD0u, func_08A31CD0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6684u, answer);
    return result;
}

GT_FUNCTION(0x08A31CF4u, func_08A31CF4, Word, (Game &game)) {
    put(game, 0x08CF6684u, 0u);
    return ((0x08CF6684u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A31D00: 0x08A76ACC(a0) then the vtable 0x08CD15D0 at +0.
GT_FUNCTION(0x08A31D00u, func_08A31D00, Word, (Game &game, Ptr<Object_08A31D00> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD15D0u;
    return 0x08CD15D0u;
}

GT_FUNCTION(0x08A31D30u, func_08A31D30, Void, (Game &game, Ptr<Object_08A31D00> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD15D0u;
}

GT_FUNCTION(0x08A31D60u, func_08A31D60, Void, (Game &)) {
}

GT_FUNCTION(0x08A31D68u, func_08A31D68, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6670u, 0x08CACACCu, 0x14u, 0x08A31CD0u, 0x08A320B8u, 0x08A31CF4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A31DC4u, func_08A31DC4, Word, (Game &game, u32 out, Ptr<Object_08A31DC4_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A31CC8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A31EDCu, func_08A31EDC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A31EE4u, func_08A31EE4, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A31EECu, func_08A31EEC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A31EF4u, func_08A31EF4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A31EFCu, func_08A31EFC, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A31E30(game, out, source);
}

GT_FUNCTION(0x08A31F3Cu, func_08A31F3C, Word, (Game &game, Ptr<Object_08808608> object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A31E30(game, object, argument_value);
}

GT_FUNCTION(0x08A31F7Cu, func_08A31F7C, Word, (Game &game, Ptr<Object_08A31D00> self)) {
    self->f0 = 0x08CD15D0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A31F8Cu, func_08A31F8C, Word, (Game &game, Ptr<Object_08A31D00> self)) {
    self->f0 = 0x08CD15D0u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A31F9Cu, func_08A31F9C, Void, (Game &game, Ptr<Object_08A31D00> self)) {
    self->f0 = 0x08CD15D0u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08A32174 with other constants:
GT_FUNCTION(0x08A320C4u, func_08A320C4, Word, (Game &game, Ptr<Object_08808608> destination)) {
    Frame frame(game, 0x20u);
    if (word(game, 0x08D77158u) == 0u) {
        const Ptr<Object_08A31D00> created = func_08A5BC20(game, 0x14u, 0x4u);
        func_08A31D30(game, created);
        put(game, 0x08D77158u, created);
        gt_core_object_retain(game, created);
        func_08A9DD14(game, frame.at(0u));
        const Ptr<Object_08A9BACC> first = word(game, frame.at(0u));
        if (first == 0u) gt_core_null_object_check(game);
        func_08A9BACC(game, first, 0x08C1AA80u);
        gt_core_holder_destroy(game, frame.at(0u));
    }
    put(game, frame.at(4u), word(game, 0x08D77158u));
    return func_08A76AB4(game, destination, frame.at(4u));
}

// 0x08A32174 (a0 = the destination): the global at 0x08D77158 is created on first use (0x08A5BC20 of 0x14 bytes, 0x08A31D30 on it,
// stored, 0x08A5BA28, 0x08A9DD14 into a frame slot; that slot, when zero, gets 0x08A5BB7C with 0x08CACB38; 0x08A9BACC with 0x08C1AA80;
// then 0x08A5B9EC). Its word is then copied into a frame slot and 0x08A76AB4 answers with the destination.
GT_FUNCTION(0x08A32174u, func_08A32174, Void, (Game &game, Ptr<Object_08808608> destination)) {
    Frame frame(game, 0x20u);
    if (word(game, 0x08D77158u) == 0u) {
        const Ptr<Object_08A31D00> created = func_08A5BC20(game, 0x14u, 0x4u);
        func_08A31D30(game, created);
        put(game, 0x08D77158u, created);
        gt_core_object_retain(game, created);
        func_08A9DD14(game, frame.at(0u));
        const Ptr<Object_08A9BACC> first = word(game, frame.at(0u));
        if (first == 0u) gt_core_null_object_check(game);
        func_08A9BACC(game, first, 0x08C1AA80u);
        gt_core_holder_destroy(game, frame.at(0u));
    }
    put(game, frame.at(4u), word(game, 0x08D77158u));
    func_08A76AB4(game, destination, frame.at(4u));
}

GT_FUNCTION(0x08A32224u, func_08A32224, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A32174(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A32264u, func_08A32264, Word, (Game &game)) {
    return word(game, 0x08CF66A0u);
}

GT_FUNCTION(0x08A32270u, func_08A32270, Word, (Game &game)) {
    return func_08A32264(game);
}

GT_FUNCTION(0x08A32278u, func_08A32278, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF66A0u, answer);
    return result;
}

GT_FUNCTION(0x08A3229Cu, func_08A3229C, Word, (Game &game)) {
    put(game, 0x08CF66A0u, 0u);
    return ((0x08CF66A0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3233Cu, func_08A3233C, Word, (Game &game, Ptr<Object_08A3233C> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<s32>(a0->f4) > 0 ? 1u : 0u;
    return kept_v1 != 0u ? a0 + 8u : 0u;
}

// func_08A32350(this, a, b) -> whether a fresh 3108-byte object (func_08B62344, func_08B515FC(a, b)) kept
// at +0x42C, set up with +0x18 and the callbacks 0x08A32D14 / 0x08A32F9C / 0x08A32618 (func_08B51740),
// gets 0 from func_08B51D60; the object is then deleted (virtual +0x4) and +0x42C cleared.
GT_FUNCTION(0x08A32350u, func_08A32350, Void, (Game &game, Ptr<Object_08A32350> self, u32 a, u32 b)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08B51508> object = static_cast<u32>(func_08B62344(game, 3108u));
    (void)func_08B515FC(game, object, a, b);
    self->f42C = object;
    (void)func_08B51740(game, object, self + 24u, 0x08A32D14u, 0x08A32F9Cu, 0x08A32618u);
    const bool done = func_08B51D60(game, self->f42C) == 0u;
    const Ptr<Object_08B51508> kept = self->f42C;
    if (kept != 0u) (void)call_slot(game, kept, 4u, {kept});
    self->f42C = 0u;
}

GT_FUNCTION(0x08A32404u, func_08A32404, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF668Cu, 0x08CACB74u, 0x430u, 0x08A32278u, 0x08A32D08u, 0x08A3229Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A32460u, func_08A32460, Word, (Game &game, u32 out, Ptr<Object_08A32460_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A32270(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A324CCu, func_08A324CC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A324D4u, func_08A324D4, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A324DCu, func_08A324DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A324E4u, func_08A324E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A32598u, func_08A32598, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A324EC(game, out, source);
}

GT_FUNCTION(0x08A325D8u, func_08A325D8, Word, (Game &game, Ptr<Object_08808608> object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A324EC(game, object, argument_value);
}

// func_08A32618(this, a1, a2): a temporary holder (on the stack) is filled by func_08A40C24(holder, this[0x40C] - 4), func_08A322A8(this, a1, a2) runs and func_08A5B9EC(holder) destroys the holder;
// v0 is that last call's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
GT_FUNCTION(0x08A32618u, func_08A32618, Word, (Game &game, Ptr<Object_08A322A8> self, Ptr<u8> a1, u32 a2)) {
    Frame frame(game, 0x20u);
    func_08A40C24(game, frame.at(0u), self->f40C - 4u);
    func_08A322A8(game, self, a1, a2);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A327A4u, func_08A327A4, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A32598(game, frame.at(0u), a1);
    const Ptr<Object_08A327A4_object> object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A40C24(game, frame.at(4u), address_of(object->f14));
    {
        u32 source = frame.at(4u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A32824(this): deleting destructor — vtable 0x08CB8AC8, the owned object +0x42C (virtual +0x4), the
// vector +0x420 (func_08B876E0, freed), the holder +0x14, base func_08A780B0, 1072 bytes.
GT_FUNCTION(0x08A32824u, func_08A32824, Void, (Game &game, Ptr<Object_08A32824> self)) {
    self->f0 = 0x08CB8AC8u;
    Frame frame(game, 0x20u);
    const Ptr<Object_08A32824_owned> owned = self->f42C;
    if (owned != 0u) (void)call_slot(game, owned, 4u, {owned});
    self->f42C = 0u;
    (void)func_08B876E0(game, self->f420.f0, self->f420.f4, frame.at(0u));
    const u32 begin = self->f420.f0;
    if (begin != 0u)
        (void)func_08A5BC54(game, begin);
    (void)gt_core_holder_destroy(game, address_of(self->f14));
    (void)func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    func_08A5BC54(game, self);
}

// 0x08A328D4 (a0 = self): stores its vtable, deletes the owned object at +0x42C through the vtable's slot 4, then
// clears the vector at +0x420 (the storage at +0x420 is released through 0x08B876E0 and 0x08A5BC54) and finishes
// with 0x08A5B9EC on +0x14 and 0x08A780B0 on self. v0 = the last call's answer.
GT_FUNCTION(0x08A328D4u, func_08A328D4, Word, (Game &game, Ptr<Object_08A32824> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CB8AC8u;
    const Ptr<Object_08A32824_owned> owned = self->f42C;
    if (owned != 0u) {
        const Ptr<Object_08A328D4_vtable> vtable = owned->f0;
        low_word_before(game, vtable); call_address(game, vtable->f4, {owned});
    }
    self->f42C = 0u;
    func_08B876E0(game, self->f420.f0, self->f420.f4, frame.at(0u));
    const u32 begin = self->f420.f0;
    if (begin != 0u) func_08A5BC54(game, begin);
    gt_core_holder_destroy(game, address_of(self->f14));
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A32974 (a0 = object): store the vtable, release a0+0x42C through its second virtual, free the
// a0+0x420 array, release a0+0x14 and call 0x08A780B0(a0); v0 = that last call's result.
GT_FUNCTION(0x08A32974u, func_08A32974, Word, (Game &game, Ptr<Object_08A32824> self)) {
    Frame frame(game, 0x20u);
    self->f0 = 0x08CB8AC8u;
    const Ptr<Object_08A32824_owned> inner = self->f42C;
    if (inner != 0u) call_slot(game, inner, 4u, {inner});
    self->f42C = 0u;
    const Ptr<Object_08A32974_array> array = address_of(self->f420);
    func_08B876E0(game, array->f0, array->f4, frame.at(0));
    const u32 base = array->f0;
    if (base != 0u) func_08A5BC54(game, base);
    gt_core_holder_destroy(game, address_of(self->f14));
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A32A40u, func_08A32A40, Void, (Game &game, Ptr<Object_08A32824> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CB8AC8u;
    func_08A431F8(game, address_of(self->f14));
    func_08A32A14(game, self + 0x18u, address_of(self->f14));
    self->f42C = 0u;
}

GT_FUNCTION(0x08A32A94u, func_08A32A94, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A32824> object = func_08A5BC20(game, 0x430u, 0x4u);
    func_08A32A40(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A32AE4u, func_08A32AE4, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A32A94(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Fills a set from a list of key/value name pairs (0-terminated), then appends the finished entry to the vector at self+0x408
// and marks self ready.
GT_FUNCTION(0x08A32D14u, func_08A32D14, Word, (Game &game, Ptr<Object_08A32D14> self, Ptr<u8> name, u32 pairs)) {
    Frame frame(game, 0x60);
    const u32 sp = frame.at(0);
    const Ptr<Object_08A32D14_list> list = address_of(self->f408);
    put(game, sp + 0x20, self);
    put(game, sp + 0x24, list);
    func_08A40C24(game, sp + 0x14, list->f4 - 4);
    func_08A431F8(game, sp + 0x18);
    const Ptr<Object_08A418CC> set = word(game, sp + 0x14);
    if (set == 0) gt_core_null_object_check(game);
    const auto release = [&](Ptr<Object_08A32D14_holder_release> holder, u32 flag) {
        const u32 text = holder->f0;
        if (text - 0xC != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, text - 4, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, text - 0xC);
    };
    func_08B85EB8(game, sp + 0x10, name, sp + 5);
    func_08A42F54(game, set, sp + 0x10, sp + 0x18);
    release(sp + 0x10, sp + 2);
    for (u32 offset = 0; word(game, pairs + offset) != 0; offset += 8) {
        func_08A431F8(game, sp + 0x1C);
        const Ptr<Object_08A32D14_entry> entry = word(game, sp + 0x1C);
        if (entry == 0) gt_core_null_object_check(game);
        func_08B85EB8(game, sp + 0xC, word(game, pairs + offset + 4), sp + 4);
        func_08B855E0(game, address_of(entry->f44), sp + 0xC);
        release(sp + 0xC, sp + 1);
        const Ptr<Object_08A430A8> target = word(game, sp + 0x18);
        if (target == 0) gt_core_null_object_check(game);
        func_08B85EB8(game, sp + 8, word(game, pairs + offset), sp + 3);
        func_08A430A8(game, target, sp + 8, sp + 0x1C);
        release(sp + 8, sp);
        gt_core_holder_destroy(game, sp + 0x1C);
    }
    const Ptr<Object_08A32D14_vector> vector = word(game, sp + 0x24);
    u32 end = vector->f4;
    const u32 capacity = vector->f8;
    const Ptr<Object_08A32D14_owner> owner = word(game, sp + 0x20);
    if (end != capacity) {
        if (end != 0) {
            func_08A40C24(game, end, sp + 0x18);
            end = word(game, word(game, sp + 0x24) + 4);
        }
        put(game, word(game, sp + 0x24) + 4, end + 4);
    } else {
        func_08C1ABE0(game, word(game, sp + 0x24), owner->f40C, sp + 0x18);
    }
    const Ptr<Object_08A32D14_done> done = word(game, sp + 0x20);
    done->f0 = 1;
    done->f8 = 0;
    done->f4 = 0;
    gt_core_holder_destroy(game, sp + 0x18);
    return gt_core_holder_destroy(game, sp + 0x14);
}

GT_FUNCTION(0x08A3309Cu, func_08A3309C, Word, (Game &game)) {
    return word(game, 0x08CF66BCu);
}

GT_FUNCTION(0x08A330A8u, func_08A330A8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF66BCu, answer);
    return result;
}

GT_FUNCTION(0x08A330CCu, func_08A330CC, Word, (Game &game)) {
    put(game, 0x08CF66BCu, 0u);
    return ((0x08CF66BCu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A330D8u, func_08A330D8, Word, (Game &game)) {
    return func_08A3309C(game);
}

// 0x08A330E0: 0x08A76ACC(self), then the 0x08CD1900 vtable is installed (left in v0) and self+0x14..self+0x1F are cleared.
GT_FUNCTION(0x08A330E0u, func_08A330E0, Void, (Game &game, Ptr<Object_08A330E0> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08A330E0_tail> tail = address_of(self->f14);  // the asm's a0: the eight bytes at self+0x14 are cleared through it
    self->f0 = 0x08CD1900u;
    put8(game, tail + 3u, 0u);
    self->f1C = 0u;
    tail->f0 = 0u;
    tail->f4 = 0u;
    tail->f2 = 0u;
    tail->f6 = 0u;
}

GT_FUNCTION(0x08A33140u, func_08A33140, Void, (Game &)) {
}

// Leaf, a0 = record: returns a time-like sum of the bytes at +0x18 (x 0x36EE80), +0x19 (x 0xEA60, added to a 64-bit
// accumulator), +0x17 (x 0x05265C00), the word at +0x1C (x 0x10624DD3) and the byte at +0x1A (x 1016), all as signed 64-bit
// products (Allegrex mult / madd), folded into v0 as the emitter does it.
GT_FUNCTION(0x08A33148u, func_08A33148, Word, (Game &game, Ptr<Object_08A33148> record)) {
    const u32 a = record->f18;
    const s32 w = static_cast<s32>(record->f1C);
    const u32 b = record->f1A;
    const u32 c = record->f19;
    const u32 d = record->f17;
    const u64 product_a = static_cast<u64>(a) * 0x0036EE80u;
    const u32 low_a = static_cast<u32>(product_a);
    const s64 product_w = static_cast<s64>(w) * static_cast<s64>(0x10624DD3u);
    const u32 high_w = static_cast<u32>(static_cast<u64>(product_w) >> 32);
    const u32 scaled = ((b << 7) - (b << 2) + b) << 3;
    const u64 acc1 = ((static_cast<u64>(high_w) << 32) | scaled) + static_cast<u64>(c) * 0xEA60u;
    const u32 low1 = static_cast<u32>(acc1);
    const u32 high1 = static_cast<u32>(acc1 >> 32);
    const u64 acc2 = ((static_cast<u64>(high1) << 32) | low_a) + static_cast<u64>(d) * 0x05265C00u;
    const u32 low2 = static_cast<u32>(acc2);
    const u32 sign = static_cast<u32>(w >> 31);
    const u32 high_term = static_cast<u32>(static_cast<s32>(high_w) >> 6);
    return high_term - sign + low1 + low2;
}

GT_FUNCTION(0x08A331CCu, func_08A331CC, Word, (Game &game, Ptr<Object_08A33148> a0)) {
    return func_08A33148(game, a0);
}

// 0x08A33228 (a0 = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence: the dividend minus 7 times the quotient the 0x92492493 magic and the two arithmetic shifts give.
GT_FUNCTION(0x08A33228u, func_08A33228, Word, (Game &game, Ptr<Object_08A33228> a0)) {
    Frame frame(game, 0x10u);
    const u32 dividend = func_08B1B40C(game, address_of(a0->f14)) + 0x2u;
    const s64 product = static_cast<s64>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<u64>(product) >> 32);
    const u32 quotient = static_cast<u32>(static_cast<s32>((high + dividend)) >> 2u) - static_cast<u32>(static_cast<s32>(dividend) >> 31u);
    return dividend - ((quotient << 3) - quotient);
}

GT_FUNCTION(0x08A33274u, func_08A33274, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF66A8u, 0x08CACCA4u, 0x20u, 0x08A330A8u, 0x08A33FA0u, 0x08A330CCu);
    }
    return 0xFFFFu;
}

// 0x08A332D0 (a0 = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence and the remainder indexes the word table at 0x08CDED2C.
GT_FUNCTION(0x08A332D0u, func_08A332D0, Word, (Game &game, Ptr<Object_08A331D4> a0)) {
    Frame frame(game, 0x10u);
    const u32 dividend = func_08B1B40C(game, address_of(a0->f14)) + 0x2u;
    const s64 product = static_cast<s64>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<u64>(product) >> 32);
    const u32 quotient = static_cast<u32>(static_cast<s32>((high + dividend)) >> 2u) - static_cast<u32>(static_cast<s32>(dividend) >> 31u);
    const u32 remainder = dividend - ((quotient << 3) - quotient);
    return word(game, 0x08CDED2Cu + (remainder << 2));
}

// 0x08A33330 (a0 = output object, a1 = value): a leaf that splits the value into the fixed-point digits the asm computes with the
// multu / msub pairs (multiplies by 0x31B5D43B, 0x95217CB1, 0x45E7B273 and 0x10624DD3 and subtracts 0x05265C00, 0x0036EE80, 0xEA60).
// It stores 0x76C (halfword) at +0x14, the quotients at +0x17 / +0x18 / +0x19 / +0x1A, a zero byte at +0x16 and 1000 * remainder
// at +0x1C. v0 = 1000 * remainder and v1 = the last quotient, as the asm leaves them.
GT_FUNCTION(0x08A33330u, func_08A33330, Word, (Game &game, Ptr<Object_08A33330> self, u32 value)) {
    // HI:LO after `msub`: the high word of the previous product with the low word replaced, minus q * divisor (signed).
    auto msub = [](u64 accumulator, u32 quotient, u32 multiplier) {
        return accumulator - static_cast<u64>(static_cast<s64>(static_cast<s32>(quotient)) * static_cast<s32>(multiplier));
    };
    const u64 first = static_cast<u64>(value) * 0x31B5D43Bu;
    const u32 q_a = static_cast<u32>(first >> 32) >> 24;
    const u32 low_a = static_cast<u32>(msub((first & 0xFFFFFFFF00000000ull) | value, q_a, 0x05265C00u));
    self->f14 = 0x76Cu;
    const u64 second = static_cast<u64>(low_a) * 0x95217CB1u;
    self->f17 = q_a;
    const u32 q_b = static_cast<u32>(second >> 32) >> 21;
    const u32 low_b = static_cast<u32>(msub((second & 0xFFFFFFFF00000000ull) | low_a, q_b, 0x0036EE80u));
    self->f18 = q_b;
    const u64 third = static_cast<u64>(low_b) * 0x45E7B273u;
    self->f16 = 0u;
    const u32 q_c = static_cast<u32>(third >> 32) >> 14;
    const u32 low_c = static_cast<u32>(msub((third & 0xFFFFFFFF00000000ull) | low_b, q_c, 0x0000EA60u));
    self->f19 = q_c;
    const u64 fourth = static_cast<u64>(low_c) * 0x10624DD3u;
    const u32 q_d = static_cast<u32>(fourth >> 32) >> 6;
    const u32 remainder = low_c - ((((q_d << 7) - (q_d << 2)) + q_d) << 3);
    const u32 scaled = (((remainder << 7) - (remainder << 2)) + remainder) << 3;
    self->f1C = scaled;
    self->f1A = q_d;
    return scaled;
}

GT_FUNCTION(0x08A33408u, func_08A33408, Word, (Game &game, Ptr<Object_08A33330> a0, u32 a1)) {
    return func_08A33330(game, a0, a1);
}

// 0x08A3346C (a0 = self): 0x08A76ACC(self, a1, a2, a3); vtable 0x08CD1900; clears +0x17, +0x19..+0x1B, +0x18, the
// halves +0x14 / +0x16 / +0x18 / +0x1A and the word +0x1C, in the asm's order. v0 = the vtable (the earlier draft left
// the base constructor's 0x08CD3C58).
GT_FUNCTION(0x08A3346Cu, func_08A3346C, Word, (Game &game, Ptr<Object_08A330E0> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    // The asm keeps self+0x14 in a0 and self+0x18 in v1 and addresses the bytes / halves off those two.
    const Ptr<Object_08A330E0_tail> low = address_of(self->f14);
    const Ptr<Object_08A3346C_high> high = self + 0x18u;
    self->f0 = 0x08CD1900u;
    put8(game, low + 3u, 0u);
    high->f3 = 0u;
    high->f1 = 0u;
    high->f2 = 0u;
    put8(game, self + 0x18u, 0u);
    self->f14.f0 = 0u;
    self->f1C = 0u;
    low->f6 = 0u;
    low->f2 = 0u;
    low->f4 = 0u;
    return 0x08CD1900u;
}

GT_FUNCTION(0x08A33538u, func_08A33538, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A33540u, func_08A33540, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A33548u, func_08A33548, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A33550u, func_08A33550, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A33558u, func_08A33558, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A33558_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A330D8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A33718u, func_08A33718, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A33558(game, slot, object);
}

GT_FUNCTION(0x08A337A8u, func_08A337A8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A330E0> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A330E0(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// 0x08A337F8 (a0 = self, a1 = source): buffer at sp+1 (0x40 bytes) filled by 0x08ABE090 from 0x08A33148(source); then
// 0x08B85EB8(self, buffer, sp). v0 = self.
GT_FUNCTION(0x08A337F8u, func_08A337F8, Word, (Game &game, u32 self, Ptr<Object_08A33148> source)) {
    Frame frame(game, 0x60u);
    const u32 value = func_08A33148(game, source);
    const u32 buffer = frame.at(1u);
    func_08ABE090(game, value, buffer, 0x40u);
    func_08B85EB8(game, self, buffer, frame.at(0u));
    return self;
}

// 0x08A33850: a0 = self, a1 = record. 0x08B1B668 (a0 = record + 0x14) gives two words; their OR decides the path. Zero: 0x08B85EB8
// (a0 = self, a1 = 0x08C8E69C, a2 = frame + 0x11) and v0 = self. Otherwise 0x08A332D0 (a0 = record, a1 = 0x08C8E69C, a2 = frame + 0x11)
// gives s0; 0x08A331D4 (record) gives t0; the signed half at record + 0x14 and the byte at record + 0x1A go to the frame at +4 and +0
// for 0x08B3767C (a0 = frame + 0x12, a1 = 0x80, a2 = 0x08CACD28, a3 = s0, t0 = t0); then 0x08B85EB8 (self, frame + 0x12, frame + 0x10).
// v0 = self in both cases.
GT_FUNCTION(0x08A33850u, func_08A33850, Void, (Game &game, u32 self, Ptr<Object_08A331D4> record)) {
    Frame frame(game, 0xC0u);
    const u32 flag_slot = frame.at(0x11u);
    const u32 cursor = frame.at(0x12u);
    const Ptr<u8> text = 0x08C8E69Cu;
    const u64 both = func_08B1B668(game, address_of(record->f14));
    const u32 combined = static_cast<u32>(both) | static_cast<u32>(both >> 32);
    if (combined == 0u) {
        func_08B85EB8(game, self, text, flag_slot);
        return;
    }
    const u32 answer = func_08A332D0(game, record);
    const u32 s0v = answer;
    const u32 answer_2 = func_08A331D4(game, record);
    const u32 t0v = answer_2;
    put(game, frame.at(0u), record->f14.f4.f2);
    put(game, frame.at(4u), static_cast<u32>(static_cast<s32>(static_cast<s16>(record->f14.f0))));
    gt_libc_snprintf(game, cursor, 0x80u, 0x08CACD28u, s0v, t0v, u32(record->f14.f3), u32(record->f14.f4.f0), u32(record->f14.f4.f1));
    func_08B85EB8(game, self, cursor, frame.at(0x10u));
}

GT_FUNCTION(0x08A33920u, func_08A33920, Word, (Game &game, Ptr<Object_08A330E0> self)) {
    self->f0 = 0x08CD1900u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A33930u, func_08A33930, Word, (Game &game, Ptr<Object_08A330E0> self)) {
    self->f0 = 0x08CD1900u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A33940u, func_08A33940, Void, (Game &game, Ptr<Object_08A330E0> self)) {
    self->f0 = 0x08CD1900u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// The adder, written out on its own: every callee's v0 / v1 / f0 is carried on, the combined pair is also stored in
// the frame, and v0..a3 hold what the ins/ext sequence leaves when the last two calls are made. s0..s6 hold the
// original's values at each call.
GT_FUNCTION(0x08A3397Cu, MTime_toLocal, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x40u);
    const u64 left = func_08B2DFB4(game);
    func_08A33604(game, frame.at(0u), source);
    const Ptr<Object_08A3397C_holder> holder = word(game, frame.at(0u));
    if (holder == 0u) gt_core_null_object_check(game);
    const u64 right = func_08B1B668(game, address_of(holder->f14));
    gt_core_holder_destroy(game, frame.at(0u));
    func_08A337A8(game, frame.at(4u));
    const Ptr<Object_08A3397C_target> target = word(game, frame.at(4u));
    if (target == 0u) gt_core_null_object_check(game);
    const u32 low = static_cast<u32>(left) + static_cast<u32>(right);
    const u32 high = (low < static_cast<u32>(left) ? 1u : 0u) + (static_cast<u32>(left >> 32) + static_cast<u32>(right >> 32));
    const u64 sum = func_08B1B740(game, low, high);
    // Each answer word is rebuilt from its two halves (net value: the word itself); v0 / v1 end as the high halves.
    high_word_before(game, static_cast<u32>(sum >> 32) >> 16u);
    put(game, frame.at(0x10u), static_cast<u32>(sum));
    put(game, frame.at(0x14u), static_cast<u32>(sum >> 32));
    put(game, frame.at(8u), static_cast<u32>(sum));
    put(game, frame.at(0xCu), static_cast<u32>(sum >> 32));
    target->f18 = static_cast<u32>(sum >> 32);
    target->f14 = static_cast<u32>(sum);
    if (self != frame.at(4u)) gt_core_holder_reset(game, self, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08A33FACu, MTime_ctime, Word, (Game &game, u32 out, u32 incoming_a1)) {
    Frame frame(game, 0x30u);
    func_08A33604(game, frame.at(0x4u), incoming_a1);
    const Ptr<Object_08A331D4> object = word(game, frame.at(0x4u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A33850(game, frame.at(8u), object);
    func_08A6D2D4(game, frame.at(12u), frame.at(8u));
    u32 release_arg = frame.at(8u);
    if (out != frame.at(12u)) {
        release_arg = word(game, frame.at(12u));
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, frame.at(12u));
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    return gt_core_holder_destroy(game, frame.at(0x4u));
}

} // namespace gt::game
