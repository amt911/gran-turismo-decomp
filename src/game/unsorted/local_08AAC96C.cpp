// Functions that share the helpers of this file.
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_floats(Game &game, u32 target, std::initializer_list<float> arguments) {
    const GuestResult result = call_address(game, target, {}, arguments);
    return result;
}

void store_float(Runtime &rt, u32 address, float value) {
    put_float(rt, address, value);
}

struct Quat {
    float p0, p1, p2, p3;
    float p0p1, p0p2, p0p3, p1p2, p1p3, p2p3;
    float p0sq, p1sq, p2sq;
};

Quat load_quat(Runtime &rt, u32 base) {
    Quat q{};
    q.p0 = float_at(rt, base + 0u);
    q.p1 = float_at(rt, base + 4u);
    q.p2 = float_at(rt, base + 8u);
    q.p3 = float_at(rt, base + 0xCu);
    q.p0p1 = q.p0 * q.p1;
    q.p0p2 = q.p0 * q.p2;
    q.p0p3 = q.p0 * q.p3;
    q.p1p2 = q.p1 * q.p2;
    q.p1p3 = q.p1 * q.p3;
    q.p2p3 = q.p2 * q.p3;
    q.p0sq = q.p0 * q.p0;
    q.p1sq = q.p1 * q.p1;
    q.p2sq = q.p2 * q.p2;
    return q;
}

void own_release_block(Game &game, u32 block, u32 flag) {
    const u32 header = block - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

} // namespace

// --- 0x08AAC96C: compare a named string with the one held by an object, then its table row ---------------------------------
// a0 = this, a1 = a pointer to the object pointer. The object's size word sits at -0xC of it. 0x08B85EB8 builds the temporary string
// for the name 0x08CB3374; 0x08B36170 compares both with the shorter of the two sizes and the first difference (or the size gap)
// decides. A zero result answers 1 without touching the this-side tables; otherwise this + 0x84 is locked, 0x08B88F44 copies the
// object into the frame, 0x08B29E88 builds the row handle, 0x08C34FE8 looks it up among the entries at this + 0x68 and the answer is
// whether it differs from the word at this + 0x6C. v0 = that answer (1 when the strings are equal).
GT_FUNCTION(0x08AAC96Cu, compare_named_string_table_row, Word, (Game &game, Ptr<Object_08AAC96C> self, Ptr<u32> holder)) {
    GT_FRAME(0x50u);
    if (word(game, *holder - 0xCu) == 0u) { return 0u;  }
    String_from_text(game, frame.at(4u), text_08CB3374, frame.at(2u));
    const Ptr<Object_08838DA8_1> temporary = word(game, frame.at(4u));
    const u32 wanted = word(game, *holder - 0xCu);
    const u32 available = word(game, temporary - 0xCu);
    put(game, frame.at(8u), wanted);
    put(game, frame.at(0xCu), available);
    const u32 length = available < wanted ? available : wanted;
    const u32 compared = gt_libc_memcmp(game, *holder, temporary, length);
    u32 result = wanted - available;
    if (compared != 0u) result = compared;
    own_release_block(game, temporary, frame.at(1u));
    if (result == 0u) { return 1u;  }
    gt_libc_page_heap_heap_lock(game, self + 0x84u);
    String_copy(game, frame.at(0x10u), holder);
    put(game, frame.at(0x14u), gt_game_crc32(game, 0u, *holder, word(game, *holder - 0xCu)));
    const u32 found = find_by_number_and_text(game, address_of(self->f68), frame.at(0x10u));
    own_release_block(game, word(game, frame.at(0x10u)), frame.at(0u));
    const bool differs = (self + 0x6Cu) != found;
    gt_libc_page_heap_heap_unlock(game, self + 0x84u);
    return differs ? 1u : 0u;
}

// 0x08C52A3C: 08C5250C gets 2*(p0*p1 + p2*p3) (its answer goes to a3) and the angle inputs are the p1*p2 - p0*p3
// diagonal pair; a1 receives 0 on the zero arm.
GT_FUNCTION(0x08C52A3Cu, convert_quaternion_to_euler_yzx, Void, (Game &game, u32 quaternion, u32 out1, u32 out2, u32 out3)) {
    GT_FRAME(0x30u);
    const Quat q = load_quat(game, quaternion);
    float chord = q.p0p1 + q.p2p3;
    chord = chord + chord;
    const float first = call_floats(game, 0x08C5250Cu, {chord}).f0;
    store_float(game, out3, first);
    const float probe = call_floats(game, 0x08B499B8u, {first}).f0;
    const float diagonal = q.p1p2 - q.p0p3;
    float y1 = 0.5f - q.p2sq;
    y1 = y1 - q.p0sq;
    if (probe == 0.0f) {
        float y = 0.5f - q.p0sq;
        y = y - q.p1sq;
        {
            float x1 = q.p0p2 + q.p1p3;
            if (true) {
                store_float(game, out1, 0.0f);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y}).f0);
            } else {
                store_float(game, out1, call_floats(game, 0x08B4A430u, {x1, y}).f0);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {0.0f, 0.0f}).f0);
            }
        }
    } else {
        float y2 = 0.5f - q.p1sq;
        y2 = y2 - q.p2sq;
        {
            float x1 = -diagonal;
            float x2 = -(q.p0p2 - q.p1p3);
            if (false) {
                store_float(game, out1, 0.0f);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
            } else {
                store_float(game, out1, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x2, y2}).f0);
            }
        }
    }
}

