// Structured rewrites of functions from 08AAEB30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAEB30 {

using namespace gt::game::structured;

namespace {

// Shared body of 0x08AAEB30 and 0x08AAEBF0.
static void construct_handle_object_603(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handle = argument(ctx, 1);
    const u32 member_source = argument(ctx, 2);
    const u32 field_14 = argument(ctx, 3);
    const u32 other_source = argument(ctx, 4);
    const u32 field_1C = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A5B828u, {object});
    put(rt, object, 0x08CD55E8u);
    const u32 target = word(rt, handle);
    put(rt, object + 0xCu, target);
    give(ctx, target);
    if (target != 0u) call(rt, ctx, guest::object_retain_weak, {target, target});
    call(rt, ctx, 0x08A6972Cu, {object + 0x10u, member_source});
    put(rt, object + 0x14u, field_14);
    call(rt, ctx, 0x08B88F44u, {object + 0x18u, other_source});
    put(rt, object + 0x1Cu, field_1C);
    put8(rt, object + 0x20u, 0u);
}

} // namespace

// Constructor (vtable 0x08CD55E8): a0 object, a1 handle whose pointer goes to +0xC (weak retain), a2 copied into +0x10,
// a3 to +0x14, t0 copied into +0x18, t1 to +0x1C; the byte +0x20 is cleared.
void func_08AAEB30(Runtime &rt, AllegrexContext &ctx) {
    construct_handle_object_603(rt, ctx);
}

// Constructor, same code as 0x08AAEB30: a0 object, a1 handle, a2 and t0 copied into members, a3 and t1 stored as they are.
void func_08AAEBF0(Runtime &rt, AllegrexContext &ctx) {
    construct_handle_object_603(rt, ctx);
}

// Reads a code from the object a0; after a 0xD it reads the next one, hands it to 0x08A70D40 unless it is 0xA, and counts
// it as 0xA. Each 0xA increments the counter at +0x24. Returns the code.
void func_08AB2B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 code = call(rt, ctx, 0x08A7107Cu, {object});
    if (code == 0xDu) {
        give(ctx, 0xDu);
        const u32 next = call(rt, ctx, 0x08A7107Cu, {object});
        if (next != 0xAu) call(rt, ctx, 0x08A70D40u, {object, next, 0xAu});
        code = 0xAu;
    }
    if (code == 0xAu) put(rt, object + 0x24u, word(rt, object + 0x24u) + 1u);
    give(ctx, code);
}

// Runs 0x08A70EC8 on a0 with the data at 0x08CF6ED8, then continues in 0x08AB2CD4(a0, a1).
void func_08AB2D80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A70EC8u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08AB2CD4u, {object, source});
}

// Iterator step on a0: the 64-bit result of virtual +0x40 of entry [+0x2C] of the table +0x28 (0 when the entry is null or
// the index is not below +0x24); the index is incremented.
void func_08AB3690(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index = word(rt, object + 0x2Cu);
    const u32 entry = word(rt, word(rt, object + 0x28u) + index * 4u);
    u32 low = 0u, high = 0u;
    if (entry != 0u && signed_of(index) < s32_at(rt, object + 0x24u)) {
        low = call_virtual(rt, ctx, entry, 0x40u, {entry, index, 0u, 0u});
        high = given_high(ctx);
        index = word(rt, object + 0x2Cu);
    }
    put(rt, object + 0x2Cu, index + 1u);
    give_pair(ctx, low, high);
}

// Iterator step on a0: calls virtual +0x54 of entry [+0x2C] of the table +0x28 when it is set and the index is below +0x24,
// then increments the index and returns it. f0 is cleared first.
void func_08AB370C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give_float(ctx, 0.0f);
    u32 index = word(rt, object + 0x2Cu);
    const u32 entry = word(rt, word(rt, object + 0x28u) + index * 4u);
    if (entry != 0u && signed_of(index) < s32_at(rt, object + 0x24u)) {
        call_virtual(rt, ctx, entry, 0x54u, {entry, index});
        index = word(rt, object + 0x2Cu);
    }
    put(rt, object + 0x2Cu, index + 1u);
    give(ctx, index + 1u);
}

// Iterator step on a0: the 64-bit result of virtual +0x58 of entry [+0x2C] of the table +0x28 (0 when the entry is null or
// the index is not below +0x24); the index is incremented.
void func_08AB3774(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index = word(rt, object + 0x2Cu);
    const u32 entry = word(rt, word(rt, object + 0x28u) + index * 4u);
    u32 low = 0u, high = 0u;
    if (entry != 0u && signed_of(index) < s32_at(rt, object + 0x24u)) {
        const u32 table = word(rt, entry);
        const u32 method = word(rt, table + 0x58u);
        give_pair(ctx, table, entry);  // what a method that returns nothing hands back
        low = call(rt, ctx, method, {entry, method, 0u, 0u});
        high = given_high(ctx);
        index = word(rt, object + 0x2Cu);
    }
    put(rt, object + 0x2Cu, index + 1u);
    give_pair(ctx, low, high);
}

// Runs 0x08A76AB4 on a0 with the data at 0x08CF6ED8, then continues in 0x08AB3EB4(a0, a1).
void func_08AB3FC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A76AB4u, {object, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x08AB3EB4u, {object, source});
}

