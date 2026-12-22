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

// Rebuilds a list owner: clears its bounds record, orders pending items into the list, moves the current item and refreshes it.
void func_089B09CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float argument = ctx.fpr[12];
    GuestFrame frame(ctx, 0x30u);
    const u32 record = word(rt, self + 0xB0u);
    put_float(rt, self + 0x110u, argument);
    put(rt, self + 0xB4u, 0u);
    put(rt, record, 0u);
    put(rt, record + 0x4u, 0u);
    put(rt, record + 0x8u, word(rt, 0x08CDE764u));
    put(rt, record + 0x10u, 0x3F800000u);
    put(rt, record + 0xCu, word(rt, 0x08CDE760u));
    const u32 tail = record + 0x10u;
    put(rt, tail + 0x20u, 0x3F800000u);
    put(rt, tail + 0xCu, 0u);
    put(rt, tail + 0x18u, 0u);
    put(rt, tail + 0x4u, 0u);
    put(rt, tail + 0x10u, 0x3F800000u);
    put(rt, tail + 0x1Cu, 0u);
    put(rt, tail + 0x8u, 0u);
    put(rt, tail + 0x14u, 0u);
    put(rt, record + 0x34u, 0x3F800000u);
    if (rt.memory().load8(self + 0xFCu) != 0u && rt.memory().load8(self + 0xF8u) == 0u &&
        rt.memory().load8(self + 0xF9u) == 0u) {
        const u32 pending = word(rt, self + 0x4Cu);
        if (pending != 0u) call(rt, ctx, 0x08A5B930u, {pending});
        put(rt, self + 0x4Cu, 0u);
    }
    call(rt, ctx, 0x089AA658u, {frame.at(0u), self});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50ACu});
    const u32 reference = call(rt, ctx, 0x089A717Cu, {handle});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});

    u32 item = word(rt, self + 0x24u);
    const u32 end = word(rt, self + 0x28u);
    bool stopped = false;
    while (item != end) {
        const u32 entry = word(rt, item);
        if (reference != 0u &&
            static_cast<s32>(word(rt, reference + 0x134u)) < static_cast<s32>(word(rt, entry + 0x134u))) {
            stopped = true;
            break;
        }
        call(rt, ctx, 0x089A89A0u, {self, entry});
        item += 4u;
    }
    bool placed = false;
    if (reference != 0u && stopped) {
        call(rt, ctx, 0x089AC200u, {self});
        placed = true;
    }
    while (item != end) {
        const u32 entry = word(rt, item);
        item += 4u;
        call(rt, ctx, 0x089A89A0u, {self, entry});
    }

    const u32 current = call(rt, ctx, 0x089AB0C8u, {self});
    if (current != 0u) {
        const u32 wanted = call(rt, ctx, 0x089BD4DCu, {current});
        if (wanted == call(rt, ctx, 0x089AAC8Cu, {self})) {
            put(rt, current + 0xE0u, word(rt, current + 0xE0u) | 0x4000u);
            call(rt, ctx, 0x08969F64u, {current, 0u});
            const u32 value = call(rt, ctx, 0x089A8A68u, {self});
            call(rt, ctx, 0x089AD2F8u, {self, value});
            call(rt, ctx, 0x089A89A0u, {self, current});
            call(rt, ctx, 0x089A8EB0u, {self});
            call(rt, ctx, 0x0896A254u, {current, 0u});
            put(rt, current + 0xE0u, word(rt, current + 0xE0u) & ~0x4000u);
        }
    }

    if (call(rt, ctx, 0x089AA4E8u, {self}) != 0u) {
        const u32 value = call(rt, ctx, 0x089AA4E8u, {self});
        call(rt, ctx, 0x089AAD34u, {self, value});
        if (rt.memory().load8(self + 0xFDu) == 0u) {
            const u32 first = call(rt, ctx, 0x089AA48Cu, {self});
            if (first == call(rt, ctx, 0x089AB068u, {self})) {
                call(rt, ctx, 0x08B344E0u, {0x08CF4A2Cu});
                const u32 first_vector = self + 0x74u;
                put(rt, first_vector + 0x4u, 0u);
                const u32 second_vector = self + 0x80u;
                const u32 third_vector = self + 0x8Cu;
                put(rt, first_vector + 0x8u, word(rt, self + 0xE4u));
                const u32 second = word(rt, self + 0xE8u);
                put(rt, second_vector + 0x4u, 0u);
                put(rt, second_vector + 0x8u, second);
                const u32 third = word(rt, self + 0xECu);
                put(rt, self + 0x74u, 0u);
                put(rt, third_vector + 0x8u, third);
                put(rt, third_vector + 0x4u, 0u);
                put(rt, self + 0x80u, 0u);
                rt.memory().store8(self + 0xFDu, 1u);
                put(rt, self + 0x8Cu, 0u);
                call(rt, ctx, 0x08B3457Cu, {0x08CF4A2Cu});
            }
        }
    } else if (rt.memory().load8(self + 0xF8u) == 0u && rt.memory().load8(self + 0xF9u) == 0u) {
        rt.memory().store8(self + 0xFDu, 1u);
    }

    if (word(rt, self + 0xC0u) != 0u && rt.memory().load8(self + 0xFCu) != 0u && rt.memory().load8(self + 0xFDu) != 0u &&
        call(rt, ctx, 0x089AAC8Cu, {self}) != 0u) {
        if (rt.memory().load8(self + 0x6Du) == 0u && rt.memory().load8(self + 0xFBu) != 0u) {
            call(rt, ctx, 0x089DFAC0u, {word(rt, self + 0xC0u), frame.at(0x8u), frame.at(0x4u)});
            const u32 target_x = word(rt, self + 0xF0u);
            u32 x = word(rt, frame.at(0x8u));
            const u32 target_y = word(rt, self + 0xF4u);
            u32 y = word(rt, frame.at(0x4u));
            const s32 dx = static_cast<s32>(target_x - x);
            const s32 dy = static_cast<s32>(target_y - y);
            if ((dx | dy) == 0) {
                rt.memory().store8(self + 0xFBu, 0u);
            } else {
                if (dx < 0) put(rt, frame.at(0x8u), --x);
                else if (dx > 0) put(rt, frame.at(0x8u), ++x);
                if (dy < 0) put(rt, frame.at(0x4u), --y);
                else if (dy > 0) put(rt, frame.at(0x4u), ++y);
                call(rt, ctx, 0x089E0270u, {word(rt, self + 0xC0u), x, y});
            }
        }
        const u32 source = call(rt, ctx, 0x089AA5A0u, {self});
        const u32 target = word(rt, self + 0xC0u);
        if (source != 0u) {
            const u32 bits = word(rt, source + 0xE0u);
            put(rt, target + 0xE0u, (word(rt, target + 0xE0u) & ~0xFu) | (bits & 0xFu));
        } else {
            put(rt, target + 0xE0u, word(rt, target + 0xE0u) & ~0xFu);
        }
        call_float(rt, ctx, 0x0896855Cu, {word(rt, self + 0xC0u)}, 0.0f);
        call_float(rt, ctx, 0x08967510u, {word(rt, self + 0xC0u)}, float_at(rt, self + 0x94u));
        call_float(rt, ctx, 0x0896B9CCu, {word(rt, self + 0xC0u)}, -0.5f);
        call(rt, ctx, 0x08B344E0u, {0x08CF4A2Cu});
        const u32 high = word(rt, self + 0x88u);
        const u32 low = word(rt, self + 0x7Cu);
        const u32 object = word(rt, self + 0xC0u);
        put(rt, frame.at(0x8u), low);
        put(rt, frame.at(0x4u), high);
        call(rt, ctx, 0x08969D2Cu, {object, frame.at(0x8u), frame.at(0x4u), 0u, 0u});
        call(rt, ctx, 0x08B3457Cu, {0x08CF4A2Cu});
        call(rt, ctx, 0x089A8978u, {self, word(rt, self + 0xC0u)});
        call(rt, ctx, 0x089A89A0u, {self, word(rt, self + 0xC0u)});
    }

    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x180u), {self});
    if (!placed) call(rt, ctx, 0x089AC200u, {self});
    u32 flag = rt.memory().load8(self + 0xFCu);
    if (flag == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    flag = rt.memory().load8(self + 0xF8u);
    if (flag == 0u) flag = rt.memory().load8(self + 0xF9u);
    if (flag != 0u) {
        ctx.gpr[2] = flag;
        return;
    }
    const u32 pending = word(rt, self + 0x4Cu);
    u32 argument_object = 0u;
    if (pending != 0u && word(rt, pending + 0x4u) != 0u) argument_object = word(rt, self + 0x4Cu);
    call(rt, ctx, 0x089B08E4u, {self, argument_object});
}

