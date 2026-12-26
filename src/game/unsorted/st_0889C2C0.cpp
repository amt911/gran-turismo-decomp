// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 0xBA0-byte object into the shared pointer at out, from host, block_a, block_b, a flag byte and user, then
// creates its named sub-objects (kinds 4/5, 6/7, 10 and, if host's virtual +0xFC says so, 3).
// When the control block cannot be allocated, the new object is destroyed first.
GT_FUNCTION(0x0889C2C0u, func_0889C2C0, Void, (Game &game, u32 out, u32 host, u32 block_a, u32 block_b, u32 a4, u32 user)) {
    const u32 flag = a4 & 0xFFu;
    Frame frame(game, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xBA0u));
    func_08BACF7C(game, object, block_a, block_b);
    put(game, out, object);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control + 4u, 1u);
    put(game, control, 0x08CC23B8u);
    put(game, control + 8u, 1u);
    put(game, control + 0xCu, object);
    put(game, out + 4u, control);
    if (control == 0u && object != 0u) {
        const u32 entry = word(game, object + 0x68u);
        if (entry != 0u) {
            const u32 owner = word(game, object + 0x20u);
            if (owner != 0u) {
                const u32 other = word(game, owner + 8u);
                if (other != 0u && word(game, entry + 0x48u) == word(game, other + 0x48u)) put(game, entry + 0x48u, 0u);
            }
        }
        for (const u32 offset : {0xB74u, 0xB68u, 0xB58u, 0xB4Cu, 0xB40u, 0xB30u, 0xB20u}) {
            put(game, object + offset, 0x08CC1730u);
            func_08AF20E8(game, object + offset);
        }
        put(game, object + 0xB14u, 0x08CC22B0u);
        func_08AF86DC(game, object + 0xB14u);
        put(game, object + 0xB0Cu, 0x08CC2288u);
        func_08AF86DC(game, object + 0xB0Cu);
        func_08BAC238(game, word(game, object + 0x8E0u), word(game, object + 0x8E4u));
        const u32 memory = word(game, object + 0x8E0u);
        if (memory != 0u) gt_libc_free(game, memory);
        func_08909D98(game, object + 0x60u);
        release_block(game, word(game, object + 0x5Cu));
        for (u32 entry_offset = 0x48u; entry_offset >= 0x38u; entry_offset -= 0x10u) {
            func_08909D98(game, object + entry_offset);
        }
        func_08909D98(game, object + 0x28u);
        for (const u32 offset : {0x24u, 0x1Cu, 0x14u, 0xCu, 4u}) release_block(game, word(game, object + offset));
        func_08B64654(game, object);
    }
    func_08B8E380(game, out + 4u, object, object);

    const u32 name_owner = call_virtual(game, host, 0x104u, {host}).v0;
    func_088A0DD4(game, flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u);
    u32 made = word(game, out);
    u32 block = word(game, out + 4u);
    put(game, frame.at(0x1Cu), made);
    put(game, frame.at(0x20u), block);
    retain_block(game, block);
    func_0890A188(game, made + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu));
    release_block(game, word(game, frame.at(0x20u)));

    func_088A0DD4(game, flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u);
    made = word(game, out);
    block = word(game, out + 4u);
    put(game, frame.at(0x14u), made);
    put(game, frame.at(0x18u), block);
    retain_block(game, block);
    func_0890A78C(game, made + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u));
    release_block(game, word(game, frame.at(0x18u)));

    func_088A0DD4(game, 0xAu, 0u, name_owner, buffer, 0x20u);
    const u32 target = word(game, out) + 0x58u;
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    func_08BAC9EC(game, target, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu));
    release_block(game, word(game, frame.at(0x10u)));

    if (call_virtual(game, host, 0xFCu, {host}).v0 == 0u) return;
    func_088A0DD4(game, 3u, 0u, name_owner, buffer, 0x20u);
    made = word(game, out);
    block = word(game, out + 4u);
    put(game, frame.at(8u), block);
    put(game, frame.at(4u), made);
    retain_block(game, block);
    func_0890A78C(game, made + 0x60u, block_b, buffer, 0u, user, frame.at(4u));
    release_block(game, word(game, frame.at(8u)));
}

} // namespace gt::game
