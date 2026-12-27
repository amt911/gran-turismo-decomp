// Functions from 089BC000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089BCC48u, func_089BCC48, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76D3Cu + 0x8u);
    func_08BE9B60(game, 0x08D76D3Cu, argument_value);
}

GT_FUNCTION(0x089BCC98u, func_089BCC98, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BFF624(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089BCE00u, func_089BCE00, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BFF624(game);
    }
    func_089BCCDC(game, object);
}

// 0x089BA9B4(self) builds a string at frame[4]; when it answered, 0x089BCE20(&frame[4], self, answer, 0x08CA5DA4) sets it,
// 0x089BAF40(self, &frame[4]) consumes it, and the string it left is released when it is not the shared empty body 0x08D74FD0
// (one reference dropped by 0x08B60804, the body freed by 0x08B8542C when that was the last).
GT_FUNCTION(0x089BCF5Cu, func_089BCF5C, Void, (Game &game, Ptr<Object_08808D54> self)) {
    {
        Frame frame(game, 0x20u);
        const Ptr<Object_08808D54> built = func_089BA9B4(game, self);
        if (built != 0u) {
            func_089BCE20(game, frame.at(4u), self, built, 0x08CA5DA4u);
            func_089BAF40(game, self, frame.at(4u));
            const u32 value = word(game, frame.at(4u));
            const u32 body = value - 0xCu;
            if (body != 0x08D74FD0u) {
                const u32 references = func_08B60804(game, value - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) func_08B8542C(game, body);
            }
        }
    }
}

// 089BCFF0: with a1's +0x3C object carrying a +4 word, one call on the object; else two calls, the second with the sp buffer.
GT_FUNCTION(0x089BCFF0u, func_089BCFF0, Word, (Game &game, Ptr<Object_08808608> self, Ptr<Object_089BCFF0_1> a1)) {
    constexpr u32 kTable = 0x08CA5DA8u;
    {
        Frame frame(game, 0x20u);
        const Ptr<Object_08808D54> obj = a1->f3C;
        if (obj != 0u && obj->f4 != 0u) {
            func_089BCE20(game, self, obj, 0u, kTable);
        } else {
            const Ptr<u8> found = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(a1));
            func_08B85EB8(game, pointer_cast<Object_08B85EB8>(self), found, frame.at(0));
        }
    }
    return self;
}

GT_FUNCTION(0x089BD168u, func_089BD168, Void, (Game &game, Ptr<Object_089675A0> self)) {
    u32 block;
    {
        Frame frame(game, 0x10u);
        func_08A7D398(game, self);
        if (const u32 object = word(game, self + 0x40u); object != 0u) gt_core_object_release_weak(game, object);
        block = word(game, self + 0x5Cu);
        put(game, self + 0x40u, 0u);
        if (block == 0u) return;
        (void)func_08BFEDA4(game, block, Ptr<Object_08BFEDA4>(block)->f8);
    }
    func_08A5BC54(game, block);
}

// Widget initialization with argument x: the first time (flag 0x80 of +0x60) releases the cached object +0x40 and runs virtual +0x148;
// every item runs virtual +0x160; then, the first time and with flag 4, fires the script event "onInitialize" with x.
GT_FUNCTION(0x089BD330u, func_089BD330, Void, (Game &game, Ptr<Object_08968668> self, u32 x)) {
    Frame frame(game, 0x40u);
    const bool initialized = ((self->f60 >> 7) & 1u) != 0u;
    if (!initialized) {
        const u32 cached = self->f40;
        self->f60 |= 0x80u;
        if (cached != 0u) gt_core_object_release_weak(game, cached);
        self->f40 = 0u;
        call_virtual(game, self, 0x148u, {self, x});
    }
    for (Ptr<Object_089BD330_group> group = self->f44; group != 0u; group = group->f18) {
        for (Ptr<Object_089BD330_item> item = group->fC; item != 0u; item = item->f54) {
            call_virtual(game, item, 0x160u, {item, x});
        }
    }
    if (initialized || (self->f60 & 4u) == 0u) return;

    const u32 handler = frame.at(0xCu);
    const u32 key = frame.at(0x8u);
    func_08A76AA0(game, handler);
    func_08A69B3C(game, key, 0x08CA5DACu);
    func_08A7BFD0(game, pointer_cast<Object_08A7BFD0>(self), handler, key);
    func_08A69D68(game, key);
    if (word(game, handler) != 0u) {
        const u32 result = frame.at(0x10u);
        const u32 values = frame.at(0x14u);
        const u32 made = frame.at(0x4u);
        func_08A76AA0(game, result);
        func_08A76AA0(game, values);
        put(game, frame.at(0u), x);
        func_08A76AAC(game, made, frame.at(0u));
        gt_core_holder_reset(game, values, word(game, made));
        gt_core_holder_destroy(game, made);
        const Ptr<Object_089BD330_object> object = word(game, handler);
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089BD330_table> table = object->f0;
        const u32 method = table->fCC;
        low_word_before(game, table);
        high_word_before(game, method);
        call_address(game, method, {object, result, 1u, values});
        gt_core_holder_destroy(game, values);
        gt_core_holder_destroy(game, result);
    }
    gt_core_holder_destroy(game, handler);
}

