// shape_batch_24: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_v2.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_24 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Looks for the polygon edge run that contains the point: walks the index list, tests the point against each
// triangle's box and winding, and on a hit writes the edge's plane to `out`. Returns the id given in t0, else -1.
void func_088FA8AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 point = ctx.gpr[6];
    const u32 direction = ctx.gpr[7];
    const u32 id = ctx.gpr[8];
    GuestFrame frame(ctx, 0xC0u);
    const float negated_x = -float_at(rt, direction);
    const float z = float_at(rt, direction + 8u);
    put(rt, frame.at(0x4u), direction);
    put_float(rt, frame.at(0x38u), z);
    put_float(rt, frame.at(0x3Cu), negated_x);
    put_float(rt, frame.at(0x30u), z);
    put_float(rt, frame.at(0x34u), negated_x);
    const u32 list = word(rt, self + 4u);
    put(rt, frame.at(0x10u), id);
    put(rt, frame.at(0x14u), id);
    call(rt, ctx, 0x088FAD1Cu, {frame.at(0x60u), list, frame.at(0x10u), direction, id});
    const u32 vertices = word(rt, frame.at(0x60u));
    u32 cursor = word(rt, frame.at(0x64u));
    const u32 end = word(rt, frame.at(0x68u));
    put(rt, frame.at(0x18u), vertices);
    put(rt, frame.at(0x1Cu), cursor);
    put(rt, frame.at(0x20u), end);
    u32 result = 0xFFFFFFFFu;
    while (cursor < end && vertices != 0u) {
        const s32 index = static_cast<std::int16_t>(rt.memory().load16(cursor));
        cursor += 2u;
        const u32 first = vertices + (static_cast<u32>(index) << 4);
        const s32 link = static_cast<std::int16_t>(rt.memory().load16(first + 0xCu));
        u32 second = first + 0x10u;
        if (link < 0) second += static_cast<u32>(link) << 4;
        const float point_z = float_at(rt, point + 8u);
        const float point_x = float_at(rt, point);
        const float first_z = float_at(rt, first + 8u);
        const float second_x = float_at(rt, second);
        const float second_z = float_at(rt, second + 8u);
        const float first_x = float_at(rt, first);
        put_float(rt, frame.at(0x44u), first_z - point_z);
        put_float(rt, frame.at(0x40u), first_x - point_x);
        put_float(rt, frame.at(0x48u), second_x - point_x);
        put_float(rt, frame.at(0x4Cu), second_z - point_z);
        call(rt, ctx, 0x08BBBE54u, {frame.at(0x40u), frame.at(0x30u)});
        const u32 low = ctx.gpr[2];
        const u32 high = ctx.gpr[3];
        put(rt, frame.at(0x70u), low);
        put(rt, frame.at(0x74u), high);
        put(rt, frame.at(0x8u), low);
        put(rt, frame.at(0xCu), high);
        call(rt, ctx, 0x08BBBF50u, {frame.at(0x50u), low, high});
        const float along_high = float_at(rt, frame.at(0x54u));
        const float along_low = float_at(rt, frame.at(0x50u));
        const float across_low = float_at(rt, frame.at(0x58u));
        const float along = along_low + along_high;
        const float across = across_low + float_at(rt, frame.at(0x5Cu));
        if (0.0f < along || across < 0.0f) continue;
        float cross = psp_mul(float_at(rt, frame.at(0x40u)), float_at(rt, frame.at(0x4Cu)));
        cross -= psp_mul(float_at(rt, frame.at(0x44u)), float_at(rt, frame.at(0x48u)));
        if (0.0f < cross) continue;
        const float end_x = float_at(rt, second);
        const float start_z = float_at(rt, first + 8u);
        const float end_z = float_at(rt, second + 8u);
        const float start_x = float_at(rt, first);
        put_float(rt, frame.at(0x28u), 0.0f);
        put_float(rt, frame.at(0x24u), end_z - start_z);
        put_float(rt, frame.at(0x2Cu), start_x - end_x);
        const u32 length = call(rt, ctx, 0x08BBBE8Cu, {frame.at(0x24u)});
        put(rt, frame.at(0x0u), length);
        call(rt, ctx, 0x08BBBEF8u, {frame.at(0x24u), length});
        const float normal_z = float_at(rt, frame.at(0x2Cu));
        const float normal_x = float_at(rt, frame.at(0x24u));
        const float normal_y = float_at(rt, frame.at(0x28u));
        put_float(rt, out + 8u, normal_z);
        put_float(rt, out, normal_x);
        put_float(rt, out + 4u, normal_y);
        const float base_z = float_at(rt, first + 8u);
        const float base_x = float_at(rt, first);
        put_float(rt, out + 0x18u, 0.0f);
        const float z_term = psp_mul(normal_z, base_z);
        const float x_term = psp_mul(normal_x, base_x);
        put_float(rt, out + 0x14u, 0.5f);
        put_float(rt, out + 0x10u, 0.5f);
        put_float(rt, out + 0xCu, -(x_term + z_term));
        result = id;
        break;
    }
    ctx.gpr[2] = result;
}

