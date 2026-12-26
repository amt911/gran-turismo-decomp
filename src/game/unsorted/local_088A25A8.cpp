// Functions that share the helpers of this file.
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
GT_FUNCTION(0x088A25A8u, func_088A25A8, Word, (Game &game, u32 self, u32 index, u32 forced, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    const u32 forced_byte = forced & 0xFFu;
    u32 state = 0u;
    u32 extra = 0u;
    if (forced_byte != 0u) {
        state = 4u;
        if (object != 0u) extra = func_088970D4(game, object + 0x20u);
    } else if (object != 0u) {
        if (call_virtual(game, object, 0x60u, {object}).v0 != 0u) state = 2u;
        extra = func_088970D4(game, object + 0x20u);
    }
    const s32 kind = s16_at(game, word(game, self + 0x10u) + index * 2u);
    const u32 record = word(game, self + 0x4Cu) + static_cast<u32>(kind) * 0x690u;
    const u32 drawn = func_0894D9D0(game, word(game, self + 0x54u), index, state, extra, record);
    if (u8_at(game, self + 0x18u) == 0u) return drawn;
    const u32 updated = func_088A24D0(game, word(game, self + 0x3Cu), index, first);
    if (second == 0u) return updated;
    frame.close();
    return func_088A258C(game, word(game, self + 0x3Cu), first, second);
}

// Fills out[0..3] (two shared pointers, owner, request) from the request {size, name}: allocates size bytes under
// owner into out[0..1] (func_08BE476C), and when name != 0 creates the named text record into out[2..3] (func_08BE449C).
GT_FUNCTION(0x08963814u, func_08963814, Void, (Game &game, u32 out, u32 owner, u32 request)) {
    constexpr u32 kControlVtable = 0x08CC2FA8u;
    Frame frame(game, 0x40u);
    const u32 size = word(game, request);
    const u32 name = word(game, request + 4u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 12u, 0u);
    if (size != 0u) {
        const u32 pool = func_089624EC(game, owner);
        func_08BE476C(game, frame.at(0x10u), pool, size, 0x80u);
        const u32 pointer = word(game, frame.at(0x10u));
        const u32 holder = word(game, frame.at(0x14u));
        put(game, out, pointer);
        if (holder != word(game, out + 4u)) {
            retain_block(game, holder);
            release_block(game, word(game, out + 4u));
            put(game, out + 4u, holder);
        }
        release_block(game, word(game, frame.at(0x14u)));
    }
    if (name == 0u) return;
    const u32 holder = func_089624F4(game, owner);
    const u32 owner_base = word(game, holder);
    if (owner_base == 0u) {
        put(game, frame.at(0x00u), 0u);
        put(game, frame.at(0x04u), 0u);
    } else {
        const u32 text = func_089625E0(game, owner_base, name, 0x80u);
        const u32 base = word(game, holder);
        const u32 weak = word(game, holder + 4u);
        retain_block(game, weak);
        put(game, frame.at(0x00u), text);
        retain_block(game, weak);
        retain_block(game, weak);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
        put(game, block + 4u, 1u);
        put(game, block, kControlVtable);
        put(game, block + 8u, 1u);
        put(game, block + 12u, text);
        put(game, block + 16u, base);
        put(game, block + 20u, weak);
        retain_block(game, weak);
        put(game, frame.at(0x04u), block);
        release_block(game, weak);
        if (word(game, frame.at(0x04u)) == 0u) func_0896264C(game, base, text);
        release_block(game, weak);
        func_08B8E380(game, frame.at(0x04u), text, text);
        release_block(game, weak);
    }
    const u32 record_base = word(game, holder);
    func_08BE449C(game, frame.at(0x08u), frame.at(0x00u), name, record_base == 0u ? 0u : record_base + 8u);
    release_block(game, word(game, frame.at(0x04u)));
    const u32 created_holder = word(game, frame.at(0x0Cu));
    put(game, out + 8u, word(game, frame.at(0x08u)));
    if (created_holder != word(game, out + 12u)) {
        retain_block(game, created_holder);
        release_block(game, word(game, out + 12u));
        put(game, out + 12u, created_holder);
    }
    release_block(game, word(game, frame.at(0x0Cu)));
}

} // namespace gt::game
