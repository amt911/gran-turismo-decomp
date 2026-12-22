// shape_batch_8: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_8 {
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

// Whether the object at +4 has bit 16 of its flags (+0xA0) set.
void func_088CE1E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0xA0u) & 0x10000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
// func_088CE1E8 with other constants:
void func_088CE214(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0xA0u) & 0x20000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE2D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x10000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE304(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x20000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE41C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x40000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE470(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x80000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x100000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}
void func_088CE4E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(rt, object + 0x34u) & 0x200000u) != 0u) set = 1u;
    ctx.gpr[2] = set;
}

// Start value of the record at +4 less its rate (+0xC) over 60, times the time at +0xC.
void func_088CE56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = word(rt, self + 0x4u);
    const float time = float_at(rt, self + 0xCu);
    const float scaled = psp_mul(float_at(rt, record + 0xCu), std::bit_cast<float>(0xBC888889u));
    ctx.gpr[2] = record;
    ctx.fpr[0] = float_at(rt, record) + psp_mul(scaled, time);
}

// Forwards to virtual +0x58 of the object at a1+0x134, if there is one.
void func_088DAFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 object = word(rt, argument + 0x134u);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x58u);
    ctx.gpr[2] = table;
    gt::tail_call(ctx, target, {object, argument + 0x4u, self});
}

// Virtual +0xF4 of the object at +0x538, with the two arguments moved to t0 and t1.
void func_088ECB84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x538u);
    const u32 first = ctx.gpr[5];
    const u32 doubled = ctx.gpr[6] << 1;
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0xF4u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object, 0u, 0xFFFFFFFFu, 0u, first, doubled});
}

// Records the node +0x18 in the block at +8 and passes both to 08AF1DC8.
void func_088F957C(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[4] + 0x8u);
    const u32 first = word(rt, ctx.gpr[5] + 0x4u);
    const u32 node = block + 0x18u;
    ctx.gpr[2] = block;
    ctx.gpr[3] = node;
    if (block == 0u || node == 0u) return;
    put(rt, block + 0xCu, node);
    gt::tail_call(ctx, 0x08AF1DC8u, {first, block, 0x90u});
}

// Sets the vtable and destroys the member at +4, if any.
void func_08937B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    put(rt, self, 0x08CC67C8u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0x08CC67C8u;
    if (member != 0u) gt::tail_call(ctx, 0x08938E48u, {member, member});
}
// func_08937B8C with other constants:
void func_08937B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    put(rt, self, 0x08CC67C8u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0x08CC67C8u;
    if (member != 0u) gt::tail_call(ctx, 0x08938E48u, {member, member});
}
void func_08937E20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    put(rt, self, 0x08CC67D8u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0x08CC67D8u;
    if (member != 0u) gt::tail_call(ctx, 0x08938E48u, {member, member});
}
// func_08937B8C with other constants:
void func_08937E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member = word(rt, self + 0x4u);
    put(rt, self, 0x08CC67D8u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0x08CC67D8u;
    if (member != 0u) gt::tail_call(ctx, 0x08938E48u, {member, member});
}

// Passes element a1 (48 bytes) of the array at +0xA8 to 08BECA44; nothing for a negative index.
void func_08974978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 offset = index * 48u;
    ctx.gpr[2] = self;
    ctx.gpr[3] = offset;
    if (static_cast<s32>(index) < 0) return;
    gt::tail_call(ctx, 0x08BECA44u, {self + 0xA8u, word(rt, self + 0xA8u) + offset});
}

// Passes element a1 (96 bytes) of the array at +0xA8 to 08C111CC; nothing for a negative index.
void func_08A06418(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 offset = index * 96u;
    ctx.gpr[2] = self;
    ctx.gpr[3] = offset;
    if (static_cast<s32>(index) < 0) return;
    gt::tail_call(ctx, 0x08C111CCu, {self + 0xA8u, word(rt, self + 0xA8u) + offset});
}

// Passes element a1 (40 bytes) of the array at +0xA8 to 08BF4814; nothing for a negative index.
void func_089A0D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 offset = index * 40u;
    ctx.gpr[2] = offset;
    ctx.gpr[3] = self;
    if (static_cast<s32>(index) < 0) return;
    gt::tail_call(ctx, 0x08BF4814u, {self + 0xA8u, word(rt, self + 0xA8u) + offset});
}

// Virtual +0x1E8 of the object in a2, with a0 passed as the third argument; 0 for none.
void func_089D4CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1E8u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object, ctx.gpr[5], self});
}
// func_089D4CE4 with other constants:
void func_089F5480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x200u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object, ctx.gpr[5], self});
}
void func_089F5AD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1FCu);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object, ctx.gpr[5], self});
}
void func_089FDFC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x1E4u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object, ctx.gpr[5], self});
}

