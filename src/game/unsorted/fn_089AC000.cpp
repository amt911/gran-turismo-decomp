// Functions from 089AC000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x089AC110: four corner calls into 0x089AC0A0 (f12-f15), the last one a tail call; a0 is the same object throughout.
GT_FUNCTION(0x089AC110u, func_089AC110, Word, (Game &game, u32 self, float in12, float in13, float in14, float in15)) {
    Frame frame(game, 0x40u);
    const float two = 2.0f, four = 4.0f;
    const float low_x = in12 - two;
    const float low_y = in13 - two;
    const float high_x = in14 + four;
    const float high_y = in15 + four;
    func_089AC0A0(game, self, low_x, low_y, two, high_y);
    func_089AC0A0(game, self, low_x, low_y, high_x, two);
    func_089AC0A0(game, self, low_x, in13 + in15, high_x, two);
    const float next_f0 = in12 + in14;
    frame.close();
    return func_089AC0A0(game, self, next_f0, low_y, two, high_y);
}

// --- 0x089AC2A8 ---
// Draws a quad or a six-vertex fan: the strip kind comes from 089FA8A0(object); with 4 the six points
// (midpoint + the four corners and the closing corner) go through 089A900C / 089A9064 and the virtual at
// slot 0x10C gets a1 = 5, a2 = 6; otherwise the four corners are built, the virtual at 0x108 runs and the
// virtual at 0x10C gets a1 = 4, a2 = 4. Only points normalized by (f12, f13), which must both be > 0.
GT_FUNCTION(0x089AC2A8u, func_089AC2A8, Void, (Game &game, u32 self, u32 points, u32 object, u32 arrays, float width, float height)) {
    if (width <= 0.0f) return;
    if (height <= 0.0f) return;
    Frame frame(game, 0x140u);
    const s32 kind = static_cast<s32>(func_089FA8A0(game, object));
    if (kind == 4) {
        const u32 a = func_089F9B54(game, object, 0u);
        func_0896418C(game, frame.at(0x60u), a);
        const u32 b = func_089F9B54(game, object, 1u);
        func_0896418C(game, frame.at(0x70u), b);
        const u32 c = func_089F9B54(game, object, 2u);
        func_0896418C(game, frame.at(0x80u), c);
        const u32 d = func_089F9B54(game, object, 3u);
        func_0896418C(game, frame.at(0x90u), d);
        const float x = float_at(game, points);
        const float y = float_at(game, points + 4u);
        const float x2 = float_at(game, points + 8u);
        const float y2 = float_at(game, points + 0xCu);
        const float dx = x2 - x;
        const float dy = y2 - y;
        put_float(game, frame.at(0u), x + dx * 0.5f);
        put_float(game, frame.at(4u), y + dy * 0.5f);
        put_float(game, frame.at(8u), x);
        put_float(game, frame.at(0xCu), y);
        put_float(game, frame.at(0x10u), x2);
        put_float(game, frame.at(0x14u), y);
        put_float(game, frame.at(0x18u), x2);
        put_float(game, frame.at(0x1Cu), y2);
        put_float(game, frame.at(0x20u), x);
        put_float(game, frame.at(0x24u), y2);
        put_float(game, frame.at(0x28u), x);
        put_float(game, frame.at(0x2Cu), y);
        for (u32 i = 0u; i < 6u; ++i) {
            const u32 block = frame.at(0xA0u + 0x10u * i);
            put_float(game, block, 1.0f);
            put_float(game, block + 4u, 1.0f);
            put_float(game, block + 8u, 1.0f);
            put_float(game, block + 0xCu, 1.0f);
        }
        if (arrays != 0u) {
            for (u32 i = 0u; i < 6u; ++i) {
                const float px = float_at(game, frame.at(8u * i));
                const float py = float_at(game, frame.at(8u * i + 4u));
                func_089A900C(game, frame.at(0x30u + 8u * i), arrays, px / width, py / height);
            }
        }
        for (u32 i = 0u; i < 6u; ++i) {
            if (0.0f < dx && 0.0f < dy) {
                const float px = float_at(game, frame.at(8u * i));
                const float py = float_at(game, frame.at(8u * i + 4u));
                func_089A9064(game, frame.at(0xA0u + 0x10u * i), frame.at(0x60u), (px - x) / dx, (py - y) / dy);
            }
        }
        const u32 table = word(game, self);
        const u32 slot = word(game, table + 0x10Cu);
          // the `lui v0, 0x49` the asm leaves at the call
        call_address(game, slot, {self, 5u, 6u, frame.at(0u), arrays != 0u ? frame.at(0x30u) : 0u, frame.at(0xA0u)});
        return;
    }
    const float x = float_at(game, points);
    const float y = float_at(game, points + 4u);
    const float x2 = float_at(game, points + 8u);
    const float y2 = float_at(game, points + 0xCu);
    put_float(game, frame.at(0x30u), x);
    put_float(game, frame.at(0x34u), y);
    put_float(game, frame.at(0x38u), x2);
    put_float(game, frame.at(0x3Cu), y);
    put_float(game, frame.at(0x40u), x);
    put_float(game, frame.at(0x44u), y2);
    put_float(game, frame.at(0x48u), x2);
    put_float(game, frame.at(0x4Cu), y2);
    if (arrays != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const float px = float_at(game, frame.at(0x30u + 8u * i));
            const float py = float_at(game, frame.at(0x34u + 8u * i));
            func_089A900C(game, frame.at(8u * i), arrays, px / width, py / height);
        }
    }
    const u32 slot108 = word(game, word(game, self) + 0x108u);
    const u32 first = func_089F9B54(game, object, 0u);
      // v0 at the jalr is 089F9B54's result, as the asm leaves it
    call_address(game, slot108, {self, first});
    const u32 table = word(game, self);
    const u32 slot10c = word(game, table + 0x10Cu);
    call_address(game, slot10c, {self, 4u, 4u, frame.at(0x30u), arrays != 0u ? frame.at(0u) : 0u, 0u});
}

