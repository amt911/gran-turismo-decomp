// Structured rewrites of functions from 08B2F8A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2F8A4 {

using namespace gt::game::structured;

namespace {

// Address of the caller's frame (the argument registers do not carry it).
static u32 frame_pointer(const AllegrexContext &ctx) { return ctx.gpr[29]; }

} // namespace

// Copies a piece found by 0x08B2F854 from the object's vector: locks the vector at object+0x8FC, copies the piece's
// 0x1A0 bytes to dest plus the trailing pair, unlocks. v0 = 1 when the piece existed, 0 otherwise.
void func_08B2F8A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 dest = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 piece = call(rt, ctx, 0x08B2F854u);
    if (piece == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 vector = object + 0x8FCu;
    call(rt, ctx, guest::heap_lock, {vector});
    for (u32 offset = 0u; offset < 0x1A0u; offset += 0x10u) {
        const u32 w0 = word(rt, piece + offset);
        const u32 w1 = word(rt, piece + offset + 4u);
        const u32 w2 = word(rt, piece + offset + 8u);
        const u32 w3 = word(rt, piece + offset + 0xCu);
        put(rt, dest + offset, w0);
        put(rt, dest + offset + 4u, w1);
        put(rt, dest + offset + 8u, w2);
        put(rt, dest + offset + 0xCu, w3);
    }
    const u32 tail_low = word(rt, piece + 0x1A0u);
    const u32 tail_high = word(rt, piece + 0x1A4u);
    put(rt, dest + 0x1A0u, tail_low);
    put(rt, dest + 0x1A4u, tail_high);
    call(rt, ctx, guest::heap_unlock, {vector});
    give(ctx, 1u);
}

// Claims a free 0x418-byte slot of the table at self+0x12B0 (32 slots, flag word at self+0x16C0+0x418k) when the signed
// argument t1 is below 0x401: locks the vector, zeroes the slot's 0x400 bytes with memset, stores the caller's values
// (a2, a3 at +8/+0xC; t0, t1, t2 at the claim record's +0x408..+0x410), copies t1 bytes from t0 through memcpy, unlocks.
// Returns 1 when a slot was claimed, else 0.
void func_08B30538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 data = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    const u32 extra = argument(ctx, 6);
    GuestFrame frame(ctx, 0x30u);
    u32 claimed = 0u;
    if (signed_of(argument(ctx, 5)) < 0x401) {
        const u32 vector = self + 0x8FCu;
        call(rt, ctx, guest::heap_lock, {vector});
        for (u32 index = 0u; index < 0x20u; ++index) {
            const u32 slot = self + 0x12B0u + index * 0x418u;
            if (word(rt, self + 0x16C0u + index * 0x418u) != 0u) continue;
            put(rt, slot + 8u, 0u);
            put(rt, slot + 0xCu, 0u);
            call(rt, ctx, guest::memset, {slot + 0x10u, 0u, 0x400u});
            put(rt, slot + 8u, value_lo);
            put(rt, slot + 0xCu, value_hi);
            claimed = 1u;
            const u32 claim = slot + 8u;
            put(rt, claim + 0x408u, 0u);
            put(rt, claim + 0x40Cu, 0u);
            put(rt, claim + 0x410u, 0u);
            call(rt, ctx, guest::memcpy, {slot + 0x10u, data, size});
            put(rt, claim + 0x40Cu, extra);
            put(rt, claim + 0x408u, size);
            break;
        }
        call(rt, ctx, guest::heap_unlock, {vector});
    }
    give(ctx, claimed);
}

