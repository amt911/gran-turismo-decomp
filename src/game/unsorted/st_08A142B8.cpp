// Structured rewrites of functions from 08A142B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A142B8 {

using namespace gt::game::structured;

// Tail call to 0x08B7C830 with a0 = a0 + 0x10D, a1 = *a1 and a2 = 0x80.
void func_08A142B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 entry = word(rt, argument(ctx, 1));
    tail_call(ctx, 0x08B7C830u, {base + 0x10Du, entry, 0x80u});
}

// When count > 0, asks the holder's object (null reported through 0x08A5BB7C with class 0x08CA9A08) for virtual slot 0x3C and
// keeps the flag 1 if it is non-zero; builds a value with 0x08A14610, passes it and the flag to 0x08A14374, then destroys it.
void func_08A14650(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_arg = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 flag = 1u;
    if (signed_of(count) > 0) {
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9A08u});
        flag = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
    }
    call(rt, ctx, 0x08A14610u, {frame.at(0u), value_arg});
    const u32 value = word(rt, frame.at(0u));
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CA9A6Cu});
    call(rt, ctx, 0x08A14374u, {value, flag});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Tail call to 0x08A14980 with a0 = *0x08CF6230; v0 = 0x08CF0000 on entry (the tail callee's return).
void func_08A14B08(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A14980u, {word(rt, 0x08CF6230u)});
}

// Compares two entries a1 and a2 and returns 1 when the first sorts before the second: same owner compares the signed words
// at +0x28 then the unsigned words at +0; different owners compare the owners' bounds (0x08969B98 into top/left pairs) top
// then left, repeat with the entries' own bounds on a tie, and end on the unsigned words at +0. NaN falls through.
void func_08A15BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{31u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {21u, 0x24u}, {20u, 0x20u}});
    const u32 owner_first = call(rt, ctx, 0x08965CE0u, {word(rt, first)});
    const u32 owner_second = call(rt, ctx, 0x08965CE0u, {word(rt, second)});
    if (owner_first == owner_second) {
        const s32 a = s32_at(rt, first + 0x28u);
        const s32 b = s32_at(rt, second + 0x28u);
        if (a < b) { give(ctx, 1u); return; }
        if (b < a) { give(ctx, 0u); return; }
        give(ctx, word(rt, first) < word(rt, second) ? 1u : 0u);
        return;
    }
    const u32 near_pair = frame.at(0u);  // left at +0, top at +4
    const u32 far_pair = frame.at(8u);   // left at +8, top at +0xC
    const auto bounds = [&](u32 target, u32 at) {
        call(rt, ctx, 0x08969B98u, {target, at, at + 4u, 0u, 0u});
    };
    const auto compare = [&](bool final) -> bool {
        const float top_a = float_at(rt, frame.at(0x4u));
        const float top_b = float_at(rt, frame.at(0xCu));
        if (top_a < top_b) { give(ctx, 1u); return true; }
        if (top_b < top_a) { give(ctx, 0u); return true; }
        const float left_a = float_at(rt, frame.at(0u));
        const float left_b = float_at(rt, frame.at(0x8u));
        if (left_a < left_b) { give(ctx, 1u); return true; }
        if (left_b < left_a) { give(ctx, 0u); return true; }
        give(ctx, final ? (word(rt, first) < word(rt, second) ? 1u : 0u) : 0u);
        return final;
    };
    bounds(owner_first, near_pair);
    bounds(owner_second, far_pair);
    if (compare(false)) return;
    bounds(word(rt, first), near_pair);
    bounds(word(rt, second), far_pair);
    compare(true);
}

// Dispatches on the mode at +0 of self: 0 calls 0x08A15800(self, a1, a2, 0), 1 or 2 calls 0x08A15BA8(self, a1, a2, 1); any
// other mode returns 0 (a3 = the mode < 3 test, 0 or 1).
void func_08A15D54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const s32 mode = s32_at(rt, self);
    if (mode != 0 && (mode < 0 || mode >= 3)) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    if (mode == 0) call(rt, ctx, 0x08A15800u, {self, arg1, arg2, 0u});
    else call(rt, ctx, 0x08A15BA8u, {self, arg1, arg2, 1u});
}

