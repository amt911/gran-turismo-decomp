// Structured rewrites of functions from 08C5E3A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5E3A0 {

using namespace gt::game::structured;

// Constructor of the object at a0: vtable 0x08CDB7C0 at +0, the boolean flag (a1 != 0) at +4, and the base built by
// 0x08B5C230 at +8.
void func_08C5E3A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7C0u);
    const u32 member = call(rt, ctx, 0x08B5C230u, {self});
    put(rt, self + 8u, member);
}

// The same constructor as 0x08C5E3A0: vtable 0x08CDB7C0 at +0, the boolean flag (a1 != 0) at +4, base 0x08B5C230 at +8.
void func_08C5E3F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    put(rt, self + 4u, flag);
    put(rt, self, 0x08CDB7C0u);
    const u32 member = call(rt, ctx, 0x08B5C230u, {self});
    put(rt, self + 8u, member);
}

// Copies the 5-byte value at a1 into a local, passes it to 0x08C677D4 (a0, &local, a2, sign-extended a3), and returns the
// callee's v0 with v1 = zero-extended low byte of the byte the callee left at +0xC of the local.
void func_08C67B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    const u32 signed_arg = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x30u);
    Saved(rt, ctx, frame, {{31u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    put8(rt, frame.at(0xCu), u8_at(rt, source + 4u));
    put(rt, frame.at(0x8u), word(rt, source));
    const u32 result = call(rt, ctx, 0x08C677D4u, {self, frame.at(0x8u), other, signed_arg});
    const u32 high = given_high(ctx);
    put(rt, frame.at(0x14u), high);
    put8(rt, frame.at(0x4u), u8_at(rt, frame.at(0x14u)));
    give_pair(ctx, result, word(rt, frame.at(0x4u)));
}

// Sets the byte at +0x74 of the sub-object (this + the offset word at vtable - 0xC) to the low byte of a1; the first time
// (flag byte +0x75 = 0) it calls 0x08C5477C(object, 0x20) and sets the flag. Returns this.
void func_08C6FEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 vtable = word(rt, self);
    const u32 object = self + word(rt, vtable - 0xCu);
    if (u8_at(rt, object + 0x75u) == 0u) {
        const u32 result = call(rt, ctx, 0x08C5477Cu, {object, 0x20u});
        put8(rt, object + 0x75u, 1u);
        put8(rt, object + 0x74u, result);
    }
    put8(rt, object + 0x74u, value);
    give(ctx, self);
}

// Stream read into a buffer: while the count is not reached, copies the readable part of the stream's window (fill pointer
// at +0x14, end at +0x18) through 0x08B79A88, then reads one byte through the stream's vtable (slot +0x34); a result of -1
// ends it. Returns the number of bytes delivered.
void func_08C73160(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    Saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {21, 0x24u}, {31, 0x28u}});
    const u32 stream = argument(ctx, 0);
    u32 buffer = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 total = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const u32 position = word(rt, stream + 0x14u);
            const u32 avail = word(rt, stream + 0x18u) - position;
            const u32 remaining = count - total;
            const u32 slot = remaining < avail ? frame.at(4u) : frame.at(0u);
            put(rt, frame.at(0u), avail);
            u32 chunk = 0u;
            if (avail != 0u) {
                put(rt, frame.at(4u), remaining);
                chunk = word(rt, slot);
                call(rt, ctx, 0x08B79A88u, {position, buffer, chunk, remaining});
                total += chunk;
                put(rt, stream + 0x14u, word(rt, stream + 0x14u) + chunk);
                buffer += chunk;
                if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
            }
            const u32 byte = u8_at(rt, buffer);
            const u32 method = word(rt, word(rt, stream) + 0x34u);
            buffer += 1u;
            const u32 result = call_pointer(rt, ctx, method, {stream, byte});
            if (result == 0xFFFFFFFFu) break;
            total += 1u;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
    }
    give(ctx, total);
}