// func_089BD4DC(this) -> the live object (its +0x4 set) this resolves to, cached in +0x40 (retained): none
// when virtual +0x184 says so; this itself when virtual +0x180 holds, else the parent's (+0x4C, recursively).
GT_FUNCTION(0x089BD4DCu, func_089BD4DC, Word, (Game &game, Ptr<Object_089BD4DC> self)) {
    Frame frame(game, 0x10u);
    if (call_pointer(game, self->f0->f184, {self}).v0 != 0u) {
        return 0u;
    }
    auto store_cached = [&](Ptr<Object_089BD4DC_cached> object) {
        if (object != 0u) (void)gt_core_object_retain_weak(game, object);
        if (const Ptr<Object_089BD4DC_cached> old = self->f40; old != 0u) (void)gt_core_object_release_weak(game, old);
        self->f40 = object;
    };
    const Ptr<Object_089BD4DC_cached> cached = self->f40;
    if (cached == 0u || cached->f4 == 0u) {
        if (call_pointer(game, self->f0->f180, {self}).v0 != 0u) {
            store_cached(pointer_cast<Object_089BD4DC_cached>(self));
        } else if (const u32 parent = self->f4C; parent != 0u) {
            store_cached(func_089BD4DC(game, parent));
        }
    }
    const Ptr<Object_089BD4DC_cached> result = self->f40;
    return result != 0u && result->f4 != 0u ? result.address : 0u;
}

GT_FUNCTION(0x089BD5D4u, func_089BD5D4, Word, (Game &game, u32 a0)) {
    return func_089BD4DC(game, a0);
}

GT_FUNCTION(0x089BD5DCu, func_089BD5DC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_089BD5DC_found> found = func_089BD5D4(game, a0);
    return found != 0u ? u32(found->f14C) : 0u;
}

// func_089BD608(this) -> this when the virtual +0x184(this) is non-zero; else func_08965CE0(func_089BD4DC(this)) (tail call) or 0.
GT_FUNCTION(0x089BD608u, func_089BD608, Word, (Game &game, Ptr<Object_08968668> self)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        if (call_pointer(game, self->f0->f184, {self}).v0 != 0u) {
            return self;
        }
        value = func_089BD4DC(game, pointer_cast<Object_089BD4DC>(self));
    }
    if (value == 0u) {
        return 0u;
    }
    return func_08965CE0(game, value);
}

GT_FUNCTION(0x089BD660u, func_089BD660, Word, (Game &game, Ptr<Object_08968668> a0)) {
    return func_089BD608(game, a0);
}

// Results of passed-through calls: func_089BD668 (the word at +0x14C of func_089BD4DC's result, 0 for
// null), func_0894CF58 (func_0894CF40's result + 12).
GT_FUNCTION(0x089BD668u, func_089BD668, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_089BD668_found> found = func_089BD4DC(game, a0);
    return found != 0u ? u32(found->f14C) : 0u;
}

