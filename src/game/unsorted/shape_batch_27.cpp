// shape_batch_27: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_27 {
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

// Adds 1 to each of twelve 64-bit counters when called with (1, 0xFFFF).
void func_08B601D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    if (kind != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (priority != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    const auto bump = [&rt](u32 address) {
        const u32 low = word(rt, address) + 1u;
        const u32 carry = low == 0u ? 1u : 0u;
        const u32 high = word(rt, address + 4u) + carry;
        put(rt, address, low);
        put(rt, address + 4u, high);
        return carry;
    };
    bump(0x08D77460u);
    bump(0x08D77458u);
    bump(0x08D77450u);
    bump(0x08D77448u);
    bump(0x08D77440u);
    bump(0x08D77438u);
    bump(0x08D77430u);
    bump(0x08D77428u);
    bump(0x08D77420u);
    bump(0x08D77418u);
    const u32 carry = bump(0x08D77410u);
    bump(0x08D77408u);
    ctx.gpr[2] = 0x08D70000u;
    ctx.gpr[3] = carry;
}

// Fills a parameter block with its default values (float bit patterns) and a 32-entry table.
void func_08963D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, 0xC0800000u);
    put(rt, self + 0x18u, 0x3E19999Au);
    put(rt, self + 0x1Cu, 0xBD75C28Fu);
    put(rt, self + 0x34u, 0x3CF5C28Fu);
    put(rt, self + 0x40u, 0xC0000000u);
    put(rt, self + 0x4Cu, 0x40266666u);
    put(rt, self + 0x68u, 0x4059999Au);
    put(rt, self + 0x28u, 0x3E99999Au);
    put(rt, self + 0x3Cu, 0x41500000u);
    put(rt, self + 0x6Cu, 0xBDCCCCCDu);
    put(rt, self + 0x44u, 0x3F666666u);
    put(rt, self + 0x78u, 0x43960000u);
    put(rt, self + 0x48u, 0x3E851EB8u);
    put(rt, self + 0x80u, 0x41A00000u);
    put(rt, self + 0x70u, 0x420C0000u);
    put(rt, self + 0x60u, 0x42200000u);
    put(rt, self + 0x64u, 0x3F4CCCCDu);
    put(rt, self + 0x74u, 0x42C80000u);
    put(rt, self + 0x7Cu, 0x41200000u);
    put(rt, self + 0x0u, 0x42700000u);
    put(rt, self + 0x8u, 0x3F4CCCCDu);
    put(rt, self + 0xCu, 0x3F800000u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0x3F800000u);
    put(rt, self + 0x20u, 0x3F333333u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x38u, 0x3DCCCCCDu);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0x42200000u);
    put(rt, self + 0x58u, 0x42C80000u);
    put(rt, self + 0x5Cu, 0x41200000u);
    put(rt, self + 0x84u, 0xC2700000u);
    put(rt, self + 0x88u, 0x42480000u);
    put(rt, self + 0x8Cu, 0x42A00000u);
    put(rt, self + 0x90u, 0x43AF0000u);
    put(rt, self + 0x94u, 0xC1B00000u);
    put(rt, self + 0x98u, 0x40000000u);
    put(rt, self + 0x9Cu, 0x43870000u);
    put(rt, self + 0xA0u, 0xC1D80000u);
    put(rt, self + 0xA4u, 0x3FB0A3D7u);
    put(rt, self + 0xB0u, 0x3BD4FDF4u);
    put(rt, self + 0xB4u, 0x42040000u);
    put(rt, self + 0xBCu, 0x3BA3D70Au);
    put(rt, self + 0xC0u, 0x40E00000u);
    put(rt, self + 0xC4u, 0x3F11EB85u);
    put(rt, self + 0xC8u, 0x414147AEu);
    put(rt, self + 0xA8u, 0x42700000u);
    put(rt, self + 0xB8u, 0x3D4CCCCDu);
    put(rt, self + 0xD0u, 0x41F00000u);
    put(rt, self + 0xD4u, 0x40A00000u);
    put(rt, self + 0xACu, 0x3D4CCCCDu);
    put(rt, self + 0xCCu, 0u);
    for (u32 i = 0; i < 0x20u; ++i) {
        const float index = static_cast<float>(static_cast<s32>(i));
        const float scaled = psp_mul(index, std::bit_cast<float>(0x3F333333u));
        const float next = index + std::bit_cast<float>(0x3F800000u);
        const float weight = psp_mul(scaled, std::bit_cast<float>(0x3DCCCCCDu));
        put(rt, self + 0xD8u + i * 0xCu, 0x3F147AE1u);
        put_float(rt, self + 0xDCu + i * 0xCu, next);
        put_float(rt, self + 0xE0u + i * 0xCu, weight);
    }
    put(rt, self + 0x27Cu, 0x3E99999Au);
    put(rt, self + 0xDCu, 0x3E4CCCCDu);
    put(rt, self + 0xE0u, 0x3ECCCCCDu);
    put(rt, self + 0xE8u, 0x3F99999Au);
    put(rt, self + 0xECu, 0x3F4CCCCDu);
    put(rt, self + 0xF4u, 0x40400000u);
    put(rt, self + 0xF8u, 0x3F8CCCCDu);
    put(rt, self + 0x100u, 0x41000000u);
    put(rt, self + 0x104u, 0x3FD9999Au);
    put(rt, self + 0x10Cu, 0x41500000u);
    put(rt, self + 0x258u, 0x5u);
    put(rt, self + 0x25Cu, 0x42C80000u);
    rt.memory().store8(self + 0x260u, 1u);
    put(rt, self + 0x264u, 0x40000000u);
    put(rt, self + 0x274u, 0x40200000u);
    put(rt, self + 0x278u, 0x3F000000u);
    put(rt, self + 0x110u, 0x40000000u);
    put(rt, self + 0x268u, 0u);
    put(rt, self + 0x26Cu, 0u);
    rt.memory().store8(self + 0x270u, 0u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = 0x20u;
}

