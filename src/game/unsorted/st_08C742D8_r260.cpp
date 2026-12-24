// Structured rewrites of functions from 08C742D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C742D8_r260 {

using namespace gt::game::structured;

namespace {

// The length word of a string block, 12 bytes before its characters.
static u32 string_length_r260(Runtime &rt, u32 data) { return word(rt, data - 0xCu); }

// $s0-$s3 as the original holds them at its calls: callees spill them and the unwinder reads them on a throw. They get the
// caller's values back on exit, except after leave_to_throw(). The vocabulary has no access to them, hence ctx.gpr.
struct HeldRegisters_r260 {
    AllegrexContext &ctx;
    const u32 before[4];
    bool throwing = false;
    explicit HeldRegisters_r260(AllegrexContext &context)
        : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18], context.gpr[19]} {}
    ~HeldRegisters_r260() {
        if (throwing) return;
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = before[i];
    }
    HeldRegisters_r260(const HeldRegisters_r260 &) = delete;
    HeldRegisters_r260 &operator=(const HeldRegisters_r260 &) = delete;
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    void leave_to_throw() { throwing = true; }
};

} // namespace

// Copy member (a0 = string, a1 = destination, a2 = count, a3 = position): a position past the length throws 0x08B5AEDC; the
// count is cut to what is left past the position; 0 copies nothing, 1 copies a byte, others go to guest::memcpy. Returns the count.
void func_08C742D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 position = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    HeldRegisters_r260 held(ctx);
    held.hold(0u, count);
    const u32 data = word(rt, string);
    const u32 length = string_length_r260(rt, data);
    if (length < position) {
        give(ctx, 1u);
        held.leave_to_throw();
        throw_call(frame, ctx, 0x08B5AEDCu, 0x08C74360u, {0x08CB5848u});
        return;
    }
    const u32 rest = length - position;
    const u32 copied = count < rest ? count : rest;
    held.hold(0u, copied);
    if (copied == 1u) {
        put8(rt, destination, u8_at(rt, data + position));
    } else if (copied != 0u) {
        call(rt, ctx, guest::memcpy, {destination, data + position, copied});
    }
    give(ctx, copied);
}

// Drops a reference of the block a0 (count at +8, via 0x08B60804(a0 + 8, -1)) unless it is the sentinel 0x08D77498, which
// is returned at once; a positive count left returns it, else tail-calls 0x08C74884(a0, a1).
void func_08C74B00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 argument_1 = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        if (object == 0x08D77498u) {
            give(ctx, 0x08D77498u);
            return;
        }
        HeldRegisters_r260 held(ctx);
        held.hold(0u, object);
        held.hold(1u, argument_1);
        if (signed_of(call(rt, ctx, 0x08B60804u, {object + 8u, 0xFFFFFFFFu})) > 0) return;
    }
    tail_call(ctx, 0x08C74884u, {object, argument_1});
}

// Fills a3 bytes of the byte t0 at position a1 of the string a0: the room left (0x3FFFFFFC minus the length minus a2) must
// cover a3, else 0x08B5ADDC; 0x08C74B68 runs, then a non-zero a3 stores one byte or calls guest::memset. Returns the string.
void func_08C74FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    HeldRegisters_r260 held(ctx);
    held.hold(1u, string);
    held.hold(2u, position);
    held.hold(3u, value);
    const u32 data = word(rt, string);
    const u32 room = 0x3FFFFFFCu - (string_length_r260(rt, data) - offset);
    held.hold(0u, length);
    if (room < length) {
        give(ctx, 1u);
        held.leave_to_throw();
        throw_call(frame, ctx, 0x08B5ADDCu, 0x08C7506Cu, {0x08CB58B8u});
        return;
    }
    call(rt, ctx, 0x08C74B68u, {string, position, offset, length});
    if (length != 0u) {
        const u32 target = word(rt, string) + position;
        if (length == 1u) {
            put8(rt, target, value);
        } else {
            call(rt, ctx, guest::memset, {target, value, length});
        }
    }
    give(ctx, string);
}

