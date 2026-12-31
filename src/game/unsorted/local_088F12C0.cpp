// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// record_query(this, a1): the record load_record_by_key fills (registry SpecDB_instance(), a1, the key words this[key_a] and this[key_b], a local at sp + 0);
// returns the halfword at sp + `half_offset` of the local in v0 and nothing else.
u32 record_query(Game &game, u32 self, u32 key_a, u32 key_b, u32 half_offset) {
    GT_FRAME(0x30u);
    const u32 registry = SpecDB_instance(game);
    load_record_by_key(game, registry, 0u, word(game, self + key_a), word(game, self + key_b), frame.at(0u));
    return u16_at(game, frame.at(half_offset));
}

} // namespace

// Calls clear_and_visit_elements(object) and returns 0.
GT_FUNCTION(0x088F12C0u, clear_elements, Word, (Game &game, u32 object, Ptr<Object_088F024C_1>, Ptr<Object_088F024C_1>, Ptr<Object_088F024C_1>, Ptr<Object_088F024C_1>)) {
    GT_FRAME(0x10u);
    clear_and_visit_elements(game, object);
    return 0u;
}

// (a0 = this, a1 = source): 0x08927A0C(source, this) copies the source in, then 0x08B507B8(this) finishes.
GT_FUNCTION(0x08927A88u, get_inverse_current_matrix, Void, (Game &game, Ptr<Object_0886CBE8_1> self, Ptr<Object_0891FC34_3> source)) {
    GT_FRAME(0x10u);
    get_current_matrix(game, source, self);
    func_08B507B8(game, self);
}

// func_088057B0 with other constants:
GT_FUNCTION(0x08B0EA08u, call_two_functions_in_sequence, Word, (Game &game)) {
    GT_FRAME(0x10u);
    func_08B0E9F8(game);
    frame.close();
    return func_08B0EA00(game);
}

// Reads one signed byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
GT_FUNCTION(0x08C39AF8u, read_int8, DoubleWord, (Game &game, u32 stream)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const GuestResult read = call_virtual(game, stream, 0x108u, {stream, buffer, 1u});
    const u32 value = read.v0 == 1u ? static_cast<u32>(s8_at(game, buffer)) : 0u;
    return pair(value, value);
}

// Reads one unsigned byte from a stream object (virtual +0x108: buffer, length); 0 unless exactly one byte came.
GT_FUNCTION(0x08C39CD8u, read_unsigned_byte_from_stream, DoubleWord, (Game &game, u32 stream)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const GuestResult read = call_virtual(game, stream, 0x108u, {stream, buffer, 1u});
    const u32 value = read.v0 == 1u ? u8_at(game, buffer) : 0u;
    return pair(value, value);
}

} // namespace gt::game
