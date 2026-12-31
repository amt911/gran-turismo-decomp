// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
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
    String_from_text(game, handle, site.name, frame.at(1u));
    call_address(game, hook, {object, handle});

    const u32 record = word(game, handle);
    const u32 entry = record - 0xCu;
    if (entry != &g_empty_string_sentinel) {
        const u32 status = exchange_and_add(game, record - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) String_free_block(game, entry);
    }

    {
        const u32 result = mInterpolator_the_class(game);
        answer = result;
    }
    const u32 result = answer;
    if (result != 0u) gt_core_object_retain_weak(game, result);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, result);

    register_method_by_symbol(game, object, &g_method_symbol, site.slot_name);
    register_attribute(game, object, site.first_name, site.first_arg, site.first_arg);
    returned = register_attribute(game, object, site.second_name, site.second_arg, site.second_arg);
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
GT_FUNCTION(0x089757A4u, mVectorInterpolator_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x40u);
    return register_component(game, object, frame, {text_08CA2D44, 0x08975B80u, text_08CA2CC0, 0x08974C20u, text_08CA2CCC, 0x08974D24u,
                                        {{0x20u, method_08C8BD84, text_08CA2D70, 0x08BECD5Cu}, {0x18u, method_08C8BD7C, text_08CA2D80, 0x08BED2FCu},
                                         {0x10u, method_08C8BD74, text_08CA2D90, 0x08BECD5Cu}, {0x08u, method_08C8BD6C, text_08CA2D9C, 0x08BED2FCu}}});
}

// 0x089A1AFC: component registration (see register_component).
GT_FUNCTION(0x089A1AFCu, mScalarInterpolator_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x40u);
    return register_component(game, object, frame, {text_08CA4AE0, 0x089A1EC8u, text_08CA4A5C, 0x089A0F88u, text_08CA4A68, 0x089A1084u,
                                        {{0x20u, method_08C8C550, text_08CA4B0C, 0x08BF4B20u}, {0x18u, method_08C8C548, text_08CA4B1C, 0x08BF508Cu},
                                         {0x10u, method_08C8C540, text_08CA4B2C, 0x08BF4B20u}, {0x08u, method_08C8C538, text_08CA4B38, 0x08BF508Cu}}});
}

// 0x089F8F9C: component registration (see register_component).
GT_FUNCTION(0x089F8F9Cu, mFaceColorInterpolator_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x40u);
    return register_component(game, object, frame, {text_08CA8554, 0x089F97D0u, text_08CA84CC, 0x089F83A8u, text_08CA84D8, 0x089F84C4u,
                                        {{0x20u, method_08C8DAD8, text_08CA8584, 0x08C0C758u}, {0x18u, method_08C8DAD0, text_08CA8594, 0x08C0C9FCu},
                                         {0x10u, method_08C8DAC8, text_08CA85A4, 0x08C0C758u}, {0x08u, method_08C8DAC0, text_08CA85B0, 0x08C0C9FCu}}});
}

} // namespace gt::game