// Stream write from a buffer: the mirror of 0x08C73160. While the count is not reached, copies the writable part of the
// buffer into the stream's window (fill pointer at +0x08, end at +0x0C) through 0x08B79A88, then writes one byte, the
// vtable's slot +0x28 gives the byte's value; a result of -1 ends it. Returns the number of bytes written.
void func_08C7327C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    Saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}, {21, 0x24u}, {31, 0x28u}});
    const u32 stream = argument(ctx, 0);
    u32 buffer = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 total = 0u;
    if (static_cast<s32>(count) > 0) {
        for (;;) {
            const u32 position = word(rt, stream + 0x08u);
            const u32 avail = word(rt, stream + 0x0Cu) - position;
            const u32 remaining = count - total;
            const u32 slot = remaining < avail ? frame.at(4u) : frame.at(0u);
            put(rt, frame.at(0u), avail);
            u32 chunk = 0u;
            if (avail != 0u) {
                put(rt, frame.at(4u), remaining);
                chunk = word(rt, slot);
                call(rt, ctx, 0x08B79A88u, {buffer, position, chunk, remaining});
                total += chunk;
                put(rt, stream + 0x08u, word(rt, stream + 0x08u) + chunk);
                buffer += chunk;
                if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
            }
            const u32 method = word(rt, word(rt, stream) + 0x28u);
            const u32 result = call_pointer(rt, ctx, method, {stream});
            if (result == 0xFFFFFFFFu) break;
            put8(rt, buffer, result);
            total += 1u;
            buffer += 1u;
            if (static_cast<s32>(total) >= static_cast<s32>(count)) break;
        }
    }
    give(ctx, total);
}

// a0 = string rep pointer (length word at -0xC of its characters), a1 = position, a2 = message pointer: returns the
// position, or throws std::out_of_range (0x08B5AEDC) when the position is past the length.
void func_08C73530(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    const u32 message = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (word(rt, data - 0xCu) < position) {
        call(rt, ctx, 0x08B5AEDCu, {message});
        return;
    }
    give(ctx, position);
}

// a0 = string object (characters pointer at +0), a1 = position: the address of the character at the position, or throws
// std::out_of_range (0x08B5AEDC) with the text at 0x08CB581C when the position is not below the length.
void func_08C7359C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (position < word(rt, data - 0xCu)) {
        give(ctx, data + position);
        return;
    }
    give(ctx, 0x08CB581Cu);
    call(rt, ctx, 0x08B5AEDCu, {0x08CB581Cu});
}

// Tail call 0x08C735D0 with a1 = the characters of the string at a1 and a3 = its length word (-0xC from the characters).
void func_08C73718(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 1));
    tail_call(ctx, 0x08C735D0u, {argument(ctx, 0), data, argument(ctx, 2), word(rt, data - 0xCu)});
}

// Tail call 0x08C7366C with a1 = the characters of the string at a1 and a3 = its length word (-0xC from the characters).
void func_08C73724(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 1));
    tail_call(ctx, 0x08C7366Cu, {argument(ctx, 0), data, argument(ctx, 2), word(rt, data - 0xCu)});
}

// Tail call 0x08C73920 with a1 = the characters of the string at a1 and a3 = its length word (-0xC from the characters).
void func_08C739C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 1));
    tail_call(ctx, 0x08C73920u, {argument(ctx, 0), data, argument(ctx, 2), word(rt, data - 0xCu)});
}

} // namespace st_08C5E3A0
} // namespace gt::game

GT_DECOMP(0x08C5E3A0u, gt::game::st_08C5E3A0::func_08C5E3A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C5E3F8u, gt::game::st_08C5E3A0::func_08C5E3F8, gt::ReturnKind::Word);
GT_DECOMP(0x08C67B7Cu, gt::game::st_08C5E3A0::func_08C67B7C, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C6FEE4u, gt::game::st_08C5E3A0::func_08C6FEE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C73160u, gt::game::st_08C5E3A0::func_08C73160, gt::ReturnKind::Word);
GT_DECOMP(0x08C7327Cu, gt::game::st_08C5E3A0::func_08C7327C, gt::ReturnKind::Word);
GT_DECOMP(0x08C73530u, gt::game::st_08C5E3A0::func_08C73530, gt::ReturnKind::Word);
GT_DECOMP(0x08C7359Cu, gt::game::st_08C5E3A0::func_08C7359C, gt::ReturnKind::Word);
GT_DECOMP(0x08C73718u, gt::game::st_08C5E3A0::func_08C73718, gt::ReturnKind::Word);
GT_DECOMP(0x08C73724u, gt::game::st_08C5E3A0::func_08C73724, gt::ReturnKind::Word);
GT_DECOMP(0x08C739C4u, gt::game::st_08C5E3A0::func_08C739C4, gt::ReturnKind::Word);
