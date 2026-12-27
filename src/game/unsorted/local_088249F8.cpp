// Functions that share the helpers of this file.
#include "gt/types/0882.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Reads two member values from a holder (a3) via their virtual methods and stores them with a member field of the object
// into the race operator; a2 is a count (below 2 skips everything), a1 is the source passed to the member reader, a0 unused.
GT_FUNCTION(0x088249F8u, MRaceOperator_setAccountPersonalID, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_088249F8_3> holder)) {
    Frame frame(game, 0x30u);
    const u32 slot = frame.at(0u);
    if (static_cast<s32>(count) < 2) return;
    func_088248E4(game, slot, source);
    const Ptr<Object_088249F8_object> object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 field = object->f14;
    gt_core_holder_destroy(game, slot);
    const u32 first = holder->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = call_virtual(game, first, 0x3Cu, {first}).v0;
    const u32 second = holder->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const GuestResult second_result = call_virtual(game, second, 0x50u, {second});
    RaceOperator_set_account_personal_id(game, field, first_value, second_result.v0, second_result.v1);
}

// 0x08B16CC4 (a0 = an object, a1 = a destination): the object's virtual +0xAC fills frame +0x40 (a1 = the object, a2 = the
// destination); that 0x3C-byte record is copied to frame +0 and from there to destination + 0xA8, 16 bytes at a time with the
// last 3 words after each run.
GT_FUNCTION(0x08B16CC4u, func_08B16CC4, Word, (Game &game, u32 object, Ptr<Object_08B16CC4_1> destination)) {
    Frame frame(game, 0x90u);
    call_virtual(game, object, 0xACu, {frame.at(0x40u), object, destination});
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 from = frame.at(0x40u) + offset;
        const u32 to = frame.at(offset);
        put(game, to, word(game, from));
        put(game, to + 4u, word(game, from + 4u));
        put(game, to + 8u, word(game, from + 8u));
        put(game, to + 0xCu, word(game, from + 0xCu));
    }
    const u32 first_source = frame.at(0x70u);
    const u32 first_last = word(game, first_source + 8u);
    const u32 first_word = word(game, first_source);
    const u32 first_second = word(game, first_source + 4u);
    put(game, frame.at(0x38u), first_last);
    put(game, frame.at(0x30u), first_word);
    put(game, frame.at(0x34u), first_second);
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        const u32 from = frame.at(offset);
        const u32 to = destination + 0xA8u + offset;
        put(game, to, word(game, from));
        put(game, to + 4u, word(game, from + 4u));
        put(game, to + 8u, word(game, from + 8u));
        put(game, to + 0xCu, word(game, from + 0xCu));
    }
    const u32 second_source = frame.at(0x30u);
    const u32 second_last = word(game, second_source + 8u);
    const u32 second_word = word(game, second_source);
    const u32 second_second = word(game, second_source + 4u);
    destination->fE0 = second_last;
    destination->fD8 = second_word;
    destination->fDC = second_second;
    return second_last;
}

} // namespace gt::game
