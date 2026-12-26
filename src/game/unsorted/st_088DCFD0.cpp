// Structured rewrites of functions from 088DCFD0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088DCFD0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DCFD0;

// Why the session in the object cannot go on: 0 none (or flag +0xF set / no entry), 1 not ready, 2 the three packet timeout
// values are below the entry's minima, 3 too few players.
GT_FUNCTION(0x088DDA18u, func_088DDA18, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    if (u8_at(game, word(game, self + 0x130u) + 0xFu) != 0u) {
        return 0u;
    }
    if (func_088E4AA8(game, word(game, self + 0x640u)) == 0u ||
        func_088E4A30(game, word(game, self + 0x640u)) != 0u) {
        return 1u;
    }
    if (func_088DA0BC(game, self) != 0u && RaceParameter_race_type(game, self + 4u) == 0u) {
        const s32 required = signed_of(u8_at(game, word(game, self + 0x130u) + 0x12u));
        if (signed_of(func_088E6F94(game, word(game, self + 0x640u), 0xFFFFFFFFu)) < required - 1) {
            return 3u;
        }
        if (u8_at(game, self + 0x5C0u) == 0u &&
            signed_of(func_088E6F94(game, word(game, self + 0x640u), 0xFFFFFFFFu)) < 2) {
            return 1u;
        }
    }
    const s32 index = signed_of(func_088DD984(game, self, 0u));
    if (index < 0) {
        return 0u;
    }
    const u32 entry = word(game, self + 0x644u) + static_cast<u32>(index) * 208u;
    RaceParameter_packet_timeouts(game, self + 4u, frame.at(0u), frame.at(2u), frame.at(4u));
    if (signed_of(u16_at(game, frame.at(0u))) < s32_at(game, entry) ||
        signed_of(u16_at(game, frame.at(2u))) < s32_at(game, entry + 8u) ||
        signed_of(u16_at(game, frame.at(4u))) < s32_at(game, entry + 0x10u)) {
        return 2u;
    }
    return 0u;
}

// Waits until the halfword at +4 of the block at device+0x130 reaches the limit (a1): returns 1 then, 0 when the device goes
// online without byte +0x5BC or after 0x4651 polls.
GT_FUNCTION(0x088DEC58u, func_088DEC58, Word, (Game &game, u32 device, s32 limit)) {
    Frame frame(game, 0x20u);
    if (!(signed_of(u16_at(game, word(game, device + 0x130u) + 4u)) < limit)) {
        return 1u;
    }
    for (u32 polls = 1u;; ++polls) {
        if (RaceParameter_online_on(game, device + 4u) != 0u && u8_at(game, device + 0x5BCu) == 0u) {
            return 0u;
        }
        func_08B2E2B8(game, 0x1388u);
        if (!(signed_of(u16_at(game, word(game, device + 0x130u) + 4u)) < limit)) {
            return 1u;
        }
        if (polls == 0x4651u) {
            return 0u;
        }
    }
}

