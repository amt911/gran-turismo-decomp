// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct TableCall {
    u32 offset;
    u32 table;
    u32 a1;
    u32 target;
};

struct ComponentSite {
    u32 name;         // a1 of the first call (0x08B85EB8)
    u32 slot_name;    // a2 of the 0x08B8850C call (a1 is always 0x08CF6F14)
    u32 first_name;   // a1 of the first 0x08B878E8 call; its a2 is also a3
    u32 first_arg;
    u32 second_name;  // a1 of the second 0x08B878E8 call; its a2 is also a3
    u32 second_arg;
    TableCall tables[4];
};

u32 register_component(Game &game, u32 object, Frame &frame, const ComponentSite &site) {
    u32 returned = 0u;
    u32 answer = 0u;
    const u32 handle = frame.at(4u);
    const u32 hook = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, handle, site.name, frame.at(1u));
    call_address(game, hook, {object, handle});

    const u32 record = word(game, handle);
    const u32 entry = record - 0xCu;
    if (entry != 0x08D74FD0u) {
        const u32 status = func_08B60804(game, record - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) func_08B8542C(game, entry);
    }

    {
        const u32 result = func_089D8374(game);
        answer = result;
    }
    const u32 result = answer;
    if (result != 0u) gt_core_object_retain_weak(game, result);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, result);

    func_08B8850C(game, object, 0x08CF6F14u, site.slot_name);
    func_08B878E8(game, object, site.first_name, site.first_arg, site.first_arg);
    returned = func_08B878E8(game, object, site.second_name, site.second_arg, site.second_arg);
    for (const TableCall &call : site.tables) {
                                                  const u32 first = word(game, call.table);
                                                  const u32 second = word(game, call.table + 4u);
                                                  put(game, frame.at(call.offset), first);
                                                  put(game, frame.at(call.offset + 4u), second);
                                                  returned = call_address(game, call.target, {object, call.a1, frame.at(call.offset), first, second}).v0;
                                              }
    return returned;
}

} // namespace

// 0x089757A4: component registration (see register_component); its literal pairs are at frame + 0x20 .. + 0x8.
GT_FUNCTION(0x089757A4u, func_089757A4, Word, (Game &game, Ptr<Object_08808D54> a0)) {
    Frame frame(game, 0x40u);
    return register_component(game, a0, frame, {0x08CA2D44u, 0x08975B80u, 0x08CA2CC0u, 0x08974C20u, 0x08CA2CCCu, 0x08974D24u,
                                        {{0x20u, 0x08C8BD84u, 0x08CA2D70u, 0x08BECD5Cu}, {0x18u, 0x08C8BD7Cu, 0x08CA2D80u, 0x08BED2FCu},
                                         {0x10u, 0x08C8BD74u, 0x08CA2D90u, 0x08BECD5Cu}, {0x08u, 0x08C8BD6Cu, 0x08CA2D9Cu, 0x08BED2FCu}}});
}

// 0x089A1AFC: component registration (see register_component).
GT_FUNCTION(0x089A1AFCu, func_089A1AFC, Word, (Game &game, Ptr<Object_08808D54> a0)) {
    Frame frame(game, 0x40u);
    return register_component(game, a0, frame, {0x08CA4AE0u, 0x089A1EC8u, 0x08CA4A5Cu, 0x089A0F88u, 0x08CA4A68u, 0x089A1084u,
                                        {{0x20u, 0x08C8C550u, 0x08CA4B0Cu, 0x08BF4B20u}, {0x18u, 0x08C8C548u, 0x08CA4B1Cu, 0x08BF508Cu},
                                         {0x10u, 0x08C8C540u, 0x08CA4B2Cu, 0x08BF4B20u}, {0x08u, 0x08C8C538u, 0x08CA4B38u, 0x08BF508Cu}}});
}

// 0x089F8F9C: component registration (see register_component).
GT_FUNCTION(0x089F8F9Cu, func_089F8F9C, Word, (Game &game, Ptr<Object_08808D54> a0)) {
    Frame frame(game, 0x40u);
    return register_component(game, a0, frame, {0x08CA8554u, 0x089F97D0u, 0x08CA84CCu, 0x089F83A8u, 0x08CA84D8u, 0x089F84C4u,
                                        {{0x20u, 0x08C8DAD8u, 0x08CA8584u, 0x08C0C758u}, {0x18u, 0x08C8DAD0u, 0x08CA8594u, 0x08C0C9FCu},
                                         {0x10u, 0x08C8DAC8u, 0x08CA85A4u, 0x08C0C758u}, {0x08u, 0x08C8DAC0u, 0x08CA85B0u, 0x08C0C9FCu}}});
}

} // namespace gt::game
