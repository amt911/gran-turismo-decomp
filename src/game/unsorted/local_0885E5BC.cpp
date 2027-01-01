// Functions that share the helpers of this file.
#include "gt/types/08BD.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/088F.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

} // namespace

// Leaf table lookup: record = word(self) + a1 * 80 + 0x4120 (v1). When its byte +0x18 is zero, the result is +0x2C of the record at
// word(word(self + 0x3F50)) + sext(half +0x1E) * 392 (or its +0x1C when that is -1), and v1 is that record; otherwise the result is -1.
GT_FUNCTION(0x0885E5BCu, get_linked_record_value, Word, (Game &game, Ptr<Object_0885E5BC> self, u32 a1)) {
    const Ptr<Object_0885E5BC_table> table = self->table;
    const Ptr<Object_0885E5BC_entry> entry = address_of(table->entries[a1]);
    u32 result = 0xFFFFFFFFu;
    if (entry->f18 == 0u) {
        const u32 index = sext(entry->record_index, 16u);
        const Ptr<Object_0885E5BC_records> records = table->records;
        const Ptr<Object_0885E5BC_record> record = records->record_array + index * 392u;
        result = record->f2C;
        if (result == 0xFFFFFFFFu) result = record->fallback_value;
    }
    return result;
}

GT_FUNCTION(0x088FFFF8u, load_from_record, Void, (Game &game, Ptr<Object_088FFFF8> object, Ptr<Object_088FFFF8_1> record)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BD2A80_1, local_4, 4u);
    local_4.f0 = record->f4;
    copy_four_floats_3(game, object, &local_4);
    put(game, frame.at(0u), record->f8);
    copy_three_floats_3(game, address_of(object->f10), frame.at(0u));
    const u32 answer = sext(record->answer, 16u);
    put16(game, object + 0x1Cu, answer);
    const u32 value = record->f2;
    put16(game, object + 0x1Eu, value);
}

} // namespace gt::game
