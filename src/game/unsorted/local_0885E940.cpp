// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Ten steps on word(self)[0x5AC], then ends in 0x08866FA8.
GT_FUNCTION(0x0885E940u, func_0885E940, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088D6E9C(game, word(game, word(game, self) + 0x5ACu));
    func_088CBFD4(game);
    func_088CBE6C(game);
    func_088CA548(game);
    func_088C9780(game);
    func_08916474(game);
    func_08916194(game);
    func_088C7F64(game);
    func_088C78B4(game);
    func_08B1C47C(game);
    frame.close();
    func_08866FA8(game);
}

// Stores `angle` at +0x94 of the object self[0xC], then writes to its +0x90 the second float of a vector from 0x08A517B4 after 0x08B4A6A0
// (factor 57.2958).
GT_FUNCTION(0x08870870u, func_08870870, Void, (Game &game, u32 self, float angle)) {
    Frame frame(game, 0x30u);
    put_float(game, word(game, self + 0xCu) + 0x94u, angle);
    func_08A517B4(game, frame.at(0x10u), word(game, self + 0xCu), 3u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x10u + offset)));
    func_08B4A6A0(game, frame.at(0u), float_of(0x42652EE0u));
    const u32 object = word(game, self + 0xCu);
    put(game, object + 0x90u, word(game, frame.at(4u)));
}

// When flag 0x200 of the word at self+0x60 is set: stores the result of 0x08A0F8C8(self) at self+0x78, then runs 0x089C1A1C with
// (self+0x80, 1.0f) if the byte at self+0xC8 is set, else with (self+0x90, the float at self+0xA0). Returns 0 when the flag is clear.
GT_FUNCTION(0x089C1E34u, func_089C1E34, Word, (Game &game, u32 self)) {
    const u32 flags = word(game, self + 0x60u) & 0x200u;
    if (flags == 0u) return flags;
    Frame frame(game, 0x10u);
    const u32 value = func_08A0F8C8(game, self);
    const bool from_offset = u8_at(game, self + 0xC8u) != 0u;
    put(game, self + 0x78u, value);
    const u32 source = from_offset ? self + 0x80u : self + 0x90u;
    const float amount = from_offset ? 1.0f : float_at(game, self + 0xA0u);
    frame.close();
    return func_089C1A1C(game, self, source, amount);
}

// Base step, then scales the pair at self+0x26C by the factors and adds 0.5. Returns what the base step returned.
GT_FUNCTION(0x089F17ECu, func_089F17EC, Word, (Game &game, u32 self, float scale_x, float scale_y)) {
    Frame frame(game, 0x20u);
    const u32 left = func_0896ABF4(game, self, scale_x, scale_y);
    const float x = float_at(game, self + 0x26Cu);
    const float y = float_at(game, self + 0x270u);
    put_float(game, self + 0x26Cu, psp_mul(scale_x, x) + 0.5f);
    put_float(game, self + 0x270u, psp_mul(scale_y, y) + 0.5f);
    return left;
}

// Calls virtual +0x58 of the object *holder (assert when null), builds a temporary holder from its 64-bit result, assigns it to
// `self` and destroys the temporary.
GT_FUNCTION(0x08AA2244u, func_08AA2244, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x58u);
    low_word_before(game, table);  // an empty method hands this back as its result
    const GuestResult result = call_address(game, method, {object, method});
    const u32 slot = frame.at(0u);
    func_08A8B098(game, slot, holder, result.v0, result.v1);
    func_08A76ABC(game, self, slot);
    gt_core_holder_destroy(game, slot);
}

} // namespace gt::game
