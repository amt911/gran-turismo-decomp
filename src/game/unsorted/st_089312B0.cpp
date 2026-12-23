// Structured rewrites of functions from 089312B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089312B0 {

using namespace gt::game::structured;

// Looks up the manager for the object (a0) via 0x089363FC and tail-calls 0x08937D90 with the manager's table at +0x1EC and the object.
void func_089312B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 table = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 manager = call(rt, ctx, 0x089363FCu, {object});
        table = word(rt, manager + 0x1ECu);
    }
    tail_call(ctx, 0x08937D90u, {table, object});
}

// Resolves a record for a0 (+0x40/+0x44 words) into a frame; stores four frame bytes into the out pointers a1..t0, v0 = signed byte at sp+0x2A.
void func_08932B74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out1 = argument(ctx, 1);
    const u32 out2 = argument(ctx, 2);
    const u32 out3 = argument(ctx, 3);
    const u32 out4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 record = call(rt, ctx, 0x089363FCu, {self});
    call(rt, ctx, 0x08936584u, {record, out1, word(rt, self + 0x40u), word(rt, self + 0x44u), frame.at(0u)});
    const u32 byte_2c = u8_at(rt, frame.at(0x2Cu));
    const s32 byte_2a = s8_at(rt, frame.at(0x2Au));
    const s32 byte_2b = s8_at(rt, frame.at(0x2Bu));
    const u32 byte_24 = u8_at(rt, frame.at(0x24u));
    put(rt, out1, byte_2c);
    put(rt, out2, static_cast<u32>(byte_2a));
    put(rt, out3, static_cast<u32>(byte_2b));
    put(rt, out4, byte_24);
    give(ctx, static_cast<u32>(byte_2a));
}

// Looks up the 64-bit id at self (a0); returns 1 when it is not (-1,-1), found, kind (a1) is 20 and record words +0xB8/+0xBC are -1, else 0.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const u32 manager = call(rt, ctx, 0x089363FCu, {self});
    call(rt, ctx, 0x08936584u, {manager, kind, word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 id_low = word(rt, frame.at(0u));
    const u32 id_high = word(rt, frame.at(4u));
    if (id_low == 0xFFFFFFFFu && id_high == id_low) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {owner, kind, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner2 = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {owner2, kind, id_low, id_high, frame.at(0x20u)});
    if (kind != 20u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u);
}

// Tail-calls 0x08934E38 with the words at object +0xE8 and +0xEC and the original a1.
void func_08934EC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, 0x08934E38u, {word(rt, object + 0xE8u), word(rt, object + 0xECu), argument(ctx, 1)});
}

// Tail-calls 0x08934ED8 with the words at object +0xF8 and +0xFC and the original a1.
void func_08934F68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, 0x08934ED8u, {word(rt, object + 0xF8u), word(rt, object + 0xFCu), argument(ctx, 1)});
}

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

// Calls 0x0893273C(self, mask) for a count, then 0x08935D44(self, i, frame); returns the first i whose frame word +0x10 matches mask, else -1.
void func_08935EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mask = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x0893273Cu));
    if (count <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    for (s32 index = 0; index < count; ++index) {
        call(rt, ctx, 0x08935D44u, {self, static_cast<u32>(index), frame.at(0u)});
        if ((mask & word(rt, frame.at(0x10u))) != 0u) {
            give(ctx, static_cast<u32>(index));
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Fills a 0x30-byte frame with 0x08935D44(a0, a1) and calls 0x08937D90 with the manager's +0x1EC table and the frame's first word.
void func_08936154(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08935D44u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u)});
    const u32 manager = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08937D90u, {word(rt, manager + 0x1ECu), word(rt, frame.at(0u))});
}

// Same as 0x08936154 but passes the frame word at +0xC to 0x08937D90.
void func_08936238(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08935D44u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u)});
    const u32 manager = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08937D90u, {word(rt, manager + 0x1ECu), word(rt, frame.at(0xCu))});
}

// Scans the 9 entries at 0x08CDDE0C with strcmp; stores the first index matching key (a1) at self+8, else the last matching 0x08CA1F38, else 0.
void func_08936944(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 candidate = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 9u; ++index) {
        const u32 entry = word(rt, 0x08CDDE0Cu + index * 4u);
        if (call(rt, ctx, 0x08B35FD8u, {0x08CA1F38u, entry}) == 0u) candidate = index;
        if (call(rt, ctx, 0x08B35FD8u, {key, entry}) == 0u) {
            put(rt, self + 8u, index);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
    put(rt, self + 8u, candidate == 0xFFFFFFFFu ? 0u : candidate);
}

// Builds two text buffers on self+0xC, stores sizes at self+0x1EC/+0x1F0, returns the first size plus 0x08937CA0's answer.
void func_08937460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    const u32 first = call(rt, ctx, 0x08B62344u, {0xCu});
    call(rt, ctx, 0x08937B44u, {first});
    put(rt, self + 0x1ECu, first);
    call(rt, ctx, 0x08B7BB6Cu, {frame.at(0u), self + 0xCu});
    call(rt, ctx, 0x08B7B9ACu, {frame.at(0u), 0x08CA220Cu});
    const u32 first_size = call(rt, ctx, 0x08937BFCu, {word(rt, self + 0x1ECu), frame.at(0u)});
    call(rt, ctx, 0x08B7BB6Cu, {frame.at(0u), self + 0xCu});
    call(rt, ctx, 0x08B7B9ACu, {frame.at(0u), word(rt, 0x08CDDE0Cu + word(rt, self + 8u) * 4u)});
    const u32 second = call(rt, ctx, 0x08B62344u, {0xCu});
    call(rt, ctx, 0x08937B44u, {second});
    put(rt, self + 0x1F0u, second);
    call(rt, ctx, 0x08B7B9ACu, {frame.at(0u), 0x08CA21D8u});
    const u32 third = call(rt, ctx, 0x089372C8u, {self, self + 0xCu, 0x08CA21D8u});
    const u32 scaled = call(rt, ctx, 0x08937AFCu, {0x10u, third});
    const u32 answer = call(rt, ctx, 0x08937CA0u, {word(rt, self + 0x1F0u), frame.at(0u), scaled, third});
    give(ctx, first_size + answer);
}

} // namespace st_089312B0
} // namespace gt::game

GT_DECOMP(0x089312B0u, gt::game::st_089312B0::func_089312B0, gt::ReturnKind::Word);
GT_DECOMP(0x08932B74u, gt::game::st_089312B0::func_08932B74, gt::ReturnKind::Word);
GT_DECOMP(0x089343A8u, gt::game::st_089312B0::func_089343A8, gt::ReturnKind::Word);
GT_DECOMP(0x08934EC8u, gt::game::st_089312B0::func_08934EC8, gt::ReturnKind::Word);
GT_DECOMP(0x08934F68u, gt::game::st_089312B0::func_08934F68, gt::ReturnKind::Word);
GT_DECOMP(0x08935B88u, gt::game::st_089312B0::func_08935B88, gt::ReturnKind::Word);
GT_DECOMP(0x08935EC4u, gt::game::st_089312B0::func_08935EC4, gt::ReturnKind::Word);
GT_DECOMP(0x08936154u, gt::game::st_089312B0::func_08936154, gt::ReturnKind::Word);
GT_DECOMP(0x08936238u, gt::game::st_089312B0::func_08936238, gt::ReturnKind::Word);
GT_DECOMP(0x08936944u, gt::game::st_089312B0::func_08936944, gt::ReturnKind::Word);
GT_DECOMP(0x08937460u, gt::game::st_089312B0::func_08937460, gt::ReturnKind::Word);
