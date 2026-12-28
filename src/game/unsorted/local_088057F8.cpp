// Functions that share the helpers of this file.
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
    if (header == 0x08D74FD0u) return;
    const u32 left = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(left) <= 0) func_08B8542C(game, header);
}

struct NamedHandler {
    u32 name;
    u32 entry;
};

// Makes a 0x38-byte entry named `title`, registers it on `object`, then adds every handler to the object's first word.
void register_handler_set(Game &game, u32 object, u32 title, std::initializer_list<NamedHandler> handlers) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    func_08A69B3C(game, &local_0, title);
    const u32 made = func_08A5BC20(game, 0x38u, 0x4u);
    func_08A7E914(game, made, &local_0.f0);
    put(game, frame.at(0x4u), made);
    func_08A76AB4(game, object, frame.at(0x4u));
    func_08A69D68(game, &local_0.f0);
    for (const NamedHandler &handler : handlers) {
        const u32 target = word(game, object);
        if (target == 0u) gt_core_null_object_check(game);
        func_08B86FB0(game, target, handler.name, handler.entry);
    }
}

} // namespace

// Builds a container on the frame, registers six named handlers in it and releases it.
GT_FUNCTION(0x088057F8u, func_088057F8, Void, (Game &game)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_24, 0x24u);
    func_08A9DD14(game, address_of(local_24));
    struct Registration {
        u32 slot;
        u32 format;
        u32 tag;
        u32 handler;
        u32 base;
    };
    const Registration registrations[6] = {
        {0x20u, 0x08C97D34u, 0xBu, 0x08A2C2B4u, 0x5u}, {0x1Cu, 0x08C97D3Cu, 0xAu, 0x08A1AC08u, 0x4u},
        {0x18u, 0x08C97D44u, 0x9u, 0x089645C4u, 0x3u}, {0x14u, 0x08C97D4Cu, 0x8u, 0x088175B8u, 0x2u},
        {0x10u, 0x08C97D58u, 0x7u, 0x08809650u, 0x1u}, {0x0Cu, 0x08C97D60u, 0x6u, 0x08805D60u, 0x0u},
    };
    for (const Registration &entry : registrations) {
        const Ptr<Object_08A9CB38> holder = local_24;
        if (holder == 0u) gt_core_null_object_check(game);
        func_08B85EB8(game, frame.at(entry.slot), entry.format, frame.at(entry.tag));
        func_08A9CB38(game, holder, frame.at(entry.slot), entry.handler);
        release_name(game, frame.at(entry.slot), frame.at(entry.base));
    }
    gt_core_holder_destroy(game, &local_24);
}

// Submits six commands for `object` once, storing each answer and stopping at the first negative one; +0x588 marks success.
GT_FUNCTION(0x088EAD68u, func_088EAD68, Word, (Game &game, Ptr<Object_088EAA34> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B3E714, local_0, 0u);
    const u32 done = object->f588;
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
        const Ptr<Object_08B08450> container = object->f538;
        return call_virtual(game, container, 0x64u, {container, address_of(local_0)}).v0;
    };
    const auto submit = [&](u32 name, u32 second_name, u32 first, u32 second) -> u32 {
        func_08B3E714(game, &local_0);
        fill(first, second, 1u);
        return send(name, second_name);
    };
    const u32 first_id = submit(0x088EC56Cu, 0x088EC61Cu, 0x40u, 0x3E8u);
    object->f578 = first_id;
    if (static_cast<s32>(first_id) < 0) return first_id;
    const u32 second_id = submit(0x088EBCBCu, 0u, 0x120u, 0x3E8u);
    object->f580 = second_id;
    if (static_cast<s32>(second_id) < 0) return second_id;
    const u32 third_id = submit(0x088EBCFCu, 0u, 0x1Cu, 0x3E8u);
    object->f57C = third_id;
    if (static_cast<s32>(third_id) < 0) return third_id;
    const u32 fourth_id = submit(0x088EC328u, 0x088EC3C4u, 0x40u, 0x1F4u);
    object->f584 = fourth_id;
    if (static_cast<s32>(fourth_id) < 0) return fourth_id;
    func_08B3E714(game, &local_0);
    fill(word(game, 0x08CE9C54u), 0x3E8u, 1u);
    const u32 fifth_id = send(0u, 0u);
    put(game, 0x08CDD3ACu, fifth_id);
    if (static_cast<s32>(fifth_id) < 0) return fifth_id;
    func_08B3E714(game, &local_0);
    const u32 sixth_first = object->f590;
    const u32 sixth_second = object->f594;
    fill(sixth_first, sixth_second, 0u);
    const u32 sixth_id = send(0u, 0u);
    object->f58C = sixth_id;
    if (static_cast<s32>(sixth_id) < 0) return sixth_id;
    object->f588 = 1u;
    return sixth_id;
}