// 0x089ACEE8 (a0 = self, a1 = a reference-counted object): 0x08968C84(a1) gates it. 0x089A8C70(self) picks the
// rectangle source: its two objects come from 0x089A8C94(self) (the +0x34 fields of two entries) or, when
// 0x089A8C70 answered zero, from the +0x00 / +0x04 / +0x08 / +0x0C floats of 0x089A8B38..0x089A8B80(self). The
// overlap rectangle's x / y and right / bottom edges are compared with the two floats 0x089AA95C(self, sp, sp + 4)
// reads from self + 0xE4 / +0xE8; when the point lies inside, the object replaces self + 0x4C after 0x08A5BA08 /
// 0x08A5B930 refcount it (self + 0x4C added one, the old one released). v0 is whatever the last call of the taken
// path left.
GT_FUNCTION(0x089ACEE8u, func_089ACEE8, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x30u);
    if (func_08968C84(game, object) == 0u) return;
    float left_edge = 0.0f;
    float top_edge = 0.0f;
    float right_edge = 0.0f;
    float bottom_edge = 0.0f;
    if (func_089A8C70(game, self) != 0u) {
        const u32 second = func_089A8C94(game, self);
        const u32 first = func_089A8B98(game, self);
        const float first_x = float_at(game, first);
        const float second_x = float_at(game, second);
        const float first_y = float_at(game, first + 4u);
        const float second_y = float_at(game, second + 4u);
        float min_x = second_x;
        if (second_x < first_x) min_x = first_x;
        float min_y = second_y;
        if (second_y < first_y) min_y = first_y;
        float max_x = second_x + float_at(game, second + 8u);
        const float first_right = first_x + float_at(game, first + 8u);
        if (!(max_x < first_right)) max_x = first_right;
        float max_y = second_y + float_at(game, second + 0xCu);
        const float first_bottom = first_y + float_at(game, first + 0xCu);
        if (!(max_y < first_bottom)) max_y = first_bottom;
        const float width = max_x - min_x;
        const float height = max_y - min_y;
        if (width <= 0.0f || height <= 0.0f) {
            left_edge = 0.0f;
            top_edge = 0.0f;
            right_edge = 0.0f;
            bottom_edge = 0.0f;
        } else {
            right_edge = min_x + width;
            bottom_edge = min_y + height;
            left_edge = min_x;
            top_edge = min_y;
        }
    } else {
        const float first = func_089A8B38(game, self);
        const float second = func_089A8B50(game, self);
        const float third = func_089A8B68(game, self);
        const float fourth = func_089A8B80(game, self);
        left_edge = first;
        top_edge = second;
        right_edge = left_edge + third;
        bottom_edge = top_edge + fourth;
    }
    func_089AA95C(game, self, frame.at(0u), frame.at(4u));
    const float point_x = float_at(game, frame.at(0u));
    if (!(left_edge <= point_x)) return;
    if (!(point_x < right_edge)) return;
    const float point_y = float_at(game, frame.at(4u));
    if (!(top_edge <= point_y)) return;
    if (!(point_y < bottom_edge)) return;
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 previous = word(game, self + 0x4Cu);
    put(game, self + 0x4Cu, object);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
}