// 0x08C52B64: 08C5250C gets 2*(p0*p3 + p1*p2) (to a1, out1), the diagonal pair is p0*p2 - p1*p3, and a2 receives 0
// on the zero arm.
GT_FUNCTION(0x08C52B64u, convert_quaternion_to_euler_zxy, Void, (Game &game, u32 quaternion, u32 out1, u32 out2, u32 out3)) {
    GT_FRAME(0x30u);
    const Quat q = load_quat(game, quaternion);
    float chord = q.p0p3 + q.p1p2;
    chord = chord + chord;
    const float first = call_floats(game, 0x08C5250Cu, {chord}).f0;
    store_float(game, out1, first);
    const float probe = call_floats(game, 0x08B499B8u, {first}).f0;
    const float diagonal = q.p0p2 - q.p1p3;
    float y1 = 0.5f - q.p0sq;
    y1 = y1 - q.p1sq;
    if (probe == 0.0f) {
        float y = 0.5f - q.p1sq;
        y = y - q.p2sq;
        {
            float x1 = q.p0p1 + q.p2p3;
            if (true) {
                store_float(game, out2, 0.0f);
                store_float(game, out3, call_floats(game, 0x08B4A430u, {x1, y}).f0);
            } else {
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y}).f0);
                store_float(game, out3, call_floats(game, 0x08B4A430u, {0.0f, 0.0f}).f0);
            }
        }
    } else {
        float y2 = 0.5f - q.p2sq;
        y2 = y2 - q.p0sq;
        {
            float x1 = -diagonal;
            float x2 = -(q.p0p1 - q.p2p3);
            if (false) {
                store_float(game, out2, 0.0f);
                store_float(game, out3, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
            } else {
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
                store_float(game, out3, call_floats(game, 0x08B4A430u, {x2, y2}).f0);
            }
        }
    }
}

// 0x08C52C8C: 08C5250C gets -2*(p0*p1 - p2*p3) (to a3), the two angle x values are p0*p2 + p1*p3 and p0*p3 + p1*p2,
// and a2 receives 0 on the zero arm.
GT_FUNCTION(0x08C52C8Cu, convert_quaternion_to_euler_xzy, Void, (Game &game, u32 quaternion, u32 out1, u32 out2, u32 out3)) {
    GT_FRAME(0x30u);
    const Quat q = load_quat(game, quaternion);
    float diagonal = q.p0p1 - q.p2p3;
    diagonal = diagonal * -2.0f;
    const float first = call_floats(game, 0x08C5250Cu, {diagonal}).f0;
    store_float(game, out3, first);
    const float probe = call_floats(game, 0x08B499B8u, {first}).f0;
    const float cross = q.p1p2 - q.p0p3;
    float y1 = 0.5f - q.p1sq;
    y1 = y1 - q.p2sq;
    if (probe == 0.0f) {
        float y = 0.5f - q.p0sq;
        y = y - q.p1sq;
        {
            float x1 = -cross;
            if (true) {
                store_float(game, out2, 0.0f);
                store_float(game, out1, call_floats(game, 0x08B4A430u, {x1, y}).f0);
            } else {
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y}).f0);
                store_float(game, out1, call_floats(game, 0x08B4A430u, {0.0f, 0.0f}).f0);
            }
        }
    } else {
        float y2 = 0.5f - q.p2sq;
        y2 = y2 - q.p0sq;
        {
            float x1 = q.p0p2 + q.p1p3;
            float x2 = q.p0p3 + q.p1p2;
            if (false) {
                store_float(game, out2, 0.0f);
                store_float(game, out1, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
            } else {
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
                store_float(game, out1, call_floats(game, 0x08B4A430u, {x2, y2}).f0);
            }
        }
    }
}

// 0x08C52DB8: 08C5250C gets -2*(p1*p2 - p0*p3) (to a1, out1), the two angle x values are p0*p1 + p2*p3 and
// p0*p2 + p1*p3, and a3 receives 0 on the zero arm.
GT_FUNCTION(0x08C52DB8u, convert_quaternion_to_euler_yxz, Void, (Game &game, u32 quaternion, u32 out1, u32 out2, u32 out3)) {
    GT_FRAME(0x30u);
    const Quat q = load_quat(game, quaternion);
    float diagonal = q.p1p2 - q.p0p3;
    diagonal = diagonal * -2.0f;
    const float first = call_floats(game, 0x08C5250Cu, {diagonal}).f0;
    store_float(game, out1, first);
    const float probe = call_floats(game, 0x08B499B8u, {first}).f0;
    const float cross = q.p0p2 - q.p1p3;
    float y1 = 0.5f - q.p2sq;
    y1 = y1 - q.p0sq;
    if (probe == 0.0f) {
        float y = 0.5f - q.p1sq;
        y = y - q.p2sq;
        {
            float x1 = -cross;
            if (true) {
                store_float(game, out3, 0.0f);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y}).f0);
            } else {
                store_float(game, out3, call_floats(game, 0x08B4A430u, {x1, y}).f0);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {0.0f, 0.0f}).f0);
            }
        }
    } else {
        float y2 = 0.5f - q.p0sq;
        y2 = y2 - q.p1sq;
        {
            float x1 = q.p0p1 + q.p2p3;
            float x2 = q.p0p2 + q.p1p3;
            if (false) {
                store_float(game, out3, 0.0f);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
            } else {
                store_float(game, out3, call_floats(game, 0x08B4A430u, {x1, y1}).f0);
                store_float(game, out2, call_floats(game, 0x08B4A430u, {x2, y2}).f0);
            }
        }
    }
}

} // namespace gt::game
