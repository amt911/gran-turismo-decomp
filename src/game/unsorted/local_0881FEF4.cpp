// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

bool entry_less(Game &game, u32 left, u32 right) {
    u32 left_node = word(game, left + 4u);
    if (left_node == 0u) {
        gt_core_null_object_check(game);
        left_node = word(game, left + 4u);
    }
    u32 right_node = word(game, right + 4u);
    if (right_node == 0u) {
        gt_core_null_object_check(game);
        right_node = word(game, right + 4u);
    }
    const s32 left_key = signed_of(word(game, left_node + 0x14u));
    const s32 right_key = signed_of(word(game, right_node + 0x14u));
    if (left_key < right_key) return true;
    if (right_key < left_key) return false;
    return signed_of(gt_libc_strcmp(game, word(game, left), word(game, right))) < 0;
}

float fmul(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    return hot::psp_mul(a, b);
}

float fadd(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) != (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a + b;
}

float fsub(float a, float b) {
    constexpr u32 kDefaultNaN = 0x7FC00000u;
    if (std::isnan(a) || std::isnan(b)) return std::bit_cast<float>(kDefaultNaN);
    if (std::isinf(a) && std::isinf(b) && ((a > 0.0f) == (b > 0.0f))) return std::bit_cast<float>(kDefaultNaN);
    return a - b;
}

void spin(u32 start) {
    u32 value = start;
    do { value -= 2u; } while (value != 0xFFFFFFFFu);
}

void release_slot(Game &game, u32 slot, u32 extra) {
    const u32 value = word(game, slot);
    const u32 block = value - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, value - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

bool probe_first_item(Game &game, u32 out, u32 vector, u32 empty_rep) {
    func_08A759E0(game, out, vector, 0u);
    const u32 found = word(game, out);
    const u32 empty = word(game, empty_rep);  // `lw s1, %lo(global)`: the rep pointer the global holds
    func_08A69D68(game, out);
    return found == empty;
}

} // namespace

