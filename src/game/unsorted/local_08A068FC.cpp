// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08A06780 / 0x08A068FC share this body: (a0 = the owner, a1 = an index). An index inside the owner's count (its virtual +0x1C8) inserts a
// default 96-byte record (0x089D76A8 builds it on the frame: vtable 0x08CCFF88, scales 1.0, handles -1) into the vector at owner+0xA8 with
// 0x08C11A30 at that record (`after`: the one after it); otherwise the record is appended: copied in place when there is room (two
// 0x0896418C sub-copies), else through 0x08C11600. The frame's record is destroyed by 0x089D6684.
u32 insert_record_u32(Game &game, u32 owner, u32 index, bool after) {
    float scale = 0.0f;
    GT_FRAME(0x80u);
    if (static_cast<s32>(index) >= 0) {
        const u32 method = word(game, word(game, owner) + 0x1C8u);
        const u32 count = call_pointer(game, method, {owner, index}).v0;
        if (static_cast<s32>(index) < static_cast<s32>(count)) {
            const u32 at = word(game, owner + 0xA8u) + index * 96u;
            return insert_96_byte_element(game, owner + 0xA8u, after ? at + 0x60u : at, at);
        }
    }
    const u32 vec = owner + 0xA8u;
    const u32 temp = frame.at(0u);
    Class_08CCF440_construct_2(game, temp);
    u32 end = word(game, vec + 0x4u);
    const u32 capacity_end = word(game, vec + 0x8u);
    scale = 1.0f;
    put_float(game, frame.at(0x40u), 1.0f);
    put(game, frame.at(0x50u), 0xFFFFFFFFu);
    put(game, frame.at(0x0u), methods_08CCFF88);
    for (u32 at = 0x20u; at <= 0x2Cu; at += 4u) put_float(game, frame.at(at), 1.0f);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    for (u32 at = 0x44u; at <= 0x4Cu; at += 4u) put_float(game, frame.at(at), 1.0f);
    if (end == capacity_end) {
        insert_96_byte_element_copy(game, vec, end, temp);
    } else {
        scale = float_at(game, frame.at(0xCu));
        if (end != 0u) {
            put_float(game, end + 0xCu, scale);
            put(game, end + 0x4u, word(game, frame.at(0x4u)));
            put_float(game, end + 0x10u, float_at(game, frame.at(0x10u)));
            put_float(game, end + 0x14u, float_at(game, frame.at(0x14u)));
            put(game, end + 0x8u, word(game, frame.at(0x8u)));
            put_float(game, end + 0x18u, float_at(game, frame.at(0x18u)));
            put_float(game, end + 0x1Cu, float_at(game, frame.at(0x1Cu)));
            put(game, end + 0x0u, methods_08CCFF88);
            scale = float_at(game, frame.at(0x1Cu));
            copy_vec4_over_default_2(game, end + 0x20u, frame.at(0x20u));
            put(game, end + 0x30u, word(game, frame.at(0x30u)));
            copy_vec4_over_default_2(game, end + 0x40u, frame.at(0x40u));
            put(game, end + 0x50u, word(game, frame.at(0x50u)));
            end = word(game, vec + 0x4u);
        }
        put(game, vec + 0x4u, end + 0x60u);
    }
    put(game, temp, methods_08CCFF88);
    return func_089D6684(game, temp);
}

} // namespace

GT_FUNCTION(0x08A068FCu, mColorInterpolator_insert_record, Word, (Game &game, Ptr<mColorInterpolator> owner, u32 index)) {
    return insert_record_u32(game, owner, index, true);
}

} // namespace gt::game
