// Structured rewrites of functions from 08C72194 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C72194 {

using namespace gt::game::structured;

// ostream::put: a1 is the character (low byte); writes it through the stream buffer at the virtual-base +0x78 offset, or
// overflows it; a failed write sets the stream state's error bit. The sentry on the frame is checked again (sync, exception)
// and its destructor's failure handling runs. v0 = the stream.
void func_08C72194(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x20u);
    const auto stream_part = [&](u32 object) { return object + word(rt, word(rt, object) - 0xCu); };
    const auto set_error = [&](u32 part) { call(rt, ctx, 0x08C54CFCu, {part, word(rt, part + 0x14u) | 1u}); };
    const auto finish = [&](u32 kept) {
        const u32 part = stream_part(kept);
        if ((word(rt, part + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
            const u32 buffer = word(rt, stream_part(word(rt, frame.at(4u))) + 0x78u);
            if (buffer != 0u && call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) set_error(stream_part(word(rt, frame.at(4u))));
        }
        give(ctx, stream);
    };
    call(rt, ctx, 0x08C70314u, {frame.at(0u), stream});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 buffer = word(rt, stream_part(stream) + 0x78u);
        const u32 put_pointer = word(rt, buffer + 0x14u);
        const u32 end_pointer = word(rt, buffer + 0x18u);
        if (put_pointer < end_pointer) {
            put8(rt, put_pointer, character & 0xFFu);
            put(rt, buffer + 0x14u, word(rt, buffer + 0x14u) + 1u);
            if (character == 0xFFFFFFFFu) set_error(stream_part(stream));
        } else {
            const u32 answer = call_virtual(rt, ctx, buffer, 0x34u, {buffer, character & 0xFFu});
            if (answer == 0xFFFFFFFFu) set_error(stream_part(stream));
        }
    }
    finish(word(rt, frame.at(4u)));
}

// Checks a lookup (0x08C70314 frame, self, key) and calls the virtual +0x30 with (a1, key); a mismatch sets the state error
// bit. Then the sentry's sync/exception check runs. v0 = self.
void func_08C7240C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const auto part = [&](u32 object) { return object + word(rt, word(rt, object) - 0xCu); };
    const auto set_error = [&](u32 p) { call(rt, ctx, 0x08C54CFCu, {p, word(rt, p + 0x14u) | 1u}); };
    const auto finish = [&]() {
        const u32 sentry = word(rt, frame.at(4u));
        if ((word(rt, part(sentry) + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
            const u32 buffer = word(rt, part(word(rt, frame.at(4u))) + 0x78u);
            if (buffer != 0u && call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) set_error(part(word(rt, frame.at(4u))));
        }
        give(ctx, self);
    };
    call(rt, ctx, 0x08C70314u, {frame.at(0u), self, key});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 target = word(rt, part(self) + 0x78u);
        const u32 answer = call_virtual(rt, ctx, target, 0x30u, {target, value, key});
        if (answer != key) set_error(part(self));
    }
    finish();
}

// Formats the record of self (length +8 >= 2, byte +0x75 marking a cached byte +0x74) into a stack buffer and asks the
// object at +0x78 through virtual +0x30; a mismatch sets the state error bit, then count +8 is cleared. Then the sentry's
// sync/exception check runs. v0 = self.
void func_08C72614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x50u);
    const auto part = [&](u32 object) { return object + word(rt, word(rt, object) - 0xCu); };
    const auto set_error = [&](u32 p) { call(rt, ctx, 0x08C54CFCu, {p, word(rt, p + 0x14u) | 1u}); };
    put8(rt, frame.at(0x10u), argument(ctx, 1));
    call(rt, ctx, 0x08C70314u, {frame.at(0u), self});
    if (u8_at(rt, frame.at(0u)) != 0u) {
        u32 record = part(self);
        const u32 count = word(rt, record + 8u);
        u32 piece = frame.at(0x10u);
        u32 kept = 1u;
        if (static_cast<s32>(count) >= 2) {
            if (u8_at(rt, record + 0x75u) == 0u) {
                put8(rt, record + 0x74u, call(rt, ctx, 0x08C5477Cu, {record, 0x20u}));
                put8(rt, record + 0x75u, 1u);
            }
            piece = frame.alloca_bytes(count, 0x1Eu, 4u);
            call(rt, ctx, 0x08C5F3E4u, {record, static_cast<u32>(s8_at(rt, record + 0x74u)), piece, frame.at(0x10u), count, 1u, 0u});
            kept = count;
        }
        const u32 target = part(self);
        const u32 object = word(rt, target + 0x78u);
        if (call_virtual(rt, ctx, object, 0x30u, {object, piece, kept}) != kept) set_error(target);
        put(rt, part(self) + 8u, 0u);
    }
    const u32 sentry = word(rt, frame.at(4u));
    if ((word(rt, part(sentry) + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 buffer = word(rt, part(word(rt, frame.at(4u))) + 0x78u);
        if (buffer != 0u && call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) set_error(part(word(rt, frame.at(4u))));
    }
    give(ctx, self);
}

// Copies the 8 words a1's vtable +0x10 method writes to a stack buffer into the output a0 (8 words). v0 = a0.
void func_08C72C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call_virtual(rt, ctx, object, 0x10u, {frame.at(0u), object});
    for (u32 i = 0; i < 8u; ++i) put(rt, out + 4u * i, word(rt, frame.at(4u * i)));
    give(ctx, out);
}

