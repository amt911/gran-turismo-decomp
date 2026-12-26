// Functions from 08900000 on, in address order.
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x08900058: moves the table of entries at a0 by delta = a0 - the word at +4: stores a0 at +4, and rebases the entry table
// at +0x14 (base + delta) for the word at +0x10 entries. Each 32-byte entry gets its +4 and +0xC words shifted by delta.
// Leaf function: no calls, no frame.
GT_FUNCTION(0x08900058u, func_08900058, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    const u32 oldLink = word(game, self + 4u);
    const u32 count = word(game, self + 0x10u);
    const u32 oldTable = word(game, self + 0x14u);
    const u32 delta = self - oldLink;
    put(game, self + 4u, self);
    u32 table = oldTable + delta;
    put(game, self + 0x14u, table);
    if (static_cast<s32>(count) > 0) {
        u32 i = 0u;
        do {
            const u32 entry = table + (i << 5);
            const u32 second = delta + word(game, entry + 0xCu);
            const u32 first = delta + word(game, entry + 4u);
            i += 1u;
            put(game, entry + 4u, first);
            put(game, entry + 0xCu, second);
            table = word(game, self + 0x14u);
            answer = static_cast<s32>(i) < static_cast<s32>(word(game, self + 0x10u)) ? 1u : 0u;
        } while (answer != 0u);
    }
}

GT_FUNCTION(0x089000BCu, func_089000BC, Void, (Game &game, u32 a0, u32 a1)) {
    func_0890E75C(game, a0, a1);
}

GT_FUNCTION(0x089000C4u, func_089000C4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_0890E41C(game, a0, a1, a2);
}

GT_FUNCTION(0x089000CCu, func_089000CC, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        put(game, self + 0x4B8u, (result = func_08963D70(game)));
    }
    return result;
}

GT_FUNCTION(0x089000F4u, func_089000F4, Void, (Game &)) {
}

GT_FUNCTION(0x089000FCu, func_089000FC, Void, (Game &)) {
}

GT_FUNCTION(0x08900104u, func_08900104, Word, (Game &game, u32 self)) {
    return word(game, self + 1208u);
}

// func_08900148(this): +0x41C = -1.0.
GT_FUNCTION(0x08900148u, func_08900148, Void, (Game &game, u32 a0)) {
    put(game, a0 + 1052u, 0xBF800000u);
}

// func_08900158(this, x, const control *c): the three weights of the control point (c's +0x4 / +0x8,
// func_0890010C against +0x420, +0x410, +0x418) go to func_089000C4(this + 0xC, x); c's output (+0xC) gets
// the colour +0x430 with alpha scaled by the throttle-blended +0x408..+0x40C, +0x440, a weight against
// +0x428 x the clamped +0x1C, and +0x3F8..+0x404.
GT_FUNCTION(0x08900158u, func_08900158, Void, (Game &game, u32 self, u32 x, u32 control)) {
    if (control == 0u) return;
    Frame frame(game, 0x40u);
    const float u = float_at(game, control + 4u), v = float_at(game, control + 8u);
    const auto weight = [&](u32 at, float a, float b) {
        return func_0890010C(game, float_at(game, self + at), float_at(game, self + at + 4u), a, b);
    };
    put_float(game, frame.at(12u), weight(1056u, u, v));
    put_float(game, frame.at(16u), weight(1040u, u, v));
    put_float(game, frame.at(20u), weight(1048u, u, v));
    (void)func_089000C4(game, self + 12u, x, frame.at(12u));
    const float low = float_at(game, self + 1036u);
    const float blend = low + hot::psp_mul(float_at(game, control + 8u), float_at(game, self + 1032u) - low);
    const float alpha = hot::psp_mul(blend, float_at(game, control + 4u));
    const u32 out = word(game, control + 12u);
    if (out == 0u) return;
    for (u32 i = 0u; i < 3u; ++i) put(game, out + i * 4u, word(game, self + 1072u + i * 4u));
    put_float(game, out + 12u, hot::psp_mul(alpha, float_at(game, self + 1084u)));
    put(game, out + 20u, word(game, self + 1088u));
    const float last = weight(1064u, float_at(game, control + 4u), float_at(game, control + 8u));
    const float level = float_at(game, self + 28u);
    put_float(game, frame.at(8u), 1.0f);
    put_float(game, frame.at(4u), 0.0f);
    put_float(game, frame.at(0u), level);
    float clamped = 0.0f < level ? level : 0.0f;
    if (!(clamped < 1.0f)) clamped = 1.0f;
    put_float(game, out + 16u, hot::psp_mul(last, clamped));
    for (u32 i = 0u; i < 4u; ++i) put(game, out + 24u + i * 4u, word(game, self + 1016u + i * 4u));
}

