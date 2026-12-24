// Structured rewrites of functions from 0894F514 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894F514 {

using namespace gt::game::structured;

namespace {

// Builds the stream reader descriptor: its type, the name 0x08D74FDC (static empty string), no limit, and where the value goes.
static void make_reader_r159(Runtime &rt, u32 reader, u32 type, u32 destination) {
    put(rt, reader + 4u, 0x08D74FDCu);
    put(rt, reader + 8u, 0xFFFFFFFFu);
    put(rt, reader + 0xCu, destination);
    put(rt, reader, type);
}

// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string (0x08D74FD0).
static void destroy_reader_r159(Runtime &rt, AllegrexContext &ctx, u32 reader, u32 scratch) {
    const u32 name = word(rt, reader + 4u);
    const u32 header = name - 0xCu;
    put(rt, reader, 0x08CCD990u);
    give(ctx, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {name - 4u, 0xFFFFFFFFu}));
    if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// A ratio in [0, 1] for the record at object+8, from its loads (+0x57C, +0x580, +0x6AC), its signed value at +0x6C4, the table
// entry of object+0xC picked by the flag byte +0x5F8, and the float argument. 1.0 when the loads do not add up to more than zero.
void func_0894F514(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const u32 side = u8_at(rt, record + 0x5F8u);
    const float threshold = float_argument(ctx, 0) + float_of(0x3E0E38E4u);
    float signed_value = float_at(rt, record + 0x6C4u);
    if (side == 0u) signed_value = -signed_value;
    const float rear = float_at(rt, record + 0x580u);
    const float front = float_at(rt, record + 0x57Cu);
    const float total = front + rear;
    const float excess = signed_value - threshold;
    if (total <= 0.0f) {
        give_float(ctx, 1.0f);
        return;
    }
    const float entry = float_at(rt, table + side * 4u + 0x2F0u);
    const float base = float_at(rt, record + 0x6ACu);
    float ratio = (base + psp_mul(rear, entry)) / psp_mul(total, entry) + excess / float_of(0xBFB1C71Du);
    if (1.0f < ratio) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    give_float(ctx, ratio);
}

// For the four wheels of `object`, writes a float pair into the block from 0x08955300: the size pair (+0x28/+0x2C of the data at
// +8) scaled by the axle's factor, mirrored for even wheels, then moved by the offset pair (+0x1C/+0x20), added in front.
void func_0895469C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    for (u32 wheel = 0u; wheel != 4u; ++wheel) {
        const u32 point = call(rt, ctx, 0x08955300u, {object, wheel});
        const u32 axle = table + (wheel >> 1) * 4u;
        const float width = float_at(rt, axle + 0x28u);
        float x = float_at(rt, data + 0x28u) * width;
        float y = width * float_at(rt, data + 0x2Cu);
        if ((wheel & 1u) == 0u) {
            x = -x;
            y = -y;
        }
        put_float(rt, point, x);
        put_float(rt, point + 4u, y);
        const float reach = float_at(rt, axle + 0x10u);
        const float shift_x = float_at(rt, data + 0x1Cu) * reach;
        const float shift_y = reach * float_at(rt, data + 0x20u);
        const float old_x = float_at(rt, point);
        const float old_y = float_at(rt, point + 4u);
        if (wheel < 2u) {
            put_float(rt, point, shift_x + old_x);
            put_float(rt, point + 4u, shift_y + old_y);
        } else {
            put_float(rt, point, old_x - shift_x);
            put_float(rt, point + 4u, old_y - shift_y);
        }
    }
    give(ctx, table + 4u);
}

