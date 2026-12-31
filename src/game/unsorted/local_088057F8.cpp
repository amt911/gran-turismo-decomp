// Functions that share the helpers of this file.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the formatted name at `slot` unless it is the empty one; `base` is the scratch byte handed to the free.
void release_name(Game &game, u32 slot, u32 base) {
    const u32 text = word(game, slot);
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    const u32 left = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(left) <= 0) String_free_block(game, header);
}

struct NamedHandler {
    u32 name;
    u32 entry;
};

// Makes a 0x38-byte entry named `title`, registers it on `object`, then adds every handler to the object's first word.
void register_handler_set(Game &game, u32 object, u32 title, std::initializer_list<NamedHandler> handlers) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, title);
    const u32 made = allocate_memory(game, 0x38u, 0x4u);
    hModule_construct(game, made, &local_0.symbol);
    put(game, frame.at(0x4u), made);
    Holder_copy(game, object, frame.at(0x4u));
    Symbol_release(game, &local_0.symbol);
    for (const NamedHandler &handler : handlers) {
        const u32 target = word(game, object);
        if (target == 0u) gt_core_null_object_check(game);
        register_named_method(game, target, handler.name, handler.entry);
    }
}

} // namespace

// Builds a container on the frame, registers six named handlers in it and releases it.
GT_FUNCTION(0x088057F8u, register_six_named_handlers, Void, (Game &game)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_24, 0x24u);
    acquire_initialized_instance(game, address_of(local_24));
    struct Registration {
        u32 slot;
        u32 format;
        u32 tag;
        u32 handler;
        u32 base;
    };
    const Registration registrations[6] = {
        {0x20u, text_08C97D34, 0xBu, 0x08A2C2B4u, 0x5u}, {0x1Cu, text_08C97D3C, 0xAu, 0x08A1AC08u, 0x4u},
        {0x18u, text_08C97D44, 0x9u, 0x089645C4u, 0x3u}, {0x14u, text_08C97D4C, 0x8u, 0x088175B8u, 0x2u},
        {0x10u, text_08C97D58, 0x7u, 0x08809650u, 0x1u}, {0x0Cu, text_08C97D60, 0x6u, 0x08805D60u, 0x0u},
    };
    for (const Registration &entry : registrations) {
        const Ptr<Object_08A9CB38> holder = local_24;
        if (holder == 0u) gt_core_null_object_check(game);
        String_from_text(game, frame.at(entry.slot), entry.format, frame.at(entry.tag));
        set_value_by_key(game, holder, frame.at(entry.slot), entry.handler);
        release_name(game, frame.at(entry.slot), frame.at(entry.base));
    }
    gt_core_holder_destroy(game, &local_24);
}

// Submits six commands for `object` once, storing each answer and stopping at the first negative one; +0x588 marks success.
GT_FUNCTION(0x088EAD68u, Class_08CC3800_submit_requests_once, Word, (Game &game, Ptr<Object_088EAA34> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B3E714, local_0, 0u);
    const u32 done = object->done;
    if (done != 0u) return done;
    func_08B3E73C(game, &local_0);
    const auto fill = [&](u32 first, u32 second, u32 flag) {
        local_0.f0 = first;
        local_0.f4 = second;
        local_0.f8 = flag;
        local_0.f9 = flag;
    };
    const auto send = [&](u32 name, u32 second_name) -> u32 {
        func_08B3E778(game, pointer_cast<Object_08B3E778>(&local_0), name, second_name, object);
        const Ptr<Object_08B08450> container = object->manager;
        return call_virtual(game, container, 0x64u, {container, address_of(local_0)}).v0;
    };
    const auto submit = [&](u32 name, u32 second_name, u32 first, u32 second) -> u32 {
        reset_command_request(game, &local_0);
        fill(first, second, 1u);
        return send(name, second_name);
    };
    const u32 first_id = submit(0x088EC56Cu, 0x088EC61Cu, 0x40u, 0x3E8u);
    object->first_id = first_id;
    if (static_cast<s32>(first_id) < 0) return first_id;
    const u32 second_id = submit(0x088EBCBCu, 0u, 0x120u, 0x3E8u);
    object->second_id = second_id;
    if (static_cast<s32>(second_id) < 0) return second_id;
    const u32 third_id = submit(0x088EBCFCu, 0u, 0x1Cu, 0x3E8u);
    object->third_id = third_id;
    if (static_cast<s32>(third_id) < 0) return third_id;
    const u32 fourth_id = submit(0x088EC328u, 0x088EC3C4u, 0x40u, 0x1F4u);
    object->fourth_id = fourth_id;
    if (static_cast<s32>(fourth_id) < 0) return fourth_id;
    reset_command_request(game, &local_0);
    fill(g_text_request_buffer, 0x3E8u, 1u);
    const u32 fifth_id = send(0u, 0u);
    g_text_request_kind = fifth_id;
    if (static_cast<s32>(fifth_id) < 0) return fifth_id;
    reset_command_request(game, &local_0);
    const u32 sixth_first = object->sixth_first;
    const u32 sixth_second = object->sixth_second;
    fill(sixth_first, sixth_second, 0u);
    const u32 sixth_id = send(0u, 0u);
    object->sixth_id = sixth_id;
    if (static_cast<s32>(sixth_id) < 0) return sixth_id;
    object->done = 1u;
    return sixth_id;
}

