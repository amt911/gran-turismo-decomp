// Structured rewrites of functions from 0888D2E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888D2E8 {

using namespace gt::game::structured;

// For each of the count halfword keys: when 0x088DB2C8(self->+4, key) finds the key, 0x0888D088 runs with the
// entry's +0x70 value; otherwise self's virtual slot 0x6C runs with the key pointer. low/high are the low bytes
// of t0/t1.
void func_0888D2E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 keys = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 low = argument(ctx, 4) & 0xFFu;
    const u32 high = argument(ctx, 5) & 0xFFu;
    if (signed_of(count) <= 0) return;
    GuestFrame frame(ctx, 0x40u);
    const u32 slot = frame.at(0u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 key = u16_at(rt, keys + index * 2u);
        put16(rt, slot, key);
        if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), key}) != 0u) {
            const u32 entry = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), key, slot, 1u, low, high});
            call(rt, ctx, 0x0888D088u, {self, second, key, word(rt, entry + 0x70u), 1u, high});
        } else {
            call_virtual(rt, ctx, self, 0x6Cu, {self, second, slot, 1u, low, high});
        }
    }
}

// Looks up the object at *(self + 4) for key first and sets bit 0 (flag zero) or bit 1 of its byte +0x198; the
// flag-zero path also queues a 0x18-tagged record (second at +8, first at +0xC) through 0x088936A4.
void func_0888D82C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0xB0u);
    if (flag == 0u) {
        const u32 object = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), first});
        put8(rt, object + 0x198u, u8_at(rt, object + 0x198u) | 1u);
        give(ctx, object);
        return;
    }
    const u32 object = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), first});
    put8(rt, object + 0x198u, u8_at(rt, object + 0x198u) | 2u);
    put(rt, frame.at(0u), 0x18u);
    put(rt, frame.at(8u), second);
    put(rt, frame.at(0xCu), first);
    call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
void func_0888E77C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CC1B78u);
    put(rt, self + 4u, argument(ctx, 1));
    put(rt, self + 8u, argument(ctx, 2));
    put(rt, self + 12u, argument(ctx, 3));
    put(rt, self + 16u, argument(ctx, 4));
    put(rt, self + 20u, argument(ctx, 5));
    put(rt, self + 24u, argument(ctx, 6));
    put(rt, self + 52u, 0u);
    put(rt, self + 28u, 0u);
    put(rt, self + 32u, 0u);
    put(rt, self + 36u, 0u);
    put(rt, self + 40u, 0u);
    put(rt, self + 44u, 0u);
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
void func_0888E7BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, 0x08CC1B78u);
    put(rt, self + 4u, argument(ctx, 1));
    put(rt, self + 8u, argument(ctx, 2));
    put(rt, self + 12u, argument(ctx, 3));
    put(rt, self + 16u, argument(ctx, 4));
    put(rt, self + 20u, argument(ctx, 5));
    put(rt, self + 24u, argument(ctx, 6));
    put(rt, self + 52u, 0u);
    put(rt, self + 28u, 0u);
    put(rt, self + 32u, 0u);
    put(rt, self + 36u, 0u);
    put(rt, self + 40u, 0u);
    put(rt, self + 44u, 0u);
}

// Calls 0x0888F550(self) for a record, reads its byte-swapped +0xDC table and returns the byte-swapped entry at
// index * 32.
void func_0888FEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0888F550u, {self});
    const u32 table = __builtin_bswap32(word(rt, record + 0xDCu));
    give(ctx, __builtin_bswap32(word(rt, table + index * 32u)));
}

// Calls 0x0888FF7C(a0, a1); when non-zero, 0x0888FE78(a0, a1) runs and the answer is 1 when signed a2 is below
// its result, else 0; when 0x0888FF7C answers 0 the answer is 0.
void func_08890004(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x0888FF7Cu, {object, second}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = call(rt, ctx, 0x0888FE78u, {object, second});
    give(ctx, signed_of(limit) < signed_of(count) ? 1u : 0u);
}

// Calls 0x0888FC28(first, second); when non-zero, stores first at object+0 and second at object+4, calls
// 0x08890068(object) and answers 1; otherwise answers 0.
void func_08890288(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x0888FC28u, {first, second}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object, first);
    put(rt, object + 4u, second);
    call(rt, ctx, 0x08890068u, {object});
    give(ctx, 1u);
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
void func_0889095C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0888F548u, {object});
    const u32 table = __builtin_bswap32(word(rt, record + 0xDCu));
    const u32 base = __builtin_bswap32(word(rt, record + 4u)) != 0u ? table : table + word(rt, object);
    give(ctx, base + index * 32u);
}

// Calls 0x0888F550(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
void func_088909BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0888F550u, {object});
    const u32 table = __builtin_bswap32(word(rt, record + 0xDCu));
    const u32 base = __builtin_bswap32(word(rt, record + 4u)) != 0u ? table : table + word(rt, object);
    give(ctx, base + index * 32u);
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xEC
// alone, else that plus word(object); returns that base plus index * 32.
void func_08890AC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0888F548u, {object});
    const u32 table = __builtin_bswap32(word(rt, record + 0xECu));
    const u32 base = __builtin_bswap32(word(rt, record + 4u)) != 0u ? table : table + word(rt, object);
    give(ctx, base + index * 32u);
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xF4
// alone, else that plus word(object); returns that base plus index * 16.
void func_08890B44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x0888F548u, {object});
    const u32 table = __builtin_bswap32(word(rt, record + 0xF4u));
    const u32 base = __builtin_bswap32(word(rt, record + 4u)) != 0u ? table : table + word(rt, object);
    give(ctx, base + index * 16u);
}

} // namespace st_0888D2E8
} // namespace gt::game

GT_DECOMP(0x0888D2E8u, gt::game::st_0888D2E8::func_0888D2E8, gt::ReturnKind::Word);
GT_DECOMP(0x0888D82Cu, gt::game::st_0888D2E8::func_0888D82C, gt::ReturnKind::Word);
GT_DECOMP(0x0888E77Cu, gt::game::st_0888D2E8::func_0888E77C, gt::ReturnKind::Void);
GT_DECOMP(0x0888E7BCu, gt::game::st_0888D2E8::func_0888E7BC, gt::ReturnKind::Void);
GT_DECOMP(0x0888FEB4u, gt::game::st_0888D2E8::func_0888FEB4, gt::ReturnKind::Word);
GT_DECOMP(0x08890004u, gt::game::st_0888D2E8::func_08890004, gt::ReturnKind::Word);
GT_DECOMP(0x08890288u, gt::game::st_0888D2E8::func_08890288, gt::ReturnKind::Word);
GT_DECOMP(0x0889095Cu, gt::game::st_0888D2E8::func_0889095C, gt::ReturnKind::Word);
GT_DECOMP(0x088909BCu, gt::game::st_0888D2E8::func_088909BC, gt::ReturnKind::Word);
GT_DECOMP(0x08890AC0u, gt::game::st_0888D2E8::func_08890AC0, gt::ReturnKind::Word);
GT_DECOMP(0x08890B44u, gt::game::st_0888D2E8::func_08890B44, gt::ReturnKind::Word);