// func_089AD4B8(this): the screen bounds of this's rect (0, 0, width func_089A8B68, height func_089A8B80)
// under its matrix (func_089A8B20, corners by func_08B4AD64) handed to func_089AD2F8 as x, y, w, h.
GT_FUNCTION(0x089AD4B8u, func_089AD4B8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const float width = func_089A8B68(game, self);
    const float height = func_089A8B80(game, self);
    const u32 corners = frame.at(16u);
    put_float(game, frame.at(44u), height);
    put_float(game, frame.at(32u), width);
    put_float(game, frame.at(24u), width);
    put_float(game, frame.at(36u), height);
    for (const u32 at : {16u, 20u, 28u, 40u}) put(game, frame.at(at), 0u);
    const u32 matrix = func_089A8B20(game, self);
    (void)func_08B4AD64(game, corners, matrix, corners);
    float max_x = float_at(game, corners), max_y = float_at(game, corners + 4u);
    float min_x = max_x, min_y = max_y;
    for (u32 k = 1u; k < 4u; ++k) {
        const u32 corner = corners + k * 8u;
        (void)func_08B4AD64(game, corner, matrix, corner);
        const float x = float_at(game, corner);
        if (x < min_x) min_x = x;
        if (max_x < x) max_x = x;
        const float y = float_at(game, corner + 4u);
        if (y < min_y) min_y = y;
        if (max_y < y) max_y = y;
    }
    put_float(game, frame.at(0u), min_x);
    put_float(game, frame.at(4u), min_y);
    put_float(game, frame.at(8u), max_x - min_x);
    put_float(game, frame.at(12u), max_y - min_y);
    func_089AD2F8(game, self, frame.at(0u));
}

// func_089AD60C(this) -> whether the two rects func_089A8C94 / func_089A8B98 give overlap (1 when there is
// nothing to clip against, func_089A8C70).
GT_FUNCTION(0x089AD60Cu, func_089AD60C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (func_089A8C70(game, self) == 0u) {
        return 1u;
    }
    const u32 a = func_089A8C94(game, self);
    const u32 b = func_089A8B98(game, self);
    const float ax = float_at(game, a), bx = float_at(game, b);
    const float left = ax < bx ? bx : ax;
    const float by = float_at(game, b + 4u), ay = float_at(game, a + 4u);
    const float top = ay < by ? by : ay;
    const float a_right = ax + float_at(game, a + 8u), b_right = bx + float_at(game, b + 8u);
    const float right = a_right < b_right ? a_right : b_right;
    const float a_bottom = ay + float_at(game, a + 12u), b_bottom = by + float_at(game, b + 12u);
    const float bottom = a_bottom < b_bottom ? a_bottom : b_bottom;
    return (right - left <= 0.0f || bottom - top <= 0.0f) ? 0u : 1u;
}

