// Structured rewrites of functions from 08AC4F98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08AC4F98
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AC4F98;

// Sets the low byte of flag into object + 0x25B1 when the float at +0x25AC is zero, then unlocks object + 8.
GT_FUNCTION(0x08AC4F98u, func_08AC4F98, Word, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    const u32 record = object + 8u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, record);
        if (float_at(game, object + 0x25ACu) == 0.0f) put8(game, object + 0x25B1u, flag);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, record));
}

// Stream status (stream, done, seconds, x): reports ended, position / 44100 and +0x5B8 under the lock; without a stream defers to 0x08AB9ED0.
GT_FUNCTION(0x08AC6E78u, func_08AC6E78, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 stream = a1, done = a2, seconds = a3, x = a4;
    Frame frame(game, 0x20u);
    if (stream == 0u) {
        frame.close();
        func_08AB9ED0(game, a0, stream, done, seconds, x);
        return;
    }
    const u32 lock = stream + 8u;
    func_08B34888(game, lock);
    if (done != 0u) put8(game, done, u8_at(game, stream + 0x569u) ^ 1u);
    if (seconds != 0u) put_float(game, seconds, static_cast<float>(s32_at(game, stream + 0x5A8u)) / 44100.0f);
    if (x != 0u) put(game, x, word(game, stream + 0x5B8u));
    frame.close();
    func_08B34B24(game, lock);
}

// Initialises the object: sets up its sub-objects and counters and clears the 0x400-byte buffer at +0x34.
GT_FUNCTION(0x08AC71B4u, func_08AC71B4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B28D34(game, self + 8u);
    func_08B0CC04(game, self + 0x438u);
    put_float(game, self + 0x554u, 1.0f);
    put8(game, self + 0x565u, 0u);
    put8(game, self + 0x566u, 0u);
    put(game, self + 0x550u, 0u);
    put8(game, self + 0x567u, 0u);
    put(game, self + 0x558u, 0u);
    put(game, self + 0x55Cu, 0u);
    put(game, self + 0x560u, 0u);
    put8(game, self + 0x564u, 0u);
    put8(game, self + 0x568u, 0u);
    put8(game, self + 0x569u, 0u);
    put(game, self + 0x56Cu, 0u);
    put(game, self + 0x570u, 0u);
    put(game, self + 0x574u, 0u);
    func_08C3CCE0(game, self + 0x578u, self + 0x22680u, 2u);
    put(game, self + 0x59Cu, 0xFFFFFFFFu);
    put(game, self + 0x598u, 0xFFFFFFFFu);
    put8(game, self + 0x594u, 0u);
    put(game, self + 0x5A0u, 0u);
    put(game, self + 0x5A4u, 0u);
    put(game, self + 0x5A8u, 0u);
    put(game, self + 0x5ACu, 0u);
    put(game, self + 0x5B0u, 0u);
    put(game, self + 0x5B4u, 0u);
    put(game, self + 0x5B8u, 0u);
    func_08AC6974(game, self + 0x5BCu);
    gt_libc_memset(game, self + 0x34u, 0u, 0x400u);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
}

// Under the object's lock, asks 0x08C7AB58(object + 0x2C value, argument); a negative answer sets byte +0x28 and returns 0, else returns 1.
GT_FUNCTION(0x08AC7428u, func_08AC7428, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const s32 answer = static_cast<s32>(call_address(game, 0x08C7AB58u, {word(game, self + 0x2Cu), value}).v0);
    u32 result = 1u;
    if (answer < 0) {
        put8(game, self + 0x28u, 1u);
        result = 0u;
    }
    gt_libc_page_heap_heap_unlock(game, self);
    return result;
}

// Under the lock at +8, clears byte +0x566 when the float at +0x560 is zero, then hands the pending
// pointer at +0x56C to 0x08AC69C0 and clears +0x5A4.
GT_FUNCTION(0x08AC77B0u, func_08AC77B0, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    Frame frame(game, 0x10u);
    func_08B34888(game, lock);
    if (float_at(game, self + 0x560u) == 0.0f) put8(game, self + 0x566u, 0u);
    const u32 pending = word(game, self + 0x56Cu);
    put(game, self + 0x56Cu, 0u);
    func_08B34B24(game, lock);
    if (pending != 0u) func_08AC69C0(game, pending);
    put(game, self + 0x5A4u, 0u);
}

