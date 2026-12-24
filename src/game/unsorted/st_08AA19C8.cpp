// Structured rewrites of functions from 08AA19C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA19C8 {

using namespace gt::game::structured;

// Tail jump to the virtual slot 0x110 of the object `*a0` (a0 and a1 pass through, a2 = 1).
void func_08AA19C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 object = word(rt, self);
    const u32 method = word(rt, object + 0x110u);
    give(ctx, method);
    tail_call(ctx, method, {self, other, 1u});
}

// Reads 2 bytes from the object at a0 (virtual 0x110 into a stack buffer) and stores at a1 the big-endian
// half-word with the high byte sign extended and the result truncated to 16 bits; returns that value.
void func_08AA1A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = word(rt, word(rt, self) + 0x110u);
    call(rt, ctx, method, {self, buffer, 2u});
    put16(rt, destination, 0u);
    u32 value = 0u;
    for (u32 cursor = buffer; cursor != buffer + 2u; ++cursor) {
        const u32 byte = u8_at(rt, cursor);
        value = (static_cast<u32>(signed_of(value << 24) >> 24) << 8) | byte;
    }
    put16(rt, destination, value);
    give(ctx, value);
}

// As 0x08AA1A28 but the high byte is shifted in unsigned; returns the 16-bit big-endian value.
void func_08AA1AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = word(rt, word(rt, self) + 0x110u);
    call(rt, ctx, method, {self, buffer, 2u});
    put16(rt, destination, 0u);
    u32 value = 0u;
    for (u32 cursor = buffer; cursor != buffer + 2u; ++cursor) {
        const u32 byte = u8_at(rt, cursor);
        value = ((value << 8) & 0xFFFFu) | byte;
    }
    put16(rt, destination, value);
    give(ctx, value);
}

// Reads 8 bytes from the object at a0 (virtual 0x110 into a stack buffer) and stores them at a1 as two
// big-endian words (low, high); returns low in v0 and high in v1.
void func_08AA1DE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 buffer = frame.at(0u);
    const u32 method = word(rt, word(rt, self) + 0x110u);
    call(rt, ctx, method, {self, buffer, 8u});
    put(rt, destination, 0u);
    put(rt, destination + 4u, 0u);
    u32 low = 0u;
    u32 high = 0u;
    for (u32 cursor = buffer; cursor != buffer + 8u; ++cursor) {
        const u32 byte = u8_at(rt, cursor);
        high = (high << 8) | (low >> 24);
        low = (low << 8) | byte;
    }
    put(rt, destination, low);
    put(rt, destination + 4u, high);
    give_pair(ctx, low, high);
}

// Reads a string of n = 0x08A71C1C(stream) bytes into the holder *a1 (0x08B86674, made unique by 0x08B88FF8
// when its count is not negative), then tail-jumps to the stream's virtual 0x110(stream, body, n).
void func_08AA1F40(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 n = call(rt, ctx, 0x08A71C1Cu, {stream});
    if (n == 0u) return;
    call(rt, ctx, 0x08B86674u, {text, n, 0u});
    u32 body = word(rt, text);
    const u32 method = word(rt, word(rt, stream) + 0x110u);
    if (signed_of(word(rt, body - 4u)) >= 0) {
        call(rt, ctx, 0x08B88FF8u, {text});
        body = word(rt, text);
    }
    tail_call(ctx, method, {stream, body, n});
}

// Builds a temporary integer object from the signed byte a1 (0x08A85B1C), assigns it to self (0x08A76ABC),
// destroys the temporary; returns self.
void func_08AA2134(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte_value = static_cast<u32>(signed_of(argument(ctx, 1) << 24) >> 24);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x08A85B1Cu, {temporary, byte_value});
    call(rt, ctx, 0x08A76ABCu, {self, temporary});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    give(ctx, self);
}

// Builds a stack record (0x08A6D2D4), assigns it to self (0x08A76ABC), destroys it; returns self.
void func_08AA2D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08A6D2D4u, {record});
    call(rt, ctx, 0x08A76ABCu, {self, record});
    call(rt, ctx, 0x08A5B9ECu, {record});
    give(ctx, self);
}

