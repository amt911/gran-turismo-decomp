// Functions from 08840000 on, in address order.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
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
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], sp, 0u);
    sp[1] = 0u;
    SpecDB_get_maker_size(game, &sp[1]);
    adhoc_new_integer_object(game, address_of(sp[0]), sp[1]);
    if (slot != address_of(sp[0])) gt_core_holder_reset(game, slot, sp[0]);
    return gt_core_holder_destroy(game, &sp[0]);
}

GT_FUNCTION(0x08840780u, MSpecDB_getTunerSize, Word, (Game &game, u32 slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], sp, 0u);
    sp[1] = 0u;
    SpecDB_get_tuner_size(game, &sp[1]);
    adhoc_new_integer_object(game, address_of(sp[0]), sp[1]);
    if (slot != address_of(sp[0])) gt_core_holder_reset(game, slot, sp[0]);
    return gt_core_holder_destroy(game, &sp[0]);
}

GT_FUNCTION(0x08840C7Cu, MSpecDB_extractTableNumber, Void, (Game &game, u32 self, u32 count, Ptr<Object_08840C7C_2> arguments)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult code = call_virtual(game, object, 0x50u, {object});  // 64 bits: the id and the table number
    hUInt_new_object_for_2(game, &local_0, SpecDB_extract_table_number(game, code.v0, code.v1));
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08840D00u, MSpecDB_extractID, Void, (Game &game, u32 self, u32 count, Ptr<Object_08840D00_2> arguments)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 code = call_virtual(game, object, 0x50u, {object}).v0;  // the low word of 64 bits: the id
    hUInt_new_object_for_2(game, &local_0, SpecDB_extract_id(game, code));
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// 0x0884125C (a0 = the result list, a1 = the number of entries wanted, a2 = a pointer to the source object; v0 is the entry v0 when a1 is not positive, else the
// last call's): the source's virtual +0xC(frame + 0xC, source) fills a name string; 0x08931090 gives a count n and 0x08A98C1C(frame + 0x10, n) a list. For every index
// below n, 0x0893119C(index, frame + 0x18, 0x40) below zero skips the entry; otherwise 0x08930170(text) gives a pair and 0x08A5DEE8 / 0x0883B7F8 / 0x08B35FD8(name, ...) look it
// up: a nonzero result only releases the temporary, a zero one builds the pair again in frame + 8, stores it with 0x08A5BAD8(slot, frame word +8) into the list
// member +0x14 of the filled list (slot = member[+0x14] + found * 4) and counts it. The result list (member +0x14 .. +0x18, vector pointers) is then resized to the number of
// found entries with 0x08B85798 or 0x08B85F30(list member, +0x18 word, missing count, empty value); the name string is released as a shared buffer
// (0x08B60804(buffer - 4, -1) not positive: 0x08B8542C) unless it is the shared empty one (0x08D74FD0).
GT_FUNCTION(0x0884125Cu, MSpecDB_getTunerCarCodeList, Void, (Game &game, u32 result, s32 wanted, Ptr<Object_0884125C_2> source_pointer)) {
    GT_FRAME(0xA0u);
    put(game, frame.at(0x60u), result);
    if (wanted <= 0) return;
    GT_LOCAL(u32, name, 0xCu);
    GT_LOCAL(u32, list, 0x10u);
    const u32 text = frame.at(0x18u);
    GT_LOCAL(u32, temporary, 0x14u);
    GT_LOCAL(u32, rebuilt, 8u);
    GT_LOCAL(u32, empty, 4u);
    Ptr<Object_0884125C_source> source = source_pointer->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_pointer(game, source->method_table->fC, {address_of(name), source});
    const u32 entries = SpecDB_get_car_label_count(game);
    ArrayObject_make(game, &list, entries);
    Ptr<Object_0884125C_holder> holder = list;
    u32 found = 0u;
    if (static_cast<s32>(entries) > 0) {
        u32 index = 0u;
        do {
            const u32 status = func_0893119C(game, index, text, 0x40u);
            ++index;
            if (static_cast<s32>(status) >= 0) {
                const u64 both = find_value_with_fallback(game, text);
                const u32 low = static_cast<u32>(both);
                const u32 high = static_cast<u32>(both >> 32);
                adhoc_new_long_object(game, &temporary, text, low, high);
                const Ptr<u8> match = get_tuner_for_slot(game, 1u, address_of(temporary));
                const u32 lookup = gt_libc_strcmp(game, name, match);
                const Ptr<Object_0884125C_current> current = list;
                if (lookup == 0u) {
                    if (current == 0u) gt_core_null_object_check(game);
                    adhoc_new_long_object(game, &rebuilt, match, low, high);
                    const u32 slot = current->car_codes + found * 4u;
                    ++found;
                    if (slot != address_of(rebuilt)) gt_core_holder_reset(game, slot, rebuilt);
                    gt_core_holder_destroy(game, &rebuilt);
                }
                gt_core_holder_destroy(game, &temporary);
            }
        } while (entries != index);
        holder = list;
    }
    if (holder == 0u) gt_core_null_object_check(game);
    Holder_make_empty(game, address_of(empty));
    const Ptr<Object_0884125C_member> member = address_of(holder->f14);
    const u32 first = holder->f14.f0;
    const s32 size = static_cast<s32>(member->end - first) >> 2;
    if (found < static_cast<u32>(size)) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(member), first + (found << 2), holder->f14.end);
    } else {
        const Ptr<u32> limit = holder->f14.end;
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(member), limit, found - static_cast<u32>(size), &empty);
    }
    gt_core_holder_destroy(game, &empty);
    const u32 destination = word(game, frame.at(0x60u));
    if (destination != address_of(list)) gt_core_holder_reset(game, destination, list);
    gt_core_holder_destroy(game, &list);
    const u32 buffer = name;
    const u32 object = buffer - 0xCu;
    if (object == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, object);
}

