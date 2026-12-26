// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds a string (0x08B85EB8), passes it to the object's method at table +0x108 and releases it; puts the result of
// 0x08A76A94 in the object's field 0x38 (weak references kept), then calls 0x08B878E8 twice with two code addresses.
GT_FUNCTION(0x08808D54u, func_08808D54, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(4u);
    const u32 method = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, slot, 0x08C980C0u, frame.at(1u));
    call_address(game, method, {object, slot});
    const u32 text = word(game, slot);
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 uses = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(uses) <= 0) func_08B8542C(game, header);
    }
    const u32 result = func_08A76A94(game);
    if (result != 0u) gt_core_object_retain_weak(game, result);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, result);
    func_08B878E8(game, object, 0x08C980CCu, 0x08808BC8u, 0x08808BC8u);
    return func_08B878E8(game, object, 0x08C980D0u, 0x08808C48u, 0x08808C48u);
}

// Copies the 4-float vector at source to self, then applies the transform chosen by mode to self with the vector at `vector`:
// mode 0 calls 0x08B4C030 (z), 0x08B4BF18 (y) and ends in 0x08B4BE00 (x); modes 1..5 end in one function taking (x, y, z).
// Other modes only copy.
GT_FUNCTION(0x08AF56D8u, func_08AF56D8, Void, (Game &game, u32 self, u32 source, u32 vector, u32 mode)) {
    Frame frame(game, 0x10u);
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const float w = float_at(game, source + 0xCu);
    put_float(game, self, x);
    put_float(game, self + 4u, y);
    put_float(game, self + 8u, z);
    put_float(game, self + 0xCu, w);
    if (mode >= 6u) return;
    if (mode == 0u) {
        func_08B4C030(game, self, float_at(game, vector + 8u));
        func_08B4BF18(game, self, float_at(game, vector + 4u));
        const float last = float_at(game, vector);
        frame.close();
        return func_08B4BE00(game, self, last);
    }
    const float along_x = float_at(game, vector);
    const float along_y = float_at(game, vector + 4u);
    const float along_z = float_at(game, vector + 8u);
    frame.close();
    switch (mode) {
    case 1u: return func_08B4CB74(game, self, along_x, along_y, along_z);
    case 2u: return func_08B4CCBC(game, self, along_x, along_y, along_z);
    case 3u: return func_08B4C8E4(game, self, along_x, along_y, along_z);
    case 4u: return func_08B4CA2C(game, self, along_x, along_y, along_z);
    default: return func_08B4CE04(game, self, along_x, along_y, along_z);
    }
}

} // namespace gt::game