// func_089002E8(this, x): func_089000BC(this + 0xC, x); when func_08AF293C(x) has bits 17/18, func_0890E3A4
// (the byte +0x4B4, the floats +0x4A8..+0x4B0).
GT_FUNCTION(0x089002E8u, func_089002E8, Word, (Game &game, u32 self, u32 x)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_089000BC(game, self + 0xCu, x);
        answer = func_08AF293C(game, x) & 0x60000u; result = answer;
    }
    if (answer == 0u) return result;
    const float next_f0 = float_at(game, self + 0x4A8u);
    const float next_f1 = float_at(game, self + 0x4ACu);
    const float next_f2 = float_at(game, self + 0x4B0u);
    return func_0890E3A4(game, u8_at(game, self + 0x4B4u), next_f0, next_f1, next_f2);
}

// 0x08900350 (a0 = object): a negative +0x41C takes the pair at +0x414 / +0x418, a 1.0f at +4 becomes 0x3FA66666 and
// the 100 / 1000 / 0 triple at +0x49C copies +0xC / +0x30 / +0x38 into +0x4A0 / +0x49C / +0x4A4 and +0xC into +0x34.
GT_FUNCTION(0x08900350u, func_08900350, Void, (Game &game, u32 self)) {
    const float zero = 0.0f;
    if (float_at(game, self + 0x41Cu) < zero) {
        put(game, self + 0x41Cu, word(game, self + 0x414u));
        put(game, self + 0x420u, word(game, self + 0x418u));
    }
    if (float_at(game, self + 4u) == 1.0f) put(game, self + 4u, 0x3FA66666u);
    if (float_at(game, self + 0x49Cu) == 100.0f && float_at(game, self + 0x4A0u) == 1000.0f &&
        float_at(game, self + 0x4A4u) == zero) {
        const u32 at_c = word(game, self + 0xCu);
        const u32 at_30 = word(game, self + 0x30u);
        const u32 at_38 = word(game, self + 0x38u);
        put(game, self + 0x4A0u, at_c);
        put(game, self + 0x49Cu, at_30);
        put(game, self + 0x4A4u, at_38);
        put(game, self + 0x34u, at_c);
    }
}

// func_08900414(this, out, x) -> whether out got a value: a copy of this's +0xC (func_08BD2B48) — refined by
// func_08B19814(x) when x is given (0 when that yields nothing) — stored with func_08B18C3C.
GT_FUNCTION(0x08900414u, func_08900414, Word, (Game &game, u32 self, u32 out, u32 x, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x50u);
    if (x == 0u) {
        (void)func_08BD2B48(game, frame.at(0u), self + 12u, x, a3, a4, a5, a6, a7);
        (void)func_08B18C3C(game, frame.at(0u), out);
        (void)func_08B18A98(game, frame.at(0u));
        return 1u;
    }
    (void)func_08BD2B48(game, frame.at(12u), self + 12u, x, a3, a4, a5, a6, a7);
    (void)func_08B19814(game, frame.at(24u), frame.at(12u), x, 0u);
    (void)func_08B18A98(game, frame.at(12u));
    if (word(game, frame.at(24u)) == 0u) {
        (void)func_08B18A98(game, frame.at(24u));
        return 0u;
    }
    (void)func_08B18C3C(game, frame.at(24u), out);
    (void)func_08B18A98(game, frame.at(24u));
    return 1u;
}

