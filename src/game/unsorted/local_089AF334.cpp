// Functions that share the helpers of this file.
#include "gt/types/089D.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// When the object's +0xC0 source is nonzero, compares the string at the pointer argument with four literals and updates
// the pair at +0xF0/+0xF4 (toggling byte +0xFB) when it changed.
GT_FUNCTION(0x089AF334u, func_089AF334, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_089AF334_1> string_pointer)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_089DFAAC_1, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    const Ptr<Object_08808D54> source = object->fC0;
    if (source == 0u) return;
    func_089DFAAC(game, source, &local_18, &local_1C);
    struct Literal {
        u32 text;
        u32 slot;
        u32 tag;
        u32 release_offset;
        bool swapped;
    };
    const auto compare = [&](const Literal &literal) {
        func_08B85EB8(game, frame.at(literal.slot), literal.text, frame.at(literal.tag));
        const Ptr<Object_08838DA8_1> string = string_pointer->f0;
        const Ptr<Object_08838DA8_1> built = word(game, frame.at(literal.slot));
        const u32 string_length = word(game, string - 0xCu);
        const u32 length_slot = frame.at(literal.swapped ? 0x20u : 0x24u);
        const u32 built_slot = frame.at(literal.swapped ? 0x24u : 0x20u);
        put(game, length_slot, string_length);
        const Ptr<Object_089AF334_header> header = built - 0xCu;
        const u32 built_length = header->f0;
        put(game, built_slot, built_length);
        u32 difference = string_length - built_length;
        const u32 shorter = word(game, built_length < string_length ? built_slot : length_slot);
        const u32 order = gt_libc_memcmp(game, string, built, shorter);
        if (order != 0u) difference = order;
        if (header != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, built - 4u, 0xFFFFFFFFu)) <= 0) {
            func_08B8542C(game, header);
        }
        return difference;
    };
    u32 first;
    u32 second;
    if (compare({0x08CA510Cu, 0x14u, 7u, 6u, false}) == 0u) {
        first = 0u;
        second = 0u;
    } else if (compare({0x08CA511Cu, 0x10u, 5u, 4u, true}) == 0u) {
        first = local_18.f0 - 1u;
        second = 0u;
    } else if (compare({0x08CA5114u, 0x0Cu, 3u, 2u, false}) == 0u) {
        first = 0u;
        second = local_1C - 1u;
    } else if (compare({0x08CA5128u, 0x08u, 1u, 0u, true}) == 0u) {
        first = local_18.f0 - 1u;
        second = local_1C - 1u;
    } else {
        first = 0u;
        second = 0u;
    }
    if (first == object->fF0 && second == object->fF4) return;
    const u32 toggled = object->fFA ^ 1u;
    object->fF0 = first;
    object->fFB = toggled;
    object->fF4 = second;
}

