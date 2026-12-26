// Functions from 08840000 on, in address order.
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08840278u, MSpecDB_getMakerSize, Word, (Game &game, u32 slot)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    put(game, sp + 4u, 0u);
    SpecDB_get_maker_size(game, sp + 4u);
    adhoc_new_integer_object(game, sp, word(game, sp + 4u));
    if (slot != sp) gt_core_holder_reset(game, slot, word(game, sp));
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08840780u, MSpecDB_getTunerSize, Word, (Game &game, u32 slot)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    put(game, sp + 4u, 0u);
    SpecDB_get_tuner_size(game, sp + 4u);
    adhoc_new_integer_object(game, sp, word(game, sp + 4u));
    if (slot != sp) gt_core_holder_reset(game, slot, word(game, sp));
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08840C7Cu, MSpecDB_extractTableNumber, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    if (static_cast<s32>(a1) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 object = word(game, a2);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 raw = call_pointer(game, word(game, table + 0x50u), {object}).v0;
    const u32 day = SpecDB_extract_table_number(game, raw, table);
    func_08A5FA8C(game, frame.at(0u), day);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08840D00u, MSpecDB_extractID, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    if (static_cast<s32>(a1) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 object = word(game, a2);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 raw = call_pointer(game, word(game, table + 0x50u), {object}).v0;
    const u32 day = SpecDB_extract_id(game, raw);
    func_08A5FA8C(game, frame.at(0u), day);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x0884125C (a0 = the result list, a1 = the number of entries wanted, a2 = a pointer to the source object; v0 is the entry v0 when a1 is not positive, else the
// last call's): the source's virtual +0xC(frame + 0xC, source) fills a name string; 0x08931090 gives a count n and 0x08A98C1C(frame + 0x10, n) a list. For every index
// below n, 0x0893119C(index, frame + 0x18, 0x40) below zero skips the entry; otherwise 0x08930170(text) gives a pair and 0x08A5DEE8 / 0x0883B7F8 / 0x08B35FD8(name, ...) look it
// up: a nonzero result only releases the temporary, a zero one builds the pair again in frame + 8, stores it with 0x08A5BAD8(slot, frame word +8) into the list
// member +0x14 of the filled list (slot = member[+0x14] + found * 4) and counts it. The result list (member +0x14 .. +0x18, vector pointers) is then resized to the number of
// found entries with 0x08B85798 or 0x08B85F30(list member, +0x18 word, missing count, empty value); the name string is released as a shared buffer
// (0x08B60804(buffer - 4, -1) not positive: 0x08B8542C) unless it is the shared empty one (0x08D74FD0).
GT_FUNCTION(0x0884125Cu, MSpecDB_getTunerCarCodeList, Void, (Game &game, u32 result, s32 wanted, u32 source_pointer)) {
    Frame frame(game, 0xA0u);
    put(game, frame.at(0x60u), result);
    if (wanted <= 0) return;
    const u32 name = frame.at(0xCu);
    const u32 list = frame.at(0x10u);
    const u32 text = frame.at(0x18u);
    const u32 temporary = frame.at(0x14u);
    const u32 rebuilt = frame.at(8u);
    const u32 empty = frame.at(4u);
    u32 source = word(game, source_pointer);
    if (source == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, source) + 0xCu), {name, source});
    const u32 entries = SpecDB_get_car_label_count(game);
    func_08A98C1C(game, list, entries);
    u32 holder = word(game, list);
    u32 found = 0u;
    if (static_cast<s32>(entries) > 0) {
        u32 index = 0u;
        do {
            const u32 status = func_0893119C(game, index, text, 0x40u);
            ++index;
            if (static_cast<s32>(status) >= 0) {
                const u64 both = func_08930170(game, text);
                const u32 low = static_cast<u32>(both);
                const u32 high = static_cast<u32>(both >> 32);
                adhoc_new_long_object(game, temporary, text, low, high);
                const u32 match = func_0883B7F8(game, 1u, temporary);
                const u32 lookup = gt_libc_strcmp(game, word(game, name), match);
                const u32 current = word(game, list);
                if (lookup == 0u) {
                    if (current == 0u) gt_core_null_object_check(game);
                    adhoc_new_long_object(game, rebuilt, match, low, high);
                    const u32 slot = word(game, current + 0x14u) + found * 4u;
                    ++found;
                    if (slot != rebuilt) gt_core_holder_reset(game, slot, word(game, rebuilt));
                    gt_core_holder_destroy(game, rebuilt);
                }
                gt_core_holder_destroy(game, temporary);
            }
        } while (entries != index);
        holder = word(game, list);
    }
    if (holder == 0u) gt_core_null_object_check(game);
    func_08A76AA0(game, empty);
    const u32 member = holder + 0x14u;
    const u32 first = word(game, holder + 0x14u);
    const s32 size = static_cast<s32>(word(game, member + 4u) - first) >> 2;
    if (found < static_cast<u32>(size)) {
        func_08B85798(game, member, first + (found << 2), word(game, holder + 0x18u));
    } else {
        const u32 limit = word(game, holder + 0x18u);
        func_08B85F30(game, member, limit, found - static_cast<u32>(size), empty);
    }
    gt_core_holder_destroy(game, empty);
    const u32 destination = word(game, frame.at(0x60u));
    if (destination != list) gt_core_holder_reset(game, destination, word(game, list));
    gt_core_holder_destroy(game, list);
    const u32 buffer = word(game, name);
    const u32 object = buffer - 0xCu;
    if (object == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, buffer - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, object);
}

GT_FUNCTION(0x08841738u, func_08841738, Word, (Game &game)) {
    return word(game, 0x08CE2C38u);
}

GT_FUNCTION(0x08841744u, func_08841744, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2C38u, answer);
    return result;
}