// Constructor of `object`: three vtable words at +0, +4 and +8, then the members at their offsets are built and defaulted in turn.
// Ends in a jump to func_089000CC, whose result it returns. The address of the member at +0x464 is kept in the frame.
GT_FUNCTION(0x089006DCu, func_089006DC, Word, (Game &game, u32 object)) {
    const float one = 1.0f;
    const float half = 0.5f;
    const float nine_tenths = float_of(0x3F666666u);
    const float hundred = 100.0f;
    const float thousand = 1000.0f;
    const float two_hundred = 200.0f;
    const float tenth = float_of(0x3DCCCCCDu);
    Frame frame(game, 0x50u);

    put(game, object, 0x08CC5408u);
    put(game, object + 4u, 0x08CC5438u);
    put(game, object + 8u, 0x08CC5454u);

    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, object + 0x10u, one);
    func_08BA22D4(game);
    put_float(game, object + 0x14u, nine_tenths);
    func_08BA21E4(game);
    put_float(game, object + 0x18u, thousand);
    func_08BA20F4(game);
    put_float(game, object + 0x1Cu, one);
    func_08BA2004(game);
    put(game, object + 0x20u, 0u);
    func_08BA1F14(game);
    put_float(game, object + 0x24u, two_hundred);
    func_08BA1E24(game);
    put(game, object + 0x28u, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, object + 0x3Cu, hundred);
    func_08BA1588(game);
    put_float(game, object + 0x40u, thousand);
    func_08BA1498(game);
    put(game, object + 0x44u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, object + 0x48u);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08BC624C(game);

    const u32 quaternion = object + 0x3F8u;
    put_float(game, quaternion, one);
    put_float(game, quaternion + 4u, one);
    put_float(game, quaternion + 8u, one);
    put(game, frame.at(0u), object + 0x464u);
    put_float(game, quaternion + 0xCu, half);
    func_08BCC9C8(game);

    func_08BCBD68(game);
    func_08BCBCDC(game);
    func_08BCBBEC(game);
    func_08BCBAFC(game);
    func_08BCBA0C(game);
    func_08BCB91C(game);
    func_08BCB82C(game);
    func_08BCB73C(game);
    func_08BCB64C(game);
    func_08BCB55C(game);

    put_float(game, object + 0x42Cu, tenth);
    put_float(game, object + 0x414u, tenth);
    put_float(game, object + 0x41Cu, tenth);
    put_float(game, object + 0x424u, tenth);
    put_float(game, object + 0x428u, half);
    put_float(game, object + 0x408u, one);
    put_float(game, object + 0x40Cu, half);
    put_float(game, object + 0x410u, half);
    put_float(game, object + 0x418u, half);
    put_float(game, object + 0x420u, half);
    func_08BCC93C(game);

    func_08BC5B70(game);
    func_08BC5C54(game);
    const u32 vector = object + 0x430u;
    put(game, vector, 0u);
    put_float(game, vector + 0xCu, one);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    put_float(game, object + 0x440u, one);
    func_08BCC84C(game);

    func_08BBA094(game);
    func_08BCC75C(game);
    func_08BBA094(game);
    func_08BCC66C(game);
    func_08BBA094(game);
    func_08BCC57C(game);
    func_08BBA094(game);
    func_08BCC48C(game);
    func_08BBA094(game);
    func_08BCC39C(game);
    func_08BBA094(game);
    func_08BCC2AC(game);
    func_08BBA1DC(game);
    func_08BCC1BC(game);

    func_08BC52E0(game);
    put_float(game, object + 0x4A8u, hundred);
    func_08BC53B0(game);
    put_float(game, object + 0x4ACu, thousand);
    func_08BC5480(game);
    put(game, object + 0x4B0u, 0u);
    func_08BC5550(game);
    put8(game, object + 0x4B4u, 0u);
    func_08BCC0CC(game);
    frame.close();
    return func_089000CC(game, object);
}

// Constructor of the object at `object`: installs three vtable words, constructs and defaults each member field in order,
// then tail-calls 0x089000CC with the object.
GT_FUNCTION(0x08900A38u, func_08900A38, Void, (Game &game, u32 object)) {
    const float one = 1.0f;
    const float half = 0.5f;
    const float hundred = 100.0f;
    const float thousand = 1000.0f;
    Frame frame(game, 0x50u);

    put(game, object, 0x08CC5408u);
    put(game, object + 4u, 0x08CC5438u);
    put(game, object + 8u, 0x08CC5454u);

    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, object + 0x10u, one);
    func_08BA22D4(game);
    put_float(game, object + 0x14u, std::bit_cast<float>(0x3F666666u));  // 0.9
    func_08BA21E4(game);
    put_float(game, object + 0x18u, thousand);
    func_08BA20F4(game);
    put_float(game, object + 0x1Cu, one);
    func_08BA2004(game);
    put(game, object + 0x20u, 0u);
    func_08BA1F14(game);
    put_float(game, object + 0x24u, 200.0f);
    func_08BA1E24(game);
    put(game, object + 0x28u, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, object + 0x3Cu, hundred);
    func_08BA1588(game);
    put_float(game, object + 0x40u, thousand);
    func_08BA1498(game);
    put(game, object + 0x44u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, object + 0x48u);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08BC624C(game);
    const u32 quaternion = object + 0x3F8u;
    put_float(game, quaternion, one);
    put_float(game, quaternion + 4u, one);
    put_float(game, quaternion + 8u, one);
    put(game, frame.at(0u), object + 0x464u);
    put_float(game, quaternion + 0xCu, half);
    func_08BCC9C8(game);
    func_08BCBD68(game);
    func_08BCBCDC(game);
    func_08BCBBEC(game);
    func_08BCBAFC(game);
    func_08BCBA0C(game);
    func_08BCB91C(game);
    func_08BCB82C(game);
    func_08BCB73C(game);
    func_08BCB64C(game);
    func_08BCB55C(game);
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);  // 0.1
    put_float(game, object + 0x42Cu, tenth);
    put_float(game, object + 0x414u, tenth);
    put_float(game, object + 0x41Cu, tenth);
    put_float(game, object + 0x424u, tenth);
    put_float(game, object + 0x428u, half);
    put_float(game, object + 0x408u, one);
    put_float(game, object + 0x40Cu, half);
    put_float(game, object + 0x410u, half);
    put_float(game, object + 0x418u, half);
    put_float(game, object + 0x420u, half);
    func_08BCC93C(game);
    func_08BC5B70(game);
    func_08BC5C54(game);
    const u32 vector = object + 0x430u;
    put(game, vector, 0u);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    put_float(game, vector + 0xCu, one);
    put_float(game, object + 0x440u, one);
    func_08BCC84C(game);
    func_08BBA094(game);
    func_08BCC75C(game);
    func_08BBA094(game);
    func_08BCC66C(game);
    func_08BBA094(game);
    func_08BCC57C(game);
    func_08BBA094(game);
    func_08BCC48C(game);
    func_08BBA094(game);
    func_08BCC39C(game);
    func_08BBA094(game);
    func_08BCC2AC(game);
    func_08BBA1DC(game);
    func_08BCC1BC(game);
    func_08BC52E0(game);
    put_float(game, object + 0x4A8u, hundred);
    func_08BC53B0(game);
    put_float(game, object + 0x4ACu, thousand);
    func_08BC5480(game);
    put(game, object + 0x4B0u, 0u);
    func_08BC5550(game);
    put8(game, object + 0x4B4u, 0u);
    func_08BCC0CC(game);
    frame.close();
    func_089000CC(game, object);
}

