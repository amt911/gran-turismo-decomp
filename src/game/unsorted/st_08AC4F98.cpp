// Structured rewrites of functions from 08AC4F98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC4F98 {

using namespace gt::game::structured;

namespace {

// The guest stack pointer, for the temporary buffer 0x08AC972C places below its frame.
static u32 stack_pointer_610(Runtime &rt, AllegrexContext &ctx) { return ctx.gpr[29]; }
static void set_stack_pointer_610(Runtime &rt, AllegrexContext &ctx, u32 value) { ctx.gpr[29] = value; }

} // namespace

// Sets the low byte of flag into object + 0x25B1 when the float at +0x25AC is zero, then unlocks object + 8.
void func_08AC4F98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 record = object + 8u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {record});
        if (float_at(rt, object + 0x25ACu) == 0.0f) put8(rt, object + 0x25B1u, flag);
    }
    tail_call(ctx, guest::heap_unlock, {record});
}

// Frame loop of the object: while +0x25B3 is set, runs the pass at +0x30 and waits while +0x25B1 stays clear.
void func_08AC50DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = self + 0x30u;
    const u32 list = self + 0x25C0u;
    GuestFrame frame(ctx, 0x20u);
    for (;;) {
        if (u8_at(rt, self + 0x25B3u) == 0u) break;
        if (u8_at(rt, self + 0x25B1u) == 0u) {
            for (;;) {
                call(rt, ctx, 0x08B34888u, {stream});
                const u32 base = word(rt, list + 0x10u);
                const u32 factor = word(rt, list + 8u);
                const u32 other = word(rt, list + 0x14u);
                const u32 count = word(rt, list + 0xCu);
                const u32 amount = base + factor * other;
                call(rt, ctx, 0x08B34B24u, {stream});
                if (count == 0u) break;
                float value = psp_mul(float_at(rt, self + 0x2598u), float_at(rt, self + 0x259Cu));
                value = psp_mul(value, float_at(rt, self + 0x25A0u));
                value = psp_mul(value, float_at(rt, self + 0x25A4u));
                call_full(rt, ctx, 0x08AF0A74u, {word(rt, self + 0x25E0u)}, {value, value});
                call(rt, ctx, 0x08AF0B78u, {word(rt, self + 0x25E0u), amount, 0x1000u, 1u});
                call(rt, ctx, 0x08B34888u, {stream});
                call(rt, ctx, 0x08B24A60u, {list, 1u});
                if (u8_at(rt, self + 0x25DCu) != 0u) {
                    put8(rt, self + 0x25DCu, 0u);
                    call(rt, ctx, 0x08B34C1Cu, {stream});
                }
                call(rt, ctx, 0x08B34B24u, {stream});
                call_full(rt, ctx, 0x08AC4B78u, {self}, {float_of(0x3CBE37C6u)});
                call(rt, ctx, 0x08AC508Cu, {self, 0x400u});
                if (u8_at(rt, self + 0x25B3u) == 0u) break;
                if (u8_at(rt, self + 0x25B1u) != 0u) break;
            }
        }
        if (u8_at(rt, self + 0x25B3u) == 0u) break;
        call(rt, ctx, 0x08B2EFDCu, {0xFFFFFFFFu, 0xFFFFFFFFu});
    }
    give(ctx, 0u);
}