// 0x089AD750 (a0 = an object with a three-word range at +0x12C; nothing): takes the words at +0x12C, +0x130 and +0x134
// out of the object (zeroing them), spills them to the frame (+8, +0xC, +0x10) and passes them to 0x08BF919C (first,
// middle, the frame area), deletes the range the frame holds afterwards (0x08A5BC54(begin, ((end - begin) >> 2) << 2, 4)),
// formats a temp at frame+4 with 0x089B395C(tag 0x08CF6ED8) and assigns it to the string at +0xB8 (0x08A5BAD8) unless
// they are the same object, then releases the temp.
GT_FUNCTION(0x089AD750u, func_089AD750, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, self + 0x12Cu), middle = word(game, self + 0x130u);
    const u32 last = word(game, self + 0x134u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x130u, 0u);
    put(game, self + 0x134u, 0u);
    put(game, frame.at(8u), first);
    put(game, frame.at(0xCu), middle);
    put(game, frame.at(0x10u), last);
    func_08BF919C(game, first, middle);
    const u32 begin = word(game, frame.at(8u));
    if (begin != 0u) func_08A5BC54(game, begin);
    func_089B395C(game, frame.at(4u), 0x08CF6ED8u);
    if (self + 0xB8u != frame.at(4u)) gt_core_holder_reset(game, self + 0xB8u, word(game, frame.at(4u)));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// 0x089AD9FC (a0 = an object, a2 = a flag): when the flag is 0, 0x089AB370 fills the frame's +8 record, the word at the
// object's +0xB8 (asserted non-null) is staged at the frame's +0 and assigned through 0x08A76AAC(frame + 4, frame), and the
// replaced holder and both temporaries are released; v0 keeps the caller's value when the flag is set.
GT_FUNCTION(0x089AD9FCu, MRenderContext_getCursorProject, Void, (Game &game, u32 self, u32 a1, u32 flag)) {
    Frame frame(game, 0x30u);
    if (flag != 0u) return;
    const u32 record = frame.at(8u);
    const u32 staged = frame.at(4u);
    func_089AB370(game, record, a1);
    const u32 object = word(game, record);
    if (object == 0u) gt_core_null_object_check(game);
    put(game, frame.at(0u), word(game, object + 0xB8u));
    func_08A76AAC(game, staged, frame.at(0u));
    if (self != staged) gt_core_holder_reset(game, self, word(game, staged));
    gt_core_holder_destroy(game, staged);
    gt_core_holder_destroy(game, record);
}

// 0x089ADA98: build a handle at sp+8, unwrap it through 0x089AA5A0, release it, and when non-null build the result at
// sp+4 through 0x08969188 and store it.
GT_FUNCTION(0x089ADA98u, MRenderContext_getPrelightWidget, Word, (Game &game, u32 destination, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 handle_slot = frame.at(8);
    const u32 result_slot = frame.at(4);
    func_089AB370(game, handle_slot, a1);
    const u32 handle = word(game, handle_slot);
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 inner = func_089AA5A0(game, handle);
    result = gt_core_holder_destroy(game, handle_slot);
    if (inner == 0u) return result;
    put(game, frame.at(0), inner);
    func_08969188(game, result_slot, frame.at(0));
    if (destination != result_slot) gt_core_holder_reset(game, destination, word(game, result_slot));
    return gt_core_holder_destroy(game, result_slot);
}

// func_089ADC30(holder *out, _, n, holder): n == 0 reads the setting (func_089AA658) of the context
// func_089AB370 gives into out; n > 0 stores the held value into it (func_089ABDCC), or resets it
// (func_089ABF68) when nothing is held.
GT_FUNCTION(0x089ADC30u, func_089ADC30, Void, (Game &game, u32 out, u32 a1, u32 n, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 context = frame.at(4u);
    if (n == 0u) {
        (void)func_089AB370(game, context, a1);
        const u32 settings = word(game, context);
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)func_089AA658(game, frame.at(0u), settings);
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        (void)gt_core_holder_destroy(game, frame.at(0u));
        gt_core_holder_destroy(game, context);
        return;
    }
    if (static_cast<s32>(n) <= 0) return;
    (void)func_089AB370(game, context, a1);
    if (word(game, holder) == 0u) {
        const u32 settings = word(game, context);
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)func_089ABF68(game, settings);
    } else {
        (void)func_089A6B34(game, frame.at(8u), holder);
        const u32 settings = word(game, context);
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)func_089ABDCC(game, settings, frame.at(8u));
        (void)gt_core_holder_destroy(game, frame.at(8u));
    }
    gt_core_holder_destroy(game, context);
}