// Task loop: while a request is pending, formats its name, opens it through the factory object and lets the
// object register and run the result; loops until the done flag at +0x10C is set.
void func_08A14B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xD0u);
    call(rt, ctx, 0x089C9C34u, {frame.at(0xCu)});
    u32 context = word(rt, frame.at(0xCu));
    if (context == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9A60u});
    const u32 factory = call(rt, ctx, 0x089C4FD4u, {context});
    rt.memory().store8(self + 0x10Cu, 0u);
    do {
        call(rt, ctx, 0x08B28C44u, {self + 0xD8u});
        if (word(rt, self + 0x108u) != 0u) {
            call(rt, ctx, word(rt, word(rt, factory) + 0x12Cu), {factory});
            call(rt, ctx, 0x089B4108u, {frame.at(0x10u)});
            call(rt, ctx, 0x08B3767Cu,
                 {frame.at(0x14u), 0x80u, 0x08CA9B18u, self + 0x10Du, self + 0x18Du, self + 0x18Du});
            context = word(rt, frame.at(0xCu));
            if (context == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9A60u});
            call(rt, ctx, 0x08B85EB8u, {frame.at(0x8u), frame.at(0x14u), frame.at(0x1u)});
            const u32 opened = call(rt, ctx, 0x089C9F24u, {context, frame.at(0x10u), frame.at(0x8u), 1u});
            const u32 text = word(rt, frame.at(0x8u));
            if (text - 0xCu != 0x08D74FD0u) {
                const u32 left = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0x0u)});
            }
            if (opened != 0u) {
                u32 object = word(rt, frame.at(0x10u));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9B24u});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x158u), {object, factory});
                call(rt, ctx, 0x0897BC08u, {factory});
                object = word(rt, frame.at(0x10u));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9B24u});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x15Cu), {object, factory});
                context = word(rt, frame.at(0xCu));
                if (context == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9A60u});
                call(rt, ctx, 0x089C5A28u, {context, frame.at(0x10u), 1u});
                call(rt, ctx, 0x089B395Cu, {frame.at(0x4u), 0x08CF6ED8u});
                call(rt, ctx, 0x08A5BAD8u, {frame.at(0x10u), word(rt, frame.at(0x4u))});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
            }
            call_indirect(rt, ctx, word(rt, word(rt, factory) + 0x130u), {factory});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        }
        call(rt, ctx, 0x08B34888u, {self + 0xACu});
        put(rt, self + 0x108u, 0u);
        call(rt, ctx, 0x08B34CA0u, {self + 0xACu});
        call(rt, ctx, 0x08B34B24u, {self + 0xACu});
    } while (rt.memory().load8(self + 0x10Cu) == 0u);
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
}

// Static initialiser (priority 0xFFFF, initialise): constructs the unit's object and registers ten named entries.
void func_08A19834(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x0897D534u, {0x08CF6298u, 0x08CA9D1Cu, 0x08A1A08Cu, 0x08A19F24u});
    const auto add = [&](u32 entry, u32 name, u32 pair, u32 slot) {
        const u32 second = word(rt, pair + 4u);
        const u32 first = word(rt, pair);
        put(rt, frame.at(slot), first);
        put(rt, frame.at(slot + 4u), second);
        call(rt, ctx, 0x08C18EB0u, {entry, name, frame.at(slot), 0x08CF6298u, first, second});
    };
    add(0x08CF633Cu, 0x08CA9D2Cu, 0x08C8E418u, 0x48u);
    add(0x08CF632Cu, 0x08CA9D38u, 0x08C8E410u, 0x40u);
    add(0x08CF631Cu, 0x08CA9D44u, 0x08C8E408u, 0x38u);
    add(0x08CF630Cu, 0x08CA9D54u, 0x08C8E400u, 0x30u);
    add(0x08CF62FCu, 0x08CA9D60u, 0x08C8E3F8u, 0x28u);
    add(0x08CF62ECu, 0x08CA9D68u, 0x08C8E3F0u, 0x20u);
    add(0x08CF62DCu, 0x08CA9D70u, 0x08C8E3E8u, 0x18u);
    add(0x08CF62CCu, 0x08CA9D78u, 0x08C8E3E0u, 0x10u);
    add(0x08CF62BCu, 0x08CA9D7Cu, 0x08C8E3D8u, 0x8u);
    add(0x08CF62ACu, 0x08CA9D88u, 0x08C8E3D0u, 0x0u);
}