// Stream status (stream, done, seconds, x): reports ended, position / 44100 and +0x5B8 under the lock; without a stream defers to 0x08AB9ED0.
void func_08AC6E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1), done = argument(ctx, 2), seconds = argument(ctx, 3), x = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (stream == 0u) {
        tail_call(ctx, 0x08AB9ED0u, {argument(ctx, 0), stream, done, seconds, x});
        return;
    }
    const u32 lock = stream + 8u;
    call(rt, ctx, 0x08B34888u, {lock});
    if (done != 0u) put8(rt, done, u8_at(rt, stream + 0x569u) ^ 1u);
    if (seconds != 0u) put_float(rt, seconds, static_cast<float>(s32_at(rt, stream + 0x5A8u)) / 44100.0f);
    if (x != 0u) put(rt, x, word(rt, stream + 0x5B8u));
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Initialises the object: sets up its sub-objects and counters and clears the 0x400-byte buffer at +0x34.
void func_08AC71B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B28D34u, {self + 8u});
    call(rt, ctx, 0x08B0CC04u, {self + 0x438u});
    put_float(rt, self + 0x554u, 1.0f);
    put8(rt, self + 0x565u, 0u);
    put8(rt, self + 0x566u, 0u);
    put(rt, self + 0x550u, 0u);
    put8(rt, self + 0x567u, 0u);
    put(rt, self + 0x558u, 0u);
    put(rt, self + 0x55Cu, 0u);
    put(rt, self + 0x560u, 0u);
    put8(rt, self + 0x564u, 0u);
    put8(rt, self + 0x568u, 0u);
    put8(rt, self + 0x569u, 0u);
    put(rt, self + 0x56Cu, 0u);
    put(rt, self + 0x570u, 0u);
    put(rt, self + 0x574u, 0u);
    call(rt, ctx, 0x08C3CCE0u, {self + 0x578u, self + 0x22680u, 2u});
    put(rt, self + 0x59Cu, 0xFFFFFFFFu);
    put(rt, self + 0x598u, 0xFFFFFFFFu);
    put8(rt, self + 0x594u, 0u);
    put(rt, self + 0x5A0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put(rt, self + 0x5B4u, 0u);
    put(rt, self + 0x5B8u, 0u);
    call(rt, ctx, 0x08AC6974u, {self + 0x5BCu});
    call(rt, ctx, guest::memset, {self + 0x34u, 0u, 0x400u});
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
}

// Under the object's lock, asks 0x08C7AB58(object + 0x2C value, argument); a negative answer sets byte +0x28 and returns 0, else returns 1.
void func_08AC7428(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {self});
    const s32 answer = static_cast<s32>(call(rt, ctx, 0x08C7AB58u, {word(rt, self + 0x2Cu), value}));
    u32 result = 1u;
    if (answer < 0) {
        put8(rt, self + 0x28u, 1u);
        result = 0u;
    }
    call(rt, ctx, guest::heap_unlock, {self});
    give(ctx, result);
}

// Under the lock at +8, clears byte +0x566 when the float at +0x560 is zero, then hands the pending
// pointer at +0x56C to 0x08AC69C0 and clears +0x5A4.
void func_08AC77B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34888u, {lock});
    if (float_at(rt, self + 0x560u) == 0.0f) put8(rt, self + 0x566u, 0u);
    const u32 pending = word(rt, self + 0x56Cu);
    put(rt, self + 0x56Cu, 0u);
    call(rt, ctx, 0x08B34B24u, {lock});
    if (pending != 0u) call(rt, ctx, 0x08AC69C0u, {pending});
    put(rt, self + 0x5A4u, 0u);
}

// Under the lock at +8, sets byte +0x566 and builds the callback record {0x08AC8484, this} into 0x08AC79B0, storing the answer at +0x56C.
void func_08AC7F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 8u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34888u, {lock});
    put8(rt, self + 0x566u, 1u);
    put(rt, frame.at(0u), 0x08AC8484u);
    put(rt, frame.at(4u), self);
    const u32 first = call(rt, ctx, 0x08B2E314u, {6u, 1u});
    const u32 second = call(rt, ctx, 0x08B2E134u, {first});
    const u32 result = call(rt, ctx, 0x08AC79B0u, {frame.at(0u), second});
    put(rt, self + 0x56Cu, result);
    call(rt, ctx, 0x08B34B24u, {lock});
}

// Dispatches on the signed byte at object(+0x35): zero calls the virtual at vtable +0x70 of self's table, else tail-calls 0x08AD57F8(object).
void func_08AC960C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, argument(ctx, 1) + 4u);
    const s32 flag = s8_at(rt, object + 0x35u);
    if (flag == 0) {
        const u32 table = word(rt, self);
        tail_call(ctx, word(rt, table + 0x70u), {});
    } else {
        tail_call(ctx, 0x08AD57F8u, {object});
    }
}