// 0x089BD694 (a0 = the object; v0 from the last call, unchanged when there is nothing to do): with a node list at +0x5C whose first lookup 0x08BFE8D8 does not return the list's
// own head (+4), the entry (lookup + 0x14) is turned into a record (0x089FCC10 into frame +8) whose string +0x68 is copied (0x08A5D424) to frame +0xC; when that holds an object,
// its virtual +0x1C(object, frame + 0x10, frame + 4 string) fills a second record, which 0x089BA4D8(record, 0x089BD668(object)) and 0x089B8F38(record's +0x48, first record, record)
// complete; the first record's +0x68 string is then set to the constant 0x08CF6ED8 (0x08A5D414, copied back with 0x08A5BAD8 unless it is the same string). Every temporary
// string goes through 0x08A5B9EC; each null record is reported through 0x08A5BB7C and used anyway.
GT_FUNCTION(0x089BD694u, func_089BD694, Void, (Game &game, Ptr<Object_089BD694> object, u32 a1)) {
    Frame frame(game, 0x40u);
    const auto checked = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const u32 list = object->f5C;
    if (list == 0u) return;
    const Ptr<Object_089BD694_lookup> lookup = func_08BFE8D8(game, list, a1);
    if (object->f5C + 4u == lookup) return;
    const u32 first_slot = frame.at(8u);
    const u32 text_slot = frame.at(0xCu);
    const u32 record_slot = frame.at(0x10u);
    func_089FCC10(game, first_slot, address_of(lookup->f14));
    const u32 first = word(game, first_slot);
    checked(first, 0x08CA5CE4u);
    func_08A5D424(game, text_slot, first + 0x68u);
    if (word(game, text_slot) != 0u) {
        func_089BAC14(game, record_slot);
        const Ptr<Object_089BD694_target> target = word(game, text_slot);
        checked(target, 0x08CA5CA0u);
        const u32 method = target->f0->f1C;
        const u32 string = frame.at(4u);
        func_08A76AA0(game, string);
        call_pointer(game, method, {target, record_slot, string});
        gt_core_holder_destroy(game, string);
        const u32 record = word(game, record_slot);
        checked(record, 0x08CA5CB0u);
        const Ptr<Object_08809BB0_1> key = func_089BD668(game, object);
        func_089BA4D8(game, record, key);
        Ptr<Object_08808D54> again = word(game, record_slot);
        const Ptr<Object_08808D54> owner = again;
        checked(again, 0x08CA5CB0u);
        if (again == 0u) again = word(game, record_slot);
        func_089B8F38(game, owner->f48, word(game, first_slot), again);
        const u32 holder = word(game, first_slot);
        checked(holder, 0x08CA5CE4u);
        func_08A5D414(game, frame.at(0u), 0x08CF6ED8u);
        if (holder + 0x68u != frame.at(0u)) gt_core_holder_reset(game, holder + 0x68u, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
        gt_core_holder_destroy(game, record_slot);
    }
    gt_core_holder_destroy(game, text_slot);
    gt_core_holder_destroy(game, first_slot);
}

// Writes into the string holder `out` the text of entry `key` in the table at self+0x5C (empty without table or entry).
// When the entry has no text yet, builds it through a temporary object and dialog, then stores it in the entry.
GT_FUNCTION(0x089BD8ECu, func_089BD8EC, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_089BD8EC_1> out, Ptr<u32> key)) {
    Frame frame(game, 0x60u);
    const auto check_not_null = [&](u32 pointer) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const auto default_string_into = [&](Ptr<Object_08808608> slot) {
        func_08A5D414(game, slot, 0x08CF6ED8u);
        if (out != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), slot->f0[0u]);
        gt_core_holder_destroy(game, slot);
    };
    const auto string_release = [&](u32 data) {
        const u32 rep = data - 0xCu;
        if (rep == 0x08D74FD0u) return;
        const s32 old = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (old <= 0) func_08B8542C(game, rep);
    };
    const u32 table = self->f5C;
    if (table == 0u) {
        default_string_into(frame.at(4u));
        return;
    }
    const Ptr<Object_089BD8EC_found> found = func_08BFE8D8(game, table, pointer_cast<Object_08BFE8D8_1>(key));
    if (self->f5C + 4u == found) {
        default_string_into(frame.at(8u));
        return;
    }
    const u32 entry_slot = frame.at(0x14u);
    func_089FCC10(game, entry_slot, address_of(found->f14));
    u32 entry = word(game, entry_slot);
    const Ptr<Object_089BD8EC_entry_v2> first_entry = entry;
    check_not_null(entry);
    entry = word(game, entry_slot);
    const Ptr<Object_089B8F38> info = first_entry->f48;
    check_not_null(entry);
    if (out != entry + 0x68u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), Ptr<Object_089BD8EC_entry>(entry)->f68);
    if (out->f0 != 0u) {
        gt_core_holder_destroy(game, entry_slot);
        return;
    }
    func_089C9C34(game, frame.at(0x18u));
    const Ptr<Object_089B3448> context = func_089BD660(game, self);
    func_089BAC14(game, frame.at(0x1Cu));
    func_089B39DC(game, frame.at(0x20u), context);
    func_08AA4748(game, frame.at(0x10u), frame.at(0x20u));
    func_08B855E0(game, frame.at(0x20u), frame.at(0x10u));
    string_release(word(game, frame.at(0x10u)));
    func_08BEED1C(game, frame.at(0x20u), 0x08CA5DBCu, 1u);
    u32 object = word(game, entry_slot);
    check_not_null(object);
    const u32 name = func_089FC900(game, object);
    func_08B89054(game, frame.at(0x20u), name);
    object = word(game, frame.at(0x18u));
    check_not_null(object);
    func_089C843C(game, object);
    const Ptr<Object_089C72A0> sink = word(game, frame.at(0x18u));
    check_not_null(sink);
    func_089B3484(game, frame.at(0xCu), context);
    func_089C8294(game, sink, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(0xCu));
    if (func_089C9CE4(game, frame.at(0x20u), frame.at(0x1Cu)) != 0u) {
        func_089B8F38(game, info, word(game, frame.at(0x1Cu)), word(game, entry_slot));
        func_08A7D5FC(game, pointer_cast<Object_08808D54>(self), out, key);
        entry = word(game, entry_slot);
        check_not_null(entry);
        if (out != entry + 0x68u) gt_core_holder_reset(game, entry + 0x68u, out->f0);
        u32 target = word(game, frame.at(0x1Cu));
        check_not_null(target);
        call_virtual(game, target, 0x12Cu, {target});
        target = word(game, frame.at(0x1Cu));
        check_not_null(target);
        call_virtual(game, target, 0x130u, {target});
        u32 flags = self->f60;
        if ((flags & 0x20u) != 0u) {
            const Ptr<Object_089BD8EC_receiver> receiver = word(game, frame.at(0x1Cu));
            check_not_null(receiver);
            target = word(game, frame.at(0x1Cu));
            const u32 handler = receiver->f0->f150;
            check_not_null(target);
            const u32 value = func_089BB23C(game);
            call_pointer(game, handler, {receiver, value});
            flags = self->f60;
        }
        if ((flags & 0x80u) != 0u) {
            const Ptr<Object_089BD8EC_receiver_v2> receiver = word(game, frame.at(0x1Cu));
            check_not_null(receiver);
            target = word(game, frame.at(0x1Cu));
            const u32 handler = receiver->f0->f160;
            check_not_null(target);
            const u32 value = func_089BD668(game, target);
            call_pointer(game, handler, {receiver, value});
        }
    }
    object = word(game, frame.at(0x18u));
    check_not_null(object);
    func_089C83A4(game, object);
    string_release(word(game, frame.at(0x20u)));
    gt_core_holder_destroy(game, frame.at(0x1Cu));
    gt_core_holder_destroy(game, frame.at(0x18u));
    gt_core_holder_destroy(game, entry_slot);
}

