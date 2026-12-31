// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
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
//   if cxa_guard_acquire(guard) == 0: return 0 (another caller is building it);
//   if object != 0 (the compiler's `this` check of the placement new; the address is a constant, so it always holds):
//     constructor(object, source, size); object[0] = vtable (the store sits in the delay slot of the next call, so it is done before it runs);
//     registrar() (the accessor of another function-local static; it loads its own guard first and reads no argument);
//   tail call cxa_guard_release(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS; the 37 members have the same words as func_08B9FA50
// apart from the relocated constants and call targets): cxa_guard_acquire answering 0 (another caller is building it): the beqz lands on the epilogue
// (lw ra / s1 / s0, jr ra) with v0 = 0, the delay slot only sets v1; the null `object` (beqz v1): lands on `move a0, s0` and the same tail call
// to the release, skipping the construction (the delay slot a2 = size is dead). Every member's object is a constant address above the load base,
// so that one cannot happen; it is kept because the original tests it.
void guarded_static_object(Game &game, u32 guard, u32 object, u32 source, u32 size, u32 constructor, u32 vtable, u32 registrar) {
    {
        GT_FRAME(0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) {
            return;
        }
        if (object != 0u) {
            (void)call_address(game, constructor, {object, source, size});
            put(game, object, vtable);
            (void)call_address(game, registrar, {});
        }
    }
    cxa_guard_release(game, guard);
}

} // namespace

// func_XXXXXXXX (guarded static object): see guarded_static_object (guard, object, source, size, constructor, vtable, registrar).
GT_FUNCTION(0x08B9FA50u, func_08B9FA50, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_record_1, data_08D75B9C, text_08CA0184, 1004u, 0x08B9FA0Cu, methods_08CC0EF8, 0x08B9E3B8u);
}

