// Structured rewrites of functions from 088DCFD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DCFD0 {

using namespace gt::game::structured;

// Runs a request: while 0x088DC8C0 knows its id in the object, calls the handler at request+0x24 outside the lock and clears the
// request. If the id is then gone, records the answer of 0x088D9C24 in the holder, else finishes through 0x088E7F1C / 0x088E8688.
void func_088DCFD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 0);
    u32 lock = 0u, holder = 0u;
    bool still_known = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 object = word(rt, request + 0x28u);
        const u32 id = word(rt, request + 0x20u);
        holder = word(rt, request + 0x1Cu);
        lock = object + 0xC8u;
        call(rt, ctx, guest::heap_lock, {lock});
        if (call(rt, ctx, 0x088DC8C0u, {object, id}) != 0u) {
            call(rt, ctx, guest::heap_unlock, {lock});
            call_pointer(rt, ctx, word(rt, request + 0x24u), {id, request});
            call(rt, ctx, guest::heap_lock, {lock});
            put(rt, request + 0x20u, 0xFFFFFFFFu);
            put(rt, request + 0x30u, 0xFFFFFFFFu);
            put(rt, request + 0x34u, 0xFFFFFFFFu);
            put8(rt, request + 0x2Cu, 0u);
            still_known = call(rt, ctx, 0x088DC8C0u, {object, id}) != 0u;
            if (still_known) {
                call(rt, ctx, guest::heap_unlock, {lock});
                call(rt, ctx, 0x088E7F1Cu, {holder});
            } else {
                put(rt, holder + 0x2C8u, 3u);
                // a1 is not set again: it is what the lookup left.
                const GuestResult answer = call_full(
                    rt, ctx, 0x088D9C24u, {object, argument(ctx, 1), word(rt, object + 0x90u), word(rt, object + 0x94u)});
                put(rt, holder + 0x2D0u, answer.v0);
                put(rt, holder + 0x2D4u, answer.v1);
                put8(rt, holder + 0x2B4u, 0u);
            }
        }
    }
    if (still_known) {
        tail_call(ctx, 0x088E8688u, {holder});
        return;
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Why the session in the object cannot go on: 0 none (or flag +0xF set / no entry), 1 not ready, 2 the three packet timeout
// values are below the entry's minima, 3 too few players.
void func_088DDA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, word(rt, self + 0x130u) + 0xFu) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x088E4AA8u, {word(rt, self + 0x640u)}) == 0u ||
        call(rt, ctx, 0x088E4A30u, {word(rt, self + 0x640u)}) != 0u) {
        give(ctx, 1u);
        return;
    }
    if (call(rt, ctx, 0x088DA0BCu, {self}) != 0u && call(rt, ctx, guest::race_type, {self + 4u}) == 0u) {
        const s32 required = signed_of(u8_at(rt, word(rt, self + 0x130u) + 0x12u));
        if (signed_of(call(rt, ctx, 0x088E6F94u, {word(rt, self + 0x640u), 0xFFFFFFFFu})) < required - 1) {
            give(ctx, 3u);
            return;
        }
        if (u8_at(rt, self + 0x5C0u) == 0u &&
            signed_of(call(rt, ctx, 0x088E6F94u, {word(rt, self + 0x640u), 0xFFFFFFFFu})) < 2) {
            give(ctx, 1u);
            return;
        }
    }
    const s32 index = signed_of(call(rt, ctx, 0x088DD984u, {self, 0u}));
    if (index < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = word(rt, self + 0x644u) + static_cast<u32>(index) * 208u;
    call(rt, ctx, guest::packet_timeouts, {self + 4u, frame.at(0u), frame.at(2u), frame.at(4u)});
    if (signed_of(u16_at(rt, frame.at(0u))) < s32_at(rt, entry) ||
        signed_of(u16_at(rt, frame.at(2u))) < s32_at(rt, entry + 8u) ||
        signed_of(u16_at(rt, frame.at(4u))) < s32_at(rt, entry + 0x10u)) {
        give(ctx, 2u);
        return;
    }
    give(ctx, 0u);
}