GT_FUNCTION(0x08841738u, mReplayInfo_the_class, Word, (Game &game)) {
    return g_mreplayinfo_class;
}

GT_FUNCTION(0x08841744u, mReplayInfo_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mreplayinfo_class = result;
    return result;
}

GT_FUNCTION(0x08841768u, mReplayInfo_forget_class, Word, (Game &game)) {
    g_mreplayinfo_class = 0u;
    return ((data_replay_info_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08841774u, mReplayInfo_holder_class, Word, (Game &game)) {
    return mReplayInfo_the_class(game);
}

GT_FUNCTION(0x0884177Cu, func_0884177C, Word, (Game &game, Ptr<Object_0881B068> self)) {
    return self->interface_objects[1u].begin;
}

GT_FUNCTION(0x08841784u, mReplayInfo_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_replay_info_class_record, text_08C9C528, 0x1Cu, 0x08841744u, 0x08842CACu, 0x08841768u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x088417E0u, func_088417E0, Word, (Game &game, Ptr<Object_088417E0> self)) {
    return self->f14;
}

GT_FUNCTION(0x088417E8u, func_088417E8, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088417F0u, func_088417F0, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088417F8u, func_088417F8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08841800u, func_08841800, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08841808u, mReplayInfo_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08841808_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mReplayInfo_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x088418F4u, mReplayInfo_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mReplayInfo_take_or_empty(game, self, argument_value);
}

// mReplayInfo_destroy_and_free(self): the destructor that also frees: vtable 0x08CBD9A8; when self->+0x18 is set its virtual slot 0
// runs with self->+0x14 and both words are cleared; SlotObject_destroy(self); tail jump to free_memory(self, 0x1C, 4).
GT_FUNCTION(0x08841A60u, mReplayInfo_destroy_and_free, Void, (Game &game, Ptr<mReplayInfo> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_of_mReplayInfo;
    const u32 object = self->handle.f4;
    if (object != 0u) {
        call_virtual(game, object, 0u, {object, self->handle.f0});
        self->handle.f4 = 0u;
        self->handle.f0 = 0u;
    }
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    frame.close();
    free_memory(game, self);
}

// MReplayInfo_initialize(target, replay_info, count, holder): nothing when count <= 0. Otherwise r = func_0884177C(w) for the word w of the
// value object mReplayInfo_holder_from fills (gt_core_null_object_check(0x08C9C584) when 0), which is destroyed; with o = holder->+0
// (gt_core_null_object_check(0x08C9C520) when 0), adhoc_new_integer_object(temp, load_replay_data_through_holder(r, o's slot 0xDC (o, 0), o's slot 0xD8)) builds
// a value object that goes to target.
GT_FUNCTION(0x08841AD0u, MReplayInfo_initialize, Void, (Game &game, u32 target, u32 replay_info, u32 count, Ptr<Object_08841AD0_3> holder)) {
    if (signed_of(count) <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, source, 4u);
    mReplayInfo_holder_from(game, &source, replay_info);
    const Ptr<Object_0881B068> value = source;
    if (value == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0888F374> found = func_0884177C(game, value);
    gt_core_holder_destroy(game, &source);
    u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0xD8u, {object}).v0;
    const u32 result = load_replay_data_through_holder(game, found, first, second);
    adhoc_new_integer_object(game, address_of(temporary), result);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08841D04u, mReplayInfo_gtb_version, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_08841D04_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->gtb_version));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841D9Cu, mReplayInfo_spec_version, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_08841D9C_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->spec_version));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841E34u, mReplayInfo_onelap, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_08841E34_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->onelap));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08841F80u, mReplayInfo_entry_num, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_08841F80_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->entry_num));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x088420B0u, mReplayInfo_race_complete, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_088420B0_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->race_complete));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// --- the indexed table readers ---