// --- 0x0881FEF4: a1 = a mode (below 5 does nothing: the `slti`/`bnez` at the head jumps to the epilogue), a2 = the output
// block (a pointer at +0 and four smart-pointer destinations at +4 / +8 / +0xC / +0x10). The object at *(a2) is asked for a
// 16-byte value through its vtable slot +0xC, which is converted (0x08B88F44) and parsed into a 0x3C-byte block on the
// frame (0x08B10204). A non-zero first word takes the 0x08A40C14 path; a zero one walks the scene (0x08A32A94, 0x08A32350,
// 0x08B35254, 0x08A40C24, 0x08A5B9EC). Then *(a2)+4 is looked up (0x08A76ABC) and its virtual +0x70 read (0x08A40CF8,
// 0x08A41258), *(a2)+8 the same way (0x08A5BAD8), and the count from 0x08A40BF8 is handed to 0x0881FAF8 with the block at
// +0x34. For every element an identifier pair (0x08930170) and a float (virtual +0x54) go to 0x0881FB28 against the record
// at +0x48. The frame's smart pointers are released at the end.
GT_FUNCTION(0x0881FEF4u, func_0881FEF4, Void, (Game &game, u32, u32 mode, u32 output)) {
    Frame frame(game, 0x100u);
    if (static_cast<s32>(mode) < 5) return;
    const u32 object = word(game, output);
    if (object == 0u) gt_core_null_object_check(game);
    // A 16-byte value through vtable +0xC (the value slot at 0x18 receives it, the object is its second argument), then
    // 0x08B88F44 converts it into the 0x14 slot and 0x08B10204 parses it into the 0x90 block of the frame.
    const u32 value_slot = frame.at(0x18u);
    call_pointer(game, word(game, word(game, object) + 0xCu), {value_slot, object});
    func_08B88F44(game, frame.at(0x14u), value_slot);
    func_08B10204(game, frame.at(0x90u), word(game, frame.at(0x14u)), 1u);
    // 0x3C bytes: twelve words in 16-byte chunks plus the three after them (the asm stores those three out of order).
    for (u32 index = 0u; index != 15u; ++index)
        put(game, frame.at(0x48u) + index * 4u, word(game, frame.at(0x90u) + index * 4u));
    if (word(game, frame.at(0x48u)) != 0u) {
        func_08A40C14(game, frame.at(0x1Cu), 0x08CF6ED8u);
    } else {
        func_08A32A94(game, frame.at(0x38u));
        const u32 scene = word(game, frame.at(0x38u));
        if (scene == 0u) gt_core_null_object_check(game);
        const u32 pair_value = word(game, frame.at(0x68u));
        func_08A32350(game, scene, pair_value, word(game, frame.at(0x58u)));
        gt_libc_free(game, pair_value);
        const u32 again = word(game, frame.at(0x38u));
        if (again == 0u) gt_core_null_object_check(game);
        func_08A40C24(game, frame.at(0x1Cu), again + 0x14u);
        gt_core_holder_destroy(game, frame.at(0x38u));
    }
    release_slot(game, frame.at(0x14u), frame.at(2u));
    // *(a2)+4 -> the 0x20 slot; its virtual +0x70 (a0 = 0x10, a2 = the 0x20 slot) -> the 0x24 slot; then the count.
    func_08A76ABC(game, frame.at(0x20u), output + 4u);
    const u32 first = word(game, frame.at(0x1Cu));
    if (first == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, first) + 0x70u), {frame.at(0x10u), first, frame.at(0x20u)});
    func_08A40CF8(game, frame.at(0x24u), frame.at(0x10u));
    gt_core_holder_destroy(game, frame.at(0x10u));
    const u32 counted = word(game, frame.at(0x24u));
    if (counted == 0u) gt_core_null_object_check(game);
    func_08A41258(game, frame.at(0x28u), counted, 0u);
    // *(a2)+8 -> the 0x2C slot, the same virtual through the 8 / 0xC slots, then the 0x24 slot is replaced from the 0xC one.
    func_08A76ABC(game, frame.at(0x2Cu), output + 8u);
    const u32 third = word(game, frame.at(0x28u));
    if (third == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, third) + 0x70u), {frame.at(8u), third, frame.at(0x2Cu)});
    func_08A40CF8(game, frame.at(0xCu), frame.at(8u));
    gt_core_holder_reset(game, frame.at(0x24u), word(game, frame.at(0xCu)));
    gt_core_holder_destroy(game, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 list = word(game, frame.at(0x24u));
    if (list == 0u) gt_core_null_object_check(game);
    const u32 count = func_08A40BF8(game, list);
    func_0881FAF8(game, count);
    func_08A76ABC(game, frame.at(0x30u), output + 0xCu);
    func_08A76ABC(game, frame.at(0x34u), output + 0x10u);
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 owner = word(game, frame.at(0x24u));
            if (owner == 0u) gt_core_null_object_check(game);
            func_08A41258(game, frame.at(4u), owner, index);
            gt_core_holder_reset(game, frame.at(0x28u), word(game, frame.at(4u)));
            gt_core_holder_destroy(game, frame.at(4u));
            const u32 entry = word(game, frame.at(0x28u));
            if (entry == 0u) gt_core_null_object_check(game);
            func_08A419E0(game, frame.at(0x38u), entry);
            const u32 record = word(game, frame.at(0x38u));
            if (record == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, record) + 0x9Cu), {frame.at(0x3Cu), record, frame.at(0x30u)});
            const u32 inner = word(game, frame.at(0x3Cu));
            if (inner == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, inner) + 0xCu), {frame.at(0x40u), inner});
            const u64 identifier = func_08930170(game, word(game, frame.at(0x40u)));
            const u32 second = word(game, frame.at(0x38u));
            if (second == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, second) + 0x9Cu), {frame.at(0x44u), second, frame.at(0x34u)});
            const u32 number = word(game, frame.at(0x44u));
            if (number == 0u) gt_core_null_object_check(game);
            const float value = call_pointer(game, word(game, word(game, number) + 0x54u), {number}).f0;
            put(game, frame.at(0x48u), static_cast<u32>(identifier));
            put(game, frame.at(0x4Cu), static_cast<u32>(identifier >> 32));
            put_float(game, frame.at(0x50u), value);
            put(game, frame.at(0x54u), index);
            func_0881FB28(game, index, frame.at(0x48u));
            gt_core_holder_destroy(game, frame.at(0x44u));
            release_slot(game, frame.at(0x40u), frame.at(1u));
            gt_core_holder_destroy(game, frame.at(0x3Cu));
            gt_core_holder_destroy(game, frame.at(0x38u));
        }
    }
    gt_core_holder_destroy(game, frame.at(0x34u));
    gt_core_holder_destroy(game, frame.at(0x30u));
    gt_core_holder_destroy(game, frame.at(0x2Cu));
    gt_core_holder_destroy(game, frame.at(0x28u));
    gt_core_holder_destroy(game, frame.at(0x24u));
    gt_core_holder_destroy(game, frame.at(0x20u));
    gt_core_holder_destroy(game, frame.at(0x1Cu));
    release_slot(game, frame.at(0x18u), frame.at(0u));
}

