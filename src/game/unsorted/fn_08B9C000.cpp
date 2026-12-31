// Functions from 08B9C000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08B9C038u, Class_08CBFF08_destroy, Word, (Game &game, Ptr<Object_0887CA00> self)) {
    self->method_table = methods_08CBFF08;
    {
        GT_FRAME(0x10u);
        func_0887C8E8(game, address_of(self->block));
    }
    self->method_table = methods_08CD7118;
    return methods_08CD7118;
}

// Batch 157: more members of the guarded_zero family (tools.family_rows), verified by synthetic cases.
GT_FUNCTION(0x08B9C130u, Class_08CC0010_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757B8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757B8)) != 0u) {
        g_08D75874 = 0u;
        g_08D75870 = 0u;
        g_08D7586C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757B8));
    }
    return &g_08D7586C;
}

GT_FUNCTION(0x08B9C194u, Class_08CBFFE0_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757B8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757B8)) != 0u) {
        g_08D75874 = 0u;
        g_08D75870 = 0u;
        g_08D7586C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757B8));
    }
    return &g_08D7586C;
}

// func_XXXXXXXX (guarded_zero): see guarded_zero.
GT_FUNCTION(0x08B9C1F8u, Class_08CC02C0_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757C0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757C0)) != 0u) {
        g_08D75844 = 0u;
        g_08D75840 = 0u;
        g_08D7583C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757C0));
    }
    return &g_08D7583C;
}

GT_FUNCTION(0x08B9C25Cu, Class_08CC0290_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757C0 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757C0)) != 0u) {
        g_08D75844 = 0u;
        g_08D75840 = 0u;
        g_08D7583C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757C0));
    }
    return &g_08D7583C;
}

GT_FUNCTION(0x08B9C2C0u, Class_08CC0308_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75768 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75768)) != 0u) {
        g_08D75838 = 0u;
        g_08D75834 = 0u;
        g_08D75830 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75768));
    }
    return &g_08D75830;
}

GT_FUNCTION(0x08B9C324u, Class_08CC02D8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75768 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75768)) != 0u) {
        g_08D75838 = 0u;
        g_08D75834 = 0u;
        g_08D75830 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75768));
    }
    return &g_08D75830;
}

GT_FUNCTION(0x08B9C388u, Class_08CC05F8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75770 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75770)) != 0u) {
        g_08D7582C = 0u;
        g_08D75828 = 0u;
        g_08D75824 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75770));
    }
    return &g_08D75824;
}

GT_FUNCTION(0x08B9C3ECu, Class_08CC05C8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75770 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75770)) != 0u) {
        g_08D7582C = 0u;
        g_08D75828 = 0u;
        g_08D75824 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75770));
    }
    return &g_08D75824;
}

GT_FUNCTION(0x08B9C450u, Class_08CC07F8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75778 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75778)) != 0u) {
        g_08D75820 = 0u;
        g_08D7581C = 0u;
        g_08D75818 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75778));
    }
    return &g_08D75818;
}

GT_FUNCTION(0x08B9C4B4u, Class_08CC07C8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75778 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75778)) != 0u) {
        g_08D75820 = 0u;
        g_08D7581C = 0u;
        g_08D75818 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75778));
    }
    return &g_08D75818;
}

GT_FUNCTION(0x08B9C518u, Class_08CC0C28_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75780 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75780)) != 0u) {
        g_08D75814 = 0u;
        g_08D75810 = 0u;
        g_08D7580C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75780));
    }
    return &g_08D7580C;
}

GT_FUNCTION(0x08B9C57Cu, Class_08CC0BF8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75780 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75780)) != 0u) {
        g_08D75814 = 0u;
        g_08D75810 = 0u;
        g_08D7580C = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75780));
    }
    return &g_08D7580C;
}

GT_FUNCTION(0x08B9C5E0u, Class_08CC0EB8_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757C8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757C8)) != 0u) {
        g_08D757F0 = 0u;
        g_08D757EC = 0u;
        g_08D757E8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757C8));
    }
    return &g_08D757E8;
}

GT_FUNCTION(0x08B9C644u, Class_08CC0E88_get_static_zero_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D757C8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D757C8)) != 0u) {
        g_08D757F0 = 0u;
        g_08D757EC = 0u;
        g_08D757E8 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D757C8));
    }
    return &g_08D757E8;
}

GT_FUNCTION(0x08B9C6A8u, Class_08CC0DF8_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75790 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75790)) != 0u) {
        g_08D757FC = 0u;
        g_08D757F8 = 0u;
        g_08D757F4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75790));
    }
    return &g_08D757F4;
}

