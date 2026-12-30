// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes to `out` a copy of the string of `source` with the 26 letters starting at `first_letter` shifted by `delta`.
void convert_case(Game &game, u32 out, u32 source, u32 first_letter, u32 delta) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, string_slot, 4u);
    const u32 holder = func_08A6BF80(game, source);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&string_slot), word(game, holder), frame.at(1u));
    u32 data = string_slot;
    const s32 length = s32_at(game, data - 0xCu);
    if (length > 0) {
        u32 converted = 0u;
        u32 index = 0u;
        do {
            bool past_end = index != 0u && !(index < word(game, data - 0xCu));
            if (!past_end) {
                if (s32_at(game, data - 4u) >= 0) {
                    String_leak_hard(game, &string_slot);
                    data = string_slot;
                }
                const u32 character = static_cast<u32>(s8_at(game, data + index));
                if (((character - first_letter) & 0xFFu) >= 0x1Au) {
                    ++index;
                    data = string_slot;
                    continue;
                }
                converted = static_cast<u32>(static_cast<s32>(static_cast<s8>(character + delta)));
                past_end = !(index < word(game, data - 0xCu));
            }
            u32 header = data - 0xCu;
            if (past_end) {
                // Out of range: the original goes on with what the call returns, and with its argument as the text.
                header = static_cast<u32>(func_08B5AEDC(game, text_08CB0794));
                data = text_08CB0794;
            }
            if (s32_at(game, header + 8u) >= 0) {
                String_leak_hard(game, &string_slot);
                data = string_slot;
            }
            put8(game, data + index, converted);
            ++index;
            data = string_slot;
        } while (static_cast<u32>(length) != index);
    }
    StringObject_make(game, out, &string_slot);
    data = string_slot;
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, representation);
    }
}

} // namespace

// Writes to `out` the string of `source` in upper case.
GT_FUNCTION(0x08A6F888u, convert_to_upper_case, Void, (Game &game, u32 out, u32 source)) {
    convert_case(game, out, source, 0x61u, 0xFFFFFFE0u);
}

// Writes to `out` the string of `source` in lower case.
GT_FUNCTION(0x08A6FA6Cu, convert_to_lower_case, Void, (Game &game, u32 out, u32 source)) {
    convert_case(game, out, source, 0x41u, 0x20u);
}

} // namespace gt::game
