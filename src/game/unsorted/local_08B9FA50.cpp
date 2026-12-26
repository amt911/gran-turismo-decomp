// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Guarded static object. Original order:
//   v0 = hi(guard) (the relocated `lui`; also the result of the early exit); if the byte at guard is not 0: return;
//   if func_08B6441C(guard) == 0: return 0 (another caller is building it);
//   if object != 0 (the compiler's `this` check of the placement new; the address is a constant, so it always holds):
//     constructor(object, source, size); object[0] = vtable (the store sits in the delay slot of the next call, so it is done before it runs);
//     registrar() (the accessor of another function-local static; it loads its own guard first and reads no argument);
//   tail call func_08B64494(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS; the 37 members have the same words as func_08B9FA50
// apart from the relocated constants and call targets): func_08B6441C answering 0 (another caller is building it): the beqz lands on the epilogue
// (lw ra / s1 / s0, jr ra) with v0 = 0, the delay slot only sets v1; the null `object` (beqz v1): lands on `move a0, s0` and the same tail call
// to the release, skipping the construction (the delay slot a2 = size is dead). Every member's object is a constant address above the load base,
// so that one cannot happen; it is kept because the original tests it.
void guarded_static_object(Game &game, u32 guard, u32 object, u32 source, u32 size, u32 constructor, u32 vtable, u32 registrar) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) {
            return;
        }
        if (object != 0u) {
            (void)call_address(game, constructor, {object, source, size});
            put(game, object, vtable);
            (void)call_address(game, registrar, {});
        }
    }
    func_08B64494(game, guard);
}

} // namespace

// func_XXXXXXXX (guarded static object): see guarded_static_object (guard, object, source, size, constructor, vtable, registrar).
GT_FUNCTION(0x08B9FA50u, func_08B9FA50, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75448u, 0x08D75B9Cu, 0x08CA0184u, 1004u, 0x08B9FA0Cu, 0x08CC0EF8u, 0x08B9E3B8u);
}

