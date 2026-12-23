// Structured rewrites of functions from 088362AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088362AC {

using namespace gt::game::structured;

namespace {

// A call through a vtable slot: the method at `slot` of the object's table, with v1 holding the table and v0 the method
// (call_pointer leaves the target in v0 before the callee starts).
static u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    return call_pointer(rt, ctx, word(rt, ctx.gpr[3] + slot), arguments);
}

} // namespace

// result (a0), count (a2), source (a3), values (t0). With a positive count reads the four float children of the
// source's array into values+0xC..+0x18 (0 for a missing fourth); otherwise creates four float holders and assigns
// them to the array's children and to result.
void func_088362AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 2));
    const u32 source = argument(ctx, 3);
    const u32 values = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0x10u);
    if (count > 0) {
        call(rt, ctx, 0x08A98674u, {holder, source});
        const auto read_child = [&](u32 offset) {
            const u32 array = word(rt, holder);
            const u32 child = word(rt, word(rt, array + 0x14u) + offset);
            if (child == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B798u});
            call_slot(rt, ctx, child, 0x54u, {child});
            return call_float(rt, ctx, 0x08A5BB7Cu, {0x08C9B798u});
        };
        put_float(rt, values + 0xCu, read_child(0u));
        put_float(rt, values + 0x10u, read_child(4u));
        put_float(rt, values + 0x14u, read_child(8u));
        const u32 array = word(rt, holder);
        if (array == 0u) call(rt, ctx, guest::null_object_check, {0x08C9B7F0u});
        const u32 first = word(rt, array + 0x14u);
        const u32 last = word(rt, array + 0x18u);
        float fourth = 0.0f;
        if (static_cast<u32>(static_cast<s32>(last - first) >> 2) >= 4u) fourth = read_child(0xCu);
        put_float(rt, values + 0x18u, fourth);
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {holder, 4u});
    const auto assign = [&](u32 target, u32 temporary) {
        if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
        call(rt, ctx, guest::holder_destroy, {temporary});
    };
    const auto make = [&](u32 temporary, float value) {
        call(rt, ctx, guest::new_float_object, {temporary}, {value});
    };
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0xCu);
        const u32 target = word(rt, array + 0x14u);
        make(frame.at(0xCu), value);
        assign(target, frame.at(0xCu));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x10u);
        const u32 target = word(rt, array + 0x14u) + 4u;
        make(frame.at(0x8u), value);
        assign(target, frame.at(0x8u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x14u);
        const u32 target = word(rt, array + 0x14u) + 8u;
        make(frame.at(0x4u), value);
        assign(target, frame.at(0x4u));
    }
    {
        const u32 array = word(rt, holder);
        const float value = float_at(rt, values + 0x18u);
        const u32 target = word(rt, array + 0x14u) + 0xCu;
        make(frame.at(0x0u), value);
        assign(target, frame.at(0x0u));
    }
    if (result != holder) call(rt, ctx, guest::holder_reset, {result, word(rt, holder)});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Builds the car of entry a2 of the data a1 for the object a0 (a3 = context for the callees, t0 = car table, t1 = owner of
// the parts, t2 = mode): sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
void func_088921E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 header = argument(ctx, 1);
    const u32 entry_offset = argument(ctx, 2) * 32u;
    const u32 context = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const u32 owner = argument(ctx, 5);
    const u32 mode = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    const u32 parameter = frame.at(0x0u);
    const u32 item = frame.at(0x8u);
    const u32 entry = __builtin_bswap32(word(rt, header + 0xDCu)) + entry_offset;

    call(rt, ctx, 0x088A79ACu, {parameter, 0u, entry_offset});
    const u32 found = call(rt, ctx, 0x088DCD28u, {table, context});
    call(rt, ctx, 0x088A6DE4u, {parameter, __builtin_bswap32(word(rt, entry + 4u))});
    if (mode != 0u) {
        call(rt, ctx, guest::deep_copy, {found + 8u, parameter});
        call(rt, ctx, 0x088A1A3Cu, {word(rt, object + 0x90u), context, parameter, 0u});
    } else {
        call(rt, ctx, 0x088A4068u, {found, parameter});
    }

    const u32 items = __builtin_bswap32(word(rt, entry + 0x14u));
    u32 source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call(rt, ctx, 0x08897B8Cu, {item});
        const u32 value = word(rt, source);
        const u64 code = call_wide(rt, ctx, guest::car_code, {parameter});
        call(rt, ctx, 0x08897F60u, {item, __builtin_bswap32(value), static_cast<u32>(code), static_cast<u32>(code >> 32)});
        if (mode != 0u) {
            call(rt, ctx, 0x08897470u, {part + 0x20u, item});
        } else {
            call(rt, ctx, 0x088981E0u, {part, item});
        }
        call(rt, ctx, 0x088978B4u, {item});
        source += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = __builtin_bswap32(word(rt, entry + 8u));
        call(rt, ctx, 0x088A13F4u, {word(rt, object + 0x90u), context, value});
        call(rt, ctx, 0x088DD714u, {table, context, context});
    }
    call(rt, ctx, 0x088A2240u, {word(rt, object + 0x90u), context, __builtin_bswap32(word(rt, entry + 8u))});
    if (word(rt, header + 0xE4u) != 0u) {
        const u32 flag = word(rt, header + 0x68u);
        const u32 value = __builtin_bswap32(word(rt, entry + 0xCu));
        call(rt, ctx, 0x088DA7ACu, {word(rt, object + 0x8Cu), context, value, flag != 0u ? 1u : 0u});
    }

    u32 record = items;
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        const u32 value = __builtin_bswap32(word(rt, record + 4u));
        call_slot(rt, ctx, part, 0x70u, {part, context, value});
        record += 0x10u;
    }
    give(ctx, 0u);
    call(rt, ctx, 0x088A7548u, {parameter, context, static_cast<u32>(index)});
}

// Prepares the object a0 for a1 bytes with parameter a2: 0x08939F4C runs first; when word(a0 + 0x10) is zero the offset
// (a1 - a1 % 8 + 0x18) is stored at +0xC and a buffer of offset * a2 bytes is allocated (0x08B35DA0) into +0x10, with
// a1 at +4 and a2 at +8. Then 0x08939F54 and the tail call to 0x0893A2AC.
void func_0893A31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 length = signed_of(argument(ctx, 1));
    const u32 param = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08939F4Cu, {object});
        const u32 offset = static_cast<u32>(length - (length < 0 ? length + 7 : length) / 8 * 8 + 0x18);
        if (word(rt, object + 0x10u) == 0u) {
            put(rt, object + 0xCu, offset);
            const u32 buffer = call(rt, ctx, 0x08B35DA0u, {offset * param});
            put(rt, object + 0x10u, buffer);
            put(rt, object + 4u, argument(ctx, 1));
            put(rt, object + 8u, param);
        }
        call(rt, ctx, 0x08939F54u, {object});
    }
    tail_call(ctx, 0x0893A2ACu, {object});
}

} // namespace st_088362AC
} // namespace gt::game

GT_DECOMP(0x088362ACu, gt::game::st_088362AC::func_088362AC, gt::ReturnKind::Void);
GT_DECOMP(0x088921E0u, gt::game::st_088362AC::func_088921E0, gt::ReturnKind::Word);
GT_DECOMP(0x0893A31Cu, gt::game::st_088362AC::func_0893A31C, gt::ReturnKind::Word);