// Mode 1 with value 0xFFFF registers two callback sets and eight entries, returning the last registration call's result;
// other modes/values return 1 or 0xFFFF.
GT_FUNCTION(0x089D7300u, func_089D7300, Word, (Game &game, u32 mode, u32 value)) {
    if (mode != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x50u);
    func_08B2095C(game, 0x08CF5268u, 0x08C8CFE8u, 0x29u);
    func_08B2095C(game, 0x08CF5260u, 0x08C8CFD8u, 2u);
    func_0897D534(game, 0x08CF51CCu, 0x08CA70D4u, 0x089D7D98u, 0x089D7D54u);
    struct Entry {
        u32 source;
        u32 slot;
        u32 name;
        u32 label;
    };
    const Entry entries[] = {{0x08C8D16Cu, 0x38u, 0x08CF5250u, 0x08CA70ECu},
                             {0x08C8D164u, 0x30u, 0x08CF5240u, 0x08CA70FCu},
                             {0x08C8D15Cu, 0x28u, 0x08CF5230u, 0x08CA7110u},
                             {0x08C8D154u, 0x20u, 0x08CF5220u, 0x08CA7124u},
                             {0x08C8D14Cu, 0x18u, 0x08CF5210u, 0x08CA7134u},
                             {0x08C8D144u, 0x10u, 0x08CF5200u, 0x08CA7144u},
                             {0x08C8D13Cu, 0x08u, 0x08CF51F0u, 0x08CA715Cu},
                             {0x08C8D134u, 0x00u, 0x08CF51E0u, 0x08CA7164u}};
    u32 result = 0u;
    for (const Entry &entry : entries) {
        const u32 first = word(game, entry.source);
        const u32 second = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), first);
        put(game, frame.at(entry.slot + 4u), second);
        result = func_08C044A0(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

// Mode 1 with value 0xFFFF registers two callback sets and ten entries, returning the last registration call's result;
// other modes/values return 1 or 0xFFFF.
GT_FUNCTION(0x08A0D214u, func_08A0D214, Word, (Game &game, u32 mode, u32 value)) {
    if (mode != 1u) return 1u;
    if (value != 0xFFFFu) return 0xFFFFu;
    GT_FRAME(0x60u);
    func_08A92114(game, 0x08CF6044u, 0x08CA948Cu, 0x120u, 0x08A0CF94u, 0x08A0DF10u, 0x08A0CFB8u);
    func_0897D534(game, 0x08CF6034u, 0x08CA948Cu, 0x08A0E0D4u, 0x08A0E090u);
    struct Entry {
        u32 source;
        u32 slot;
        u32 name;
        u32 label;
    };
    const Entry entries[] = {{0x08C8DFE8u, 0x48u, 0x08CF60F0u, 0x08CA9494u},
                             {0x08C8DFE0u, 0x40u, 0x08CF60E0u, 0x08CA94A4u},
                             {0x08C8DFD8u, 0x38u, 0x08CF60D0u, 0x08CA94B4u},
                             {0x08C8DFD0u, 0x30u, 0x08CF60C0u, 0x08CA94C4u},
                             {0x08C8DFC8u, 0x28u, 0x08CF60B0u, 0x08CA94D8u},
                             {0x08C8DFC0u, 0x20u, 0x08CF60A0u, 0x08CA94E4u},
                             {0x08C8DFB8u, 0x18u, 0x08CF6090u, 0x08CA94F0u},
                             {0x08C8DFB0u, 0x10u, 0x08CF6080u, 0x08CA94F8u},
                             {0x08C8DFA8u, 0x08u, 0x08CF6070u, 0x08CA9504u},
                             {0x08C8DFA0u, 0x00u, 0x08CF6060u, 0x08CA9514u}};
    u32 result = 0u;
    for (const Entry &entry : entries) {
        const u32 first = word(game, entry.source);
        const u32 second = word(game, entry.source + 4u);
        put(game, frame.at(entry.slot), first);
        put(game, frame.at(entry.slot + 4u), second);
        result = func_08C14738(game, entry.name, entry.label, frame.at(entry.slot));
    }
    return result;
}

// Walks the list (two virtual dispatch modes) and forwards each item's values to the list's virtual methods; releases
// temporaries with the holder destroy call.
GT_FUNCTION(0x08A77D80u, func_08A77D80, Word, (Game &game, Ptr<Object_08A77D80> list, Ptr<Object_08A77D80_1> item_pointer)) {
    GT_FRAME(0x50u);
    const auto require = [&](u32 pointer, u32 message) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    if (call_virtual(game, list, 0x78u, {list}).v0 != 0u) {
        u32 item = item_pointer->f0;
        require(item, 0x08CB0E38u);
        const u32 count = call_virtual(game, item, 0x7Cu, {item}).v0;
        const u32 after_prepare = call_virtual(game, list, 0x80u, {list, count}).v0;
        if (count == 0u) return after_prepare;
        GT_LOCAL(u32, value, 8u);
        u32 index = 0u;
        u32 last = 0u;
        do {
            const u32 store = list->f0->f88;
            item = item_pointer->f0;
            require(item, 0x08CB0E38u);
            call_virtual(game, item, 0x84u, {address_of(value), item, index});
            call_pointer(game, store, {list, index, address_of(value)});
            ++index;
            last = gt_core_holder_destroy(game, &value);
        } while (count != index);
        return last;
    }
    if (call_virtual(game, list, 0x90u, {list}).v0 == 0u) return 0u;
    u32 item = item_pointer->f0;
    require(item, 0x08CB0E38u);
    GT_LOCAL(u32, first, 0xCu);
    GT_LOCAL(u32, second, 0x10u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, scratch, 0u);
    call_virtual(game, item, 0xA8u, {address_of(first), item});
    for (;;) {
        Ptr<Object_08A77D80_record> record = first;
        require(record, 0x08CB0E90u);
        Ptr<Object_08A77D80_member> member = record->f14;
        if (call_virtual(game, member, 8u, {member}).v0 == 0u) {
            return gt_core_holder_destroy(game, &first);
        }
        call_virtual(game, member, 0xCu, {member});
        record = first;
        require(record, 0x08CB0E90u);
        func_08A76ABC(game, address_of(second), address_of(record->f14->f4));
        const u32 store = list->f0->fA0;
        item = second;
        require(item, 0x08CB0E38u);
        call_virtual(game, item, 0x84u, {address_of(text), item, 0u});
        item = second;
        require(item, 0x08CB0E38u);
        call_virtual(game, item, 0x84u, {address_of(scratch), item, 1u});
        call_pointer(game, store, {list, address_of(text), address_of(scratch)});
        gt_core_holder_destroy(game, &scratch);
        gt_core_holder_destroy(game, &text);
        gt_core_holder_destroy(game, &second);
    }
}

} // namespace gt::game