// Script registration of the node class on `object`: names itself (virtual +0x108), takes a weak reference to the class handle
// (kept at +0x38), then binds its properties, constants and methods.
GT_FUNCTION(0x089BE4BCu, func_089BE4BC, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x60u);
    const u32 name = frame.at(0x4u);
    const u32 name_method = object->f0->f108;
    func_08B85EB8(game, name, 0x08CA5CB0u, frame.at(0x1u));
    call_address(game, name_method, {object, name});
    const u32 text = word(game, name);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, text - 0xCu);
    }
    const Ptr<Object_08808D54> handle = func_08A7BC7C(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    func_08B878E8(game, object, 0x08CA5DC0u, 0x089BBC34u, 0x089BBC34u);
    func_08B8D51C(game, object, 0x08CA5DC8u, 0x089BBD28u, 0u);
    func_08B8D51C(game, object, 0x08CA5DD0u, 0x089BBDB0u, 0u);
    func_08B8D51C(game, object, 0x08CA5DD8u, 0x089BBD28u, 0u);
    func_08B8D51C(game, object, 0x08CA5DE4u, 0x089BBDB0u, 0u);

    // Copies a two-word constant into the frame and gives its address.
    const auto local = [&](u32 offset, Ptr<Object_089BE4BC_source_local> source) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        put(game, frame.at(offset), first);
        put(game, frame.at(offset + 4u), second);
        return frame.at(offset);
    };
    func_08BFFA28(game, object, 0x08CA5DF0u, local(0x40u, 0x08C8CAE0u), 0u);
    const u32 upper_first = local(0x38u, 0x08C8CAD8u);
    const u32 upper_second = local(0x30u, 0x08C8CAD0u);
    func_08BFF0CC(game, object, 0x08CA5C70u, upper_first, upper_second);
    const u32 middle_first = local(0x28u, 0x08C8CAC8u);
    const u32 middle_second = local(0x20u, 0x08C8CAC0u);
    func_08BFEF50(game, object, 0x08CA5C38u, middle_first, middle_second);
    const u32 lower_first = local(0x18u, 0x08C8CAB8u);
    const u32 lower_second = local(0x10u, 0x08C8CAB0u);
    func_08BFEF50(game, object, 0x08CA5C50u, lower_first, lower_second);

    func_08B8D51C(game, object, 0x08CA5E00u, 0x089BDF0Cu, 0u);
    func_08BE6154(game, object, 0x08CA5E0Cu, 0u, 0x089BB504u);
    func_08B87108(game, object, 0x08CA5E20u, 0x089BB440u);
    func_08B87108(game, object, 0x08CA5E30u, 0x089BBE38u);
    func_08B87108(game, object, 0x08CA5E38u, 0x089BD080u);
    func_08B87108(game, object, 0x08CA5E44u, 0x089BDE34u);
    func_08B87108(game, object, 0x08CA5E58u, 0x089BD844u);
    return func_08BFFA28(game, object, 0x08CA5C44u, local(0x8u, 0x08C8CAA8u), 0u);
}