// Waits until the halfword at +4 of the block at device+0x130 reaches the limit (a1): returns 1 then, 0 when the device goes
// online without byte +0x5BC or after 0x4651 polls.
void func_088DEC58(Runtime &rt, AllegrexContext &ctx) {
    const u32 device = argument(ctx, 0);
    const s32 limit = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    if (!(signed_of(u16_at(rt, word(rt, device + 0x130u) + 4u)) < limit)) {
        give(ctx, 1u);
        return;
    }
    for (u32 polls = 1u;; ++polls) {
        if (call(rt, ctx, guest::online_on, {device + 4u}) != 0u && u8_at(rt, device + 0x5BCu) == 0u) {
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08B2E2B8u, {0x1388u});
        if (!(signed_of(u16_at(rt, word(rt, device + 0x130u) + 4u)) < limit)) {
            give(ctx, 1u);
            return;
        }
        if (polls == 0x4651u) {
            give(ctx, 0u);
            return;
        }
    }
}

// Steps every 0x2F8-byte slot of the object: accepted slots advance by their state (+0x2C8: 1 starts, 3 and others step),
// rejected ones may get an answer recorded while the object is online. Ends in 0x088DD8E0(object).
void func_088DEF1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x30u);
        const bool waiting = call(rt, ctx, guest::online_on, {object + 4u}) != 0u && u8_at(rt, object + 0x5BCu) == 0u;
        for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
            const u32 number = static_cast<u32>(index);
            const u32 slot = word(rt, object + 0xC0u) + number * 0x2F8u;
            const u32 field_90 = word(rt, object + 0x90u);
            const u32 field_94 = word(rt, object + 0x94u);
            const bool unused = word(rt, slot + 0x1Cu) < 1u;
            if (call(rt, ctx, 0x088E88C4u, {slot, argument(ctx, 1), field_90, field_94}) != 0u) {
                const u32 state = word(rt, slot + 0x2C8u);
                if (state == 1u) {
                    if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) == 0u) continue;
                    const u32 listener = word(rt, object + 0x5CCu);
                    if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, number});
                    const bool accepted = call(rt, ctx, 0x088E85E8u, {slot}) != 0u;
                    u32 handler = word(rt, object + 0x148u);
                    if (accepted) {
                        call_virtual(rt, ctx, handler, 0x38u, {handler, number});
                        handler = word(rt, object + 0x148u);
                    }
                    call_virtual(rt, ctx, handler, 0x28u, {handler, number});
                    const u32 observer = word(rt, object + 0x14Cu);
                    call_virtual(rt, ctx, observer, 0xCu, {observer, number});
                    call(rt, ctx, 0x088E82ACu, {slot});
                    call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
                } else if (state == 3u) {
                    if (call(rt, ctx, 0x088DEDE0u, {object, number, unused ? 1u : 0u}) == 0u) continue;
                } else {
                    if (call(rt, ctx, 0x088DE3F0u, {object, number}) == 0u) continue;
                }
                put(rt, slot + 0x2D0u, 0u);
                put(rt, slot + 0x2D4u, 0u);
                put8(rt, slot + 0x2B4u, 1u);
            } else if (waiting && call(rt, ctx, 0x088D9E58u, {object}) == 0u && word(rt, slot + 4u) != 3u) {
                call(rt, ctx, guest::heap_lock, {object + 0xC8u});
                if (u8_at(rt, slot + 0x2B4u) != 0u) {
                    put(rt, slot + 0x2C8u, 3u);
                    const GuestResult answer = call_full(
                        rt, ctx, 0x088D9C24u, {object, argument(ctx, 1), word(rt, object + 0x90u), word(rt, object + 0x94u)});
                    put(rt, slot + 0x2D0u, answer.v0);
                    put(rt, slot + 0x2D4u, answer.v1);
                    put8(rt, slot + 0x2B4u, 0u);
                }
                call(rt, ctx, guest::heap_unlock, {object + 0xC8u});
            }
        }
    }
    give(ctx, 0u);  // the failed `index < count` test
    tail_call(ctx, 0x088DD8E0u, {object});
}

