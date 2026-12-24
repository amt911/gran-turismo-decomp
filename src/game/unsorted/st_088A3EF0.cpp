// Structured rewrites of functions from 088A3EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A3EF0 {

using namespace gt::game::structured;

// Forwards to 0x08955AD0(object at this+0x18, 0.0f) when it exists, otherwise returns the null object value (v0 = 0).
void func_088A3EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x18u);
    if (object != 0u) {
        give(ctx, object);
        tail_call(ctx, 0x08955AD0u, {object});
    }
    give(ctx, 0u);
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the word at a0 + 0xB8 as a float times the result of
// 0x088CF8B0(a0), truncated toward zero.
void func_088CF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (s32_at(rt, self + 0xC0u) < s32_at(rt, self + 0x64u)) {
        give(ctx, 0u);
        return;
    }
    const float scale = static_cast<float>(float_at(rt, self + 0xB8u));
    const float value = call_float(rt, ctx, 0x088CF8B0u, {self}, {0.0f});
    give(ctx, static_cast<u32>(static_cast<s32>(scale * value)));
}

// Returns the byte-swapped halfword at +0x66 of (the pointer in object a0) + 2 * index (a1), sign-extended.
void func_088D61C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    const u32 entry = table + argument(ctx, 1) * 2u;
    const u32 halfword = u16_at(rt, entry + 0x66u);
    give(ctx, static_cast<u32>(static_cast<s32>(static_cast<s16>((halfword << 16) | (halfword >> 16)))));
}

// (object, a1, a2, a3): 0x089624FC(object + 0x6A4, a1, a2, a3); when it answers non-zero: 0x088D5ED0(object + 4, 0, a2, a3),
// stores a2 at +0x6C0 and a3 at +0x6C4, 0x088FE2B4(word(object + 0x14)), 0x08B28C74(object + 0x6CC); v0 = 1 then, else 0.
void func_088D80D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x089624FCu, {object + 0x6A4u, first, second, third});
    u32 result = 0u;
    if (answer != 0u) {
        call(rt, ctx, 0x088D5ED0u, {object + 4u, 0u, second, third});
        put(rt, object + 0x6C0u, second);
        call(rt, ctx, 0x088FE2B4u, {word(rt, object + 0x14u)});
        put(rt, object + 0x6C4u, third);
        call(rt, ctx, 0x08B28C74u, {object + 0x6CCu});
        result = 1u;
    }
    give(ctx, result);
}

