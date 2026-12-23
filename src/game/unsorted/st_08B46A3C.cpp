// Structured rewrites of functions from 08B46A3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B46A3C {

using namespace gt::game::structured;

namespace {

// Copies a 0x3C byte record (fifteen words).
static void copy_record_129(Runtime &rt, u32 target, u32 source) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, target + offset, word(rt, source + offset));
}

} // namespace

// Destructor of the object at a0: sets its vtable, tears down its members and tail-calls 0x08B64654 on it.
void func_08B46A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDAAB8u);
        call(rt, ctx, 0x08B46880u, {object});
        // An empty countdown over the array at +0x489C leaves -1 behind.
        give(ctx, object + 0x489Cu != 0u ? 0xFFFFFFFFu : object + 0x494Cu);
        call(rt, ctx, 0x08B28DC4u, {object + 0x48u});
        call(rt, ctx, 0x08B486A8u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Receives a message on the socket of a1 and offers it to the handler of the object a0; unless the handler takes it, queues it
// and matches the sender against the eight names at +0x489C.
void func_08B46AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x80u);
    const u32 port = frame.at(0u);
    const u32 address = frame.at(2u);
    call(rt, ctx, 0x08B3FA98u, {address, source});
    const u32 socket = word(rt, source);
    const u32 raw = call(rt, ctx, 0x08B3F8A0u, {address});
    const u32 received = call(rt, ctx, 0x08C7AE38u, {socket, raw, port, 0u, 1u});
    if (signed_of(received) < 0) return;

    if (word(rt, self + 0x18u) != 0u) {
        const u32 packet = frame.at(0x18u);
        const u32 packet_name = frame.at(0x1Cu);
        const u32 name = frame.at(0x32u);
        call(rt, ctx, 0x08B3FA98u, {packet_name});
        call(rt, ctx, 0x08B3FA98u, {name});
        put(rt, packet, 0u);
        call(rt, ctx, 0x08B3F838u, {packet_name});
        call(rt, ctx, 0x08B3F838u, {name});
        put8(rt, frame.at(0x48u), 0u);
        put8(rt, frame.at(0x49u), 0u);
        put8(rt, frame.at(0x4Au), 0u);
        put(rt, frame.at(0x4Cu), 0u);
        put(rt, frame.at(0x50u), 0u);
        put(rt, frame.at(0x54u), 0u);
        put(rt, frame.at(0x58u), 0u);
        put(rt, packet, received);
        call(rt, ctx, 0x08B3F8C0u, {packet_name, self + 0x70u});
        call(rt, ctx, 0x08B3F7CCu, {name, address});
        call(rt, ctx, 0x08B3FA3Cu, {name, u16_at(rt, port)});
        const u32 handler = word(rt, self + 0x18u);
        const u32 cookie = word(rt, self + 0x1Cu);
        put8(rt, frame.at(0x4Au), 0u);
        if (call_pointer(rt, ctx, handler, {packet, cookie}) == 0u) {
            call_virtual(rt, ctx, self, 0xACu, {self, packet});
            return;
        }
    }

    const u32 entry = call_virtual(rt, ctx, self, 0xA0u, {self, 0x2400u});
    put(rt, entry, received);
    const u32 entry_name = entry + 0x1Au;
    call(rt, ctx, 0x08B3F8C0u, {entry + 4u, self + 0x70u});
    call(rt, ctx, 0x08B3F7CCu, {entry_name, address});
    call(rt, ctx, 0x08B3FA3Cu, {entry_name, u16_at(rt, port)});
    put8(rt, entry + 0x30u, 1u);
    put8(rt, entry + 0x32u, 0u);
    call(rt, ctx, 0x08B46904u, {self, entry});
    for (u32 index = 0u; index != 8u; ++index) {
        const u32 slot = self + 0x489Cu + index * 0x16u;
        if (call(rt, ctx, 0x08B3F964u, {slot, entry_name}) != 0u) call(rt, ctx, 0x08B3F838u, {slot});
    }
}