// Returns 1 when the object's slots in state 1 with byte +0x10 set number at least the halfword +0xA of the block at +0x130,
// after several readiness checks; 0 otherwise.
void func_088DF3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x088D9E58u, {object}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x088DA160u, {object})) <= 0) {
        give(ctx, 0u);
        return;
    }
    u32 settings = word(rt, object + 0x130u);
    const u32 needed = u16_at(rt, settings + 0xAu);
    if (u16_at(rt, settings + 4u) < needed) {
        give(ctx, 0u);
        return;
    }
    const u32 session = word(rt, object + 0x640u);
    if (session != 0u) {
        if (call(rt, ctx, 0x088E4AA8u, {session}) == 0u) {
            give(ctx, 0u);
            return;
        }
        if (call(rt, ctx, 0x088E50F4u, {word(rt, object + 0x640u)}) == 0u &&
            u8_at(rt, word(rt, object + 0x130u) + 1u) == 3u) {
            give(ctx, 0u);
            return;
        }
        const u32 check = u8_at(rt, object + 0x5BDu) != 0u ? 0x088E4A80u : 0x088E4A58u;
        if (call(rt, ctx, check, {word(rt, object + 0x640u)}) == 0u) {
            give(ctx, 0u);
            return;
        }
        settings = word(rt, object + 0x130u);
    }
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {object}));
    s32 ready = 0;
    for (s32 index = 0; index < count; ++index) {
        const u32 slot = word(rt, object + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        if (word(rt, slot + 4u) == 1u && u8_at(rt, slot + 0x10u) != 0u) ++ready;
    }
    give(ctx, ready < signed_of(u16_at(rt, settings + 0xAu)) ? 0u : 1u);
}

// Task body for record {index, session}: waits for the slot's byte +0x11 to clear and for the queue at session+0xF0, then
// notifies, records the answer of 0x088D9C24 in the slot and unlocks the queue. Gives up when 0x08B1A844 answers nonzero.
void func_088DF4F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    u32 queue = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 index = word(rt, record);
        const u32 session = word(rt, record + 4u);
        const u32 slot = word(rt, session + 0xC0u) + index * 760u;
        queue = session + 0xF0u;
        while (u8_at(rt, slot + 0x11u) != 0u) {
            if (call(rt, ctx, 0x08B1A844u) != 0u) return;
            call(rt, ctx, 0x08B2E2B8u, {0x1F4u});
        }
        while (call(rt, ctx, 0x08B3453Cu, {queue}) == 0u) {
            if (call(rt, ctx, 0x08B1A844u, {argument(ctx, 0), index}) != 0u) return;
            call(rt, ctx, 0x08B2E2B8u, {0x1F4u});
        }
        const u32 handler = word(rt, session + 0x148u);
        const u32 lock = session + 0xC8u;
        call_virtual(rt, ctx, handler, 0x2Cu, {handler, index});
        call(rt, ctx, guest::heap_lock, {lock});
        put(rt, slot + 0x2C8u, 3u);
        // a1 is not set again: it is what the lock left.
        const GuestResult answer = call_full(
            rt, ctx, 0x088D9C24u, {session, argument(ctx, 1), word(rt, session + 0x90u), word(rt, session + 0x94u)});
        put(rt, slot + 0x2D0u, answer.v0);
        put(rt, slot + 0x2D4u, answer.v1);
        put8(rt, slot + 0x2B4u, 0u);
        call(rt, ctx, guest::heap_unlock, {lock});
        const u32 observer = word(rt, session + 0x14Cu);
        if (observer != 0u) call(rt, ctx, 0x088F8A20u, {observer, index});
    }
    tail_call(ctx, guest::heap_unlock, {queue});
}

