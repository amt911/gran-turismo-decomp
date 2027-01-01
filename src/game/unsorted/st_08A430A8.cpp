// Structured rewrites of functions from 08A430A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up in the list at self + 0x2C (self is argument 0): with *source (argument 2) zero through 0x08C1C5E0, otherwise
// builds a string and a holder from source and looks the string up through 0x08C1C1A8, then releases the holder and the
// string; returns what the last call leaves in v0 (the shared empty string address 0x08D74FD0 is in v0 on the early exits).
GT_FUNCTION(0x08A430A8u, set_or_erase_entry, Void, (Game &game, Ptr<Object_08A430A8> self, Ptr<u32> key, Ptr<u32> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u8, local_8, 8u);
    const Ptr<Object_0896BF44> list = address_of(self->list);
    const u32 text = frame.at(0xCu);
    const u32 holder = frame.at(0x10u);
    if (*source == 0u) {
        erase_attribute_key_entries(game, list, key);
        return;
    }
    String_copy(game, text, key);
    func_08A40C24(game, holder, source);
    const u64 both = insert_attribute_string_key(game, list, text);
    const u32 low = static_cast<u32>(both);
    const u32 high = static_cast<u32>(both >> 32);
    put(game, frame.at(0x24u), high);
    local_4 = low;
    local_8 = u8_at(game, frame.at(0x24u));
    put(game, frame.at(0x20u), low);
    gt_core_holder_destroy(game, holder);
    const u32 chars = word(game, text);
    const u32 empty = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == empty) {
        return;
    }
    if (signed_of(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) > 0) {
        return;
    }
    String_free_block(game, rep);
}

} // namespace gt::game
