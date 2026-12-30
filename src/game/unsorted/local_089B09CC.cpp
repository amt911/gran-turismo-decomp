// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float value) {
    const u32 result = call_address(game, target, arguments, {value}).v0;
    return result;
}

} // namespace

// Rebuilds a list owner: clears its bounds record, orders pending items into the list, moves the current item and refreshes it.
GT_FUNCTION(0x089B09CCu, func_089B09CC, Word, (Game &game, Ptr<Object_08809BB0_1> self, float argument_value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Object_089DFAC0_1, local_8, 8u);
    const Ptr<Object_089AD0E0_entry> record = self->fB0;
    self->f110 = argument_value;
    self->fB4 = 0u;
    record->f0 = 0u;
    record->f4 = 0u;
    record->f8 = gt::bits(g_08CDE764);
    record->f10.f0 = float_of(0x3F800000u);
    record->fC = gt::bits(g_08CDE760);
    const Ptr<Object_08B4EB70> tail = address_of(record->f10);
    tail->f20 = float_of(0x3F800000u);
    tail->fC = 0.0f;
    tail->f18 = 0.0f;
    tail->f4 = 0.0f;
    tail->f10 = float_of(0x3F800000u);
    tail->f1C = 0.0f;
    tail->f8 = 0.0f;
    tail->f14 = 0.0f;
    record->f34 = float_of(0x3F800000u);
    if (self->fFC != 0u && self->fF8 == 0u &&
        self->fF9 == 0u) {
        const Ptr<Object_08808D54> pending = self->f18.f34;
        if (pending != 0u) gt_core_object_release_weak(game, pending);
        self->f18.f34 = 0u;
    }
    func_089AA658(game, address_of(local_0), self);
    const Ptr<mRootTransition> handle = local_0;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089B09CC_reference> reference = func_089A717C(game, handle);
    gt_core_holder_destroy(game, &local_0);

    Ptr<u32> item = pointer_cast<u32>(self->f18.fC);
    const u32 end = self->f18.f10;
    bool stopped = false;
    while (item != end) {
        const Ptr<Object_08808D54> entry = *item;
        if (reference != 0u &&
            static_cast<s32>(reference->f134) < static_cast<s32>(entry->f134)) {
            stopped = true;
            break;
        }
        func_089A89A0(game, self, entry);
        ++item;
    }
    bool placed = false;
    if (reference != 0u && stopped) {
        func_089AC200(game, self);
        placed = true;
    }
    while (item != end) {
        const Ptr<Object_08808D54> entry = *item;
        ++item;
        func_089A89A0(game, self, entry);
    }

    const Ptr<Object_08808D54> current = func_089AB0C8(game, self);
    if (current != 0u) {
        const u32 wanted = func_089BD4DC(game, pointer_cast<Object_089BD4DC>(current));
        if (wanted == func_089AAC8C(game, self)) {
            current->fE0 |= 0x4000u;
            func_08969F64(game, current, 0u);
            const Ptr<Vector4> value = func_089A8A68(game, self);
            func_089AD2F8(game, self, value);
            func_089A89A0(game, self, current);
            func_089A8EB0(game, self);
            func_0896A254(game, current, 0u);
            current->fE0 &= ~0x4000u;
        }
    }

    if (func_089AA4E8(game, self) != 0u) {
        const Ptr<Object_08808D54> value = func_089AA4E8(game, self);
        func_089AAD34(game, self, value);
        if (self->fFD == 0u) {
            const u32 first = func_089AA48C(game, pointer_cast<Object_089AA48C>(self));
            if (first == func_089AB068(game, self)) {
                gt_libc_page_heap_heap_lock(game, data_08CF4A2C);
                const Ptr<Object_089B09CC_first_vector> first_vector = address_of(self->f74);
                first_vector->f4 = 0u;
                const Ptr<Object_089B09CC_second_vector> second_vector = address_of(self->f80);
                const Ptr<Object_089B09CC_third_vector> third_vector = address_of(self->f8C);
                first_vector->f8 = self->fE4;
                const u32 second = self->fE8;
                second_vector->f4 = 0u;
                second_vector->f8 = second;
                const u32 third = self->fEC;
                self->f74.f0 = 0u;
                gt::bits(third_vector->f8) = third;
                third_vector->f4 = 0u;
                self->f80.f0 = 0u;
                self->fFD = 1u;
                self->f8C.f0 = 0u;
                gt_libc_page_heap_heap_unlock(game, data_08CF4A2C);
            }
        }
    } else if (self->fF8 == 0u && self->fF9 == 0u) {
        self->fFD = 1u;
    }

    if (self->fC0 != 0u && self->fFC != 0u && self->fFD != 0u &&
        func_089AAC8C(game, self) != 0u) {
        if (u8_at(game, self + 0x6Du) == 0u && self->fFB != 0u) {
            func_089DFAC0(game, self->fC0, &local_8, pointer_cast<u32>(&local_4));
            const u32 target_x = self->fF0;
            u32 x = local_8.f0;
            const u32 target_y = self->fF4;
            u32 y = bits(local_4);
            const s32 dx = static_cast<s32>(target_x - x);
            const s32 dy = static_cast<s32>(target_y - y);
            if ((dx | dy) == 0) {
                self->fFB = 0u;
            } else {
                if (dx < 0) local_8.f0 = --x;
                else if (dx > 0) local_8.f0 = ++x;
                if (dy < 0) bits(local_4) = --y;
                else if (dy > 0) bits(local_4) = ++y;
                func_089E0270(game, self->fC0, x, y);
            }
        }
        const Ptr<Object_089B09CC_source> source = func_089AA5A0(game, self);
        const Ptr<Object_08808D54> target = self->fC0;
        if (source != 0u) {
            const u32 bits = source->fE0;
            target->fE0 = (target->fE0 & ~0xFu) | (bits & 0xFu);
        } else {
            target->fE0 &= ~0xFu;
        }
        own_call_float(game, 0x0896855Cu, {self->fC0}, 0.0f);
        own_call_float(game, 0x08967510u, {self->fC0}, self->f8C.f8);
        own_call_float(game, 0x0896B9CCu, {self->fC0}, -0.5f);
        gt_libc_page_heap_heap_lock(game, data_08CF4A2C);
        const u32 high = self->f80.f8;
        const u32 low = self->f74.f8;
        const Ptr<Object_08808D54> object = self->fC0;
        local_8.f0 = low;
        bits(local_4) = high;
        func_08969D2C(game, object, pointer_cast<float>(&local_8), &local_4, 0u, 0u);
        gt_libc_page_heap_heap_unlock(game, data_08CF4A2C);
        func_089A8978(game, self, self->fC0);
        func_089A89A0(game, self, self->fC0);
    }

    call_pointer(game, self->f0->f180, {self});
    if (!placed) func_089AC200(game, self);
    u32 flag = self->fFC;
    if (flag == 0u) {
        return 0u;
    }
    flag = self->fF8;
    if (flag == 0u) flag = self->fF9;
    if (flag != 0u) {
        return flag;
    }
    const Ptr<Object_08808D54> pending = self->f18.f34;
    Ptr<Object_08808D54> argument_object = 0u;
    if (pending != 0u && pending->f4 != 0u) argument_object = self->f18.f34;
    return func_089B08E4(game, self, argument_object);
}