// Adds `sample` to the ring of 12 words at +0x2C of `object` (position +0x5C, negative while still filling) and stores at +0x24
// three times the sum divided by the number of samples, plus 25 per sample, minus 25.
void func_08958C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sample = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    s32 position = s32_at(rt, object + 0x5Cu);
    u32 sum = 0u;
    s32 samples;
    u32 base;
    if (position < 0) {
        samples = position + 12;
        put(rt, object + static_cast<u32>(samples) * 4u + 0x2Cu, sample);
        for (s32 i = 0; i < samples; ++i) sum += word(rt, object + static_cast<u32>(i) * 4u + 0x30u);
        base = static_cast<u32>(samples) * 25u;
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
    } else {
        put(rt, object + static_cast<u32>(position) * 4u + 0x2Cu, sample);
        for (u32 i = 0u; i != 12u; ++i) sum += word(rt, object + i * 4u + 0x2Cu);
        ++position;
        put(rt, object + 0x5Cu, static_cast<u32>(position));
        if (position >= 12) put(rt, object + 0x5Cu, 0u);
        samples = 12;
        base = 300u;
    }
    const u64 tripled = static_cast<u64>(sum) * 3u;
    const u32 average = call(rt, ctx, 0x08B702B4u,
                             {static_cast<u32>(tripled), static_cast<u32>(tripled >> 32), static_cast<u32>(samples),
                              static_cast<u32>(samples >> 31)});
    const u32 result = base + average - 25u;
    put(rt, object + 0x24u, result);
    give(ctx, result);
}