// Every call keeps v1 / f0 as well: the exit values are the last callee's. `wsbw` reverses the four bytes of the table word.
GT_FUNCTION(0x08842604u, MReplayInfo_getTotalTime, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_08842604_3> holder)) {
    GT_FRAME(0x30u);
    const u32 handle = frame.at(0u) + 4u;
    mReplayInfo_holder_from(game, handle, source);
    const Ptr<Object_0881B068> owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> object = func_0884177C(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 table = func_0888EB9C(game, pointer_cast<Object_0888EB9C>(object));
    u32 index = func_0888EB74(game, object);
    u32 loaded = index;
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08842604_subject> subject = holder->subject;
        if (subject == 0u) gt_core_null_object_check(game);
        loaded = subject->total_time;
        index = call_pointer(game, word(game, loaded + 0x3Cu), {subject}).v0;
    }
    if (static_cast<s32>(index) < 0) index = 0u;  // max index, 0
    loaded = table + index * 4u;
    const u32 entry = word(game, loaded + 0x78u);
    const u32 value = (entry << 24) | ((entry & 0x0000FF00u) << 8) | ((entry >> 8) & 0x0000FF00u) | (entry >> 24);
    adhoc_new_integer_object(game, frame.at(0u), value);
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// --- the indexed table readers ---
// As indexed_byte_text, with the table word at +0x88 byte-swapped whole (`wsbw`) before it is appended.
GT_FUNCTION(0x08842704u, MReplayInfo_getBestTime, Word, (Game &game, u32 text, u32 source, u32 count, Ptr<Object_08842704_3> holder)) {
    GT_FRAME(0x30u);
    const u32 buffer = frame.at(0u);
    const Ptr<u32> handle = buffer + 4u;
    mReplayInfo_holder_from(game, handle, source);
    const Ptr<Object_0881B068> owner = *handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885CCDC_2> object = func_0884177C(game, owner);
    gt_core_holder_destroy(game, handle);
    const Ptr<Object_08842704_table> table = func_0888EB9C(game, pointer_cast<Object_0888EB9C>(object));
    u32 index = func_0888EB74(game, object);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08842704_subject> subject = holder->subject;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = subject->best_time;
        index = call_pointer(game, word(game, value + 0x3Cu), {subject}).v0;
    }
    if (static_cast<s32>(index) < 0) index = 0u;
    const u32 entry = table->best_times[index];
    const u32 swapped = (entry << 24) | ((entry & 0xFF00u) << 8) | ((entry >> 8) & 0xFF00u) | (entry >> 24);
    adhoc_new_integer_object(game, buffer, swapped);
    if (text != buffer) gt_core_holder_reset(game, text, word(game, buffer));
    return gt_core_holder_destroy(game, buffer);
}

