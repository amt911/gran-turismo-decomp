// New batch main-127 (main session draft, unverified): ten functions the recompiler emitted that no src/ file defines or registers.
// Written by hand from `tools.disasm` as structured C. Skipped (not registered): 0x088B7F74 (float math with jumps into the middle of
// the body), 0x08AE5878 and 0x0892AE14 (jump tables), 0x08A2BA74 (alloca + fp frame), 0x08BB404C (allocator + list insert).
// Every `jal`'s delay slot runs before the callee; `v0` is the last call's result unless the asm sets it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_127 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with float arguments that leaves v0/v1/f0 as the callee left them.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v1 = the vtable (object[0]), the callee = vtable[slot]; the arguments include the object.
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), arguments, {});
}
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kRelease = 0x08A5B9ECu;

// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------
// 0x088BDC24 (a0 = object, a1 = word, f12 = float stored for the callee, f13/f14 = a point, f15 = a limit): asks the object about
// the five ids of the table 0x08C89DE0, keeps the one whose point is nearest to (f13, f14), then settles the answer from
// the 9 / 8 / -1 fallbacks and a final distance check.
void func_088BDC24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 self = ctx.gpr[4];
    const float px = ctx.fpr[13];
    const float py = ctx.fpr[14];
    const float limit = ctx.fpr[15];
    put(rt, frame.at(4u), 1u);
    put(rt, frame.at(0xCu), ctx.gpr[5]);
    put_float(rt, frame.at(0x10u), ctx.fpr[12]);
    put(rt, frame.at(0u), 1u);
    put_float(rt, frame.at(0x14u), 0.0f);
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    float best_x = 0.0f;
    float best_y = 0.0f;
    s32 pick = -1;
    u32 table = 0x08C89DE0u;
    do {
        const u32 id = word(rt, table);
        table += 4u;
        const u32 answer = vcall(rt, ctx, self, 0x24u, {self, id}).v0;
        if (id != answer) continue;
        put(rt, frame.at(8u), id);
        const u32 other = vcall(rt, ctx, self, 0x1Cu, {self}).v0;
        if (vcall(rt, ctx, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) continue;
        const float dx = float_at(rt, frame.at(0x28u)) - px;
        const float dy = float_at(rt, frame.at(0x2Cu)) - py;
        const float distance = callf(rt, ctx, 0x08B49D7Cu, {}, {dx * dx + dy * dy}).f0;
        if (distance < best) {
            best = distance;
            best_x = float_at(rt, frame.at(0x28u));
            best_y = float_at(rt, frame.at(0x2Cu));
            pick = static_cast<s32>(id);
        }
    } while (table != 0x08C89DF4u);
    if (pick == 9) {
        pick = static_cast<s32>(vcall(rt, ctx, self, 0x24u, {self, 2u}).v0);
    } else if (pick == 8) {
        pick = static_cast<s32>(vcall(rt, ctx, self, 0x24u, {self, 1u}).v0);
    }
    if (pick == -1) {
        pick = 6;
    } else if (best <= limit) {
        ctx.gpr[2] = static_cast<u32>(pick);
        return;
    }
    const u32 mode = vcall(rt, ctx, self, 0x24u, {self, 3u}).v0;
    if (mode != 3u) {
        ctx.gpr[2] = static_cast<u32>(pick);
        return;
    }
    put(rt, frame.at(8u), mode);
    const u32 other = vcall(rt, ctx, self, 0x1Cu, {self}).v0;
    if (vcall(rt, ctx, other, 8u, {other, self, frame.at(0u)}).v0 == 0u) {
        ctx.gpr[2] = static_cast<u32>(pick);
        return;
    }
    const float ex = float_at(rt, frame.at(0x28u)) - px;
    const float ey = float_at(rt, frame.at(0x2Cu)) - py;
    const float distance = callf(rt, ctx, 0x08B49D7Cu, {}, {ex * ex + ey * ey}).f0;
    if (!(limit < best - distance)) {
        ctx.gpr[2] = static_cast<u32>(pick);
        return;
    }
    if (distance < limit || 50.0f <= best) {
        ctx.gpr[2] = 3u;
        return;
    }
    const float along = ex * (best_x - px) + ey * (best_y - py);
    ctx.gpr[2] = (0.0f < along) ? 3u : static_cast<u32>(pick);
}

