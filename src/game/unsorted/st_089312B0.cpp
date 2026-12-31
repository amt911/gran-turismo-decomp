// Structured rewrites of functions from 089312B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089312B0 {

using namespace gt::game::structured;

} // namespace st_089312B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089312B0;

// Looks up the manager for the object (a0) via 0x089363FC and tail-calls 0x08937D90 with the manager's table at +0x1EC and the object.
GT_FUNCTION(0x089312B0u, get_database_string, Word, (Game &game, u32 object)) {
    Ptr<Object_08937B28> table = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089312B0_manager> manager = SpecDB_instance(game);
        table = manager->string_table;
    }
    return get_string_by_index(game, table, object);
}

// Resolves a record for a0 (+0x40/+0x44 words) into a frame; stores four frame bytes into the out pointers a1..t0, v0 = signed byte at sp+0x2A.
GT_FUNCTION(0x08932B74u, get_record_five_bytes, Word, (Game &game, Ptr<Object_08932B74> self, Ptr<Object_08932B74_1> out1, Ptr<u32> out2, Ptr<u32> out3, Ptr<Object_08932B74_4> out4)) {
    GT_FRAME(0x50u);
    const Ptr<Object_089364AC> record = SpecDB_instance(game);
    load_record_by_key(game, record, out1, self->key_low, self->key_high, frame.at(0u));
    const u32 byte_2c = u8_at(game, frame.at(0x2Cu));
    const s32 byte_2a = s8_at(game, frame.at(0x2Au));
    const s32 byte_2b = s8_at(game, frame.at(0x2Bu));
    const u32 byte_24 = u8_at(game, frame.at(0x24u));
    out1->byte_2c = byte_2c;
    *out2 = static_cast<u32>(byte_2a);
    *out3 = static_cast<u32>(byte_2b);
    out4->f0 = byte_24;
    return static_cast<u32>(byte_2a);
}

// Tail-calls 0x08934E38 with the words at object +0xE8 and +0xEC and the original target.
GT_FUNCTION(0x08934EC8u, func_08934EC8, Word, (Game &game, Ptr<Object_08934EC8> object, u32 target)) {
    return copy_string_for_id(game, object->fE8, object->fEC, target);
}

// Tail-calls 0x08934ED8 with the words at object +0xF8 and +0xFC and the original target.
GT_FUNCTION(0x08934F68u, func_08934F68, Word, (Game &game, Ptr<Object_08934F68> object, u32 target)) {
    return func_08934ED8(game, object->fF8, object->fFC, target);
}

// Calls 0x0893273C(self, mask) for a count, then 0x08935D44(self, i, frame); returns the first i whose frame word +0x10 matches mask, else -1.
GT_FUNCTION(0x08935EC4u, find_entry_by_flag_mask, Word, (Game &game, u32 self, u32 mask)) {
    GT_FRAME(0x40u);
    const s32 count = static_cast<s32>(func_0893273C(game, self));
    if (count <= 0) {
        return 0xFFFFFFFFu;
    }
    for (s32 index = 0; index < count; ++index) {
        read_entry_at_position(game, self, static_cast<u32>(index), frame.at(0u));
        if ((mask & word(game, frame.at(0x10u))) != 0u) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// Fills a 0x30-byte frame with 0x08935D44(object, position) and calls 0x08937D90 with the manager's +0x1EC table and the frame's first word.
GT_FUNCTION(0x08936154u, get_entry_first_string, Word, (Game &game, Ptr<Object_0892C9F0> object, u32 position)) {
    GT_FRAME(0x30u);
    read_entry_at_position(game, pointer_cast<Object_08932730>(object), position, frame.at(0u));
    const Ptr<Object_08936154_manager> manager = SpecDB_instance(game);
    return get_string_by_index(game, manager->string_table, word(game, frame.at(0u)));
}

// Same as 0x08936154 but passes the frame word at +0xC to 0x08937D90.
GT_FUNCTION(0x08936238u, get_entry_fourth_string, Word, (Game &game, Ptr<Object_08936238> object, u32 position)) {
    GT_FRAME(0x30u);
    read_entry_at_position(game, pointer_cast<Object_08932730>(object), position, frame.at(0u));
    const Ptr<Object_08936238_manager> manager = SpecDB_instance(game);
    return get_string_by_index(game, manager->f1EC, word(game, frame.at(0xCu)));
}

// Scans the 9 entries at 0x08CDDE0C with strcmp; stores the first index matching key (a1) at self+8, else the last matching 0x08CA1F38, else 0.
GT_FUNCTION(0x08936944u, set_index_by_name, Void, (Game &game, Ptr<Object_089364AC> self, Ptr<u8> key)) {
    GT_FRAME(0x30u);
    u32 candidate = 0xFFFFFFFFu;
    for (u32 index = 0u; index < 9u; ++index) {
        const Ptr<u8> entry = table_mode_names[index];
        if (gt_libc_strcmp(game, text_08CA1F38, entry) == 0u) candidate = index;
        if (gt_libc_strcmp(game, key, entry) == 0u) {
            self->index = index;
            return;
        }
    }
    self->index = candidate == 0xFFFFFFFFu ? 0u : candidate;
}

// Builds two text buffers on self+0xC, stores sizes at self+0x1EC/+0x1F0, returns the first size plus 0x08937CA0's answer.
GT_FUNCTION(0x08937460u, load_string_table_files, Word, (Game &game, Ptr<Object_089364AC> self)) {
    GT_FRAME(0x120u);
    GT_LOCAL(u8, local_0, 0u);
    const Ptr<Object_08937B28> first = static_cast<u32>(operator_new(game, 0xCu));
    Class_08CC67C8_construct_2(game, first);
    self->first_extra = first;
    libc_strcpy(game, address_of(local_0), self + 0xCu);
    append_c_string_at_end(game, &local_0, text_08CA220C);
    const u32 first_size = load_gtst_record(game, self->first_extra, address_of(local_0));
    libc_strcpy(game, address_of(local_0), self + 0xCu);
    append_c_string_at_end(game, &local_0, table_mode_names[self->index]);
    const Ptr<Object_08937B28> second = static_cast<u32>(operator_new(game, 0xCu));
    Class_08CC67C8_construct_2(game, second);
    self->second_extra = second;
    append_c_string_at_end(game, &local_0, text_08CA21D8);
    const u32 third = find_largest_file_size(game, self, self + 0xCu, text_08CA21D8);
    const u32 scaled = func_08937AFC(game, 0x10u, third);
    const u32 answer = load_gtst_file(game, pointer_cast<Object_08937CA0>(self->second_extra), address_of(local_0), scaled, third);
    return first_size + answer;
}

} // namespace gt::game