// Fills the point list of a named object from a script value (indexed pairs or a registered resource) and stores it.
GT_FUNCTION(0x089EED04u, mGraphFace_points, Word, (Game &game, u32 self, u32 object_holder, s32 count, Ptr<Object_0881E0AC_3> values)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_0881E0AC_3, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    mGraphFace_holder_from(game, address_of(local_18), object_holder);
    Ptr<Object_089EED04_original> owner = local_18;
    if (count > 0) {
        u32 value = values->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 array_class = hArray_the_class(game);
        if (gt_game_isInstanceOf(game, value, array_class) != 0u) {
            const Ptr<Object_089EED04_target> target = local_18;
            if (target == 0u) gt_core_null_object_check(game);
            hArray_holder_from(game, &local_20, values);
            Ptr<Object_089EED04_array> array = local_20;
            if (array == 0u) gt_core_null_object_check(game);
            Ptr<Object_089EED04_out> out = address_of(target->f268);
            const u32 first = array->f14;
            const u32 last = array->f18;
            const Ptr<Object_089EDA28> shared = local_18;
            const s32 size = static_cast<s32>(last - first) >> 2;
            if (shared == 0u) gt_core_null_object_check(game);
            func_089EDA28(game, shared, static_cast<u32>(size));
            for (s32 index = 0; index < size;) {
                Ptr<Object_089EED04_object> object = local_20;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, object->f0 + 0x84u), {address_of(local_14), object, static_cast<u32>(index)});
                hArray_holder_from(game, &local_1C, &local_14);
                gt_core_holder_destroy(game, &local_14.f0);
                object = local_1C;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, object->f0 + 0x84u), {address_of(local_10), object, 0u});
                object = local_10;
                if (object == 0u) gt_core_null_object_check(game);
                const float answer = call_pointer(game, word(game, object->f0 + 0x54u), {object}).f0;
                object = local_1C;
                const float x = answer;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, object->f0 + 0x84u), {address_of(local_C), object, 1u});
                object = local_C;
                if (object == 0u) gt_core_null_object_check(game);
                const float answer_2 = call_pointer(game, word(game, object->f0 + 0x54u), {object}).f0;
                ++index;
                out->f4 = answer_2;
                out->f0 = x;
                gt_core_holder_destroy(game, &local_C);
                gt_core_holder_destroy(game, &local_10);
                gt_core_holder_destroy(game, &local_1C);
                ++out;
                }
            gt_core_holder_destroy(game, &local_20);
        } else {
            value = values->f0;
            if (value == 0u) gt_core_null_object_check(game);
            const u32 resource_class = mBlob_the_class(game);
            if (gt_game_isInstanceOf(game, value, resource_class) != 0u) {
                mBlob_holder_from_2(game, &local_8, values);
                const Ptr<Object_089EED04_holder> holder = local_8;
                if (holder == 0u) gt_core_null_object_check(game);
                const Ptr<Object_089EDA30_1> data = holder->f14;
                gt_core_holder_destroy(game, &local_8);
                if (data != 0u) {
                    const Ptr<mGraphFace> target = local_18;
                    if (target == 0u) gt_core_null_object_check(game);
                    func_089EDA30(game, target, data);
                }
            }
        }
    } else {
        const Ptr<Object_089EED04_original> original = owner;
        if (owner == 0u) {
            gt_core_null_object_check(game);
            owner = local_18;
        }
        const s32 size = static_cast<s32>(original->f264);
        if (owner == 0u) gt_core_null_object_check(game);
        hArray_new_object(game, &local_1C);
        Ptr<Object_089EED04_in> in = address_of(owner->f268);
        for (s32 index = 0; index < size;) {
            hArray_new_object(game, &local_20);
            Ptr<Object_08B8A03C> object = local_20;
            if (object == 0u) gt_core_null_object_check(game);
            float number = in->f0;
            own_call_float(game, 0x08A87EECu, {address_of(local_4)}, number);
            ++object;
            Ptr<Object_08B859C4_1> cursor = object->f4;
            if (cursor != object->f8) {
                if (cursor != 0u) {
                    Holder_copy_3(game, cursor, &local_4);
                    cursor = object->f4;
                }
                object->f4 = cursor + 4u;
            } else {
                func_08B8A03C(game, object, cursor, &local_4);
            }
            gt_core_holder_destroy(game, &local_4);

            object = local_20;
            if (object == 0u) gt_core_null_object_check(game);
            number = in->f4;
            own_call_float(game, 0x08A87EECu, {address_of(local_0)}, number);
            ++object;
            cursor = object->f4;
            if (cursor != object->f8) {
                if (cursor != 0u) {
                    Holder_copy_3(game, cursor, &local_0);
                    cursor = object->f4;
                }
                object->f4 = cursor + 4u;
            } else {
                func_08B8A03C(game, object, cursor, &local_0);
            }
            gt_core_holder_destroy(game, &local_0);

            object = local_1C;
            if (object == 0u) gt_core_null_object_check(game);
            ++object;
            cursor = object->f4;
            if (cursor != object->f8) {
                if (cursor != 0u) {
                    Holder_copy_3(game, cursor, &local_20);
                    cursor = object->f4;
                }
                object->f4 = cursor + 4u;
            } else {
                func_08B8A03C(game, object, cursor, &local_20);
            }
            gt_core_holder_destroy(game, &local_20);
            ++index;
            ++in;
        }
        if (self != address_of(local_1C)) gt_core_holder_reset(game, self, local_1C);
        gt_core_holder_destroy(game, &local_1C);
    }

    const Ptr<Object_089EDEDC> kept = local_18;
    Ptr<Object_089EDEDC> holder = kept;
    if (kept == 0u) {
        gt_core_null_object_check(game);
        holder = local_18;
    }
    if (holder == 0u) gt_core_null_object_check(game);
    func_089EDEDC(game, kept, holder->f264);
    return gt_core_holder_destroy(game, &local_18);
}

