// Structured rewrites of functions from 088797F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = object): like func_08879720 with the shared float parse and the node's other setter (0x08870448).
GT_FUNCTION(0x088797F8u, func_088797F8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x10u);
    func_08AB85F0(game, text, a1);
    func_088755E4(game, self, frame.at(4u), text, 3u);
    const u32 name = func_08AB856C(game, text);
    if (signed_of(word(game, frame.at(0x18u))) >= 3) {
        const u32 found = func_088756F0(game, self, 0u, name);
        if (found != 0u) {
            const u32 converted = func_0886A9A0(game, found, 4u);
            const u32 target = func_08B93734(game, converted);
            if (target != 0u) {
                func_08870448(game, target, float_at(game, frame.at(4u)), float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)));
            }
        }
    }
    const u32 data = word(game, frame.at(0x10u));
    const u32 header = data - 0xCu;
      // the shared empty header, which is never released
    if (header != 0x08D75298u && signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B93554(game, header);
    }
}

// Object method (a0 = object): calls virtual +0x20 of object->field_0 for each of the +0x364 entries of 12 bytes at
// +0xC, clears +0x364, then for each of the +0x366 records at +0x128 runs the object's virtual +0x10, +0x14, +0x24
// and +0x14 again, and clears +0x366.
GT_FUNCTION(0x0887C3ACu, func_0887C3AC, Word, (Game &game, u32 object)) {
    u32 returned = 0u;
    Frame frame(game, 0x20u);
    if (s16_at(game, object + 0x364u) > 0) {
        u32 entry = object + 0xCu;
        for (s32 done = 0; done < s16_at(game, object + 0x364u); ++done) {
            const u32 owner = word(game, object);
            const u32 target = word(game, word(game, owner) + 0x20u);
            call_pointer(game, target, {owner, entry});
            entry += 0xCu;
        }
    }
    const s32 span_count = s16_at(game, object + 0x366u);
    put16(game, object + 0x364u, 0u);
    returned = static_cast<u32>(span_count);
    if (span_count > 0) {
        u32 record = object;
        u32 span = object + 0x12Cu;
        for (s32 done = 0; done < s16_at(game, object + 0x366u); ++done) {
            const u32 first = word(game, record + 0x128u);
            const u32 result = call_virtual(game, first, 0x10u, {first}).v0;
            const u32 second = word(game, record + 0x128u);
            call_virtual(game, second, 0x14u, {second, word(game, record + 0x124u)});
            const u32 owner = word(game, object);
            call_virtual(game, owner, 0x24u, {owner, word(game, record + 0x128u), span});
            span += 0xCu;
            const u32 third = word(game, record + 0x128u);
            call_virtual(game, third, 0x14u, {third, result});
            record += 0xCu;
        }
        returned = 0u;  // the failed `done < count` test
    }
    put16(game, object + 0x366u, 0u);
    return returned;
}

} // namespace gt::game
