// Structured rewrites of functions from 08B07630 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07630_r409 {

using namespace gt::game::structured;

// Debug dump of `count` (a1) records of 0x70 bytes at `records` (a0): header lines, pairwise sums of matching id fields
// (low 10 bits at +0x6C for rows, top 10 bits for columns, each compared with the opposite field) formatted by
// 0x08B70F28, then the float at each record+0x64; strings come from 0x08CB4B14..0x08CB4B34.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x0u), records);
    call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
    if (count > 0) {
        u32 row = records;
        for (s32 rows = 0; rows != count; ++rows) {
            call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
            u32 column = records;
            for (s32 columns = 0; columns != count; ++columns) {
                u32 own = word(rt, row + 0x6Cu);
                u32 other = word(rt, column + 0x6Cu);
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = part + total;
                }
                if ((own >> 12) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0x24u});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == (other >> 12)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0x24u});
                    total = total + part;
                }
                const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {total});
                column += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
            }
            call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
            row += 0x70u;
        }
    }
    call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
    if (count > 0) {
        u32 record = records;
        for (s32 index = 0; index != count; ++index) {
            const float value = float_at(rt, record + 0x64u);
            const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {value});
            record += 0x70u;
            call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

// Copies structure a1 into a0: scalar fields, the part at +0x10 via 0x08B09298, the word +0x40, 0xA0 bytes from +0x44,
// 0xC0 bytes from +0xE4 and the word +0x1A8; returns that last word.
void func_08B08B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    put8(rt, destination + 8u, u8_at(rt, source + 8u));
    put(rt, destination, word(rt, source));
    put(rt, destination + 4u, word(rt, source + 4u));
    put8(rt, destination + 9u, u8_at(rt, source + 9u));
    put8(rt, destination + 0xAu, u8_at(rt, source + 0xAu));
    put(rt, destination + 0xCu, word(rt, source + 0xCu));
    put8(rt, destination + 0x38u, static_cast<u32>(s8_at(rt, source + 0x38u)));
    put8(rt, destination + 0x39u, static_cast<u32>(s8_at(rt, source + 0x39u)));
    put8(rt, destination + 0x3Au, static_cast<u32>(s8_at(rt, source + 0x3Au)));
    put16(rt, destination + 0x1A4u, u16_at(rt, source + 0x1A4u));
    put16(rt, destination + 0x3Cu, static_cast<u32>(s16_at(rt, source + 0x3Cu)));
    call(rt, ctx, 0x08B09298u, {destination + 0x10u, source + 0x10u});
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    for (u32 offset = 0u; offset < 0xA0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0x44u + offset + part * 4u, word(rt, source + 0x44u + offset + part * 4u));
    }
    for (u32 offset = 0u; offset < 0xC0u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + 0xE4u + offset + part * 4u, word(rt, source + 0xE4u + offset + part * 4u));
    }
    const u32 last = word(rt, source + 0x1A8u);
    put(rt, destination + 0x1A8u, last);
    give(ctx, last);
}

// Handles an owner record (kind at +4) for arg: kind 1 calls 0x08B0980C and, when the text at +0x14 matches 0x08B089D4, 0x08B08D30;
// kind 2 resolves arg through 0x08B0980C/0x08B08898 and posts 0x08B30660; other kinds skip straight to the post. In all cases
// 0x08B09538 is called with a 0x20-byte record on the stack. v0 is left by the last call (0 on the early exits).
void func_08B0A1F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind = word(rt, owner + 0x4u);
    bool post = false;
    if (kind == 1u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 text = word(rt, owner + 0x14u);
        give(ctx, text);
        if (text != 0u) {
            const u32 expected = word(rt, owner + 0x10u);
            const u32 r = call(rt, ctx, 0x08B089D4u, {q});
            if (expected == r) {
                call(rt, ctx, 0x08B08D30u, {q, text});
                post = true;
            }
        }
    } else if (kind == 2u) {
        const u32 q = call(rt, ctx, 0x08B0980Cu, {arg});
        const u32 found = call(rt, ctx, 0x08B08898u, {q});
        if (found != 0u) {
            const u32 service = call(rt, ctx, 0x08B09A04u, {arg});
            const u32 f2 = word(rt, owner + 0x8u);
            const u32 f3 = word(rt, owner + 0xCu);
            const u32 f1 = word(rt, found);
            const u32 r = call(rt, ctx, 0x08B089D4u, {found});
            put(rt, frame.at(0x0u), 0u);
            put(rt, frame.at(0x4u), 0u);
            call(rt, ctx, 0x08B30660u, {service, arg, f2, f3, f1, r, 1u, 1u});
            post = true;
        }
    } else {
        post = true;
    }
    if (post) {
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x24u), owner);
        put(rt, frame.at(0x10u), 0x20u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
    }
}

} // namespace st_08B07630_r409
} // namespace gt::game

GT_DECOMP(0x08B07FB4u, gt::game::st_08B07630_r409::func_08B07FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B08B60u, gt::game::st_08B07630_r409::func_08B08B60, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A1F0u, gt::game::st_08B07630_r409::func_08B0A1F0, gt::ReturnKind::Word);
