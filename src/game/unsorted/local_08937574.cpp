// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08937574 and 0x0893769C (a0 = this, a1 = an index): a name is built on the stack (0x08B7BB6C from this + 0xC, then
// 0x08B7B9AC with the word of the 0x08CDDE40 table at the index), 0x08B62344(size) allocates and `init` prepares it, it is
// stored at this + index * 4 + offset, and 0x08936498(this, index) decides: a nonzero answer takes 0x089372C8(this) and
// 0x08937AFC(0x10, answer), appends two more names (the 0x08CDDE0C table at word(this + 8), then the same literal) and
// calls `install` with the stored object, the buffer and both answers; otherwise one name and `fallback`. The two functions
// differ in the size, the two calls and the stored offset only.
u32 register_indexed_object(Game &game, u32 self, u32 index, u32 size, u32 init, u32 store_offset, u32 name, u32 install, u32 fallback) {
    GT_FRAME(0x120u);
    GT_LOCAL(u8, local_0, 0u);
    libc_strcpy(game, address_of(local_0), self + 0xCu);
    const u32 table_entry = table_item_names[index];
    append_c_string_at_end(game, &local_0, table_entry);
    const u32 created = static_cast<u32>(operator_new(game, size));
    call_address(game, init, {created});
    put(game, self + index * 4u + store_offset, created);
    if (func_08936498(game, self, index) == 0u) {
        append_c_string_at_end(game, &local_0, name);
        return call_address(game, fallback, {word(game, self + index * 4u + store_offset), address_of(local_0)}).v0;
    }
    // a1 = the buffer and a2 = the name literal are set before the branch; 0x089372C8 reads both.
    const u32 first = find_largest_file_size(game, self, address_of(local_0), name);
    const u32 second = func_08937AFC(game, 0x10u, first);
    const u32 table2 = word(game, table_mode_names + word(game, self + 8u) * 4u);
    append_c_string_at_end(game, &local_0, table2);
    append_c_string_at_end(game, &local_0, name);
    return call_address(game, install, {word(game, self + index * 4u + store_offset), address_of(local_0), second, first}).v0;
}

} // namespace

GT_FUNCTION(0x08937574u, register_indexed_object_2, Word, (Game &game, Ptr<Object_089364AC> self, u32 index)) {
    return register_indexed_object(game, self, index, 0xCu, 0x08937E04u, 0x8Cu, text_08CA21D0, 0x08937F60u, 0x08937EBCu);
}

} // namespace gt::game