// Quintic ease out: ((t-1)^5 + 1) * f14 + f13.
void func_089D707C(Runtime &rt, AllegrexContext &ctx) {
    const float one = std::bit_cast<float>(0x3F800000u);
    const float t = ctx.fpr[12] - one;
    float power = psp_mul(t, t);
    power = psp_mul(t, power);
    power = psp_mul(t, power);
    const float eased = psp_mul(t, power) + one;
    ctx.fpr[0] = psp_mul(eased, ctx.fpr[14]) + ctx.fpr[13];
}

// Calls 089D9B88 with 0.0 and clears the word at +0xA0.
void func_089D9E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x10u);
    const gt::GuestResult result = gt::call_guest(rt, ctx, 0x089D9B88u, {self}, {0.0f});
    put(rt, self + 0xA0u, 0u);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Passes what 08A0C918 answers to 089A930C, on the object at +0x1C.
void func_08A0C95C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = 0u;
    u32 value = 0u;
    {
        gt::GuestFrame frame(ctx, 0x10u);
        object = word(rt, self + 0x1Cu);
        value = call(rt, ctx, 0x08A0C918u, {self});
    }
    gt::tail_call(ctx, 0x089A930Cu, {object, value});
}

// Feeds the 64-bit answer of 08B77BF4 to 08B71EC8.
void func_08A697F0(Runtime &rt, AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, ctx.gpr[4] + 0x14u);
    ctx.gpr[2] = holder;
    call(rt, ctx, 0x08B77BF4u, {word(rt, holder + 0x4u)});
    call(rt, ctx, 0x08B71EC8u, {ctx.gpr[2], ctx.gpr[3]});
}

// Word +0x10 of what 08AD3C5C finds for a2; 0 when nothing.
void func_08ABA648(Runtime &rt, AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08AD3C5Cu, {ctx.gpr[6]});
    u32 value = 0u;
    if (found != 0u) value = word(rt, found + 0x10u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = value;
}

// Virtual +0x30 of the object the holder at a1+8 points to.
void func_08ABA9AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, ctx.gpr[5] + 0x8u);
    const u32 flag = ctx.gpr[6] & 0xFFu;
    if (holder == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 object = word(rt, holder);
    const u32 table = word(rt, object);
    ctx.gpr[2] = object;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, word(rt, table + 0x30u), {object, holder, flag});
}

// Hands the block at a1+4 to 08AD35C8 when it starts with the "ESGX" magic.
void func_08AC8DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = word(rt, ctx.gpr[5] + 0x4u);
    if (block == 0u) {
        ctx.gpr[2] = 0x58470000u;
        return;
    }
    const u32 magic = word(rt, block);
    ctx.gpr[2] = 0x58475345u;
    ctx.gpr[3] = magic;
    if (magic == 0x58475345u) gt::tail_call(ctx, 0x08AD35C8u, {block});
}

// Sets or clears bit 9 of the flags at +0xC, as the word at a1+4 says.
void func_08AE3BBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 enable = word(rt, ctx.gpr[5] + 0x4u);
    const u32 flags = word(rt, self + 0xCu);
    const u32 updated = enable != 0u ? (flags | 0x200u) : (flags & ~0x200u);
    if (flags != updated) put(rt, self + 0xCu, updated);
    ctx.gpr[2] = updated;
    ctx.gpr[3] = flags;
}

// Calls 08AE753C with the value at a1+4 and size 0x18, or 0 when the type at a1 is 9.
void func_08AE8018(Runtime &rt, AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x10u);
    const u32 entry = ctx.gpr[5];
    const u32 type = word(rt, entry);
    const u32 value = word(rt, entry + 0x4u);
    u32 size = 0x18u;
    if ((type ^ 0x9u) == 0u) size = 0u;
    ctx.gpr[2] = type ^ 0x9u;
    call(rt, ctx, 0x08AE753Cu, {ctx.gpr[4], value, size});
}

// Virtual +0x10 of the object at +4, or 08B21A30 when there is none.
void func_08B22D8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        gt::tail_call(ctx, 0x08B21A30u, {ctx.gpr[4]});
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x10u);
    ctx.gpr[2] = target;
    ctx.gpr[3] = table;
    gt::tail_call(ctx, target, {object});
}

// Appends GE command 0x53 (low 3 bits of +0x23C when enabled) to the list at +0x5C.
void func_08B59334(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 material = 0u;
    if (rt.memory().load8(self + 0x240u) != 0u) material = word(rt, self + 0x23Cu);
    const u32 list = word(rt, self + 0x5Cu);
    const u32 command = 0x53000000u | (material & 7u);
    put(rt, list, command);
    put(rt, self + 0x5Cu, list + 4u);
    ctx.gpr[2] = list;
    ctx.gpr[3] = list + 4u;
}