// Builds a callback list in a stack record, allocates a 0x38-byte object (0x08A5BC20) into slot 4, stores it
// into self (0x08A76AB4), frees the record, then registers 18 name/callback pairs and a final 0x08C307DC
// entry on *self; returns self.
void func_08AA30EC(Runtime &rt, AllegrexContext &ctx) {
    struct Handler {
        u32 name, function;
    };
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 list = frame.at(0u);
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08A69B3Cu, {list, 0x08CB2BCCu});
    const u32 allocated = call(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    call(rt, ctx, 0x08A7E914u, {allocated, list});
    put(rt, slot, allocated);
    call(rt, ctx, 0x08A76AB4u, {self, slot});
    call(rt, ctx, 0x08A69D68u, {list});
    const Handler handlers[18] = {
        {0x08CB2BDCu, 0x08AA34F0u}, {0x08CB2BE0u, 0x08AA3568u}, {0x08CB2BE4u, 0x08AA35E4u}, {0x08CB2BE8u, 0x08AA3660u},
        {0x08CB2BECu, 0x08AA36DCu}, {0x08CB2BF4u, 0x08AA3758u}, {0x08CB2BFCu, 0x08AA37D4u}, {0x08CB2C04u, 0x08AA3850u},
        {0x08CB2C08u, 0x08AA3928u}, {0x08CB2C0Cu, 0x08AA39FCu}, {0x08CB2C14u, 0x08AA3AF8u}, {0x08CB2C1Cu, 0x08AA3BE8u},
        {0x08CB2C24u, 0x08AA3C5Cu}, {0x08CB2C28u, 0x08AA3CD8u}, {0x08CB2C30u, 0x08AA3D54u}, {0x08CB2C38u, 0x08AA3DD0u},
        {0x08CB2C40u, 0x08AA3E4Cu}, {0x08CB2C48u, 0x08AA3EC8u},
    };
    for (const Handler &handler : handlers) {
        const u32 target = word(rt, self);
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2BD4u});
        call(rt, ctx, 0x08B86FB0u, {target, handler.name, handler.function});
    }
    const u32 target = word(rt, self);
    if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2BD4u});
    call(rt, ctx, 0x08C307DCu, {target, 0x08CB2C50u, 0x08AA30A0u, 0u});
    give(ctx, self);
}

// Calls virtual 0x54 of the object held by *a2 (assert 0x08CB2BB8 when null), converts its float result with
// 0x08B663B4, wraps it in a new float object (0x08A87EEC) and assigns that to self unless it is the same slot;
// destroys the temporary. Returns v0 of the destructor call.
void func_08AA3DD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2BB8u});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    const float value = call_float(rt, ctx, method, {object});
    const float converted = call_float(rt, ctx, 0x08B663B4u, {}, {value});
    const u32 slot = frame.at(0u);
    call_float(rt, ctx, 0x08A87EECu, {slot}, {converted});
    if (self != slot) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, slot)});
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// Tail jump to virtual 0x10C of the object held by *a0 (assert 0x08CB2EB8 when null), with a0 = object, a1 and a2
// passed through; v0 holds the method address.
void func_08AA5D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2EB8u});
    const u32 method = word(rt, word(rt, object) + 0x10Cu);
    give(ctx, method);
    tail_call(ctx, method, {object, first, second});
}

} // namespace st_08AA19C8
} // namespace gt::game

GT_DECOMP(0x08AA19C8u, gt::game::st_08AA19C8::func_08AA19C8, gt::ReturnKind::Void);
GT_DECOMP(0x08AA1A28u, gt::game::st_08AA19C8::func_08AA1A28, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1AD8u, gt::game::st_08AA19C8::func_08AA1AD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1DE8u, gt::game::st_08AA19C8::func_08AA1DE8, gt::ReturnKind::Word);
GT_DECOMP(0x08AA1F40u, gt::game::st_08AA19C8::func_08AA1F40, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2134u, gt::game::st_08AA19C8::func_08AA2134, gt::ReturnKind::Word);
GT_DECOMP(0x08AA2D10u, gt::game::st_08AA19C8::func_08AA2D10, gt::ReturnKind::Word);
GT_DECOMP(0x08AA30ECu, gt::game::st_08AA19C8::func_08AA30EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AA3DD0u, gt::game::st_08AA19C8::func_08AA3DD0, gt::ReturnKind::Word);
GT_DECOMP(0x08AA5D2Cu, gt::game::st_08AA19C8::func_08AA5D2C, gt::ReturnKind::Word);
