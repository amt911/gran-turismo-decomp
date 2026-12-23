// Structured rewrites of functions from 088E8A0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8A0C {

using namespace gt::game::structured;

// Increments the counter at +0x2A4 of the table entry `index` (a1) of `table` (a0); returns the new count.
void func_088E8A0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 entry = table + index * 4u;
    const u32 count = word(rt, entry + 0x2A4u) + 1u;
    put(rt, entry + 0x2A4u, count);
    give(ctx, count);
}

// Attaches (`owner` (a1) nonzero: waits while +0x11 is set, sets +0x2C4 and +0xC; 0 when busy) or detaches
// (`owner` zero: clears +0x2C4 / +0xC, calls the old owner's virtual +0xD0, resets through 0x088E7EBC and 0x088E8A44),
// then resets the state block and the record at +0x2E4; returns 1 (0 when attach finds it busy).
void func_088E8A84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 attached;
    if (owner != 0u) {
        if (u8_at(rt, self + 0x11u) != 0u) {
            u32 tries = 1u;
            do {
                call(rt, ctx, 0x08B2E2B8u, {0x7D0u});
                ++tries;
            } while (u8_at(rt, self + 0x11u) != 0u && tries != 0x1389u);
        }
        if (word(rt, self + 4u) != 0u && word(rt, self + 0x2C4u) != 0u) {
            give(ctx, 0u);
            return;
        }
        attached = 1u;
        put(rt, self + 0x2C4u, 1u);
        put(rt, self + 0xCu, owner);
    } else {
        const u32 old = word(rt, self + 0xCu);
        put(rt, self + 0x2C4u, 0u);
        put(rt, self + 0xCu, 0u);
        if (old != 0u) call_virtual(rt, ctx, old, 0xD0u, {old});
        put8(rt, self + 0x10u, 0u);
        call(rt, ctx, 0x088E7EBCu, {self, 0xFFFFFFFFu});
        put8(rt, self + 0x12u, 0u);
        call(rt, ctx, 0x088E8A44u, {self, 9u});
        put(rt, self + 0x1FCu, 0xFFFFFFFFu);
        attached = 0u;
    }
    put8(rt, self + 0x15u, 1u);
    put(rt, self + 0x2D8u, 0xFFFFFFFFu);
    put(rt, self + 0x2DCu, 0xFFFFFFFFu);
    put8(rt, self + 0x13u, 0u);
    put8(rt, self + 0x14u, 0u);
    put8(rt, self + 0x2B7u, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x2A2u, 0u);
    put16(rt, self + 0x20u, 0xFFFFu);
    call(rt, ctx, 0x088D1A90u, {self + 0x30u});
    put(rt, self + 0x2BCu, 0xFFFFFFFFu);
    put8(rt, self + 0x2A0u, 0xFFu);
    put8(rt, self + 0x18u, 0u);
    put(rt, self + 0x2C0u, 0u);
    put8(rt, self + 0x2A1u, 0u);
    for (u32 i = 0u; i != 3u; ++i) put(rt, self + 0x2A4u + i * 4u, 0u);
    if (word(rt, self + 0x2E4u) != 0u) {
        const u32 slot = call(rt, ctx, 0x088E7EA0u, {self});
        if (word(rt, self + 0x1Cu) == 0u) {
            const u32 record = word(rt, self + 0x2E4u);
            put8(rt, record + 3u, 0u);
            put8(rt, record + 0x36u, 0u);
            put8(rt, record + 1u, 0u);
            put8(rt, record + 0x3Du, 0xFFu);
            put8(rt, record + 0x3Eu, 0u);
            if (word(rt, self + 0xCu) == 0u) {
                put(rt, slot, attached);
            } else {
                const u32 counter = word(rt, self + 0x2E4u) + 0x3Fu;
                put8(rt, counter, u8_at(rt, counter) + 1u);
                put8(rt, slot + 4u, u8_at(rt, word(rt, self + 0x2E4u) + 0x3Fu));
                put(rt, slot, attached);
            }
            put(rt, word(rt, self + 0x2E4u) + 0x14u, attached);
        }
    }
    put8(rt, self + 0x2B4u, 1u);
    put(rt, self + 0x2D0u, 0u);
    put(rt, self + 0x2D4u, 0u);
    give(ctx, 1u);
}

// Sets the bytes at +0x2B7 and +0x12 of `self` (a0) and, when +0x1C is clear and the record at +0x2E4 exists with
// +4 == 1, the record's byte +3; then tail-jumps to 0x088E7F1C(self).
void func_088E8C88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put8(rt, self + 0x2B7u, 1u);
    put8(rt, self + 0x12u, 1u);
    if (word(rt, self + 0x1Cu) == 0u) {
        const u32 record = word(rt, self + 0x2E4u);
        if (record != 0u && word(rt, self + 4u) == 1u) put8(rt, record + 3u, 1u);
    }
    tail_call(ctx, 0x088E7F1Cu, {self});
}

