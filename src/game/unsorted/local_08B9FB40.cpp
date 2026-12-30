// Functions that share the helpers of this file.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Guarded static object, constructor without a size (35 instructions; batch 70's shape minus the size): `static T x(source, 0);` inside a function.
// If the guard byte is 0 and cxa_guard_acquire(guard) lets this caller build it, object != 0: constructor(object, source, 0), object[0] = vtable (stored
// before the next call runs), registrar() (the accessor of another function-local static; it reads no argument); then the tail call
// cxa_guard_release(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the targets): cxa_guard_acquire answering 0 (the beqz at 0x08B9FB6C lands on the
// epilogue with v0 = 0; its delay slot only sets v1) and the null object (the beqz at 0x08B9FB80 lands on `move a0, s0` and the same tail call, skipping the
// construction; the object is a constant above the load base, so it cannot happen).
void guarded_static_plain(Game &game, u32 guard, u32 object, u32 source, u32 constructor, u32 vtable, u32 registrar) {
    {
        GT_FRAME(0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) {
            return;
        }
        if (object != 0u) {
            (void)call_address(game, constructor, {object, source, 0u});
            put(game, object, vtable);
            (void)call_address(game, registrar, {});
        }
    }
    cxa_guard_release(game, guard);
}

} // namespace

// func_XXXXXXXX (guarded static object, constructor without a size): see guarded_static_plain (guard, object, source, constructor, vtable, registrar).
GT_FUNCTION(0x08B9FB40u, func_08B9FB40, Void, (Game &game)) {
    guarded_static_plain(game, data_08D754B0, data_08D75BAC, text_08CA018C, 0x08B9FAFCu, methods_08CC0DA0, 0x08B9D1F0u);
}

GT_FUNCTION(0x08BA0140u, func_08BA0140, Void, (Game &game)) {
    guarded_static_plain(game, data_08D75438, data_08D75BE4, text_08CA01A8, 0x08BA00FCu, methods_08CC00E8, 0x08B9E5DCu);
}

GT_FUNCTION(0x08BA0210u, func_08BA0210, Void, (Game &game)) {
    guarded_static_plain(game, data_08D75408, data_08D75BF4, text_08CA01B0, 0x08BA01CCu, methods_08CBFFB8, 0x08B9E808u);
}

GT_FUNCTION(0x08BA1C34u, func_08BA1C34, Void, (Game &game)) {
    guarded_static_plain(game, data_static_plain_record_3, data_08D75C78, text_08CA01EC, 0x08BA0098u, methods_08CC01A8, 0x08B9E328u);
}

GT_FUNCTION(0x08BA2360u, func_08BA2360, Void, (Game &game)) {
    guarded_static_plain(game, data_08D75538, data_08D75CE8, text_08CA0240, 0x08BA0034u, methods_08CC0268, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BBA1DCu, func_08BBA1DC, Void, (Game &game)) {
    guarded_static_plain(game, data_08D76058, data_08D76114, text_08CA0BC0, 0x08BB9980u, methods_08CC3C70, 0x08BB99C4u);
}

GT_FUNCTION(0x08BC52E0u, init_static_plain_once, Void, (Game &game)) {
    guarded_static_plain(game, data_static_plain_once_is_ready, data_static_plain_once_storage, text_08CA0DFC, 0x08BC520Cu, methods_08CC4CA8, 0x08BC5250u);
}

GT_FUNCTION(0x08BCBD68u, init_static_plain_once_2, Void, (Game &game)) {
    guarded_static_plain(game, data_plain_once_2_is_ready, data_static_plain_once_2_is_ready, text_08CA1094, 0x08BC5F08u, methods_08CC4538, 0x08BC5F4Cu);
}

} // namespace gt::game