// Fills the point list of a named object from a script value (indexed pairs or a registered resource) and stores it.
void func_089EED04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 values = ctx.gpr[7];
    GuestFrame frame(ctx, 0x70u);
    call(rt, ctx, 0x089EE140u, {frame.at(0x18u), a1, static_cast<u32>(count), values});
    u32 owner = word(rt, frame.at(0x18u));
    if (count > 0) {
        u32 value = word(rt, values);
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7E0Cu});
        const u32 array_class = call(rt, ctx, 0x08A98330u);
        if (call(rt, ctx, 0x08A76F20u, {value, array_class}) != 0u) {
            const u32 target = word(rt, frame.at(0x18u));
            if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
            call(rt, ctx, 0x08A98674u, {frame.at(0x20u), values});
            u32 array = word(rt, frame.at(0x20u));
            if (array == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
            u32 out = target + 0x268u;
            const u32 first = word(rt, array + 0x14u);
            const u32 last = word(rt, array + 0x18u);
            const u32 shared = word(rt, frame.at(0x18u));
            const s32 size = static_cast<s32>(last - first) >> 2;
            if (shared == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
            call(rt, ctx, 0x089EDA28u, {shared, static_cast<u32>(size)});
            for (s32 index = 0; index < size;) {
                u32 object = word(rt, frame.at(0x20u));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x84u), {frame.at(0x14u), object, static_cast<u32>(index)});
                call(rt, ctx, 0x08A98674u, {frame.at(0x1Cu), frame.at(0x14u)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
                object = word(rt, frame.at(0x1Cu));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x84u), {frame.at(0x10u), object, 0u});
                object = word(rt, frame.at(0x10u));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7E0Cu});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
                object = word(rt, frame.at(0x1Cu));
                const float x = ctx.fpr[0];
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x84u), {frame.at(0xCu), object, 1u});
                object = word(rt, frame.at(0xCu));
                if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7E0Cu});
                call_indirect(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
                ++index;
                put_float(rt, out + 0x4u, ctx.fpr[0]);
                put_float(rt, out, x);
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
                out += 8u;
                }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
        } else {
            value = word(rt, values);
            if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7E0Cu});
            const u32 resource_class = call(rt, ctx, 0x08A443E0u);
            if (call(rt, ctx, 0x08A76F20u, {value, resource_class}) != 0u) {
                call(rt, ctx, 0x08A449B8u, {frame.at(0x8u), values});
                const u32 holder = word(rt, frame.at(0x8u));
                if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EACu});
                const u32 data = word(rt, holder + 0x14u);
                call(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
                if (data != 0u) {
                    const u32 target = word(rt, frame.at(0x18u));
                    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
                    call(rt, ctx, 0x089EDA30u, {target, data});
                }
            }
        }
    } else {
        const u32 original = owner;
        if (owner == 0u) {
            call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
            owner = word(rt, frame.at(0x18u));
        }
        const s32 size = static_cast<s32>(word(rt, original + 0x264u));
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
        call(rt, ctx, 0x08A98A70u, {frame.at(0x1Cu)});
        u32 in = owner + 0x268u;
        for (s32 index = 0; index < size;) {
            call(rt, ctx, 0x08A98A70u, {frame.at(0x20u)});
            u32 object = word(rt, frame.at(0x20u));
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
            float number = float_at(rt, in);
            call_float(rt, ctx, 0x08A87EECu, {frame.at(0x4u)}, number);
            object += 0x14u;
            u32 cursor = word(rt, object + 0x4u);
            if (cursor != word(rt, object + 0x8u)) {
                if (cursor != 0u) {
                    call(rt, ctx, 0x08A76ABCu, {cursor, frame.at(0x4u)});
                    cursor = word(rt, object + 0x4u);
                }
                put(rt, object + 0x4u, cursor + 4u);
            } else {
                call(rt, ctx, 0x08B8A03Cu, {object, cursor, frame.at(0x4u)});
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});

            object = word(rt, frame.at(0x20u));
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
            number = float_at(rt, in + 0x4u);
            call_float(rt, ctx, 0x08A87EECu, {frame.at(0x0u)}, number);
            object += 0x14u;
            cursor = word(rt, object + 0x4u);
            if (cursor != word(rt, object + 0x8u)) {
                if (cursor != 0u) {
                    call(rt, ctx, 0x08A76ABCu, {cursor, frame.at(0x0u)});
                    cursor = word(rt, object + 0x4u);
                }
                put(rt, object + 0x4u, cursor + 4u);
            } else {
                call(rt, ctx, 0x08B8A03Cu, {object, cursor, frame.at(0x0u)});
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});

            object = word(rt, frame.at(0x1Cu));
            if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7F04u});
            object += 0x14u;
            cursor = word(rt, object + 0x4u);
            if (cursor != word(rt, object + 0x8u)) {
                if (cursor != 0u) {
                    call(rt, ctx, 0x08A76ABCu, {cursor, frame.at(0x20u)});
                    cursor = word(rt, object + 0x4u);
                }
                put(rt, object + 0x4u, cursor + 4u);
            } else {
                call(rt, ctx, 0x08B8A03Cu, {object, cursor, frame.at(0x20u)});
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x20u)});
            ++index;
            in += 8u;
        }
        if (self != frame.at(0x1Cu)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x1Cu))});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
    }

    const u32 kept = word(rt, frame.at(0x18u));
    u32 holder = kept;
    if (kept == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
        holder = word(rt, frame.at(0x18u));
    }
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA7EB4u});
    call(rt, ctx, 0x089EDEDCu, {kept, word(rt, holder + 0x264u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
}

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

// Reads a command name and its arguments from a script line and runs it.
void func_08AEA378(Runtime &rt, AllegrexContext &ctx) {
    const u32 input = ctx.gpr[4];
    GuestFrame frame(ctx, 0x140u);
    const u32 text = frame.at(0x0u);
    const u32 p0 = frame.at(0x110u);
    const u32 p1 = frame.at(0x114u);
    const u32 p2 = frame.at(0x118u);
    const u32 p3 = frame.at(0x11Cu);
    u32 rest = call(rt, ctx, 0x08AEA178u, {input, text, 0x100u, 0x08C91D1Cu});
    if (rt.memory().load8(text) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 size = word(rt, 0x08D41AC4u + 0x8u);
    const u32 base = word(rt, 0x08D41AC4u + 0x4u);
    put(rt, frame.at(0x100u), text);
    const u32 found = call(rt, ctx, 0x08B77C14u, {frame.at(0x100u), base, size, 0x8u, 0x08AE9F78u});
    if (found == 0u) {
        if ((word(rt, 0x08C9763Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91D20u, 0x1F7u, 0x08C91D2Cu, text});
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 command = word(rt, found + 0x4u);
    // The next argument of the line.
    const auto take = [&](u32 from, u32 destination, u32 third) { return call(rt, ctx, 0x08AEA204u, {from, destination, third}); };
    // Positive values are a time in the script's unit; scale them to seconds.
    const auto scaled = [&](u32 value) {
        return static_cast<float>(static_cast<s32>(value)) / float_at(rt, 0x08CB6154u);
    };
    switch (command) {
    case 0u: {
        put(rt, p0, 0u);
        for (;;) {
            rest = call(rt, ctx, 0x08AEA178u, {rest, text, 0x100u, 0x08C91D1Cu});
            const u32 more = rt.memory().load8(rest);
            u32 next = rt.memory().load8(text);
            if (more == 0u && next == 0u) break;
            u32 cursor = text;
            bool numeric = true;
            while (next != 0u) {
                const s32 c = static_cast<std::int8_t>(next);
                const u32 type = rt.memory().load8(0x08C96BD9u + static_cast<u32>(c));
                ++cursor;
                if ((type & 0x4u) == 0u && c != 0x2D && c != 0x2B && c != 0x2E) {
                    numeric = false;
                    break;
                }
                next = rt.memory().load8(cursor);
            }
            u32 bits;
            if (numeric) {
                bits = call(rt, ctx, 0x08B77BFCu, {text});
                bits |= word(rt, p0);
            } else {
                const u32 index = call(rt, ctx, 0x08AEA0F0u, {0x08CE095Cu, text, 0u});
                const u32 flag = word(rt, 0x08CE0970u + (index << 2));
                bits = word(rt, p0) | flag;
            }
            put(rt, p0, bits);
        }
        call(rt, ctx, 0x08AD9768u, {word(rt, p0)});
        break;
    }
    case 1u:
        call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE0980u, 1u});
        call(rt, ctx, 0x08AD97D8u, {word(rt, p0)});
        break;
    case 7u: {
        const u32 next = take(rest, p0, 0x80u);
        take(next, p1, word(rt, p0));
        call(rt, ctx, 0x08AE1F58u, {word(rt, p0), word(rt, p1)});
        break;
    }
    case 8u: {
        const u32 next = take(rest, p0, 0x80u);
        take(next, p1, 0x80u);
        call(rt, ctx, 0x08ADEA5Cu, {word(rt, p0), word(rt, p1)});
        break;
    }
    case 9u: {
        u32 next = call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE098Cu, 0u});
        next = take(next, p1, 0x80u);
        take(next, p2, word(rt, p1));
        call(rt, ctx, 0x08AE2434u, {word(rt, p0), word(rt, p1), word(rt, p2)});
        break;
    }
    case 10u: {
        u32 next = call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE098Cu, 0u});
        next = take(next, p1, 0u);
        take(next, p2, 0u);
        call(rt, ctx, 0x08AE21E8u, {word(rt, p0), word(rt, p1), word(rt, p2)});
        break;
    }
    case 12u: {
        u32 next = call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE098Cu, 0u});
        next = take(next, p1, 0u);
        next = take(next, p2, 0u);
        take(next, p3, 0u);
        call(rt, ctx, 0x08AE9630u, {word(rt, p0), word(rt, p1), word(rt, p2), word(rt, p3)});
        break;
    }
    case 13u: {
        take(rest, p0, 0u);
        const u32 value = word(rt, p0);
        if (static_cast<s32>(value) > 0) call_float(rt, ctx, 0x08ADFC40u, {}, scaled(value));
        else call(rt, ctx, 0x08ADFC20u, {0u});
        break;
    }
    case 14u: {
        const u32 next = call(rt, ctx, 0x08AEA178u, {rest, text, 0x100u, 0x08C91D1Cu});
        take(next, p1, 0u);
        if (static_cast<s32>(word(rt, p1)) > 0) {
            const u32 object = call(rt, ctx, 0x08ADBD84u, {text});
            call_float(rt, ctx, 0x08ADF930u, {object}, scaled(word(rt, p1)));
        } else {
            const u32 object = call(rt, ctx, 0x08ADBD84u, {text});
            call(rt, ctx, 0x08ADF910u, {object, 0u});
        }
        break;
    }
    case 15u: {
        const u32 next = call(rt, ctx, 0x08AEA178u, {rest, text, 0x100u, 0x08C91D1Cu});
        take(next, p1, 0u);
        const u32 value = word(rt, p1);
        if (static_cast<s32>(value) > 0) call_float(rt, ctx, 0x08ADF9FCu, {text}, scaled(value));
        else call(rt, ctx, 0x08ADF9DCu, {text, 0u});
        break;
    }
    case 16u: {
        const u32 next = call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE098Cu, 0u});
        take(next, p1, 0u);
        const u32 value = word(rt, p1);
        const u32 name = word(rt, p0);
        if (static_cast<s32>(value) > 0) call_float(rt, ctx, 0x08ADFB7Cu, {name}, scaled(value));
        else call(rt, ctx, 0x08ADFB5Cu, {name, 0u});
        break;
    }
    case 18u:
        call(rt, ctx, 0x08AEA27Cu, {rest, p0, 0x08CE09A4u, 0u});
        call(rt, ctx, 0x08AEFB40u, {0u, word(rt, p0)});
        break;
    case 19u: {
        const u32 next = take(rest, p0, 0u);
        take(next, p1, word(rt, p0));
        call(rt, ctx, 0x08AEFC14u, {0u, word(rt, p0), word(rt, p1)});
        break;
    }
    case 20u:
        take(rest, p0, 0u);
        call(rt, ctx, 0x08AEFC74u, {0u, 0u, word(rt, p0)});
        break;
    case 21u:
        take(rest, p0, 0u);
        call(rt, ctx, 0x08AEFC74u, {0u, 1u, word(rt, p0)});
        break;
    default:
        break;
    }
    ctx.gpr[2] = 1u;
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
SHAPE28(0x089B09CCu, func_089B09CC, Word);
SHAPE28(0x089EED04u, func_089EED04, Word);
SHAPE28(0x089834A4u, func_089834A4, Word);
SHAPE28(0x08AEA378u, func_08AEA378, Word);
SHAPE28(0x08A2B004u, func_08A2B004, Word);