GT_FUNCTION(0x089BE7F0u, func_089BE7F0, Word, (Game &game)) {
    return word(game, 0x08CF4D74u);
}

GT_FUNCTION(0x089BE7FCu, func_089BE7FC, Word, (Game &game)) {
    return func_089BE7F0(game);
}

GT_FUNCTION(0x089BE804u, func_089BE804, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4D74u, answer);
    return result;
}

GT_FUNCTION(0x089BE828u, func_089BE828, Word, (Game &game)) {
    put(game, 0x08CF4D74u, 0u);
    return ((0x08CF4D74u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089BE834u, MMovieFace_initialize, Void, (Game &)) {
}

GT_FUNCTION(0x089BE83Cu, MMovieFace_terminate, Void, (Game &)) {
}

GT_FUNCTION(0x089BE844u, MMovieFace_preload, Void, (Game &)) {
}

GT_FUNCTION(0x089BE84Cu, MMovieFace_loadIpic, Void, (Game &)) {
}

GT_FUNCTION(0x089BE854u, MMovieFace_expandAlpha, Void, (Game &)) {
}

GT_FUNCTION(0x089BE85Cu, MMovieFace_asyncSound, Void, (Game &)) {
}

GT_FUNCTION(0x089BE864u, MMovieFace_setPause, Void, (Game &)) {
}

GT_FUNCTION(0x089BE86Cu, func_089BE86C, Void, (Game &)) {
}

GT_FUNCTION(0x089BE884u, func_089BE884, Word, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_089BE884_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089BE884_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089BE884_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089BE8C0u, func_089BE8C0, Word, (Game &game, Ptr<Object_089BE884> self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    u32 accepted = 1u;
    if (func_0897D5D0(game, address_of(self->f38), first, second) == 0u &&
        func_0897D5D0(game, address_of(self->f22C), first, second) == 0u) {
        accepted = 0u;
    }
    return accepted;
}

// func_089BE928(this, other): func_089E1F4C(this, other), then func_08A19AE4(this + 0x22C, other + 0x22C) when
// other is set (tail call).
GT_FUNCTION(0x089BE928u, func_089BE928, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_0896E9F4_1> other)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089E1F4C(game, pointer_cast<Object_089E1F4C>(self), other);
    }
    if (other == 0u) return;
    func_08A19AE4(game, address_of(self->f22C), address_of(other->f22C));
}

// 0x089BEBDC (a0 = this): the vtables at +0 and +0x38, the three sub-objects, and the zeroed flags.
GT_FUNCTION(0x089BEBDCu, func_089BEBDC, Word, (Game &game, Ptr<Object_089BE884> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_089E20D0(game, pointer_cast<Object_08966878>(self));
    self->f0 = 0x08CCA568u;
    self->f38.f0 = 0x08CCA7A8u;
    func_08A19CC0(game, self + 0x22Cu);
    func_089C15FC(game, self + 0x264u, 0x08CF6ED8u);
    put(game, self + 0x2A8u, 0xFFFFFFFFu);
    put8(game, self + 0x2ACu, 0u);
    result = func_08B28DCC(game, self + 0x2B0u);
    put8(game, self + 0x268u, 0u);
    self->f22C.fAC = 0u;
    self->f22C.fB0 = 0u;
    return result;
}

GT_FUNCTION(0x089BECC4u, func_089BECC4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089BECCCu, func_089BECCC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089BECD4u, func_089BECD4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089BECDCu, func_089BECDC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089BECE4u, func_089BECE4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089BE884> object = func_08A5BC20(game, 0x2E0u, 0x4u);
    func_089BEC50(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089BEDA0u, func_089BEDA0, Word, (Game &game, u32 out, Ptr<Object_089BEDA0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089BE7FC(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x089BEE4Cu, func_089BEE4C, Void, (Game &game, u32 out, Ptr<Object_089BEDA0_1> source)) {
    func_089E119C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089BEDA0(game, out, source);
}

// 0x089BEE8C (a1 = the key, a2 = the count, a3 = the source): with a positive count the object at *a3 decides the flag
// through its virtual slot 0x3C (non-zero answers 1; a null object trips 0x08CA5E6C); the record func_089BEE4C(frame,
// key) then gets the flag at +0x2AC (a null one trips 0x08CA5EB4) and is destroyed.
GT_FUNCTION(0x089BEE8Cu, MMovieFace_setUnUpdate, Word, (Game &game, u32, u32 key, s32 count, Ptr<Object_089BEE8C_3> source)) {
    Frame frame(game, 0x20u);
    u32 flag = 1u;
    if (count > 0) {
        const u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        flag = 0u < call_virtual(game, object, 0x3Cu, {object}).v0 ? 1u : 0u;
    }
    func_089BEE4C(game, frame.at(0u), key);
    const Ptr<Object_089BEE8C_record> record = word(game, frame.at(0u));
    if (record == 0u) gt_core_null_object_check(game);
    record->f2AC = static_cast<u8>(flag);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Under the lock at self+0x2B0: when self[0x264] is null or its slot 0x18 answers 0, func_089E0E68(self, other). Otherwise builds
// the record (0, 0, f38, f3C, x, y, x + w, y + h) from that object and func_089BEA78's rectangle and hands it to `other`.
GT_FUNCTION(0x089BEF60u, func_089BEF60, Word, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> other)) {
    Frame frame(game, 0x60u);
    const Ptr<Object_08ACD7F4_1> lock = self + 0x2B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 owned = self->f22C.f30.f8;
    if (owned == 0u || call_virtual(game, owned, 0x18u, {owned}).v0 == 0u) {
        func_089E0E68(game, self, other);
        return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
    }
    // A null object is reported and then used all the same (its table is read from address 0).
    const auto current = [&]() {
        const u32 object = self->f22C.f30.f8;
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    u32 object = current();
    call_virtual(game, object, 0x2Cu, {object});
    object = current();
    call_virtual(game, object, 0x34u, {object});
    func_089BEA78(game, self, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
    object = current();
    const float first = call_virtual(game, object, 0x38u, {object}).f0;
    object = current();
    const float second = call_virtual(game, object, 0x3Cu, {object}).f0;
    const float x = float_at(game, frame.at(0u));
    const float y = float_at(game, frame.at(4u));
    const float width = float_at(game, frame.at(8u));
    const float height = float_at(game, frame.at(0xCu));
    // When both terms are not numbers, the corner's one comes through, as in the original: not left to the compiler.
    const float right = std::isnan(x) ? x + 0.0f : x + width;
    const float bottom = std::isnan(y) ? y + 0.0f : y + height;
    const Ptr<Object_08988F44_answer> table = other->f0;
    put_float(game, frame.at(0x1Cu), second);
    put_float(game, frame.at(0x28u), right);
    put_float(game, frame.at(0x2Cu), bottom);
    put_float(game, frame.at(0x18u), first);
    other->f118 = 1u;
    put_float(game, frame.at(0x20u), x);
    put_float(game, frame.at(0x24u), y);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    high_word_before(game, table);
    call_pointer(game, table->f114, {other});
    func_089A932C(game, other, frame.at(0x20u), frame.at(0x10u));
    call_virtual(game, other, 0x114u, {other});
    func_089A8C24(game, other);
    object = current();
    call_virtual(game, object, 0x30u, {object});
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// func_089BF400(_, a, n, x): with n > 0: the virtual +0x3C of the object *x > 0 gives a flag; a holder made by func_089BEE4C(&local, a)
// whose object goes to func_089BF39C(object, flag); released.
GT_FUNCTION(0x089BF400u, MMovieFace_pause, Void, (Game &game, u32, u32 a, u32 n, Ptr<Object_089BF400_3> x)) {
    if (static_cast<s32>(n) <= 0) return;
    Frame frame(game, 0x20u);
    const Ptr<Object_089BF400_source> source = x->f0;
    if (source == 0u) (void)gt_core_null_object_check(game);
    const u32 flag = call_pointer(game, source->f0->f3C, {source}).v0 != 0u ? 1u : 0u;
    (void)func_089BEE4C(game, frame.at(0u), a);
    const Ptr<Object_089BF39C> object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_089BF39C(game, object, flag);
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089BF490u, func_089BF490, Word, (Game &game, Ptr<Object_089BF490> a0)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_089BF490> self = a0;
        const u32 lock = self + 0x2B0u;
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089BF490_object> object = self->f264;
        u32 result = 1u;
        if (object == 0u) result = 0u;
        else if (call_pointer(game, object->f0->f64, {object}).v0 == 0u) result = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        return result;
    }
}

GT_FUNCTION(0x089BF4FCu, func_089BF4FC, Word, (Game &game, Ptr<Object_089BF4FC> a0)) {
    Frame frame(game, 0x10u);
    {
        const Ptr<Object_089BF4FC> self = a0;
        const u32 lock = self + 0x2B0u;
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Object_089BF4FC_object> object = self->f264;
        u32 result = 1u;
        if (object == 0u) result = 0u;
        else if (call_pointer(game, object->f0->f68, {object}).v0 == 0u) result = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        return result;
    }
}

// Locks the member at self + 0x2B0 (0x08B344E0), runs 0x08A19688 on self + 0x22C, then tail-calls the unlock 0x08B3457C of the lock.
GT_FUNCTION(0x089BF8ECu, func_089BF8EC, Void, (Game &game, Ptr<Object_089BF8EC> self)) {
    const u32 lock = self + 0x2B0u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        func_08A19688(game, address_of(self->f22C));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// --- 0x089BF92C: MMovieFace::clearKey (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089BF92Cu, MMovieFace_clearKey, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_089BEE4C(game, holder, a1);
                                    const Ptr<Object_089BF8EC> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_089BF8EC(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

GT_FUNCTION(0x089BFB20u, func_089BFB20, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089BE884> object = func_08A5BC20(game, 0x2E0u, 4u);
    func_089BEC50(game, object);
    put(game, block, object);
    return func_089E119C(game, out, block);
}

// func_089BFBE4(this): func_089E1ABC(this); under the lock this + 0x2B0: the holder +0x264 takes a value func_089C15FC(&local,
// 0x08CF6ED8) makes; the lock released.
GT_FUNCTION(0x089BFBE4u, func_089BFBE4, Void, (Game &game, Ptr<Object_089BE884> self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_089E1ABC(game, pointer_cast<Object_089E1ABC>(self), a1);
    (void)gt_libc_page_heap_heap_lock(game, self + 688u);
    (void)func_089C15FC(game, frame.at(0u), 0x08CF6ED8u);
    {
        Ptr<Object_08808608> self_given = self + 612u;
        u32 source = frame.at(0u);
        if (self_given != source) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(self_given), word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)gt_libc_page_heap_heap_unlock(game, self + 688u);
}

GT_FUNCTION(0x089BFC50u, func_089BFC50, Void, (Game &game, u32 a0, Ptr<Object_089BFC50_1> source)) {
    u32 lock = a0 + 0x2B0u;
    u32 target = a0 + 0x264u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0x089BFD4C (a0 = object): *object = 0x08CCA568, +0x38 = 0x08CCA7A8; calls 0x08B28DC4(object + 0x2B0), 0x08A5B9EC(object + 0x264),
// 0x08A19DD4(object + 0x22C); tail call 0x089E2430(object).
GT_FUNCTION(0x089BFD4Cu, func_089BFD4C, Word, (Game &game, Ptr<Object_089BE884> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CCA568u;
        self->f38.f0 = 0x08CCA7A8u;
        func_08B28DC4(game, self + 0x2B0u);
        gt_core_holder_destroy(game, self + 0x264u);
        func_08A19DD4(game, self + 0x22Cu);
    }
    return func_089E2430(game, pointer_cast<Object_08966878>(self));
}

// 0x089BFDA0 (a0 = this): the vtable word at +0 and its second one at +0x38, 0x08B28DC4(this + 0x2B0),
// 0x08A5B9EC(this + 0x264), 0x08A19DD4(this + 0x22C), then the base destructor in a tail call.
GT_FUNCTION(0x089BFDA0u, func_089BFDA0, Word, (Game &game, Ptr<Object_089BE884> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CCA568u;
    self->f38.f0 = 0x08CCA7A8u;
    func_08B28DC4(game, self + 0x2B0u);
    gt_core_holder_destroy(game, self + 0x264u);
    func_08A19DD4(game, self + 0x22Cu);
    frame.close();
    return func_089E2430(game, pointer_cast<Object_08966878>(self));
}

// func_089BFDF4(this): vtables +0x0 = 0x08CCA568, +0x38 = 0x08CCA7A8, func_08B28DC4(+0x2B0), the holder +0x264
// released, func_08A19DD4(+0x22C), func_089E2430(this), then func_08A5BC54(this, 736, 4) (tail call).
GT_FUNCTION(0x089BFDF4u, func_089BFDF4, Void, (Game &game, Ptr<Object_089BE884> self)) {
    self->f0 = 0x08CCA568u;
    self->f38.f0 = 0x08CCA7A8u;
    {
        Frame frame(game, 0x10u);
        (void)func_08B28DC4(game, self + 688u);
        (void)gt_core_holder_destroy(game, self + 612u);
        (void)func_08A19DD4(game, self + 556u);
        (void)func_089E2430(game, pointer_cast<Object_08966878>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089BFE58u, func_089BFE58, Void, (Game &game, u32 self, Ptr<Object_089BFE58_1> source)) {
    Frame frame(game, 0x10u);
    const u32 lock = source + 0x2B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    func_08B88F44(game, self, address_of(source->f230));
    gt_libc_page_heap_heap_unlock(game, lock);
}

GT_FUNCTION(0x089BFEB0u, func_089BFEB0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089BECE4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

} // namespace gt::game