// Reads a command name and its arguments from a script line and runs it.
GT_FUNCTION(0x08AEA378u, func_08AEA378, Void, (Game &game, Ptr<s8> input)) {
    GT_FRAME(0x140u);
    const u32 text = frame.at(0x0u);
    GT_LOCAL(Object_08AEA204_1, p0, 0x110u);
    GT_LOCAL(Object_08AEA204_1, p1, 0x114u);
    GT_LOCAL(Object_08AEA204_1, p2, 0x118u);
    GT_LOCAL(Object_08AEA204_1, p3, 0x11Cu);
    Ptr<s8> rest = func_08AEA178(game, input, text, 0x100u, table_08C91D1C);
    if (u8_at(game, text) == 0u) {
        return;
    }
    const u32 size = g_08D41ACC;
    const u32 base = g_08D41AC8;
    put(game, frame.at(0x100u), text);
    const Ptr<Object_08AEA378_found> found = gt_libc_bsearch(game, frame.at(0x100u), base, size, 0x8u, 0x08AE9F78u);
    if (found == 0u) {
        if ((g_08CDFB3C->f0 & 1u) != 0u)
            func_08AD83B8(game, g_08CDFB40->f0, text_08C91D20, 0x1F7u, text_08C91D2C, text);
        return;
    }
    const u32 command = found->f4;
    // The next argument of the line.
    const auto take = [&](Ptr<s8> from, Ptr<Object_08AEA204_1> destination, u32 third) { return func_08AEA204(game, from, destination, third); };
    // Positive values are a time in the script's unit; scale them to seconds.
    const auto scaled = [&](u32 value) {
        return static_cast<float>(static_cast<s32>(value)) / g_08CB6154;
    };
    switch (command) {
    case 0u: {
        p0.f0 = 0u;
        for (;;) {
            rest = func_08AEA178(game, rest, text, 0x100u, table_08C91D1C);
            const u32 more = u8(*rest);
            u32 next = u8_at(game, text);
            if (more == 0u && next == 0u) break;
            u32 cursor = text;
            bool numeric = true;
            while (next != 0u) {
                const s32 c = static_cast<s8>(next);
                const u32 type = u8_at(game, table_08C96BD9 + static_cast<u32>(c));
                ++cursor;
                if ((type & 0x4u) == 0u && c != 0x2D && c != 0x2B && c != 0x2E) {
                    numeric = false;
                    break;
                }
                next = *Ptr<u8>{cursor};
            }
            u32 bits;
            if (numeric) {
                bits = func_08B77BFC(game, text);
                bits |= p0.f0;
            } else {
                const u32 index = func_08AEA0F0(game, table_08CE095C, text, 0u);
                const u32 flag = table_08CE0970[index];
                bits = p0.f0 | flag;
            }
            p0.f0 = bits;
        }
        func_08AD9768(game, p0.f0);
        break;
    }
    case 1u:
        func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE0980, 1u);
        func_08AD97D8(game, p0.f0);
        break;
    case 7u: {
        const u32 next = take(rest, &p0, 0x80u);
        take(next, &p1, p0.f0);
        func_08AE1F58(game, p0.f0, p1.f0);
        break;
    }
    case 8u: {
        const u32 next = take(rest, &p0, 0x80u);
        take(next, &p1, 0x80u);
        func_08ADEA5C(game, p0.f0, p1.f0);
        break;
    }
    case 9u: {
        u32 next = func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE098C, 0u);
        next = take(next, &p1, 0x80u);
        take(next, &p2, p1.f0);
        func_08AE2434(game, p0.f0, p1.f0, p2.f0);
        break;
    }
    case 10u: {
        u32 next = func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE098C, 0u);
        next = take(next, &p1, 0u);
        take(next, &p2, 0u);
        func_08AE21E8(game, p0.f0, p1.f0, p2.f0);
        break;
    }
    case 12u: {
        u32 next = func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE098C, 0u);
        next = take(next, &p1, 0u);
        next = take(next, &p2, 0u);
        take(next, &p3, 0u);
        func_08AE9630(game, p0.f0, p1.f0, p2.f0, p3.f0);
        break;
    }
    case 13u: {
        take(rest, &p0, 0u);
        const u32 value = p0.f0;
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADFC40u, {}, scaled(value));
        else func_08ADFC20(game, 0u);
        break;
    }
    case 14u: {
        const u32 next = func_08AEA178(game, rest, text, 0x100u, table_08C91D1C);
        take(next, &p1, 0u);
        if (static_cast<s32>(p1.f0) > 0) {
            const u32 object = func_08ADBD84(game, text);
            own_call_float(game, 0x08ADF930u, {object}, scaled(p1.f0));
        } else {
            const u32 object = func_08ADBD84(game, text);
            func_08ADF910(game, object, 0u);
        }
        break;
    }
    case 15u: {
        const u32 next = func_08AEA178(game, rest, text, 0x100u, table_08C91D1C);
        take(next, &p1, 0u);
        const u32 value = p1.f0;
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADF9FCu, {text}, scaled(value));
        else func_08ADF9DC(game, text, 0u);
        break;
    }
    case 16u: {
        const u32 next = func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE098C, 0u);
        take(next, &p1, 0u);
        const u32 value = p1.f0;
        const u32 name = p0.f0;
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADFB7Cu, {name}, scaled(value));
        else func_08ADFB5C(game, name, 0u);
        break;
    }
    case 18u:
        func_08AEA27C(game, rest, pointer_cast<Object_08AEA27C_1>(&p0), table_08CE09A4, 0u);
        func_08AEFB40(game, 0u, p0.f0);
        break;
    case 19u: {
        const u32 next = take(rest, &p0, 0u);
        take(next, &p1, p0.f0);
        func_08AEFC14(game, 0u, p0.f0, p1.f0);
        break;
    }
    case 20u:
        take(rest, &p0, 0u);
        func_08AEFC74(game, 0u, 0u, p0.f0);
        break;
    case 21u:
        take(rest, &p0, 0u);
        func_08AEFC74(game, 0u, 1u, p0.f0);
        break;
    default:
        break;
    }
}

} // namespace gt::game