GT_FUNCTION(0x08900D94u, func_08900D94, Void, (Game &game, u32 out, u32 source, u32 a2)) {
    const u32 record = word(game, source + 0x88u) + word(game, a2) * 20u;
    const u32 packed = word(game, record + 0x10u);
    const u32 begin = word(game, source + 0xA8u) + ((packed & 0xFFFFFFu) << 1);
    put(game, out, word(game, source + 0xA0u));
    put(game, out + 8u, begin + ((packed >> 24) << 1));
    put(game, out + 4u, begin);
}

// 0x08900DE8: element `index` (a1) of the 8-byte records at word(self + 0x48), or 0 when the signed index is not
// below the count at self + 0x44.
GT_FUNCTION(0x08900DE8u, func_08900DE8, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(word(game, self + 0x44u)))
        element = word(game, word(game, self + 0x48u) + static_cast<u32>(index) * 8u);
    return element;
}

// Address of an 8-byte element, or zero past the count.
GT_FUNCTION(0x08900E48u, func_08900E48, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(word(game, self + 0x44u)))
        element = word(game, self + 0x48u) + (static_cast<u32>(index) << 3);
    return element;
}

// func_08900DE8 with other constants:
GT_FUNCTION(0x08900EF4u, func_08900EF4, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(word(game, self + 0x10u)))
        element = word(game, word(game, self + 0x14u) + static_cast<u32>(index) * 8u);
    return element;
}

// func_08900E48 with other constants:
GT_FUNCTION(0x08900F54u, func_08900F54, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(word(game, self + 0x10u)))
        element = word(game, self + 0x14u) + (static_cast<u32>(index) << 3);
    return element;
}

GT_FUNCTION(0x08900F7Cu, func_08900F7C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 4u);
    const u32 next_a1 = a1 + (answer);
    if (answer != 0u) put(game, a0 + 4u, next_a1);
}

// --- func_0890265C ---
// 0x0890265C (a0 = an animation record, a1 = a key, a2 = a cursor struct {index +0, +4}): the cursor's +4 index, when
// it is positive, selects the frame range: through the table at +0x90 and its pairs of signed halfwords at +8 / +0xA
// when a0 + 0x8C and a0 + 0x90 are set, else the packed word at a0 + index + 4 (start = >> 16, end = start + low half).
// A cursor at 0 asks func_08902554(a0, frame, a1) for it instead (returning 0.0f when that fails) and writes it back.
// Over the range, each pair of frames (40-byte records from a0 + 0x58, index halves from a0 + 0x60) is measured by
// func_08905594 twice (word 0..0xC and 0xC..0x18 of both): the answer's |frame + 8| is compared with the best so far
// (1.4e38 first), and the better one blends the frames' words +0x24 across the wrap at a0 + 0x14 by frame + 0
// (subtracting the wrap when it exceeds it). f0 = the best blend (0.0 when no pair qualifies).
GT_FUNCTION(0x0890265Cu, func_0890265C, Float, (Game &game, u32 self, u32 key, u32 cursor)) {
    Frame frame(game, 0x80u);
    const s32 requested = signed_of(word(game, cursor + 4u));
    u32 index = static_cast<u32>(requested);
    if (requested <= 0) {
        put(game, frame.at(0x34u), 0xFFFFFFFFu);
        put(game, frame.at(0x30u), 0u);
        if (func_08902554(game, self, frame.at(0u), key) == 0u) {
            return 0.0f;
        }
        index = word(game, frame.at(0x34u));  // the index the search found
        put(game, cursor + 4u, index);
        put(game, cursor, word(game, frame.at(0x30u)));
    }
    u32 start;
    u32 stop;
    if (word(game, self + 0x8Cu) != 0u && word(game, self + 0x90u) != 0u) {
        const u32 record = (index << 4) - (index << 2) + word(game, self + 0x90u);  // 12-byte records
        // lh v1, 8; lh a1, 0xA; then start = a1 and stop = a1 + v1.
        start = static_cast<u32>(s16_at(game, record + 0xAu));
        stop = static_cast<u32>(s16_at(game, record + 8u)) + start;
    } else {
        const u32 packed = word(game, self + index + 4u);
        start = packed >> 16;
        stop = start + (packed & 0xFFFFu);
    }
    float best = 0.0f;
    if (signed_of(start) < signed_of(stop)) {
        float best_magnitude = std::bit_cast<float>(0x7F7FFFFFu);
        const u32 count = stop - start;
        u32 position = start << 1;
        for (u32 done = 0u; done != count; ++done) {
            const u32 first = static_cast<u32>(
                static_cast<s32>(static_cast<s16>(u16_at(game, word(game, self + 0x60u) + position))));
            const u32 records = word(game, self + 0x58u);
            const u32 next_index = first + 1u;
            const u32 next_offset = next_index != word(game, self + 0x54u) ? next_index * 40u : 0u;
            const u32 current = records + first * 40u;
            const u32 following = records + next_offset;
            bool found = func_08905594(game, frame.at(0u), key, current, following, current + 0xCu, following + 0xCu) != 0u;
            if (!found) {
                found = func_08905594(game, frame.at(0u), key, current + 0xCu, following + 0xCu, current + 0x18u, following + 0x18u) != 0u;
            }
            if (found) {
                const float magnitude = std::fabs(float_at(game, frame.at(8u)));
                if (magnitude < best_magnitude) {
                    float low = float_at(game, current + 0x24u);
                    float high = float_at(game, following + 0x24u);
                    const float wrap = float_at(game, self + 0x14u);
                    if (high < low) high += wrap;
                    best = low + (high - low) * float_at(game, frame.at(0u));
                    best_magnitude = magnitude;
                    if (wrap < best) best -= wrap;
                }
            }
            position += 2u;
        }
    }
    return best;
}