// 0x08A076B4 (a0 = this, a1 = the drawn object, a2 / a3 = two 16-byte blocks, f12 = a length): lays the
// tube around a path out as quads. this->0x11C gives the radius, cut down to half of the smaller position
// axis; the length is added to it for the far ring. The sin/cos table at 0x08CF5F7C (initialized on first
// use under the guard at 0x08CF5F68, as the pointer 0x08CF5F78) rotates eight samples per arc around the
// four per-arc centres, whose floats are the 0x08CDEB50 table paired with this->0x11C and the position;
// four arcs of eight quads and a closing quad each land at sp+0x78, sixty-eight quads of the matrix array
// at sp+0x2D0 (the 74-quad block is pre-filled with 1.0) and, in the end, the object's virtual +0x10C
// draws them (a1 from 0x08C8CC14, 0x4A, the vertices, 0, the matrices).
GT_FUNCTION(0x08A076B4u, func_08A076B4, Void, (Game &game, u32 self, u32 x, u32 block_a, u32 block_b, float length)) {
    Frame frame(game, 0x7E0u);
    // 0x0896A35C(self, 0, 0, sp, sp + 4): two floats of the path position. Nothing writes those slots
    // before they are read again at 0x08A07758, so one read serves both uses.
    func_0896A35C(game, self, 0u, 0u, frame.at(0u), frame.at(4u));
    const float pos_x = float_at(game, frame.at(0u));
    const float pos_y = float_at(game, frame.at(4u));

    // The drawn object's virtual +0x108 takes the first block, then 0x089A9654(x, 0, 0) the position and
    // this->0x11C; its v0 is what the function answers when there is nothing to draw.
    call_virtual(game, x, 0x108u, {x, block_a});
    func_089A9654(game, x, 0u, 0u, pos_x, pos_y, float_at(game, self + 0x11Cu));

    // f24 = min(this->0x11C, min(pos_x, pos_y) * 0.5), then f25 = f24 + the length; not above zero means
    // nothing to draw, with f0 = f25 - f24 (the subtract sits in the branch's delay slot).
    float limit = float_at(game, self + 0x11Cu);
    float smallest = fmul(pos_x, 0.5f);
    const float half_y = fmul(pos_y, 0.5f);
    if (!(smallest < half_y)) smallest = half_y;
    if (!(limit < smallest)) limit = smallest;
    const float span = fadd(limit, length);
    if (!(0.0f < span)) {
        (void)(fsub(span, limit));
        return;
    }
    const float grow = fsub(span, limit);
    const float inner_x = fsub(pos_x, limit);
    const float inner_y = fsub(pos_y, limit);
    const float outer_x = fadd(pos_x, grow);
    const float outer_y = fadd(pos_y, grow);
    const float inward = -grow;

    // The two static guards: 0x08CF5F70 has no initializer, 0x08CF5F68 fills the eight sin/cos pairs at
    // 0x08CF5F7C and stores the table pointer 0x08CF5F78. The steps apart, the delay loops.
    if (u8_at(game, 0x08CF5F70u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08CF5F70u)) != 0u) {
        spin(7u);
        func_08B64494(game, 0x08CF5F70u);
    }
    if (u8_at(game, 0x08CF5F68u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08CF5F68u)) != 0u) {
        float angle = 0.0f;
        for (u32 slot = 0x08CF5F7Cu; slot != 0x08CF5FBCu; slot += 8u) {
            const float sampled = angle;  // f12 for both calls: the step is added after it is loaded
            const float first = func_08B66524(game, sampled);
            angle = fadd(sampled, std::bit_cast<float>(0x3E490FD8u));  // pi / 16, in the delay slot
            const float second = func_08B662C4(game, sampled);
            put_float(game, slot, second);
            put_float(game, slot + 4u, first);
        }
        put(game, 0x08CF5F78u, 0x08CF5F7Cu);
        func_08B64494(game, 0x08CF5F68u);
    }
    spin(0x49u);

    // 74 quads of 1.0 frame the arc quads at sp+0x2D0 (one store of the unrolled fill sits in the
    // loop's delay slot, so the last quad is filled by the iteration before it).
    for (u32 at = 0x2D0u; at != 0x770u; at += 0x10u) {
        put_float(game, frame.at(at), 1.0f);
        put_float(game, frame.at(at + 4u), 1.0f);
        put_float(game, frame.at(at + 8u), 1.0f);
        put_float(game, frame.at(at + 0xCu), 1.0f);
    }

    // The four columns the arc seams and the mirror take their pairs from. The original keeps them in the
    // frame at sp+0x28..0x74 (with an unread prefix at sp+0x08..0x24) and reads them back per arc; they are
    // workspace only, so they live here.
    const float column[4][4] = {
        {limit, 0.0f, limit, inward},
        {pos_x, limit, outer_x, limit},
        {inner_x, pos_y, inner_x, outer_y},
        {0.0f, inner_y, inward, inner_y},
    };

    const u32 out_base = frame.at(0x78u);   // the vertices, nine quads per arc
    const u32 mat_base = frame.at(0x2D0u);  // the quad pairs, 18 per arc
    u32 table = 0x08CDEB50u;                // the per-arc sin/cos pair
    u32 centre = frame.at(0x08u);           // the per-arc centre, two floats
    u32 step = 0u;                          // [sp+0x770]: 0x12 per arc
    u32 seam_at = frame.at(0x100u);         // [sp+0x77C]: the seam quad's second pair
    u32 pair_at = frame.at(0x2D0u + 0x110u);  // [sp+0x780]: the second block's quad per arc
    for (;;) {
        const u32 arc = step / 0x12u;
        u32 quad_out = out_base + step * 8u;
        u32 quad_a = mat_base + step * 16u;
        u32 quad_b = quad_a + 0x10u;
        for (u32 sample = 0u; sample != 0x40u; sample += 8u) {
            func_089641C4(game, quad_a, block_a);
            const float pitch = float_at(game, table);
            const float yaw = float_at(game, table + 4u);
            const u32 circle = word(game, 0x08CF5F78u) + sample;
            const float sin = float_at(game, circle);
            const float cos = float_at(game, circle + 4u);
            const float base_x = float_at(game, centre);
            const float base_y = float_at(game, centre + 4u);
            // (sin, cos) rotated by the arc's angle: the ring offsets on both axes.
            const float around = fsub(fmul(sin, pitch), fmul(cos, yaw));
            const float across = fadd(fmul(sin, yaw), fmul(pitch, cos));
            const float near_x = fadd(fmul(limit, around), base_x);
            const float far_x = fadd(base_x, fmul(span, around));
            const float near_y = fadd(fmul(limit, across), base_y);
            const float far_y = fadd(base_y, fmul(span, across));
            func_089641C4(game, quad_b, block_b);
            put_float(game, quad_out, near_x);
            put_float(game, quad_out + 4u, near_y);
            put_float(game, quad_out + 8u, far_x);
            put_float(game, quad_out + 0xCu, far_y);
            quad_out += 0x10u;
            quad_a += 0x20u;
            quad_b += 0x20u;
        }
        // The arc's closing quad: the first block's quad after the last pair, a seam quad from the
        // column, the second block's quad, and the column's other pair at the mirror.
        {
            u32 destination = mat_base + (step + 0x10u) * 16u;
            func_089641C4(game, destination, block_a);
        }
        const u32 seam = out_base + (step + 0x10u) * 8u;
        put_float(game, seam, column[arc][0]);
        put_float(game, seam + 4u, column[arc][1]);
        func_089641C4(game, pair_at, block_b);
        put_float(game, seam_at, column[arc][2]);
        put_float(game, seam_at + 4u, column[arc][3]);
        step += 0x12u;
        centre += 8u;
        table += 8u;
        seam_at += 0x90u;
        pair_at += 0x120u;
        if (step == 0x48u) break;
    }

    // The tail: both blocks once more at sp+0x750 / sp+0x760, the closing seam quad (0, limit, inward,
    // limit) at sp+0x2B8, and the draw.
    {
        u32 destination = frame.at(0x750u);
        func_089641C4(game, destination, block_a);
    }
    put_float(game, frame.at(0x2B8u), 0.0f);
    put_float(game, frame.at(0x2BCu), limit);
    {
        u32 destination = frame.at(0x760u);
        func_089641C4(game, destination, block_b);
    }
    put_float(game, frame.at(0x2C0u), inward);
    put_float(game, frame.at(0x2C4u), limit);
    const u32 draw = word(game, word(game, x) + 0x10Cu);
      // the `lui v0, 0x49` whose load of a1 sits in the `jalr`'s delay slot
    call_address(game, draw, {x, word(game, 0x08C8CC14u), 0x4Au, out_base, 0u, mat_base});
}

