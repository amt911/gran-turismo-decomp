// Structured rewrites of functions from 08B42E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B42E74 {

using namespace gt::game::structured;

// Registers a request record on this: a virtual +0x98 check, a 0x08B3EBD0 lookup at this + 0x154, then a variable block on
// the stack filled with the arguments (a0 = this, a1-a3 = shorts, t0/t1, t2 = size or 0, t3 = byte, seventh = a7) is sent to
// 0x08B42A90 (negative seventh) or 0x08B411D4. Returns 1 on success, 0 when rejected.
void func_08B42E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 1))));
    const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 2))));
    const u32 third = static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 3))));
    const u32 fourth = argument(ctx, 4);
    const u32 fifth = argument(ctx, 5);
    const u32 payload = argument(ctx, 6);
    const u32 byte_arg = argument(ctx, 7) & 0xFFu;
    GuestVarFrame frame(ctx, 0x50u);
    const u32 seventh = word(rt, frame.at(0x50u));
    const u32 answer = call_virtual(rt, ctx, self, 0x98u, {self, first, second, third, fourth, fifth, payload, byte_arg});
    if (signed_of(answer) < 2) {
        give(ctx, 0u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08B3EBD0u, {self + 0x154u, second});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 size = payload == 0u ? 0x18u : word(rt, record) + 0x18u;
    const u32 block = frame.alloca_bytes(size, 0x1Eu, 4u);
    call(rt, ctx, guest::memset, {block, 0u, size});
    const u32 sign = seventh >> 31;
    const u32 flag = payload != 0u ? 1u : 0u;
    put(rt, block + 0x10u, fourth);
    put16(rt, block + 8u, first);
    put(rt, block + 0x14u, fifth);
    put16(rt, block + 0xAu, second);
    put16(rt, block + 0xCu, third);
    put8(rt, block + 0xEu, flag);
    put(rt, block + 4u, 0xFFFFFFFFu);
    put8(rt, block, sign);
    put8(rt, block + 0xFu, byte_arg);
    if (flag != 0u) call(rt, ctx, guest::memcpy, {block + 0x18u, payload, word(rt, record)});
    u32 status;
    if (sign != 0u) {
        status = call(rt, ctx, 0x08B42A90u, {self, 0x4E27u, block, size, 0u, 1u, 0u, 0u});
    } else {
        status = call(rt, ctx, 0x08B411D4u, {self, seventh, 0x4E27u, block, size, 1u});
    }
    give(ctx, status != 0u ? 1u : 0u);
}

} // namespace st_08B42E74
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B42E74;

// With a1 (short) below 0x20 and a2 (short) non-negative: asks the object's virtual +0xA0 and sends a 0xC-byte block on
// the stack (inverse of that answer, -1, a1, a2) to 0x08B42A90(this, 0x4E2B, block, 0xC, 1, 1, 0, 0). Else v0 = 0.
GT_FUNCTION(0x08B43370u, func_08B43370, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    const u32 small = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    const u32 length = static_cast<u32>(static_cast<s32>(static_cast<s16>(a2)));
    if (signed_of(small) < 0x20 && signed_of(length) >= 0) {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(8u), 0u);
        const u32 answer = call_virtual(game, self, 0xA0u, {self}).v0;
        put8(game, frame.at(0u), answer ^ 1u);
        put(game, frame.at(4u), 0xFFFFFFFFu);
        put16(game, frame.at(8u), small);
        put16(game, frame.at(0xAu), length);
        func_08B42A90(game, self, 0x4E2Bu, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
    }
}