// Names `object` through its virtual +0x108, replaces the reference at +0x38 and makes twenty registrations with table values.
GT_FUNCTION(0x089D9080u, mInterpolator_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x110u);
    GT_LOCAL(Object_08B85EB8, local_4, 4u);
    GT_LOCAL(Object_08C05354_2, local_8, 8u);
    GT_LOCAL(Object_08C0491C_2, local_10, 0x10u);
    GT_LOCAL(Object_08C05354_2, local_18, 0x18u);
    GT_LOCAL(Object_08C0491C_2, local_20, 0x20u);
    GT_LOCAL(Object_08C05354_2, local_28, 0x28u);
    GT_LOCAL(Object_08C0491C_2, local_30, 0x30u);
    GT_LOCAL(Object_08C05354_2, local_38, 0x38u);
    GT_LOCAL(Object_08C0491C_2, local_40, 0x40u);
    GT_LOCAL(Object_08C05354_2, local_48, 0x48u);
    GT_LOCAL(Object_08C0491C_2, local_50, 0x50u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, &local_4, text_08CA72D4, frame.at(0x1u));
    call_pointer(game, method, {object, address_of(local_4)});
    release_name(game, address_of(local_4), frame.at(0x0u));
    const Ptr<Object_08808D54> sound = mActor_the_class(game);
    if (sound != 0u) gt_core_object_retain_weak(game, sound);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, sound);

    const auto copy_pair = [&](Ptr<Object_089D9080_source_copy_pair> source, u32 slot) {
        const u32 low = source->f0;
        const u32 high = source->f4;
        put(game, frame.at(slot), low);
        put(game, frame.at(slot + 4u), high);
    };
    struct Double {
        u32 first_source;
        u32 second_source;
        u32 first_slot;
        u32 second_slot;
        u32 name;
        void (*target)(Game &, u32, u32, u32, u32);
    };
    const Double doubles[10] = {
        {method_08C8D2F8, method_08C8D2F0, 0xF0u, 0xE8u, text_08CA71D8, func_08C04EF8}, {method_08C8D2E8, method_08C8D2E0, 0xE0u, 0xD8u, text_08CA71E8, func_08C05158},
        {method_08C8D2D8, method_08C8D2D0, 0xD0u, 0xC8u, text_08CA71FC, func_08C04A84}, {method_08C8D2C8, method_08C8D2C0, 0xC0u, 0xB8u, text_08CA7208, func_08C04C00},
        {method_08C8D2B8, method_08C8D2B0, 0xB0u, 0xA8u, text_08CA7214, func_08C04C00}, {method_08C8D2A8, method_08C8D2A0, 0xA0u, 0x98u, text_08CA7228, func_08C04D7C},
        {method_08C8D298, method_08C8D290, 0x90u, 0x88u, text_08CA72E4, func_08C04C00}, {method_08C8D288, method_08C8D280, 0x80u, 0x78u, text_08CA72F0, func_08C04C00},
        {method_08C8D278, method_08C8D270, 0x70u, 0x68u, text_08CA72F8, func_08C04C00}, {data_08C8D268, data_08C8D260, 0x60u, 0x58u, text_08CA7304, func_08C04A84},
    };
    for (const Double &entry : doubles) {
        const u32 low = word(game, entry.first_source);
        const u32 high = word(game, entry.first_source + 4u);
        const u32 second_low = word(game, entry.second_source);
        const u32 second_high = word(game, entry.second_source + 4u);
        put(game, frame.at(entry.first_slot), low);
        put(game, frame.at(entry.first_slot + 4u), high);
        put(game, frame.at(entry.second_slot), second_low);
        put(game, frame.at(entry.second_slot + 4u), second_high);
        entry.target(game, object, entry.name, frame.at(entry.first_slot), frame.at(entry.second_slot));
    }

    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D258), 0x50u);
    bind_minterpolator_native_method(game, object, text_08CA7314, &local_50);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D250), 0x48u);
    func_08C05354(game, object, text_08CA7328, &local_48);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D248), 0x40u);
    bind_minterpolator_native_method(game, object, text_08CA733C, &local_40);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D240), 0x38u);
    func_08C05354(game, object, text_08CA734C, &local_38);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D238), 0x30u);
    bind_minterpolator_native_method(game, object, text_08CA735C, &local_30);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D230), 0x28u);
    func_08C05354(game, object, text_08CA7374, &local_28);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D228), 0x20u);
    bind_minterpolator_native_method(game, object, text_08CA738C, &local_20);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D220), 0x18u);
    func_08C05354(game, object, text_08CA7398, &local_18);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D218), 0x10u);
    bind_minterpolator_native_method(game, object, text_08CA73A4, &local_10);
    copy_pair(pointer_cast<Object_089D9080_source_copy_pair>(method_08C8D210), 0x8u);
    return func_08C05354(game, object, text_08CA73B0, &local_8);
}

