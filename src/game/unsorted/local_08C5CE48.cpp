// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- two-stage constructor: a0 = this, a1 = a string, raw_flag = a flag; `base(this, 0, 0)` runs under the first vtable, the second
// vtable is stored and, when the string matches both keys (0x08CB57E4, 0x08CB57E8 through 0x08B35FD8), 0x08B61B90 parses it into
// a frame slot and `base(this, slot word, 0)` runs again; the slot is released with 0x08B61BC8.
void keyed_constructor_a(Game &game, u32 self, u32 text, u32 raw_flag, u32 first_vtable, u32 second_vtable, u32 base) {
    const u32 flag = raw_flag != 0u ? 1u : 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, self + 4u, flag);
    put(game, self, first_vtable);
    put(game, self + 8u, 0u);
    call_address(game, base, {self, 0u, 0u});
    put(game, self, second_vtable);
    if (gt_libc_strcmp(game, text, table_byname_text) == 0u) return;
    if (gt_libc_strcmp(game, text, text_08CB57E8) == 0u) return;
    func_08B61B90(game, address_of(local_0), text);
    call_address(game, base, {self, local_0, 0u});
    func_08B61BC8(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08C5CE48u, func_08C5CE48, Void, (Game &game, Ptr<Object_08C5CE48> self, Ptr<u8> text, u32 flag)) {
    keyed_constructor_a(game, self, text, flag, methods_08CDB800, methods_08CDB8C8, 0x08B60C98u);
}

} // namespace gt::game
