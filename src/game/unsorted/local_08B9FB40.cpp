// Functions that share the helpers of this file.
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
// If the guard byte is 0 and func_08B6441C(guard) lets this caller build it, object != 0: constructor(object, source, 0), object[0] = vtable (stored
// before the next call runs), registrar() (the accessor of another function-local static; it reads no argument); then the tail call
// func_08B64494(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the targets): func_08B6441C answering 0 (the beqz at 0x08B9FB6C lands on the
// epilogue with v0 = 0; its delay slot only sets v1) and the null object (the beqz at 0x08B9FB80 lands on `move a0, s0` and the same tail call, skipping the
// construction; the object is a constant above the load base, so it cannot happen).
void guarded_static_plain(Game &game, u32 guard, u32 object, u32 source, u32 constructor, u32 vtable, u32 registrar) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, guard) != 0) {
            return;
        }
        if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) {
            return;
        }
        if (object != 0u) {
            (void)call_address(game, constructor, {object, source, 0u});
            put(game, object, vtable);
            (void)call_address(game, registrar, {});
        }
    }
    func_08B64494(game, guard);
}

} // namespace

// func_XXXXXXXX (guarded static object, constructor without a size): see guarded_static_plain (guard, object, source, constructor, vtable, registrar).
GT_FUNCTION(0x08B9FB40u, func_08B9FB40, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D754B0u, 0x08D75BACu, 0x08CA018Cu, 0x08B9FAFCu, 0x08CC0DA0u, 0x08B9D1F0u);
}

GT_FUNCTION(0x08BA0140u, func_08BA0140, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D75438u, 0x08D75BE4u, 0x08CA01A8u, 0x08BA00FCu, 0x08CC00E8u, 0x08B9E5DCu);
}

GT_FUNCTION(0x08BA0210u, func_08BA0210, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D75408u, 0x08D75BF4u, 0x08CA01B0u, 0x08BA01CCu, 0x08CBFFB8u, 0x08B9E808u);
}

GT_FUNCTION(0x08BA1C34u, func_08BA1C34, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D754A0u, 0x08D75C78u, 0x08CA01ECu, 0x08BA0098u, 0x08CC01A8u, 0x08B9E328u);
}

GT_FUNCTION(0x08BA2360u, func_08BA2360, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D75538u, 0x08D75CE8u, 0x08CA0240u, 0x08BA0034u, 0x08CC0268u, 0x08B9DCE4u);
}

GT_FUNCTION(0x08BBA1DCu, func_08BBA1DC, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D76058u, 0x08D76114u, 0x08CA0BC0u, 0x08BB9980u, 0x08CC3C70u, 0x08BB99C4u);
}

GT_FUNCTION(0x08BC52E0u, func_08BC52E0, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D761E8u, 0x08D76710u, 0x08CA0DFCu, 0x08BC520Cu, 0x08CC4CA8u, 0x08BC5250u);
}

GT_FUNCTION(0x08BCBD68u, func_08BCBD68, Void, (Game &game)) {
    guarded_static_plain(game, 0x08D76258u, 0x08D768C4u, 0x08CA1094u, 0x08BC5F08u, 0x08CC4538u, 0x08BC5F4Cu);
}

} // namespace gt::game
