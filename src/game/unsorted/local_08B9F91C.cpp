// Functions that share the helpers of this file.
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// register_object(object, a, b) with the member's vtable and registry: object = {vtable, 0, a, b}; then
// append_node_to_external_list(registry(), object, b) (tail call; v0 stays the registry's).
void register_object(Game &game, u32 object, u32 text, u32 a2, u32 vtable, u32 registry) {
    put(game, object + 8u, text);
    put(game, object, vtable);
    put(game, object + 0xCu, a2);
    put(game, object + 4u, 0u);
    u32 found;
    {
        GT_FRAME(0x10u);
        const u32 result = call_address(game, registry, {object, text, a2}).v0;
        found = result;
    }
    append_node_to_external_list(game, found, object);
}

} // namespace

// Templates of their families (pending members; the other members are the batch 157 rows below).
GT_FUNCTION(0x08B9F91Cu, Class_08CC0ED0_construct, Void, (Game &game, Ptr<Object_08B9B0B4> object, u32 text_08CA016C, u32 a2)) {
    register_object(game, object, text_08CA016C, a2, methods_08CC0ED0, 0x08B9D090u);
}

// Batch 157 rows (tools.family_rows).
GT_FUNCTION(0x08B9FA0Cu, Class_08CC0F20_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0F20, 0x08B9BCB8u);
}

GT_FUNCTION(0x08B9FAFCu, Class_08CC0E10_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0E10, 0x08B9D090u);
}

GT_FUNCTION(0x08B9FBECu, Class_08CC0D50_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0D50, 0x08B9D2BCu);
}

GT_FUNCTION(0x08B9FE00u, Class_08CC0C40_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0C40, 0x08B9D4E8u);
}

GT_FUNCTION(0x08B9FF6Cu, Class_08CC0810_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0810, 0x08B9D714u);
}

GT_FUNCTION(0x08B9FFD0u, Class_08CC0610_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0610, 0x08B9D958u);
}

GT_FUNCTION(0x08BA0034u, Class_08CC0320_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0320, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA0098u, Class_08CC0218_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0218, 0x08B9E208u);
}

GT_FUNCTION(0x08BA00FCu, Class_08CC0158_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0158, 0x08B9E47Cu);
}

GT_FUNCTION(0x08BA01CCu, Class_08CC0070_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0070, 0x08B9E6A8u);
}

GT_FUNCTION(0x08BA1454u, Class_08CC0728_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0728, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1544u, Class_08CC06D8_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC06D8, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1634u, Class_08CC0688_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0688, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1920u, Class_08CC0CB8_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0CB8, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1A10u, Class_08CC0BA8_construct, Void, (Game &game, Ptr<Object_08B9B1D4> object, u32 text_08CA02E4, u32 a2)) {
    register_object(game, object, text_08CA02E4, a2, methods_08CC0BA8, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1A74u, Class_08CC0778_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0778, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1B64u, Class_08CC0578_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0578, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1DE0u, Class_08CC0528_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0528, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA1ED0u, Class_08CC04D8_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC04D8, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA1FC0u, Class_08CC0488_construct, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0488, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA20B0u, func_08BA20B0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0438, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA21A0u, func_08BA21A0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC03E8, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA2290u, func_08BA2290, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0398, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA2CD4u, func_08BA2CD4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0B58, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2DC4u, func_08BA2DC4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0B08, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2EB4u, func_08BA2EB4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0AB8, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2FA4u, func_08BA2FA4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0A68, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3094u, func_08BA3094, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0A18, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3184u, func_08BA3184, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC09C8, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3288u, func_08BA3288, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0978, 0x08B9D714u);
}

GT_FUNCTION(0x08BA338Cu, func_08BA338C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0928, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3490u, func_08BA3490, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC08D8, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3594u, func_08BA3594, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC0888, 0x08B9D714u);
}

GT_FUNCTION(0x08BB976Cu, func_08BB976C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC3DA0, 0x08BB964Cu);
}

GT_FUNCTION(0x08BB9980u, func_08BB9980, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC3CE0, 0x08BB9860u);
}

GT_FUNCTION(0x08BC520Cu, func_08BC520C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4D18, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC536Cu, func_08BC536C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4D90, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC543Cu, func_08BC543C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4DE0, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC550Cu, func_08BC550C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4E30, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC5A9Cu, func_08BC5A9C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4988, 0x08BC593Cu);
}

GT_FUNCTION(0x08BC5C10u, func_08BC5C10, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4A00, 0x08BC593Cu);
}

GT_FUNCTION(0x08BC5F08u, func_08BC5F08, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC45A8, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BC6178u, func_08BC6178, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4470, 0x08BC6018u);
}

GT_FUNCTION(0x08BCB518u, func_08BCB518, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC48A0, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB608u, func_08BCB608, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4850, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB6F8u, func_08BCB6F8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4800, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB7E8u, func_08BCB7E8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC47B0, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB8D8u, func_08BCB8D8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4760, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB9C8u, func_08BCB9C8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4710, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBAB8u, func_08BCBAB8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC46C0, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBBA8u, func_08BCBBA8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4670, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBC98u, func_08BCBC98, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4620, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCC088u, func_08BCC088, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4E80, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC178u, func_08BCC178, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4C80, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC268u, func_08BCC268, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4C30, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC358u, func_08BCC358, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4BE0, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC448u, func_08BCC448, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4B90, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC538u, func_08BCC538, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4B40, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC628u, func_08BCC628, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4AF0, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC718u, func_08BCC718, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4AA0, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC808u, func_08BCC808, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC4A50, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC8F8u, func_08BCC8F8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, methods_08CC48F0, 0x08BBD034u);
}

} // namespace gt::game