// 0x08902884 (out = a0, object = a1, source = a2): samples the object's circular track of 40-byte points. The
// point index comes from func_08900F94(object, func_0890103C(object, source->+4)), the two angles
// source->+0 and point->+0x24 drive two func_089010A0 calls whose ratio f20 = first / second scales the
// tangents; the point's +0xC..+0x14 (or +0x18..+0x20 on the non-negative side of source->+0) is combined with
// the next point's into a direction, normalized, scaled by |source->+0|, offset by source->+0 and lifted by 3;
// out is written and returned, and func_08902554(object, sp + 0x90, out) may replace out->+4 with sp + 0x94.
GT_FUNCTION(0x08902884u, func_08902884, Void, (Game &game, u32 out, u32 object, u32 source)) {
    Frame frame(game, 0x100u);

    const float ratio_base = func_0890103C(game, object, float_at(game, source + 4u));
    const u32 slot = func_08900F94(game, object, ratio_base);

    const u32 count = word(game, object + 0x54u);
    const u32 elements = word(game, object + 0x58u);
    const u32 current = elements + slot * 40u;
    const u32 next = (slot + 1u == count) ? elements : elements + (slot + 1u) * 40u;

    const float angle = float_at(game, current + 0x24u);
    const float first = func_089010A0(game, object, 0u, ratio_base, angle);
    const float second = func_089010A0(game, object, 0u, float_at(game, next + 0x24u), angle);
    const float ratio = first / second;

    // The current and the next point's vectors; the next one is also kept at sp + 0x6C for the last add.
    const u32 vec_current = frame.at(0x78u);
    put_float(game, vec_current, float_at(game, current + 0xCu));
    put_float(game, vec_current + 4u, float_at(game, current + 0x10u));
    put_float(game, vec_current + 8u, float_at(game, current + 0x14u));
    const u32 vec_next = frame.at(0x60u);
    put_float(game, vec_next, float_at(game, next + 0xCu));
    put_float(game, vec_next + 4u, float_at(game, next + 0x10u));
    put_float(game, vec_next + 8u, float_at(game, next + 0x14u));
    func_08B4AA68(game, vec_next, vec_next, vec_current);

    // The difference goes to sp + 0x48 and to sp + 0x6C, is scaled by the ratio and offset by the current point.
    const u32 difference = frame.at(0x48u);
    const u32 difference_copy = frame.at(0x6Cu);
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float value = float_at(game, vec_next + offset);
        put_float(game, difference + offset, value);
        put_float(game, difference_copy + offset, value);
    }
    func_08B4A5E8(game, difference, ratio);
    const u32 sum = frame.at(0x54u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, sum + offset, float_at(game, difference + offset));
    func_08B4AA34(game, sum, sum, vec_current);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, difference_copy + offset, float_at(game, sum + offset));

    // source->+0 picks the point's tangent (+0x18..+0x20) or its position (+0x0..+0x8); the next point's copy of
    // the same triple goes to sp + 0x3C.
    const u32 line = frame.at(0x3Cu);
    if (0.0f <= float_at(game, source)) {
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            put_float(game, vec_current + offset, float_at(game, current + 0x18u + offset));
            put_float(game, line + offset, float_at(game, next + 0x18u + offset));
        }
    } else {
        for (u32 offset = 0u; offset < 12u; offset += 4u) {
            put_float(game, vec_current + offset, float_at(game, current + offset));
            put_float(game, line + offset, float_at(game, next + offset));
        }
    }
    func_08B4AA68(game, line, line, vec_current);

    const u32 offset_scaled = frame.at(0x24u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, offset_scaled + offset, float_at(game, line + offset));
    func_08B4A5E8(game, offset_scaled, ratio);
    const u32 placed = frame.at(0x30u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, placed + offset, float_at(game, offset_scaled + offset));
    func_08B4AA34(game, placed, placed, vec_current);

    // distance from the scaled difference: normalize and scale by |source->+0|.
    const u32 relative = frame.at(0x18u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, relative + offset, float_at(game, placed + offset));
    func_08B4AA68(game, relative, relative, difference_copy);
    const u32 direction = frame.at(0x84u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, direction + offset, float_at(game, relative + offset));
    const float squared = func_08B4A720(game, direction);
    func_08B4A5E8(game, direction, 1.0f / std::sqrt(squared));

    const u32 final_vector = frame.at(0xCu);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, final_vector + offset, float_at(game, direction + offset));
    func_08B4A5E8(game, final_vector, std::fabs(float_at(game, source)));

    const u32 base = frame.at(0u);
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float value = float_at(game, final_vector + offset);
        put_float(game, base + offset, value);
        put_float(game, out + offset, value);
    }
    func_08B4AA34(game, base, base, difference_copy);
    const float lifted = float_at(game, base + 4u) + 3.0f;
    put_float(game, out, float_at(game, base));
    put_float(game, out + 4u, lifted);
    put_float(game, out + 8u, float_at(game, base + 8u));
    for (u32 offset = 0u; offset < 12u; offset += 4u) put_float(game, base + offset, float_at(game, out + offset));

    put(game, frame.at(0xC0u), 0u);
    put(game, frame.at(0xC4u), 0xFFFFFFFFu);
    if (func_08902554(game, object, frame.at(0x90u), out) != 0u)
        put_float(game, out + 4u, float_at(game, frame.at(0x94u)));
}