// Names `object` through its virtual +0x108, replaces the reference at +0x38 and makes twenty registrations with table values.
GT_FUNCTION(0x089D9080u, func_089D9080, Word, (Game &game, Ptr<Object_08808D54> object)) {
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
    const u32 method = object->f0->f108;
    func_08B85EB8(game, &local_4, 0x08CA72D4u, frame.at(0x1u));
    call_pointer(game, method, {object, address_of(local_4)});
    release_name(game, address_of(local_4), frame.at(0x0u));
    const Ptr<Object_08808D54> sound = func_08A0F03C(game);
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
        {0x08C8D2F8u, 0x08C8D2F0u, 0xF0u, 0xE8u, 0x08CA71D8u, func_08C04EF8}, {0x08C8D2E8u, 0x08C8D2E0u, 0xE0u, 0xD8u, 0x08CA71E8u, func_08C05158},
        {0x08C8D2D8u, 0x08C8D2D0u, 0xD0u, 0xC8u, 0x08CA71FCu, func_08C04A84}, {0x08C8D2C8u, 0x08C8D2C0u, 0xC0u, 0xB8u, 0x08CA7208u, func_08C04C00},
        {0x08C8D2B8u, 0x08C8D2B0u, 0xB0u, 0xA8u, 0x08CA7214u, func_08C04C00}, {0x08C8D2A8u, 0x08C8D2A0u, 0xA0u, 0x98u, 0x08CA7228u, func_08C04D7C},
        {0x08C8D298u, 0x08C8D290u, 0x90u, 0x88u, 0x08CA72E4u, func_08C04C00}, {0x08C8D288u, 0x08C8D280u, 0x80u, 0x78u, 0x08CA72F0u, func_08C04C00},
        {0x08C8D278u, 0x08C8D270u, 0x70u, 0x68u, 0x08CA72F8u, func_08C04C00}, {0x08C8D268u, 0x08C8D260u, 0x60u, 0x58u, 0x08CA7304u, func_08C04A84},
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

    copy_pair(0x08C8D258u, 0x50u);
    func_08C0491C(game, object, 0x08CA7314u, &local_50);
    copy_pair(0x08C8D250u, 0x48u);
    func_08C05354(game, object, 0x08CA7328u, &local_48);
    copy_pair(0x08C8D248u, 0x40u);
    func_08C0491C(game, object, 0x08CA733Cu, &local_40);
    copy_pair(0x08C8D240u, 0x38u);
    func_08C05354(game, object, 0x08CA734Cu, &local_38);
    copy_pair(0x08C8D238u, 0x30u);
    func_08C0491C(game, object, 0x08CA735Cu, &local_30);
    copy_pair(0x08C8D230u, 0x28u);
    func_08C05354(game, object, 0x08CA7374u, &local_28);
    copy_pair(0x08C8D228u, 0x20u);
    func_08C0491C(game, object, 0x08CA738Cu, &local_20);
    copy_pair(0x08C8D220u, 0x18u);
    func_08C05354(game, object, 0x08CA7398u, &local_18);
    copy_pair(0x08C8D218u, 0x10u);
    func_08C0491C(game, object, 0x08CA73A4u, &local_10);
    copy_pair(0x08C8D210u, 0x8u);
    return func_08C05354(game, object, 0x08CA73B0u, &local_8);
}

// Registers the set named at 0x08CA9EC8 on `object` with its nineteen handlers.
GT_FUNCTION(0x08A1AEDCu, func_08A1AEDC, Void, (Game &game, Ptr<u32> object)) {
    register_handler_set(game, object, 0x08CA9EC8u, {
        {0x08CA9EE0u, 0x08A2AB38u}, {0x08CA9EF8u, 0x08A2ABF0u}, {0x08CA9F14u, 0x08A2ACA8u}, {0x08CA9F2Cu, 0x08A2AD60u},
        {0x08CA9F48u, 0x08A2ADB4u}, {0x08CA9F58u, 0x08A2AEDCu}, {0x08CA9F64u, 0x08A2B004u}, {0x08CA9F70u, 0x08A2B5DCu},
        {0x08CA9F80u, 0x08A2B650u}, {0x08CA9F94u, 0x08A2BD58u}, {0x08CA9FA0u, 0x08A2B6A4u}, {0x08CA9FB4u, 0x08A2AAE0u},
        {0x08CA9FC8u, 0x08A2B6F4u}, {0x08CA9FD8u, 0x08A2B890u}, {0x08CA9FECu, 0x08A2BD50u}, {0x08CAA000u, 0x08A2B8D8u},
        {0x08CAA01Cu, 0x08A2AA7Cu}, {0x08CAA03Cu, 0x08A2BDF0u}, {0x08CAA050u, 0x08A2B928u},
    });
}

// Registers the set named at 0x08CAC870 on `object` with its ten handlers.
GT_FUNCTION(0x08A30AC8u, func_08A30AC8, Void, (Game &game, Ptr<u32> object)) {
    register_handler_set(game, object, 0x08CAC870u, {
        {0x08CAC88Cu, 0x08A30D18u}, {0x08CAC8A0u, 0x08A30D5Cu}, {0x08CAC8A8u, 0x08A314B0u}, {0x08CAC8B8u, 0x08A31244u},
        {0x08CAC8C8u, 0x08A30DACu}, {0x08CAC8DCu, 0x08A30E48u}, {0x08CAC8F0u, 0x08A3119Cu}, {0x08CAC8FCu, 0x08A30F24u},
        {0x08CAC908u, 0x08A30E98u}, {0x08CAC914u, 0x08A30EE0u},
    });
}

} // namespace gt::game