// 0x08A8D574 (owner = a0, vector = a1, mode = a2): the work func_08A8DAB4 hands over after it appended one item to the
// vector at owner + 0x14. A temporary holder (sp + 0x3C) starts empty (func_08A5BAB8 with the empty rep 0x08CF6ED8).
// Item 0 of `vector` is probed twice: when its word is one of the two empty reps (0x08CF6F04, then 0x08CF6F18) the
// temporary takes owner + 0x24 or owner + 0x20 through func_08A5BAD8. Otherwise the scope at owner + 0x20 goes into the
// key's holder (func_08AAE3A8) and is walked: while the scope's table at +0x24 (func_08C2B010) has no entry for item 0
// the walk moves to the parent (func_08AAE358, only while the vector holds two or more items) and ends at a null scope.
// An entry found is taken as the temporary (its word at +0x14) and, when that word's +0x14 is 8, the item is inserted
// with func_08A8D308(sp + 0x2C, owner, key, item, mode) and becomes the temporary.
// The result holder (sp + 0x40) then starts empty (func_08AAE204); an empty temporary makes its source owner + 0x20 and
// walks every item from 0, a filled one starts at item 1 and has its virtual slot 0x18 called once more at the end. Each
// step inserts through func_08A8D308 and asks the temporary's virtual slot 0x18 (a holder written at sp + 0x44 / sp) to
// move on. Finally the result goes back into owner + 0x20 (func_08A5BAD8, unless empty or its own address) and both
// temporaries are released (func_08A5B9EC); v0 is that last release's. A null scope in either walk is reported through
// func_08A5BB7C (0x08CB1D54 on the walk, 0x08CB1D60 on the temporary) and read through anyway, as the original does.
GT_FUNCTION(0x08A8D574u, func_08A8D574, Word, (Game &game, u32 owner, u32 vector, u32 mode)) {
    Frame frame(game, 0x90u);
    const u32 temporary = frame.at(0x3Cu);
    const u32 key = frame.at(0x44u);
    const u32 result = frame.at(0x40u);
    gt_core_holder_copy_2(game, temporary, 0x08CF6ED8u);
    if (probe_first_item(game, frame.at(0x38u), vector, 0x08CF6F04u)) {
        {
            u32 source = owner + 0x24u;
            if (temporary != source) (void)gt_core_holder_reset(game, temporary, word(game, source));
        }
    } else if (probe_first_item(game, frame.at(0x34u), vector, 0x08CF6F18u)) {
        {
            u32 source = owner + 0x20u;
            if (temporary != source) (void)gt_core_holder_reset(game, temporary, word(game, source));
        }
    } else {
        func_08AAE3A8(game, key, owner + 0x20u);
        while (word(game, key) != 0u) {
            func_08A759E0(game, frame.at(0x30u), vector, 0u);
            const u32 entry = func_08C2B010(game, word(game, key) + 0x24u, frame.at(0x30u));
            func_08A69D68(game, frame.at(0x30u));
            const u32 scope = word(game, key);
            if (scope == 0u) (void)gt_core_null_object_check(game);
            if (entry != scope + 0x28u) {
                {
                    u32 source = entry + 0x14u;
                    if (temporary != source) (void)gt_core_holder_reset(game, temporary, word(game, source));
                }
                if (word(game, word(game, temporary) + 0x14u) == 8u) {
                    func_08A759E0(game, frame.at(0x28u), vector, 0u);
                    func_08A8D308(game, frame.at(0x2Cu), owner, key, frame.at(0x28u), mode);
                    gt_core_holder_reset(game, temporary, word(game, frame.at(0x2Cu)));
                    gt_core_holder_destroy(game, frame.at(0x2Cu));
                    func_08A69D68(game, frame.at(0x28u));
                }
                break;
            }
            const auto size = static_cast<s32>(word(game, vector + 4u) - word(game, vector)) >> 2;
            if (static_cast<u32>(size) < 2u) break;
            if (scope == 0u) (void)gt_core_null_object_check(game);
            func_08AAE358(game, frame.at(0x24u), scope);
            gt_core_holder_reset(game, key, word(game, frame.at(0x24u)));
            gt_core_holder_destroy(game, frame.at(0x24u));
        }
        gt_core_holder_destroy(game, key);
    }
    func_08AAE204(game, result, 0x08CF6ED8u);
    if (word(game, temporary) != 0u) {
        for (u32 index = 1u; index < func_08A759BC(game, vector); ++index) {
            const u32 held = word(game, temporary);
            if (held == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, held) + 0x18u), {key, held});
            const u32 scope = word(game, key);
            if (scope != 0u) {
                func_08A759E0(game, frame.at(0x20u), vector, index);
                const u32 entry = func_08C2B010(game, scope + 0x24u, frame.at(0x20u));
                func_08A69D68(game, frame.at(0x20u));
                const u32 current = word(game, key);
                if (current == 0u) (void)gt_core_null_object_check(game);
                if (entry == current + 0x28u) {
                    func_08A759E0(game, frame.at(0x18u), vector, index);
                    func_08A8D308(game, frame.at(0x1Cu), owner, key, frame.at(0x18u), mode);
                    gt_core_holder_reset(game, temporary, word(game, frame.at(0x1Cu)));
                    gt_core_holder_destroy(game, frame.at(0x1Cu));
                    func_08A69D68(game, frame.at(0x18u));
                } else {
                    {
                        u32 source = entry + 0x14u;
                        if (temporary != source) (void)gt_core_holder_reset(game, temporary, word(game, source));
                    }
                    if (word(game, word(game, temporary) + 0x14u) == 8u) {
                        func_08A759E0(game, frame.at(0x10u), vector, index);
                        func_08A8D308(game, frame.at(0x14u), owner, key, frame.at(0x10u), mode);
                        gt_core_holder_reset(game, temporary, word(game, frame.at(0x14u)));
                        gt_core_holder_destroy(game, frame.at(0x14u));
                        func_08A69D68(game, frame.at(0x10u));
                    }
                }
            }
            gt_core_holder_destroy(game, key);
        }
        const u32 held = word(game, temporary);
        if (held == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, held) + 0x18u), {frame.at(0xCu), held});
        gt_core_holder_reset(game, result, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, frame.at(0xCu));
    } else {
        {
            u32 source = owner + 0x20u;
            if (result != source) (void)gt_core_holder_reset(game, result, word(game, source));
        }
        for (u32 index = 0u; index < func_08A759BC(game, vector); ++index) {
            func_08A759E0(game, frame.at(4u), vector, index);
            func_08A8D308(game, frame.at(8u), owner, result, frame.at(4u), mode);
            gt_core_holder_reset(game, temporary, word(game, frame.at(8u)));
            gt_core_holder_destroy(game, frame.at(8u));
            func_08A69D68(game, frame.at(4u));
            const u32 step = word(game, temporary);
            if (step == 0u) (void)gt_core_null_object_check(game);
            call_pointer(game, word(game, word(game, step) + 0x18u), {frame.at(0u), step});
            gt_core_holder_reset(game, result, word(game, frame.at(0u)));
            gt_core_holder_destroy(game, frame.at(0u));
        }
    }
    const u32 value = word(game, result);
    if (value != 0u && owner + 0x20u != result) (void)gt_core_holder_reset(game, owner + 0x20u, value);
    gt_core_holder_destroy(game, result);
    return gt_core_holder_destroy(game, temporary);
}