// Searches the entries of the array at word(table + 4) + 0x30 for the one whose range [running, running + count) holds index;
// copies the index-th element to destination with 0x08B7C830 and returns 1, or clears destination and returns 0.
void func_08AC972C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    const s32 index = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x40u);
    const u32 array = word(rt, table + 4u);
    const u32 begin = array + 0x30u;
    const u32 end = word(rt, begin + 4u);
    s32 running = 0;
    for (u32 cursor = word(rt, begin); cursor != end; cursor += 4u) {
        const u32 element = word(rt, cursor);
        if (element == 0u) continue;
        const u32 inner = word(rt, element + 0x10u);
        const u32 count = call(rt, ctx, 0x08ADC988u, {inner, 0u});
        const s32 stop = static_cast<s32>(count) + running;
        if (index >= running && index < stop) {
            const u32 slot = (count * 4u + 0x1Eu) & ~15u;
            const u32 top = stack_pointer_610(rt, ctx);
            const u32 buffer = top - slot;
            set_stack_pointer_610(rt, ctx, buffer);
            call(rt, ctx, 0x08ADC988u, {inner, buffer});
            const u32 chosen = word(rt, buffer + static_cast<u32>(index - running) * 4u);
            call(rt, ctx, 0x08B7C830u, {destination, chosen, size});
            put8(rt, destination + size - 1u, 0u);
            set_stack_pointer_610(rt, ctx, top);
            give(ctx, 1u);
            return;
        }
        running = stop;
    }
    put8(rt, destination, 0u);
    give(ctx, 0u);
}

// With both pointers non-zero, runs 0x08ABDD54 and passes its answer to 0x08B3767C(first, second, 0x08CB49A4,
// 0x08CB49AC, answer) and returns 0; else returns 0x80001000.
void func_08ACA30C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (first == 0u || second == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    const u32 extra = call(rt, ctx, 0x08ABDD54u, {});
    call(rt, ctx, guest::snprintf, {first, second, 0x08CB49A4u, 0x08CB49ACu, extra, 0u, 0u, 0u});
    give(ctx, 0u);
}

// Stores the tag 0x43554F56 at self, clears +4, initialises self + 8 with 0x08ACA300 and tail-calls 0x08ACA3B8(self + 0x22C).
void func_08ACA460(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x43554F56u);
        put(rt, self + 4u, 0u);
        call(rt, ctx, 0x08ACA300u, {self + 8u});
    }
    tail_call(ctx, 0x08ACA3B8u, {self + 0x22Cu});
}

// Moves up to remaining bytes from source through 0x08C7A830 (handle, at most 0x4000 per call) and stores the total
// at *moved_slot; a negative result goes through 0x08ACA144. Returns 0x80001000 for bad arguments.
void func_08ACA880(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = argument(ctx, 1);
    u32 source = argument(ctx, 2);
    u32 remaining = argument(ctx, 3);
    const u32 moved_slot = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(handle) < 0 || source == 0u || remaining == 0u || moved_slot == 0u) {
        give(ctx, 0x80001000u);
        return;
    }
    u32 moved = 0u;
    for (;;) {
        const u32 chunk = remaining < 0x4001u ? remaining : 0x4000u;
        const u32 done = call(rt, ctx, 0x08C7A830u, {handle, source, chunk});
        remaining -= done;
        if (done == 0u) break;
        source += done;
        if (static_cast<s32>(done) < 0) {
            const u32 result = call(rt, ctx, 0x08ACA144u, {done});
            put(rt, moved_slot, moved);
            give(ctx, result);
            return;
        }
        moved += done;
        if (remaining == 0u) break;
    }
    put(rt, moved_slot, moved);
    give(ctx, 0u);
}

} // namespace st_08AC4F98
} // namespace gt::game

GT_DECOMP(0x08AC4F98u, gt::game::st_08AC4F98::func_08AC4F98, gt::ReturnKind::Word);
GT_DECOMP(0x08AC50DCu, gt::game::st_08AC4F98::func_08AC50DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AC6E78u, gt::game::st_08AC4F98::func_08AC6E78, gt::ReturnKind::Void);
GT_DECOMP(0x08AC71B4u, gt::game::st_08AC4F98::func_08AC71B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7428u, gt::game::st_08AC4F98::func_08AC7428, gt::ReturnKind::Word);
GT_DECOMP(0x08AC77B0u, gt::game::st_08AC4F98::func_08AC77B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AC7F94u, gt::game::st_08AC4F98::func_08AC7F94, gt::ReturnKind::Word);
GT_DECOMP(0x08AC960Cu, gt::game::st_08AC4F98::func_08AC960C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC972Cu, gt::game::st_08AC4F98::func_08AC972C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA30Cu, gt::game::st_08AC4F98::func_08ACA30C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA460u, gt::game::st_08AC4F98::func_08ACA460, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA880u, gt::game::st_08AC4F98::func_08ACA880, gt::ReturnKind::Word);