// Thunk: calls 0x08B456D0 with the two arguments exchanged.
void func_08B45EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    ctx.gpr[2] = first;
    gt::tail_call(ctx, 0x08B456D0u, {second, first});
}

// For each record of a byte-swapped table, builds four named values and passes them to an object's method.
void func_08842CB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = ctx.gpr[4];
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x58u), output);
    call(rt, ctx, 0x088418B4u, {frame.at(0x38u)});
    const u32 source = word(rt, frame.at(0x38u));
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    put(rt, frame.at(0x54u), call(rt, ctx, 0x0884177Cu, {source}));
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x38u)});
    u32 index = 0u;
    put(rt, frame.at(0x50u), call(rt, ctx, 0x0888EB9Cu, {word(rt, frame.at(0x54u))}));
    const u32 table = ctx.gpr[2];
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0x3Cu), __builtin_bswap32(word(rt, table + 0xE8u))});

    const auto release = [&](u32 string_slot, u32 scratch) {
        const u32 data = word(rt, frame.at(string_slot));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(scratch)});
        }
    };
    const auto object = [&] {
        const u32 current = word(rt, frame.at(0x40u));
        if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C708u});
        return current;
    };

    while (static_cast<s32>(index) <
           static_cast<s32>(__builtin_bswap32(word(rt, word(rt, frame.at(0x50u)) + 0xE8u)))) {
        const u32 record = call(rt, ctx, 0x0888EBA8u, {word(rt, frame.at(0x54u)), index});
        call(rt, ctx, 0x08A813F4u, {frame.at(0x40u)});

        u32 target_object = object();
        u32 table_of_methods = word(rt, target_object);
        u32 method = word(rt, table_of_methods + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {frame.at(0x30u), 0x08C9C710u, frame.at(7u)});
        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x34u), frame.at(0x30u)});
        call(rt, ctx, 0x08A5FA8Cu, {frame.at(0x2Cu), __builtin_bswap32(word(rt, record))});
        call_indirect(rt, ctx, method, {target_object, frame.at(0x34u), frame.at(0x2Cu)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x34u)});
        release(0x30u, 3u);

        target_object = object();
        table_of_methods = word(rt, target_object);
        method = word(rt, table_of_methods + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {frame.at(0x24u), 0x08C9C718u, frame.at(6u)});
        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x28u), frame.at(0x24u)});
        call(rt, ctx, 0x08A5FA8Cu, {frame.at(0x20u), __builtin_bswap32(word(rt, record + 4u))});
        call_indirect(rt, ctx, method, {target_object, frame.at(0x28u), frame.at(0x20u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
        release(0x24u, 2u);

        target_object = object();
        table_of_methods = word(rt, target_object);
        method = word(rt, table_of_methods + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08C9C724u, frame.at(5u)});
        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x1Cu), frame.at(0x18u)});
        call(rt, ctx, 0x08A5FA8Cu, {frame.at(0x14u), __builtin_bswap32(word(rt, record + 0xCu))});
        call_indirect(rt, ctx, method, {target_object, frame.at(0x1Cu), frame.at(0x14u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
        release(0x18u, 1u);

        target_object = object();
        table_of_methods = word(rt, target_object);
        method = word(rt, table_of_methods + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {frame.at(0xCu), 0x08C9C734u, frame.at(4u)});
        call(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), frame.at(0xCu)});
        call(rt, ctx, 0x08A5FA8Cu, {frame.at(8u), __builtin_bswap32(word(rt, record + 0x10u))});
        call_indirect(rt, ctx, method, {target_object, frame.at(0x10u), frame.at(8u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        release(0xCu, 0u);

        const u32 slot = word(rt, word(rt, frame.at(0x3Cu)) + 0x14u) + (index << 2);
        if (slot != frame.at(0x40u)) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0x40u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x40u)});
        ++index;
    }
    const u32 destination = word(rt, frame.at(0x58u));
    if (destination != frame.at(0x3Cu)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0x3Cu))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x3Cu)});
}