// Lays out the rectangle of self from the attributes of obj: six callees fill frame slots (two float pairs, four integers,
// two floats, four flag bytes), ex/ey are computed from the self bounds, x/w and y/h are chosen by the flag bytes, and
// 0x08A17014(self, obj, x, y, w, h) is called with f12..f15; its result is returned.
void func_08A17104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 obj = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x0896A35Cu, {obj, frame.at(4u), frame.at(8u), 0u, 0u});
    call(rt, ctx, 0x0896B7ACu, {obj, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08966B20u, {obj, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    const auto integer = [&](u32 offset) { return s32_at(rt, frame.at(offset)); };
    const auto as_float = [](s32 value) { return static_cast<float>(value); };
    const float x0 = float_at(rt, self), x1 = float_at(rt, self + 4u);
    const float y0 = float_at(rt, self + 8u), y1 = float_at(rt, self + 0xCu);
    const float ex = (x1 - x0) - ((as_float(integer(0x14u)) + float_at(rt, frame.at(0xCu))) + as_float(integer(0x18u)));
    const float ey = (y1 - y0) - ((as_float(integer(0x1Cu)) + float_at(rt, frame.at(0x10u))) + as_float(integer(0x20u)));
    call(rt, ctx, 0x08967380u, {obj, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x0896726Cu, {obj, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x089672C8u, {obj, frame.at(2u), frame.at(3u)});
    call(rt, ctx, 0x089670A0u, {obj});
    const u32 b0 = u8_at(rt, frame.at(0u)), b1 = u8_at(rt, frame.at(1u));
    const u32 b2 = u8_at(rt, frame.at(2u)), b3 = u8_at(rt, frame.at(3u));
    float x, y, w, h;
    if (b0 != 0u) {
        if (b2 != 0u) {
            const float lo = float_at(rt, self), hi = float_at(rt, self + 4u);
            const s32 total = signed_of(word(rt, frame.at(0x14u)) + word(rt, frame.at(0x18u)));
            w = (hi - lo) - as_float(total);
            x = lo + as_float(integer(0x14u));
        } else {
            const float step = psp_mul(ex, float_at(rt, frame.at(0x24u)));
            x = (float_at(rt, self) + step) + as_float(integer(0x14u));
            w = float_at(rt, frame.at(0xCu));
        }
    } else if (0.0f < ex) {
        float position = float_at(rt, frame.at(4u));
        const float floor_x = float_at(rt, self) + as_float(integer(0x14u));
        w = float_at(rt, frame.at(0xCu));
        if (position < floor_x) {
            position = floor_x;
        } else {
            const float ceiling_x = (float_at(rt, self + 4u) - as_float(integer(0x18u))) - w;
            if (ceiling_x < position) position = ceiling_x;
        }
        x = position;
    } else {
        x = float_at(rt, self) + as_float(integer(0x14u));
        w = float_at(rt, frame.at(0xCu));
    }
    if (b1 != 0u) {
        if (b3 != 0u) {
            const float lo = float_at(rt, self + 8u), hi = float_at(rt, self + 0xCu);
            const s32 total = signed_of(word(rt, frame.at(0x1Cu)) + word(rt, frame.at(0x20u)));
            h = (hi - lo) - as_float(total);
            y = lo + as_float(integer(0x1Cu));
        } else {
            const float step = psp_mul(ey, float_at(rt, frame.at(0x28u)));
            y = (float_at(rt, self + 8u) + step) + as_float(integer(0x1Cu));
            h = float_at(rt, frame.at(0x10u));
        }
    } else if (0.0f < ey) {
        float position = float_at(rt, frame.at(8u));
        const float floor_y = float_at(rt, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(rt, frame.at(0x10u));
        if (position < floor_y) {
            position = floor_y;
        } else {
            const float ceiling_y = (float_at(rt, self + 0xCu) - as_float(integer(0x20u))) - h;
            if (ceiling_y < position) position = ceiling_y;
        }
        y = position;
    } else {
        y = float_at(rt, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(rt, frame.at(0x10u));
    }
    call(rt, ctx, 0x08A17014u, {self, obj}, {x, y, w, h});
}

// Tail call to 0x08A174CC with a0 = 0 and a1 = 0xFFFF.
void func_08A1759C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A174CCu, {0u, 0xFFFFu});
}

// Tail call to 0x08A174CC with a0 = 1 and a1 = 0xFFFF.
void func_08A175A8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A174CCu, {1u, 0xFFFFu});
}

// Under the lock 0x08CF6250: when the registered key 0x08CF6248 equals key, the object 0x08CF6240 (if non-null) gets virtual
// slot 0xC with 1; otherwise the list from 0x08A17698 is walked for the first node whose +0xC equals key and 0x08C18DDC(list,
// node) is called for it. The lock is released by a tail call to 0x08B3457C.
void func_08A17A28(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    constexpr u32 lock = 0x08CF6250u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {lock});
        if (word(rt, 0x08CF6248u) == key) {
            const u32 object = word(rt, 0x08CF6240u);
            if (object != 0u) call_virtual(rt, ctx, object, 0xCu, {object, 1u});
        } else {
            const u32 list = call(rt, ctx, 0x08A17698u, {});
            if (word(rt, list) != list) {
                const u32 second = call(rt, ctx, 0x08A17698u, {});
                u32 node = word(rt, second);
                const u32 head = call(rt, ctx, 0x08A17698u, {});
                while (node != head) {
                    if (word(rt, node + 0xCu) == key) {
                        const u32 holder = call(rt, ctx, 0x08A17698u, {});
                        call(rt, ctx, 0x08C18DDCu, {holder, node});
                        break;
                    }
                    node = word(rt, node);
                }
            }
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Calls 0x089670A0(a1) and returns 2 when its result is 2 or 3, else 1.
void func_08A17B38(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = call(rt, ctx, 0x089670A0u, {argument(ctx, 1)});
    give(ctx, result - 2u < 2u ? 2u : 1u);
}

} // namespace st_08A142B8
} // namespace gt::game

GT_DECOMP(0x08A142B8u, gt::game::st_08A142B8::func_08A142B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A14650u, gt::game::st_08A142B8::func_08A14650, gt::ReturnKind::Word);
GT_DECOMP(0x08A14B08u, gt::game::st_08A142B8::func_08A14B08, gt::ReturnKind::Word);
GT_DECOMP(0x08A15BA8u, gt::game::st_08A142B8::func_08A15BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08A15D54u, gt::game::st_08A142B8::func_08A15D54, gt::ReturnKind::Word);
GT_DECOMP(0x08A17104u, gt::game::st_08A142B8::func_08A17104, gt::ReturnKind::Word);
GT_DECOMP(0x08A1759Cu, gt::game::st_08A142B8::func_08A1759C, gt::ReturnKind::Word);
GT_DECOMP(0x08A175A8u, gt::game::st_08A142B8::func_08A175A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A17A28u, gt::game::st_08A142B8::func_08A17A28, gt::ReturnKind::Word);
GT_DECOMP(0x08A17B38u, gt::game::st_08A142B8::func_08A17B38, gt::ReturnKind::Word);
