// Functions that share the helpers of this file.
#include "gt/globals/08C99.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 load_any(Game &game, u32 address) {
    if ((address & 3u) == 0u) return word(game, address);
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(u8_at(game, address + i)) << (8u * i);
    return value;
}

void store_any(Game &game, u32 address, u32 value) {
    if ((address & 3u) == 0u) {
        put(game, address, value);
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
}

void copy_blocks(Game &game, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 0x10u) {
        u32 group[4];
        for (u32 i = 0u; i < 4u; ++i) group[i] = load_any(game, source + offset + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) store_any(game, destination + offset + 4u * i, group[i]);
    }
}

struct WidgetSpec {
    u32 name_slot;
    u32 name_text;
    u32 temp_slot;
    u32 temp_text;
    u32 pointer_slot;
    u32 handle_slot;
    u32 size;
    u32 vtable;
    u32 a3;
    u32 t0;
};

u32 checked_object(Game &game, u32 handle) {
    const u32 object = word(game, handle);
    if (object == 0u) (void)gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x0881B40Cu, deserialize_from_buffer, Word, (Game &game, Ptr<Object_0881A774> self, Ptr<Object_0881B40C_1> source)) {
    GT_FRAME(0x10u);
    free_member_buffer(game, self);
    initialize_entry_table(game, self, source->entry_count);
    copy_blocks(game, self, source, 0x30u);

    const Ptr<Object_0881B40C_first> first = address_of(source->first_entry);
    u32 result = gt_libc_memcpy(game, self->entries, address_of(first->f0), self->f0[0u].f0 * 34u);

    const u32 records = first + self->f0[0u].f0 * 34u;
    copy_blocks(game, self + 0x34u, records, 0x190u);
    copy_blocks(game, self + 0x1C4u, records + 0x190u, 0x190u);

    u32 cursor = records + 0x320u;
    for (u32 i = 0u; i < 30u; ++i) cursor = (result = func_088A6DE4(game, address_of(self->slots[i]), cursor));
    return result;
}

GT_FUNCTION(0x088223A4u, define_structure_with_seven_members, Word, (Game &game, Ptr<Object_088223A4> self)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(Object_08A69B3C, local_38, 0x38u);
    GT_LOCAL(u32, local_78, 0x78u);

    Symbol_from_text(game, &local_38, text_08C99750);
    const Ptr<stStructure> root = allocate_memory(game, 0x5Cu, 4u);
    stStructure_construct(game, root, address_of(local_38), 0xA8u);
    put(game, frame.at(0x3Cu), root);
    Holder_copy_6(game, address_of(local_78), frame.at(0x3Cu));
    Symbol_release(game, &local_38.symbol);

    static constexpr WidgetSpec kWidgets[7] = {
        {0x74u, text_08C99760, 0x30u, text_08C99768, 0x34u, 0x70u, 0x3Cu, methods_of_stString, 0xFFFFFFFFu, 0u},
        {0x6Cu, text_08C99774, 0x28u, text_08C9977C, 0x2Cu, 0x68u, 0x38u, methods_of_stByte, 0xFFFFFFFFu, 0x11u},
        {0x64u, text_08C99784, 0x20u, text_08C9977C, 0x24u, 0x60u, 0x38u, methods_of_stByte, 0xFFFFFFFFu, 0x12u},
        {0x5Cu, text_08C99790, 0x18u, text_08C9977C, 0x1Cu, 0x58u, 0x38u, methods_of_stByte, 0xFFFFFFFFu, 0x13u},
        {0x54u, text_08C99798, 0x10u, text_08C99748, 0x14u, 0x50u, 0x38u, methods_of_stShort, 0xFFFFFFFFu, 0x14u},
        {0x4Cu, text_08C997A0, 0x08u, text_08C997A8, 0x0Cu, 0x48u, 0x38u, methods_of_stULong, 0xFFFFFFFFu, 0x20u},
        {0x44u, text_08C997B0, 0x00u, text_08C99748, 0x04u, 0x40u, 0x38u, methods_of_stShort, 0x10u, 0x28u},
    };
    for (unsigned item = 0u; item < 7u; ++item) {
        const WidgetSpec &spec = kWidgets[item];
        const Ptr<Object_0881B068> parent = local_78;
        if (parent == 0u) (void)gt_core_null_object_check(game);
        Symbol_from_text(game, frame.at(spec.name_slot), spec.name_text);
        const Ptr<Object_08A52660> widget = allocate_memory(game, spec.size, 4u);
        Symbol_from_text(game, frame.at(spec.temp_slot), spec.temp_text);
        stType_construct_5(game, widget, frame.at(spec.temp_slot));
        Symbol_release(game, frame.at(spec.temp_slot));
        widget->method_table = spec.vtable;
        if (item == 0u) widget->f38 = 0x10u;
        put(game, frame.at(spec.pointer_slot), widget);
        Holder_copy_6(game, frame.at(spec.handle_slot), frame.at(spec.pointer_slot));
        define_member(game, parent, frame.at(spec.name_slot), frame.at(spec.handle_slot), spec.a3, spec.t0);
        gt_core_holder_destroy(game, frame.at(spec.handle_slot));
        Symbol_release(game, frame.at(spec.name_slot));
    }

    const Ptr<Object_08808D54> target = self->target;
    if (target == 0u) (void)gt_core_null_object_check(game);
    define_holder_by_name(game, target, pointer_cast<Object_08A7CE50_1>(&local_78));
    const u32 built = local_78;
    g_seven_member_structure_class = built;
    return gt_core_holder_destroy(game, &local_78);
}