GT_FUNCTION(0x08BA1498u, func_08BA1498, Void, (Game &game)) {
    guarded_static_object(game, 0x08D754E8u, 0x08D75C04u, 0x08CA01B8u, 24u, 0x08BA1454u, 0x08CC0700u, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1588u, func_08BA1588, Void, (Game &game)) {
    guarded_static_object(game, 0x08D754F0u, 0x08D75C14u, 0x08CA01C0u, 20u, 0x08BA1544u, 0x08CC06B0u, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1678u, func_08BA1678, Void, (Game &game)) {
    guarded_static_object(game, 0x08D754F8u, 0x08D75C24u, 0x08CA01C4u, 16u, 0x08BA1634u, 0x08CC0660u, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1964u, func_08BA1964, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75450u, 0x08D75C48u, 0x08CA01D4u, 988u, 0x08BA1920u, 0x08CC0C90u, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1AB8u, func_08BA1AB8, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75490u, 0x08D75C58u, 0x08CA01E4u, 32u, 0x08BA1A74u, 0x08CC0750u, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1BA8u, func_08BA1BA8, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75498u, 0x08D75C68u, 0x08CA01E8u, 4u, 0x08BA1B64u, 0x08CC0550u, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1E24u, func_08BA1E24, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75508u, 0x08D75C88u, 0x08CA01F4u, 24u, 0x08BA1DE0u, 0x08CC0500u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA1F14u, func_08BA1F14, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75510u, 0x08D75C98u, 0x08CA0208u, 20u, 0x08BA1ED0u, 0x08CC04B0u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA2004u, func_08BA2004, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75518u, 0x08D75CA8u, 0x08CA0214u, 16u, 0x08BA1FC0u, 0x08CC0460u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA20F4u, func_08BA20F4, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75520u, 0x08D75CB8u, 0x08CA0224u, 12u, 0x08BA20B0u, 0x08CC0410u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA21E4u, func_08BA21E4, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75528u, 0x08D75CC8u, 0x08CA01C0u, 8u, 0x08BA21A0u, 0x08CC03C0u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA22D4u, func_08BA22D4, Void, (Game &game)) {
    guarded_static_object(game, 0x08D75530u, 0x08D75CD8u, 0x08CA0230u, 4u, 0x08BA2290u, 0x08CC0370u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BC53B0u, func_08BC53B0, Void, (Game &game)) {
    guarded_static_object(game, 0x08D761E0u, 0x08D76720u, 0x08CA0E04u, 4u, 0x08BC536Cu, 0x08CC4D68u, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5480u, func_08BC5480, Void, (Game &game)) {
    guarded_static_object(game, 0x08D761D8u, 0x08D76730u, 0x08CA0E08u, 8u, 0x08BC543Cu, 0x08CC4DB8u, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5550u, func_08BC5550, Void, (Game &game)) {
    guarded_static_object(game, 0x08D761D0u, 0x08D76740u, 0x08CA0E10u, 12u, 0x08BC550Cu, 0x08CC4E08u, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5C54u, func_08BC5C54, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76200u, 0x08D7679Cu, 0x08CA0E58u, 16u, 0x08BC5C10u, 0x08CC49D8u, 0x08BC5AE0u);
}

GT_FUNCTION(0x08BCB55Cu, func_08BCB55C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76210u, 0x08D76834u, 0x08CA0FB4u, 36u, 0x08BCB518u, 0x08CC4878u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB64Cu, func_08BCB64C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76218u, 0x08D76844u, 0x08CA0FD0u, 32u, 0x08BCB608u, 0x08CC4828u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB73Cu, func_08BCB73C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76220u, 0x08D76854u, 0x08CA0FE4u, 28u, 0x08BCB6F8u, 0x08CC47D8u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB82Cu, func_08BCB82C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76228u, 0x08D76864u, 0x08CA1004u, 24u, 0x08BCB7E8u, 0x08CC4788u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB91Cu, func_08BCB91C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76230u, 0x08D76874u, 0x08CA101Cu, 20u, 0x08BCB8D8u, 0x08CC4738u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBA0Cu, func_08BCBA0C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76238u, 0x08D76884u, 0x08CA103Cu, 16u, 0x08BCB9C8u, 0x08CC46E8u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBAFCu, func_08BCBAFC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76240u, 0x08D76894u, 0x08CA1054u, 12u, 0x08BCBAB8u, 0x08CC4698u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBBECu, func_08BCBBEC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76248u, 0x08D768A4u, 0x08CA106Cu, 8u, 0x08BCBBA8u, 0x08CC4648u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBCDCu, func_08BCBCDC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76250u, 0x08D768B4u, 0x08CA107Cu, 4u, 0x08BCBC98u, 0x08CC45F8u, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCC0CCu, func_08BCC0CC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D762E0u, 0x08D768D4u, 0x08CA1138u, 1180u, 0x08BCC088u, 0x08CC4E58u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC1BCu, func_08BCC1BC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D762E8u, 0x08D768E4u, 0x08CA1140u, 1176u, 0x08BCC178u, 0x08CC4C58u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC2ACu, func_08BCC2AC, Void, (Game &game)) {
    guarded_static_object(game, 0x08D762F0u, 0x08D768F4u, 0x08CA114Cu, 1160u, 0x08BCC268u, 0x08CC4C08u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC39Cu, func_08BCC39C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D762F8u, 0x08D76904u, 0x08CA1158u, 1144u, 0x08BCC358u, 0x08CC4BB8u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC48Cu, func_08BCC48C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76300u, 0x08D76914u, 0x08CA1164u, 1128u, 0x08BCC448u, 0x08CC4B68u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC57Cu, func_08BCC57C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76308u, 0x08D76924u, 0x08CA1174u, 1112u, 0x08BCC538u, 0x08CC4B18u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC66Cu, func_08BCC66C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76310u, 0x08D76934u, 0x08CA1180u, 1096u, 0x08BCC628u, 0x08CC4AC8u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC75Cu, func_08BCC75C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76318u, 0x08D76944u, 0x08CA118Cu, 1080u, 0x08BCC718u, 0x08CC4A78u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC84Cu, func_08BCC84C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76320u, 0x08D76954u, 0x08CA1108u, 1060u, 0x08BCC808u, 0x08CC4A28u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC93Cu, func_08BCC93C, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76328u, 0x08D76964u, 0x08CA119Cu, 1020u, 0x08BCC8F8u, 0x08CC48C8u, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC9C8u, func_08BCC9C8, Void, (Game &game)) {
    guarded_static_object(game, 0x08D76330u, 0x08D76974u, 0x08CA11ACu, 1004u, 0x08BC264Cu, 0x08CC44C0u, 0x08BC6550u);
}

} // namespace gt::game
