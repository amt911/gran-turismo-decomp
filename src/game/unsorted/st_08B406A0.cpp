// Structured rewrites of functions from 08B406A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B406A0 {

using namespace gt::game::structured;

// With the object at self+0xB0 and a negative state at self+0xC0, clears byte +0xB8 and asks the object's virtual +0x44 for
// a new state: a non-negative one is stored at +0xC0 (bytes +0xBA and +0xB6 cleared, v0 = 1), a negative one sets +0xB8
// (v0 = 0). v0 = 0 when there is no object or the state is not negative.
void func_08B406A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 accepted = 0u;
    const u32 object = word(rt, self + 0xB0u);
    if (object != 0u && s32_at(rt, self + 0xC0u) < 0) {
        put8(rt, self + 0xB8u, 0u);
        const s32 state = signed_of(call_virtual(rt, ctx, object, 0x44u, {object}));
        if (state < 0) {
            put8(rt, self + 0xB8u, 1u);
        } else {
            accepted = 1u;
            put(rt, self + 0xC0u, static_cast<u32>(state));
            put8(rt, self + 0xBAu, 0u);
            put8(rt, self + 0xB6u, 0u);
        }
    }
    give(ctx, accepted);
}

// Looks `key` (a1) up in the table at self+0x154 under the lock at self+0x12C and returns the answer sign-extended from 16 bits.
void func_08B407B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 lock = self + 0x12Cu;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 found = call(rt, ctx, 0x08B3ED84u, {self + 0x154u, key});
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>(found))));
}

// Dispatch step: with t0 (mode) >= 4 and a handler at a0+0x24, tail-calls it with fields of the record at a3; otherwise
// returns v0 = a3.
void func_08B40BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    give(ctx, record);
    if (mode < 4u) return;
    const u32 handler = word(rt, self + 0x24u);
    if (handler == 0u) return;
    const u32 second = word(rt, self + 0x28u);
    const u32 pair = record + 0x10u;
    const u32 high_half = u16_at(rt, pair + 2u);
    const u32 first = word(rt, record + 0xCu);
    const u32 low_half = u16_at(rt, record + 0x10u);
    tail_call(ctx, handler, {first, low_half, record + 0x14u, high_half, second});
}

// With t0 (mode) == 12, looks up the halfword at record+0xA in self+0x8DC; when an object comes back, marks its byte +4,
// calls 0x08B402AC on self and tail-calls the word at self+0x14 (a0 = that halfword, a1 = word(self+0x18)) when set.
// Otherwise returns v0 = 12 (the 0x08B3EE8C result when it ran and found nothing).
void func_08B40D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0xCu);
    if (mode != 0xCu) return;
    const u32 object = call(rt, ctx, 0x08B3EE8Cu, {self + 0x8DCu, u16_at(rt, record + 0xAu)});
    if (object == 0u) return;
    put8(rt, object + 4u, 1u);
    call(rt, ctx, 0x08B402ACu, {self});
    const u32 target = word(rt, self + 0x14u);
    if (target == 0u) return;
    tail_call(ctx, target, {u16_at(rt, record + 0xAu), word(rt, self + 0x18u)});
}

// With t0 (mode) == 0xC, searches the table at object+0x454 for the record's halfword +8 (clearing the frame flag byte +0xA
// when the found entry's +0x16 halfword is nonzero), then calls 0x08B3F098(object+0x8DC, a1, t2, t3) and, when it answers
// nonzero, passes that to 0x08B40950(object, answer, 0x2715, frame, 0xC, 1). Returns 0xC for any other mode and the
// 0x08B3F098 result (v0 = 0) when it is zero.
void func_08B4173C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    const u32 selector = argument(ctx, 6);
    const u32 replacement = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    if (mode != 0xCu) {
        give(ctx, 0xCu);
        return;
    }
    const u32 table = object + 0x454u;
    const u32 key = static_cast<u32>(s16_at(rt, record + 8u));
    const u32 count = word(rt, table + 0x480u);
    put(rt, frame.at(8u), 0u);
    put8(rt, frame.at(0xAu), 1u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put16(rt, frame.at(8u), key);
    if (count != 0u) {
        for (u32 index = 0u; index != count; ++index) {
            if (u8_at(rt, table + 0x400u + index) == 0u) continue;
            if (word(rt, table + 0x200u + index * 4u) != key) continue;
            const u32 slot = word(rt, table + index * 4u);
            if (slot == 0u) break;
            const u32 entry = word(rt, slot);
            if (entry == 0u) break;
            if (s16_at(rt, entry + 0x16u) != 0) put8(rt, frame.at(0xAu), 0u);
            break;
        }
    }
    const u32 found = call(rt, ctx, 0x08B3F098u, {object + 0x8DCu, arg_a1, selector, replacement});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B40950u, {object, found, 0x2715u, frame.at(0u), 0xCu, 1u});
}

// Calls 0x08B41AF4(self, -1), clears byte +0xB9 of self and returns 1.
void func_08B420D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B41AF4u, {self, 0xFFFFFFFFu});
    put8(rt, self + 0xB9u, 0u);
    give(ctx, 1u);
}