// With a position at or below zero, or above self's word +0x14, copies other's 12 bytes to frame +0x14, raises its +4
// float by 0.5, sets frame +0x50 / +0x54 to 0 / -1, runs func_08902554 and asks func_0890265C for the used position; a
// negative answer writes 0 to out and -1.0 to out + 4. func_08900F94(self) is asked with that position, and with a
// positive count at self + 0x54 the records at word(self + 0x58) (+ i * 0x28) are tried in a zig-zag walk: func_08902C00
// writes a float at frame + 0x10, ending when it is at least zero (out + 4 = it, out = frame + 0xC); exhaustion writes
// out + 4 = -1.0 and out = 0.
GT_FUNCTION(0x08902F00u, func_08902F00, Void, (Game &game, u32 out, u32 self, u32 other, float position)) {
    Frame frame(game, 0x90u);
    float used = position;
    if (position <= 0.0f || float_at(game, self + 0x14u) < position) {
        gt_libc_memmove(game, frame.at(0x14u), other, 0xCu);
        put_float(game, frame.at(0x18u), float_at(game, frame.at(0x18u)) + 0.5f);
        put(game, frame.at(0x50u), 0u);
        put(game, frame.at(0x54u), 0xFFFFFFFFu);
        func_08902554(game, self, frame.at(0x20u), frame.at(0x14u));
        put(game, frame.at(4u), word(game, frame.at(0x50u)));
        put(game, frame.at(8u), word(game, frame.at(0x54u)));
        const float value = func_0890265C(game, self, frame.at(0x14u), frame.at(4u));
        put_float(game, frame.at(0xCu), value);
        if (value < 0.0f) {
            put(game, out, 0u);
            put_float(game, out + 4u, -1.0f);
            return;
        }
        put_float(game, frame.at(0u), 0.0f);
        used = 0.0f < value ? float_at(game, frame.at(0xCu)) : float_at(game, frame.at(0u));
    }
    const u32 first = func_08900F94(game, self, used);
    s32 count = static_cast<s32>(word(game, self + 0x54u));
    if (count <= 0) {
        put_float(game, out + 4u, -1.0f);
        put(game, out, 0u);
        return;
    }
    u32 cursor = first;
    u32 index = 0u;
    u32 sum = cursor + index;
    for (;;) {
        cursor = (index & 1u) != 0u ? sum : cursor - index;
        const u32 adjusted = static_cast<s32>(cursor) < 0 ? cursor + static_cast<u32>(count) : cursor;
        const u32 slot = static_cast<u32>(static_cast<s32>(adjusted) % count);
        const u32 table = word(game, self + 0x58u);
        const u32 record = table + slot * 0x28u;
        const s32 following = static_cast<s32>(slot) + 1;
        const u32 next = count == following ? table : table + static_cast<u32>(following) * 0x28u;
        func_08902C00(game, frame.at(0xCu), self, other, record, next);
        const float value = float_at(game, frame.at(0x10u));
        if (0.0f <= value) {
            put_float(game, out + 4u, value);
            put_float(game, out, float_at(game, frame.at(0xCu)));
            return;
        }
        ++index;
        count = static_cast<s32>(word(game, self + 0x54u));
        if (!(static_cast<s32>(index) < count)) break;
        sum = cursor + index;
    }
    put_float(game, out + 4u, -1.0f);
    put(game, out, 0u);
}

