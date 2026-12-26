// Structured rewrites of functions from 0888D2E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888D2E8 {

using namespace gt::game::structured;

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

} // namespace st_0888D2E8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888D2E8;

// For each of the count halfword keys: when 0x088DB2C8(self->+4, key) finds the key, 0x0888D088 runs with the
// entry's +0x70 value; otherwise self's virtual slot 0x6C runs with the key pointer. low/high are the low bytes
// of t0/t1.
GT_FUNCTION(0x0888D2E8u, func_0888D2E8, Void, (Game &game, u32 self, u32 second, u32 keys, u32 count, u32 a4, u32 a5)) {
    const u32 low = a4 & 0xFFu;
    const u32 high = a5 & 0xFFu;
    if (signed_of(count) <= 0) return;
    Frame frame(game, 0x40u);
    const u32 slot = frame.at(0u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 key = u16_at(game, keys + index * 2u);
        put16(game, slot, key);
        if (func_088DB2C8(game, word(game, self + 4u), key) != 0u) {
            const u32 entry = func_088DA788(game, word(game, self + 4u), key);
            func_0888D088(game, self, second, key, word(game, entry + 0x70u), 1u);
        } else {
            call_virtual(game, self, 0x6Cu, {self, second, slot, 1u, low, high});
        }
    }
}

// Looks up the object at *(self + 4) for key first and sets bit 0 (flag zero) or bit 1 of its byte +0x198; the
// flag-zero path also queues a 0x18-tagged record (second at +8, first at +0xC) through 0x088936A4.
GT_FUNCTION(0x0888D82Cu, func_0888D82C, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0xB0u);
    if (flag == 0u) {
        const u32 object = func_088DA788(game, word(game, self + 4u), first);
        put8(game, object + 0x198u, u8_at(game, object + 0x198u) | 1u);
        return object;
    }
    const u32 object = func_088DA788(game, word(game, self + 4u), first);
    put8(game, object + 0x198u, u8_at(game, object + 0x198u) | 2u);
    put(game, frame.at(0u), 0x18u);
    put(game, frame.at(8u), second);
    put(game, frame.at(0xCu), first);
    return func_088936A4(game, word(game, self + 0x18u), frame.at(0u));
}

// Initializes self: vtable 0x08CC1B78 at +0, the six arguments at +4..+0x18, and zeros at +0x34 and +0x1C..+0x2C.
GT_FUNCTION(0x0888E77Cu, func_0888E77C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6)) {
    put(game, self, 0x08CC1B78u);
    put(game, self + 4u, a1);
    put(game, self + 8u, a2);
    put(game, self + 12u, a3);
    put(game, self + 16u, a4);
    put(game, self + 20u, a5);
    put(game, self + 24u, a6);
    put(game, self + 52u, 0u);
    put(game, self + 28u, 0u);
    put(game, self + 32u, 0u);
    put(game, self + 36u, 0u);
    put(game, self + 40u, 0u);
    put(game, self + 44u, 0u);
}

// Calls 0x0888FF7C(a0, a1); when non-zero, 0x0888FE78(a0, a1) runs and the answer is 1 when signed a2 is below
// its result, else 0; when 0x0888FF7C answers 0 the answer is 0.
GT_FUNCTION(0x08890004u, func_08890004, Word, (Game &game, u32 object, u32 second, u32 limit)) {
    Frame frame(game, 0x10u);
    if (func_0888FF7C(game, object, second) == 0u) {
        return 0u;
    }
    const u32 count = func_0888FE78(game, object, second);
    return signed_of(limit) < signed_of(count) ? 1u : 0u;
}

// Calls 0x0888FC28(first, second); when non-zero, stores first at object+0 and second at object+4, calls
// 0x08890068(object) and answers 1; otherwise answers 0.
GT_FUNCTION(0x08890288u, func_08890288, Word, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    if (func_0888FC28(game, first) == 0u) {
        return 0u;
    }
    put(game, object, first);
    put(game, object + 4u, second);
    func_08890068(game, object);
    return 1u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x0889095Cu, func_0889095C, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 record = func_0888F548(game, object);
    const u32 table = __builtin_bswap32(word(game, record + 0xDCu));
    const u32 base = __builtin_bswap32(word(game, record + 4u)) != 0u ? table : table + word(game, object);
    return base + index * 32u;
}

// Calls 0x0888F550(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xDC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x088909BCu, func_088909BC, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 record = func_0888F550(game, object);
    const u32 table = __builtin_bswap32(word(game, record + 0xDCu));
    const u32 base = __builtin_bswap32(word(game, record + 4u)) != 0u ? table : table + word(game, object);
    return base + index * 32u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xEC
// alone, else that plus word(object); returns that base plus index * 32.
GT_FUNCTION(0x08890AC0u, func_08890AC0, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 record = func_0888F548(game, object);
    const u32 table = __builtin_bswap32(word(game, record + 0xECu));
    const u32 base = __builtin_bswap32(word(game, record + 4u)) != 0u ? table : table + word(game, object);
    return base + index * 32u;
}

// Calls 0x0888F548(object) for a record; when its byte-swapped +4 is non-zero, the answer is byte-swapped +0xF4
// alone, else that plus word(object); returns that base plus index * 16.
GT_FUNCTION(0x08890B44u, func_08890B44, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 record = func_0888F548(game, object);
    const u32 table = __builtin_bswap32(word(game, record + 0xF4u));
    const u32 base = __builtin_bswap32(word(game, record + 4u)) != 0u ? table : table + word(game, object);
    return base + index * 16u;
}

} // namespace gt::game

GT_DECOMP(0x0888E7BCu, gt::game::st_0888D2E8::func_0888E7BC, gt::ReturnKind::Void);
