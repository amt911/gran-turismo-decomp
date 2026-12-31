// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/globals/08C99.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0881.hpp"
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

GT_FUNCTION(0x0881C89Cu, count_cars_per_maker, Void, (Game &game, Ptr<Object_0881C89C> self, Ptr<Object_0881C89C_1> table, u32 count_once)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kHolderText = text_08C99200;
    constexpr u32 kValueText = text_08C98EFC;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_0883B6D4_2, local_10, 0x10u);
    GT_LOCAL(Object_0883B6D4_3, local_14, 0x14u);
    const bool first_only = (count_once & 0xFFu) != 0u;
    GT_LOCAL(u32, key_slot, 0x18u);
    GT_LOCAL(u32, text_slot, 0xCu);
    const s32 count = static_cast<s32>(table->count);
    hMap_new_object(game, pointer_cast<u32>(self));
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const Ptr<Object_0881C89C_record> records = table->records;
            const Ptr<Object_0881C89C_record> record = records + 0x22u * static_cast<u32>(index);
            u32 weight = 0u;
            bool any = false;
            for (u32 byte = 0u; byte != 0x20u; ++byte) {
                const u32 nibble = record->nibbles[byte] & 0xFu;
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
            get_car_record_byte_pair(game, record->f0, 0u, &local_10, &local_14);
            const u32 text = func_0892C8B8(game, local_14.f0);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text_slot), text, frame.at(1u));
            StringObject_make(game, &key_slot, &text_slot);
            // ~std::string of the key text.
            const u32 chars = text_slot;
            if (chars - 0xCu != kEmptyStringRep) {
                const s32 old = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
                if (old <= 0) (void)String_free_block(game, chars - 0xCu);
            }
            Ptr<Object_0881C89C_object> object = holder_object(game, self, kHolderText);
            Ptr<Object_0881C89C_table_of> table_of = object->table;
            if (call_pointer(game, table_of->f98, {object, address_of(key_slot)}).v0 != 0u) {
                object = holder_object(game, self, kHolderText);
                table_of = object->table;
                call_pointer(game, table_of->f9C, {address_of(local_8), object, address_of(key_slot)});
                const Ptr<Object_0881C89C_value> value = holder_object(game, address_of(local_8), kValueText);
                const u32 value_number = call_pointer(game, value->method_table->f3C, {value}).v0;
                gt_core_holder_destroy(game, &local_8);
                weight += value_number;
            }
            object = holder_object(game, self, kHolderText);
            const u32 store = object->table->fA0;
            adhoc_new_integer_object(game, address_of(local_4), weight);
            call_pointer(game, store, {object, address_of(key_slot), address_of(local_4)});
            gt_core_holder_destroy(game, &local_4);
            gt_core_holder_destroy(game, &key_slot);
        }
    }
}

} // namespace gt::game