GT_FUNCTION(0x08BA1498u, func_08BA1498, Void, (Game &game)) {
    guarded_static_object(game, data_08D754E8, data_08D75C04, text_08CA01B8, 24u, 0x08BA1454u, methods_08CC0700, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1588u, func_08BA1588, Void, (Game &game)) {
    guarded_static_object(game, data_08D754F0, data_08D75C14, text_08CA01C0, 20u, 0x08BA1544u, methods_08CC06B0, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1678u, func_08BA1678, Void, (Game &game)) {
    guarded_static_object(game, data_08D754F8, data_08D75C24, text_08CA01C4, 16u, 0x08BA1634u, methods_08CC0660, 0x08B9DAB8u);
}

GT_FUNCTION(0x08BA1964u, func_08BA1964, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_record_2, data_08D75C48, text_08CA01D4, 988u, 0x08BA1920u, methods_08CC0C90, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1AB8u, func_08BA1AB8, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_record_3, data_08D75C58, text_08CA01E4, 32u, 0x08BA1A74u, methods_08CC0750, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1BA8u, func_08BA1BA8, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_record_4, data_08D75C68, text_08CA01E8, 4u, 0x08BA1B64u, methods_08CC0550, 0x08B9E328u);
}

GT_FUNCTION(0x08BA1E24u, func_08BA1E24, Void, (Game &game)) {
    guarded_static_object(game, data_08D75508, data_08D75C88, text_08CA01F4, 24u, 0x08BA1DE0u, methods_08CC0500, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA1F14u, func_08BA1F14, Void, (Game &game)) {
    guarded_static_object(game, data_08D75510, data_08D75C98, text_08CA0208, 20u, 0x08BA1ED0u, methods_08CC04B0, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA2004u, func_08BA2004, Void, (Game &game)) {
    guarded_static_object(game, data_08D75518, data_08D75CA8, text_08CA0214, 16u, 0x08BA1FC0u, methods_08CC0460, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA20F4u, func_08BA20F4, Void, (Game &game)) {
    guarded_static_object(game, data_08D75520, data_08D75CB8, text_08CA0224, 12u, 0x08BA20B0u, methods_08CC0410, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA21E4u, func_08BA21E4, Void, (Game &game)) {
    guarded_static_object(game, data_08D75528, data_08D75CC8, text_08CA01C0, 8u, 0x08BA21A0u, methods_08CC03C0, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BA22D4u, func_08BA22D4, Void, (Game &game)) {
    guarded_static_object(game, data_08D75530, data_08D75CD8, text_08CA0230, 4u, 0x08BA2290u, methods_08CC0370, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BC53B0u, init_static_object_four, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_four_is_ready, data_static_object_four_storage, text_08CA0E04, 4u, 0x08BC536Cu, methods_08CC4D68, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5480u, init_static_object_eight, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_eight_is_ready, data_static_object_eight_storage, text_08CA0E08, 8u, 0x08BC543Cu, methods_08CC4DB8, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5550u, init_static_object_once, Void, (Game &game)) {
    guarded_static_object(game, data_static_object_once_is_ready, data_static_object_once_storage, text_08CA0E10, 12u, 0x08BC550Cu, methods_08CC4E08, 0x08BC5250u);
}

GT_FUNCTION(0x08BC5C54u, init_static_object_once_2, Void, (Game &game)) {
    guarded_static_object(game, data_object_once_2_is_ready, data_object_once_2_storage, text_08CA0E58, 16u, 0x08BC5C10u, methods_08CC49D8, 0x08BC5AE0u);
}

GT_FUNCTION(0x08BCB55Cu, init_36byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76210, data_08D76834, text_08CA0FB4, 36u, 0x08BCB518u, methods_08CC4878, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB64Cu, init_32byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76218, data_08D76844, text_08CA0FD0, 32u, 0x08BCB608u, methods_08CC4828, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB73Cu, init_28byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76220, data_08D76854, text_08CA0FE4, 28u, 0x08BCB6F8u, methods_08CC47D8, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB82Cu, init_24byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76228, data_08D76864, text_08CA1004, 24u, 0x08BCB7E8u, methods_08CC4788, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCB91Cu, init_20byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76230, data_08D76874, text_08CA101C, 20u, 0x08BCB8D8u, methods_08CC4738, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBA0Cu, init_16_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76238, data_08D76884, text_08CA103C, 16u, 0x08BCB9C8u, methods_08CC46E8, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBAFCu, init_12_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76240, data_08D76894, text_08CA1054, 12u, 0x08BCBAB8u, methods_08CC4698, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBBECu, init_8_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76248, data_08D768A4, text_08CA106C, 8u, 0x08BCBBA8u, methods_08CC4648, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCBCDCu, init_4_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76250, data_08D768B4, text_08CA107C, 4u, 0x08BCBC98u, methods_08CC45F8, 0x08BC5F4Cu);
}

GT_FUNCTION(0x08BCC0CCu, init_1180_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D762E0, data_08D768D4, text_08CA1138, 1180u, 0x08BCC088u, methods_08CC4E58, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC1BCu, init_1176_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D762E8, data_08D768E4, text_08CA1140, 1176u, 0x08BCC178u, methods_08CC4C58, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC2ACu, init_1160_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D762F0, data_08D768F4, text_08CA114C, 1160u, 0x08BCC268u, methods_08CC4C08, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC39Cu, init_1144_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D762F8, data_08D76904, text_08CA1158, 1144u, 0x08BCC358u, methods_08CC4BB8, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC48Cu, init_1128_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76300, data_08D76914, text_08CA1164, 1128u, 0x08BCC448u, methods_08CC4B68, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC57Cu, init_1112_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76308, data_08D76924, text_08CA1174, 1112u, 0x08BCC538u, methods_08CC4B18, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC66Cu, init_1096_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76310, data_08D76934, text_08CA1180, 1096u, 0x08BCC628u, methods_08CC4AC8, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC75Cu, init_1080_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76318, data_08D76944, text_08CA118C, 1080u, 0x08BCC718u, methods_08CC4A78, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC84Cu, init_1060_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76320, data_08D76954, text_08CA1108, 1060u, 0x08BCC808u, methods_08CC4A28, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC93Cu, init_1020_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76328, data_08D76964, text_08CA119C, 1020u, 0x08BCC8F8u, methods_08CC48C8, 0x08BC6550u);
}

GT_FUNCTION(0x08BCC9C8u, init_1004_byte_static_object, Void, (Game &game)) {
    guarded_static_object(game, data_08D76330, data_08D76974, text_08CA11AC, 1004u, 0x08BC264Cu, methods_08CC44C0, 0x08BC6550u);
}

} // namespace gt::game
