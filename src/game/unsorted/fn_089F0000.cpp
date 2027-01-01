// Functions from 089F0000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089F09D4u, func_089F09D4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x089F09DCu, func_089F09DC, Void, (Game &game, Ptr<u32> target, u32 source)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x089F09E4u, func_089F09E4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

GT_FUNCTION(0x089F09ECu, func_089F09EC, Void, (Game &game, u32 target, Ptr<Object_089F09EC_1> source)) {
    gt_core_holder_copy(game, target, pointer_cast<Object_08A5BA78_1>(source));
}

// Class_08CD9610_construct_2 with other constants:
GT_FUNCTION(0x089F09F4u, Class_08CCFA50_construct, Void, (Game &game, Ptr<Object_089F09F4> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
        self->method_table = methods_08CCFA50;
    }
    reset_08(game, address_of(self->fC));
}

GT_FUNCTION(0x089F0A28u, Class_08CCFA50_construct_2, Void, (Game &game, Ptr<Object_089F09F4> self)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
            self->method_table = methods_08CCFA50;
        }
    }
    reset_08(game, address_of(self->fC));
}

// Class_08CCFA50_destroy_and_free(this): deleting destructor — vtable 0x08CCFA50, the member +0xC (func_08B0B0FC), base
// func_08A5BB5C, 40 bytes.
GT_FUNCTION(0x089F0A5Cu, Class_08CCFA50_destroy_and_free, Void, (Game &game, Ptr<Object_089F09F4> self)) {
    self->method_table = methods_08CCFA50;
    {
        GT_FRAME(0x10u);
        (void)func_08B0B0FC(game);
        func_08A5BB5C(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089F0AA4u, Class_08CCFA50_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const Ptr<Object_089F09F4> object = allocate_memory(game, 0x28u, 0x4u);
    Class_08CCFA50_construct_2(game, object);
    local_0.f0 = object;
    gt_core_holder_copy_2(game, out, &local_0);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw self, 0x4(self)
// 0x0885F428: j 0x0885F3FC; lw self, 0x0(self)
// 0x08891560: j 0x088910E4; lw self, 0x0(self)
// 0x088A3710: j 0x088A5E5C; addiu self, self, 0x8
// 0x089F0AF4: j 0x08B0B8CC; addiu self, self, 0xC
GT_FUNCTION(0x089F0AF4u, func_089F0AF4, Void, (Game &game, Ptr<Object_089F0AF4> self, u32 source)) {
    load_gpb_file(game, address_of(self->gpb_file), source);
}

GT_FUNCTION(0x089F0AFCu, func_089F0AFC, Void, (Game &game, Ptr<Object_089F0AF4> self)) {
    release_decoded_buffer(game, address_of(self->gpb_file));
}

GT_FUNCTION(0x089F0B04u, func_089F0B04, Word, (Game &game, u32 self, u32 key, Ptr<u8> okay, Ptr<Object_089F0B04_3> size)) {
    return load_entry_data_by_key(game, self + 0xCu, key, okay, size);
}

GT_FUNCTION(0x089F0B0Cu, contains_key, Word, (Game &game, u32 object, u32 key)) {
    const u32 container = object + 0xCu;
    {
        GT_FRAME(0x10u);
        {
            const u32 result = has_entry(game, container, key);
            return result;
        }
    }
}

GT_FUNCTION(0x089F0B28u, func_089F0B28, Word, (Game &game, u32 self, u32 key)) {
    return get_entry_size(game, self + 12u, key);
}

GT_FUNCTION(0x089F0B30u, Class_08CCFA50_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    const Ptr<Object_089F09F4> object = allocate_memory(game, 0x28u, 0x4u);
    Class_08CCFA50_construct_2(game, object);
    local_0.f0 = object;
    return gt_core_holder_copy_2(game, out, &local_0);
}

GT_FUNCTION(0x089F0BB8u, Class_08CCFA50_destroy, Word, (Game &game, Ptr<Object_089F09F4> self)) {
    self->method_table = methods_08CCFA50;
    {
        GT_FRAME(0x10u);
        func_08B0B0FC(game);
    }
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x089F0BF0u, mFunctionEvent_the_class, Word, (Game &game)) {
    return g_m_function_event_class;
}

GT_FUNCTION(0x089F0BFCu, mFunctionEvent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_function_event_class = result;
    return result;
}

GT_FUNCTION(0x089F0C20u, mFunctionEvent_forget_class, Word, (Game &game)) {
    g_m_function_event_class = 0u;
    return ((data_function_event_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F0C2Cu, mFunctionEvent_holder_class, Word, (Game &game)) {
    return mFunctionEvent_the_class(game);
}

GT_FUNCTION(0x089F0C34u, mFunctionEvent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_function_event_class_record, text_08CA7FF0, 0x2Cu, 0x089F0BFCu, 0x089F1054u, 0x089F0C20u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089F0C90u, mFunctionEvent_notify_listener, Word, (Game &game, Ptr<mFunctionEvent> self)) {
    // If there is a listener, hands it the list's element count with an empty string.
    GT_FRAME(0x20);
    GT_LOCAL(u32, local_0, 0u);
    if (self->holder != 0) {
        Holder_make_empty(game, address_of(local_0));
        const Ptr<Object_089F0C90_listener> listener = self->holder;
        if (listener == 0) gt_core_null_object_check(game);
        const Ptr<Object_089F0C90_table> table = listener->f0;
        const u32 begin = self->begin;
        const u32 end = self->end;
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        call_pointer(game, table->notify_listener, {listener, address_of(local_0), count, begin});
        gt_core_holder_destroy(game, &local_0);
    }
    return 1;
}

GT_FUNCTION(0x089F0D14u, func_089F0D14, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAC0(game, target, source);
}

GT_FUNCTION(0x089F0D1Cu, func_089F0D1C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAC0(game, target, source);
}

GT_FUNCTION(0x089F0D24u, func_089F0D24, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAB0(game, target, source);
}

GT_FUNCTION(0x089F0D2Cu, func_089F0D2C, Word, (Game &game, u32 target, u32 source)) {
    return func_089FDAB0(game, target, source);
}

GT_FUNCTION(0x089F0D34u, mFunctionEvent_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089F0D34_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mFunctionEvent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089F0DE0u, mFunctionEvent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089FDAB0(game, out, &g_empty_holder);  // a holder that holds nothing
    mFunctionEvent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089F0E20u, mFunctionEvent_holder_from_2, Word, (Game &game, u32 object, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_089FDAB0(game, object, &g_empty_holder);
    }
    return mFunctionEvent_take_or_empty(game, object, argument_value);
}

// mFunctionEvent_destroy_and_free(this): deleting destructor — vtable 0x08CBA5F8, the string vector +0x20 (destroy_holder_range, storage
// freed), the value +0x1C, base func_089FDE00, 44 bytes.
GT_FUNCTION(0x089F0ECCu, mFunctionEvent_destroy_and_free, Void, (Game &game, Ptr<mFunctionEvent> self)) {
    self->method_table = methods_of_mFunctionEvent;
    GT_FRAME(0x20u);
    (void)destroy_holder_range(game, self->begin, self->end, frame.at(0u));
    if (const u32 data = self->begin; data != 0u)
        (void)free_memory(game, data);
    (void)gt_core_holder_destroy(game, address_of(self->holder));
    (void)func_089FDE00(game, pointer_cast<mEvent>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x089F1060u, assign_held_object, Void, (Game &game, u32 owner, Ptr<Object_089F1060_1> object)) {
    const u32 member = owner + 0x1Cu;
    if (member == object) return;
    gt_core_holder_reset(game, member, object->held_object);
}

// 0x089F1120 (a0 = self): vtable 0x08CBA5F8, the vector at +0x20 trimmed by 0x08B856B0(begin, end, sp), its storage
// released when begin is not null (0x08A5BC54(begin, (end-begin), 4)), +0x1C cleared, then 0x089FDE00(self).
GT_FUNCTION(0x089F1120u, mFunctionEvent_destroy_2, Word, (Game &game, Ptr<mFunctionEvent> self)) {
    const Ptr<Object_089F1120_range> range = self + 0x20u;
    GT_FRAME(0x20u);
    self->method_table = methods_of_mFunctionEvent;
    destroy_holder_range(game, range->f0, range->f4, frame.at(0u));
    const u32 begin = range->f0;
    if (begin != 0u) {
         // v0 holds the begin the free gets
        free_memory(game, begin);
    }
    gt_core_holder_destroy(game, address_of(self->holder));
    return func_089FDE00(game, pointer_cast<mEvent>(self));
}

// mFunctionEvent_construct_2: allocates count words, copies the source list into it, and calls gt_core_holder_reset for each slot that differs.
GT_FUNCTION(0x089F11A0u, mFunctionEvent_construct_2, Word, (Game &game, Ptr<mFunctionEvent> self, Ptr<u32> allocator, u32 count, Ptr<u32> source0)) {
    GT_FRAME(0x40u);
    const u32 sp = frame.at(0);
    const u32 bytes = count << 2;
    mEvent_construct(game, pointer_cast<Object_089FD978>(self));
    self->method_table = methods_of_mFunctionEvent;
    Holder_copy_3(game, self + 0x1Cu, allocator);
    self->begin = 0u;
    self->end = 0u;
    put(game, self + 0x28u, 0u);
    const u32 base = allocate_memory(game, bytes, 4u);
    put(game, self + 0x28u, base + bytes);
    self->begin = base;
    self->end = base;
    Holder_make_empty(game, sp + 4u);
    fill_with_holder_copies(game, base, count, sp + 4u);
    u32 result = gt_core_holder_destroy(game, sp + 4u);
    const u32 end = bytes + self->begin;
    self->end = end;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        Ptr<u32> source = source0;
        do {
            const u32 p = self->begin + (index << 2);
            ++index;
            if (source != p) {
                result = gt_core_holder_reset(game, p, *source);
            } else {
                result = p;
            }
            ++source;
        } while (index != count);
    }
    return result;
}

// 0x089F13E8 (a0 = object, a1..a3): allocates a 0x2C-byte record (0x08A5BC20(0x2C, 4)), fills it with
// 0x089F12C4(record, a1, a2, a3) and registers it with 0x089FDAB0 through a one-word stack record.
GT_FUNCTION(0x089F13E8u, create_and_register_function_event, Void, (Game &game, u32 self, u32 first, u32 second, Ptr<u32> third)) {
    GT_FRAME(0x30u);
    const Ptr<mFunctionEvent> record = allocate_memory(game, 0x2Cu, 4u);
    mFunctionEvent_construct(game, record, first, second, third);
    put(game, frame.at(0), record);
    func_089FDAB0(game, self, frame.at(0));
}

// create_function_event(holder *out): out = create_and_register_function_event(&fresh, 0, 0).
GT_FUNCTION(0x089F1468u, create_function_event, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)create_and_register_function_event(game, address_of(local_4), address_of(local_0), 0u, 0u);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089F16E8u, mFrameImageFace_the_class, Word, (Game &game)) {
    return g_m_frame_image_face_class;
}

GT_FUNCTION(0x089F16F4u, mFrameImageFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_frame_image_face_class = result;
    return result;
}

GT_FUNCTION(0x089F1718u, mFrameImageFace_forget_class, Word, (Game &game)) {
    g_m_frame_image_face_class = 0u;
    return ((data_frame_image_face_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089F1724u, mFrameImageFace_holder_class, Word, (Game &game)) {
    return mFrameImageFace_the_class(game);
}

GT_FUNCTION(0x089F172Cu, func_089F172C, Word, (Game &, u32 self)) {
    return self + 556u;
}

GT_FUNCTION(0x089F1734u, func_089F1734, Word, (Game &, u32 self)) {
    return self + 560u;
}

GT_FUNCTION(0x089F173Cu, func_089F173C, Word, (Game &, u32 self)) {
    return self + 564u;
}

GT_FUNCTION(0x089F1744u, func_089F1744, Word, (Game &, u32 self)) {
    return self + 568u;
}

GT_FUNCTION(0x089F174Cu, func_089F174C, Word, (Game &, u32 self)) {
    return self + 572u;
}

GT_FUNCTION(0x089F1754u, func_089F1754, Word, (Game &, u32 self)) {
    return self + 576u;
}

GT_FUNCTION(0x089F175Cu, func_089F175C, Word, (Game &, u32 self)) {
    return self + 580u;
}

GT_FUNCTION(0x089F1764u, func_089F1764, Word, (Game &, u32 self)) {
    return self + 584u;
}

GT_FUNCTION(0x089F176Cu, func_089F176C, Word, (Game &game, u32 self)) {
    return func_089DFA28(game, self);
}

GT_FUNCTION(0x089F1774u, func_089F1774, Word, (Game &game, u32 self, Ptr<u32> text, u32, u32, u32, u32, u32, u32)) {
    return set_image_path(game, self, text);
}

// Runs the base step, then vtable slot 0x230 with 1.
GT_FUNCTION(0x089F177Cu, mFrameImageFace_set_owner_value_and_refresh, Word, (Game &game, Ptr<Object_089E1C90> self, u32 context)) {
    {
        GT_FRAME(0x10u);
        mImageFace_set_owner_value_and_mark_dirty(game, pointer_cast<mImageFace>(self), context);
    }
    const Ptr<Object_089F177C_table> table = self->method_table;
    low_word_before(game, table);
    return call_address(game, table->refresh_method, {self, 1u}).v0;
}

GT_FUNCTION(0x089F17B0u, mFrameImageFace_call_member, Word, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_089F17B0_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089F17B0_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089F17B0_slot> slot = object->f0 + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// One-time registration, only for command 1 with priority 0xFFFF: two registry calls, then ten {word, word} rows, each copied
// to the frame and registered in order. Returns the last registration's result; the early exits leave 1 or 0xFFFF.
GT_FUNCTION(0x089F1850u, mFrameImageFace_enlist_class, Word, (Game &game, u32 command, u32 priority)) {
    if (command != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x60u);
    ClassRecord_enlist(game, &g_frame_image_face_class_record, text_08CA808C, 0x280u, 0x089F16F4u, 0x089F4500u, 0x089F1718u);
    func_0897D534(game, &g_08CF58C8, text_08CA808C, 0x089F46C4u, 0x089F4680u);
    struct Row {
        u32 pair_address;
        u32 descriptor;
        u32 name;
        u32 offset;
    };
    static constexpr Row rows[] = {
        {method_08C8D944, data_08CF5984, text_08CA809C, 0x48u}, {method_08C8D93C, data_08CF5974, text_08CA80AC, 0x40u},
        {method_08C8D934, data_08CF5964, text_08CA80BC, 0x38u}, {method_08C8D92C, data_08CF5954, text_08CA80CC, 0x30u},
        {method_08C8D924, data_08CF5944, text_08CA80DC, 0x28u}, {method_08C8D91C, data_08CF5934, text_08CA80EC, 0x20u},
        {method_08C8D914, data_08CF5924, text_08CA80FC, 0x18u}, {method_08C8D90C, data_08CF5914, text_08CA810C, 0x10u},
        {method_08C8D904, data_08CF5904, text_08CA811C, 0x8u},  {method_08C8D8FC, data_08CF58F4, text_08CA8128, 0x0u},
    };
    u32 result = 0u;
    for (const Row &row : rows) {
        const u32 first = word(game, row.pair_address);
        const u32 second = word(game, row.pair_address + 4u);
        put(game, frame.at(row.offset), first);
        put(game, frame.at(row.offset + 4u), second);
        result = register_frame_image_face_property(game, row.descriptor, row.name, frame.at(row.offset));
    }
    return result;
}

GT_FUNCTION(0x089F24B8u, func_089F24B8, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089F24C0u, func_089F24C0, Word, (Game &game, u32 target, u32 source)) {
    return func_089E119C(game, target, source);
}

GT_FUNCTION(0x089F24C8u, func_089F24C8, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089F24D0u, func_089F24D0, Word, (Game &game, u32 target, u32 source)) {
    return func_089E118C(game, target, source);
}

GT_FUNCTION(0x089F24D8u, mFrameImageFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089E119C(game, out, &g_empty_holder);  // a holder that holds nothing
    mFrameImageFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089F2518u, mFrameImageFace_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089E119C(game, out, &g_empty_holder);  // a holder that holds nothing
    mFrameImageFace_take_or_empty(game, out, source);
}

// mFrameImageFace_draw_nine_slice_frame(self, object): after draw_back_border(), byte object->+0x118 = 1 and the object's virtual slot 0x110(object,
// (self->+0x1A0 >> 6) & 3) runs; when func_08A06EC8(self) == 1 the slot 0x108 of the object gets (object,
// func_08A06E94(self, 0)). copy_member_under_lock_2(frame +0, self) fills a frame value; nine words are gathered at frame +0x24
// (self +0x25C / +0x24C / +0x260 / +0x254, frame word +0, self +0x258 / +0x264 / +0x250 / +0x268). total_x = func_089A8B68(object),
// total_y = func_089A8B80(object). With only the first word set and its object's virtual slot 0x28 answering non-zero, that
// object (halfwords +0x12 / +0x14 as divisors of self +0x26C / +0x270) and the constant records at 0x08CDEB10 / 0x08CDEB30
// feed three calls of draw_textured_vertices(self, object, record, frame +4, frame +0x48 / +0x4C / +0x50). Otherwise a table of nine
// 16-byte rectangles (frame +0x48) is built from the totals and the self +0x26C / +0x270 floats (zero where no neighbour word
// is set) and draw_image_quad_with_gradient(self, object, word, rectangle) runs for each non-zero gathered word. Then the object's virtual
// slot 0x114, clear_state_fields(object), draw_front_border(self, object) and the destruction gt_core_holder_destroy(frame +0).
GT_FUNCTION(0x089F25E0u, mFrameImageFace_draw_nine_slice_frame, Word, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_08809BB0_1> object)) {
    GT_FRAME(0x110u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_4C, 0x4Cu);
    draw_back_border(game, pointer_cast<Object_08A076B4>(self), object);
    object->drawn = 1u;
    call_virtual(game, object, 0x110u, {object, (self->f1A0 >> 6) & 3u});
    if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(self)) == 1u) {
        const u32 handler = object->method_table->callback;
        const u32 argument = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), 0u);
        call_address(game, handler, {object, argument});
    }
    copy_member_under_lock_2(game, address_of(local_0), pointer_cast<Object_089E0570_1>(self));
    const u32 gathered = frame.at(0x24u);
    put(game, frame.at(0x24u), self->slots[4u].f0);
    put(game, frame.at(0x30u), self->slots[2u].f0);
    put(game, frame.at(0x38u), self->slots[3u].f0);
    put(game, frame.at(0x40u), self->slots[1u].f0);
    put(game, frame.at(0x44u), self->slots[7u].f0);
    put(game, frame.at(0x28u), self->slots[0u].f0);
    put(game, frame.at(0x2Cu), self->slots[5u].f0);
    put(game, frame.at(0x34u), local_0);
    put(game, frame.at(0x3Cu), self->slots[6u].f0);
    const float total_x = func_089A8B68(game, object);
    const float total_y = func_089A8B80(game, object);
    u32 mask = 0u;
    for (u32 index = 0u; index < 9u; ++index) {
        if (word(game, gathered + index * 4u) != 0u) mask |= 1u << index;
    }
    const Ptr<Object_089F2028_2> first_item = word(game, frame.at(0x24u));
    const float corner_width = float_at(game, self + 0x26Cu);
    const float corner_height = float_at(game, self + 0x270u);
    bool use_record = false;
    if (mask == 1u && first_item != 0u) {
        use_record = call_virtual(game, first_item, 0x28u, {first_item}).v0 != 0u;
    }
    if (use_record) {
        object->drawn = 1u;
        object->delegate = pointer_cast<Object_089E02C4_2>(first_item);
        const float one = float_of(0x3F800000u);
        const float item_width = static_cast<float>(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(first_item->item_width)))));
        const float item_height = static_cast<float>(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(first_item->item_height)))));
        const float far_y = total_y - corner_height;
        const float ratio_x = corner_width / item_width;
        const float far_x = total_x - corner_width;
        const float ratio_y = corner_height / item_height;
        const u32 x_first = g_nine_slice_x_first;
        const u32 x_fifth = g_nine_slice_x_fifth;
        const u32 x_last = g_nine_slice_x_last;
        const u32 y_first = g_nine_slice_y_first;
        const u32 y_last = g_nine_slice_y_last;
        const u32 y_fifth = g_nine_slice_y_fifth;
        const u32 record = frame.at(4u);
        put(game, frame.at(4u), x_first);
        put(game, frame.at(0x14u), x_fifth);
        put(game, frame.at(0x20u), x_last);
        put_float(game, frame.at(0xCu), far_x);
        put(game, frame.at(0x48u), y_first);
        put_float(game, frame.at(0x1Cu), one - ratio_x);
        put(game, frame.at(0x58u), y_fifth);
        put_float(game, frame.at(0x60u), one - ratio_y);
        put(game, frame.at(0x64u), y_last);
        put_float(game, frame.at(0x50u), far_y);
        put_float(game, frame.at(8u), corner_width);
        put_float(game, frame.at(0x18u), ratio_x);
        local_4C = corner_height;
        put_float(game, frame.at(0x5Cu), ratio_y);
        put_float(game, frame.at(0x10u), total_x);
        put_float(game, frame.at(0x54u), total_y);
        draw_textured_vertices(game, self, object, first_item, record, frame.at(0x48u));
        draw_textured_vertices(game, self, object, first_item, record, &local_4C);
        draw_textured_vertices(game, self, object, first_item, record, frame.at(0x50u));
    } else {
        // items 0 to 8 are the cells of a 3 x 3 grid, row by row
        const u32 item_1 = word(game, frame.at(0x28u));
        const u32 item_2 = word(game, frame.at(0x2Cu));
        const u32 item_3 = word(game, frame.at(0x30u));
        const u32 item_5 = word(game, frame.at(0x38u));
        const u32 item_6 = word(game, frame.at(0x3Cu));
        const u32 item_7 = word(game, frame.at(0x40u));
        const u32 item_8 = word(game, frame.at(0x44u));
        const float left = (first_item == 0u && item_3 == 0u && item_6 == 0u) ? 0.0f : corner_width;
        const bool has_top_row = first_item != 0u || item_1 != 0u || item_2 != 0u;
        const float top = has_top_row ? corner_height : 0.0f;
        const float right_width = ((has_top_row && item_2 != 0u) || item_5 != 0u || item_8 != 0u) ? corner_width : 0.0f;
        const float bottom_height = (item_6 != 0u || item_7 != 0u || item_8 != 0u) ? corner_height : 0.0f;
        const float right = total_x - right_width;
        const float bottom = total_y - bottom_height;
        const float zero = 0.0f;
        const float values[] = {zero, zero, left, top,    left, zero, right, top,    right, zero, total_x, top,
                                zero, top, left, bottom,  left, top, right, bottom,  right, top, total_x, bottom,
                                zero, bottom, left, total_y, left, bottom, right, total_y, right, bottom, total_x, total_y};
        // Nine rectangles of four floats starting at frame +0x48.
        for (u32 index = 0u; index < 9u; ++index) {
            for (u32 member = 0u; member < 4u; ++member) {
                put_float(game, frame.at(0x48u) + index * 0x10u + member * 4u, values[index * 4u + member]);
            }
        }
        u32 rectangle = frame.at(0x48u);
        for (u32 index = 0u; index < 9u; ++index, rectangle += 0x10u) {
            const Ptr<Object_089F1AEC_2> item = word(game, gathered + index * 4u);
            if (item != 0u) draw_image_quad_with_gradient(game, self, object, item, rectangle);
        }
    }
    call_virtual(game, object, 0x114u, {object});
    clear_state_fields(game, object);
    draw_front_border(game, pointer_cast<Object_08A076B4>(self), object);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089F2DC8u, func_089F2DC8, Void, (Game &game, Ptr<Object_089F2DC8> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->f22C), path);
    {
        u32 offset = 556u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

GT_FUNCTION(0x089F2E30u, func_089F2E30, Void, (Game &game, Ptr<Object_089F2E30> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->path), path);
    {
        u32 offset = 560u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

GT_FUNCTION(0x089F2E98u, func_089F2E98, Void, (Game &game, Ptr<Object_089F2E98> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->f234), path);
    {
        u32 offset = 564u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

// func_089F2F00(this, text): as func_089F2F68 with the name +0x238 and the value +0x258.
GT_FUNCTION(0x089F2F00u, func_089F2F00, Void, (Game &game, Ptr<mFrameImageFace> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    {
        GT_FRAME(0x20u);
        (void)String_assign(game, address_of(self->f238), path);
        {
            u32 local = frame.at(0u);
            (void)func_089E4C14(game, local, kLookupTable);
            if (self + 600u != local) (void)gt_core_holder_reset(game, self + 600u, word(game, local));
            gt_core_holder_destroy(game, local);
        }
    }
    self->f60 &= ~0x80u;
}

// func_089F2F68(this, text): the name +0x23C = text, the value +0x25C reset (func_089E4C14 with
// kLookupTable), bit 7 of +0x60 cleared.
GT_FUNCTION(0x089F2F68u, func_089F2F68, Void, (Game &game, Ptr<Object_089F2F68> self, Ptr<u32> name_text)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    {
        GT_FRAME(0x20u);
        (void)String_assign(game, address_of(self->f23C), name_text);
        {
            u32 local = frame.at(0u);
            (void)func_089E4C14(game, local, kLookupTable);
            if (self + 604u != local) (void)gt_core_holder_reset(game, self + 604u, word(game, local));
            gt_core_holder_destroy(game, local);
        }
    }
    self->f60 &= ~0x80u;
}

GT_FUNCTION(0x089F2FD0u, func_089F2FD0, Void, (Game &game, Ptr<Object_089F2FD0> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->path), path);
    {
        u32 offset = 576u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

GT_FUNCTION(0x089F3038u, func_089F3038, Void, (Game &game, Ptr<Object_089F3038> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->path), path);
    {
        u32 offset = 580u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

// Path setters (path_setter): func_089F30A0 (+0x248), func_089F3038 (+0x244), func_089F2FD0 (+0x240),
// func_089F2E98 (+0x234), func_089F2E30 (+0x230), func_089F2DC8 (+0x22C).
GT_FUNCTION(0x089F30A0u, func_089F30A0, Void, (Game &game, Ptr<Object_089F30A0> self, Ptr<u32> path)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    (void)String_assign(game, address_of(self->f248), path);
    {
        u32 offset = 584u + 32u;
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + offset != local) (void)gt_core_holder_reset(game, self + offset, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    self->f60 &= ~0x80u;
}

// mFrameImageFace_reload_images(self, force): mImageFace_reload_images(self, force & 0xFF), then for each of the eight name strings at
// self+0x22C..0x248 the value object at self+0x24C..0x268 is (re)built when `force` or the slot is still 0: a non-empty
// name goes through get_or_create_value_object(temp, resolve_cached_live_target(self), &name, 0, 0, 1), an empty one gives
// func_089E4C14(temp, D_08CF6ED8) (as mFrameImageFace_copy_from does); gt_core_holder_reset(slot, *temp) stores it and gt_core_holder_destroy
// destroys the temporary (sp + 0x3C - 8k for a name, sp + 0x38 - 8k for the default).
// v0 = the last call's answer, or the last slot when it is kept.
GT_FUNCTION(0x089F3108u, mFrameImageFace_reload_images, Word, (Game &game, Ptr<Object_089E1C90> self, u32 force_word)) {
    const u32 force = force_word & 0xFFu;
    GT_FRAME(0x60u);
    u32 result = mImageFace_reload_images(game, self, force);
    for (u32 k = 0u; k != 8u; ++k) {
        const Ptr<u32> name = address_of(self->names[k]);
        const Ptr<Object_089F3108_slot> slot = address_of(self->slots[k]);
        if (force == 0u && slot->f0 != 0u) {
            result = slot->f0;
            continue;
        }
        u32 temp;
        if (word(game, *name - 0xCu) != 0u) {
            temp = frame.at(0x3Cu - 8u * k);
            const Ptr<Object_089A41A8> owner = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
            get_or_create_value_object(game, temp, owner, pointer_cast<u32>(name), 0u, 0u, 1u);
        } else {
            temp = frame.at(0x38u - 8u * k);
            func_089E4C14(game, temp, &g_empty_holder);
        }
        if (slot != temp) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), word(game, temp));
        result = gt_core_holder_destroy(game, temp);
    }
    return result;
}

// mFrameImageFace_reset_value_and_destroy_tree(this): mImageFace_reset_value_and_destroy_tree(this), then the eight holders +0x24C..+0x268 reset to the value
// func_089E4C14 makes of the null value.
GT_FUNCTION(0x089F3610u, mFrameImageFace_reset_value_and_destroy_tree, Void, (Game &game, Ptr<Object_089E1C90> self, u32 context)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x40u);
    (void)mImageFace_reset_value_and_destroy_tree(game, pointer_cast<mImageFace>(self), context);
    for (u32 k = 0u; k < 8u; ++k) {
        const u32 local = frame.at(28u - 4u * k);
        const Ptr<Object_089F3108_slot> field = address_of(self->slots[k]);
        (void)func_089E4C14(game, local, kNullValue);
        if (field != local) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(field), word(game, local));
        gt_core_holder_destroy(game, local);
    }
}

// 0x089F3A70: constructor — vtable words, eight sub-object initialisers and two 16.0f fields; v0 is the last initialiser's.
GT_FUNCTION(0x089F3A70u, mFrameImageFace_construct_2, Word, (Game &game, Ptr<Object_089E1C90> self)) {
    GT_FRAME(0x10u);
    mImageFace_construct_2(game, pointer_cast<mImageFace>(self));
    self->method_table = pointer_cast<Object_089F177C_table>(methods_of_mFrameImageFace);
    self->secondary_method_table = methods_08CC84C4;
    const u32 shared = &g_empty_string_table;
    self->names[7u] = shared;
    self->names[0u] = shared;
    self->names[1u] = shared;
    self->names[2u] = shared;
    self->names[3u] = shared;
    self->names[4u] = shared;
    self->names[5u] = shared;
    self->names[6u] = shared;
    for (u32 offset = 0x24Cu; offset <= 0x264u; offset += 4u) {
        func_089E4C14(game, self + offset, &g_empty_holder);
    }
    const u32 result = func_089E4C14(game, self + 0x268u, &g_empty_holder);
    put_float(game, self + 0x270u, 16.0f);
    put(game, self + 0x274u, 0u);
    put_float(game, self + 0x26Cu, 16.0f);
    return result;
}

GT_FUNCTION(0x089F3C40u, mFrameImageFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089E1C90> object = allocate_memory(game, 0x280u, 0x4u);
    mFrameImageFace_construct(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089F3C90u, mFrameImageFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mFrameImageFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089F3D20u, mFrameImageFace_destroy_2, Word, (Game &game, Ptr<Object_089E1C90> self)) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    GT_FRAME(0x20u);

    self->method_table = pointer_cast<Object_089F177C_table>(methods_of_mFrameImageFace);
    self->secondary_method_table = methods_08CC84C4;

    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) gt_core_holder_destroy(game, self + offset);

    u32 slot = 7u;
    for (u32 offset = 0x248u; offset >= 0x22Cu; offset -= 4u, --slot) {
        const u32 characters = word(game, self + offset);
        const u32 rep = characters - 0xCu;
        if (rep == kEmptyRep) continue;
        const s32 references = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, rep);
    }

    return mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
}

} // namespace gt::game
