// Structured rewrites of functions from 0893197C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893197C {

using namespace gt::game::structured;

// Looks up the 64-bit id at object+0x100 (argument 1 selects what for) and returns byte 6 of the 16-byte record that
// 0x08936584 fills; -1 when the id is all ones.
void func_08933580(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, object + 0x100u) == 0xFFFFFFFFu && word(rt, object + 0x104u) == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 selector = argument(ctx, 1);  // a1 as 0x089363FC leaves it
    const u32 record = frame.at(0u);
    call(rt, ctx, 0x08936584u, {table, selector, word(rt, object + 0x100u), word(rt, object + 0x104u), record});
    give(ctx, u8_at(rt, record + 6u));
}

} // namespace st_0893197C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0893197C;

// Returns the signed byte at `index` (argument 1) of the table at 0x08C8B25C.
GT_FUNCTION(0x0893197Cu, func_0893197C, Word, (Game &game, u32, u32 index)) {
    return static_cast<u32>(s8_at(game, 0x08C8B25Cu + index));
}

// Returns byte `index` (argument 1) of the array at +0x78 of the data at object+4, or 0 for an index of 16 or more.
GT_FUNCTION(0x08931ADCu, func_08931ADC, Word, (Game &game, u32 object, u32 index)) {
    u32 value = 0u;
    if (signed_of(index) < 16) value = u8_at(game, word(game, object + 4u) + index + 0x78u);
    return value;
}

// Returns halfword `index` (argument 1, signed) of the array at +0x38 of the data at object+4, or 0 for an index of 16 or more.
GT_FUNCTION(0x08931AFCu, func_08931AFC, Word, (Game &game, u32 object, u32 index)) {
    s32 value = 0;
    if (signed_of(index) < 16) value = s16_at(game, word(game, object + 4u) + index * 2u + 0x38u);
    return static_cast<u32>(value);
}

// Sets the two 64-bit fields at +8 and +0x10 of the object to all ones and goes on in 0x08931B20.
GT_FUNCTION(0x08931B58u, func_08931B58, Void, (Game &game, u32 object)) {
    const u32 all_ones = 0xFFFFFFFFu;
    put(game, object + 0x10u, all_ones);
    put(game, object + 0x14u, all_ones);
    put(game, object + 8u, all_ones);
    put(game, object + 0xCu, all_ones);
    func_08931B20(game, object);
}

// Returns 1 unless the 64-bit field at object+8 is all ones.
GT_FUNCTION(0x089324B4u, func_089324B4, Word, (Game &game, u32 object)) {
    const bool all_ones = word(game, object + 8u) == 0xFFFFFFFFu && word(game, object + 0xCu) == 0xFFFFFFFFu;
    return all_ones ? 0u : 1u;
}

// Returns 1 unless the 64-bit field at object+0x100 is all ones.
GT_FUNCTION(0x08932570u, func_08932570, Word, (Game &game, u32 object)) {
    const bool all_ones = word(game, object + 0x100u) == 0xFFFFFFFFu && word(game, object + 0x104u) == 0xFFFFFFFFu;
    return all_ones ? 0u : 1u;
}

// Returns 1 when the 64-bit field at object+0xE8 is all ones.
GT_FUNCTION(0x08933844u, func_08933844, Word, (Game &game, u32 object)) {
    const bool all_ones = word(game, object + 0xE8u) == 0xFFFFFFFFu && word(game, object + 0xECu) == 0xFFFFFFFFu;
    return all_ones ? 1u : 0u;
}

// Returns 1 when the 64-bit field at object+0xF8 is all ones.
GT_FUNCTION(0x08933868u, func_08933868, Word, (Game &game, u32 object)) {
    const bool all_ones = word(game, object + 0xF8u) == 0xFFFFFFFFu && word(game, object + 0xFCu) == 0xFFFFFFFFu;
    return all_ones ? 1u : 0u;
}

// Takes the block held by the global at 0x08CF2968, clears the global and passes the block on to 0x08B64654.
GT_FUNCTION(0x0893388Cu, func_0893388C, Void, (Game &game)) {
    const u32 global = 0x08CF2968u;
    const u32 block = word(game, global);
    put(game, global, 0u);
      // the high half of the global's address
    func_08B64654(game, block);
}

// Has 0x08935D44 fill a record on the stack for its first two arguments and returns the word at +0x14 of it.
GT_FUNCTION(0x08935F44u, func_08935F44, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 record = frame.at(0u);
    func_08935D44(game, a0, a1, record);
    return word(game, record + 0x14u);
}

// Calls 0x08936154(object, i, i) for the signed byte i at object+0x10, unless i is -1.
GT_FUNCTION(0x08936184u, func_08936184, Word, (Game &game, u32 object)) {
    const s32 index = s8_at(game, object + 0x10u);
    if (index != -1) {
        const u32 slot = static_cast<u32>(index);
        return func_08936154(game, object, slot);
    }
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08933580u, gt::game::st_0893197C::func_08933580, gt::ReturnKind::Word);
