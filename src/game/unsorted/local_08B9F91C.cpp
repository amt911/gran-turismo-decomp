// Functions that share the helpers of this file.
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
// func_08B18DC4(registry(), object, b) (tail call; v0 stays the registry's).
void register_object(Game &game, u32 object, u32 a1, u32 a2, u32 vtable, u32 registry) {
    put(game, object + 8u, a1);
    put(game, object, vtable);
    put(game, object + 0xCu, a2);
    put(game, object + 4u, 0u);
    u32 found;
    {
        Frame frame(game, 0x10u);
        const u32 result = call_address(game, registry, {object, a1, a2}).v0;
        found = result;
    }
    func_08B18DC4(game, found, object);
}

} // namespace

// Templates of their families (pending members; the other members are the batch 157 rows below).
GT_FUNCTION(0x08B9F91Cu, func_08B9F91C, Void, (Game &game, Ptr<Object_08B9B0B4> object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0ED0u, 0x08B9D090u);
}

// Batch 157 rows (tools.family_rows).
GT_FUNCTION(0x08B9FA0Cu, func_08B9FA0C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0F20u, 0x08B9BCB8u);
}

GT_FUNCTION(0x08B9FAFCu, func_08B9FAFC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0E10u, 0x08B9D090u);
}

GT_FUNCTION(0x08B9FBECu, func_08B9FBEC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0D50u, 0x08B9D2BCu);
}

GT_FUNCTION(0x08B9FE00u, func_08B9FE00, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0C40u, 0x08B9D4E8u);
}

GT_FUNCTION(0x08B9FF6Cu, func_08B9FF6C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0810u, 0x08B9D714u);
}

GT_FUNCTION(0x08B9FFD0u, func_08B9FFD0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0610u, 0x08B9D958u);
}

GT_FUNCTION(0x08BA0034u, func_08BA0034, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0320u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA0098u, func_08BA0098, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0218u, 0x08B9E208u);
}

GT_FUNCTION(0x08BA00FCu, func_08BA00FC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0158u, 0x08B9E47Cu);
}

GT_FUNCTION(0x08BA01CCu, func_08BA01CC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0070u, 0x08B9E6A8u);
}

GT_FUNCTION(0x08BA1454u, func_08BA1454, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0728u, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1544u, func_08BA1544, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC06D8u, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1634u, func_08BA1634, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0688u, 0x08B9D958u);
}

GT_FUNCTION(0x08BA1920u, func_08BA1920, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0CB8u, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1A10u, func_08BA1A10, Void, (Game &game, Ptr<Object_08B9B1D4> object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0BA8u, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1A74u, func_08BA1A74, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0778u, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1B64u, func_08BA1B64, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0578u, 0x08B9E208u);
}

GT_FUNCTION(0x08BA1DE0u, func_08BA1DE0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0528u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA1ED0u, func_08BA1ED0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC04D8u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA1FC0u, func_08BA1FC0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0488u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA20B0u, func_08BA20B0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0438u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA21A0u, func_08BA21A0, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC03E8u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA2290u, func_08BA2290, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0398u, 0x08B9DB84u);
}

GT_FUNCTION(0x08BA2CD4u, func_08BA2CD4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0B58u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2DC4u, func_08BA2DC4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0B08u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2EB4u, func_08BA2EB4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0AB8u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA2FA4u, func_08BA2FA4, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0A68u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3094u, func_08BA3094, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0A18u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3184u, func_08BA3184, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC09C8u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3288u, func_08BA3288, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0978u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA338Cu, func_08BA338C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0928u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3490u, func_08BA3490, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC08D8u, 0x08B9D714u);
}

GT_FUNCTION(0x08BA3594u, func_08BA3594, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC0888u, 0x08B9D714u);
}

GT_FUNCTION(0x08BB976Cu, func_08BB976C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC3DA0u, 0x08BB964Cu);
}

GT_FUNCTION(0x08BB9980u, func_08BB9980, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC3CE0u, 0x08BB9860u);
}

GT_FUNCTION(0x08BC520Cu, func_08BC520C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4D18u, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC536Cu, func_08BC536C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4D90u, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC543Cu, func_08BC543C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4DE0u, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC550Cu, func_08BC550C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4E30u, 0x08BC50ACu);
}

GT_FUNCTION(0x08BC5A9Cu, func_08BC5A9C, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4988u, 0x08BC593Cu);
}

GT_FUNCTION(0x08BC5C10u, func_08BC5C10, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4A00u, 0x08BC593Cu);
}

GT_FUNCTION(0x08BC5F08u, func_08BC5F08, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC45A8u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BC6178u, func_08BC6178, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4470u, 0x08BC6018u);
}

GT_FUNCTION(0x08BCB518u, func_08BCB518, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC48A0u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB608u, func_08BCB608, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4850u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB6F8u, func_08BCB6F8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4800u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB7E8u, func_08BCB7E8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC47B0u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB8D8u, func_08BCB8D8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4760u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCB9C8u, func_08BCB9C8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4710u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBAB8u, func_08BCBAB8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC46C0u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBBA8u, func_08BCBBA8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4670u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCBC98u, func_08BCBC98, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4620u, 0x08BC5DA8u);
}

GT_FUNCTION(0x08BCC088u, func_08BCC088, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4E80u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC178u, func_08BCC178, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4C80u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC268u, func_08BCC268, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4C30u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC358u, func_08BCC358, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4BE0u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC448u, func_08BCC448, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4B90u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC538u, func_08BCC538, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4B40u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC628u, func_08BCC628, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4AF0u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC718u, func_08BCC718, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4AA0u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC808u, func_08BCC808, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC4A50u, 0x08BBD034u);
}

GT_FUNCTION(0x08BCC8F8u, func_08BCC8F8, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    register_object(game, object, a1, a2, 0x08CC48F0u, 0x08BBD034u);
}

} // namespace gt::game