// Makes the string at a0 (empty at first) from part a2 of a1: the 8-byte [first, end) entries at +0x1C (count +0x18) cut
// the string at +0x24. Returns a0.
void func_08AB4090(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 empty_header = 0x08D74FD0u;
    put(rt, result, empty_header + 0xCu);
    if (signed_of(index) < s32_at(rt, source + 0x18u)) {
        const u32 entry = word(rt, source + 0x1Cu) + index * 8u;
        const u32 length = word(rt, word(rt, source + 0x24u) - 0xCu);
        const u32 first = word(rt, entry);
        const u32 size = word(rt, entry + 4u) - first;
        const u32 whole = source + 0x24u;
        if (length < first) call(rt, ctx, 0x08B5AEDCu, {0x08CB3D90u, whole, first, size});
        const u32 text = frame.at(0x4u);
        call(rt, ctx, 0x08B8D96Cu, {text, whole, first, size});
        call(rt, ctx, 0x08B855E0u, {result, text});
        const u32 data = word(rt, text);
        const u32 header = data - 0xCu;
        if (header != empty_header) {
            const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
            if (references <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    give(ctx, result);
}

// Destructor of the object a0 (vtable 0x08CD4A58): releases the string at +0x24, then 0x08B1E9F0 on +0x14 and the base
// 0x08A780B0.
void func_08AB4724(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 0x24u);
    const u32 header = data - 0xCu;
    const u32 empty_header = 0x08D74FD0u;
    put(rt, object, 0x08CD4A58u);
    give(ctx, empty_header);
    if (header != empty_header) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x08B1E9F0u, {object + 0x14u});
    call(rt, ctx, 0x08A780B0u, {object});
}

// Scales a matrix given as arrays of column pointers (a0 source, a1 target, a2 columns, a3 rows) by f12; t0 and t1 are the
// row strides of source and target in floats.
void func_08AB8B10(Runtime &rt, AllegrexContext &ctx) {
    u32 sources = argument(ctx, 0);
    u32 targets = argument(ctx, 1);
    const s32 columns = signed_of(argument(ctx, 2));
    const s32 rows = signed_of(argument(ctx, 3));
    const u32 source_step = argument(ctx, 4) * 4u;
    const u32 target_step = argument(ctx, 5) * 4u;
    const float scale = float_argument(ctx, 0);
    for (s32 column = 0; column < columns; ++column) {
        u32 source = word(rt, sources);
        u32 target = word(rt, targets);
        for (s32 row = 0; row < rows; ++row) {
            put_float(rt, target, psp_mul(float_at(rt, source), scale));
            source += source_step;
            target += target_step;
        }
        sources += 4u;
        targets += 4u;
    }
}

// Meter update: a0 levels, a1 column pointers, a2 columns, a3 samples, t0 stride in floats. Each level becomes a quarter of
// the column's square sum plus 3/4 of itself; t1 gets the peak magnitude, t2 the root of the levels' sum / (a2 * a3).
void func_08AB8C44(Runtime &rt, AllegrexContext &ctx) {
    u32 levels = argument(ctx, 0);
    u32 columns = argument(ctx, 1);
    const s32 column_count = signed_of(argument(ctx, 2));
    const s32 sample_count = signed_of(argument(ctx, 3));
    const u32 stride = argument(ctx, 4) * 4u;
    const u32 peak_out = argument(ctx, 5);
    const u32 rms_out = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    float lowest = 0.0f;
    float highest = 0.0f;
    float level_sum = 0.0f;
    for (s32 column = 0; column < column_count; ++column) {
        u32 track = word(rt, columns);
        float square_sum = 0.0f;
        for (s32 sample = 0; sample < sample_count; ++sample) {
            const float value = float_at(rt, track);
            track += stride;
            square_sum += value * value;
            if (!(lowest < value)) lowest = value;
            if (highest < value) highest = value;
        }
        const float level = square_sum * 0.25f + float_at(rt, levels) * 0.75f;
        put_float(rt, levels, level);
        level_sum += level;
        columns += 4u;
        levels += 4u;
    }
    float peak = std::fabs(highest);
    const float low_magnitude = std::fabs(lowest);
    if (peak < low_magnitude) peak = low_magnitude;
    put_float(rt, peak_out, peak);
    const s32 total = signed_of(static_cast<u32>(column_count) * static_cast<u32>(sample_count));
    const float mean = level_sum / static_cast<float>(total);
    put_float(rt, rms_out, call_float(rt, ctx, 0x08B49D7Cu, {}, {mean}));
}

} // namespace st_08AAEB30
} // namespace gt::game

GT_DECOMP(0x08AAEB30u, gt::game::st_08AAEB30::func_08AAEB30, gt::ReturnKind::Word);
GT_DECOMP(0x08AAEBF0u, gt::game::st_08AAEB30::func_08AAEBF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB2B50u, gt::game::st_08AAEB30::func_08AB2B50, gt::ReturnKind::Word);
GT_DECOMP(0x08AB2D80u, gt::game::st_08AAEB30::func_08AB2D80, gt::ReturnKind::Void);
GT_DECOMP(0x08AB3690u, gt::game::st_08AAEB30::func_08AB3690, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AB370Cu, gt::game::st_08AAEB30::func_08AB370C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3774u, gt::game::st_08AAEB30::func_08AB3774, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AB3FC0u, gt::game::st_08AAEB30::func_08AB3FC0, gt::ReturnKind::Void);
GT_DECOMP(0x08AB4090u, gt::game::st_08AAEB30::func_08AB4090, gt::ReturnKind::Word);
GT_DECOMP(0x08AB4724u, gt::game::st_08AAEB30::func_08AB4724, gt::ReturnKind::Word);
GT_DECOMP(0x08AB8B10u, gt::game::st_08AAEB30::func_08AB8B10, gt::ReturnKind::Void);
GT_DECOMP(0x08AB8C44u, gt::game::st_08AAEB30::func_08AB8C44, gt::ReturnKind::Void);