GT_FUNCTION(0x08C366E8u, func_08C366E8, Void, (Game &game, u32 first, u32 last, u32 depth_limit)) {
    constexpr u32 kDivideByThree = 0xAAAAAAABu;
    Frame frame(game, 0x60u);
    const u32 temporary = frame.at(0u);
    s32 count = static_cast<s32>(static_cast<u32>(signed_of(last - first) >> 2) * kDivideByThree);
    put(game, frame.at(0x20u), depth_limit);
    put(game, frame.at(0x14u), first);
    if (count < 17) {
        return;
    }
    if (depth_limit == 0u) {
        func_08C36494(game, first, last, last);
        return;
    }
    u32 depth = depth_limit;
    put(game, frame.at(0x24u), first + 4u);
    u32 rounds = 0u;
    for (;;) {
        --depth;
        const u32 mid = first + static_cast<u32>(count / 2) * 12u;
        const u32 last_entry = last - 12u;
        u32 pivot;
        if (entry_less(game, first, mid)) {
            if (entry_less(game, mid, last_entry)) pivot = mid;
            else if (entry_less(game, first, last_entry)) pivot = last_entry;
            else pivot = first;
        } else if (entry_less(game, first, last_entry)) {
            pivot = first;
        } else if (entry_less(game, mid, last_entry)) {
            pivot = last_entry;
        } else {
            pivot = mid;
        }
        const u32 copied_word = word(game, pivot);
        put(game, temporary, copied_word);
        func_08AAE214(game, temporary + 4u, pivot + 4u);
        put8(game, temporary + 8u, u8_at(game, pivot + 8u));
        const u32 cut = func_08C35D44(game, first, last, temporary);
        gt_core_holder_destroy(game, temporary + 4u);
        func_08C366E8(game, cut, last, depth);
        last = cut;
        count = static_cast<s32>(static_cast<u32>(signed_of(last - first) >> 2) * kDivideByThree);
        if (count < 17) {
            return;
        }
        ++rounds;
        if (rounds == depth_limit) {
            func_08C36494(game, first, last, last);
            return;
        }
    }
}

} // namespace gt::game