// Under the lock at +8, sets byte +0x566 and builds the callback record {0x08AC8484, this} into 0x08AC79B0, storing the answer at +0x56C.
GT_FUNCTION(0x08AC7F94u, func_08AC7F94, Void, (Game &game, u32 self)) {
    const u32 lock = self + 8u;
    Frame frame(game, 0x20u);
    func_08B34888(game, lock);
    put8(game, self + 0x566u, 1u);
    put(game, frame.at(0u), 0x08AC8484u);
    put(game, frame.at(4u), self);
    const u32 first = func_08B2E314(game, 6u, 1u);
    const u32 second = func_08B2E134(game, first);
    const u32 result = func_08AC79B0(game, frame.at(0u), second);
    put(game, self + 0x56Cu, result);
    func_08B34B24(game, lock);
}

// Dispatches on the signed byte at object(+0x35): zero calls the virtual at vtable +0x70 of self's table, else tail-calls 0x08AD57F8(object).
GT_FUNCTION(0x08AC960Cu, func_08AC960C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 object = word(game, a1 + 4u);
    const s32 flag = s8_at(game, object + 0x35u);
    if (flag == 0) {
        const u32 table = word(game, self);
        call_address(game, word(game, table + 0x70u), {self, a1, a2, a3, a4, a5, a6, a7});
    } else {
        func_08AD57F8(game, object, a1, a2, a3, a4, a5, a6, a7);
    }
}

// With both pointers non-zero, runs 0x08ABDD54 and passes its answer to 0x08B3767C(first, second, 0x08CB49A4,
// 0x08CB49AC, answer) and returns 0; else returns 0x80001000.
GT_FUNCTION(0x08ACA30Cu, func_08ACA30C, Word, (Game &game, u32, u32 a1, u32 a2)) {
    const u32 first = a1, second = a2;
    Frame frame(game, 0x10u);
    if (first == 0u || second == 0u) {
        return 0x80001000u;
    }
    const u32 extra = func_08ABDD54(game);
    gt_libc_snprintf(game, first, second, 0x08CB49A4u, 0x08CB49ACu, extra, 0u, 0u, 0u);
    return 0u;
}

// Stores the tag 0x43554F56 at self, clears +4, initialises self + 8 with 0x08ACA300 and tail-calls 0x08ACA3B8(self + 0x22C).
GT_FUNCTION(0x08ACA460u, func_08ACA460, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x43554F56u);
        put(game, self + 4u, 0u);
        func_08ACA300(game, self + 8u);
    }
    return func_08ACA3B8(game, self + 0x22Cu);
}

// Moves up to remaining bytes from source through 0x08C7A830 (handle, at most 0x4000 per call) and stores the total
// at *moved_slot; a negative result goes through 0x08ACA144. Returns 0x80001000 for bad arguments.
GT_FUNCTION(0x08ACA880u, func_08ACA880, Word, (Game &game, u32, u32 handle, u32 source, u32 remaining, u32 moved_slot)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(handle) < 0 || source == 0u || remaining == 0u || moved_slot == 0u) {
        return 0x80001000u;
    }
    u32 moved = 0u;
    for (;;) {
        const u32 chunk = remaining < 0x4001u ? remaining : 0x4000u;
        const u32 done = call_address(game, 0x08C7A830u, {handle, source, chunk}).v0;
        remaining -= done;
        if (done == 0u) break;
        source += done;
        if (static_cast<s32>(done) < 0) {
            const u32 result = func_08ACA144(game, done);
            put(game, moved_slot, moved);
            return result;
        }
        moved += done;
        if (remaining == 0u) break;
    }
    put(game, moved_slot, moved);
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08AC50DCu, gt::game::st_08AC4F98::func_08AC50DC, gt::ReturnKind::Word);
