// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 characters = word(game, text);
    const u32 rep = characters - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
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

GT_FUNCTION(0x08838380u, func_08838380, Void, (Game &game, u32 result_ref, u32 object, u32 query)) {
    constexpr u32 kFirstConstant = 0x08C9BB38u;
    constexpr u32 kSecondConstant = 0x08C9BB40u;
    Frame frame(game, 0x90u);
    const u32 element_holder = frame.at(0x34u);
    const u32 first_holder = frame.at(0x38u);
    const u32 second_holder = frame.at(0x3Cu);

    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x14u);
    const u32 answer = call_pointer(game, method, {object, query}).v0;
    const u32 elements = word(game, answer + 4u);
    func_08A813F4(game, result_ref);
    u32 element = word(game, elements);
    if (element == word(game, elements + 4u)) {
        return;
    }
    for (;;) {
        const u32 selector = u16_at(game, element);
        func_08A813F4(game, element_holder);
        u32 item = word(game, element + 4u);
        if (item != word(game, element + 8u)) {
            for (;;) {
                const u32 value = word(game, item);
                func_08A813F4(game, first_holder);
                func_08A813F4(game, second_holder);
                u32 holder = word(game, first_holder);
                u32 slot = holder_slot(game, holder);
                {
                    u32 text = frame.at(0x2Cu);
                    u32 key = frame.at(0x30u);
                    u32 allocator = frame.at(5u);
                    func_08B85EB8(game, text, kFirstConstant, allocator);
                    func_08A6D2D4(game, key, text);
                    call_address(game, slot, {holder, key, second_holder});
                    gt_core_holder_destroy(game, key);
                    release_text(game, text, allocator - 3u);
                }
                convert_entries(game, item + 4u, second_holder, frame.at(0x28u), frame.at(0x24u));
                gt_core_holder_destroy(game, second_holder);
                func_08A813F4(game, second_holder);
                holder = word(game, first_holder);
                slot = holder_slot(game, holder);
                {
                    u32 text = frame.at(0x1Cu);
                    u32 key = frame.at(0x20u);
                    u32 allocator = frame.at(4u);
                    func_08B85EB8(game, text, kSecondConstant, allocator);
                    func_08A6D2D4(game, key, text);
                    call_address(game, slot, {holder, key, second_holder});
                    gt_core_holder_destroy(game, key);
                    release_text(game, text, allocator - 3u);
                }
                convert_entries(game, item + 0x10u, second_holder, frame.at(0x18u), frame.at(0x14u));
                gt_core_holder_destroy(game, second_holder);
                const u32 name = func_088374A8(game, value);
                holder = word(game, element_holder);
                slot = holder_slot(game, holder);
                func_08B85EB8(game, frame.at(0x0Cu), name, frame.at(3u));
                func_08A6D2D4(game, frame.at(0x10u), frame.at(0x0Cu));
                call_address(game, slot, {holder, frame.at(0x10u), first_holder});
                gt_core_holder_destroy(game, frame.at(0x10u));
                release_text(game, frame.at(0x0Cu), 0u);
                gt_core_holder_destroy(game, first_holder);
                item += 0x1Cu;
                if (item == word(game, element + 8u)) break;
            }
        }
        const u32 outer = word(game, result_ref);
        const u32 outer_slot = holder_slot(game, outer);
        adhoc_new_integer_object(game, frame.at(0x08u), selector);
        call_address(game, outer_slot, {outer, frame.at(0x08u), element_holder});
        gt_core_holder_destroy(game, frame.at(0x08u));
        gt_core_holder_destroy(game, element_holder);
        element += 0x10u;
        if (element == word(game, elements + 4u)) break;
    }
}

} // namespace gt::game
