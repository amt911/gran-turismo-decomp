// Structured rewrites of functions from 089312B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089312B0 {

using namespace gt::game::structured;

// Looks up key (a1) through 0x089364AC twice (tag 0, then 0x26); on a found pair calls 0x08935B10(target, key, low, high) and returns its v0, else 0.
void func_08935B88(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 owner = call(rt, ctx, 0x089363FCu);
    call_full(rt, ctx, 0x089364ACu, {owner, key, 0u});
    u32 low = given(ctx);
    u32 high = given_high(ctx);
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        owner = call(rt, ctx, 0x089363FCu);
        call_full(rt, ctx, 0x089364ACu, {owner, key, 0x26u});
        low = given(ctx);
        high = given_high(ctx);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            give(ctx, 0u);
            return;
        }
    }
    call(rt, ctx, 0x08935B10u, {target, key, low, high});
}

} // namespace st_089312B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089312B0;

// Looks up the manager for the object (a0) via 0x089363FC and tail-calls 0x08937D90 with the manager's table at +0x1EC and the object.
GT_FUNCTION(0x089312B0u, func_089312B0, Word, (Game &game, u32 object)) {
    u32 table = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 manager = func_089363FC(game);
        table = word(game, manager + 0x1ECu);
    }
    return func_08937D90(game, table, object);
}

// Resolves a record for a0 (+0x40/+0x44 words) into a frame; stores four frame bytes into the out pointers a1..t0, v0 = signed byte at sp+0x2A.
GT_FUNCTION(0x08932B74u, func_08932B74, Word, (Game &game, u32 self, u32 out1, u32 out2, u32 out3, u32 out4)) {
    Frame frame(game, 0x50u);
    const u32 record = func_089363FC(game);
    func_08936584(game, record, out1, word(game, self + 0x40u), word(game, self + 0x44u), frame.at(0u));
    const u32 byte_2c = u8_at(game, frame.at(0x2Cu));
    const s32 byte_2a = s8_at(game, frame.at(0x2Au));
    const s32 byte_2b = s8_at(game, frame.at(0x2Bu));
    const u32 byte_24 = u8_at(game, frame.at(0x24u));
    put(game, out1, byte_2c);
    put(game, out2, static_cast<u32>(byte_2a));
    put(game, out3, static_cast<u32>(byte_2b));
    put(game, out4, byte_24);
    return static_cast<u32>(byte_2a);
}

// Tail-calls 0x08934E38 with the words at object +0xE8 and +0xEC and the original a1.
GT_FUNCTION(0x08934EC8u, func_08934EC8, Word, (Game &game, u32 object, u32 a1)) {
    return func_08934E38(game, word(game, object + 0xE8u), word(game, object + 0xECu), a1);
}

// Tail-calls 0x08934ED8 with the words at object +0xF8 and +0xFC and the original a1.
GT_FUNCTION(0x08934F68u, func_08934F68, Word, (Game &game, u32 object, u32 a1)) {
    return func_08934ED8(game, word(game, object + 0xF8u), word(game, object + 0xFCu), a1);
}

// Calls 0x0893273C(self, mask) for a count, then 0x08935D44(self, i, frame); returns the first i whose frame word +0x10 matches mask, else -1.
GT_FUNCTION(0x08935EC4u, func_08935EC4, Word, (Game &game, u32 self, u32 mask)) {
    Frame frame(game, 0x40u);
    const s32 count = static_cast<s32>(func_0893273C(game, self));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    for (s32 index = 0; index < count; ++index) {
        func_08935D44(game, self, static_cast<u32>(index), frame.at(0u));
        if ((mask & word(game, frame.at(0x10u))) != 0u) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// Fills a 0x30-byte frame with 0x08935D44(a0, a1) and calls 0x08937D90 with the manager's +0x1EC table and the frame's first word.
GT_FUNCTION(0x08936154u, func_08936154, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x30u);
    func_08935D44(game, a0, a1, frame.at(0u));
    const u32 manager = func_089363FC(game);
    return func_08937D90(game, word(game, manager + 0x1ECu), word(game, frame.at(0u)));
}

// Same as 0x08936154 but passes the frame word at +0xC to 0x08937D90.
GT_FUNCTION(0x08936238u, func_08936238, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x30u);
    func_08935D44(game, a0, a1, frame.at(0u));
    const u32 manager = func_089363FC(game);
    return func_08937D90(game, word(game, manager + 0x1ECu), word(game, frame.at(0xCu)));
}

// Scans the 9 entries at 0x08CDDE0C with strcmp; stores the first index matching key (a1) at self+8, else the last matching 0x08CA1F38, else 0.
GT_FUNCTION(0x08936944u, func_08936944, Void, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x30u);
    u32 candidate = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 9u; ++index) {
        const u32 entry = word(game, 0x08CDDE0Cu + index * 4u);
        if (gt_libc_strcmp(game, 0x08CA1F38u, entry) == 0u) candidate = index;
        if (gt_libc_strcmp(game, key, entry) == 0u) {
            put(game, self + 8u, index);
            return;
        }
    }
    put(game, self + 8u, candidate == 0xFFFFFFFFu ? 0u : candidate);
}

// Builds two text buffers on self+0xC, stores sizes at self+0x1EC/+0x1F0, returns the first size plus 0x08937CA0's answer.
GT_FUNCTION(0x08937460u, func_08937460, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x120u);
    const u32 first = static_cast<u32>(func_08B62344(game, 0xCu));
    func_08937B44(game, first);
    put(game, self + 0x1ECu, first);
    func_08B7BB6C(game, frame.at(0u), self + 0xCu);
    func_08B7B9AC(game, frame.at(0u), 0x08CA220Cu);
    const u32 first_size = func_08937BFC(game, word(game, self + 0x1ECu), frame.at(0u));
    func_08B7BB6C(game, frame.at(0u), self + 0xCu);
    func_08B7B9AC(game, frame.at(0u), word(game, 0x08CDDE0Cu + word(game, self + 8u) * 4u));
    const u32 second = static_cast<u32>(func_08B62344(game, 0xCu));
    func_08937B44(game, second);
    put(game, self + 0x1F0u, second);
    func_08B7B9AC(game, frame.at(0u), 0x08CA21D8u);
    const u32 third = func_089372C8(game, self, self + 0xCu, 0x08CA21D8u);
    const u32 scaled = func_08937AFC(game, 0x10u, third);
    const u32 answer = func_08937CA0(game, word(game, self + 0x1F0u), frame.at(0u), scaled, third);
    return first_size + answer;
}

} // namespace gt::game

GT_DECOMP(0x08935B88u, gt::game::st_089312B0::func_08935B88, gt::ReturnKind::Word);