GT_FUNCTION(0x08842908u, MReplayInfo_getScore, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    const u32 temporary = frame.at(4u);
    mReplayInfo_holder_from(game, temporary, source);
    u32 value = word(game, temporary);
    if (value == 0u) gt_core_null_object_check(game);
    value = func_0884177C(game, value);
    gt_core_holder_destroy(game, temporary);
    const Ptr<Object_08842908_object> object = func_0888EB9C(game, value);
    adhoc_new_integer_object(game, frame.at(0u), __builtin_bswap32(object->score));
    {
        u32 temporary = frame.at(0u);
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

// For each record of a byte-swapped table, builds four named values and passes them to an object's method.
GT_FUNCTION(0x08842CB8u, MReplayInfo_getFrameDataInfoList, Word, (Game &game, u32 output, u32 replay_info)) {
    Ptr<Object_08842CB8_answer> answer = 0u;
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08B85EB8, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08B85EB8, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(Object_08B85EB8, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(Object_08B85EB8, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    put(game, frame.at(0x58u), output);
    mReplayInfo_holder_from(game, &local_38, replay_info);
    const Ptr<Object_0881B068> source = local_38;
    if (source == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0x54u), func_0884177C(game, source));
    gt_core_holder_destroy(game, &local_38);
    u32 index = 0u;
    put(game, frame.at(0x50u), (answer = func_0888EB9C(game, word(game, frame.at(0x54u)))));
    const Ptr<Object_08842CB8_answer> table = answer;
    ArrayObject_make(game, &local_3C, __builtin_bswap32(table->fE8));

    const auto release = [&](u32 string_slot, u32 scratch) {
        const u32 data = word(game, frame.at(string_slot));
        const u32 header = data - 0xCu;
        if (header != &g_empty_string_sentinel) {
            const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) String_free_block(game, header);
        }
    };
    const auto object = [&] {
        const u32 current = word(game, frame.at(0x40u));
        if (current == 0u) gt_core_null_object_check(game);
        return current;
    };

    while (static_cast<s32>(index) <
           static_cast<s32>(__builtin_bswap32(word(game, word(game, frame.at(0x50u)) + 0xE8u)))) {
        const Ptr<Object_0888EBA8_result> record = func_0888EBA8(game, word(game, frame.at(0x54u)), index);
        hMap_new_object(game, frame.at(0x40u));

        Ptr<Object_08842CB8_target_object> target_object = object();
        Ptr<Object_08842CB8_table_of_methods> table_of_methods = target_object->method_table;
        u32 method = table_of_methods->method;
        String_from_text(game, &local_30, text_08C9C710, frame.at(7u));
        StringObject_make(game, &local_34, pointer_cast<u32>(&local_30));
        hUInt_new_object_for_2(game, &local_2C, __builtin_bswap32(record->f0));
        call_pointer(game, method, {target_object, address_of(local_34), address_of(local_2C)});
        gt_core_holder_destroy(game, &local_2C);
        gt_core_holder_destroy(game, &local_34);
        release(0x30u, 3u);

        target_object = object();
        table_of_methods = target_object->method_table;
        method = table_of_methods->method;
        String_from_text(game, &local_24, text_08C9C718, frame.at(6u));
        StringObject_make(game, &local_28, pointer_cast<u32>(&local_24));
        hUInt_new_object_for_2(game, &local_20, __builtin_bswap32(record->f4));
        call_pointer(game, method, {target_object, address_of(local_28), address_of(local_20)});
        gt_core_holder_destroy(game, &local_20);
        gt_core_holder_destroy(game, &local_28);
        release(0x24u, 2u);

        target_object = object();
        table_of_methods = target_object->method_table;
        method = table_of_methods->method;
        String_from_text(game, &local_18, text_08C9C724, frame.at(5u));
        StringObject_make(game, &local_1C, pointer_cast<u32>(&local_18));
        hUInt_new_object_for_2(game, &local_14, __builtin_bswap32(record->fC));
        call_pointer(game, method, {target_object, address_of(local_1C), address_of(local_14)});
        gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_1C);
        release(0x18u, 1u);

        target_object = object();
        table_of_methods = target_object->method_table;
        method = table_of_methods->method;
        String_from_text(game, &local_C, text_08C9C734, frame.at(4u));
        StringObject_make(game, &local_10, pointer_cast<u32>(&local_C));
        hUInt_new_object_for_2(game, &local_8, __builtin_bswap32(record->f10));
        call_pointer(game, method, {target_object, address_of(local_10), address_of(local_8)});
        gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_10);
        release(0xCu, 0u);

        const u32 slot = word(game, local_3C + 0x14u) + (index << 2);
        if (slot != frame.at(0x40u)) gt_core_holder_reset(game, slot, word(game, frame.at(0x40u)));
        gt_core_holder_destroy(game, frame.at(0x40u));
        ++index;
    }
    const u32 destination = word(game, frame.at(0x58u));
    if (destination != address_of(local_3C)) gt_core_holder_reset(game, destination, local_3C);
    return gt_core_holder_destroy(game, &local_3C);
}

