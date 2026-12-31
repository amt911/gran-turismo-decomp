// Functions that share the helpers of this file.
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0883.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 holder_slot(Game &game, u32 holder) {
    u32 answer = 0u;
    constexpr u32 kHolderSetSlot = 0xA0u;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, holder);
    answer = word(game, table + kHolderSetSlot);
    return answer;
}

void release_text(Game &game, u32 text, u32 flag) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 characters = word(game, text);
    const u32 rep = characters - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

void convert_entries(Game &game, u32 range, u32 holder_ref, u32 high_ref, u32 low_ref) {
    u32 entry = word(game, range);
    if (entry == word(game, range + 4u)) return;
    do {
        const u32 holder = word(game, holder_ref);
        const u32 high = u8_at(game, entry + 1u);
        const u32 low = u8_at(game, entry);
        entry += 2u;
        const u32 slot = holder_slot(game, holder);
        adhoc_new_integer_object(game, high_ref, high);
        adhoc_new_integer_object(game, low_ref, low);
        call_address(game, slot, {holder, high_ref, low_ref});
        gt_core_holder_destroy(game, low_ref);
        gt_core_holder_destroy(game, high_ref);
    } while (entry != word(game, range + 4u));
}

} // namespace

GT_FUNCTION(0x08838380u, build_controller_config_map, Void, (Game &game, Ptr<Object_08838380> result_ref, Ptr<Object_08838380_1> object, u32 query)) {
    constexpr u32 kFirstConstant = text_08C9BB38;
    constexpr u32 kSecondConstant = text_08C9BB40;
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08B85EB8, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, element_holder, 0x34u);
    GT_LOCAL(u32, first_holder, 0x38u);
    GT_LOCAL(u32, second_holder, 0x3Cu);

    const Ptr<Object_08838380_table> table = object->table;
    const u32 method = table->method;
    const Ptr<Object_08838380_answer> answer = call_pointer(game, method, {object, query}).v0;
    const Ptr<Object_08838380_elements> elements = answer->elements;
    hMap_new_object(game, pointer_cast<u32>(result_ref));
    Ptr<Object_08838380_element> element = elements->begin;
    if (element == elements->end) {
        return;
    }
    for (;;) {
        const u32 selector = element->selector;
        hMap_new_object(game, &element_holder);
        Ptr<Object_08838380_item> item = element->item;
        if (item != element->end) {
            for (;;) {
                const u32 value = item->f0;
                hMap_new_object(game, &first_holder);
                hMap_new_object(game, &second_holder);
                Ptr<Object_08838380_holder> holder = first_holder;
                u32 slot = holder_slot(game, holder);
                {
                    u32 text = frame.at(0x2Cu);
                    u32 key = frame.at(0x30u);
                    u32 allocator = frame.at(5u);
                    String_from_text(game, text, kFirstConstant, allocator);
                    StringObject_make(game, key, text);
                    call_address(game, slot, {holder, key, address_of(second_holder)});
                    gt_core_holder_destroy(game, key);
                    release_text(game, text, allocator - 3u);
                }
                convert_entries(game, item + 4u, address_of(second_holder), frame.at(0x28u), frame.at(0x24u));
                gt_core_holder_destroy(game, &second_holder);
                hMap_new_object(game, &second_holder);
                holder = first_holder;
                slot = holder_slot(game, holder);
                {
                    u32 text = frame.at(0x1Cu);
                    u32 key = frame.at(0x20u);
                    u32 allocator = frame.at(4u);
                    String_from_text(game, text, kSecondConstant, allocator);
                    StringObject_make(game, key, text);
                    call_address(game, slot, {holder, key, address_of(second_holder)});
                    gt_core_holder_destroy(game, key);
                    release_text(game, text, allocator - 3u);
                }
                convert_entries(game, item + 0x10u, address_of(second_holder), frame.at(0x18u), frame.at(0x14u));
                gt_core_holder_destroy(game, &second_holder);
                const u32 name = get_object_by_selector(game, value);
                holder = element_holder;
                slot = holder_slot(game, holder);
                String_from_text(game, &local_C, name, frame.at(3u));
                StringObject_make(game, &local_10, pointer_cast<u32>(&local_C));
                call_address(game, slot, {holder, address_of(local_10), address_of(first_holder)});
                gt_core_holder_destroy(game, &local_10);
                release_text(game, address_of(local_C), 0u);
                gt_core_holder_destroy(game, &first_holder);
                ++item;
                if (item == element->end) break;
            }
        }
        const Ptr<Object_08838380_holder> outer = result_ref->holder;
        const u32 outer_slot = holder_slot(game, outer);
        adhoc_new_integer_object(game, address_of(local_8), selector);
        call_address(game, outer_slot, {outer, address_of(local_8), address_of(element_holder)});
        gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &element_holder);
        ++element;
        if (element == elements->end) break;
    }
}

} // namespace gt::game