// Joins with key (a1) and a flag byte (a2): returns 0 if 0x088DC1F0 or 0x088E44BC refuses, else notifies the handler at +0x148
// and ends with 0x088DC32C(object, flag, 0).
void func_088DFA68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x088DC1F0u, {object, key}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put8(rt, word(rt, object + 0x130u), 0xFFu);
    if (call(rt, ctx, 0x088E44BCu, {word(rt, object + 0x640u), key}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 made = call(rt, ctx, 0x088E4924u, {word(rt, object + 0x640u)});
    call(rt, ctx, 0x088D5108u, {object + 4u, made});
    call(rt, ctx, 0x088DF790u, {object});
    const u32 handler = word(rt, object + 0x148u);
    if (handler != 0u) {
        s32 number = -1;
        if (key != 0u) {
            number = s32_at(rt, key + 0x7Cu);
            if (number <= 0) number = -1;
        }
        const u32 produced = call_virtual(rt, ctx, handler, 0x10u, {handler});
        call(rt, ctx, 0x088E43D0u, {word(rt, object + 0x640u), produced, static_cast<u32>(number)});
        const u32 current = word(rt, object + 0x148u);
        call_virtual(rt, ctx, current, 0xCu, {current, 1u});
    }
    put8(rt, object + 0x5B5u, 0u);
    call(rt, ctx, 0x088DC784u, {object, 1u});
    call(rt, ctx, 0x088DC32Cu, {object, flag, 0u});
}

// Refreshes the screen at +0x640 from the object: optional reset (flag a1), a local profile, each slot shown or hidden, then
// the two counts.
void func_088DFDA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    if (flag != 0u) {
        const u32 field_138 = word(rt, object + 0x138u);
        const u32 screen = word(rt, object + 0x640u);
        const u32 count = call(rt, ctx, 0x088D9F80u, {object, flag});
        call(rt, ctx, 0x088E5148u, {screen, field_138, count});
        call(rt, ctx, 0x088E4B80u, {word(rt, object + 0x640u), word(rt, object + 0x138u)});
    }
    if (u8_at(rt, object + 0x27u) != 0u) {
        const u32 holder = word(rt, object + 0x618u);
        if (call(rt, ctx, 0x088DC858u, {object, word(rt, holder + 0x22Cu)}) == 0u) {
            call(rt, ctx, 0x088D2674u, {holder, frame.at(0u)});
            call(rt, ctx, 0x088E4C28u, {word(rt, object + 0x640u), word(rt, holder + 0x22Cu), word(rt, holder + 0x230u), 0u,
                                        word(rt, holder + 0x234u), frame.at(0u)});
        }
    }
    s32 index = 0;
    for (; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
        const u32 number = static_cast<u32>(index);
        const u32 slot = word(rt, object + 0xC0u) + number * 0x2F8u;
        if (word(rt, slot + 0xCu) != 0u && u8_at(rt, slot + 0x10u) != 0u) {
            call(rt, ctx, 0x088E6864u, {word(rt, object + 0x640u), number});
        } else {
            call(rt, ctx, 0x088E68F8u, {word(rt, object + 0x640u), number});
        }
    }
    if (call(rt, ctx, 0x088FE2A4u, {word(rt, object + 0x14u), static_cast<u32>(index)}) != 0u) {
        call(rt, ctx, 0x088E6B0Cu, {word(rt, object + 0x640u)});
    } else {
        call(rt, ctx, 0x088E6B84u, {word(rt, object + 0x640u)});
    }
    const u32 first_screen = word(rt, object + 0x640u);
    const u32 slots = call(rt, ctx, 0x088D9F80u, {object});
    call(rt, ctx, 0x088E6A14u, {first_screen, slots});
    const u32 second_screen = word(rt, object + 0x640u);
    const u32 total = call(rt, ctx, 0x088DA160u, {object});
    call(rt, ctx, 0x088E698Cu, {second_screen, total});
}