// Word +4 of the buffer that is not current (index byte at +0x25); 0 for none.
void func_08B97538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 buffer = word(rt, ((1u - current) << 3) + self + 0x14u);
    u32 value = 0u;
    if (buffer != 0u) value = word(rt, buffer + 0x4u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = current;
}
// func_08B97538 with other constants:
void func_08B9758C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 buffer = word(rt, ((1u - current) << 3) + self + 0x14u);
    u32 value = 0u;
    if (buffer != 0u) value = word(rt, buffer + 0x4u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = current;
}
void func_08B995A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 buffer = word(rt, ((1u - current) << 3) + self + 0x14u);
    u32 value = 0u;
    if (buffer != 0u) value = word(rt, buffer + 0x4u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = current;
}
void func_08BA3C00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 buffer = word(rt, ((1u - current) << 3) + self + 0x14u);
    u32 value = 0u;
    if (buffer != 0u) value = word(rt, buffer + 0x4u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = current;
}
void func_08BA6130(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 current = rt.memory().load8(self + 0x25u);
    const u32 buffer = word(rt, ((1u - current) << 3) + self + 0x14u);
    u32 value = 0u;
    if (buffer != 0u) value = word(rt, buffer + 0x4u);
    ctx.gpr[2] = value;
    ctx.gpr[3] = current;
}

// Number of 12-byte elements between +0x50 and +0x54.
void func_08BA56C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 begin = word(rt, self + 0x50u);
    const s32 bytes = static_cast<s32>(word(rt, self + 0x54u) - begin);
    const s32 words = bytes >> 2;
    const auto product = static_cast<std::int64_t>(words) * 0x55555556;
    ctx.gpr[2] = static_cast<u32>(product >> 32) - static_cast<u32>(bytes >> 31);
    ctx.gpr[3] = 0x55555556u;
}

// Copies the five words at a2 to a1.
void func_08BBC6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 to = ctx.gpr[5];
    const u32 from = ctx.gpr[6];
    const u32 last = word(rt, from + 0x10u);
    const u32 first = word(rt, from);
    const u32 second = word(rt, from + 0x4u);
    const u32 third = word(rt, from + 0x8u);
    const u32 fourth = word(rt, from + 0xCu);
    put(rt, to + 0x10u, last);
    put(rt, to, first);
    put(rt, to + 0x4u, second);
    put(rt, to + 0x8u, third);
    put(rt, to + 0xCu, fourth);
    ctx.gpr[2] = last;
    ctx.gpr[3] = first;
}

// Sets the vtables of the object and its members, then 08925F98.
void func_08BDD3DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x1Cu, 0x08CC6130u);
    put(rt, self, 0x08CC5EC0u);
    put(rt, self + 0xCCu, 0x08CC6130u);
    put(rt, self + 0xA0u, 0x08CC6130u);
    put(rt, self + 0x74u, 0x08CC6130u);
    put(rt, self + 0x48u, 0x08CC6130u);
    ctx.gpr[2] = 0x08CC6130u;
    ctx.gpr[3] = 0x08CC5EC0u;
    gt::tail_call(ctx, 0x08925F98u, {self});
}

// Runs the callback stored at 08C96BC8, passing it its own address; returns 0.
void func_088044E4(Runtime &rt, AllegrexContext &ctx) {
    gt::GuestFrame frame(ctx, 0x10u);
    if (0x08C96BC8u != 0u) {
        const u32 callback = word(rt, 0x08C96BC8u);
        call(rt, ctx, callback, {callback});
    }
    ctx.gpr[2] = 0u;
}

// Forwards a2 to 088A5974 on the member +8 of the object of slot a1 (56 bytes each, +0x60).
void func_0887AAB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5] * 56u + ctx.gpr[4];
    const u32 object = word(rt, slot + 0x60u);
    ctx.gpr[2] = slot;
    ctx.gpr[3] = object;
    if (object == 0u) return;
    gt::tail_call(ctx, 0x088A5974u, {object + 0x8u, ctx.gpr[6]});
}

// Forwards a2 to 088A41E8 on the object of slot a1 (56 bytes each, +0x60).
void func_0887AAE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = ctx.gpr[5] * 56u + ctx.gpr[4];
    const u32 object = word(rt, slot + 0x60u);
    ctx.gpr[2] = slot;
    ctx.gpr[3] = object;
    if (object == 0u) return;
    gt::tail_call(ctx, 0x088A41E8u, {object, ctx.gpr[6]});
}

