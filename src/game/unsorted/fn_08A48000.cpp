// Functions from 08A48000 on, in address order.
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

// 0x08A4A350 (a1 = a signed count, a2 = a pointer to the holder): 1000, or with a count above zero the virtual at
// +0x3C of the object at *a2 (0x08CAED38 names it when that is null); the answer goes to 0x08B2E2B8 as a0.
GT_FUNCTION(0x08A4A350u, pdistd_DelayThread, Word, (Game &game, u32, u32 a1, Ptr<Object_08A4A350_2> a2)) {
    Frame frame(game, 0x10u);
    u32 value = 0x3E8u;
    if (static_cast<s32>(a1) > 0) {
        const Ptr<Object_08A4A350_object> object = a2->f0;
        if (object == 0u) gt_core_null_object_check(game);
        value = call_pointer(game, object->f0->f3C, {object}).v0;
    }
    frame.close();
    return func_08B2E2B8(game, value);
}

// Registers 30 script methods (name string, function) on the class object *holder through func_08B86FB0. An empty holder is
// reported through the null object check before each registration, which still happens. The last one is a tail jump.
GT_FUNCTION(0x08A4A3A0u, func_08A4A3A0, Void, (Game &game, Ptr<Object_08858E20> holder)) {
    static constexpr u32 methods[][2] = {
        {0x08CAEDB0u, 0x08A4A350u}, {0x08CAEDBCu, 0x08A4A960u}, {0x08CAEDC4u, 0x08A4AAA4u},
        {0x08CAEDDCu, 0x08A4ABE4u}, {0x08CAEDECu, 0x08A4AE9Cu}, {0x08CAEDF4u, 0x08A4AFB4u},
        {0x08CAEE00u, 0x08A4B318u}, {0x08CAEE0Cu, 0x08A4B4A8u}, {0x08CAEE18u, 0x08A4B638u},
        {0x08CAEE24u, 0x08A4B700u}, {0x08CAEE30u, 0x08A4B830u}, {0x08CAEE40u, 0x08A4B940u},
        {0x08CAEE50u, 0x08A4BA50u}, {0x08CAEE58u, 0x08A4BBC0u}, {0x08CAEE60u, 0x08A4BCF0u},
        {0x08CAEE70u, 0x08A4C1E0u}, {0x08CAEE80u, 0x08A4C2ACu}, {0x08CAEE90u, 0x08A4C40Cu},
        {0x08CAEEA0u, 0x08A4C538u}, {0x08CAEEACu, 0x08A4C580u}, {0x08CAEEB4u, 0x08A4A2D4u},
        {0x08CAEEBCu, 0x08A4C76Cu}, {0x08CAEED8u, 0x08A4A2DCu}, {0x08CAEEECu, 0x08A4C7B8u},
        {0x08CAEEFCu, 0x08A4C800u}, {0x08CAEF10u, 0x08A4A2E4u}, {0x08CAEF20u, 0x08A4C848u},
        {0x08CAEF30u, 0x08A4C88Cu}, {0x08CAEF48u, 0x08A4A2ECu}, {0x08CAEF54u, 0x08A4C8D8u},
    };
    constexpr u32 count = sizeof(methods) / sizeof(methods[0]);
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index < count; ++index) {
        const Ptr<Object_08808D54> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        if (index + 1u == count) frame.close();
        func_08B86FB0(game, object, methods[index][0], methods[index][1]);
    }
}

} // namespace gt::game
