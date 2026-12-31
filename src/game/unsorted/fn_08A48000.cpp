// Functions from 08A48000 on, in address order.
#include "gt/globals/08CAE.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A4A2D4u, pdistd_assert, Void, (Game &)) {
}

GT_FUNCTION(0x08A4A2DCu, pdistd_GetHeapTotalSize, Void, (Game &)) {
}

GT_FUNCTION(0x08A4A2E4u, pdistd_DumpMemoryBlock, Void, (Game &)) {
}

// 0x08A4A350 (count = a signed count, holder = a pointer to the holder): 1000, or with a count above zero the virtual at
// +0x3C of the object at *holder (0x08CAED38 names it when that is null); the answer goes to 0x08B2E2B8 as a0.
GT_FUNCTION(0x08A4A350u, pdistd_DelayThread, Word, (Game &game, u32, u32 count, Ptr<Object_08A4A350_2> holder)) {
    GT_FRAME(0x10u);
    u32 value = 0x3E8u;
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_08A4A350_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, object->method_table->f3C, {object}).v0;
    }
    frame.close();
    return sleep_microseconds(game, value);
}

// Registers 30 script methods (name string, function) on the class object *holder through register_named_method. An empty holder is
// reported through the null object check before each registration, which still happens. The last one is a tail jump.
GT_FUNCTION(0x08A4A3A0u, register_thirty_script_methods, Void, (Game &game, Ptr<Object_08858E20> holder)) {
    static constexpr u32 methods[][2] = {
        {text_08CAEDB0, 0x08A4A350u}, {text_08CAEDBC, 0x08A4A960u}, {text_08CAEDC4, 0x08A4AAA4u},
        {text_08CAEDDC, 0x08A4ABE4u}, {text_08CAEDEC, 0x08A4AE9Cu}, {text_08CAEDF4, 0x08A4AFB4u},
        {text_08CAEE00, 0x08A4B318u}, {text_08CAEE0C, 0x08A4B4A8u}, {text_08CAEE18, 0x08A4B638u},
        {text_08CAEE24, 0x08A4B700u}, {text_08CAEE30, 0x08A4B830u}, {text_08CAEE40, 0x08A4B940u},
        {text_08CAEE50, 0x08A4BA50u}, {text_08CAEE58, 0x08A4BBC0u}, {text_08CAEE60, 0x08A4BCF0u},
        {text_08CAEE70, 0x08A4C1E0u}, {text_08CAEE80, 0x08A4C2ACu}, {text_08CAEE90, 0x08A4C40Cu},
        {text_08CAEEA0, 0x08A4C538u}, {text_08CAEEAC, 0x08A4C580u}, {text_08CAEEB4, 0x08A4A2D4u},
        {text_08CAEEBC, 0x08A4C76Cu}, {text_08CAEED8, 0x08A4A2DCu}, {text_08CAEEEC, 0x08A4C7B8u},
        {text_08CAEEFC, 0x08A4C800u}, {text_08CAEF10, 0x08A4A2E4u}, {text_08CAEF20, 0x08A4C848u},
        {text_08CAEF30, 0x08A4C88Cu}, {text_08CAEF48, 0x08A4A2ECu}, {text_08CAEF54, 0x08A4C8D8u},
    };
    constexpr u32 count = sizeof(methods) / sizeof(methods[0]);
    GT_FRAME(0x10u);
    for (u32 index = 0u; index < count; ++index) {
        const Ptr<Object_08808D54> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        if (index + 1u == count) frame.close();
        register_named_method(game, object, methods[index][0], methods[index][1]);
    }
}

} // namespace gt::game