// Calls 088A41F4 on the object of slot a1 (56 bytes each, +0x60); 0 when empty.
void func_0887AB14(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    const u32 object = word(rt, index * 56u + ctx.gpr[4] + 0x60u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = object;
    if (object == 0u) return;
    gt::tail_call(ctx, 0x088A41F4u, {object, index << 3});
}

// Passes the record (1072 bytes) named by entry a1 of the halfword table to 088A3978.
void func_088A1778(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = word(rt, self + 0x10u);
    const u32 records = word(rt, self + 0x8u);
    const u32 at = (ctx.gpr[5] << 1) + table;
    const u32 index = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(at)));
    ctx.gpr[2] = index;
    ctx.gpr[3] = index << 6;
    gt::tail_call(ctx, 0x088A3978u, {records + index * 1072u, at, records});
}

// Whether the object at a1+0x24 has type 9 and bit 3 of its halfword +2.
void func_088BBB68(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[5] + 0x24u);
    const u32 type = rt.memory().load8(object + 0xA5u);
    u32 result = 0u;
    if (type == 9u && (rt.memory().load16(object + 0x2u) & 0x8u) != 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = type;
}

// Stores byte a2 at index a1 of the array at +0xD4 when in range, then 088EFC00.
void func_088F0004(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    if (index < 0) return;
    if (!(index < static_cast<s32>(word(rt, self + 0xD8u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 at = word(rt, self + 0xD4u) + static_cast<u32>(index);
    rt.memory().store8(at, static_cast<std::uint8_t>(ctx.gpr[6]));
    ctx.gpr[2] = at;
    gt::tail_call(ctx, 0x088EFC00u, {self, static_cast<u32>(index), ctx.gpr[6]});
}

// Signed byte at index a1 of the array at +0xD4; 0 out of range.
void func_088F0034(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 value = 0u;
    if (index >= 0 && index < static_cast<s32>(word(rt, self + 0xD8u))) {
        const u32 at = word(rt, self + 0xD4u) + static_cast<u32>(index);
        value = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(at)));
    }
    ctx.gpr[2] = value;
}

// Calls 088F0F4C on element a1 (8 bytes) of the list at +0xCC; 0.0 out of range.
void func_088F021C(Runtime &rt, AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    if (index < 0) {
        ctx.fpr[0] = 0.0f;
        return;
    }
    const u32 list = word(rt, ctx.gpr[4] + 0xCCu);
    const bool inside = index < static_cast<s32>(word(rt, list + 0xCu));
    ctx.gpr[3] = static_cast<u32>(index) << 3;
    if (!inside) {
        ctx.gpr[2] = 0u;
        ctx.fpr[0] = 0.0f;
        return;
    }
    ctx.gpr[2] = 1u;
    gt::tail_call(ctx, 0x088F0F4Cu, {word(rt, list + 0x8u) + (static_cast<u32>(index) << 3)});
}

// Virtual +0x3C of the object at +4; 8.0 when there is none.
void func_089175F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x4u);
    ctx.fpr[0] = std::bit_cast<float>(0x41000000u);
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x3Cu);
    ctx.gpr[2] = table;
    ctx.gpr[3] = target;
    gt::tail_call(ctx, target, {object});
}

// Changes the range at +0x414 to f12, rescaling the value at +0x84, and stores f13 at +0x88.
void func_08918EC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float range = ctx.fpr[12];
    const float old_range = float_at(rt, self + 0x414u);
    if (!(old_range == range)) {
        const float ratio = range / old_range;
        put_float(rt, self + 0x84u, psp_mul(float_at(rt, self + 0x84u), ratio));
    }
    put_float(rt, self + 0x88u, ctx.fpr[13]);
    put_float(rt, self + 0x414u, range);
}

// Back ease out with overshoot f15: ((t-1)^2 * ((f15+1)(t-1) + f15) + 1) * f14 + f13.
void func_089D6700(Runtime &rt, AllegrexContext &ctx) {
    const float one = std::bit_cast<float>(0x3F800000u);
    const float t = ctx.fpr[12] - one;
    const float factor = ctx.fpr[15] + one;
    const float square = psp_mul(t, t);
    const float inner = ctx.fpr[15] + psp_mul(t, factor);
    const float eased = psp_mul(square, inner) + one;
    ctx.fpr[0] = psp_mul(eased, ctx.fpr[14]) + ctx.fpr[13];
}

// Orders two halfword ranges: -1 before, 1 after, 0 overlapping.
void func_08A4F4A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    const s32 left_end = static_cast<s32>(rt.memory().load16(left + 0x2u)) - 1;
    const s32 right_start = static_cast<s32>(rt.memory().load16(right));
    s32 order = -1;
    if (!(left_end < right_start)) {
        const s32 right_end = static_cast<s32>(rt.memory().load16(right + 0x2u)) - 1;
        const s32 left_start = static_cast<s32>(rt.memory().load16(left));
        order = right_end < left_start ? 1 : 0;
        ctx.gpr[3] = static_cast<u32>(left_start);
    } else {
        ctx.gpr[3] = static_cast<u32>(right_start);
    }
    ctx.gpr[2] = static_cast<u32>(order);
}