// Deleting destructor of a container of lists: empties each list with its own routine, frees its storage and
// finally the object. `self` is in a1.
void func_08C4AA0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (self == 0u) return;
    const auto release = [&](u32 field) {
        const u32 storage = word(rt, field);
        if (storage != 0u) call(rt, ctx, 0x08B35254u, {storage});
    };
    const auto erase = [&](u32 routine, u32 field, u32 slot) {
        const u32 begin = word(rt, field);
        const u32 end = word(rt, field + 4u);
        call(rt, ctx, routine, {begin, end, frame.at(slot)});
        release(field);
    };
    // A small header (self-linking halfwords and a count) reset before its list is torn down.
    const auto reset = [&](u32 header) {
        put(rt, header + 4u, 0u);
        rt.memory().store16(header + 2u, 0xFFFFu);
        rt.memory().store16(header, 0xFFFFu);
    };
    const auto clear = [&](u32 unlink, u32 destroy, u32 field, u32 slot) {
        const u32 begin = word(rt, field);
        const u32 end = word(rt, field + 4u);
        call(rt, ctx, unlink, {field, begin, end});
        erase(destroy, field, slot);
    };
    erase(0x08C499B0u, self + 0xECu, 0xAu);
    erase(0x08C498D4u, self + 0xE0u, 0x9u);
    erase(0x08C498C4u, self + 0xD4u, 0x8u);
    erase(0x08C498B4u, self + 0xC8u, 0x7u);
    erase(0x08BBB838u, self + 0xA8u, 0x6u);
    reset(self + 0x88u);
    clear(0x08C49D08u, 0x08C49F14u, self + 0x7Cu, 0x5u);
    reset(self + 0x6Cu);
    clear(0x08C49C28u, 0x08C49E40u, self + 0x60u, 0x4u);
    reset(self + 0x50u);
    clear(0x08C49B00u, 0x08C49EB8u, self + 0x44u, 0x3u);
    erase(0x08C499ECu, self + 0x38u, 0x2u);
    erase(0x08C499B0u, self + 0x2Cu, 0x1u);
    rt.memory().store16(self + 0xEu, 0xFFFFu);
    put(rt, self + 0x10u, 0u);
    const u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    rt.memory().store16(self + 0xCu, 0xFFFFu);
    call(rt, ctx, 0x08C49A28u, {self, begin, end});
    erase(0x08C49F64u, self, 0x0u);
    call(rt, ctx, 0x08B64654u, {self});
}

