// Structured rewrites of functions from 0893AE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893AE44 {

using namespace gt::game::structured;

// this: clears the word at +0x740 of the object at word(this+8) unless its signed byte at +0x748 is 2.
// Leaves 2 in v0.
void func_0893AE44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    if (s8_at(rt, object + 0x748u) != 2) put(rt, object + 0x740u, 0u);
    give(ctx, 2u);
}

// this: counts down the byte at +0x74A of the object at word(this+8) when it is set, clearing the word at +0x744 when it reaches 0.
void func_0893AEF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    const u32 count = u8_at(rt, object + 0x74Au);
    const u32 next = (count - 1u) & 0xFFu;
    if (count != 0u) {
        put8(rt, object + 0x74Au, next);
        if (next == 0u) put(rt, object + 0x744u, 0u);
    }
    give(ctx, next);
}

// this: if 0x0893ECA4(this) is nonzero, returns trunc(word(this+8)->+0x77C * 8 + 0.5), else 0.
void func_08940154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 ok = call(rt, ctx, 0x0893ECA4u, {self});
    u32 result = 0u;
    if (ok != 0u) {
        const float value = float_at(rt, word(rt, self + 8u) + 0x77Cu);
        result = static_cast<u32>(gt::trunc_word(psp_mul(value, 8.0f) + 0.5f));
    }
    give(ctx, result);
}

// (object, source): copies the byte at source+8 into word(object+8)+8, then decides a state byte at +9 from 0x0894D050(word(object))
// and the signed byte at source+0xA, and a mode byte at +6 from the signed byte at source+5.
void func_08940290(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, argument(ctx, 0) + 8u);
    put8(rt, owner + 8u, u8_at(rt, source + 8u));
    const s32 index = s8_at(rt, source + 0xAu);
    call(rt, ctx, 0x0894D050u, {word(rt, argument(ctx, 0))});
    if (given(ctx) != 0u) {
        put8(rt, owner + 9u, 0u);
    } else if (index == -1) {
        put8(rt, owner + 9u, u8_at(rt, owner + 8u));
    } else {
        put8(rt, owner + 9u, static_cast<u32>(index) & 0xFFu);
    }
    const s32 mode = s8_at(rt, source + 5u);
    if (mode == 1 || mode == 3) {
        put8(rt, owner + 6u, static_cast<u32>(mode));
        give(ctx, 3u);
    } else {
        put8(rt, owner + 6u, mode != 0 ? 2u : 0u);
        give(ctx, 2u);
    }
}

// (self, record): maps the signed byte at record+4 to a mode, calls 0x089525D4(self, mode), then stores the byte at record+0xD
// into word(self+8)+0xB and returns it.
void func_0894052C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const s32 kind = s8_at(rt, record + 4u);
    u32 mode = 1u;
    if (kind == 2) {
        mode = 2u;
    } else if (kind < 3) {
        mode = kind == 0 ? 0u : 1u;
    } else if (kind == 3) {
        mode = 3u;
    } else if (kind == 4) {
        mode = 4u;
    }
    const u32 target = word(rt, self + 8u);
    call(rt, ctx, 0x089525D4u, {self, mode});
    const u32 value = u8_at(rt, record + 0xDu);
    put8(rt, target + 0xBu, value);
    give(ctx, value);
}

// (value): returns 100.0f / float(value & 0xFF).
void func_089416B8(Runtime &rt, AllegrexContext &ctx) {
    const float divisor = static_cast<float>(static_cast<s32>(argument(ctx, 0) & 0xFFu));
    give_float(ctx, 100.0f / divisor);
}

// (object, record, flag, factor): stores record's byte at +3 times 0.25 at object+0x40 and times 9.8 at object+0x44; with a
// nonzero flag they become the first value times factor and the second times factor. Returns the byte.
void func_08941978(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float factor = float_argument(ctx, 0);
    const u32 count = u8_at(rt, record + 3u);
    const float first = static_cast<float>(static_cast<s32>(count)) * 0.25f;
    put_float(rt, object + 0x40u, first);
    const float scaled = first * factor;
    const float second = static_cast<float>(static_cast<s32>(u8_at(rt, record + 3u))) * 0.25f * float_of(0x411CCCCDu);
    put_float(rt, object + 0x44u, second);
    if (flag != 0u) {
        put_float(rt, object + 0x44u, factor * second);
        put_float(rt, object + 0x40u, scaled);
    }
    give(ctx, count);
}

// Fills ten floats at 0x08CF2AB0 with i * 0.01f for i = 5, 10, ..., 45 and 1.0f for 50.
void func_08944304(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08CF2AB0u;
    u32 i = 5u;
    do {
        const float as_float = static_cast<float>(static_cast<s32>(i));
        const bool below = static_cast<s32>(i) < 50;
        const float value = below ? as_float * float_of(0x3C23D70Au) : 1.0f;
        put_float(rt, table + (i - 5u) / 5u * 4u, value);
        i += 5u;
    } while (i != 0x37u);
    give(ctx, static_cast<u32>(s32_at(rt, table + 0x28u)));
    give_float(ctx, float_at(rt, table + 0x28u));
}

// (this, index, value): stores value at byte index of word(this+8)+0x53F and returns 1 when 0 < index < 7, else 0.
void func_089448AC(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(argument(ctx, 1));
    const u32 object = word(rt, argument(ctx, 0) + 8u);
    u32 result = 0u;
    if (index > 0 && index < 7) {
        put8(rt, object + static_cast<u32>(index) + 0x53Fu, argument(ctx, 2));
        result = 1u;
    }
    give(ctx, result);
}

// Tail-calls 0x08944A7C with a0 = 1 and a1 = 0xFFFF.
void func_08944AA0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08944A7Cu, {1u, 0xFFFFu});
}

} // namespace st_0893AE44
} // namespace gt::game

GT_DECOMP(0x0893AE44u, gt::game::st_0893AE44::func_0893AE44, gt::ReturnKind::Void);
GT_DECOMP(0x0893AEF8u, gt::game::st_0893AE44::func_0893AEF8, gt::ReturnKind::Void);
GT_DECOMP(0x08940154u, gt::game::st_0893AE44::func_08940154, gt::ReturnKind::Word);
GT_DECOMP(0x08940290u, gt::game::st_0893AE44::func_08940290, gt::ReturnKind::Word);
GT_DECOMP(0x0894052Cu, gt::game::st_0893AE44::func_0894052C, gt::ReturnKind::Word);
GT_DECOMP(0x089416B8u, gt::game::st_0893AE44::func_089416B8, gt::ReturnKind::Float);
GT_DECOMP(0x08941978u, gt::game::st_0893AE44::func_08941978, gt::ReturnKind::Word);
GT_DECOMP(0x08944304u, gt::game::st_0893AE44::func_08944304, gt::ReturnKind::Word);
GT_DECOMP(0x089448ACu, gt::game::st_0893AE44::func_089448AC, gt::ReturnKind::Word);
GT_DECOMP(0x08944AA0u, gt::game::st_0893AE44::func_08944AA0, gt::ReturnKind::Word);