// func_08903350(this, i) -> the first word of entry i (8-byte entries at +0x58), or 0 when i isn't
// below the u16 count at +0x38.
GT_FUNCTION(0x08903350u, func_08903350, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    u32 value = 0u;
    if (i < static_cast<s32>(u16_at(game, a0 + 0x38u)))
        value = word(game, (a1 << 3) + word(game, a0 + 0x58u));
    return value;
}

// func_088FB24C with other constants:
GT_FUNCTION(0x089033B0u, func_089033B0, Word, (Game &game, u32 self, s32 index)) {
    u32 element = 0u;
    if (index < static_cast<s32>(u16_at(game, self + 0x38u)))
        element = word(game, self + 0x58u) + (static_cast<u32>(index) << 3);
    return element;
}

// func_089033D8(this, x) -> the first i < func_08903350(this, 0) with x < func_0890337C(this, i, 0), else
// the count.
GT_FUNCTION(0x089033D8u, func_089033D8, Word, (Game &game, u32 self, float x)) {
    Frame frame(game, 0x20u);
    const auto count = static_cast<s32>(func_08903350(game, self, 0u));
    s32 i = 0;
    for (; i < count; ++i)
        if (x < func_0890337C(game, self, static_cast<u32>(i), 0u)) break;
    return static_cast<u32>(i);
}

// func_0890345C(this, t) -> the index of the last of the +0x3C 40-byte keys (at +0x60, time +0x24) at or
// before t, all times taken relative to the first and wrapped by the period +0x14; 0 for fewer than two.
GT_FUNCTION(0x0890345Cu, func_0890345C, Word, (Game &game, u32 self, float f0)) {
    const u32 keys = word(game, self + 0x60u);
    const float first = float_at(game, keys + 0x24u);
    float t = f0 - first;
    if (t < 0.0f) t = t + float_at(game, self + 0x14u);
    const auto count = static_cast<s32>(u16_at(game, self + 0x3Cu));
    if (count < 2) {
        return 0u;
    }
    s32 low = 1, high = count;
    do {
        const s32 mid = (low + high) / 2;
        float key = float_at(game, keys + static_cast<u32>(mid) * 40u + 0x24u) - first;
        if (key < 0.0f) key = key + float_at(game, self + 0x14u);
        if (key < t) low = mid + 1;
        else high = mid;
    } while (low < high);
    return static_cast<u32>(low - 1);
}

// func_08903504(this, x) -> x wrapped by the period (the float at this + 20): x - period * trunc(x / period) when x is above the period,
// x - period * trunc(x / period - 1) when x is negative, else x.
GT_FUNCTION(0x08903504u, func_08903504, Float, (Game &game, u32 a0, float x)) {
    const float period = float_at(game, a0 + 20u);
    if (period < x) {
        const float quotient = x / period;
        const auto whole = static_cast<float>(static_cast<s32>(truncated_word(quotient)));
        x = x - hot::psp_mul(period, whole);
    } else if (x < 0.0f) {
        const float quotient = x / period - 1.0f;
        const auto whole = static_cast<float>(static_cast<s32>(truncated_word(quotient)));
        x = x - hot::psp_mul(period, whole);
    }
    return x;
}

// func_08903568(a in $f12, b in $f13, period holder, raw) -> a - b, wrapped into
// [-period/2, period/2] (one period at most) unless `raw` (a byte) is set; the period is at +0x14.
GT_FUNCTION(0x08903568u, func_08903568, Float, (Game &game, u32 a0, u32 a1, float f0, float f1)) {
    float delta = f0 - f1;
    if ((a1 & 0xFFu) == 0u) {
        const float period = float_at(game, a0 + 0x14u);
        const float half = period * 0.5f;
        if (half < delta) {
            delta = delta - period;
        } else if (delta < -half) {
            delta = delta + period;
        }
    }
    return delta;
}

// func_089035B4(this, a, b, c) -> the signed crossing ratio of the triangle (a, b, c) along the course
// (func_08903568 distances, as func_089036AC): -d(b,a) / d(c,b) or d(b,a) / d(c,b) for a consistent turn, else
// 0.
GT_FUNCTION(0x089035B4u, func_089035B4, Float, (Game &game, u32 self, float a, float b, float c)) {
    Frame frame(game, 0x20u);
    const float first = func_08903568(game, self, 0u, c, b);
    const float second = func_08903568(game, self, 0u, b, a);
    const float third = func_08903568(game, self, 0u, c, a);
    float result = 0.0f;
    if (0.0f < first && second < 0.0f && 0.0f <= third) result = -second / first;
    else if (first < 0.0f && 0.0f < second && third <= 0.0f) result = second / first;
    return result;
}