// Advances the connection `self` (a0) with `flag` (a1 & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
void func_088EB234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, self, 0x34u, {self, flag}) != 0u) {
        if (word(rt, self + 0x530u) == 0u) put(rt, self + 0x530u, 3u);
        give(ctx, 1u);
        return;
    }
    const u32 sink = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, sink, 0x3Cu, {sink, word(rt, self + 0xA8u), flag}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 target = word(rt, self + 0x538u);
    const u32 pending = word(rt, self + 0xA8u);
    const u32 table = word(rt, target);
    const u32 send = word(rt, table + 0x5Cu);
    const u32 data = call(rt, ctx, 0x08B08AC0u, {pending});
    const u32 size = call(rt, ctx, 0x088D4808u);
    call_pointer(rt, ctx, send, {target, data, size});
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    give(ctx, 1u);
}

// Calls the virtual +0x44 of the component at self+0x538; returns 1.
void func_088EB35C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 component = word(rt, self + 0x538u);
    call_virtual(rt, ctx, component, 0x44u, {component});
    give(ctx, 1u);
}

// Under the lock at block+0xEC: clears `count` (a2) bytes at `first` (a1) and, when the object at block+index*4+0x5A8
// exists, copies min(count-1, 0x10) bytes of object+0xB there; then tail-jumps to the unlock.
void func_088EC28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 block = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 region = block + 0xECu;
    call(rt, ctx, 0x08B344E0u, {region});
    const u32 object = word(rt, block + index * 4u + 0x5A8u);
    if (object != 0u) {
        call(rt, ctx, 0x08B36018u, {first, 0u, count});
        call(rt, ctx, 0x08B7C830u, {first, object + 0xBu, count < 0x11u ? count - 1u : 0x10u});
    }
    tail_call(ctx, 0x08B3457Cu, {region});
}

// Builds a message through the holder at self+0x538: runs its virtual +0xD4; when `record` (a1) has text (+0) and
// length (+4), copies the text to a stack block, asks the holder's +0x68 (key at 0x08CDD3AC, table 0x08CA0B44) for an
// id and its +0x74 result into *first_out (a2); asks +0x68 (key self+0x58C, table 0x08CA0B34) for a second id into
// *second_out (a3); fills a 0x40-byte record at the frame; asks +0x68 (key self+0x578, table 0x08CA0B5C) with it for a
// third id whose +0x74 result, stored at +4 when nonzero, is returned after the holder's +0xD8.
void func_088EC7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 first_out = argument(ctx, 2);
    const u32 second_out = argument(ctx, 3);
    GuestVarFrame frame(ctx, 0x70u);
    const u32 fp = frame.base();
    const u32 holder = word(rt, self + 0x538u);
    call_virtual(rt, ctx, holder, 0xD4u, {holder, record, first_out, second_out});
    s32 first_id = -1;
    if (word(rt, record) != 0u && word(rt, record + 4u) != 0u) {
        const u32 length = word(rt, record + 4u);
        const u32 buffer = frame.alloca_bytes(word(rt, 0x08CE9C54u), 0x1Eu, 4);
        const u32 tail = buffer + length;
        put8(rt, buffer, 0u);
        put8(rt, buffer + 1u, 0u);
        put8(rt, buffer + 2u, 0u);
        put8(rt, buffer + 3u, 0u);
        put(rt, tail, 3u);
        put8(rt, tail + 5u, 0u);
        put8(rt, tail + 4u, 0u);
        call(rt, ctx, 0x08B79A88u, {buffer, word(rt, record), length});
        const u32 writer = word(rt, self + 0x538u);
        first_id = static_cast<s32>(call_virtual(rt, ctx, writer, 0x68u,
                                                 {writer, static_cast<u32>(s16_at(rt, 0x08CDD3ACu)), 0x08CA0B44u, 0u, buffer, 0u}));
        const u32 answerer = word(rt, self + 0x538u);
        put(rt, first_out, call_virtual(rt, ctx, answerer, 0x74u, {answerer, static_cast<u32>(first_id)}));
    }
    const u32 id_writer = word(rt, self + 0x538u);
    const u32 second_id = call_virtual(rt, ctx, id_writer, 0x68u,
                                       {id_writer, static_cast<u32>(s16_at(rt, self + 0x58Cu)), 0x08CA0B34u, 0u, 0u, 0u});
    const u32 id_answerer = word(rt, self + 0x538u);
    put(rt, second_out, call_virtual(rt, ctx, id_answerer, 0x74u, {id_answerer, second_id}));
    call(rt, ctx, 0x08B36018u, {fp, 0u, 0x40u});
    put8(rt, fp, 0xFFu);
    const u32 source = word(rt, self + 0x538u);
    const u32 flag = call_virtual(rt, ctx, source, 0x90u, {source, source, 0x40u, 0u});
    put8(rt, fp + 2u, flag);
    put(rt, fp + 0x18u, 0u);
    put(rt, fp + 0x1Cu, 0u);
    put(rt, fp + 8u, second_id);
    put(rt, fp + 0xCu, static_cast<u32>(first_id));
    put(rt, fp + 0x10u, word(rt, record + 4u));
    put(rt, fp + 0x38u, 9u);
    put8(rt, fp + 0x3Du, 0xFFu);
    put8(rt, fp + 0x3Fu, 1u);
    put8(rt, fp + 3u, 0u);
    put(rt, fp + 0x14u, 0u);
    put8(rt, fp + 0x35u, 1u);
    put8(rt, fp + 0x34u, 0u);
    put(rt, fp + 0x30u, 0u);
    put8(rt, fp + 0x3Cu, 0xFFu);
    put8(rt, fp + 0x3Eu, 0u);
    if (u8_at(rt, record + 9u) != 0u) put(rt, fp + 0x30u, word(rt, record + 0x1Cu));
    const u32 final_writer = word(rt, self + 0x538u);
    const u32 third_id = call_virtual(rt, ctx, final_writer, 0x68u,
                                      {final_writer, static_cast<u32>(s16_at(rt, self + 0x578u)), 0x08CA0B5Cu, 0u, fp, 0u});
    const u32 final_answerer = word(rt, self + 0x538u);
    const u32 answer = call_virtual(rt, ctx, final_answerer, 0x74u, {final_answerer, third_id});
    if (answer != 0u) put(rt, answer + 4u, third_id);
    const u32 last = word(rt, self + 0x538u);
    call_virtual(rt, ctx, last, 0xD8u, {last});
    give(ctx, answer);
}