// When t0 is 0xC, the record's half +8 (unsigned) is below 0x20 and its half +0xA is non-negative and self's entry at
// self + 0x948 + 2*half is zero: calls 0x08B40B48(self, half+8, half+0xA) and tail-calls 0x08B43370(self, the halves).
// Otherwise v0 = 0xC, 2*half or that entry.
GT_FUNCTION(0x08B434D0u, func_08B434D0, Void, (Game &game, u32 self, u32, u32, u32 record, u32 tag)) {
    Frame frame(game, 0x10u);
    if (tag != 0x0Cu) return;
    const u32 index = u16_at(game, record + 8u);
    const u32 doubled = index << 1;
    if (index >= 0x20u) return;
    const s32 length = s16_at(game, record + 0xAu);
    if (length < 0) return;
    const u32 entry = static_cast<u32>(s16_at(game, self + doubled + 0x948u));
    if (entry != 0u) return;
    func_08B40B48(game, self, index & 0xFFFFu, static_cast<u32>(length));
    frame.close();
    func_08B43370(game, self, static_cast<u32>(s16_at(game, record + 8u)), static_cast<u32>(s16_at(game, record + 0xAu)));
}

// With a1 (short) below 0x20 and the table half at self + 0x948 + 2*a1 equal to the virtual +0x90 answer: when the
// virtual +0xA0 answers nonzero calls 0x08B40B48 and 0x08B43370 and returns 1; else sends 0x08B429D0(self, 0xA, block, 0xC, 1).
// Otherwise returns 0. a0 = self.
GT_FUNCTION(0x08B44348u, func_08B44348, Word, (Game &game, u32 self, u32 a1)) {
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    Frame frame(game, 0x30u);
    if (signed_of(index) >= 0x20) {
        return 0u;
    }
    const u32 expected = static_cast<u32>(s16_at(game, self + (index << 1) + 0x948u));
    if (expected != call_virtual(game, self, 0x90u, {self}).v0) {
        return 0u;
    }
    const u32 available = call_virtual(game, self, 0xA0u, {self}).v0;
    if (available != 0u) {
        func_08B40B48(game, self, index, 0u);
        func_08B43370(game, self, index, static_cast<u32>(s16_at(game, self + (index << 1) + 0x948u)));
        return 1u;
    }
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), index);
    put(game, frame.at(4u), 0u);
    put16(game, frame.at(0xAu), 0u);
    const u32 answer = func_08B429D0(game, self, 0xAu, frame.at(0u), 0xCu, 1u);
    return answer;
}

// Looks up the record of the block at this + 0x8DC for word(request) (0x08B3F210) or request + 0x1A (0x08B3F144); a
// record whose word +8 differs from word(request) returns 0. With virtual +0xA0 nonzero and a record, the three words go
// into a 0x58-byte frame block (0x08B3F478/0x08B36018/0x08B3E7FC) sent to 0x08B42A90(this, 0x4E25, ...) and its half +0
// to 0x08B41F70. Then 0x08B402AC, 0x08B43A38 and 1.
GT_FUNCTION(0x08B44698u, func_08B44698, Word, (Game &game, u32 self, u32 request)) {
    Frame frame(game, 0x80u);
    const u32 block = self + 0x8DCu;
    u32 entry = func_08B3F210(game, block, word(game, request));
    if (entry == 0u) entry = func_08B3F144(game, block, request + 0x1Au);
    if (entry != 0u) {
        const u32 key = word(game, request);
        const u32 found = word(game, entry + 8u);
        if (found != key) {
            return 0u;
        }
    }
    const bool ready = call_virtual(game, self, 0xA0u, {self}).v0 != 0u;
    if (ready) {
        if (entry != 0u) {
            func_08B3F478(game, frame.at(8u));
            gt_libc_memset(game, frame.at(0u), 0u, 0x58u);
            func_08B3E7FC(game, frame.at(8u), entry);
            func_08B42A90(game, self, 0x4E25u, frame.at(0u), 0x58u, 0u, 1u, 0u, 0u);
            func_08B41F70(game, self, u16_at(game, entry));
        }
    } else if (entry != 0u) {
        func_08B41F70(game, self, u16_at(game, entry));
    }
    func_08B402AC(game, self);
    func_08B43A38(game, self);
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x08B42E74u, gt::game::st_08B42E74::func_08B42E74, gt::ReturnKind::Word);