// Stores a2 as the position of the stream in a1 when below its size; else error 0x80460008.
void func_08A500D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[5];
    const u32 position = ctx.gpr[6];
    u32 result = 0x80460008u;
    if (stream != 0u && position < word(rt, stream + 0x8u)) {
        put(rt, stream + 0x4u, position);
        result = 0u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Calls 08A76AAC with a2 in a stack slot passed by address; returns a0.
void func_08A589D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), ctx.gpr[6]);
    call(rt, ctx, 0x08A76AACu, {self, frame.at(0x0u)});
    ctx.gpr[2] = self;
}

// The unsigned word at +0x14 as a float.
void func_08A5F570(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = word(rt, ctx.gpr[4] + 0x14u);
    const u32 halved = (value & 1u) | (value >> 1);
    float result = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        result = static_cast<float>(static_cast<s32>(halved));
        result += result;
    }
    ctx.gpr[2] = value;
    ctx.gpr[3] = value >> 1;
    ctx.fpr[0] = result;
}

// Formats into a1 (08A767EC) the name of the entry at +0x14 and two words of the record at +0x10.
void func_08AAE4B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = word(rt, self + 0x14u);
    const u32 record = word(rt, self + 0x10u);
    const u32 at = (slot << 2) + 0x08CDFA60u;
    const u32 name = word(rt, at);
    const u32 number = word(rt, record + 0x4u);
    ctx.gpr[2] = 0x08CDFA60u;
    ctx.gpr[3] = at;
    gt::tail_call(ctx, 0x08A767ECu, {ctx.gpr[5], 0x08CB3980u, name, number, record});
}

// Calls 08AE65FC on element (a1+4) (6 bytes) of the array at +0x38.
void func_08AE81D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = word(rt, ctx.gpr[5] + 0x4u);
    gt::GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = index * 6u;
    ctx.gpr[3] = index;
    call(rt, ctx, 0x08AE65FCu, {ctx.gpr[4] + index * 6u + 0x38u, ctx.gpr[5]});
}

// Calls 08B52A64 on a1+0x2C with a0; returns a0.
void func_08AFA590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    gt::GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B52A64u, {ctx.gpr[5] + 0x2Cu, self});
    ctx.gpr[2] = self;
}

// Resets the state at 08D472AC for the request (1, 0xFFFF).
void func_08AFBD44(Runtime &rt, AllegrexContext &ctx) {
    const u32 kind = ctx.gpr[4];
    if (kind != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    ctx.gpr[3] = 0x08D472ACu;
    if (ctx.gpr[5] != 0xFFFFu) return;
    rt.memory().store8(0x08D472B8u, static_cast<std::uint8_t>(kind));
    rt.memory().store8(0x08D472ACu, 0u);
    put(rt, 0x08D472B0u, 0u);
    put(rt, 0x08D472B4u, 0u);
}

// Clears the ten words of the object; returns it.
void func_08B35454(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    for (u32 offset = 0x0u; offset < 0x28u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = self;
}

// Appends GE command a2*3+a1 with the float f12 (top 24 bits) to the list at +0x5C.
void func_08B57938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 code = ctx.gpr[6] * 3u + ctx.gpr[5];
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 list = word(rt, self + 0x5Cu);
    const u32 argument = bits >> 8;
    const u32 command = (code << 24) | (argument & 0xFFFFFFu);
    put(rt, list, command);
    put(rt, self + 0x5Cu, list + 4u);
    ctx.gpr[2] = command;
    ctx.gpr[3] = argument;
}

// Case flip by the table at +0x18: adds 0x20 to character a1 when its bit 0 is set.
void func_08B64E44(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x18u);
    const u32 character = static_cast<u32>(static_cast<std::int8_t>(ctx.gpr[5]));
    const u32 flags = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(table + (character & 0xFFu))));
    u32 result = character;
    if ((flags & 1u) != 0u) result = static_cast<u32>(static_cast<std::int8_t>(character + 0x20u));
    ctx.gpr[2] = result;
    ctx.gpr[3] = character + 0x20u;
}
// func_08B64E44 with other constants:
void func_08B64F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x18u);
    const u32 character = static_cast<u32>(static_cast<std::int8_t>(ctx.gpr[5]));
    const u32 flags = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(table + (character & 0xFFu))));
    u32 result = character;
    if ((flags & 2u) != 0u) result = static_cast<u32>(static_cast<std::int8_t>(character + 0xFFFFFFE0u));
    ctx.gpr[2] = result;
    ctx.gpr[3] = character + 0xFFFFFFE0u;
}

