// Functions that share the helpers of this file.
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sets the open state of the stream at object + word(object->table - 0xC): 0 when opened, otherwise its
// state word +0x14 with bit 2 set, and returns the result of func_08C54CFC.
static u32 set_open_state_213(Game &game, u32 object, bool opened) {
    const u32 table = word(game, object);
    const u32 stream = object + word(game, table - 0xCu);
    const u32 state = opened ? 0u : word(game, stream + 0x14u) | 4u;
    return func_08C54CFC(game, stream, state);
}

} // namespace

// Opening stream constructor from a 4-word table record (object = a0, record = a1, name = a2, mode = a3): buffer at +8,
// opened with mode | 8; a failed open sets state bit 2.
GT_FUNCTION(0x08C794CCu, func_08C794CC, Word, (Game &game, u32 object, u32 record, u32 name, u32 mode)) {
    Frame frame(game, 0x20u);
    const u32 second = word(game, record + 4u);
    const u32 first = word(game, record);
    const u32 fourth = word(game, record + 0xCu);
    const u32 third_offset = word(game, second - 0xCu);
    put(game, object + 4u, 0u);
    const u32 fourth_offset = word(game, first - 0xCu);
    const u32 third = word(game, record + 8u);
    put(game, object + third_offset, third);
    put(game, object, first);
    put(game, object + fourth_offset, fourth);
    const u32 buffer = object + 8u;
    func_08C771D4(game, buffer);
    const u32 table = word(game, object);
    const u32 base = object + word(game, table - 0xCu);
    func_08C54A7C(game, base, buffer);
    const bool opened = func_08C7835C(game, buffer, name, mode | 8u) != 0u;
    return set_open_state_213(game, object, opened);
}

// Opening stream constructor from a 4-word table record (object = a0, record = a1, name = a2, mode = a3): buffer at +4,
// opened with mode | 0x10; a failed open sets state bit 2.
GT_FUNCTION(0x08C79B94u, func_08C79B94, Word, (Game &game, u32 object, u32 record, u32 name, u32 mode)) {
    Frame frame(game, 0x20u);
    const u32 first = word(game, record);
    const u32 second = word(game, record + 4u);
    const u32 fourth = word(game, record + 0xCu);
    const u32 fourth_offset = word(game, first - 0xCu);
    const u32 third_offset = word(game, second - 0xCu);
    const u32 third = word(game, record + 8u);
    put(game, object + third_offset, third);
    put(game, object, first);
    put(game, object + fourth_offset, fourth);
    const u32 buffer = object + 4u;
    func_08C771D4(game, buffer);
    const u32 table = word(game, object);
    const u32 base = object + word(game, table - 0xCu);
    func_08C54A7C(game, base, buffer);
    const bool opened = func_08C7835C(game, buffer, name, mode | 0x10u) != 0u;
    return set_open_state_213(game, object, opened);
}

} // namespace gt::game