// With a positive count reads four float values from the source's children into out+0xC..+0x18 (0 for a missing
// fourth); otherwise builds an array of the four floats and assigns them to the source's children and `result`.
void func_088362AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 source = ctx.gpr[7];
    const u32 values = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = frame.at(0x10u);
    if (count > 0) {
        call(rt, ctx, 0x08A98674u, {holder, source});
        const auto read = [&](u32 offset) {
            const u32 child = word(rt, word(rt, word(rt, holder) + 0x14u) + offset);
            if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B798u});
            call_indirect(rt, ctx, word(rt, word(rt, child) + 0x54u), {child});
            return ctx.fpr[0];
        };
        put_float(rt, values + 0xCu, read(0u));
        put_float(rt, values + 0x10u, read(4u));
        put_float(rt, values + 0x14u, read(8u));
        const u32 array = word(rt, holder);
        if (array == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B7F0u});
        const u32 first = word(rt, array + 0x14u);
        const u32 last = word(rt, array + 0x18u);
        float fourth = 0.0f;
        if (static_cast<u32>(static_cast<s32>(last - first) >> 2) >= 4u) fourth = read(0xCu);
        put_float(rt, values + 0x18u, fourth);
        call(rt, ctx, 0x08A5B9ECu, {holder});
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {holder, 4u});
    const auto assign = [&](u32 target, u32 temporary) {
        if (target != temporary) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, temporary)});
        call(rt, ctx, 0x08A5B9ECu, {temporary});
    };
    const auto make = [&](u32 temporary, float value) {
        const GuestResult made = call_guest(rt, ctx, 0x08A87EECu, {temporary}, {value});
        ctx.gpr[2] = made.v0;
        ctx.gpr[3] = made.v1;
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
    if (result != holder) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, holder)});
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// Script binding: resolves the target object, reads a 64-bit argument (a number or a name) and applies it, then
// lets up to two optional listeners from the argument array contribute.
void func_0884ED44(Runtime &rt, AllegrexContext &ctx) {
    const u32 incoming = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 arguments = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    call(rt, ctx, 0x0884D660u, {frame.at(0x4u), incoming});
    const u32 handle = word(rt, frame.at(0x4u));
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D198u});
    const u32 target = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08897574u, {target, 1u});

    u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
    const u32 kind = call(rt, ctx, 0x08A6BF34u, {});
    const u32 matches = call(rt, ctx, 0x08A76F20u, {value, kind});
    value = word(rt, arguments);

    const auto listener = [&](u32 slot, u32 routine) {
        const u32 object = word(rt, arguments + slot);
        if (object == 0u) return;
        const u32 reported = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        call(rt, ctx, routine, {target, reported});
    };
    // Releases a temporary string (its refcounted header sits 12 bytes before the text).
    const auto drop = [&](u32 text) {
        if (text - 0xCu == 0x08D74FD0u) {
            ctx.gpr[2] = 0x08D74FD0u;
            return;
        }
        const u32 left = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0x0u)});
    };

    u32 low;
    u32 high;
    if (matches == 0u) {
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
        low = call_indirect(rt, ctx, word(rt, word(rt, value) + 0x50u), {value});
        high = ctx.gpr[3];
    } else {
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
        call_indirect(rt, ctx, word(rt, word(rt, value) + 0xCu), {frame.at(0x8u), value});
        low = call(rt, ctx, 0x08930308u, {word(rt, frame.at(0x8u))});
        high = ctx.gpr[3];
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            ctx.gpr[2] = static_cast<u32>(count < 3);
            if (count != 1) listener(4u, 0x08897290u);
            if (count >= 3) listener(8u, 0x088970ECu);
            drop(word(rt, frame.at(0x8u)));
            return;
        }
        drop(word(rt, frame.at(0x8u)));
    }
    call(rt, ctx, 0x08897190u, {target, ctx.gpr[5], low, high});
    ctx.gpr[2] = 1u;
    if (count != 1) listener(4u, 0x08897290u);
}

// Releases slot `index` of a race: stops its two sounds and views, frees its car entry, resets the HUD state and
// clears every entry that referred to the slot.
void func_088612C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 options = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = self + index * 80u + 0x4120u;
    if (word(rt, options + 0xCu) != 0u) {
        for (u32 view = 0u; view != 2u; ++view) {
            const u32 object = call(rt, ctx, 0x088F89FCu, {word(rt, self + 0x5B4u), index, view});
            if (object == 0u) continue;
            call(rt, ctx, 0x088F9480u, {word(rt, self + 0x5B4u), 0u, index, view});
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
            call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
        }
        call(rt, ctx, 0x088A23ECu, {word(rt, self + 0x5B0u), index});
        if (rt.memory().load8(slot + 0x18u) == 0u) {
            const s32 entry = static_cast<std::int16_t>(rt.memory().load16(slot + 0x1Eu));
            const u32 table = word(rt, self + 0x3F50u);
            const u32 car = word(rt, table) + static_cast<u32>(entry) * 0x188u;
            rt.memory().store8(car + 0x15u, 1u);
            call(rt, ctx, 0x0885D478u, {car, 0u});
            call(rt, ctx, 0x0885DA18u, {car});
            put(rt, car + 0x2Cu, 0xFFFFFFFFu);
        }
        if (call(rt, ctx, 0x088DA0BCu, {word(rt, self + 0x5ACu)}) != 0u) {
            const u32 screen = word(rt, self + 0x3E78u);
            rt.memory().store8(self + screen * 0x1C38u + 0x600u + index * 0xA8u + 0xD91u, 0u);
        }
    } else {
        const s32 entry = static_cast<std::int16_t>(rt.memory().load16(slot + 0x1Eu));
        call(rt, ctx, 0x08866490u, {self + 0x401Cu, static_cast<u32>(entry)});
        rt.memory().store8(slot + 0x17u, 0u);
        if (call(rt, ctx, 0x088DA0BCu, {word(rt, self + 0x5ACu)}) != 0u) {
            const u32 screen = word(rt, self + 0x3E78u);
            const u32 panel = self + screen * 0x1C38u + 0x608u + index * 0xA8u;
            rt.memory().store8(panel + 0x12CAu, 0u);
            rt.memory().store8(panel + 0xD89u, 0u);
            rt.memory().store8(panel + 0x1029u, 0u);
            rt.memory().store8(panel + 0x102Au, 0u);
            rt.memory().store8(panel + 0x12C9u, 0u);
        }
    }
    u32 cars = word(rt, self + 0x3F50u);
    s32 total = static_cast<s32>(word(rt, cars + 4u));
    if (total > 0) {
        s32 position = 0;
        u32 offset = 0u;
        do {
            const u32 car = word(rt, cars) + offset;
            ++position;
            u32 owner = word(rt, car + 0x2Cu);
            offset += 0x188u;
            if (owner == 0xFFFFFFFFu) owner = word(rt, car + 0x1Cu);
            if (owner == index) {
                put(rt, car + 0x30u, 0xFFFFFFFFu);
                put(rt, car + 0x2Cu, 0xFFFFFFFFu);
                cars = word(rt, self + 0x3F50u);
            }
            total = static_cast<s32>(word(rt, cars + 4u));
        } while (position < total);
    }
    for (u32 byte = 0u; byte != 2u; ++byte) rt.memory().store8(slot + 4u + byte, 0xFFu);
    put(rt, slot + 0x24u, 0u);
    rt.memory().store8(slot + 0x19u, 0u);
    rt.memory().store8(slot + 0x1Au, 0u);
    ctx.gpr[2] = slot + 2u;
}