// Installs the two callbacks of the object and of the target at +8.
void func_08BAEC44(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BAF170u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BAF064u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BAF064u;
    ctx.gpr[3] = target;
}
// func_08BAEC44 with other constants:
void func_08BBC758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BC0090u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BBFF84u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BBFF84u;
    ctx.gpr[3] = target;
}
void func_08BCF720(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BCFEF8u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BCFDECu);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BCFDECu;
    ctx.gpr[3] = target;
}
void func_08BD2D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BD3824u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD3718u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD3718u;
    ctx.gpr[3] = target;
}
void func_08BD5D0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BD696Cu);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD6860u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD6860u;
    ctx.gpr[3] = target;
}
void func_08BD5E54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BD6F70u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BD6E64u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BD6E64u;
    ctx.gpr[3] = target;
}
void func_08BE0548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BE09C0u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BE08B4u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BE08B4u;
    ctx.gpr[3] = target;
}
void func_08BE05E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = word(rt, self + 0x8u);
    put(rt, self + 0x10u, 0x08BE0FC4u);
    put(rt, self + 0x14u, self);
    put(rt, target + 0x78u, self);
    put(rt, target + 0x74u, 0x08BE0EB8u);
    put(rt, target + 0x6Cu, 0u);
    put(rt, target + 0x70u, 0u);
    ctx.gpr[2] = 0x08BE0EB8u;
    ctx.gpr[3] = target;
}

// Sets the vtables of the object in a1, then 08B64654.
void func_08BBA430(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    ctx.gpr[3] = 0x08CC3BD0u;
    if (object == 0u) {
        ctx.gpr[2] = 0x08CC0000u;
        return;
    }
    ctx.gpr[2] = 0x08CC3E08u;
    put(rt, object + 0x810u, 0x08CC3E08u);
    put(rt, object, 0x08CC3BD0u);
    put(rt, object + 0x408u, 0x08CC3BD0u);
    gt::tail_call(ctx, 0x08B64654u, {object});
}

// Adjustor thunk (this - 4) over the body that sets the three vtables.
void func_08BDD760(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0xCu, 0x08CC2760u);
    put(rt, self + 0x4u, 0x08CC5978u);
    ctx.gpr[4] = self;
    ctx.gpr[2] = 0x08CC5978u;
    ctx.gpr[3] = 0x08CC2760u;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BDD758(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BDD760u, {ctx.gpr[4] - 0x4u});
}

// Adjustor thunk (this - 4): sets the three vtables, then 08B64654.
void func_08BDD790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBF428u);
    put(rt, self + 0xCu, 0x08CC2760u);
    put(rt, self + 0x4u, 0x08CC5978u);
    ctx.gpr[2] = 0x08CC5978u;
    ctx.gpr[3] = 0x08CC2760u;
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
void func_08BDD788(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08BDD790u, {ctx.gpr[4] - 0x4u});
}

// Rotate-and-add hash of the signed bytes from a1 to a2; 0 for an empty range.
void func_08C5AB38(Runtime &rt, AllegrexContext &ctx) {
    u32 at = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    u32 hash = 0u;
    if (at < end) {
        do {
            const u32 byte = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(at)));
            hash = std::rotr(hash, 25);
            ++at;
            hash = byte + hash;
        } while (at != end);
    }
    ctx.gpr[2] = hash;
    ctx.gpr[3] = hash;
}

// Initialises the record: two -1 words and six zeros; returns it.
void func_08C72ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0xFFFFFFFFu;
}
// func_08C72ECC with other constants:
void func_08C7324C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0xFFFFFFFFu);
    put(rt, self + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(rt, self + offset, 0u);
    ctx.gpr[2] = self;
    ctx.gpr[3] = 0xFFFFFFFFu;
}

// Compares the floats at +8 of a0 and a1: -1, 0 or 1.
void func_0881FB5C(Runtime &rt, AllegrexContext &ctx) {
    const float left = float_at(rt, ctx.gpr[4] + 0x8u);
    const float right = float_at(rt, ctx.gpr[5] + 0x8u);
    s32 order = 0;
    if (!(left == right)) order = left < right ? -1 : 1;
    ctx.gpr[2] = static_cast<u32>(order);
}

// Whether either object (+8, +0xC) has bit 0 of its flags (+0x48).
void func_0889FC80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = word(rt, self + 0x8u);
    u32 result = 0u;
    if ((word(rt, object + 0x48u) & 1u) != 0u) {
        result = 1u;
    } else {
        object = word(rt, self + 0xCu);
        if ((word(rt, object + 0x48u) & 1u) != 0u) result = 1u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = object;
}