// Places an object (a0) and its followers from the track position, clamping the height between two limits.
void func_089B7574(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 view = ctx.gpr[5];
    GuestFrame frame(ctx, 0x80u);
    call(rt, ctx, 0x08A36C3Cu, {frame.at(8u)});
    const u32 name = word(rt, frame.at(8u));
    if (name == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5910u});
    call(rt, ctx, 0x08A34DA8u, {name, 0x08CA5918u});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});

    if ((word(rt, self + 0x60u) & 4u) != 0u && word(rt, self + 0x12Cu) != 0u) {
        call(rt, ctx, 0x08A76AA0u, {frame.at(0xCu)});
        call(rt, ctx, 0x08A76AA0u, {frame.at(0x10u)});
        put(rt, frame.at(0u), view);
        call(rt, ctx, 0x08A76AACu, {frame.at(4u), frame.at(0u)});
        call(rt, ctx, 0x08A5BAD8u, {frame.at(0x10u), word(rt, frame.at(4u))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        const u32 listener = word(rt, self + 0x12Cu);
        if (listener == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5908u});
        const u32 methods = word(rt, listener);
        call_indirect(rt, ctx, word(rt, methods + 0xCCu), {listener, frame.at(0xCu), 1u, frame.at(0x10u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    }

    call(rt, ctx, 0x0896A35Cu, {self, 0u, 0u, frame.at(0x18u), 0u});
    const float old_height = float_at(rt, frame.at(0x18u));
    const float height = call_guest(rt, ctx, 0x089B7378u, {self}, {}).f0;
    const u32 first_follower = word(rt, self + 0x124u);
    put_float(rt, self + 0x154u, height);
    put_float(rt, frame.at(0x18u), height);
    put_float(rt, frame.at(0x14u), old_height);
    call(rt, ctx, 0x0896A9C4u, {first_follower, 0u, 0u, frame.at(0x14u), frame.at(0x18u)});
    call(rt, ctx, 0x0896A4E0u, {word(rt, self + 0x124u)});
    put_float(rt, frame.at(0x14u), old_height);
    call(rt, ctx, 0x0896A9C4u, {word(rt, self + 0x120u), 0u, 0u, frame.at(0x14u), 0u});

    const u32 target = call(rt, ctx, 0x089B5E10u, {self});
    if (target != 0u) {
        const u32 course = call(rt, ctx, 0x089BD4DCu, {self});
        call(rt, ctx, 0x08969B98u, {course, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu), frame.at(0x30u)});
        const float range = float_at(rt, frame.at(0x30u));
        const float base = float_at(rt, frame.at(0x28u));
        const float upper = (base + range) + range / -20.0f;
        const float lower = range / 20.0f + base;
        put_float(rt, self + 0x164u, upper);
        put_float(rt, self + 0x160u, lower);
        call(rt, ctx, 0x0896A35Cu, {target, 0u, frame.at(0x38u), 0u, 0u});
        const float negated = -float_at(rt, frame.at(0x38u));
        const u32 follower = word(rt, self + 0x120u);
        put_float(rt, frame.at(0x38u), negated);
        call(rt, ctx, 0x0896A9C4u, {follower, 0u, frame.at(0x38u), 0u, 0u});
        call(rt, ctx, 0x08969B98u,
             {word(rt, self + 0x120u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});

        float span = float_at(rt, frame.at(0x30u));
        const float current = float_at(rt, self + 0x154u);
        span = span + psp_mul(span / 20.0f, -2.0f);
        if (span < current) {
            const float level = float_at(rt, frame.at(0x18u));
            put(rt, self + 0x16Cu, 0u);
            put_float(rt, self + 0x170u, level);
            put_float(rt, self + 0x174u, level);
            rt.memory().store8(self + 0x159u, 1u);
            put(rt, self + 0x168u, 0u);
        } else {
            const float minimum = float_at(rt, self + 0x160u);
            float level = float_at(rt, frame.at(0x18u));
            const float top = current + level;
            if (level < minimum) {
                level = minimum;
                put_float(rt, frame.at(0x18u), minimum);
            } else {
                const float maximum = float_at(rt, self + 0x164u);
                if (maximum < top) {
                    level = level - (top - maximum);
                    put_float(rt, frame.at(0x18u), level);
                }
            }
            const u32 camera = word(rt, self + 0x120u);
            put_float(rt, frame.at(0x34u), float_at(rt, frame.at(0x14u)));
            put_float(rt, frame.at(0x38u), level);
            call(rt, ctx, 0x08969D2Cu, {camera, frame.at(0x34u), frame.at(0x38u), 0u, 0u});
        }

        if (word(rt, self + 0x128u) != 0u) {
            call(rt, ctx, 0x0896A35Cu, {word(rt, self + 0x124u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu),
                                        frame.at(0x20u)});
            const float angle = float_at(rt, frame.at(0x1Cu));
            const u32 marker = word(rt, self + 0x128u);
            GuestResult value = call_guest(rt, ctx, 0x08B70F28u, {}, {angle});
            value = call_guest(rt, ctx, 0x08B71328u, {value.v0, value.v1, 0u, 0x40200000u}, {});
            value = call_guest(rt, ctx, 0x08B712B0u, {value.v0, value.v1, 0u, 0x403C0000u}, {});
            const float converted = call_guest(rt, ctx, 0x08B71EC8u, {value.v0, value.v1}, {}).f0;
            const float shifted = float_at(rt, frame.at(0x20u)) + 8.0f;
            put_float(rt, frame.at(0x38u), converted);
            put_float(rt, frame.at(0x34u), shifted);
            put(rt, frame.at(0x40u), 0u);
            put(rt, frame.at(0x3Cu), 0u);
            call(rt, ctx, 0x0896A9C4u, {marker, frame.at(0x40u), frame.at(0x3Cu), frame.at(0x38u), frame.at(0x34u)});
        }
    }

    const u32 stamp = word(rt, self + 0x138u);
    const u32 camera = word(rt, self + 0x120u);
    rt.memory().store8(self + 0x158u, 1u);
    put(rt, self + 0x15Cu, stamp);
    call_guest(rt, ctx, 0x08967538u, {camera}, {0.0f});
    call(rt, ctx, 0x089AB114u, {view, word(rt, self + 0x120u)});
    call(rt, ctx, 0x089C4558u, {1u});
    call(rt, ctx, 0x089B601Cu, {self, view});
}

// Creates the sub-objects of a screen (a0) and connects them to each other.
void func_08862C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x08866908u, {self});
    u32 resource = call(rt, ctx, 0x08ABF3CCu, {0x08C9F5ACu, 8u});
    put(rt, self + 0x90u, resource);
    u32 method = word(rt, word(rt, resource) + 0xCu);
    put(rt, frame.at(0x20u), self + 0x3F80u);
    call_indirect(rt, ctx, method, {resource});
    resource = call(rt, ctx, 0x08ABF3CCu, {0x08C9F5C8u, 8u});
    put(rt, self + 0x94u, resource);
    call_indirect(rt, ctx, word(rt, word(rt, resource) + 0xCu), {resource});
    resource = word(rt, self + 0x94u);
    call_indirect(rt, ctx, word(rt, word(rt, resource) + 0x30u), {resource, 0u});
    resource = word(rt, self + 0x90u);
    call_indirect(rt, ctx, word(rt, word(rt, resource) + 0x30u), {resource, 0u});

    u32 created = call(rt, ctx, 0x08B62344u, {0x110u});
    call(rt, ctx, 0x0890BD30u, {created});
    put(rt, self + 0x98u, created);
    rt.memory().store8(self + 0x9Cu, 0u);
    put(rt, self + 0x58u, self + 0xA0u);
    const u32 shared = call(rt, ctx, 0x0885DDC8u);
    call(rt, ctx, 0x0892BAA8u, {self + 0xD8u, self + 0xA0u, shared, 0u});
    const u32 handle = call(rt, ctx, 0x0892B71Cu, {0u});
    put(rt, self + 0x36Cu, call(rt, ctx, 0x08B21938u, {handle}));
    put(rt, self + 0x5BCu, self);
    call(rt, ctx, 0x08896CC8u, {self + 0x5BCu, 0u, 0x088612B8u});
    call(rt, ctx, 0x08896CC8u, {self + 0x5BCu, 1u, 0x0885DEE8u});
    call(rt, ctx, 0x08896CC8u, {self + 0x5BCu, 2u, 0x0885DEF0u});

    created = call(rt, ctx, 0x08B62344u, {0x788u});
    call(rt, ctx, 0x088E29DCu, {created, word(rt, self + 0x90u)});
    put(rt, self + 0x5ACu, created);
    call(rt, ctx, 0x088D9C34u, {created, 0u, 0x1C38u});
    created = call(rt, ctx, 0x08B62344u, {0x64u});
    call(rt, ctx, 0x088A31B4u, {created, 4u});
    put(rt, self + 0x5B0u, created);
    created = call(rt, ctx, 0x08B62344u, {0x44u});
    call(rt, ctx, 0x088982C4u, {created});
    const u32 pool = word(rt, self + 0x5B0u);
    put(rt, self + 0x5B4u, created);
    call(rt, ctx, 0x08898664u, {created, word(rt, pool + 0x54u)});
    call(rt, ctx, 0x088914B4u, {word(rt, frame.at(0x20u)), word(rt, self + 0x5ACu), word(rt, self + 0x5B0u),
                                word(rt, self + 0x5B4u), self + 0x3F88u, self + 0x3F90u});
    call(rt, ctx, 0x0889364Cu, {self + 0x600u});
    call(rt, ctx, 0x08865F04u,
         {self + 0x3F58u, self + 0xD8u, word(rt, self + 0x5ACu), word(rt, self + 0x5B4u), self + 0x600u});
    u32 view = word(rt, self + 0x5ACu);
    const u32 mode = call(rt, ctx, 0x08866174u);
    call(rt, ctx, 0x088DA0ACu, {view, mode});
    call(rt, ctx, 0x088DAEB0u, {word(rt, self + 0x5ACu), word(rt, self + 0x5B0u)});
    call(rt, ctx, 0x088DAF70u, {word(rt, self + 0x5ACu), word(rt, self + 0x5B4u)});
    call(rt, ctx, 0x088DA770u, {word(rt, self + 0x5ACu), 0x088627E4u, self});
    call(rt, ctx, 0x088DA77Cu, {word(rt, self + 0x5ACu), 0x08861528u, self});
    call(rt, ctx, 0x08896CB8u, {self + 0x5BCu});
    call(rt, ctx, 0x08917EE4u, {self + 0x5CCu});
    call(rt, ctx, 0x08917E44u, {self + 0x5CCu, self + 0xD8u});
    call(rt, ctx, 0x088D9E60u, {word(rt, self + 0x5ACu), self + 0x5CCu});

    const u32 first = call(rt, ctx, 0x088C53C8u, {frame.at(2u)});
    u32 list = word(rt, self + 0x5B4u);
    put(rt, self + 0x5F0u, first);
    call(rt, ctx, 0x0889867Cu, {list, first});
    view = word(rt, self + 0x5ACu);
    const u32 provider = call(rt, ctx, 0x088B1340u);
    const u32 second = call(rt, ctx, 0x088B1350u, {frame.at(1u), provider, view});
    list = word(rt, self + 0x5B4u);
    put(rt, self + 0x5F4u, second);
    call(rt, ctx, 0x08898684u, {list, second});
    const u32 third = call(rt, ctx, 0x088EF7B4u, {frame.at(0u), 4u});
    put(rt, self + 0x5F8u, third);
    if (third != 0u) {
        const u32 owner_view = word(rt, self + 0x5ACu);
        const u32 owner_first = word(rt, self + 0x5F0u);
        const u32 owner_second = word(rt, self + 0x5F4u);
        put(rt, frame.at(0xCu), owner_view);
        put(rt, frame.at(0x10u), owner_first);
        put(rt, frame.at(0x14u), owner_second);
        method = word(rt, word(rt, third) + 8u);
        call_indirect(rt, ctx, method, {third, frame.at(0xCu), owner_second, third});
    }
    const u32 attached = word(rt, self + 0x5F8u);
    call(rt, ctx, 0x088DB5CCu, {word(rt, self + 0x5ACu), attached});

    created = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x0889DA58u, {created, 4u});
    const u32 entry = word(rt, self + 0x5F4u);
    put(rt, self + 0x5FCu, created);
    call(rt, ctx, 0x0889D8A0u, {created, entry, 0x088B1550u});
    const u32 extra = word(rt, self + 0x5F8u);
    if (extra != 0u) call(rt, ctx, 0x0889D8A0u, {word(rt, self + 0x5FCu), extra, 0x08B8E500u});
    call(rt, ctx, 0x088A1408u, {word(rt, self + 0x5B0u), 0x0889D738u, word(rt, self + 0x5FCu)});
    call(rt, ctx, 0x088DAF80u, {word(rt, self + 0x5ACu), self + 0x3FDCu});
    call(rt, ctx, 0x088DAF78u, {word(rt, self + 0x5ACu), self + 0x3FE4u});
    call(rt, ctx, 0x088663A0u, {self + 0x401Cu});

    const u32 final_view = word(rt, self + 0x5ACu);
    put(rt, self + 0x45D8u, final_view);
    put(rt, frame.at(8u), final_view);
    put(rt, frame.at(4u), 0x08CBF368u);
    created = call(rt, ctx, 0x08B62344u, {0x38u});
    call(rt, ctx, 0x0888E7BCu, {created, word(rt, self + 0x5ACu), self + 0x5CCu, self + 0x3F88u, self + 0x3F90u,
                                word(rt, frame.at(0x20u)), self + 0x600u});
    put(rt, self + 0x5B8u, created);
}

