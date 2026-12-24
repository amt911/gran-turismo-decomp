// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4 {

using namespace gt::game::structured;

// Takes the first free one of six 0x1C-byte slots at 0x08CFFD90, fills it from request (a0) and extra (a1), starts
// it through 0x08B28C74 and returns its first word; when all are busy, calls 0x08B1B92C(request, &{0, 0x3000}, extra, 0).
void func_08AC79B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    for (u32 index = 0u; index != 6u; ++index) {
        const u32 slot = 0x08CFFD90u + index * 0x1Cu;
        const u32 lock = word(rt, slot + 8u);
        call(rt, ctx, 0x08B34888u, {lock});
        if (u8_at(rt, slot + 0x0Du) != 0u) {
            call(rt, ctx, 0x08B34B24u, {lock});
            continue;
        }
        put8(rt, slot + 0x0Du, 1u);
        const u32 first = word(rt, request);
        const u32 second = word(rt, request + 4u);
        const u32 target = word(rt, slot + 4u);
        put(rt, slot + 0x10u, first);
        put(rt, slot + 0x14u, second);
        put(rt, slot + 0x18u, extra);
        call(rt, ctx, 0x08B28C74u, {target});
        call(rt, ctx, 0x08B34B24u, {lock});
        give(ctx, word(rt, slot));
        return;
    }
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0x3000u);
    give(ctx, 0x3000u);
    call(rt, ctx, 0x08B1B92Cu, {request, frame.at(0u), extra, 0u});
    give(ctx, given(ctx));
}

// a0 = holder of an object pointer, a1 = buffer, a2 = length: with a null object returns 0x80001002 (v0 = 0, v1 = a0),
// otherwise tail-calls 0x08ACA378(object, [holder+4], buffer, length).
void func_08ACA438(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 object = word(rt, holder);
    if (object == 0u) {
        give_pair(ctx, 0x80001002u, holder);
        return;
    }
    const u32 extra = word(rt, holder + 4u);
    give(ctx, object);  // v0 still holds the object the tail call jumps through
    tail_call(ctx, 0x08ACA378u, {object, extra, argument(ctx, 1), argument(ctx, 2)});
}

// Initialises the object self (a0): takes the global lock at 0x08D69170, reads the record through 0x08ACB910(self, frame),
// and on success sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 1, or 0 when the record is not ready.
void func_08ACBFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    if (call(rt, ctx, 0x08B319A4u, {0x08D69170u}) != 0u) {
        call(rt, ctx, 0x08ACB910u, {self, frame.at(0u)});
        if (given(ctx) != 0u) {
            put(rt, frame.at(0x30u), 1u);
            call(rt, ctx, 0x08ACBC78u, {self, frame.at(0u)});
            return;  // v0 is the result of the call
        }
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 1u}) == 0u) give(ctx, 0u);
}

// a0 = self, a1 = 8 name pointers: sizes every named resource, loads them (through a temporary area when memory allows)
// and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call 0x08B34B24(self + 4).
void func_08AD0C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 names = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(rt, self);
        put(rt, frame.at(0x100u), self + 4u);
        call_pointer(rt, ctx, word(rt, vtable + 0x6Cu), {self, names});
        call(rt, ctx, 0x08B34888u, {word(rt, frame.at(0x100u))});
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(rt, pointers + offset, 0u);
            put(rt, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(rt, names + offset);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), name});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0x80u) + i * 4u));
            if (word(rt, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(rt, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(rt, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = call(rt, ctx, 0x08B2E0B0u);
            const u32 available = call(rt, ctx, 0x08B35418u);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = call(rt, ctx, guest::malloc, {spare});
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(rt, names + offset);
                if (name == 0u) break;
                if (s8_at(rt, name) == 0) continue;
                const u32 size = word(rt, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = call(rt, ctx, 0x08B15490u, {size, 1u});
                    put(rt, pointers + offset, pointer);
                }
            }
            call(rt, ctx, guest::free, {reserve});
            call(rt, ctx, 0x08B2E0A4u, {saved});
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(rt, names + offset);
            put(rt, object + 0x74u, 0u);
            if (name == 0u) break;
            if (s8_at(rt, name) == 0) continue;
            const u32 size = word(rt, sizes + offset);
            if (size == 0u) continue;
            call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), name, word(rt, pointers + offset), size, 1u});
            for (u32 i = 0u; i < 0x24u; ++i) put(rt, frame.at(0x40u) + i * 4u, word(rt, frame.at(0xC0u) + i * 4u));
            const u32 created = word(rt, frame.at(0x60u));
            put(rt, object + 0x74u, created);
            if (call(rt, ctx, 0x08AF6CE8u, {created}) == 0u) continue;
            call(rt, ctx, 0x08AF771Cu, {created, 0u});
            call(rt, ctx, 0x08AF7B0Cu, {created, 0xFFFFFFFFu});
        }
        lock = word(rt, frame.at(0x100u));
    }
    give(ctx, lock);  // v0 holds the unlock argument the tail call jumps through
    tail_call(ctx, 0x08B34B24u, {lock});
}

// Decrements the global counter at 0x08D404D0; when it reaches zero, frees the pointer at 0x08D404CC and clears it.
void func_08AD3B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = word(rt, 0x08D404D0u) - 1u;
    put(rt, 0x08D404D0u, count);
    if (count == 0u) {
        GuestFrame frame(ctx, 0x10u);
        const u32 pointer = word(rt, 0x08D404CCu);
        call(rt, ctx, guest::free, {pointer});
        put(rt, 0x08D404CCu, 0u);
        return;  // v0 is the result of the free call
    }
    give(ctx, count);
}

} // namespace st_08ABE3A4
} // namespace gt::game

GT_DECOMP(0x08AC79B0u, gt::game::st_08ABE3A4::func_08AC79B0, gt::ReturnKind::Word);
GT_DECOMP(0x08ACA438u, gt::game::st_08ABE3A4::func_08ACA438, gt::ReturnKind::Word);
GT_DECOMP(0x08ACBFF0u, gt::game::st_08ABE3A4::func_08ACBFF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0C9Cu, gt::game::st_08ABE3A4::func_08AD0C9C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD3B00u, gt::game::st_08ABE3A4::func_08AD3B00, gt::ReturnKind::Word);
