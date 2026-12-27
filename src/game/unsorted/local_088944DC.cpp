// Functions that share the helpers of this file.
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 allocate(Game &game, u32 size) {
    return static_cast<u32>(func_08B62344(game, size));
}

void guarded_static(Game &game, u32 guard, u32 object, u32 vtable) {
    if (s8_at(game, guard) != 0) {
        return;
    }
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) {
        return;
    }
    put(game, object, vtable);
    func_08B64494(game, guard);
}

} // namespace

// The singleton with a zeroed word at +0x1C and no init call, then a tail call with this.
GT_FUNCTION(0x088944DCu, func_088944DC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 obj = allocate(game, 0x24u);
        put(game, obj + 0x1Cu, 0u);
        put(game, self, obj);
        guarded_static(game, 0x08D75EC8u, 0x08D75ED0u, 0x08CC1DD8u);
        put(game, self + 4u, 0x08D75ED0u);
    }
    return func_0889406C(game, self);
}

// Like the singletons, but the init gets this object + 0x82 and the result goes to a tail call with this.
GT_FUNCTION(0x088D667Cu, func_088D667C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 obj = allocate(game, 0x118u);
        func_088EF524(game, obj + 0x82u);
        put(game, self, obj);
        guarded_static(game, 0x08D75FD8u, 0x08D75FE0u, 0x08CC36F8u);
        put(game, self + 4u, 0x08D75FE0u);
    }
    return func_088D5AFC(game, self);
}

GT_FUNCTION(0x088EF110u, func_088EF110, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 obj = allocate(game, 0x3Cu);
        func_08B083E4(game, obj);
        put(game, obj, 0x08CC3A20u);
        put(game, obj + 0x38u, self);
        put(game, self, obj);
        const u32 arr = static_cast<u32>(func_08B6461C(game, 0x240u));
        u32 slot = arr;
        for (u32 i = 0; i < 4u; ++i) {
            put(game, slot, 0u);
            put8(game, slot + 0x88u, 0u);
            gt_libc_memset(game, slot + 0x48u, 0u, 0x40u);
            slot += 0x90u;
        }
        put(game, self + 4u, arr);
    }
    return func_08B28DCC(game, self + 8u);
}

} // namespace gt::game