// Creates a task object, swaps it into the owner's shared pointer and runs (or queues) the owner's callback.
void func_088FCCCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 parameter = ctx.gpr[5];
    const u32 option = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 holder = word(rt, owner + 0x28u);
    const u32 task = call(rt, ctx, 0x08B62344u, {0x548u});
    call(rt, ctx, 0x088FCA30u, {task, parameter, option, 1u});
    put(rt, task, 0x08CC4300u);
    put(rt, frame.at(0u), task);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, control, 0x08CC4370u);
    put(rt, control + 4u, 1u);
    put(rt, control + 0xCu, task);
    put(rt, control + 8u, 1u);
    put(rt, frame.at(4u), control);
    call(rt, ctx, 0x08B8E380u, {frame.at(4u), task, task, 1u});

    const u32 previous_object = word(rt, holder);
    const u32 new_object = word(rt, frame.at(0u));
    put(rt, frame.at(0u), previous_object);
    put(rt, holder, new_object);
    const u32 new_control = word(rt, frame.at(4u));
    put(rt, frame.at(4u), word(rt, holder + 4u));
    put(rt, holder + 4u, new_control);

    // The original's ll/sc loops: atomic add, returning the old value.
    const auto add = [&rt](u32 address, s32 delta) {
        const u32 old = word(rt, address);
        put(rt, address, old + static_cast<u32>(delta));
        return old;
    };
    const auto release = [&](u32 block) {
        if (add(block + 4u, -1) == 1u) {
            call_indirect(rt, ctx, word(rt, word(rt, block) + 8u), {block});
            if (add(block + 8u, -1) == 1u) call_indirect(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
        }
    };

    const u32 previous_control = word(rt, frame.at(4u));
    if (previous_control != 0u) release(previous_control);

    const u32 current = word(rt, word(rt, owner + 0x28u));
    const u32 constant_second = word(rt, 0x08C8A4DCu);
    const u32 constant_first = word(rt, 0x08C8A4D8u);
    put(rt, frame.at(0xCu), constant_second);
    const u32 slot = current + 4u;
    put(rt, frame.at(8u), constant_first);
    call(rt, ctx, 0x08BBC08Cu, {frame.at(8u), constant_second, constant_first, current});
    put(rt, frame.at(0x10u), ctx.gpr[2]);
    put(rt, frame.at(0x14u), ctx.gpr[3]);
    put(rt, frame.at(0x20u), ctx.gpr[2]);
    put(rt, frame.at(0x24u), ctx.gpr[3]);

    const u32 pair = word(rt, owner + 0x28u);
    const u32 shared_control = word(rt, pair + 4u);
    const u32 shared_object = word(rt, pair);
    if (shared_control != 0u) add(shared_control + 4u, 1);
    const u32 queue = word(rt, slot);
    const u32 adjustment = word(rt, frame.at(0x14u));
    const u32 function = word(rt, frame.at(0x10u));
    if (shared_control != 0u) add(shared_control + 4u, 1);
    call(rt, ctx, 0x08B34888u, {queue});

    if (word(rt, queue + 0x2Cu) == 0u) {
        const u32 self = shared_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) == 0u ? function : word(rt, word(rt, self) + function);
        call_indirect(rt, ctx, target, {self});
    } else {
        const u32 callback_slot = queue + 0x34u;
        if (shared_control != 0u) add(shared_control + 4u, 1);
        const u32 callback = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, callback, 0x08CC4388u);
        put(rt, callback + 4u, shared_object);
        put(rt, callback + 8u, shared_control);
        if (shared_control != 0u) add(shared_control + 4u, 1);
        put(rt, callback + 0x10u, adjustment);
        put(rt, callback + 0xCu, function);
        const u32 stored = word(rt, callback_slot);
        if (stored != callback) {
            const u32 deleter = word(rt, callback_slot + 4u);
            if (deleter == 0u) {
                put(rt, callback_slot, callback);
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, deleter)), {deleter, stored});
                put(rt, callback_slot + 4u, 0u);
                put(rt, callback_slot, 0u);
                put(rt, callback_slot, callback);
            }
            if (static_cast<std::int8_t>(rt.memory().load8(0x08D761B0u)) == 0 &&
                call(rt, ctx, 0x08B6441Cu, {0x08D761B0u}) != 0u) {
                put(rt, 0x08D76448u, 0x08CC43A0u);
                call(rt, ctx, 0x08B64494u, {0x08D761B0u});
            }
            put(rt, callback_slot + 4u, 0x08D76448u);
        }
        if (shared_control != 0u) release(shared_control);
    }

    call(rt, ctx, 0x08B34B24u, {queue});
    if (shared_control != 0u) {
        release(shared_control);
        release(shared_control);
    }
}

} // namespace shape_batch_27
} // namespace gt::game

#define SHAPE27(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_27::name, gt::ReturnKind::kind)
SHAPE27(0x08B601D0u, func_08B601D0, Void);
SHAPE27(0x08963D84u, func_08963D84, Void);
SHAPE27(0x08B45EB8u, func_08B45EB8, Word);
SHAPE27(0x08842CB8u, func_08842CB8, Word);
SHAPE27(0x089B7574u, func_089B7574, Word);
SHAPE27(0x08862C90u, func_08862C90, Word);
SHAPE27(0x088FCCCCu, func_088FCCCC, Void);