// func_089036AC(this, a, b, c) -> the orientation of the triangle (a, b, c) along the course (func_08903568
// distances): 1 or -1 when the three signs show a consistent turn, else 0.
GT_FUNCTION(0x089036ACu, func_089036AC, Word, (Game &game, u32 self, float a, float b, float c)) {
    Frame frame(game, 0x20u);
    const float first = func_08903568(game, self, 0u, c, b);
    const float second = func_08903568(game, self, 0u, b, a);
    const float third = func_08903568(game, self, 0u, c, a);
    u32 result = 0u;
    if (0.0f < first && second < 0.0f && 0.0f <= third) result = 1u;
    else if (first < 0.0f && 0.0f < second && third <= 0.0f) result = 0xFFFFFFFFu;
    return result;
}

// func_0890379C(this, const int cell[2], visit, arg, float min_x, float min_z, float max_x, float max_z): each
// point of the cell's run (cells +0x78, 12 bytes: start and count << 24 at +0x8; indices +0x8C into the
// 16-byte points +0x84) whose segment to the next point (+0xC: link) can touch the box (Cohen-Sutherland
// outcodes) is visited (visit(point, arg)); nothing for a negative cell.
GT_FUNCTION(0x0890379Cu, func_0890379C, Void,
            (Game &game, u32 self, u32 cell, u32 visit, u32 arg, float min_x, float min_z, float max_x, float max_z)) {
    if (static_cast<s32>(word(game, cell + 4u)) < 0) return;
    const u32 run = word(game, word(game, self + 120u) + word(game, cell) * 12u + 8u);
    const u32 start = run & 0x00FFFFFFu;
    const u32 end = start + (run >> 24);
    if (!(static_cast<s32>(start) < static_cast<s32>(end))) return;
    Frame frame(game, 0x30u);
    const auto outcode = [&](u32 point) {
        const float x = float_at(game, point), z = float_at(game, point + 8u);
        u32 code = x < min_x ? 1u : 0u;
        if (max_x < x) code |= 2u;
        if (z < min_z) code |= 4u;
        if (max_z < z) code |= 8u;
        return code;
    };
    for (u32 i = start; i != end; ++i) {
        const auto index = static_cast<s32>(static_cast<s16>(u16_at(game, word(game, self + 140u) + i * 2u)));
        const u32 point = word(game, self + 132u) + (static_cast<u32>(index) << 4);
        const u32 code = outcode(point);
        if (code != 0u) {
            const auto link = s16_at(game, point + 12u);
            const u32 next = point + 16u + (link < 0 ? static_cast<u32>(link) << 4 : 0u);
            if ((outcode(next) & code) != 0u) continue;
        }
        (void)call_address(game, visit, {point, arg});
    }
}

// func_08903958(object = a0): delta = object - object[4]; when it is zero returns (v0 = the old object[4]). Otherwise object[4] = object and each non-zero pointer field at +0x58 .. +0x84 (step 4), +0x8C, +0x90, +0x9C gets + delta;
// then func_088FB578(object[0x58] + 8 * i, delta) for i < halfword[0x38], func_088FB560(object[0x7C] + 16 * i, delta) for i < halfword[0x4A], func_088FB970(object[0x9C] + 32 * i, delta) for i < halfword[0x54]. v0 = 0.
// Branches the routes do not take (checked against the asm by hand): delta == 0 (the early return) and zero-valued pointer fields; every compared case rebased all fifteen fields.
GT_FUNCTION(0x08903958u, func_08903958, Void, (Game &game, u32 object)) {
    const u32 old_base = word(game, object + 4u);
    const u32 delta = object - old_base;
    if (delta == 0u) return;
    put(game, object + 4u, object);
    static constexpr u32 kFields[] = {0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x74u, 0x78u, 0x7Cu, 0x80u, 0x84u, 0x8Cu, 0x90u, 0x9Cu};
    for (const u32 field : kFields) {
        const u32 value = word(game, object + field);
        if (value != 0u) put(game, object + field, delta + value);
    }
    for (u32 i = 0u; i < u16_at(game, object + 0x38u); ++i) (void)func_088FB578(game, word(game, object + 0x58u) + (i << 3), delta);
    for (u32 i = 0u; i < u16_at(game, object + 0x4Au); ++i) (void)func_088FB560(game, word(game, object + 0x7Cu) + (i << 4), delta);
    for (u32 i = 0u; i < u16_at(game, object + 0x54u); ++i) (void)func_088FB970(game, word(game, object + 0x9Cu) + (i << 5), delta);
}

} // namespace gt::game