// Destructor: drops the helper object, destroys the eight embedded members and releases four shared holders.
void func_08BD5394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, self + 0x13Cu);
    put(rt, self, 0x08CC5488u);
    if (helper != 0u) call(rt, ctx, 0x08AF75A0u, {helper});
    call(rt, ctx, 0x08909D98u, {self + 0x144u});
    const auto release = [&](u32 holder) {
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
    };
    release(word(rt, self + 0x140u));
    const auto destroy = [&](u32 member) {
        put(rt, self + member, 0x08CC1730u);
        call(rt, ctx, 0x08AF20E8u, {self + member});
    };
    destroy(0x110u);
    destroy(0xE4u);
    destroy(0xC8u);
    destroy(0x9Cu);
    destroy(0x80u);
    destroy(0x64u);
    destroy(0x48u);
    destroy(0x1Cu);
    release(word(rt, self + 0x18u));
    release(word(rt, self + 0x10u));
    release(word(rt, self + 8u));
    put(rt, self, 0x08CD7118u);
    ctx.gpr[2] = 0x08CD7118u;
}

// Refreshes the cached state at +0x4508 from a lookup, keeping the two shared holders it returns.
void func_08863630(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 state = self + 0x4508u;
    if (call(rt, ctx, 0x089624FCu, {state, key}) != 0u) return;
    put(rt, frame.at(0x0u), key);
    put(rt, frame.at(0x4u), 0u);
    call(rt, ctx, 0x08963418u, {frame.at(0x8u), frame.at(0x0u)});
    const auto release = [&](u32 holder) {
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
    };
    // Shared-pointer assignment: take a use of the new holder, drop the old one, store.
    const auto adopt = [&](u32 field, u32 holder) {
        if (holder != 0u) {
            put(rt, holder + 4u, word(rt, holder + 4u) + 1u);
            ctx.gpr[2] = 1u;
        }
        release(word(rt, field));
        put(rt, field, holder);
    };
    const u32 head = word(rt, frame.at(0x8u));
    const u32 current = word(rt, self + 0x450Cu);
    const u32 first = word(rt, frame.at(0xCu));
    put(rt, self + 0x4508u, head);
    if (first != current) adopt(self + 0x450Cu, first);
    const u32 middle = word(rt, frame.at(0x10u));
    const u32 previous = word(rt, state + 0xCu);
    const u32 second = word(rt, frame.at(0x14u));
    put(rt, state + 8u, middle);
    if (second != previous) adopt(state + 0xCu, second);
    release(word(rt, frame.at(0x14u)));
    release(word(rt, frame.at(0xCu)));
}

} // namespace shape_batch_24
} // namespace gt::game

#define SHAPE24(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_24::name, gt::ReturnKind::kind)

SHAPE24(0x088FA8ACu, func_088FA8AC, Word);
SHAPE24(0x08A14B14u, func_08A14B14, Void);
SHAPE24(0x08A19834u, func_08A19834, Void);
SHAPE24(0x08C4AA0Cu, func_08C4AA0C, Void);
SHAPE24(0x088362ACu, func_088362AC, Void);
SHAPE24(0x0884ED44u, func_0884ED44, Void);
SHAPE24(0x088612C0u, func_088612C0, Void);
SHAPE24(0x08BD5394u, func_08BD5394, Void);
SHAPE24(0x08863630u, func_08863630, Void);
