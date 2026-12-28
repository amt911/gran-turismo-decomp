// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 singleton_once(Game &game, u32 guard, u32 storage, u32 vtable) {
    u32 result = 0u;
    result = ((storage + 0x8000u) & 0xFFFF0000u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return result;
    if ((result = static_cast<u32>(func_08B6441C(game, guard))) != 0u) {
        put(game, storage, vtable);
        return static_cast<u32>(func_08B64494(game, guard));
    }
    return result;
}

} // namespace

// 0x0889436C (a0 = out object, a1 = pointer to the source pointer): allocates a 0x24-byte node into *a0, builds the
// function-local singleton, then copies the source's first 0x24 bytes into the node at *a0 (read again after the calls), four words
// at a time; v0 is the last word copied.
GT_FUNCTION(0x0889436Cu, func_0889436C, Word, (Game &game, Ptr<Object_0889436C> self, Ptr<Object_0889436C_1> a1in)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0889436C_copy> node = static_cast<u32>(func_08B62344(game, 0x24u));
    node->f1C = 0u;
    self->f0 = node;
    singleton_once(game, 0x08D75EC8u, 0x08D75ED0u, 0x08CC1DD8u);
    const Ptr<Object_0889436C_src> src = a1in->f0;
    const Ptr<Object_0889436C_copy> copy = self->f0;
    self->f4 = 0x08D75ED0u;
    for (u32 block = 0u; block < 0x20u; block += 0x10u) {
        const u32 first = word(game, src + block);
        const u32 second = word(game, src + block + 4u);
        const u32 third = word(game, src + block + 8u);
        const u32 fourth = word(game, src + block + 0xCu);
        put(game, copy + block, first);
        put(game, copy + block + 4u, second);
        put(game, copy + block + 8u, third);
        put(game, copy + block + 0xCu, fourth);
    }
    const u32 last = src->f20;
    copy->f20 = last;
    return last;
}

// 0x088A78D4 (a0 = out, a1 = pointer to a pointer, a2 = flag byte): builds the object by one of two allocators, stores it
// and the singleton at *out, then tail-calls func_088A5450 with (*out, *a1).
GT_FUNCTION(0x088A78D4u, func_088A78D4, Word, (Game &game, Ptr<Object_088A78D4> out, Ptr<Object_088A78D4_1> a1in, u32 a2)) {
    const u32 next_a2 = a2 & (0xFFu);
    Frame frame(game, 0x20u);
    u32 obj;
    if (next_a2 != 0u) {
        obj = func_08B2B3EC(game, 0x4D8u);
        func_088A73E4(game, obj);
        Ptr<Object_088A5450>(obj)->f0 = 0x08CC2BE8u;
    } else {
        obj = static_cast<u32>(func_08B62344(game, 0x4D8u));
        func_088A7310(game, obj);
    }
    out->f0 = obj;
    singleton_once(game, 0x08D75F28u, 0x08D75F30u, 0x08CC2C00u);
    out->f4 = 0x08D75F30u;
    frame.close();
    return func_088A5450(game, out->f0, a1in->f0);
}

} // namespace gt::game