GT_FUNCTION(0x089AE3C4u, func_089AE3C4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBB598u);
    gt_libc_free(game, word(game, self + 0xB0u));
    gt_libc_free(game, word(game, self + 0x58u));
    func_08BF8B64(game, self + 0x178u);
    const u32 vector = self + 0x12Cu;  // s0
    func_08BF919C(game, word(game, vector), word(game, vector + 4u));
    const u32 begin = word(game, vector);
    const s32 count = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
    if (begin != 0u) func_08A5BC54(game, begin);
    gt_core_holder_destroy(game, self + 0xB8u);
    gt_core_holder_destroy(game, self + 0x68u);
    for (u32 offset = 0x54u; offset >= 0x40u; offset -= 4u) {
                                                                u32 slot = self + offset;
                                                                const u32 held = word(game, slot);
                                                                if (held != 0u) gt_core_object_release_weak(game, held);
                                                            }
    {
        u32 vector = self + 0x30u;
        u32 scratch = frame.at(2u);
        func_08BF8B48(game, word(game, vector), word(game, vector + 4u));
        const u32 begin = word(game, vector);
        const s32 count = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
        if (begin != 0u) func_08A5BC54(game, begin);
    }
    {
        u32 vector = self + 0x24u;
        u32 scratch = frame.at(1u);
        func_08BF8B48(game, word(game, vector), word(game, vector + 4u));
        const u32 begin = word(game, vector);
        const s32 count = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
        if (begin != 0u) func_08A5BC54(game, begin);
    }
    {
        u32 vector = self + 0x18u;
        u32 scratch = frame.at(0u);
        func_08BF8B48(game, word(game, vector), word(game, vector + 4u));
        const u32 begin = word(game, vector);
        const s32 count = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
        if (begin != 0u) func_08A5BC54(game, begin);
    }
    func_08A780B0(game, self);
    func_08A5BC54(game, self);
}

// func_089AF890(this): +0x70 = 5, +0x108 = 0, +0x10C = 0, byte +0x120 = 1, func_08BFB8DC(+0x18 / +0x24 / +0x30,
// 10), then the virtual +0x160 of the object at +0xBC (this) when there is one (tail call).
GT_FUNCTION(0x089AF890u, func_089AF890, Void, (Game &game, u32 self)) {
    put(game, self + 112u, 5u);
    put(game, self + 264u, 0u);
    put(game, self + 268u, 0u);
    put8(game, self + 288u, 1u);
    {
        Frame frame(game, 0x10u);
        for (const u32 offset : {24u, 36u, 48u}) (void)func_08BFB8DC(game, self + offset, 10u);
    }
    const u32 object = word(game, self + 188u);
    if (object == 0u) return;
    call_address(game, word(game, word(game, object) + 352u), {object, self});
}

GT_FUNCTION(0x089AF91Cu, func_089AF91C, Word, (Game &game, u32 self)) {
    constexpr u32 kLock = 0x08CF4AA4u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, kLock);
    const u32 count = static_cast<u32>(static_cast<s32>(word(game, self + 0x34u) - word(game, self + 0x30u)) >> 2);
    gt_libc_page_heap_heap_unlock(game, kLock);
    return count;
}