// Registers the set named at 0x08CA9EC8 on `object` with its nineteen handlers.
GT_FUNCTION(0x08A1AEDCu, register_handler_set_2, Void, (Game &game, Ptr<u32> object)) {
    register_handler_set(game, object, text_08CA9EC8, {
        {text_08CA9EE0, 0x08A2AB38u}, {text_08CA9EF8, 0x08A2ABF0u}, {text_08CA9F14, 0x08A2ACA8u}, {text_08CA9F2C, 0x08A2AD60u},
        {text_08CA9F48, 0x08A2ADB4u}, {text_08CA9F58, 0x08A2AEDCu}, {text_08CA9F64, 0x08A2B004u}, {text_08CA9F70, 0x08A2B5DCu},
        {text_08CA9F80, 0x08A2B650u}, {text_08CA9F94, 0x08A2BD58u}, {text_08CA9FA0, 0x08A2B6A4u}, {text_08CA9FB4, 0x08A2AAE0u},
        {text_08CA9FC8, 0x08A2B6F4u}, {text_08CA9FD8, 0x08A2B890u}, {text_08CA9FEC, 0x08A2BD50u}, {text_08CAA000, 0x08A2B8D8u},
        {text_08CAA01C, 0x08A2AA7Cu}, {text_08CAA03C, 0x08A2BDF0u}, {text_08CAA050, 0x08A2B928u},
    });
}

// Registers the set named at 0x08CAC870 on `object` with its ten handlers.
GT_FUNCTION(0x08A30AC8u, register_handler_set_3, Void, (Game &game, Ptr<u32> object)) {
    register_handler_set(game, object, text_08CAC870, {
        {text_08CAC88C, 0x08A30D18u}, {text_08CAC8A0, 0x08A30D5Cu}, {text_08CAC8A8, 0x08A314B0u}, {text_08CAC8B8, 0x08A31244u},
        {text_08CAC8C8, 0x08A30DACu}, {text_08CAC8DC, 0x08A30E48u}, {text_08CAC8F0, 0x08A3119Cu}, {text_08CAC8FC, 0x08A30F24u},
        {text_08CAC908, 0x08A30E98u}, {text_08CAC914, 0x08A30EE0u},
    });
}

} // namespace gt::game