GT_FUNCTION(0x08B9C70Cu, Class_08CC0DC8_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75790 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75790)) != 0u) {
        g_08D757FC = 0u;
        g_08D757F8 = 0u;
        g_08D757F4 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75790));
    }
    return &g_08D757F4;
}

GT_FUNCTION(0x08B9C770u, Class_08CBFF58_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75798 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75798)) != 0u) {
        g_08D757E4 = 0u;
        g_08D757E0 = 0u;
        g_08D757DC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75798));
    }
    return &g_08D757DC;
}

GT_FUNCTION(0x08B9C8D4u, Class_08CBFF28_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75798 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75798)) != 0u) {
        g_08D757E4 = 0u;
        g_08D757E0 = 0u;
        g_08D757DC = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75798));
    }
    return &g_08D757DC;
}

GT_FUNCTION(0x08B9C938u, Class_08CC0D38_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75708 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75708)) != 0u) {
        g_08D75808 = 0u;
        g_08D75804 = 0u;
        g_08D75800 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75708));
    }
    return &g_08D75800;
}

GT_FUNCTION(0x08B9C99Cu, Class_08CC0D08_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75708 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75708)) != 0u) {
        g_08D75808 = 0u;
        g_08D75804 = 0u;
        g_08D75800 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75708));
    }
    return &g_08D75800;
}

GT_FUNCTION(0x08B9CA00u, Class_08CC0200_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75788 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75788)) != 0u) {
        g_08D75850 = 0u;
        g_08D7584C = 0u;
        g_08D75848 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75788));
    }
    return &g_08D75848;
}

GT_FUNCTION(0x08B9CA64u, Class_08CC01D0_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75788 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75788)) != 0u) {
        g_08D75850 = 0u;
        g_08D7584C = 0u;
        g_08D75848 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75788));
    }
    return &g_08D75848;
}

GT_FUNCTION(0x08B9CAC8u, Class_08CC0058_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75758 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75758)) != 0u) {
        g_08D75868 = 0u;
        g_08D75864 = 0u;
        g_08D75860 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75758));
    }
    return &g_08D75860;
}

GT_FUNCTION(0x08B9CB2Cu, Class_08CC0028_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75758 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75758)) != 0u) {
        g_08D75868 = 0u;
        g_08D75864 = 0u;
        g_08D75860 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75758));
    }
    return &g_08D75860;
}

GT_FUNCTION(0x08B9CB90u, Class_08CC0140_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75760 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75760)) != 0u) {
        g_08D7585C = 0u;
        g_08D75858 = 0u;
        g_08D75854 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75760));
    }
    return &g_08D75854;
}

GT_FUNCTION(0x08B9CBF4u, Class_08CC0110_get_zeroed_static_triple, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75760 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75760)) != 0u) {
        g_08D7585C = 0u;
        g_08D75858 = 0u;
        g_08D75854 = 0u;
        (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75760));
    }
    return &g_08D75854;
}