// Bytes left in the buffer (+0xC minus +8); when none, tail-calls the virtual +0x1C.
void func_08C73010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 end = word(rt, self + 0xCu);
    const u32 left = end - word(rt, self + 8u);
    if (left != 0u) {
        give_pair(ctx, left, end);
        return;
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x1Cu);
    give_pair(ctx, method, table);
    tail_call(ctx, method, {self});
}

// Next byte of the buffer at +8 when below the end +0xC; otherwise tail-calls the virtual +0x24.
void func_08C73070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 cursor = word(rt, self + 8u);
    if (cursor < word(rt, self + 0xCu)) {
        give(ctx, u8_at(rt, cursor));
        return;
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x24u);
    give_pair(ctx, method, table);
    tail_call(ctx, method, {self, cursor});
}

// Pops the last byte if it equals a1; otherwise tail-calls the virtual +0x2C with (a1 & 0xFF, end, a1).
void func_08C7309C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 end = word(rt, self + 8u);
    const u32 begin = word(rt, self + 4u);
    const s32 wanted = static_cast<s8>(argument(ctx, 1));
    if (begin < end && s8_at(rt, end - 1u) == wanted) {
        put(rt, self + 8u, end - 1u);
        give(ctx, u8_at(rt, end - 1u));
        return;
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x2Cu);
    give_pair(ctx, method, table);
    tail_call(ctx, method, {self, static_cast<u32>(wanted) & 0xFFu, end, static_cast<u32>(wanted)});
}

// Searches the buffer (length at -0xC) for the range a2..a2+a3 via 0x08B8D5D8(base + a2, end, a1, a3 + a1); returns
// the result minus base, or -1 when the length is too small or the result is the end with a3 non-zero.
void func_08C735D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    const u32 base = word(rt, slot);
    const u32 length = word(rt, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = offset + size;
    if (length < wanted) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 found = call(rt, ctx, 0x08B8D5D8u, {base + offset, end, value, size + value});
    if (found == end && size != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, found - base);
}

// Stores the sign-extended byte a2 at a0 when a1 == 1; otherwise tail-calls memset(a0, value, a1). v0 = 1 when stored.
void func_08C73790(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    if (kind == 1u) {
        put8(rt, target, value);
        give_pair(ctx, 1u, kind);
        return;
    }
    tail_call(ctx, 0x08B36018u, {target, value, kind});
}

// Finds the byte a1 in the buffer (word at holder) from offset a2 on; returns the index or -1.
void func_08C73A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 character = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 buffer = word(rt, holder);
    const u32 length = word(rt, buffer - 0xCu);
    if (offset < length) {
        const u32 found = call(rt, ctx, 0x08B79998u,
                               {buffer + offset, static_cast<u32>(static_cast<s8>(character)), length - offset});
        if (found != 0u) {
            give(ctx, found - buffer);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Locks the guard at self + 8 when its flag word is non-negative: tail-calls 0x08C74458(self, a1, 0) when the flag is
// negative; otherwise increments the guard (unless self is the sentinel 0x08D77498) and returns self + 0xC.
void func_08C7452C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, self + 8u);
    if (static_cast<s32>(flag) < 0) {
        tail_call(ctx, 0x08C74458u, {self, argument(ctx, 1), 0u});
        return;
    }
    if (self != 0x08D77498u) call(rt, ctx, 0x08B6085Cu, {self + 8u, 1u});
    give(ctx, self + 0xCu);
}

} // namespace st_08C72194
} // namespace gt::game

GT_DECOMP(0x08C72194u, gt::game::st_08C72194::func_08C72194, gt::ReturnKind::Word);
GT_DECOMP(0x08C7240Cu, gt::game::st_08C72194::func_08C7240C, gt::ReturnKind::Word);
GT_DECOMP(0x08C72614u, gt::game::st_08C72194::func_08C72614, gt::ReturnKind::Word);
GT_DECOMP(0x08C72C84u, gt::game::st_08C72194::func_08C72C84, gt::ReturnKind::Word);
GT_DECOMP(0x08C73010u, gt::game::st_08C72194::func_08C73010, gt::ReturnKind::Word);
GT_DECOMP(0x08C73070u, gt::game::st_08C72194::func_08C73070, gt::ReturnKind::Word);
GT_DECOMP(0x08C7309Cu, gt::game::st_08C72194::func_08C7309C, gt::ReturnKind::Word);
GT_DECOMP(0x08C735D0u, gt::game::st_08C72194::func_08C735D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C73790u, gt::game::st_08C72194::func_08C73790, gt::ReturnKind::Void);
GT_DECOMP(0x08C73A28u, gt::game::st_08C72194::func_08C73A28, gt::ReturnKind::Word);
GT_DECOMP(0x08C7452Cu, gt::game::st_08C72194::func_08C7452C, gt::ReturnKind::Word);