// Reads one field from the stream (a1) through its virtual +8; the value stays in the frame and is not used.
void func_08970938(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r159(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r159(rt, ctx, reader, frame.at(0u));
}

// Loads a word from the stream (a1) and gives it to 0x08965DF8(object, 2, word); marks flag 0x20 of object+0xE4, and
// the first time sets bits 4-7 of object+0xE0.
void func_08970B80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if ((word(rt, object + 0xE4u) & 0x20u) == 0u) {
        put(rt, object + 0xE0u, with_bit_field(word(rt, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 table = word(rt, stream);
    const u32 reader = frame.at(0x8u);
    make_reader_r159(rt, reader, 0x08CCD978u, frame.at(0x4u));
    call_pointer(rt, ctx, word(rt, table + 8u), {stream, reader, table});
    destroy_reader_r159(rt, ctx, reader, frame.at(0u));
    call(rt, ctx, 0x08965DF8u, {object, 2u, word(rt, frame.at(0x4u))});
    const u32 flags = word(rt, object + 0xE4u) | 0x20u;
    put(rt, object + 0xE4u, flags);
    give(ctx, flags);
}

// Script-binding setup on the object a0: builds a helper object through the virtual at +0x108, swaps the object's +0x38
// holder for a retained new one (0x08965B18), then registers the script names (0x08B8850C, 0x08B87108, 0x08BEEBB4,
// 0x08B878E8) with their handlers.
void func_0897EBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = frame.at(4u);
    const u32 scratch = frame.at(1u);

    // The helper object: the virtual +0x108 fills frame + 4 and runs on the new helper.
    call(rt, ctx, 0x08B85EB8u, {helper, 0x08CA3400u, scratch});
    call_virtual(rt, ctx, self, 0x108u, {self, helper});

    // Tear down the object at frame + 4 (the helper's previous content), unless it is the sentinel.
    const u32 object = word(rt, helper);
    const u32 node = object - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }

    // A retained holder replaces the one at +0x38.
    const u32 replacement = call(rt, ctx, 0x08965B18u);
    if (replacement != 0u) call(rt, ctx, guest::object_retain_weak, {replacement});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, self + 0x38u, replacement);

    // Name/handler registrations, in the order of the original.
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0898307Cu});
    auto bind = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    auto bind_ee = [&](u32 name, u32 handler) { call(rt, ctx, 0x08BEEBB4u, {self, name, 0u, handler}); };
    auto bind2 = [&](u32 name, u32 first, u32 second) { call(rt, ctx, 0x08B878E8u, {self, name, first, second}); };
    bind(0x08CA3498u, 0x0897E9E0u);
    bind(0x08CA34A0u, 0x0897E994u);
    bind_ee(0x08CA34A8u, 0x0897F474u);
    bind2(0x08CA34ACu, 0x0897FDE0u, 0x0897F54Cu);
    bind2(0x08CA34B4u, 0x0897E2D0u, 0x0897E2D8u);
    bind2(0x08CA34BCu, 0x0897FEBCu, 0x0897FEBCu);
    bind2(0x08CA33C8u, 0x0897FFA4u, 0x0897FFA4u);
    bind(0x08CA34C8u, 0x0897E948u);
    bind(0x08CA34D4u, 0x0897E8DCu);
    bind2(0x08CA34E0u, 0x089800E8u, 0x089800E8u);
    bind2(0x08CA34F0u, 0x089801B4u, 0x089801B4u);
    bind2(0x08CA3500u, 0x08980280u, 0x08980280u);
    bind2(0x08CA350Cu, 0x0898037Cu, 0x0898037Cu);
    bind(0x08CA3518u, 0x08980470u);
    bind2(0x08CA3524u, 0x089804F8u, 0x089804F8u);
    bind2(0x08CA352Cu, 0x0898060Cu, 0x0898060Cu);
    bind2(0x08CA3534u, 0x0898071Cu, 0x0898071Cu);
    bind2(0x08CA353Cu, 0x08980870u, 0x08980870u);
    bind2(0x08CA354Cu, 0x0898097Cu, 0x0898097Cu);
    bind2(0x08CA3560u, 0x08980A84u, 0x08980A84u);
    bind2(0x08CA3574u, 0x08980B8Cu, 0x08980B8Cu);
    bind2(0x08CA3580u, 0x08980C94u, 0x08980C94u);
    bind2(0x08CA358Cu, 0x08980D9Cu, 0x08980D9Cu);
    bind2(0x08CA3598u, 0x08980E98u, 0x08980E98u);
    bind2(0x08CA35A0u, 0x08980F94u, 0x08980F94u);
    bind2(0x08CA35A8u, 0x08981120u, 0x08981120u);
    bind2(0x08CA35B0u, 0x08981230u, 0x08981230u);
    bind2(0x08CA35C4u, 0x08981334u, 0x08981334u);
    bind2(0x08CA35D8u, 0x08981438u, 0x08981438u);
    bind2(0x08CA35E8u, 0x0898152Cu, 0x0898152Cu);
    bind2(0x08CA35F8u, 0x08981620u, 0x08981620u);
    bind2(0x08CA3600u, 0x08981718u, 0x08981718u);
    bind2(0x08CA3608u, 0x08981810u, 0x08981810u);
    bind2(0x08CA3618u, 0x08981904u, 0x08981904u);
    bind2(0x08CA3628u, 0x08981A28u, 0x08981A28u);
    bind2(0x08CA3638u, 0x08981B28u, 0x08981B28u);
    bind2(0x08CA3648u, 0x08981C1Cu, 0x08981C1Cu);
    bind2(0x08CA3658u, 0x08981D40u, 0x08981D40u);
    bind2(0x08CA3668u, 0x08981E40u, 0x08981E40u);
    bind2(0x08CA3674u, 0x08981F34u, 0x08981F34u);
    bind2(0x08CA3684u, 0x0898203Cu, 0x0898203Cu);
    bind(0x08CA3690u, 0x0897E884u);
}

} // namespace st_0894F514
} // namespace gt::game

GT_DECOMP(0x0894F514u, gt::game::st_0894F514::func_0894F514, gt::ReturnKind::Float);
GT_DECOMP(0x0895469Cu, gt::game::st_0894F514::func_0895469C, gt::ReturnKind::Word);
GT_DECOMP(0x08958C18u, gt::game::st_0894F514::func_08958C18, gt::ReturnKind::Word);
GT_DECOMP(0x08970938u, gt::game::st_0894F514::func_08970938, gt::ReturnKind::Word);
GT_DECOMP(0x08970B80u, gt::game::st_0894F514::func_08970B80, gt::ReturnKind::Word);
GT_DECOMP(0x0897EBCCu, gt::game::st_0894F514::func_0897EBCC, gt::ReturnKind::Word);
