// Functions that share the helpers of this file.
#include "gt/functions/0881.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 holder_object(Game &game, u32 holder, u32 text) {
    const u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x0881C89Cu, func_0881C89C, Void, (Game &game, u32 self, u32 table, u32 a2)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    constexpr u32 kHolderText = 0x08C99200u;
    constexpr u32 kValueText = 0x08C98EFCu;
    Frame frame(game, 0x60u);
    const bool first_only = (a2 & 0xFFu) != 0u;
    const u32 key_slot = frame.at(0x18u);
    const u32 text_slot = frame.at(0xCu);
    const s32 count = static_cast<s32>(word(game, table));
    func_08A813F4(game, self);
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 records = word(game, table + 0x30u);
            const u32 record = records + 0x22u * static_cast<u32>(index);
            u32 weight = 0u;
            bool any = false;
            for (u32 byte = 0u; byte != 0x20u; ++byte) {
                const u32 nibble = u8_at(game, record + byte + 2u) & 0xFu;
                if (static_cast<s32>(nibble) > 0) {
                    weight += nibble;
                    any = true;
                    if (first_only) {
                        weight = 1u;
                        break;
                    }
                }
            }
            if (!any) continue;
            func_08930EBC(game, u16_at(game, record), 0u, frame.at(0x10u), frame.at(0x14u));
            const u32 text = func_0892C8B8(game, word(game, frame.at(0x14u)));
            func_08B85EB8(game, text_slot, text, frame.at(1u));
            func_08A6D2D4(game, key_slot, text_slot);
            // ~std::string of the key text.
            const u32 chars = word(game, text_slot);
            if (chars - 0xCu != kEmptyStringRep) {
                const s32 old = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
                if (old <= 0) (void)func_08B8542C(game, chars - 0xCu);
            }
            u32 object = holder_object(game, self, kHolderText);
            u32 table_of = word(game, object);
            if (call_pointer(game, word(game, table_of + 0x98u), {object, key_slot}).v0 != 0u) {
                object = holder_object(game, self, kHolderText);
                table_of = word(game, object);
                call_pointer(game, word(game, table_of + 0x9Cu), {frame.at(8u), object, key_slot});
                const u32 value = holder_object(game, frame.at(8u), kValueText);
                const u32 value_number = call_pointer(game, word(game, word(game, value) + 0x3Cu), {value}).v0;
                gt_core_holder_destroy(game, frame.at(8u));
                weight += value_number;
            }
            object = holder_object(game, self, kHolderText);
            const u32 store = word(game, word(game, object) + 0xA0u);
            adhoc_new_integer_object(game, frame.at(4u), weight);
            call_pointer(game, store, {object, key_slot, frame.at(4u)});
            gt_core_holder_destroy(game, frame.at(4u));
            gt_core_holder_destroy(game, key_slot);
        }
    }
}

} // namespace gt::game
