// shape_batch_28: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_28 {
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
// A call with one float argument in $f12.
[[maybe_unused]] u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float value) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Static initialiser: registers the object at 0x08CF4128 once and its named members.
void func_089834A4(Runtime &rt, AllegrexContext &ctx) {
    if (ctx.gpr[4] != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    if (ctx.gpr[5] != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0xE0u);
    call(rt, ctx, 0x0897D534u, {0x08CF4128u, 0x08CA36D0u, 0x0898447Cu, 0x08984314u});
    // Copies the 8-byte descriptor onto the stack and registers the member.
    const auto add = [&](u32 member, u32 name, u32 offset, u32 descriptor) {
        const u32 second = word(rt, descriptor + 0x4u);
        const u32 first = word(rt, descriptor);
        put(rt, frame.at(offset), first);
        put(rt, frame.at(offset + 0x4u), second);
        call(rt, ctx, 0x08BEF04Cu, {member, name, frame.at(offset), 0x08CF4128u, first, second});
    };
    add(0x08CF42BCu, 0x08CA36E0u, 0xC0u, 0x08C8C050u);
    add(0x08CF42ACu, 0x08CA36ECu, 0xB8u, 0x08C8C048u);
    add(0x08CF429Cu, 0x08CA36F4u, 0xB0u, 0x08C8C040u);
    add(0x08CF428Cu, 0x08CA3700u, 0xA8u, 0x08C8C038u);
    add(0x08CF427Cu, 0x08CA370Cu, 0xA0u, 0x08C8C030u);
    add(0x08CF426Cu, 0x08CA3718u, 0x98u, 0x08C8C028u);
    add(0x08CF425Cu, 0x08CA3720u, 0x90u, 0x08C8C020u);
    add(0x08CF424Cu, 0x08CA3730u, 0x88u, 0x08C8C018u);
    add(0x08CF423Cu, 0x08CA3738u, 0x80u, 0x08C8C010u);
    add(0x08CF422Cu, 0x08CA3740u, 0x78u, 0x08C8C008u);
    add(0x08CF421Cu, 0x08CA3748u, 0x70u, 0x08C8C000u);
    add(0x08CF420Cu, 0x08CA3750u, 0x68u, 0x08C8BFF8u);
    add(0x08CF41FCu, 0x08CA3758u, 0x60u, 0x08C8BFF0u);
    add(0x08CF41ECu, 0x08CA3768u, 0x58u, 0x08C8BFE8u);
    add(0x08CF41DCu, 0x08CA3778u, 0x50u, 0x08C8BFE0u);
    add(0x08CF41CCu, 0x08CA3788u, 0x48u, 0x08C8BFD8u);
    add(0x08CF41BCu, 0x08CA3798u, 0x40u, 0x08C8BFD0u);
    add(0x08CF41ACu, 0x08CA37A8u, 0x38u, 0x08C8BFC8u);
    add(0x08CF419Cu, 0x08CA37B8u, 0x30u, 0x08C8BFC0u);
    add(0x08CF418Cu, 0x08CA37C8u, 0x28u, 0x08C8BFB8u);
    add(0x08CF417Cu, 0x08CA37DCu, 0x20u, 0x08C8BFB0u);
    add(0x08CF416Cu, 0x08CA37F0u, 0x18u, 0x08C8BFA8u);
    add(0x08CF415Cu, 0x08CA37F8u, 0x10u, 0x08C8BFA0u);
    add(0x08CF414Cu, 0x08CA3804u, 0x8u, 0x08C8BF98u);
    add(0x08CF413Cu, 0x08CA380Cu, 0x0u, 0x08C8BF90u);
}

// Starts loading the resource named by a script value and waits for it with a timeout; the result string says what happened.
void func_08A2B004(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 values = ctx.gpr[6];
    GuestFrame frame(ctx, 0x80u);
    const u32 state = frame.at(0x30u);
    call(rt, ctx, 0x08ACC220u, {state});
    // Writes a result code into `result` through a temporary string at `offset`.
    const auto answer = [&](u32 offset, u32 code) {
        const u32 temporary = frame.at(offset);
        call(rt, ctx, 0x08A97A6Cu, {temporary, code});
        if (result != temporary) call(rt, ctx, 0x08A5BAD8u, {result, word(rt, temporary)});
        call(rt, ctx, 0x08A5B9ECu, {temporary});
    };
    // Drops the reference of the string held at `offset`; `scratch` receives the allocator argument.
    const auto release = [&](u32 offset, u32 scratch) {
        const u32 chars = word(rt, frame.at(offset));
        const u32 header = chars - 0xCu;
        if (header != 0x08D74FD0u && static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 0x4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(scratch)});
    };

    u32 started = 0u;
    u32 value = 0u;
    if (count > 0) value = word(rt, values);
    if (value == 0u) {
        started = call(rt, ctx, 0x08ACBD20u, {state, 0u, 0u});
    } else {
        const u32 first_class = call(rt, ctx, 0x08A6BF34u);
        if (call(rt, ctx, 0x08A76F20u, {value, first_class}) != 0u) {
            u32 option = 0u;
            if (count == 2) {
                const u32 second = word(rt, values + 0x4u);
                if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
                option = call_indirect(rt, ctx, word(rt, word(rt, second) + 0x4Cu), {second});
            }
            value = word(rt, values);
            if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
            call_indirect(rt, ctx, word(rt, word(rt, value) + 0xCu), {frame.at(0x24u), value});
            started = call(rt, ctx, 0x08ACBD20u, {state, word(rt, frame.at(0x24u)), option});
            release(0x24u, 0x1u);
        } else {
            value = word(rt, values);
            if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
            const u32 second_class = call(rt, ctx, 0x08A80ED0u);
            if (call(rt, ctx, 0x08A76F20u, {value, second_class}) == 0u) {
                answer(0xCu, 0u);
                call(rt, ctx, 0x08ACC0F4u, {state});
                return;
            }
            call(rt, ctx, 0x08A6BA34u, {frame.at(0x24u), values});
            u32 slot = call(rt, ctx, 0x08A6BBE8u, {frame.at(0x24u), 0x08CAC004u});
            u32 object = word(rt, slot);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
            const u32 port = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
            put(rt, frame.at(0x38u), port);
            slot = call(rt, ctx, 0x08A6BBE8u, {frame.at(0x24u), 0x08CAC00Cu});
            object = word(rt, slot);
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0x28u), object});
            call(rt, ctx, 0x08B7C830u, {frame.at(0x3Cu), word(rt, frame.at(0x28u)), 0x8u});
            slot = call(rt, ctx, 0x08A6BBE8u, {frame.at(0x24u), 0x08CAC018u});
            call(rt, ctx, 0x08A94DA0u, {frame.at(0x2Cu), slot});
            object = word(rt, frame.at(0x2Cu));
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC020u});
            const u32 address = call_indirect(rt, ctx, word(rt, word(rt, object) + 0xDCu), {object, 0u});
            std::uint8_t bytes[4];
            for (u32 i = 0u; i < 4u; ++i) bytes[i] = rt.memory().load8(address + i);
            for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(frame.at(0x44u) + i, bytes[i]);
            rt.memory().store8(frame.at(0x48u), rt.memory().load8(address + 0x4u));
            const std::uint8_t last = rt.memory().load8(address + 0x5u);
            rt.memory().store8(frame.at(0x49u), last);

            std::uint64_t timeout = 0x989680u;
            if (count == 2) {
                const u32 second = word(rt, values + 0x4u);
                if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CABF68u});
                const u32 seconds = call_indirect(rt, ctx, word(rt, word(rt, second) + 0x3Cu), {second});
                if (seconds != 0u)
                    timeout = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<s32>(seconds)) * 1000000);
            }
            const auto now = [&]() {
                const u32 low = call(rt, ctx, 0x08B2E05Cu);
                return (static_cast<std::uint64_t>(ctx.gpr[3]) << 32) | low;
            };
            std::uint64_t start = now();
            const auto expired = [&]() {
                return static_cast<std::int64_t>(timeout) < static_cast<std::int64_t>(now() - start);
            };

            bool cancelled = false;
            // Wait for the connection to leave state 1.
            while (word(rt, 0x08D69170u + 0x4u) == 1u) {
                call(rt, ctx, 0x08B2E2B8u, {1000u});
                if (call(rt, ctx, 0x08B1A844u) != 0u) {
                    cancelled = true;
                    break;
                }
                if (expired()) break;
            }
            if (!cancelled) {
                if (call(rt, ctx, 0x08B3209Cu, {0x08D69170u, frame.at(0x38u)}) == 0u) {
                    answer(0x20u, 0u);
                } else {
                    start = now();
                    for (;;) {
                        if (call(rt, ctx, 0x08B319FCu, {0x08D69170u}) == 1u || word(rt, 0x08D69170u + 0x8u) != 0u) {
                            if (call(rt, ctx, 0x08B319FCu, {0x08D69170u}) != 1u) answer(0x14u, 0u);
                            else answer(0x10u, 1u);
                            break;
                        }
                        call(rt, ctx, 0x08B2E2B8u, {1000u});
                        if (call(rt, ctx, 0x08B1A844u) != 0u) {
                            answer(0x1Cu, 0u);
                            break;
                        }
                        if (expired()) {
                            answer(0x18u, 0u);
                            break;
                        }
                    }
                }
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
            release(0x28u, 0x0u);
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
            call(rt, ctx, 0x08ACC0F4u, {state});
            return;
        }
    }
    if (started == 0u) {
        answer(0x8u, 0u);
    } else {
        call(rt, ctx, 0x08A2AA84u, {state});
        answer(0x4u, 1u);
    }
    call(rt, ctx, 0x08ACC0F4u, {state});
}

} // namespace shape_batch_28
} // namespace gt::game

#define SHAPE28(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_28::name, gt::ReturnKind::kind)
SHAPE28(0x089834A4u, func_089834A4, Word);
SHAPE28(0x08A2B004u, func_08A2B004, Word);