// Starts slot `index` (a0) of the object (a1): fills its 8-byte task record, starts it under the lock at +0xC8, launches
// 0x088DF4F8 on that record through 0x08B1A338 and drops the returned shared pointer.
void func_088E15BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 lock = object + 0xC8u;
    const u32 task = word(rt, object + 0x780u) + index * 8u;
    put(rt, task, index);
    put(rt, task + 4u, object);
    const u32 slot = word(rt, object + 0xC0u) + index * 760u;
    call(rt, ctx, guest::heap_lock, {lock});
    call(rt, ctx, 0x088E7F94u, {slot, word(rt, slot + 0x1Cu), 0u, 0u});
    call(rt, ctx, guest::heap_unlock, {lock});
    put(rt, frame.at(8u), 0x088DF4F8u);
    put(rt, frame.at(0xCu), task);
    call(rt, ctx, 0x08B1A338u, {frame.at(0u), object + 0x718u, frame.at(8u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// Forwards to virtual +0x7C of the object held at a0, with (object, a1, 0, 0, 1, -1).
void func_088E469C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x7Cu), {object, argument(ctx, 1), 0u, 0u, 1u, 0xFFFFFFFFu});
}

// Takes and clears the signed byte at offset (a1) + 0x460 of the structure held at a0, under its lock at +0x1C8.
void func_088E4754(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {word(rt, holder) + 0x1C8u});
    const u32 address = offset + word(rt, holder) + 0x460u;
    const s32 value = s8_at(rt, address);
    put8(rt, address, 0u);
    call(rt, ctx, guest::heap_unlock, {word(rt, holder) + 0x1C8u});
    give(ctx, static_cast<u32>(value));
}

// When byte +0x52C of the structure held at a0 is set, copies its 8 bytes at +0x500 to a1 and returns 1; else 0.
void func_088E48B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 out = argument(ctx, 1);
    if (u8_at(rt, object + 0x52Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 low = word(rt, object + 0x500u);
    const u32 high = word(rt, object + 0x504u);
    put(rt, out, low);
    put(rt, out + 4u, high);
    give(ctx, 1u);
}

} // namespace st_088DCFD0
} // namespace gt::game

GT_DECOMP(0x088DCFD0u, gt::game::st_088DCFD0::func_088DCFD0, gt::ReturnKind::Word);
GT_DECOMP(0x088DDA18u, gt::game::st_088DCFD0::func_088DDA18, gt::ReturnKind::Word);
GT_DECOMP(0x088DEC58u, gt::game::st_088DCFD0::func_088DEC58, gt::ReturnKind::Word);
GT_DECOMP(0x088DEF1Cu, gt::game::st_088DCFD0::func_088DEF1C, gt::ReturnKind::Word);
GT_DECOMP(0x088DF3CCu, gt::game::st_088DCFD0::func_088DF3CC, gt::ReturnKind::Word);
GT_DECOMP(0x088DF4F8u, gt::game::st_088DCFD0::func_088DF4F8, gt::ReturnKind::Word);
GT_DECOMP(0x088DFA68u, gt::game::st_088DCFD0::func_088DFA68, gt::ReturnKind::Word);
GT_DECOMP(0x088DFDA0u, gt::game::st_088DCFD0::func_088DFDA0, gt::ReturnKind::Word);
GT_DECOMP(0x088E15BCu, gt::game::st_088DCFD0::func_088E15BC, gt::ReturnKind::Word);
GT_DECOMP(0x088E469Cu, gt::game::st_088DCFD0::func_088E469C, gt::ReturnKind::Word);
GT_DECOMP(0x088E4754u, gt::game::st_088DCFD0::func_088E4754, gt::ReturnKind::Word);
GT_DECOMP(0x088E48B0u, gt::game::st_088DCFD0::func_088E48B0, gt::ReturnKind::Word);