// A read/write request: (this, a1, offset = a2:a3, data = t0, size = t1, extra = t2, flag = t3; caller frame +0x60 =
// direct byte, +0x64 = done byte pointer). With the direct byte set it goes to 0x08B30538; otherwise 0x08B2F704 is asked
// first, a message on the stack is sent through the import 0x08C7AEC0 on the handle at this+0xC, and on success the
// offset is noted in the first free of 16 slots at this+0x95B8. v0 = v1 = the answer.
void func_08B30660(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    const u32 data = argument(ctx, 4);
    const u32 size = argument(ctx, 5);
    const u32 extra = argument(ctx, 6);
    u32 flag = argument(ctx, 7) & 0xFFu;
    const u32 incoming = frame_pointer(ctx);
    GuestVarFrame frame(ctx, 0x60u);
    const u32 handle = word(rt, self + 0xCu);
    const u32 direct = u8_at(rt, incoming + 0x60u);
    const u32 done = word(rt, incoming + 0x64u);
    put(rt, frame.at(0x18u), extra);
    put(rt, frame.at(0x10u), low);
    put(rt, frame.at(0x14u), high);
    u32 answer = 0u;
    if (signed_of(handle) >= 0) {
        u32 second = 0u;
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        if ((low & 1u) != 0u) {
            second = 0xFFFFFFFFu;
            put(rt, frame.at(8u), 0xFFFFFFFFu);
            put(rt, frame.at(0xCu), 0xFFFFFFFFu);
            put(rt, frame.at(0x10u), low & ~1u);
        } else if (u8_at(rt, self + 5u) == 0u) {
            put(rt, frame.at(8u), low);
            put(rt, frame.at(0xCu), high);
            put(rt, frame.at(0x10u), word(rt, self + 0xA8u));
            put(rt, frame.at(0x14u), word(rt, self + 0xACu));
        }
        const u32 position = word(rt, frame.at(0x10u));
        const u32 position_high = word(rt, frame.at(0x14u));
        const u32 mode = word(rt, frame.at(0x18u));
        const bool fits = signed_of(size) < 0x401;
        if (direct != 0u) {
            if (fits) {
                answer = call(rt, ctx, 0x08B30538u, {self, second, position, position_high, data, size, mode});
            }
        } else {
            if (flag != 0u) flag = fits ? 1u : 0u;
            const GuestResult cached = call_full(rt, ctx, 0x08B2F704u, {self, second, position, position_high});
            if (cached.v0 != 0u) {
                if (flag != 0u) {
                    answer = call(rt, ctx, 0x08B30538u, {self, cached.a1, position, position_high, data, size, mode});
                }
            } else {
                const u32 message = frame.alloca_bytes(size, 0x2Au, 4u);  // from here on the callees run below the message
                const u32 key_low = word(rt, frame.at(8u));
                const u32 key_high = word(rt, frame.at(0xCu));
                put(rt, message, mode);
                put(rt, message + 4u, key_low);
                put(rt, message + 8u, key_high);
                const u32 length = size + 0xCu;
                put(rt, frame.at(0u), position);
                put16(rt, frame.at(4u), u16_at(rt, frame.at(0x14u)));
                call(rt, ctx, guest::memcpy, {message + 0xCu, data, size});
                const GuestResult sent = call_full(rt, ctx, 0x08C7AEC0u, {handle, frame.at(0u), length, message});
                if (signed_of(sent.v0) < 0) {
                    if (sent.v0 == 0x80410818u) {
                        if (flag != 0u) {
                            answer = call(rt, ctx, 0x08B30538u,
                                          {self, sent.a1, word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)), data, size,
                                           word(rt, frame.at(0x18u))});
                        } else if (done != 0u) {
                            put8(rt, done, 1u);
                        }
                    }
                } else {
                    if (flag != 0u) call(rt, ctx, guest::heap_lock, {self + 0x8FCu});
                    for (u32 index = 0u; index != 0x10u; ++index) {
                        const u32 at = self + 0x95B8u + index * 8u;
                        if ((word(rt, at) | word(rt, at + 4u)) != 0u) continue;
                        put(rt, at, word(rt, frame.at(0x10u)));
                        put(rt, at + 4u, word(rt, frame.at(0x14u)));
                        break;
                    }
                    if (flag != 0u) call(rt, ctx, guest::heap_unlock, {self + 0x8FCu});
                    answer = 1u;
                }
            }
        }
    }
    give(ctx, answer);
}

// Copies the 0x14-byte record at a1 (word to +4, 8 bytes to +8 through 0x08B7C830, the six bytes at +0xC to +0x10) into
// a stack buffer, clears destination+8 and hands the buffer to 0x08C7AEE0 (a1 = byte 4, a2 = byte 5 of the record).
// Returns 1 when that call's result is non-negative, else 0.
void func_08B3209C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), word(rt, record));
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0u), 0u);
    call(rt, ctx, 0x08B7C830u, {frame.at(8u), record + 4u, 8u});
    const u32 tail = record + 0xCu;
    const u32 value = word(rt, tail);
    const u32 byte4 = u8_at(rt, tail + 4u);
    const u32 byte5 = u8_at(rt, tail + 5u);
    put(rt, destination + 8u, 0u);
    put(rt, frame.at(0x10u), value);
    put8(rt, frame.at(0x14u), byte4);
    put8(rt, frame.at(0x15u), byte5);
    put(rt, frame.at(0x18u), 0u);
    const u32 result = call(rt, ctx, 0x08C7AEE0u, {frame.at(0u), byte4, byte5});
    give(ctx, (result >> 31) ^ 1u);
}

// Virtual calls on the object: slot 0x60, and when that returns 0, slot 0x58. If either is non-zero and the flag at +4
// is clear, sets the flag and runs 0x08C7AEC8; a negative result clears it again. Returns 1 only when that call's result
// is non-negative and the flag was clear, else 0.
void func_08B325E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    bool go = call_virtual(rt, ctx, object, 0x60u, {object}) != 0u;
    if (!go) go = call_virtual(rt, ctx, object, 0x58u, {object, 2u}) != 0u;
    if (go && word(rt, object + 4u) != 1u) {
        put(rt, object + 4u, 1u);
        const s32 status = signed_of(call(rt, ctx, 0x08C7AEC8u, {object}));
        if (status >= 0) {
            result = 1u;
        } else {
            put(rt, object + 4u, 0u);
        }
    }
    give(ctx, result);
}

} // namespace st_08B2F8A4
} // namespace gt::game

GT_DECOMP(0x08B2F8A4u, gt::game::st_08B2F8A4::func_08B2F8A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B30538u, gt::game::st_08B2F8A4::func_08B30538, gt::ReturnKind::Word);
GT_DECOMP(0x08B30660u, gt::game::st_08B2F8A4::func_08B30660, gt::ReturnKind::Word);
GT_DECOMP(0x08B3209Cu, gt::game::st_08B2F8A4::func_08B3209C, gt::ReturnKind::Word);
GT_DECOMP(0x08B325E0u, gt::game::st_08B2F8A4::func_08B325E0, gt::ReturnKind::Word);