GT_FUNCTION(0x08841768u, func_08841768, Word, (Game &game)) {
    put(game, 0x08CE2C38u, 0u);
    return ((0x08CE2C38u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08841774u, func_08841774, Word, (Game &game)) {
    return func_08841738(game);
}

GT_FUNCTION(0x0884177Cu, func_0884177C, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

GT_FUNCTION(0x08841784u, func_08841784, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C24u, 0x08C9C528u, 0x1Cu, 0x08841744u, 0x08842CACu, 0x08841768u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088417E0u, func_088417E0, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

GT_FUNCTION(0x088417E8u, func_088417E8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088417F0u, func_088417F0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088417F8u, func_088417F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08841800u, func_08841800, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08841808u, func_08841808, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08841774(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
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

GT_FUNCTION(0x088418F4u, func_088418F4, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08841808(game, self, argument_value);
}

// func_08841A60(self): the destructor that also frees: vtable 0x08CBD9A8; when self->+0x18 is set its virtual slot 0
// runs with self->+0x14 and both words are cleared; func_08A780B0(self); tail jump to func_08A5BC54(self, 0x1C, 4).
GT_FUNCTION(0x08841A60u, func_08841A60, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBD9A8u);
    const u32 object = word(game, self + 0x18u);
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, word(game, self + 0x14u)});
        put(game, self + 0x18u, 0u);
        put(game, self + 0x14u, 0u);
    }
    func_08A780B0(game, self);
    frame.close();
    func_08A5BC54(game, self);
}

// func_08841AD0(target, a1, count, holder): nothing when count <= 0. Otherwise r = func_0884177C(w) for the word w of the
// value object func_088418B4 fills (func_08A5BB7C(0x08C9C584) when 0), which is destroyed; with o = holder->+0
// (func_08A5BB7C(0x08C9C520) when 0), func_08A85B1C(temp, func_0888F374(r, o's slot 0xDC (o, 0), o's slot 0xD8)) builds
// a value object that goes to target.
GT_FUNCTION(0x08841AD0u, MReplayInfo_initialize, Void, (Game &game, u32 target, u32 a1, u32 a2, u32 holder)) {
    if (signed_of(a2) <= 0) return;
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 source = frame.at(4u);
    func_088418B4(game, source, a1);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 found = func_0884177C(game, value);
    gt_core_holder_destroy(game, source);
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0xD8u, {object}).v0;
    const u32 result = func_0888F374(game, found, first, second);
    adhoc_new_integer_object(game, temporary, result);
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841D04u, func_08841D04, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0x10u)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841D9Cu, func_08841D9C, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0x14u)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841E34u, func_08841E34, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0x68u)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841F80u, func_08841F80, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0xD8u)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x088420B0u, func_088420B0, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0x64u)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// --- the indexed table readers ---
// Every call keeps v1 / f0 as well: the exit values are the last callee's. `wsbw` reverses the four bytes of the table word.
GT_FUNCTION(0x08842604u, MReplayInfo_getTotalTime, Word, (Game &game, u32 text, u32 a1, u32 count, u32 holder)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    const u32 handle = frame.at(0u) + 4u;
    func_088418B4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_0884177C(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 table = func_0888EB9C(game, object);
    u32 index = func_0888EB74(game, object);
    kept_v1 = index;
    if (static_cast<s32>(count) > 0) {
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        kept_v1 = word(game, subject);
        index = call_pointer(game, word(game, kept_v1 + 0x3Cu), {subject}).v0;
    }
    if (static_cast<s32>(index) < 0) index = 0u;  // max index, 0
    kept_v1 = table + index * 4u;
    const u32 entry = word(game, kept_v1 + 0x78u);
    const u32 value = (entry << 24) | ((entry & 0x0000FF00u) << 8) | ((entry >> 8) & 0x0000FF00u) | (entry >> 24);
    adhoc_new_integer_object(game, frame.at(0u), value);
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// --- the indexed table readers ---
// As indexed_byte_text, with the table word at +0x88 byte-swapped whole (`wsbw`) before it is appended.
GT_FUNCTION(0x08842704u, MReplayInfo_getBestTime, Word, (Game &game, u32 text, u32 a1, u32 count, u32 holder)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x30u);
    const u32 buffer = frame.at(0u);
    const u32 handle = buffer + 4u;
    func_088418B4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 object = func_0884177C(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 table = func_0888EB9C(game, object);
    u32 index = func_0888EB74(game, object);
    if (static_cast<s32>(count) > 0) {
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        kept_v1 = word(game, subject);
        index = call_pointer(game, word(game, kept_v1 + 0x3Cu), {subject}).v0;
    }
    if (static_cast<s32>(index) < 0) index = 0u;
    const u32 entry = word(game, table + index * 4u + 0x88u);
    const u32 swapped = (entry << 24) | ((entry & 0xFF00u) << 8) | ((entry >> 8) & 0xFF00u) | (entry >> 24);
    adhoc_new_integer_object(game, buffer, swapped);
    if (text != buffer) gt_core_holder_reset(game, text, word(game, buffer));
    return gt_core_holder_destroy(game, buffer);
}

GT_FUNCTION(0x08842908u, MReplayInfo_getScore, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    func_088418B4(game, temporary, a1);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const u32 object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(word(game, object + 0x6Cu)));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// For each record of a byte-swapped table, builds four named values and passes them to an object's method.
GT_FUNCTION(0x08842CB8u, MReplayInfo_getFrameDataInfoList, Word, (Game &game, u32 output, u32 a1)) {
    u32 answer = 0u;
    Frame frame(game, 0x90u);
    put(game, frame.at(0x58u), output);
    func_088418B4(game, frame.at(0x38u), a1);
    const u32 source = word(game, frame.at(0x38u));
    if (source == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0x54u), func_0884177C(game, source));
    gt_core_holder_destroy(game, frame.at(0x38u));
    u32 index = 0u;
    put(game, frame.at(0x50u), (answer = func_0888EB9C(game, word(game, frame.at(0x54u)))));
    const u32 table = answer;
    func_08A98C1C(game, frame.at(0x3Cu), __builtin_bswap32(word(game, table + 0xE8u)));

    const auto release = [&](u32 string_slot, u32 scratch) {
        const u32 data = word(game, frame.at(string_slot));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
        }
    };
    const auto object = [&] {
        const u32 current = word(game, frame.at(0x40u));
        if (current == 0u) gt_core_null_object_check(game);
        return current;
    };

    while (static_cast<s32>(index) <
           static_cast<s32>(__builtin_bswap32(word(game, word(game, frame.at(0x50u)) + 0xE8u)))) {
        const u32 record = func_0888EBA8(game, word(game, frame.at(0x54u)), index);
        func_08A813F4(game, frame.at(0x40u));

        u32 target_object = object();
        u32 table_of_methods = word(game, target_object);
        u32 method = word(game, table_of_methods + 0xA0u);
        func_08B85EB8(game, frame.at(0x30u), 0x08C9C710u, frame.at(7u));
        func_08A6D2D4(game, frame.at(0x34u), frame.at(0x30u));
        func_08A5FA8C(game, frame.at(0x2Cu), __builtin_bswap32(word(game, record)));
        call_pointer(game, method, {target_object, frame.at(0x34u), frame.at(0x2Cu)});
        gt_core_holder_destroy(game, frame.at(0x2Cu));
        gt_core_holder_destroy(game, frame.at(0x34u));
        release(0x30u, 3u);

        target_object = object();
        table_of_methods = word(game, target_object);
        method = word(game, table_of_methods + 0xA0u);
        func_08B85EB8(game, frame.at(0x24u), 0x08C9C718u, frame.at(6u));
        func_08A6D2D4(game, frame.at(0x28u), frame.at(0x24u));
        func_08A5FA8C(game, frame.at(0x20u), __builtin_bswap32(word(game, record + 4u)));
        call_pointer(game, method, {target_object, frame.at(0x28u), frame.at(0x20u)});
        gt_core_holder_destroy(game, frame.at(0x20u));
        gt_core_holder_destroy(game, frame.at(0x28u));
        release(0x24u, 2u);

        target_object = object();
        table_of_methods = word(game, target_object);
        method = word(game, table_of_methods + 0xA0u);
        func_08B85EB8(game, frame.at(0x18u), 0x08C9C724u, frame.at(5u));
        func_08A6D2D4(game, frame.at(0x1Cu), frame.at(0x18u));
        func_08A5FA8C(game, frame.at(0x14u), __builtin_bswap32(word(game, record + 0xCu)));
        call_pointer(game, method, {target_object, frame.at(0x1Cu), frame.at(0x14u)});
        gt_core_holder_destroy(game, frame.at(0x14u));
        gt_core_holder_destroy(game, frame.at(0x1Cu));
        release(0x18u, 1u);

        target_object = object();
        table_of_methods = word(game, target_object);
        method = word(game, table_of_methods + 0xA0u);
        func_08B85EB8(game, frame.at(0xCu), 0x08C9C734u, frame.at(4u));
        func_08A6D2D4(game, frame.at(0x10u), frame.at(0xCu));
        func_08A5FA8C(game, frame.at(8u), __builtin_bswap32(word(game, record + 0x10u)));
        call_pointer(game, method, {target_object, frame.at(0x10u), frame.at(8u)});
        gt_core_holder_destroy(game, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(0x10u));
        release(0xCu, 0u);

        const u32 slot = word(game, word(game, frame.at(0x3Cu)) + 0x14u) + (index << 2);
        if (slot != frame.at(0x40u)) gt_core_holder_reset(game, slot, word(game, frame.at(0x40u)));
        gt_core_holder_destroy(game, frame.at(0x40u));
        ++index;
    }
    const u32 destination = word(game, frame.at(0x58u));
    if (destination != frame.at(0x3Cu)) gt_core_holder_reset(game, destination, word(game, frame.at(0x3Cu)));
    return gt_core_holder_destroy(game, frame.at(0x3Cu));
}