// func_XXXXXXXX (handle init): see handle_init.
GT_FUNCTION(0x08B9CC58u, construct_handle, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 a1)) {
    GT_FRAME(0x10u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_global_list_record_handle(game, self, a1, 0u);
}

// 0x08B9CC90 (a0 = the object, a1 = the string argument; v0 = 0 or the last virtual's result): 0x08B9BD68 gives the source (none: return) and 0x08B19154(list, source) fills a
// list on the frame (+0x34, its count at +0x38). For each index the object's virtual +0xC is asked (object, a slot word on the frame, the word at +8 of the list's
// element holder +0x40); an answer makes a string from the argument (0x08B9CC58, 0x08B196B8) and a second string through the holder's virtual +0xC and that object's virtual +0xC
// (0x08B18A58 / 0x08B18BF0 combine them; every temporary goes through 0x08B18A98). The list's cursor 0x08B18CEC then decides: more elements release the slot word through
// its virtual +4 (when set) and go on; none releases it the same way and ends.
GT_FUNCTION(0x08B9CC90u, process_source_list_elements, Void, (Game &game, Ptr<Object_0887CC34_1> object, u32 argument_value)) {
    GT_FRAME(0x80u);
    const u32 source = func_08B9BD68(game);
    if (source == 0u) return;
    GT_LOCAL(Object_08B18D64, list, 0x34u);
    GT_LOCAL(u32, slot, 0u);
    GT_LOCAL(Object_08B18A58, text, 0x10u);
    GT_LOCAL(Object_08B18A58, joined, 0x1Cu);
    GT_LOCAL(Object_08B18A58, piece, 4u);
    GT_LOCAL(Object_08B18A58, combined, 0x28u);
    func_08B19154(game, &list, source);
    const u32 count = list.count;
    if (static_cast<s32>(count) <= 0) return;
    const auto release_slot = [&](Ptr<Object_08B9CC90_value_release_slot> value) { call_pointer(game, value->f0->f4, {value}); };
    for (s32 index = 0;;) {
        const Ptr<Object_08B9CC90_vtable> vtable = object->method_table;
        const Ptr<Object_08B9CC90_holder> holder = list.fC;
        slot = 0u;
        const u32 holder_word = holder->f8;
        const u32 found = call_pointer(game, vtable->fC, {object, address_of(slot), holder_word}).v0;
        if (found != 0u) {
            construct_handle(game, pointer_cast<Object_08B9BD70>(&text), argument_value);
            resolve_dotted_path(game, &joined, &text, word(game, list.fC + 8u), 0u);
            release_active_handle(game, &text);
            const Ptr<Object_08B9CC90_element> element = list.fC;
            const Ptr<Object_08B9CC90_first> first = call_pointer(game, element->f0->fC, {element}).v0;
            call_pointer(game, first->f0->fC, {address_of(piece), first, address_of(slot)});
            copy_handle_and_notify(game, &combined, &piece);
            release_active_handle(game, &piece);
            invoke_if_same_object(game, pointer_cast<Object_08B18BF0>(&joined), pointer_cast<Object_08B18BF0_1>(&combined));
            release_active_handle(game, &combined);
            release_active_handle(game, &joined);
        }
        if (advance_node_cursor(game, pointer_cast<Object_08B18CEC>(&list)) == 0u) {
            const u32 value = slot;
            if (value != 0u) release_slot(value);
            return;
        }
        const u32 value = slot;
        if (value != 0u) release_slot(value);
        ++index;
        const u32 limit = list.count;
        if (index >= static_cast<s32>(limit)) return;
    }
}

// Templates of their families (the members are the batch 144 rows below).
GT_FUNCTION(0x08B9CE3Cu, Class_08CBFF28_construct_handle_from_static_data, Word, (Game &game, Ptr<Object_08B9BD70> out, u32, u32 holder)) {
    GT_FRAME(0x10u);
    const u32 found = get_data_if_static_matches(game, holder);
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    if (found != 0u) construct_global_list_record_handle(game, out, found, 0u);
    return out;
}

GT_FUNCTION(0x08B9CE9Cu, func_08B9CE9C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9CEACu, func_08B9CEAC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

// empties `self`, then hands it the place `offset` bytes past the source's fC
GT_FUNCTION(0x08B9CFC0u, Class_08CC0E60_construct_handle_at_offset, Word, (Game &game, Ptr<Object_08B9B0B4> self, Ptr<Object_08B9CFC0_1> source, u32 offset, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    {
        const u32 start = source->fC + offset;
        self->method_table = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        construct_current_thread_handle(game, pointer_cast<Object_08B9BD70>(self), start, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D000u, Class_08CC0E88_construct_handle_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9D000_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    construct_current_thread_handle(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9D054u, func_08B9D054, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_current_thread_record(game);
}

GT_FUNCTION(0x08B9D070u, func_08B9D070, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9D080u, func_08B9D080, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9D140u, func_08B9D140, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D090(game);
}

// empties `self`, then hands it the place `offset` bytes past the source's fC
GT_FUNCTION(0x08B9D1B0u, Class_08CC0EF8_construct_handle_at_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9D1B0_1> source, u32 offset, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    {
        const u32 start = source->fC + offset;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08B9D15C(game, self, start, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D280u, func_08B9D280, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D090(game);
}

GT_FUNCTION(0x08B9D29Cu, func_08B9D29C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9D2ACu, func_08B9D2AC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9D36Cu, func_08B9D36C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D2BC(game);
}

// empties `self`, then hands it the place `offset` bytes past the source's fC
GT_FUNCTION(0x08B9D3DCu, Class_08CC0DA0_construct_handle_at_offset, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9D3DC_1> source, u32 offset, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    {
        const u32 start = source->fC + offset;
        self->f0 = 0u;
        self->f4 = 0u;
        self->f8 = 0u;
        func_08B9D388(game, self, start, 0u);
        return self;
    }
}

GT_FUNCTION(0x08B9D4ACu, func_08B9D4AC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D2BC(game);
}

GT_FUNCTION(0x08B9D4C8u, func_08B9D4C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9D4D8u, func_08B9D4D8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9D598u, func_08B9D598, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D4E8(game);
}

// func_XXXXXXXX (init handle): clears the first nine bytes of a0 and calls the initialiser CALLEE.
GT_FUNCTION(0x08B9D608u, Class_08CC0C90_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9D608_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9D5B4(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9D6D8u, func_08B9D6D8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D4E8(game);
}

GT_FUNCTION(0x08B9D6F4u, func_08B9D6F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9D704u, func_08B9D704, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9D7C4u, func_08B9D7C4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D714(game);
}

GT_FUNCTION(0x08B9D91Cu, func_08B9D91C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D714(game);
}

GT_FUNCTION(0x08B9D938u, func_08B9D938, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9D948u, func_08B9D948, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9DA08u, func_08B9DA08, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D958(game);
}

// func_XXXXXXXX (init handle: clears the first nine bytes of a0 and calls the initialiser CALLEE.)
GT_FUNCTION(0x08B9DA78u, Class_08CC0750_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DA78_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9DA24(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DB48u, func_08B9DB48, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9D958(game);
}

GT_FUNCTION(0x08B9DB64u, func_08B9DB64, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9DB74u, func_08B9DB74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9DC34u, func_08B9DC34, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9DB84(game);
}

GT_FUNCTION(0x08B9DCA4u, Class_08CC0550_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DCA4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9DC50(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DD74u, func_08B9DD74, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9DB84(game);
}

GT_FUNCTION(0x08B9DD90u, func_08B9DD90, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9DDA0u, func_08B9DDA0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9DEB4u, Class_08CC0268_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9DEB4_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)construct_holding_thread_handle(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9DEF4u, Class_08CC0290_construct, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9DEF4_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    construct_holding_thread_handle(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9DF48u, func_08B9DF48, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DF64u, func_08B9DF64, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DF80u, func_08B9DF80, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DF9Cu, func_08B9DF9C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DFB8u, func_08B9DFB8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DFD4u, func_08B9DFD4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9DFF0u, func_08B9DFF0, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E00Cu, func_08B9E00C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E028u, func_08B9E028, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E044u, func_08B9E044, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E060u, func_08B9E060, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E07Cu, func_08B9E07C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E098u, func_08B9E098, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E0B4u, func_08B9E0B4, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E0D0u, func_08B9E0D0, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E0ECu, func_08B9E0EC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E108u, func_08B9E108, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E124u, func_08B9E124, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E140u, func_08B9E140, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E15Cu, func_08B9E15C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E178u, func_08B9E178, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E194u, func_08B9E194, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E1B0u, func_08B9E1B0, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E1CCu, func_08B9E1CC, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return get_holding_thread_record(game);
}

GT_FUNCTION(0x08B9E1E8u, func_08B9E1E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9E1F8u, func_08B9E1F8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9E2B8u, func_08B9E2B8, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E208(game);
}

GT_FUNCTION(0x08B9E45Cu, func_08B9E45C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9E46Cu, func_08B9E46C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9E52Cu, func_08B9E52C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E47C(game);
}

GT_FUNCTION(0x08B9E59Cu, Class_08CC01A8_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E59C_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E548(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9E66Cu, func_08B9E66C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E47C(game);
}

GT_FUNCTION(0x08B9E688u, func_08B9E688, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9E698u, func_08B9E698, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9E758u, func_08B9E758, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E6A8(game);
}

GT_FUNCTION(0x08B9E7C8u, Class_08CC00E8_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E7C8_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E774(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9E898u, func_08B9E898, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E6A8(game);
}

GT_FUNCTION(0x08B9E8B4u, func_08B9E8B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9E8C4u, func_08B9E8C4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9E9D8u, Class_08CBFFB8_construct, Word, (Game &game, Ptr<Object_08B9BD70> self, Ptr<Object_08B9E9D8_1> object, u32 base_address, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const u32 offset = object->fC;
    self->f0 = 0u;
    const u32 where = base_address + offset;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)func_08B9E984(game, self, where, 0u);
    return self;
}

GT_FUNCTION(0x08B9EA18u, Class_08CBFFE0_construct, Word, (Game &game, Ptr<Object_08B9BD70> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9EA18_object> object = static_cast<u32>(operator_new(game, 8u));
    object->f4 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    func_08B9E984(game, out, object, 0u);
    out->f8 = 1u;
    return out;
}

GT_FUNCTION(0x08B9EA6Cu, func_08B9EA6C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08B9E8D4(game);
}

GT_FUNCTION(0x08B9EA88u, func_08B9EA88, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    return methods_08CBFF88;
}

GT_FUNCTION(0x08B9EA98u, func_08B9EA98, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFF88;
    operator_delete(game, self);
}

// 0x08B9EC14 (a0 = a 16-byte source; v0 = the copy): allocates 16 bytes through 0x08B62344, writes the vtable 0x08CC0D38 and
// the source's words at +4, +8 and +0xC.
GT_FUNCTION(0x08B9EC14u, Class_08CC0D38_clone_object, Word, (Game &game, Ptr<Object_08B9C938> source)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C938> block = static_cast<u32>(operator_new(game, 0x10u));
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        block->method_table = methods_08CC0D38;
        block->f4 = second;
        block->f8 = third;
        block->fC = fourth;
        return block;
    }
}

GT_FUNCTION(0x08B9EE08u, Class_08CC0140_clone_object, Word, (Game &game, Ptr<Object_08B9CB90> value)) {
    Ptr<Object_08B9CB90> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B9CB90> self = value;
        const Ptr<Object_08B9CB90> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08B9F5A0_table>(methods_08CC0140);
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EE44u, Class_08CC0058_clone_object, Word, (Game &game, Ptr<Object_08B9CAC8> value)) {
    Ptr<Object_08B9CAC8> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B9CAC8> self = value;
        const Ptr<Object_08B9CAC8> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08B9F634_table>(methods_08CC0058);
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EEBCu, Class_08CC0010_clone_object, Word, (Game &game, Ptr<Object_08B9C130> value)) {
    Ptr<Object_08B9C130> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B9C130> self = value;
        const Ptr<Object_08B9C130> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08B9F6C8_table>(methods_08CC0010);
        if (false) put8(game, object + 4u, u8_at(game, self + 4u));
        else object->f4 = self->f4;
    }
    return result;
}

GT_FUNCTION(0x08B9EEF8u, Class_08CC0EB8_clone_object, Word, (Game &game, Ptr<Object_08B9C5E0> value)) {
    Ptr<Object_08B9C5E0> result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B9C5E0> self = value;
        const Ptr<Object_08B9C5E0> object = static_cast<u32>(operator_new(game, 8u)); result = object;
        object->method_table = pointer_cast<Object_08B9EF54_table>(methods_08CC0EB8);
        if (true) object->f4 = self->f4;
        else put(game, object + 4u, word(game, self + 4u));
    }
    return result;
}

GT_FUNCTION(0x08B9EF34u, func_08B9EF34, Word, (Game &game, Ptr<Object_08B9C5E0> self)) {
    self->method_table = pointer_cast<Object_08B9EF54_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9EF44u, func_08B9EF44, Void, (Game &game, Ptr<Object_08B9C5E0> self)) {
    self->method_table = pointer_cast<Object_08B9EF54_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Replaces the slot's holder with a new one of a byte value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9EF54u, Class_08CC0E88_replace_held_byte_value, Word, (Game &game, u32, Ptr<Object_08B9EF54_1> slot, Ptr<u8> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C5E0> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08B9EF54_table>(methods_08CC0EB8);
        object->f4 = *source;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C5E0>(previous)->method_table;
        destructor = Ptr<Object_08B9EF54_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9EFC8u, func_08B9EFC8, Word, (Game &game, Ptr<Object_08B9C6A8> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9EFD8u, func_08B9EFD8, Void, (Game &game, Ptr<Object_08B9C6A8> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F074u, func_08B9F074, Word, (Game &game, Ptr<Object_08B9C938> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F084u, func_08B9F084, Void, (Game &game, Ptr<Object_08B9C938> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F094u, Class_08CC0D08_set_boxed_three_words, Word, (Game &game, u32, Ptr<Object_08B9F094_1> slot, Ptr<Object_08B9F094_2> source)) {
    // Allocates a holder object, fills it from the source and puts it in the slot; the previous one is released.
    GT_FRAME(0x10);
    const Ptr<Object_08B9C938> object = static_cast<u32>(operator_new(game, 0x10));
    object->method_table = methods_08CC0D38;
    const u32 third = source->f8;
    const u32 first = source->f0;
    const u32 second = source->f4;
    object->fC = third;
    object->f4 = first;
    object->f8 = second;
    const Ptr<Object_08B9C938> previous = slot->f0;
    slot->f0 = object;
    if (previous != 0) {
        const u32 table = previous->method_table;
        low_word_before(game, table);
        frame.close();
        return call_table(game, table, 0x4, {previous}).v0;
    }
    return object;
}

GT_FUNCTION(0x08B9F118u, func_08B9F118, Word, (Game &game, Ptr<Object_08B9C518> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F128u, func_08B9F128, Void, (Game &game, Ptr<Object_08B9C518> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F1C4u, func_08B9F1C4, Word, (Game &game, Ptr<Object_08B9C450> self)) {
    self->method_table = pointer_cast<Object_08B9F1E4_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F1D4u, func_08B9F1D4, Void, (Game &game, Ptr<Object_08B9C450> self)) {
    self->method_table = pointer_cast<Object_08B9F1E4_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F1E4u, Class_08CC07C8_set_boxed_structure_copy, Void, (Game &game, u32, Ptr<Object_08B9F1E4_1> slot, u32 from)) {
    // Boxes a copy of the structure in a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C450> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C450> box = static_cast<u32>(operator_new(game, 0x78u));
        box->method_table = pointer_cast<Object_08B9F1E4_table>(methods_08CC07F8);
        Ptr<Object_08B9ECB4_from> to = address_of(box->f4);
        const u32 end = from + 0x70u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            to->f0 = w0;
            to->f4 = w1;
            to->f8 = w2;
            to->fC = w3;
            from += 0x10u;
            ++to;
        } while (from != end);
        const u32 last = word(game, from);
        to->f0 = last;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F1E4_table> table = old->method_table;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F28Cu, func_08B9F28C, Word, (Game &game, Ptr<Object_08B9C388> self)) {
    self->method_table = pointer_cast<Object_08B9F2AC_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F29Cu, func_08B9F29C, Void, (Game &game, Ptr<Object_08B9C388> self)) {
    self->method_table = pointer_cast<Object_08B9F2AC_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F2ACu, Class_08CC05C8_set_boxed_seven_words, Void, (Game &game, u32, Ptr<Object_08B9F2AC_1> slot, Ptr<Object_08B9F2AC_2> source)) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C388> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C388> box = static_cast<u32>(operator_new(game, 0x20u));
        box->method_table = pointer_cast<Object_08B9F2AC_table>(methods_08CC05F8);
        const u32 w0 = source->f0;
        const u32 w1 = source->f4;
        const u32 w6 = source->f18;
        const u32 w2 = source->f8;
        const u32 w3 = source->fC;
        const u32 w4 = source->f10;
        const u32 w5 = source->f14;
        box->f4[1u] = w1;
        box->f4[0u] = w0;
        box->f4[2u] = w2;
        box->f4[3u] = w3;
        box->f4[4u] = w4;
        box->f4[5u] = w5;
        box->f1C = w6;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F2AC_table> table = old->method_table;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F350u, func_08B9F350, Word, (Game &game, Ptr<Object_08B9C2C0> self)) {
    self->method_table = pointer_cast<Object_08B9F370_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F360u, func_08B9F360, Void, (Game &game, Ptr<Object_08B9C2C0> self)) {
    self->method_table = pointer_cast<Object_08B9F370_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Class_08CC05C8_set_boxed_seven_words with other constants:
GT_FUNCTION(0x08B9F370u, Class_08CC02D8_set_boxed_seven_words, Void, (Game &game, u32, Ptr<Object_08B9F370_1> slot, Ptr<Object_08B9F370_2> source)) {
    // Boxes the seven words of a2 and swaps the box into the slot at a1, deleting the old one.
    Ptr<Object_08B9C2C0> old = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C2C0> box = static_cast<u32>(operator_new(game, 0x20u));
        box->method_table = pointer_cast<Object_08B9F370_table>(methods_08CC0308);
        const u32 w0 = source->f0;
        const u32 w1 = source->f4;
        const u32 w6 = source->f18;
        const u32 w2 = source->f8;
        const u32 w3 = source->fC;
        const u32 w4 = source->f10;
        const u32 w5 = source->f14;
        box->f8 = w1;
        box->f4 = w0;
        box->fC = w2;
        box->f10 = w3;
        box->f14 = w4;
        box->f18 = w5;
        box->f1C = w6;
        old = slot->f0;
        slot->f0 = box;
    }
    if (old != 0u) {
        const Ptr<Object_08B9F370_table> table = old->method_table;
        call_address(game, table->f4, {old});
    }
}

GT_FUNCTION(0x08B9F414u, func_08B9F414, Word, (Game &game, Ptr<Object_08B9C1F8> self)) {
    self->method_table = pointer_cast<Object_08B9F434_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F424u, func_08B9F424, Void, (Game &game, Ptr<Object_08B9C1F8> self)) {
    self->method_table = pointer_cast<Object_08B9F434_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Replaces the slot's holder with a new one of a float value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9F434u, Class_08CC0290_set_boxed_float, Word, (Game &game, u32, Ptr<Object_08B9F434_1> slot, Ptr<Object_08B9F434_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C1F8> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08B9F434_table>(methods_08CC02C0);
        const u32 bits = source->f0;
        object->bits = bits;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C1F8>(previous)->method_table;
        destructor = Ptr<Object_08B9F434_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F4A8u, func_08B9F4A8, Word, (Game &game, Ptr<Object_08B9CA00> self)) {
    self->method_table = methods_08CBFF70;
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F4B8u, func_08B9F4B8, Void, (Game &game, Ptr<Object_08B9CA00> self)) {
    self->method_table = methods_08CBFF70;
    operator_delete(game, self);
}

// Class_08CC43B8_replace_with_copy with other constants:
GT_FUNCTION(0x08B9F4C8u, Class_08CC01D0_set_boxed_large_structure, Word, (Game &game, u32, Ptr<Object_08B9F4C8_1> holder_address, Ptr<Object_08B9F4C8_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9CA00> object = static_cast<u32>(operator_new(game, 0x3F0u));
    object->method_table = methods_08CC0200;
    Ptr<Object_08B9EB88_from> at = address_of(object->f4);
    const Ptr<Object_08B9F4C8_end> end = address_of(source->f3E0);
    for (u32 from = source; from != end; from += 0x10u, ++at) {
        for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, at + offset, word(game, from + offset));
    }
    at->f0 = end->f0;
    at->f4 = end->f4;
    at->f8 = end->f8;
    const Ptr<Object_08B9CA00> previous = holder_address->f0;
    holder_address->f0 = object;
    if (previous == 0u) {
        low_word_before(game, end->f8); return end->f8;
    }
    frame.close();
    return call_slot(game, previous, 4u, {previous}).v0;
}

GT_FUNCTION(0x08B9F580u, func_08B9F580, Word, (Game &game, Ptr<Object_08B9CB90> self)) {
    self->method_table = pointer_cast<Object_08B9F5A0_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F590u, func_08B9F590, Void, (Game &game, Ptr<Object_08B9CB90> self)) {
    self->method_table = pointer_cast<Object_08B9F5A0_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Replaces the slot's holder with a new one of a word value; the old one is deleted through its vtable.
GT_FUNCTION(0x08B9F5A0u, Class_08CC0110_set_boxed_word, Word, (Game &game, u32, Ptr<Object_08B9F5A0_1> slot, Ptr<Object_08B9F5A0_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9CB90> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08B9F5A0_table>(methods_08CC0140);
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9CB90>(previous)->method_table;
        destructor = Ptr<Object_08B9F5A0_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F614u, func_08B9F614, Word, (Game &game, Ptr<Object_08B9CAC8> self)) {
    self->method_table = pointer_cast<Object_08B9F634_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F624u, func_08B9F624, Void, (Game &game, Ptr<Object_08B9CAC8> self)) {
    self->method_table = pointer_cast<Object_08B9F634_table>(methods_08CBFF70);
    operator_delete(game, self);
}

// Class_08CC0110_set_boxed_word with other constants:
GT_FUNCTION(0x08B9F634u, Class_08CC0028_set_boxed_word, Word, (Game &game, u32, Ptr<Object_08B9F634_1> slot, Ptr<Object_08B9F634_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9CAC8> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08B9F634_table>(methods_08CC0058);
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9CAC8>(previous)->method_table;
        destructor = Ptr<Object_08B9F634_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F6A8u, func_08B9F6A8, Word, (Game &game, Ptr<Object_08B9C130> self)) {
    self->method_table = pointer_cast<Object_08B9F6C8_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F6B8u, func_08B9F6B8, Void, (Game &game, Ptr<Object_08B9C130> self)) {
    self->method_table = pointer_cast<Object_08B9F6C8_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F6C8u, Class_08CBFFE0_set_boxed_word, Word, (Game &game, u32, Ptr<Object_08B9F6C8_1> slot, Ptr<Object_08B9F6C8_2> source)) {
    u32 previous;
    u32 table;
    u32 destructor;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B9C130> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08B9F6C8_table>(methods_08CC0010);
        object->f4 = source->f0;
        previous = slot->f0;
        slot->f0 = object;
        if (previous == 0u) return object;
        table = Ptr<Object_08B9C130>(previous)->method_table;
        destructor = Ptr<Object_08B9F6C8_table>(table)->f4;
    }
    low_word_before(game, table);
    return call_address(game, destructor, {previous}).v0;
}

GT_FUNCTION(0x08B9F73Cu, func_08B9F73C, Word, (Game &game, Ptr<Object_08B9C770> self)) {
    self->method_table = pointer_cast<Object_08B9C078_table>(methods_08CBFF70);
    return methods_08CBFF70;
}

GT_FUNCTION(0x08B9F74Cu, func_08B9F74C, Void, (Game &game, Ptr<Object_08B9C770> self)) {
    self->method_table = pointer_cast<Object_08B9C078_table>(methods_08CBFF70);
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F75Cu, func_08B9F75C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F76Cu, func_08B9F76C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F77Cu, func_08B9F77C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F78Cu, func_08B9F78C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F79Cu, func_08B9F79C, Word, (Game &game, Ptr<Object_08B9B0B4> self)) {
    self->method_table = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F7ACu, func_08B9F7AC, Void, (Game &game, Ptr<Object_08B9B0B4> self)) {
    self->method_table = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F7BCu, func_08B9F7BC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F7CCu, func_08B9F7CC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F7DCu, func_08B9F7DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F7ECu, func_08B9F7EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F7FCu, func_08B9F7FC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F80Cu, func_08B9F80C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F81Cu, func_08B9F81C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F82Cu, func_08B9F82C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F83Cu, func_08B9F83C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F84Cu, func_08B9F84C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F85Cu, func_08B9F85C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F86Cu, func_08B9F86C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F87Cu, func_08B9F87C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F88Cu, func_08B9F88C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F89Cu, func_08B9F89C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F8ACu, func_08B9F8AC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F8BCu, func_08B9F8BC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F8CCu, func_08B9F8CC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F8DCu, func_08B9F8DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9F8ECu, func_08B9F8EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F8FCu, func_08B9F8FC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F90Cu, func_08B9F90C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

// Guarded static object, constructor with a size of 12 (35 instructions; batch 76's "no size" shape with the constructor's third argument 0xC):
// `static T x(source, 0xC);` inside a function. If the guard byte is 0 and cxa_guard_acquire(guard) lets this caller build it, object != 0: constructor(object,
// source, 0xC), object[0] = vtable (stored before the next call runs), registrar() (the accessor of another function-local static; it reads no argument);
// then the tail call cxa_guard_release(guard).
// v0 is hi(guard) when the guard byte is already set, 0 when the acquire fails, else whatever the release leaves.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): cxa_guard_acquire answering 0 (the beqz lands on the epilogue with v0 = 0; its delay slot
// only sets v1 = the object's address).
GT_FUNCTION(0x08B9F960u, init_static_object_once_3, Void, (Game &game)) {
    constexpr Ptr<s8> guard = table_static_object_init_guard;
    constexpr Ptr<Object_08B9B0B4> object = &g_08D75B8C;
    {
        GT_FRAME(0x10u);
        if (*guard != 0) {
            return;
        }
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) {
            return;
        }
        Class_08CC0ED0_construct(game, object, text_08CA016C, 0xCu);
        object->method_table = methods_08CC0E60;
        init_registrar_static_entry(game);
    }
    cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
}

GT_FUNCTION(0x08B9F9ECu, func_08B9F9EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9F9FCu, func_08B9F9FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9FADCu, func_08B9FADC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9FAECu, func_08B9FAEC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9FBCCu, func_08B9FBCC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9FBDCu, func_08B9FBDC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9FD44u, Class_08CC0DC8_construct, Word, (Game &game, Ptr<Object_08B9BD70> handle)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9FD44_node> node = static_cast<u32>(operator_new(game, 0x14u));
    func_08B9FC30(game);
    node->f8 = 0u;
    node->f4 = 0u;
    node->f0 = 0u;
    func_08B9FB40(game);
    init_static_object_once_3(game);
    node->fC = 1u;
    node->f0 = 0u;
    node->f4 = 0u;
    node->f8 = 0u;
    node->f10 = 0u;
    handle->f0 = 0u;
    handle->f4 = 0u;
    handle->f8 = 0u;
    func_08B9D15C(game, handle, node, 0u);
    handle->f8 = 1u;
    return handle;
}

GT_FUNCTION(0x08B9FDE0u, func_08B9FDE0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9FDF0u, func_08B9FDF0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9FF4Cu, func_08B9FF4C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9FF5Cu, func_08B9FF5C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08B9FFB0u, func_08B9FFB0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    return methods_08CC00C0;
}

GT_FUNCTION(0x08B9FFC0u, func_08B9FFC0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC00C0;
    operator_delete(game, self);
}

} // namespace gt::game