// ---------------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------------
// 0x08830FCC (a0 = destination, a2 = count, a3 = spec): builds the float vectors the spec's components yield and runs 0x088E0984.
void func_08830FCC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 destination = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 spec = ctx.gpr[7];
    if (count < 2) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, kAssert, {0x08C9A2F8u});
    const u32 first = call(rt, ctx, 0x088294D0u, {object});
    call(rt, ctx, kRelease, {holder});
    const u32 handle = call(rt, ctx, 0x0885EDF8u, {first});
    u32 node = word(rt, spec);
    if (node == 0u) call(rt, ctx, kAssert, {0x08C9A2B4u});
    const u32 kind = vcall(rt, ctx, node, 0x3Cu, {node}).v0;
    const u32 vec_a = frame.at(8u);
    call(rt, ctx, 0x08A98674u, {vec_a, spec + 4u});
    // The k-th component node of the vector held at `slot`: its float, through the virtual at +0x54.
    auto component = [&](u32 slot, u32 k) {
        const u32 table = word(rt, word(rt, slot) + 0x14u);
        const u32 item = word(rt, table + 4u * k);
        if (item == 0u) call(rt, ctx, kAssert, {0x08C9A2B4u});
        return vcall(rt, ctx, item, 0x54u, {item}).f0;
    };
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put_float(rt, frame.at(0x10u), component(frame.at(8u), 0u));
    put_float(rt, frame.at(0x14u), component(frame.at(8u), 1u));
    put_float(rt, frame.at(0x18u), component(frame.at(8u), 2u));
    u32 built;
    if (count >= 3) {
        const u32 vec_b = frame.at(0xCu);
        call(rt, ctx, 0x08A98674u, {vec_b, spec + 8u});
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x20u), 0u);
        put(rt, frame.at(0x24u), 0u);
        put(rt, frame.at(0x28u), 0u);
        put_float(rt, frame.at(0x1Cu), component(vec_b, 0u));
        put_float(rt, frame.at(0x20u), component(vec_b, 1u));
        put_float(rt, frame.at(0x24u), component(vec_b, 2u));
        put_float(rt, frame.at(0x28u), component(vec_b, 3u));
        built = call(rt, ctx, 0x088E0984u, {handle, kind, frame.at(0x10u), frame.at(0x1Cu), 0u, 0u});
        call(rt, ctx, kRelease, {vec_b});
    } else {
        built = call(rt, ctx, 0x088E0984u, {handle, kind, frame.at(0x10u), 0u, 0u, 0u});
    }
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), built});
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, kRelease, {frame.at(0u)});
    call(rt, ctx, kRelease, {vec_a});
}

// ---------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08A5AD68 (a0 = destination, a1 = source object, a2 = layout object): copies the source's items into the destination, one
// block built from the layout (byte at +0x40 set) or item by item (the +0x3C items at +0x38).
void func_08A5AD68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 layout = ctx.gpr[6];
    if (rt.memory().load8(source + 0x40u) != 0u) {
        u32 stride = word(rt, layout + 0x1Cu);
        if (stride == 0u) {
            const u32 owner = word(rt, layout + 0x18u);
            if (owner == 0u) call(rt, ctx, kAssert, {0x08CAFB0Cu});
            stride = word(rt, owner + 0xCu);
        }
        u32 element = word(rt, layout + 0x14u);
        if (element == 0u) call(rt, ctx, kAssert, {0x08CAFB04u});
        const u32 size = vcall(rt, ctx, element, 0x120u, {element}).v0;
        const u32 block = frame.at(0x14u);
        call(rt, ctx, 0x08A950D0u, {block, stride, size, 0x10u});
        u32 maker = word(rt, block);
        if (maker == 0u) call(rt, ctx, kAssert, {0x08CAFBC0u});
        const u32 first = vcall(rt, ctx, maker, 0xDCu, {maker, 0u}).v0;
        maker = word(rt, block);
        if (maker == 0u) call(rt, ctx, kAssert, {0x08CAFBC0u});
        const u32 second = vcall(rt, ctx, maker, 0xD8u, {maker}).v0;
        const u32 created = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        call(rt, ctx, 0x08A56018u, {created, first, second, 0u, 0u});
        put(rt, frame.at(0u), created);
        call(rt, ctx, 0x08A5BAB8u, {frame.at(0x18u), frame.at(0u)});
        put(rt, frame.at(0x10u), source);
        call(rt, ctx, 0x08A52AA8u, {frame.at(0x1Cu), frame.at(0x10u)});
        call(rt, ctx, 0x08A57B54u, {frame.at(0xCu), frame.at(0x1Cu), frame.at(0x18u), first});
        const u32 built = word(rt, frame.at(0xCu));
        if (built == 0u) call(rt, ctx, kAssert, {0x08CAFBB4u});
        call(rt, ctx, 0x08A56974u, {built});
        call(rt, ctx, kRelease, {frame.at(0xCu)});
        call(rt, ctx, 0x08A76ABCu, {destination, block});
        call(rt, ctx, kRelease, {frame.at(0x1Cu)});
        call(rt, ctx, kRelease, {frame.at(0x18u)});
        call(rt, ctx, kRelease, {block});
        ctx.gpr[2] = destination;
        return;
    }
    call(rt, ctx, 0x08A98C1Cu, {frame.at(0x1Cu), word(rt, source + 0x3Cu)});
    if (word(rt, source + 0x3Cu) != 0u) {
        u32 index = 0u;
        do {
            u32 element = word(rt, source + 0x38u);
            if (element == 0u) call(rt, ctx, kAssert, {0x08CAFB04u});
            const u32 size = vcall(rt, ctx, element, 0x120u, {element}).v0;
            const u32 offset = index * size;
            u32 base = word(rt, layout + 0x1Cu);
            if (base == 0u) {
                const u32 owner = word(rt, layout + 0x18u);
                if (owner == 0u) call(rt, ctx, kAssert, {0x08CAFB0Cu});
                base = word(rt, owner + 0xCu);
            }
            const u32 target_slot = word(rt, word(rt, frame.at(0x1Cu)) + 0x14u) + (index << 2);
            call(rt, ctx, 0x08A57B54u, {frame.at(4u), source + 0x38u, layout + 0x18u, base + offset});
            const u32 item = word(rt, frame.at(4u));
            if (item == 0u) call(rt, ctx, kAssert, {0x08CAFBB4u});
            vcall(rt, ctx, item, 0xF0u, {frame.at(8u), item});
            if (target_slot != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {target_slot, word(rt, frame.at(8u))});
            call(rt, ctx, kRelease, {frame.at(8u)});
            call(rt, ctx, kRelease, {frame.at(4u)});
            ++index;
        } while (index < word(rt, source + 0x3Cu));
    }
    call(rt, ctx, 0x08A76ABCu, {destination, frame.at(0x1Cu)});
    call(rt, ctx, kRelease, {frame.at(0x1Cu)});
    ctx.gpr[2] = destination;
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08884788 (a0 = object, a2 = chunk): dispatch on the chunk's tag ('DISP', 'REND', 'LPRB'); returns 0.
// One chunk field: 0x08AC2730 builds the reader at `slot`, 0x08AC2894 reads it, 0x08AC26DC closes it.
u32 read_field(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 chunk, u32 index) {
    call(rt, ctx, 0x08AC2730u, {slot, chunk, index});
    const u32 value = call(rt, ctx, 0x08AC2894u, {slot});
    call(rt, ctx, 0x08AC26DCu, {slot});
    return value;
}