// Sets the vtable at self to 0x08CDA9A0, runs the three teardown steps (0x08B404C8(self), 0x08B28DC4(self+0x12C),
// 0x08B2C3BC(self+0xCC), 0x08B08420(self)) and tail-calls 0x08B64654(self).
void func_08B42310(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA9A0u);
        call(rt, ctx, 0x08B404C8u, {self});
        call(rt, ctx, 0x08B28DC4u, {self + 0x12Cu});
        call(rt, ctx, 0x08B2C3BCu, {self + 0xCCu});
        call(rt, ctx, 0x08B08420u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Fills a 0x30-byte frame block with 0x08B3FF44 (a2 masked to 16 bits) and passes it to the virtual +0x34 of self.
void func_08B425D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B3FF44u, {frame.at(0u), arg_a1, arg_a2 & 0xFFFFu});
    call_virtual(rt, ctx, self, 0x34u, {self, frame.at(0u)});
}

// Manager dispatch: the virtual +0xA4 (self, a1, a2, a3) answering zero stops (v0 = 0); otherwise the virtual +0xA0, and
// either the +0xB0 object's virtual +0x98 and 0x08B429D0 (when t0 is set and the byte at a2 is nonzero), or a walk of the
// list 0x08B3F360 walks that calls 0x08B40950 for each entry matching t2/t3, the virtual +0x90 type and the byte +5
// test, counting in the frame words +0 and +4. v0 = 0 when the +4 count is set, else 1 when the +0 count is set, else 0/1
// from t2|t3.
void func_08B42A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    const u32 arg_a3 = argument(ctx, 3);
    const u32 flag_t0 = argument(ctx, 4) & 0xFFu;
    const u32 flag_t1 = argument(ctx, 5) & 0xFFu;
    const u32 id_t2 = argument(ctx, 6);
    const u32 id_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    const u32 first = call_virtual(rt, ctx, self, 0xA4u, {self, arg_a1, arg_a2, arg_a3});
    if (first == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 target_byte = u8_at(rt, arg_a2);
    const u32 second = call_virtual(rt, ctx, self, 0xA0u, {self, arg_a1, arg_a2, arg_a3});
    if (second == 0u && target_byte != 0u) {
        if (flag_t0 != 0u) {
            const u32 holder = word(rt, self + 0xB0u);
            call_virtual(rt, ctx, holder, 0x98u, {holder, arg_a1, arg_a2, arg_a3});
        }
        const u32 answer = call(rt, ctx, 0x08B429D0u, {self, arg_a1, arg_a2, arg_a3, 1u});
        give(ctx, answer);
        return;
    }
    if (second != 0u) put8(rt, arg_a2, 0u);
    put(rt, frame.at(8u), self + 0x12Cu);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), 0u);
    const u32 wanted_type = call_virtual(rt, ctx, self, 0x90u, {self});
    call(rt, ctx, guest::heap_lock, {frame.at(8u)});
    u32 node = call(rt, ctx, 0x08B3F360u, {self + 0x8DCu});
    u32 other = 0u;
    u32 matched = 0u;
    while (node != 0u) {
        const u32 entry = word(rt, node);
        bool skip = false;
        if (word(rt, entry + 0x38u) == id_t2 && word(rt, entry + 0x3Cu) == id_t3) skip = true;
        if (!skip && wanted_type == (word(rt, entry) & 0xFFFFu)) {
            if (flag_t0 != 0u) {
                const u32 holder = word(rt, self + 0xB0u);
                call_virtual(rt, ctx, holder, 0x98u, {holder, arg_a1, arg_a2, arg_a3});
                ++other;
                put(rt, frame.at(0u), other);
            }
            skip = true;
        }
        if (!skip) {
            bool call_entry = false;
            if (word(rt, self + 0x944u) != 0u || word(rt, entry + 0x28u) == 4u) {
                if (u8_at(rt, entry + 5u) != 0u) {
                    call_entry = true;
                } else {
                    call_entry = !(arg_a1 == 0x4E27u || arg_a1 == 0x4E28u || arg_a1 == 0x4E29u ||
                                   arg_a1 == 0x2715u || arg_a1 == 0x4E2Au || arg_a1 == 6u || arg_a1 == 7u);
                }
            }
            if (call_entry) {
                if (call(rt, ctx, 0x08B40950u, {self, entry, arg_a1, arg_a2, arg_a3, flag_t1}) != 0u) {
                    ++other;
                    put(rt, frame.at(0u), other);
                } else {
                    ++matched;
                    put(rt, frame.at(4u), matched);
                }
            }
        }
        node = word(rt, node + 8u);
    }
    call(rt, ctx, guest::heap_unlock, {frame.at(8u)});
    if (matched != 0u) {
        give(ctx, 0u);
        return;
    }
    if (other != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, (id_t2 | id_t3) == 0u ? 0u : 1u);
}

} // namespace st_08B406A0
} // namespace gt::game

GT_DECOMP(0x08B406A0u, gt::game::st_08B406A0::func_08B406A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B407B0u, gt::game::st_08B406A0::func_08B407B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B40BA8u, gt::game::st_08B406A0::func_08B40BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B40D54u, gt::game::st_08B406A0::func_08B40D54, gt::ReturnKind::Word);
GT_DECOMP(0x08B4173Cu, gt::game::st_08B406A0::func_08B4173C, gt::ReturnKind::Word);
GT_DECOMP(0x08B420D0u, gt::game::st_08B406A0::func_08B420D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B42310u, gt::game::st_08B406A0::func_08B42310, gt::ReturnKind::Word);
GT_DECOMP(0x08B425D8u, gt::game::st_08B406A0::func_08B425D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B42A90u, gt::game::st_08B406A0::func_08B42A90, gt::ReturnKind::Word);
