// Functions that share the helpers of this file.
#include "gt/types/0893.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_block(Game &game, u32 &source, u32 &destination) {
    const u32 w0 = word(game, source);
    const u32 w1 = word(game, source + 4u);
    const u32 w2 = word(game, source + 8u);
    const u32 w3 = word(game, source + 0xCu);
    put(game, destination, w0);
    put(game, destination + 4u, w1);
    put(game, destination + 8u, w2);
    put(game, destination + 0xCu, w3);
    source += 0x10u;
    destination += 0x10u;
}

} // namespace

// 0x08938B0C (a0 = a record, a2 = a pointer, a3 = a value): 0x08B10170 fills frame +0x40 (0x3C bytes, copied to frame +0), then
// record+8 = a3 and record+4 = a2. If the word at a2 is 0x42445447, 0x08938AA4(record, a2) and 0x0893A31C(record+0x28, word of
// word(record+4)+0xC, 3) run and the result is record+8's word; otherwise the result is a3 (-1).
GT_FUNCTION(0x08938B0Cu, load_gtdb_file, Word, (Game &game, Ptr<Object_089382B0> record, u32 second, Ptr<Object_08938AA4_1> pointer, Ptr<Object_08938B0C_3> value)) {
    GT_FRAME(0xA0u);
    build_file_record_with_empty_ranges(game, frame.at(0x40u), second, pointer, value, 1u);
    u32 source = frame.at(0x40u);
    u32 copy = frame.at(0u);
    for (u32 block = 0u; block < 3u; ++block) copy_block(game, source, copy);
    record->records = value;
    record->f4 = pointer;
    const u32 tail8 = word(game, source + 8u);
    const u32 tail0 = word(game, source);
    const u32 tail4 = word(game, source + 4u);
    const u32 magic = pointer->magic;
    put(game, copy + 8u, tail8);
    put(game, copy, tail0);
    put(game, copy + 4u, tail4);
    Ptr<Object_08938B0C_3> result = 0xFFFFFFFFu;
    if (magic == 0x42445447u) {
        set_data_pointers(game, record, pointer);
        const Ptr<Object_08938AA4_1> header = record->f4;
        allocate_entry_buffer(game, address_of(record->f28), header->data_size, 3u);
        result = record->records;
    }
    return result;
}

} // namespace gt::game