void func_08884788(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 chunk = ctx.gpr[6];
    const u32 tag = call(rt, ctx, 0x08AC2690u, {chunk});
    if (tag == 0x4C505242u) {
        call(rt, ctx, 0x08AC2730u, {frame.at(0u), chunk, 0u});
        const u32 value = call(rt, ctx, 0x08AC2900u, {frame.at(0u)});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0u)});
        call(rt, ctx, 0x08884758u, {self, value});
    } else if (tag == 0x52454E44u) {
        const u32 field0 = read_field(rt, ctx, frame.at(0x24u), chunk, 0u);
        put(rt, frame.at(0x38u), field0);
        const u32 field1 = read_field(rt, ctx, frame.at(0x20u), chunk, 1u);
        const u32 field2 = read_field(rt, ctx, frame.at(0x1Cu), chunk, 2u);
        put(rt, frame.at(0x34u), field2);
        const u32 field3 = read_field(rt, ctx, frame.at(0x18u), chunk, 3u);
        put(rt, frame.at(0x30u), field3);
        const u32 field4 = read_field(rt, ctx, frame.at(0x14u), chunk, 4u);
        const u32 field5 = read_field(rt, ctx, frame.at(0x10u), chunk, 5u);
        const u32 field6 = read_field(rt, ctx, frame.at(0xCu), chunk, 6u);
        const u32 field7 = read_field(rt, ctx, frame.at(8u), chunk, 7u);
        const u32 field8 = read_field(rt, ctx, frame.at(4u), chunk, 8u);
        u32 flags = word(rt, self + 0x10u);
        flags = (flags & ~1u) | (word(rt, frame.at(0x38u)) & 1u);
        flags = (flags & ~2u) | ((field1 & 1u) << 1);
        flags = (flags & ~4u) | ((field6 & 1u) << 2);
        put(rt, self + 0x10u, flags);
        const u32 f3 = word(rt, frame.at(0x30u));
        const u32 f2 = word(rt, frame.at(0x34u));
        u32 bits;
        if (field5 != 0u) {
            bits = (f3 != 0u) ? 0u : 0x20u;
            if (field4 == 0u) bits |= 4u;
            put(rt, self + 0xCu, bits);
        } else if (field8 != 0u) {
            bits = (f2 != 0u) ? 0u : 0x80u;
            if (f3 == 0u) bits |= 0x10u;
            if (field4 == 0u) bits |= 2u;
            put(rt, self + 0xCu, bits);
        } else if (field7 != 0u) {
            put(rt, self + 0xCu, (f2 != 0u) ? 0x10000u : 0x10080u);
        } else {
            bits = (f2 != 0u) ? 0u : 0x80u;
            if (f3 == 0u) bits |= 8u;
            if (field4 == 0u) bits |= 1u;
            put(rt, self + 0xCu, bits);
        }
    } else if (tag == 0x44495350u) {
        const u32 value = read_field(rt, ctx, frame.at(0x28u), chunk, 0u);
        const u32 flags = word(rt, self + 0x10u);
        put(rt, self + 0x10u, (flags & ~8u) | ((value & 1u) << 3));
    }
    ctx.gpr[2] = 0u;
}

// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_127
} // namespace gt::game

#define NEW127(address, name) GT_DECOMP(address, gt::game::new_batch_main_127::name, gt::ReturnKind::Word)
NEW127(0x088BDC24u, func_088BDC24);
NEW127(0x08830FCCu, func_08830FCC);
NEW127(0x08884788u, func_08884788);
NEW127(0x08A5AD68u, func_08A5AD68);