GT_FUNCTION(0x089645C4u, register_methods_and_classes, Word, (Game &game, Ptr<Object_089645C4> handle)) {
    constexpr u32 kGuardFlag = &g_class_registration_guard_flag;
    constexpr u32 kTypeTable = &g_class_registration_type_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A7CE50_1, local_0, 0u);
    Ptr<Object_08808D54> object = checked_object(game, handle);
    register_named_method(game, object, text_08CA2358, 0x0896428Cu);
    object = checked_object(game, handle);
    register_named_method(game, object, text_08CA2368, 0x08964294u);

    static constexpr u32 kFirstMethods[3][2] = {
        {text_08CA2378, 0x0896429Cu}, {text_08CA2380, 0x0896432Cu}, {text_08CA238C, 0x089643BCu}};
    for (const auto &method : kFirstMethods) {
        object = checked_object(game, handle);
        register_named_method_object(game, object, method[0], method[1], method[1]);
    }
    object = checked_object(game, handle);
    register_method(game, object, text_08CA239C, 0u, 0x08964B48u);
    object = checked_object(game, handle);
    register_method(game, object, text_08CA23AC, 0u, 0x08964B48u);
    static constexpr u32 kLastMethods[3][2] = {
        {text_08CA23BC, 0x0896444Cu}, {text_08CA23CC, 0x089644E4u}, {text_08CA23E0, 0x0896457Cu}};
    for (const auto &method : kLastMethods) {
        object = checked_object(game, handle);
        register_named_method_object(game, object, method[0], method[1], method[1]);
    }

    // The function-local static table of type objects, behind its initialisation guard.
    if (s8_at(game, kGuardFlag) == 0 &&
        static_cast<u32>(cxa_guard_acquire(game, kGuardFlag)) != 0u) {
        static constexpr u32 kGetters[75] = {
            0x08A1170Cu, 0x08A0F03Cu, 0x08A0E844u, 0x08A0CF80u, 0x08A0C918u, 0x08A0C4BCu, 0x08A0C060u, 0x08A0B9B8u,
            0x08A06E14u, 0x08A04BD0u, 0x08A03A78u, 0x08A0355Cu, 0x08A003B4u, 0x089FF128u, 0x089FEDFCu, 0x089FDF80u,
            0x089FD934u, 0x089FC8BCu, 0x089FB8D4u, 0x089F7860u, 0x089F60E4u, 0x089F5A90u, 0x089F543Cu, 0x089F16E8u,
            0x089F0BF0u, 0x089ED9E4u, 0x089ED4C0u, 0x089ECF9Cu, 0x089E4D18u, 0x089DF9E4u, 0x089DA8B0u, 0x089D8374u,
            0x089D5B30u, 0x089D5458u, 0x089D4FF8u, 0x089D4CA0u, 0x089CC898u, 0x089CA6C0u, 0x089C40A0u, 0x089C35F0u,
            0x089C16E8u, 0x089BE7F0u, 0x089BA3DCu, 0x089B9E60u, 0x089B92A4u, 0x089B57E4u, 0x089B4FC4u, 0x089B47F4u,
            0x089B3404u, 0x089A88B8u, 0x089A6920u, 0x089A2B50u, 0x089A24E4u, 0x089A06CCu, 0x0899D000u, 0x0899C210u,
            0x0899B8ACu, 0x08999674u, 0x08995C6Cu, 0x08994488u, 0x089922DCu, 0x08991ACCu, 0x08A11E30u, 0x089915F0u,
            0x0898D810u, 0x08988ED8u, 0x0897E284u, 0x0897D6C0u, 0x0897721Cu, 0x08976CD0u, 0x089767ACu, 0x089742A4u,
            0x08965B18u, 0x08965418u, 0x08A141E8u};
        for (u32 i = 0u; i < 75u; ++i) put(game, kTypeTable + 4u * i, call_address(game, kGetters[i], {}).v0);
        cxa_guard_release(game, kGuardFlag);
    }

    if (word(game, kTypeTable) != 0u) {
        Ptr<u32> entry = kTypeTable;
        u32 following;
        do {
            following = entry;
            object = checked_object(game, handle);
            define_object_by_name(game, object, *entry);
            ++entry;
        } while (word(game, following + 4u) != 0u);
    }
    object = checked_object(game, handle);
    Ptr<Object_08808D54> extra = mUpdateContextPSP_the_class(game);
    define_object_by_name(game, object, extra);
    object = checked_object(game, handle);
    extra = mRenderContextPSP_the_class(game);
    define_object_by_name(game, object, extra);
    object = checked_object(game, handle);
    construct_and_register_methods(game, pointer_cast<u32>(&local_0));
    define_holder_by_name(game, object, &local_0);
    return gt_core_holder_destroy(game, pointer_cast<u32>(&local_0));
}

} // namespace gt::game