// If the object a0 is open (byte +0x8C), sends to id a1 from its socket and queues a record for it, copying the block into a2.
// Returns 1 on success, 0 otherwise.
void func_08B46C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 id = argument(ctx, 1) & 0xFFFFu;
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, object + 0x8Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 status = call(rt, ctx, 0x08C7AE58u, {object + 0x70u, id, 0x2000u, 0x7A120u, 0x1Eu, 5u, 0u});
    if (signed_of(status) < 0) {
        if (status == 0x8041070Au) call(rt, ctx, 0x08C7AE00u, {id, 0u});
        give(ctx, 0u);
        return;
    }
    const u32 record = call_virtual(rt, ctx, object, 0xA0u, {object, 0x2400u});
    const u32 block = record + 4u;
    put(rt, record, status);
    call(rt, ctx, 0x08B3F8C0u, {block, object + 0x70u});
    call(rt, ctx, 0x08B3FA3Cu, {block, id});
    put8(rt, record + 0x30u, 1u);
    put8(rt, record + 0x31u, 1u);
    call(rt, ctx, 0x08B46904u, {object, record});
    call(rt, ctx, 0x08B3F7CCu, {output, block});
    give(ctx, 1u);
}

// If the object a0 is open (byte +0x8C), connects to port a1 and queues a record for it. Returns the record's first word
// (the handle), or -1.
void func_08B46ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 port = argument(ctx, 1) & 0xFFFFu;
    GuestFrame frame(ctx, 0x20u);
    if (u8_at(rt, object + 0x8Cu) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 handle = call(rt, ctx, 0x08C7AE10u, {object + 0x70u, port, 0x2000u, 0u});
    if (signed_of(handle) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 record = call_virtual(rt, ctx, object, 0xA0u, {object, 0u});
    const u32 block = record + 4u;
    put(rt, record, handle);
    call(rt, ctx, 0x08B3F8C0u, {block, object + 0x70u});
    call(rt, ctx, 0x08B3FA3Cu, {block, port});
    put8(rt, record + 0x30u, 1u);
    put8(rt, record + 0x32u, 1u);
    call(rt, ctx, 0x08B46904u, {object, record});
    give(ctx, word(rt, record));
}

// Builds a request on the stack from a1-a3 and the object's virtual +0x3C, then passes it to the virtual +0x64 with t0 and
// the low byte of t1. Returns what that virtual returned.
void func_08B47D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x550u);
    const u32 request = frame.at(0u);
    call(rt, ctx, 0x08B47AB8u, {request});
    const u32 low = call_virtual(rt, ctx, self, 0x3Cu, {self});
    const u32 high = given_high(ctx);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(0x14u), value);
    call(rt, ctx, 0x08B47AE8u, {request, second, third});
    const u32 result = call_virtual(rt, ctx, self, 0x64u, {self, request, extra, flag});
    call(rt, ctx, 0x08B47ACCu, {request});
    give(ctx, result);
}

// Relocates the "RT03" block at a0 to the base a1: stores the change of base at +4 and, if it moved, relocates each of its
// 0x10 byte entries.
void func_08B489D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, block) != 0x33305452u) {
        give(ctx, 0x33305452u);
        return;
    }
    const u32 old_base = word(rt, block + 4u);
    const u32 delta = base - old_base;
    put(rt, block + 4u, delta);
    if (delta == 0u) {
        give(ctx, old_base);
        return;
    }
    const s32 count = s32_at(rt, block + 0xCu);
    give(ctx, static_cast<u32>(count));
    if (count <= 0) return;
    s32 index = 0;
    do {
        call(rt, ctx, 0x08B48944u, {block + 0x10u + static_cast<u32>(index) * 0x10u, delta});
        ++index;
    } while (index < s32_at(rt, block + 0xCu));
    give(ctx, 0u);
}

// Loads the object a0 from the source a1 into the buffer a2 of a3 bytes (allocated if a2 is null). Returns 1 if it is
// loaded, 0 if the buffer is too small or the read fails.
void func_08B48A74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 buffer = argument(ctx, 2);
    const s32 capacity = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x120u);
    if (word(rt, self) != 0u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u)});
    copy_record_129(rt, frame.at(0u), frame.at(0x80u));
    const u32 size = word(rt, frame.at(0x10u));
    if (buffer == 0u) {
        buffer = call(rt, ctx, guest::malloc, {size});
        put8(rt, self + 4u, 1u);
    } else if (capacity < signed_of(size)) {
        give(ctx, 0u);
        return;
    }
    put(rt, frame.at(4u), size);
    put(rt, frame.at(0u), buffer);
    call(rt, ctx, 0x08B100D0u, {frame.at(0xC0u), source, frame.at(0u), 1u});
    copy_record_129(rt, frame.at(0x40u), frame.at(0xC0u));
    if (word(rt, frame.at(0x40u)) != 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B48A68u, {self, buffer});
    give(ctx, 1u);
}

