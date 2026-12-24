// Structured rewrites of functions from 0896E9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E9F4_zr454 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (callees spill them and a later read can find them on
// the dead stack); the caller's values are restored on exit.
struct KeptRegisters_zr454 {
    AllegrexContext &ctx;
    u32 before[7];
    explicit KeptRegisters_zr454(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 7u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_zr454() {
        for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_zr454(const KeptRegisters_zr454 &) = delete;
    KeptRegisters_zr454 &operator=(const KeptRegisters_zr454 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

// Copy-assigns other into self after func_089BD1E0(self): nothing more when other is null. Copies +0x70, the node chain (+0x90, next at +0x54) via
// 0x089B8BA0/0x08A77444/0x08A0FD80/0x08A5B9EC/0x089B8C6C, floats +0xA4..+0xC8, 0x08B855E0(+0xCC), the bit fields of +0xE0/+0xE4,
// the block at +0xD0 when bit 17 is set, floats +0xD4..+0xDC, func_0896890C(self) and finally the 0x32 bytes of the +0x80 blocks when both exist.
void func_0896E9F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    KeptRegisters_zr454 kept(ctx);
    kept.saved(1u, self);
    kept.saved(2u, other);
    call(rt, ctx, 0x089BD1E0u, {self});
    if (other == 0u) return;
    const u32 inner = self + 0x70u;
    const u32 other_inner = other + 0x70u;
    if (inner != other_inner) {
        const float w = float_at(rt, other_inner + 0xCu);
        const float x = float_at(rt, other_inner);
        const float y = float_at(rt, other_inner + 4u);
        const float z = float_at(rt, other_inner + 8u);
        put_float(rt, inner + 0xCu, w);
        put_float(rt, inner, x);
        put_float(rt, inner + 4u, y);
        put_float(rt, inner + 8u, z);
    }
    const u32 list = self + 0x84u;
    kept.saved(3u, list);
    call(rt, ctx, 0x089B8BA0u, {list});
    u32 node = word(rt, other + 0x90u);
    if (node != 0u) {
        const u32 extra = word(rt, list + 0xCu);
        kept.saved(5u, extra);
        kept.saved(6u, frame.at(0x0u));
        kept.saved(4u, frame.at(0x4u));
        for (;;) {
            kept.saved(0u, node);
            call(rt, ctx, 0x08A77444u, {frame.at(0x0u), node});
            call(rt, ctx, 0x08A0FD80u, {frame.at(0x4u), frame.at(0x0u)});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
            call(rt, ctx, 0x089B8C6Cu, {list, word(rt, frame.at(0x4u)), extra});
            call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
            const u32 next = word(rt, node + 0x54u);
            if (next == 0u) break;
            node = next;
        }
    } else {
        kept.saved(5u, word(rt, list + 0xCu));
    }
    kept.saved(0u, 0u);
    for (u32 offset = 0xA4u; offset <= 0xC8u; offset += 4u) put(rt, self + offset, word(rt, other + offset));
    call(rt, ctx, 0x08B855E0u, {self + 0xCCu, other + 0xCCu});
    u32 flags = with_bit_field(word(rt, self + 0xE0u), word(rt, other + 0xE0u), 0u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 4u, 4u), 4u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 8u, 4u), 8u, 4u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 12u, 1u), 12u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 13u, 1u), 13u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 14u, 1u), 14u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, u16_at(rt, other + 0xE2u), 16u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 17u, 1u), 17u, 1u);
    put(rt, self + 0xE0u, flags);
    if ((flags & 0x20000u) != 0u) {
        const u32 source = word(rt, other + 0xD0u);
        kept.saved(3u, source);
        if (source != 0u) {
            u32 target = word(rt, self + 0xD0u);
            kept.saved(0u, target);
            if (target == 0u) {
                target = call(rt, ctx, 0x08968FE4u);
                put(rt, self + 0xD0u, target);
                kept.saved(0u, target);
                kept.saved(3u, word(rt, other + 0xD0u));
            }
            const u32 current = word(rt, other + 0xD0u);
            if (target != current) {
                const float w = float_at(rt, current + 0xCu);
                const float x = float_at(rt, current);
                const float y = float_at(rt, current + 4u);
                const float z = float_at(rt, current + 8u);
                put_float(rt, target + 0xCu, w);
                put_float(rt, target, x);
                put_float(rt, target + 4u, y);
                put_float(rt, target + 8u, z);
            }
            const u32 target_inner = target + 0x10u;
            const u32 current_inner = current + 0x10u;
            if (target_inner != current_inner) {
                const float w = float_at(rt, current_inner + 0xCu);
                const float x = float_at(rt, current_inner);
                const float y = float_at(rt, current_inner + 4u);
                const float z = float_at(rt, current_inner + 8u);
                put_float(rt, target_inner + 0xCu, w);
                put_float(rt, target_inner, x);
                put_float(rt, target_inner + 4u, y);
                put_float(rt, target_inner + 8u, z);
            }
            put_float(rt, target + 0x20u, float_at(rt, current + 0x20u));
            if (target + 0x24u != current + 0x24u) call(rt, ctx, 0x08A5BAD8u, {target + 0x24u, word(rt, current + 0x24u)});
            u32 tail = with_bit_field(word(rt, target + 0x28u), word(rt, current + 0x28u), 0u, 1u);
            put(rt, target + 0x28u, tail);
            tail = with_bit_field(tail, bit_field(word(rt, current + 0x28u), 1u, 1u), 1u, 1u);
            put(rt, target + 0x28u, tail);
            flags = word(rt, self + 0xE0u);
        }
    }
    const float d4 = float_at(rt, other + 0xD4u);
    const float d8 = float_at(rt, other + 0xD8u);
    const float dc = float_at(rt, other + 0xDCu);
    put_float(rt, self + 0xD4u, d4);
    put_float(rt, self + 0xD8u, d8);
    put_float(rt, self + 0xDCu, dc);
    u32 second = word(rt, self + 0xE4u);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 18u, 1u), 18u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 19u, 1u), 19u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 20u, 1u), 20u, 1u);
    put(rt, self + 0xE0u, flags);
    second = with_bit_field(second, word(rt, other + 0xE4u), 0u, 1u);
    put(rt, self + 0xE4u, second);
    second = with_bit_field(second, bit_field(word(rt, other + 0xE4u), 1u, 1u), 1u, 1u);
    second |= 4u;
    second = with_bit_field(second, 0u, 3u, 2u);
    put(rt, self + 0xE4u, second);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 21u, 2u), 21u, 2u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 23u, 1u), 23u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, u8_at(rt, other + 0xE3u), 24u, 1u);
    put(rt, self + 0xE0u, flags);
    flags = with_bit_field(flags, bit_field(word(rt, other + 0xE0u), 25u, 1u), 25u, 1u);
    put(rt, self + 0xE0u, flags);
    call(rt, ctx, 0x0896890Cu, {self});
    const u32 target_block = word(rt, self + 0x80u);
    if (target_block == 0u) return;
    const u32 source_block = word(rt, other + 0x80u);
    if (source_block == 0u) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 first = word(rt, source_block + offset);
        const u32 second_word = word(rt, source_block + offset + 4u);
        const u32 third = word(rt, source_block + offset + 8u);
        const u32 fourth = word(rt, source_block + offset + 12u);
        put(rt, target_block + offset, first);
        put(rt, target_block + offset + 4u, second_word);
        put(rt, target_block + offset + 8u, third);
        put(rt, target_block + offset + 12u, fourth);
    }
    const u32 last_half = u16_at(rt, source_block + 0x30u);
    put16(rt, target_block + 0x30u, last_half);
    give(ctx, last_half);
}