// Whether either object (+8, +0xC) has bit 1 of its flags (+0x48).
void func_0889FCB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = word(rt, self + 0x8u);
    u32 result = 0u;
    if (((word(rt, object + 0x48u) >> 1) & 1u) != 0u) {
        result = 1u;
    } else {
        object = word(rt, self + 0xCu);
        if (((word(rt, object + 0x48u) >> 1) & 1u) != 0u) result = 1u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = object;
}

// Weighted sum (+0x10, +0x14) of float a1 of the two tables at +8 and +0xC.
void func_0889FF48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5] << 2;
    const u32 first = word(rt, self + 0x8u) + offset;
    const u32 second = word(rt, self + 0xCu) + offset;
    const float a = float_at(rt, first + 0xB8u);
    const float second_weight = float_at(rt, self + 0x14u);
    const float b = float_at(rt, second + 0xB8u);
    const float first_weight = float_at(rt, self + 0x10u);
    const float weighted = psp_mul(second_weight, b);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    ctx.fpr[0] = psp_mul(first_weight, a) + weighted;
}
// func_0889FF48 with other constants:
void func_088A00D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5] << 2;
    const u32 first = word(rt, self + 0x8u) + offset;
    const u32 second = word(rt, self + 0xCu) + offset;
    const float a = float_at(rt, first + 0xC8u);
    const float second_weight = float_at(rt, self + 0x14u);
    const float b = float_at(rt, second + 0xC8u);
    const float first_weight = float_at(rt, self + 0x10u);
    const float weighted = psp_mul(second_weight, b);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    ctx.fpr[0] = psp_mul(first_weight, a) + weighted;
}
void func_088A0114(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5] << 2;
    const u32 first = word(rt, self + 0x8u) + offset;
    const u32 second = word(rt, self + 0xCu) + offset;
    const float a = float_at(rt, first + 0x4E8u);
    const float second_weight = float_at(rt, self + 0x14u);
    const float b = float_at(rt, second + 0x4E8u);
    const float first_weight = float_at(rt, self + 0x10u);
    const float weighted = psp_mul(second_weight, b);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
    ctx.fpr[0] = psp_mul(first_weight, a) + weighted;
}

// Passes the record (124 bytes) of slot a1, remapped unless -1, to 088A2A64 with a2.
void func_088A2AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 map = word(rt, self + 0xCu);
    const u32 records = word(rt, self + 0x4u);
    const u32 slot = ctx.gpr[5];
    const u32 mapped = static_cast<u32>(static_cast<std::int8_t>(rt.memory().load8(map + slot)));
    u32 index = slot;
    if (~mapped != 0u) index = mapped;
    ctx.gpr[2] = index << 2;
    ctx.gpr[3] = ~mapped;
    gt::tail_call(ctx, 0x088A2A64u, {records + index * 124u, ctx.gpr[6], ctx.gpr[6], records});
}

} // namespace shape_batch_8
} // namespace gt::game

#define SHAPE8(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_8::name, gt::ReturnKind::kind)

