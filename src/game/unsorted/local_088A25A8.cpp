// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0896.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Draws the list item index of self with a state chosen from forced (low byte of a2) and object, calls func_0894D9D0 with
// record (t0) passed as the extra argument, then calls func_088A24D0 and tail-calls func_088A258C.
GT_FUNCTION(0x088A25A8u, func_088A25A8, Word, (Game &game, Ptr<Object_08891080_2> self, u32 index, u32 forced, Ptr<Object_088A25A8_3> object, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 forced_byte = forced & 0xFFu;
    u32 state = 0u;
    Ptr<Object_08940218_1> extra = 0u;
    if (forced_byte != 0u) {
        state = 4u;
        if (object != 0u) extra = func_088970D4(game, address_of(object->f20));
    } else if (object != 0u) {
        if (call_virtual(game, object, 0x60u, {object}).v0 != 0u) state = 2u;
        extra = func_088970D4(game, address_of(object->f20));
    }
    const s32 kind = self->f10[index];
    const Ptr<Object_088A6068_1> record = self->f4C + static_cast<u32>(kind) * 0x690u;
    const u32 drawn = func_0894D9D0(game, self->f54, index, state, extra, record);
    if (self->f18 == 0u) return drawn;
    const Ptr<u8> updated = func_088A24D0(game, self->f3C, index, first);
    if (second == 0u) return updated;
    frame.close();
    return func_088A258C(game, self->f3C, first, second);
}

// Fills out[0..3] (two shared pointers, owner, request) from the request {size, name}: allocates size bytes under
// owner into out[0..1] (func_08BE476C), and when name != 0 creates the named text record into out[2..3] (func_08BE449C).
GT_FUNCTION(0x08963814u, func_08963814, Void, (Game &game, Ptr<Object_08963814> out, u32 owner, Ptr<Object_08963814_2> request)) {
    constexpr u32 kControlVtable = 0x08CC2FA8u;
    Frame frame(game, 0x40u);
    const u32 size = request->f0;
    const u32 name = request->f4;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    out->fC = 0u;
    if (size != 0u) {
        const Ptr<Object_08BE476C_1> pool = func_089624EC(game, owner);
        func_08BE476C(game, frame.at(0x10u), pool, size, 0x80u);
        const u32 pointer = word(game, frame.at(0x10u));
        const u32 holder = word(game, frame.at(0x14u));
        out->f0 = pointer;
        if (holder != out->f4) {
            retain_block(game, holder);
            release_block(game, out->f4);
            out->f4 = holder;
        }
        release_block(game, word(game, frame.at(0x14u)));
    }
    if (name == 0u) return;
    const Ptr<Object_08963814_holder_v2> holder = func_089624F4(game, owner);
    const Ptr<Object_089625E0> owner_base = holder->f0;
    if (owner_base == 0u) {
        put(game, frame.at(0x00u), 0u);
        put(game, frame.at(0x04u), 0u);
    } else {
        const u32 text = func_089625E0(game, owner_base, name, 0x80u);
        const Ptr<Object_089625E0> base = holder->f0;
        const u32 weak = holder->f4;
        retain_block(game, weak);
        put(game, frame.at(0x00u), text);
        retain_block(game, weak);
        retain_block(game, weak);
        const Ptr<Object_08963814_block> block = static_cast<u32>(func_08B62344(game, 0x18u));
        block->f4 = 1u;
        block->f0 = kControlVtable;
        block->f8 = 1u;
        block->fC = text;
        block->f10 = base;
        block->f14 = weak;
        retain_block(game, weak);
        put(game, frame.at(0x04u), block);
        release_block(game, weak);
        if (word(game, frame.at(0x04u)) == 0u) func_0896264C(game, base, text);
        release_block(game, weak);
        func_08B8E380(game, frame.at(0x04u), text, text);
        release_block(game, weak);
    }
    const Ptr<Object_089625E0> record_base = holder->f0;
    func_08BE449C(game, frame.at(0x08u), frame.at(0x00u), name, record_base == 0u ? 0u : record_base + 8u);
    release_block(game, word(game, frame.at(0x04u)));
    const u32 created_holder = word(game, frame.at(0x0Cu));
    out->f8 = word(game, frame.at(0x08u));
    if (created_holder != out->fC) {
        retain_block(game, created_holder);
        release_block(game, out->fC);
        out->fC = created_holder;
    }
    release_block(game, word(game, frame.at(0x0Cu)));
}

} // namespace gt::game