// 0x089AF974 (a0 = an object): 0x089AA658(frame, a0) fills the frame, 0x089AF91C(a0) answers a count, and one more is added
// when the object at the frame's +0 (asserted non-null) answers true through both 0x089A717C and 0x089A7120; v0 is that sum.
GT_FUNCTION(0x089AF974u, func_089AF974, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089AA658(game, frame.at(0u), self);
    const u32 counted = func_089AF91C(game, self);
    u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    u32 extra = 0u;
    if (func_089A717C(game, object) != 0u) {
        object = word(game, frame.at(0u));
        if (object == 0u) gt_core_null_object_check(game);
        extra = func_089A7120(game, object) != 0u ? 1u : 0u;
    }
    gt_core_holder_destroy(game, frame.at(0u));
    return extra + counted;
}

GT_FUNCTION(0x089AFA10u, func_089AFA10, Void, (Game &game, u32 self, u32 list, u32 out)) {
    constexpr u32 kFunctorVtable = 0x08CCFD88u;
    constexpr u32 kEntryVtable = 0x08CCEAC8u;
    constexpr u32 kEntryHandler = 0x08BF8A30u;
    constexpr u32 kEmptyFunctorVtable = 0x08CCEAB8u;
    constexpr u32 kListLock = 0x08CF4AA4u;
    constexpr u32 kFlagLock = 0x08CF4A7Cu;
    Frame frame(game, 0x70u);
    const u32 functor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    put(game, functor, kFunctorVtable);
    put(game, frame.at(0x34u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), header);
    put(game, frame.at(0x30u), header);
    const u32 key = func_089FEDFC(game);
    put(game, frame.at(4u), key);
    const u32 found = func_08BF9104(game, map, frame.at(4u));
    u32 node = found;
    if (found == header || word(game, frame.at(4u)) < word(game, found + 0x10u)) {
        put(game, frame.at(8u), word(game, frame.at(4u)));
        put(game, frame.at(0xCu), 0u);
        node = func_08BF99BC(game, map, found, frame.at(8u));
    }
    const u32 entry = static_cast<u32>(func_08B62344(game, 0xCu));
    put(game, entry, kEntryVtable);
    put(game, entry + 4u, kEntryHandler);
    put(game, entry + 8u, 0u);
    put(game, node + 0x14u, entry);
    const u32 visitor = word(game, self + 0x14u);
    put(game, functor, kEmptyFunctorVtable);
    func_0897876C(game, visitor, functor);

    const u32 copy = frame.at(0x10u);
    put(game, copy, 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    gt_libc_page_heap_heap_lock(game, kListLock);
    if (copy != list) (void)func_08BFBB38(game, copy, list);
    gt_libc_page_heap_heap_unlock(game, kListLock);

    func_08BF9B6C(game, out, word(game, out), word(game, out + 4u));
    const u32 stop = word(game, frame.at(0x14u));
    for (u32 item = word(game, copy); item != stop; item += 4u) {
        const u32 value = word(game, item);
        if ((word(game, value + 0x138u) & 0x200u) != 0u) continue;
        u32 last = word(game, out + 4u);
        if (last != word(game, out + 8u)) {
            if (last != 0u) {
                put(game, last, value);
                last = word(game, out + 4u);
            }
            put(game, out + 4u, last + 4u);
        } else {
            func_08BFB9D8(game, out, word(game, out + 4u), item);
        }
    }
    gt_libc_page_heap_heap_lock(game, kListLock);
    if (list != out) (void)func_08BFBB38(game, list, out);
    gt_libc_page_heap_heap_unlock(game, kListLock);
    gt_libc_page_heap_heap_lock(game, kFlagLock);
    put8(game, self + 0x3Cu, 1u);
    gt_libc_page_heap_heap_unlock(game, kFlagLock);
    func_08B1C47C(game);
    func_08BF8B48(game, word(game, copy), word(game, frame.at(0x14u)));
    const u32 data = word(game, copy);
    if (data != 0u) (void)func_08A5BC54(game, data);
    put(game, functor, kEmptyFunctorVtable);
    func_089FD82C(game, functor);
}

// func_089AFF3C(first, second): func_089AFE84(first, second) under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AFF3Cu, func_089AFF3C, Void, (Game &game, u32 first, u32 second)) {
    constexpr u32 lock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    func_089AFE84(game, first, second);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