// Multiplies the 3x3 matrix at a1 (stored by columns) by the vector at a2 and writes the vector to a0.
void func_08B4AB04(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 matrix = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = row * 4u;
        const float sum = float_at(rt, matrix + offset) * float_at(rt, vector) +
                          float_at(rt, matrix + 0xCu + offset) * float_at(rt, vector + 4u) +
                          float_at(rt, matrix + 0x18u + offset) * float_at(rt, vector + 8u);
        put_float(rt, result + offset, sum);
    }
}

// Rotates the quaternion (or orientation) at a0 by the angular step a1 scaled by f12: builds a delta from half the angle and
// the product of both, then combines them into a0.
void func_08B4BCC0(Runtime &rt, AllegrexContext &ctx) {
    const float half = psp_mul(float_argument(ctx, 0), 0.5f);
    const u32 rotation = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {half});

    const float x = float_at(rt, rotation);
    const float y = float_at(rt, rotation + 4u);
    const float z = float_at(rt, rotation + 8u);
    const float w = float_at(rt, rotation + 0xCu);
    const float step_x = float_at(rt, step);
    const float step_y = float_at(rt, step + 4u);
    const float step_z = float_at(rt, step + 8u);
    const u32 product = frame.at(8u);
    put_float(rt, product, (psp_mul(w, step_x) - psp_mul(y, step_z)) + psp_mul(z, step_y));
    put_float(rt, product + 4u, (psp_mul(w, step_y) + psp_mul(x, step_z)) - psp_mul(z, step_x));
    put_float(rt, product + 8u, (psp_mul(-x, step_y) + psp_mul(y, step_x)) + psp_mul(w, step_z));
    put_float(rt, product + 0xCu, (psp_mul(-x, step_x) - psp_mul(y, step_y)) - psp_mul(z, step_z));

    call(rt, ctx, 0x08B4A6A0u, {product}, {float_at(rt, frame.at(0u))});
    call(rt, ctx, 0x08B4A6A0u, {rotation}, {float_at(rt, frame.at(4u))});
    call(rt, ctx, 0x08B4A890u, {rotation, rotation, product});
}

// Adds f12 times column a2 to column a1 of the 4x4 float matrix at a0. Returns the address of the target column.
void func_08B4E24C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = argument(ctx, 0);
    const u32 target = matrix + argument(ctx, 1) * 4u;
    const u32 source = matrix + argument(ctx, 2) * 4u;
    const float scale = float_argument(ctx, 0);
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const float added = float_at(rt, source + offset) * scale;
        put_float(rt, target + offset, float_at(rt, target + offset) + added);
    }
    give(ctx, target);
}

// Calls 0x08B52308 with the number of items of size 0x08B52320(a2) that fit in t3 bytes (t3 * 8 bits), then tail-calls
// 0x08B54730(a0, a3, t0, t1).
void func_08B5236C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 format = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    const u32 fourth = argument(ctx, 5);
    const u32 bits = argument(ctx, 7) * 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 item_bits = call(rt, ctx, 0x08B52320u, {format});
        const u32 count = item_bits == 0u ? 0xFFFFFFFFu : bits / item_bits;
        call(rt, ctx, 0x08B52308u, {object, buffer, second, format, count});
    }
    tail_call(ctx, 0x08B54730u, {object, buffer, third, fourth});
}

} // namespace st_08B46A3C
} // namespace gt::game

GT_DECOMP(0x08B46A3Cu, gt::game::st_08B46A3C::func_08B46A3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B46AA0u, gt::game::st_08B46A3C::func_08B46AA0, gt::ReturnKind::Word);
GT_DECOMP(0x08B46C78u, gt::game::st_08B46A3C::func_08B46C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B46ED8u, gt::game::st_08B46A3C::func_08B46ED8, gt::ReturnKind::Word);
GT_DECOMP(0x08B47D10u, gt::game::st_08B46A3C::func_08B47D10, gt::ReturnKind::Word);
GT_DECOMP(0x08B489D0u, gt::game::st_08B46A3C::func_08B489D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B48A74u, gt::game::st_08B46A3C::func_08B48A74, gt::ReturnKind::Word);
GT_DECOMP(0x08B4AB04u, gt::game::st_08B46A3C::func_08B4AB04, gt::ReturnKind::Word);
GT_DECOMP(0x08B4BCC0u, gt::game::st_08B46A3C::func_08B4BCC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B4E24Cu, gt::game::st_08B46A3C::func_08B4E24C, gt::ReturnKind::Word);
GT_DECOMP(0x08B5236Cu, gt::game::st_08B46A3C::func_08B5236C, gt::ReturnKind::Word);