// Same body as 0x08902C00 (a0 = output pair, a1 = object, a2/a3/t0 = three geometry structs): measures the gap through
// 0x08905594 and the 0x08B4xxxx vector helpers, writes (length, wrapped distance or -1) to the output and returns it.
void func_08905000(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 record = frame.at(0x48u);

    const u32 first_hit = call(rt, ctx, 0x08905594u, {record, first, second, third, second + 0xCu, third + 0xCu});
    if (first_hit == 0u) {
        if (call(rt, ctx, 0x08905594u, {record, first, second + 0xCu, third + 0xCu, second + 0x18u, third + 0x18u}) == 0u) {
            put_float(rt, output, 0.0f);
            put_float(rt, output + 4u, -1.0f);
            give(ctx, output);
            return;
        }
    }
    float wrapped = -1.0f;
    if (std::fabs(float_at(rt, record + 8u)) < float_of(0x7F7FFFFFu)) {
        const float limit = float_at(rt, second + 0x24u);
        const float span = float_at(rt, object + 0x14u);
        float end = float_at(rt, third + 0x24u);
        if (end < limit) end += span;
        const float fraction = float_at(rt, record);
        wrapped = limit + (end - limit) * fraction;
        if (span < wrapped) wrapped -= span;
    }
    float length;
    if (first_hit != 0u) {
        const u32 scratch = frame.at(0x24u);
        const u32 tail = frame.at(0x54u);
        const u32 mid = frame.at(0x30u);
        const u32 second_end = frame.at(0x3Cu);
        const u32 measure = frame.at(0x60u);
        put_float(rt, scratch, float_at(rt, second + 0xCu) - float_at(rt, second));
        put_float(rt, scratch + 8u, float_at(rt, second + 0x14u) - float_at(rt, second + 8u));
        put_float(rt, tail, float_at(rt, third + 0xCu) - float_at(rt, third));
        put_float(rt, tail + 8u, float_at(rt, third + 0x14u) - float_at(rt, third + 8u));
        put(rt, tail + 4u, 0u);
        put(rt, scratch + 4u, 0u);
        call(rt, ctx, 0x08B4AA68u, {scratch, scratch, tail});
        put_float(rt, mid, float_at(rt, scratch));
        put_float(rt, mid + 4u, float_at(rt, scratch + 4u));
        put_float(rt, mid + 8u, float_at(rt, scratch + 8u));
        call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
        put_float(rt, second_end, float_at(rt, tail));
        put_float(rt, second_end + 4u, float_at(rt, tail + 4u));
        put_float(rt, second_end + 8u, float_at(rt, tail + 8u));
        call(rt, ctx, 0x08B4AA34u, {second_end, second_end, mid});
        put_float(rt, measure, float_at(rt, second_end));
        put_float(rt, measure + 4u, float_at(rt, second_end + 4u));
        put_float(rt, measure + 8u, float_at(rt, second_end + 8u));
        const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
        length = std::sqrt(squared) * (float_at(rt, record + 4u) - 1.0f);
    } else {
        const u32 scratch = frame.at(0u);
        const u32 tail = frame.at(0x54u);
        const u32 mid = frame.at(0xCu);
        const u32 second_end = frame.at(0x18u);
        const u32 measure = frame.at(0x60u);
        put_float(rt, scratch, float_at(rt, second + 0x18u) - float_at(rt, second + 0xCu));
        put_float(rt, scratch + 8u, float_at(rt, second + 0x20u) - float_at(rt, second + 0x14u));
        put_float(rt, tail, float_at(rt, third + 0x18u) - float_at(rt, third + 0xCu));
        put_float(rt, tail + 8u, float_at(rt, third + 0x20u) - float_at(rt, third + 0x14u));
        put(rt, tail + 4u, 0u);
        put(rt, scratch + 4u, 0u);
        call(rt, ctx, 0x08B4AA68u, {scratch, scratch, tail});
        put_float(rt, mid, float_at(rt, scratch));
        put_float(rt, mid + 4u, float_at(rt, scratch + 4u));
        put_float(rt, mid + 8u, float_at(rt, scratch + 8u));
        call(rt, ctx, 0x08B4A5E8u, {mid}, {float_at(rt, record)});
        put_float(rt, second_end, float_at(rt, tail));
        put_float(rt, second_end + 4u, float_at(rt, tail + 4u));
        put_float(rt, second_end + 8u, float_at(rt, tail + 8u));
        call(rt, ctx, 0x08B4AA34u, {second_end, second_end, mid});
        put_float(rt, measure, float_at(rt, second_end));
        put_float(rt, measure + 4u, float_at(rt, second_end + 4u));
        put_float(rt, measure + 8u, float_at(rt, second_end + 8u));
        const float squared = call_float(rt, ctx, 0x08B4A720u, {measure});
        length = std::sqrt(squared) * float_at(rt, record + 4u);
    }
    put_float(rt, output, length);
    put_float(rt, output + 4u, wrapped);
    give(ctx, output);
}

// Adds a1 to the byte-swapped word at object + 4 and stores the byte-swapped sum back; tail-calls 0890815C(object, sum).
void func_08907634(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = __builtin_bswap32(__builtin_bswap32(word(rt, object + 4u)) + argument(ctx, 1));
    put(rt, object + 4u, value);
    give(ctx, object);
    tail_call(ctx, 0x0890815Cu, {object, __builtin_bswap32(value)});
}

} // namespace st_088A3EF0
} // namespace gt::game

GT_DECOMP(0x088A3EF0u, gt::game::st_088A3EF0::func_088A3EF0, gt::ReturnKind::Word);
GT_DECOMP(0x088CF978u, gt::game::st_088A3EF0::func_088CF978, gt::ReturnKind::Word);
GT_DECOMP(0x088D61C4u, gt::game::st_088A3EF0::func_088D61C4, gt::ReturnKind::Word);
GT_DECOMP(0x088D80D4u, gt::game::st_088A3EF0::func_088D80D4, gt::ReturnKind::Word);
GT_DECOMP(0x08905000u, gt::game::st_088A3EF0::func_08905000, gt::ReturnKind::Word);
GT_DECOMP(0x08907634u, gt::game::st_088A3EF0::func_08907634, gt::ReturnKind::Word);