// Increments the counter at self+0x53C modulo 32; returns the new value.
void func_088ECAA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = (word(rt, self + 0x53Cu) + 1u) % 32u;
    put(rt, self + 0x53Cu, count);
    give(ctx, count);
}

// True when the signed half at table (self+0x11C) + index*2 is not -1; false when the table is null.
void func_088ECB1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 table = word(rt, self + 0x11Cu);
    if (table == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 value = static_cast<u32>(s16_at(rt, table + index * 2u)) + 1u;
    give(ctx, value != 0u ? 1u : 0u);
}

// Packs `second` (a2), `third` (a3) and the 4 bytes at self+0x4AC into a frame block and passes it to the virtual
// +0xF4 of the component at self+0x538 as (component, 0, -1, 0xC, block, 0x10).
void func_088ECC74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), second);
    put(rt, frame.at(4u), third);
    for (u32 i = 0u; i != 4u; ++i) put8(rt, frame.at(8u) + i, u8_at(rt, self + 0x4ACu + i));
    const u32 component = word(rt, self + 0x538u);
    call_virtual(rt, ctx, component, 0xF4u, {component, 0u, 0xFFFFFFFFu, 0xCu, frame.at(0u), 0x10u});
}

// Destructor: sets the vtable at self to 0x08CC3970, frees the objects at +0x120 and +0x544, releases +0x118 and +0xAC,
// calls the virtual +4 of +0x114, then resets the holders at +0x1C8 and +0xEC and tail-jumps to reset +0xC4.
void func_088ED12C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x120u);
        put(rt, self, 0x08CC3970u);
        if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
        const u32 second = word(rt, self + 0x544u);
        if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
        const u32 first_owned = word(rt, self + 0x118u);
        if (first_owned != 0u) {
            call(rt, ctx, 0x088EF034u, {first_owned});
            call(rt, ctx, 0x08B64654u, {first_owned});
        }
        const u32 listener = word(rt, self + 0x114u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 4u, {listener});
        const u32 second_owned = word(rt, self + 0xACu);
        if (second_owned != 0u) {
            call(rt, ctx, 0x088EF428u, {second_owned});
            call(rt, ctx, 0x08B64654u, {second_owned});
        }
        call(rt, ctx, 0x08B28DC4u, {self + 0x1C8u});
        call(rt, ctx, 0x08B28DC4u, {self + 0xECu});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0xC4u});
}

} // namespace st_088E8A0C
} // namespace gt::game

GT_DECOMP(0x088E8A0Cu, gt::game::st_088E8A0C::func_088E8A0C, gt::ReturnKind::Word);
GT_DECOMP(0x088E8A84u, gt::game::st_088E8A0C::func_088E8A84, gt::ReturnKind::Word);
GT_DECOMP(0x088E8C88u, gt::game::st_088E8A0C::func_088E8C88, gt::ReturnKind::Word);
GT_DECOMP(0x088EB234u, gt::game::st_088E8A0C::func_088EB234, gt::ReturnKind::Word);
GT_DECOMP(0x088EB35Cu, gt::game::st_088E8A0C::func_088EB35C, gt::ReturnKind::Word);
GT_DECOMP(0x088EC28Cu, gt::game::st_088E8A0C::func_088EC28C, gt::ReturnKind::Word);
GT_DECOMP(0x088EC7D8u, gt::game::st_088E8A0C::func_088EC7D8, gt::ReturnKind::Word);
GT_DECOMP(0x088ECAA4u, gt::game::st_088E8A0C::func_088ECAA4, gt::ReturnKind::Word);
GT_DECOMP(0x088ECB1Cu, gt::game::st_088E8A0C::func_088ECB1C, gt::ReturnKind::Word);
GT_DECOMP(0x088ECC74u, gt::game::st_088E8A0C::func_088ECC74, gt::ReturnKind::Word);
GT_DECOMP(0x088ED12Cu, gt::game::st_088E8A0C::func_088ED12C, gt::ReturnKind::Word);