// Constructor: vtable 0x08CBD9A8u at +0; a member of 0x8u bytes from 0x08B62344, built by 0x0888EC10u, at +0x14u.
// Its function-local static at 0x08D75188u (guard byte 0x08D75180u; first use: 0x08B6441C takes the guard, then vtable 0x08CBEBD8u and 0x08B64494 releases it)
// is stored at +0x14u+4. v0/v1 are 0x08D70000u unless a call left them.
GT_FUNCTION(0x08843230u, mReplayInfo_construct, Void, (Game &game, Ptr<mReplayInfo> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = methods_of_mReplayInfo;
    const Ptr<Object_0888EC10> member = static_cast<u32>(operator_new(game, 0x8u));
    create_object_and_get_singleton(game, member);
    self->handle.f0 = member;
    const Ptr<Object_08843230_handle> handle = address_of(self->handle);
    const Ptr<s8> guard = table_replay_info_is_ready;
    const Ptr<u32> object = table_replay_info_instance;
    const u32 flag = static_cast<u32>(*guard);
    if (flag == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, guard));
        if (acquired != 0u) {
            *object = methods_08CBEBD8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    handle->f4 = object;
}

GT_FUNCTION(0x088432E0u, mReplayInfo_new_object, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x20u);
    const Ptr<mReplayInfo> object = allocate_memory(game, 0x1Cu, 0x4u);
    mReplayInfo_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, out, frame.at(0u));
}

// mReplayInfo_new_into(target): mReplayInfo_new_object builds a value object in the frame, which goes to target.
GT_FUNCTION(0x08843330u, mReplayInfo_new_into, Word, (Game &game, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    mReplayInfo_new_object(game, &temporary);
    {
        if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
}

GT_FUNCTION(0x08843370u, mReplayInfo_new_object_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mReplayInfo> block = allocate_memory(game, 0x1Cu, 4u);
    mReplayInfo_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x088433C0u, mRaceBuildParameter_the_class, Word, (Game &game)) {
    return g_mracebuildparameter_class;
}

GT_FUNCTION(0x088433CCu, mRaceBuildParameter_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mracebuildparameter_class = result;
    return result;
}

GT_FUNCTION(0x088433F0u, mRaceBuildParameter_forget_class, Word, (Game &game)) {
    g_mracebuildparameter_class = 0u;
    return ((data_race_build_parameter_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x088433FCu, mRaceBuildParameter_holder_class, Word, (Game &game)) {
    return mRaceBuildParameter_the_class(game);
}

GT_FUNCTION(0x08843404u, func_08843404, Word, (Game &game, Ptr<Object_08843404> self)) {
    return self->f14;
}

GT_FUNCTION(0x0884340Cu, func_0884340C, Void, (Game &)) {
}

GT_FUNCTION(0x08843414u, mRaceBuildParameter_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_race_build_parameter_class_record, text_08C9C78C, 0x1Cu, 0x088433CCu, 0x08844174u, 0x088433F0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08843470u, mRaceBuildParameter_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08843470_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mRaceBuildParameter_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x088434DCu, func_088434DC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088434E4u, func_088434E4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x088434ECu, func_088434EC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088434F4u, func_088434F4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x088435A8u, mRaceBuildParameter_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRaceBuildParameter_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08843680u, mRaceBuildParameter_topologyType, Word, (Game &game, u32 slot, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mRaceBuildParameter_holder_from(game, &local_0, source);
    const Ptr<Object_08843404> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08843680_record> record = func_08843404(game, handle);
    adhoc_new_integer_object(game, address_of(local_4), record->topology_type);
    if (slot != address_of(local_4)) gt_core_holder_reset(game, slot, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x088438D0u, MRaceBuildParameter_flushClientCandidates, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceBuildParameter_holder_from(game, &sp, source);
    const Ptr<Object_08843404> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D43A8> inner = func_08843404(game, object);
    clear_record_storage(game, inner);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08843924u, MRaceBuildParameter_setDefault, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    mRaceBuildParameter_holder_from(game, &sp, source);
    const Ptr<Object_08843404> object = sp;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088D43A8> inner = func_08843404(game, object);
    reset_record_and_fields(game, inner);
    return gt_core_holder_destroy(game, &sp);
}

GT_FUNCTION(0x08843A60u, mRaceBuildParameter_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mRaceBuildParameter_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08843DF4u, mRaceBuildParameter_vehiclePacketInterval, Word, (Game &game, u32 slot, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mRaceBuildParameter_holder_from(game, &local_0, source);
    const Ptr<Object_08843404> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08843DF4_record> record = func_08843404(game, handle);
    adhoc_new_integer_object(game, address_of(local_4), record->vehicle_packet_interval);
    if (slot != address_of(local_4)) gt_core_holder_reset(game, slot, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