// Constructor: vtable 0x08CBD9A8u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x0888EC10u, at +0x14u.
// Its function-local static at 0x08D75188u (guard byte 0x08D75180u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBD8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08843230u, func_08843230, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08A76ACC(game, self);
    }
    put(game, self, 0x08CBD9A8u);
    const u32 member = static_cast<u32>(func_08B62344(game, 0x8u));
    func_0888EC10(game, member);
    put(game, self + 0x14u, member);
    const u32 handle = self + 0x14u;
    const u32 guard = 0x08D75180u;
    const u32 object = 0x08D75188u;
    const u32 flag = static_cast<u32>(s8_at(game, guard));
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(func_08B6441C(game, guard));
        if (acquired != 0u) {
            put(game, object, 0x08CBEBD8u);
            func_08B64494(game, guard);
        }
    }
    put(game, handle + 4u, object);
}

GT_FUNCTION(0x088432E0u, func_088432E0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x1Cu, 0x4u);
    func_08843230(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// func_08843330(target): func_088432E0 builds a value object in the frame, which goes to target.
GT_FUNCTION(0x08843330u, func_08843330, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    func_088432E0(game, temporary);
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08843370u, func_08843370, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08843230(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x088433C0u, func_088433C0, Word, (Game &game)) {
    return word(game, 0x08CE2C54u);
}

GT_FUNCTION(0x088433CCu, func_088433CC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2C54u, answer);
    return result;
}

GT_FUNCTION(0x088433F0u, func_088433F0, Word, (Game &game)) {
    put(game, 0x08CE2C54u, 0u);
    return ((0x08CE2C54u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x088433FCu, func_088433FC, Word, (Game &game)) {
    return func_088433C0(game);
}

GT_FUNCTION(0x08843404u, func_08843404, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

GT_FUNCTION(0x0884340Cu, func_0884340C, Void, (Game &)) {
}

GT_FUNCTION(0x08843414u, func_08843414, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2C40u, 0x08C9C78Cu, 0x1Cu, 0x088433CCu, 0x08844174u, 0x088433F0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08843470u, func_08843470, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_088433FC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x088434DCu, func_088434DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088434E4u, func_088434E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088434ECu, func_088434EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088434F4u, func_088434F4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088435A8u, func_088435A8, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_088434FC(game, out, source);
}

GT_FUNCTION(0x08843680u, func_08843680, Word, (Game &game, u32 slot, u32 a1)) {
    Frame frame(game, 0x20u);
    func_088435A8(game, frame.at(0), a1);
    const u32 handle = word(game, frame.at(0));
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 record = func_08843404(game, handle);
    adhoc_new_integer_object(game, frame.at(4), word(game, record + 0x84u));
    if (slot != frame.at(4)) gt_core_holder_reset(game, slot, word(game, frame.at(4)));
    gt_core_holder_destroy(game, frame.at(4));
    return gt_core_holder_destroy(game, frame.at(0));
}

GT_FUNCTION(0x088438D0u, MRaceBuildParameter_flushClientCandidates, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088435A8(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 inner = func_08843404(game, object);
    func_088D43A8(game, inner);
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08843924u, MRaceBuildParameter_setDefault, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_088435A8(game, sp, a1);
    const u32 object = word(game, sp);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 inner = func_08843404(game, object);
    func_088D43E4(game, inner);
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08843A60u, func_08843A60, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_088434FC(game, self, argument_value);
}

GT_FUNCTION(0x08843DF4u, func_08843DF4, Word, (Game &game, u32 slot, u32 a1)) {
    Frame frame(game, 0x20u);
    func_088435A8(game, frame.at(0), a1);
    const u32 handle = word(game, frame.at(0));
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 record = func_08843404(game, handle);
    adhoc_new_integer_object(game, frame.at(4), word(game, record + 0x7Cu));
    if (slot != frame.at(4)) gt_core_holder_reset(game, slot, word(game, frame.at(4)));
    gt_core_holder_destroy(game, frame.at(4));
    return gt_core_holder_destroy(game, frame.at(0));
}

} // namespace gt::game