SHAPE8(0x088CE1E8u, func_088CE1E8, Word);
SHAPE8(0x088CE214u, func_088CE214, Word);
SHAPE8(0x088CE2D8u, func_088CE2D8, Word);
SHAPE8(0x088CE304u, func_088CE304, Word);
SHAPE8(0x088CE41Cu, func_088CE41C, Word);
SHAPE8(0x088CE470u, func_088CE470, Word);
SHAPE8(0x088CE4B4u, func_088CE4B4, Word);
SHAPE8(0x088CE4E0u, func_088CE4E0, Word);
SHAPE8(0x088CE56Cu, func_088CE56C, Float);
SHAPE8(0x088DAFECu, func_088DAFEC, Word);
SHAPE8(0x088ECB84u, func_088ECB84, Word);
SHAPE8(0x088F957Cu, func_088F957C, Word);
SHAPE8(0x08937B8Cu, func_08937B8C, Word);
SHAPE8(0x08937B60u, func_08937B60, Word);
SHAPE8(0x08937E20u, func_08937E20, Word);
SHAPE8(0x08937E4Cu, func_08937E4C, Word);
SHAPE8(0x08974978u, func_08974978, Word);
SHAPE8(0x08A06418u, func_08A06418, Word);
SHAPE8(0x089A0D88u, func_089A0D88, Word);
SHAPE8(0x089D4CE4u, func_089D4CE4, Word);
SHAPE8(0x089F5480u, func_089F5480, Word);
SHAPE8(0x089F5AD4u, func_089F5AD4, Word);
SHAPE8(0x089FDFC4u, func_089FDFC4, Word);
SHAPE8(0x089D707Cu, func_089D707C, Float);
SHAPE8(0x089D9E60u, func_089D9E60, Word);
SHAPE8(0x08A0C95Cu, func_08A0C95C, Word);
SHAPE8(0x08A697F0u, func_08A697F0, Word);
SHAPE8(0x08ABA648u, func_08ABA648, Word);
SHAPE8(0x08ABA9ACu, func_08ABA9AC, Word);
SHAPE8(0x08AC8DC8u, func_08AC8DC8, Word);
SHAPE8(0x08AE3BBCu, func_08AE3BBC, Word);
SHAPE8(0x08AE8018u, func_08AE8018, Word);
SHAPE8(0x08B22D8Cu, func_08B22D8C, Word);
SHAPE8(0x08B59334u, func_08B59334, Word);
SHAPE8(0x08B97538u, func_08B97538, Word);
SHAPE8(0x08B9758Cu, func_08B9758C, Word);
SHAPE8(0x08B995A4u, func_08B995A4, Word);
SHAPE8(0x08BA3C00u, func_08BA3C00, Word);
SHAPE8(0x08BA6130u, func_08BA6130, Word);
SHAPE8(0x08BA56C0u, func_08BA56C0, Word);
SHAPE8(0x08BBC6ACu, func_08BBC6AC, Word);
SHAPE8(0x08BDD3DCu, func_08BDD3DC, Word);
SHAPE8(0x088044E4u, func_088044E4, Word);
SHAPE8(0x0887AAB4u, func_0887AAB4, Word);
SHAPE8(0x0887AAE4u, func_0887AAE4, Word);
SHAPE8(0x0887AB14u, func_0887AB14, Word);
SHAPE8(0x088A1778u, func_088A1778, Word);
SHAPE8(0x088BBB68u, func_088BBB68, Word);
SHAPE8(0x088F0004u, func_088F0004, Word);
SHAPE8(0x088F0034u, func_088F0034, Word);
SHAPE8(0x088F021Cu, func_088F021C, Float);
SHAPE8(0x089175F4u, func_089175F4, Float);
SHAPE8(0x08918EC4u, func_08918EC4, Void);
SHAPE8(0x089D6700u, func_089D6700, Float);
SHAPE8(0x08A4F4A8u, func_08A4F4A8, Word);
SHAPE8(0x08A500D4u, func_08A500D4, Word);
SHAPE8(0x08A589D0u, func_08A589D0, Word);
SHAPE8(0x08A5F570u, func_08A5F570, Float);
SHAPE8(0x08AAE4B4u, func_08AAE4B4, Word);
SHAPE8(0x08AE81D4u, func_08AE81D4, Word);
SHAPE8(0x08AFA590u, func_08AFA590, Word);
SHAPE8(0x08AFBD44u, func_08AFBD44, Word);
SHAPE8(0x08B35454u, func_08B35454, Word);
SHAPE8(0x08B57938u, func_08B57938, Word);
SHAPE8(0x08B64E44u, func_08B64E44, Word);
SHAPE8(0x08B64F94u, func_08B64F94, Word);
SHAPE8(0x08BAEC44u, func_08BAEC44, Word);
SHAPE8(0x08BBC758u, func_08BBC758, Word);
SHAPE8(0x08BCF720u, func_08BCF720, Word);
SHAPE8(0x08BD2D88u, func_08BD2D88, Word);
SHAPE8(0x08BD5D0Cu, func_08BD5D0C, Word);
SHAPE8(0x08BD5E54u, func_08BD5E54, Word);
SHAPE8(0x08BE0548u, func_08BE0548, Word);
SHAPE8(0x08BE05E4u, func_08BE05E4, Word);
SHAPE8(0x08BBA430u, func_08BBA430, Word);
SHAPE8(0x08BDD760u, func_08BDD760, Word);
SHAPE8(0x08BDD758u, func_08BDD758, Word);
SHAPE8(0x08BDD790u, func_08BDD790, Word);
SHAPE8(0x08BDD788u, func_08BDD788, Word);
SHAPE8(0x08C5AB38u, func_08C5AB38, Word);
SHAPE8(0x08C72ECCu, func_08C72ECC, Word);
SHAPE8(0x08C7324Cu, func_08C7324C, Word);
SHAPE8(0x0881FB5Cu, func_0881FB5C, Word);
SHAPE8(0x0889FC80u, func_0889FC80, Word);
SHAPE8(0x0889FCB4u, func_0889FCB4, Word);
SHAPE8(0x0889FF48u, func_0889FF48, Float);
SHAPE8(0x088A00D0u, func_088A00D0, Float);
SHAPE8(0x088A0114u, func_088A0114, Float);
SHAPE8(0x088A2AE8u, func_088A2AE8, Word);
