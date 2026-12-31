// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 table_entry(Runtime &rt, u32 owner, u32 index) {
    const u32 table = word(rt, owner);
    if (index >= word(rt, table + 8u)) return 0u;
    return word(rt, word(rt, table + 4u) + index * 4u);
}

// --- constructor of one object (a0 = this) -----------------------------------------------------------------------------
// 0x08C77004 and 0x08C771D4 hold the same body (checked by diffing their disassembly): two vtable words are stored in turn, the
// members at +0x1C and +0x24 are set up (0x08B5E0EC, 0x08B61528), the fields from +0x2C to +0xA0 are cleared with a size word 0x400
// at +0x7C, and then the name 0x08D721C8 is looked up (0x08B5C2B0) in the table at word(this + 0x1C). A found entry is kept at +0x90.
// A name the table does not hold is looked up a second time; if that fails too, the error routine 0x08B5A9FC takes the index (it
// never returns: no epilogue follows its jal in the original).
u32 construct_with_lookup(Game &game, u32 self) {
    GT_FRAME(0x20u);
    put(game, self, methods_08CDBDF0);
    for (u32 offset = 4u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    retain_global_object_reference(game, self + 0x1Cu);
    put(game, self, methods_08CDC298);
    put(game, self + 0x20u, 0u);
    func_08B61528(game, self + 0x24u);
    put(game, self + 0x7Cu, 0x400u);
    for (u32 offset = 0x2Cu; offset <= 0x78u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x80u; offset <= 0x83u; offset += 1u) put8(game, self + offset, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x88u, 0u);
    put8(game, self + 0x8Cu, 0u);
    for (u32 offset = 0x90u; offset <= 0x9Cu; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 0xA0u, 0u);
    const u32 index = LocaleId_index_of(game, &g_locale_facet_1);
    const u32 table = word(game, self + 0x1Cu);
    if (index >= word(game, table + 8u)) {
        return 0u;
    }
    const u32 slot = word(game, table + 4u) + index * 4u;
    if (word(game, slot) == 0u) {
        return slot;
    }
    const u32 index_again = LocaleId_index_of(game, &g_locale_facet_1);
    const u32 value = table_entry(game, self + 0x1Cu, index_again);
    if (value != 0u) {
        put(game, self + 0x90u, value);
        return value;
    }
    return static_cast<u32>(func_08B5A9FC(game));
}

} // namespace

GT_FUNCTION(0x08C77004u, construct_with_lookup_2, Word, (Game &game, Ptr<Object_08C53F94> self)) {
    return construct_with_lookup(game, self);
}

GT_FUNCTION(0x08C771D4u, construct_with_lookup_3, Word, (Game &game, Ptr<Object_08C53F94> self)) {
    return construct_with_lookup(game, self);
}

} // namespace gt::game