// Reads one byte from the stream (a1) through its vtable slot +8 and hands it with bit 0 flipped to 0x0896A7B0 for the
// object (a0), after releasing the temporary std::string the reader left in the frame.
void func_089727C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 empty_rep = 0x08D74FD0u;
    KeptRegisters_zr454 kept(ctx);
    kept.saved(0u, empty_rep);
    kept.saved(2u, object);
    put(rt, frame.at(8u), empty_rep + 0x0Cu);
    put(rt, frame.at(12u), 0xFFFFFFFFu);
    put(rt, frame.at(16u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    const u32 vtable = word(rt, stream);
    call_pointer(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(4u), vtable});
    const u32 data = word(rt, frame.at(8u));
    put(rt, frame.at(4u), 0x08CCD990u);
    const u32 owner = data - 0x0Cu;
    kept.saved(1u, owner);
    if (owner != empty_rep) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
    }
    const u32 value = u8_at(rt, frame.at(1u));
    call(rt, ctx, 0x0896A7B0u, {object, value ^ 1u});
}

// Updates the two floats of `object` (a0) at +0xE4 / +0xE8 from a 4-float record at +0xA0 (the record 0x089AA48C or 0x089A3130(a1) returns,
// filled by 0x08969B98 when that is non-zero), moved halfway to the previous record; passes the new pair through 0x089A8A78 under
// the lock at 0x08CF4A2C.
void func_089AAB80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 aux = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    KeptRegisters_zr454 kept(ctx);
    kept.saved(0u, aux);
    kept.saved(1u, object);
    u32 result = call(rt, ctx, 0x089AA48Cu, {object});
    if (aux != 0u) result = call(rt, ctx, 0x089A3130u, {aux});
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    const u32 record = object + 0xA0u;
    if (result != 0u) {
        call(rt, ctx, 0x08969B98u, {result, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    } else if (frame.at(0x10u) != record) {
        put_float(rt, frame.at(0x1Cu), float_at(rt, record + 0xCu));
        put_float(rt, frame.at(0x10u), float_at(rt, record));
        put_float(rt, frame.at(0x14u), float_at(rt, record + 4u));
        put_float(rt, frame.at(0x18u), float_at(rt, record + 8u));
    }
    const float half = float_of(0x3F000000u);
    const float y_new = float_at(rt, frame.at(0x14u)) + float_at(rt, frame.at(0x1Cu)) * half;
    const float x_new = float_at(rt, frame.at(0x10u)) + float_at(rt, frame.at(0x18u)) * half;
    put_float(rt, frame.at(4u), y_new);
    put_float(rt, frame.at(0u), x_new);
    kept.saved(0u, 0x00020000u);
    call(rt, ctx, 0x089A8A78u, {object, frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x08B344E0u, {0x08CF4A2Cu});
    const float fy = float_at(rt, frame.at(4u));
    const float fx = float_at(rt, frame.at(0u));
    put_float(rt, object + 0xE8u, fy);
    put_float(rt, object + 0xE4u, fx);
    call(rt, ctx, 0x08B3457Cu, {0x08CF4A2Cu});
}

// After 0x08A02218(object, parameter), creates the children at +0x120 / +0x124 / +0x128 that are still missing; with flag 4 at
// +0x60 binds three named slots (+0x12C..+0x134). Ends in the object's virtual +0x250(object, parameter).
void func_089B684C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 parameter = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {21u, 0x44u}, {31u, 0x48u}});
    KeptRegisters_zr454 kept(ctx);
    kept.saved(2u, object);
    kept.saved(3u, parameter);
    call(rt, ctx, 0x08A02218u, {object, parameter});

    if (word(rt, object + 0x120u) == 0u) {
        const u32 found = frame.at(0x18u), name = frame.at(0x14u), wrapped = frame.at(0x1Cu);
        kept.saved(4u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5978u});
        call(rt, ctx, 0x08A7BFD0u, {object, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        if (value != 0u) {
            kept.saved(5u, wrapped);
            call(rt, ctx, 0x08969244u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x120u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x08966818u, {word(rt, object + 0x120u), 0u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }
    if (word(rt, object + 0x120u) != 0u && word(rt, object + 0x124u) == 0u) {
        const u32 found = frame.at(0x1Cu), name = frame.at(0x10u), wrapped = frame.at(0x18u);
        kept.saved(5u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        const u32 owner = word(rt, object + 0x120u);
        kept.saved(1u, owner);
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5980u});
        call(rt, ctx, 0x08A7BFD0u, {owner, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        if (value != 0u) {
            kept.saved(4u, wrapped);
            call(rt, ctx, 0x08976F68u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x124u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x0896A824u, {word(rt, object + 0x124u), 1u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }
    if (word(rt, object + 0x120u) != 0u && word(rt, object + 0x128u) == 0u) {
        const u32 found = frame.at(0x18u), name = frame.at(0xCu), wrapped = frame.at(0x1Cu);
        kept.saved(4u, found);
        call(rt, ctx, 0x08A76AA0u, {found});
        const u32 owner = word(rt, object + 0x120u);
        kept.saved(1u, owner);
        kept.saved(0u, name);
        call(rt, ctx, 0x08A69B3Cu, {name, 0x08CA5988u});
        call(rt, ctx, 0x08A7BFD0u, {owner, found, name});
        call(rt, ctx, 0x08A69D68u, {name});
        const u32 value = word(rt, found);
        kept.saved(5u, wrapped);
        if (value != 0u) {
            call(rt, ctx, 0x08969244u, {wrapped, found});
            const u32 child = word(rt, wrapped);
            put(rt, object + 0x128u, child);
            put(rt, frame.at(0x20u), 0u);
            call(rt, ctx, 0x0896A9C4u, {child, 0u, frame.at(0x20u), 0u, 0u});
            call(rt, ctx, 0x08A5B9ECu, {wrapped});
        }
        call(rt, ctx, 0x08A5B9ECu, {found});
    }

    if ((word(rt, object + 0x60u) & 4u) != 0u) {
        const u32 first_name = frame.at(8u), second_name = frame.at(4u), third_name = frame.at(0u);
        kept.saved(0u, first_name);
        call(rt, ctx, 0x08A69B3Cu, {first_name, 0x08CA5990u});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x12Cu, first_name});
        call(rt, ctx, 0x08A69D68u, {first_name});
        kept.saved(0u, second_name);
        call(rt, ctx, 0x08A69B3Cu, {second_name, 0x08CA599Cu});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x130u, second_name});
        call(rt, ctx, 0x08A69D68u, {second_name});
        call(rt, ctx, 0x08A69B3Cu, {third_name, 0x08CA59ACu});
        call(rt, ctx, 0x08A7BFD0u, {object, object + 0x134u, third_name});
        call(rt, ctx, 0x08A69D68u, {third_name});
    }
    call_virtual(rt, ctx, object, 0x250u, {object, parameter});
}

} // namespace st_0896E9F4_zr454
} // namespace gt::game

GT_DECOMP(0x0896E9F4u, gt::game::st_0896E9F4_zr454::func_0896E9F4, gt::ReturnKind::Word);
GT_DECOMP(0x089727C0u, gt::game::st_0896E9F4_zr454::func_089727C0, gt::ReturnKind::Word);
GT_DECOMP(0x089AAB80u, gt::game::st_0896E9F4_zr454::func_089AAB80, gt::ReturnKind::Word);
GT_DECOMP(0x089B684Cu, gt::game::st_0896E9F4_zr454::func_089B684C, gt::ReturnKind::Word);