// Returns 1 when the object's slots in state 1 with byte +0x10 set number at least the halfword +0xA of the block at +0x130,
// after several readiness checks; 0 otherwise.
GT_FUNCTION(0x088DF3CCu, func_088DF3CC, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (func_088D9E58(game, object) == 0u) {
        return 0u;
    }
    if (signed_of(func_088DA160(game, object)) <= 0) {
        return 0u;
    }
    u32 settings = word(game, object + 0x130u);
    const u32 needed = u16_at(game, settings + 0xAu);
    if (u16_at(game, settings + 4u) < needed) {
        return 0u;
    }
    const u32 session = word(game, object + 0x640u);
    if (session != 0u) {
        if (func_088E4AA8(game, session) == 0u) {
            return 0u;
        }
        if (func_088E50F4(game, word(game, object + 0x640u)) == 0u &&
            u8_at(game, word(game, object + 0x130u) + 1u) == 3u) {
            return 0u;
        }
        const u32 check = u8_at(game, object + 0x5BDu) != 0u ? 0x088E4A80u : 0x088E4A58u;
        if (call_address(game, check, {word(game, object + 0x640u)}).v0 == 0u) {
            return 0u;
        }
        settings = word(game, object + 0x130u);
    }
    const s32 count = signed_of(func_088D9F80(game, object));
    s32 ready = 0;
    for (s32 index = 0; index < count; ++index) {
        const u32 slot = word(game, object + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        if (word(game, slot + 4u) == 1u && u8_at(game, slot + 0x10u) != 0u) ++ready;
    }
    return ready < signed_of(u16_at(game, settings + 0xAu)) ? 0u : 1u;
}

// Joins with key (a1) and a flag byte (a2): returns 0 if 0x088DC1F0 or 0x088E44BC refuses, else notifies the handler at +0x148
// and ends with 0x088DC32C(object, flag, 0).
GT_FUNCTION(0x088DFA68u, func_088DFA68, Word, (Game &game, u32 object, u32 key, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    if (func_088DC1F0(game, object) == 0u) {
        return 0u;
    }
    put8(game, word(game, object + 0x130u), 0xFFu);
    if (func_088E44BC(game, word(game, object + 0x640u), key) == 0u) {
        return 0u;
    }
    const u32 made = func_088E4924(game);
    func_088D5108(game, object + 4u, made);
    func_088DF790(game, object);
    const u32 handler = word(game, object + 0x148u);
    if (handler != 0u) {
        s32 number = -1;
        if (key != 0u) {
            number = s32_at(game, key + 0x7Cu);
            if (number <= 0) number = -1;
        }
        const u32 produced = call_virtual(game, handler, 0x10u, {handler}).v0;
        func_088E43D0(game, word(game, object + 0x640u), produced, static_cast<u32>(number));
        const u32 current = word(game, object + 0x148u);
        call_virtual(game, current, 0xCu, {current, 1u});
    }
    put8(game, object + 0x5B5u, 0u);
    func_088DC784(game, object, 1u);
    return func_088DC32C(game, object, flag, 0u);
}

// Refreshes the screen at +0x640 from the object: optional reset (flag a1), a local profile, each slot shown or hidden, then
// the two counts.
GT_FUNCTION(0x088DFDA0u, func_088DFDA0, Void, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x50u);
    if (flag != 0u) {
        const u32 field_138 = word(game, object + 0x138u);
        const u32 screen = word(game, object + 0x640u);
        const u32 count = func_088D9F80(game, object);
        func_088E5148(game, screen, field_138, count);
        func_088E4B80(game, word(game, object + 0x640u), word(game, object + 0x138u));
    }
    if (u8_at(game, object + 0x27u) != 0u) {
        const u32 holder = word(game, object + 0x618u);
        if (func_088DC858(game, object, word(game, holder + 0x22Cu)) == 0u) {
            func_088D2674(game, holder, frame.at(0u));
            func_088E4C28(game, word(game, object + 0x640u), word(game, holder + 0x22Cu), word(game, holder + 0x230u), 0u, word(game, holder + 0x234u), frame.at(0u));
        }
    }
    s32 index = 0;
    for (; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 number = static_cast<u32>(index);
        const u32 slot = word(game, object + 0xC0u) + number * 0x2F8u;
        if (word(game, slot + 0xCu) != 0u && u8_at(game, slot + 0x10u) != 0u) {
            func_088E6864(game, word(game, object + 0x640u), number);
        } else {
            func_088E68F8(game, word(game, object + 0x640u), number);
        }
    }
    if (func_088FE2A4(game, word(game, object + 0x14u)) != 0u) {
        func_088E6B0C(game, word(game, object + 0x640u));
    } else {
        func_088E6B84(game, word(game, object + 0x640u));
    }
    const u32 first_screen = word(game, object + 0x640u);
    const u32 slots = func_088D9F80(game, object);
    func_088E6A14(game, first_screen, slots);
    const u32 second_screen = word(game, object + 0x640u);
    const u32 total = func_088DA160(game, object);
    func_088E698C(game, second_screen, total);
}

// Forwards to virtual +0x7C of the object held at a0, with (object, a1, 0, 0, 1, -1).
GT_FUNCTION(0x088E469Cu, func_088E469C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    const u32 table = word(game, object);
    call_address(game, word(game, table + 0x7Cu), {object, a1, 0u, 0u, 1u, 0xFFFFFFFFu});
}

// Takes and clears the signed byte at offset (a1) + 0x460 of the structure held at a0, under its lock at +0x1C8.
GT_FUNCTION(0x088E4754u, func_088E4754, Word, (Game &game, u32 holder, u32 offset)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, word(game, holder) + 0x1C8u);
    const u32 address = offset + word(game, holder) + 0x460u;
    const s32 value = s8_at(game, address);
    put8(game, address, 0u);
    gt_libc_page_heap_heap_unlock(game, word(game, holder) + 0x1C8u);
    return static_cast<u32>(value);
}

// When byte +0x52C of the structure held at a0 is set, copies its 8 bytes at +0x500 to a1 and returns 1; else 0.
GT_FUNCTION(0x088E48B0u, func_088E48B0, Word, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0);
    if (u8_at(game, object + 0x52Cu) == 0u) {
        return 0u;
    }
    const u32 low = word(game, object + 0x500u);
    const u32 high = word(game, object + 0x504u);
    put(game, out, low);
    put(game, out + 4u, high);
    return 1u;
}

} // namespace gt::game

GT_DECOMP(0x088DCFD0u, gt::game::st_088DCFD0::func_088DCFD0, gt::ReturnKind::Word);
GT_DECOMP(0x088DEF1Cu, gt::game::st_088DCFD0::func_088DEF1C, gt::ReturnKind::Word);
GT_DECOMP(0x088DF4F8u, gt::game::st_088DCFD0::func_088DF4F8, gt::ReturnKind::Word);
GT_DECOMP(0x088E15BCu, gt::game::st_088DCFD0::func_088E15BC, gt::ReturnKind::Word);