// Appends the character a2 (sign-extended from a byte) a1 times to the string a0: a result longer than 0x3FFFFFFC throws
// 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840; then a byte or guest::memset writes, the length and
// flag are stored and the terminator written. Returns the string.
void func_08C7598C(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    HeldRegisters_r260 held(ctx);
    held.hold(0u, count);
    held.hold(2u, string);
    held.hold(3u, character);
    if (count != 0u) {
        u32 data = word(rt, string);
        const u32 length = string_length_r260(rt, data);
        const u32 new_length = count + length;
        held.hold(1u, new_length);
        if (0x3FFFFFFCu - length < count) {
            give(ctx, 1u);
            held.leave_to_throw();
            throw_call(frame, ctx, 0x08B5ADDCu, 0x08C75A68u, {0x08CB591Cu, length, argument(ctx, 2), data});
            return;
        }
        bool grow = word(rt, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
        u32 end_offset = length;
        if (grow) {
            call(rt, ctx, 0x08C75840u, {string, new_length});
            data = word(rt, string);
            end_offset = string_length_r260(rt, data);
        }
        if (count == 1u) {
            put8(rt, data + end_offset, character);
        } else {
            call(rt, ctx, guest::memset, {data + end_offset, character, count});
        }
        data = word(rt, string);
        put(rt, data - 4u, 0u);
        put(rt, data - 0xCu, new_length);
        put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

// Appends a2 characters from a1 to the string a0, where the source may lie inside the string: a result longer than
// 0x3FFFFFFC throws 0x08B5ADDC; a shared or too-small buffer grows through 0x08C75840 and a source inside the old data is
// rebased onto the new data; the copy is a byte or guest::memcpy, then the length, flag and terminator. Returns the string.
void func_08C75AF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    u32 source = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    HeldRegisters_r260 held(ctx);
    held.hold(0u, source);
    held.hold(1u, count);
    held.hold(3u, string);
    if (count != 0u) {
        u32 data = word(rt, string);
        const u32 length = string_length_r260(rt, data);
        const u32 new_length = count + length;
        held.hold(2u, new_length);
        if (0x3FFFFFFCu - length < count) {
            give(ctx, 1u);
            held.leave_to_throw();
            throw_call(frame, ctx, 0x08B5ADDCu, 0x08C75C14u, {0x08CB591Cu, length});
            return;
        }
        bool grow = word(rt, data - 8u) < new_length;
        if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
        if (grow) {
            if (source < data) {
                call(rt, ctx, 0x08C75840u, {string, new_length});
            } else if (data + length < source) {
                call(rt, ctx, 0x08C75840u, {string, new_length});
            } else {
                const u32 offset = source - data;
                held.hold(0u, offset);
                call(rt, ctx, 0x08C75840u, {string, new_length});
                source = word(rt, string) + offset;
                held.hold(0u, source);
            }
            data = word(rt, string);
        }
        const u32 end_offset = string_length_r260(rt, data);
        if (count == 1u) {
            put8(rt, data + end_offset, u8_at(rt, source));
        } else {
            call(rt, ctx, guest::memcpy, {data + end_offset, source, count});
        }
        data = word(rt, string);
        put(rt, data - 4u, 0u);
        put(rt, data - 0xCu, new_length);
        put8(rt, data + new_length, u8_at(rt, 0x08CDBE28u));
    }
    give(ctx, string);
}

// Advances the object self: -1 unless bit 3 of +0x2C is set and 0x08B61534(self + 0x24) is non-zero. The delta is
// word(self + 0xC) - word(self + 8). The object at +0x90 runs virtual +0x14: null throws through 0x08B5A9FC, a negative
// answer returns the delta; else 0x08B61A08(self + 0x24) / virtual +0x20 is added to the delta.
void func_08C78868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    HeldRegisters_r260 held(ctx);
    held.hold(1u, self);
    if ((word(rt, self + 0x2Cu) & 8u) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 monitor = self + 0x24u;
    held.hold(0u, monitor);
    held.hold(2u, 0xFFFFFFFFu);
    if (call(rt, ctx, 0x08B61534u, {monitor}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 delta = word(rt, self + 0xCu) - word(rt, self + 8u);
    const u32 object = word(rt, self + 0x90u);
    held.hold(2u, delta);
    if (object == 0u) {
        held.leave_to_throw();
        throw_call(frame, ctx, 0x08B5A9FCu, 0x08C78944u, {0u});
        return;
    }
    if (signed_of(call_virtual(rt, ctx, object, 0x14u, {object})) < 0) {
        give(ctx, delta);
        return;
    }
    const u32 amount = call(rt, ctx, 0x08B61A08u, {monitor});
    const u32 target = word(rt, self + 0x90u);
    held.hold(0u, amount);
    const u32 divisor = call_virtual(rt, ctx, target, 0x20u, {target});
    give(ctx, delta + static_cast<u32>(quotient(signed_of(amount), signed_of(divisor))));
}

} // namespace st_08C742D8_r260
} // namespace gt::game

GT_DECOMP(0x08C742D8u, gt::game::st_08C742D8_r260::func_08C742D8, gt::ReturnKind::Word);
GT_DECOMP(0x08C74B00u, gt::game::st_08C742D8_r260::func_08C74B00, gt::ReturnKind::Word);
GT_DECOMP(0x08C74FACu, gt::game::st_08C742D8_r260::func_08C74FAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C7598Cu, gt::game::st_08C742D8_r260::func_08C7598C, gt::ReturnKind::Word);
GT_DECOMP(0x08C75AF8u, gt::game::st_08C742D8_r260::func_08C75AF8, gt::ReturnKind::Word);
GT_DECOMP(0x08C78868u, gt::game::st_08C742D8_r260::func_08C78868, gt::ReturnKind::Word);
