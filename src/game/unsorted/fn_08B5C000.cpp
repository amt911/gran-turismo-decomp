// Functions from 08B5C000 on, in address order.
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

// 0x08B5C018 (a0 = first, a1 = other, a2 = last): splices the (a0, a2) chain into the list next to a1 (the +0/+4 links),
// doing nothing when the chain is empty. v0 = the other node's next link on the splice path.
GT_FUNCTION(0x08B5C018u, splice_list_range, Void, (Game &game, Ptr<Object_089613A8> first, Ptr<Object_089613A8> other, Ptr<Object_089613A8> last)) {
    if (first == last) return;
    const Ptr<Object_089613A8> last_next = last->prev;
    const Ptr<Object_089613A8> other_next = other->prev;
    const Ptr<Object_089613A8> first_next = first->prev;
    first->prev = last_next;
    const Ptr<Object_089613A8> other_link = other->prev;  // read again: the store above can change it
    last_next->next = pointer_cast<Object_0897F6A4_first>(first);
    last->prev = other_link;
    other_next->next = pointer_cast<Object_0897F6A4_first>(last);
    other->prev = first_next;
    first_next->next = pointer_cast<Object_0897F6A4_first>(other);
}

// ListNode_hook(node, pos): links `node` into a circular doubly linked list before `pos` (next at +0, previous at +4).
GT_FUNCTION(0x08B5C078u, ListNode_hook, Word, (Game &game, Ptr<Object_089613A8> node, Ptr<Object_089613A8> pos)) {
    const Ptr<Object_089613A8> previous = pos->prev;
    node->next = pointer_cast<Object_0897F6A4_first>(pos);
    node->prev = previous;
    const Ptr<Object_089613A8> before = pos->prev;
    pos->prev = node;
    before->next = pointer_cast<Object_0897F6A4_first>(node);
    return before;
}

// func_08B5C094(node): unlinks `node` from such a list.
GT_FUNCTION(0x08B5C094u, func_08B5C094, Void, (Game &game, Ptr<Object_08B5C094> node)) {
    const Ptr<Object_08B5C094_previous> previous = node->f4;
    const Ptr<Object_08B5C094_next> next = node->next;
    next->f4 = previous;
    previous->next = next;
}

// Swaps the contents of two circular doubly linked lists given their sentinel nodes.
GT_FUNCTION(0x08B5C0A8u, swap_lists, Void, (Game &game, Ptr<Object_08B5C0A8> first, Ptr<Object_08B5C0A8> second)) {
    const Ptr<Object_08B5C0A8> first_next = first->next;
    if (first == first_next) {
        const Ptr<Object_08B5C0A8> next = second->next;
        if (second == next) return;
        const Ptr<Object_08B5C0A8> previous = second->previous;
        first->next = next;
        first->previous = previous;
        previous->next = first;
        next->previous = first;
        second->next = second;
        second->previous = second;
        return;
    }
    const Ptr<Object_08B5C0A8> second_next = second->next;
    if (second == second_next) {
        const Ptr<Object_08B5C0A8> previous = first->previous;
        second->next = first_next;
        second->previous = previous;
        previous->next = second;
        first_next->previous = second;
        first->next = first;
        first->previous = first;
        return;
    }
    first->next = second_next;
    second->next = first_next;
    const Ptr<Object_08B5C0A8> first_previous = first->previous;
    const Ptr<Object_08B5C0A8> second_previous = second->previous;
    first->previous = second_previous;
    second->previous = first_previous;
    const Ptr<Object_08B5C0A8> head = first->next;
    const Ptr<Object_08B5C0A8> tail = first->previous;
    head->previous = first;
    tail->next = first;
    const Ptr<Object_08B5C0A8> other_head = second->next;
    const Ptr<Object_08B5C0A8> other_tail = second->previous;
    other_head->previous = second;
    other_tail->next = second;
}

GT_FUNCTION(0x08B5C144u, func_08B5C144, Void, (Game &game, Ptr<Object_08B5C144> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08B5C14Cu, func_08B5C14C, Void, (Game &game, Ptr<Object_08B5C14C> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x08B5C154u, check_category, Word, (Game &game, u32 category)) {
    constexpr u32 kCategoryMask = 0x3Fu;
    constexpr u32 kBadCategoryText = text_08CB5778;
    GT_FRAME(0x10u);
    if (category == 0u) return category;
    if ((category & ~kCategoryMask) != 0u) {
        // A bit outside the six category bits: the throw.
        throw_runtime_error(game, kBadCategoryText);
        return 0u;  // never reached
    }
    // The low-bit mask check passes for 1..63 (and 0 above): the category is returned as given.
    return category;
}

// get_or_init_global_word() -> the word at 0x08D6E118, after func_08B5C218() has run when it was 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word nonzero (returns it at once; the routes always find it 0 and take the init call, so the early return is checked against the asm only).
GT_FUNCTION(0x08B5C230u, get_or_init_global_word, Word, (Game &game)) {
    constexpr u32 kLazyWord = &g_lazy_word;
    const u32 result = word(game, kLazyWord);
    if (result != 0u) return result;
    {
        GT_FRAME(0x10u);
        (void)func_08B5C218(game);
    }
    return word(game, kLazyWord);
}

// func_08B5C274() -> 0x08C95D4C.
GT_FUNCTION(0x08B5C274u, func_08B5C274, Word, (Game &)) {
    return data_08C95D4C;
}

// 0x08B5C280: stores the vtable 0x08CDAE78 at *this; v0 = it.
GT_FUNCTION(0x08B5C280u, func_08B5C280, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAE78;
    return methods_08CDAE78;
}

GT_FUNCTION(0x08B5C290u, Facet_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAE78;
    return methods_08CDAE78;
}

GT_FUNCTION(0x08B5C2A0u, Facet_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CDAE78;
    operator_delete(game, self);
}

// LocaleId_index_of(p) -> *p - 1, after *p = exchange_and_add(0x08D6E110, 1) + 1 when *p is 0 (an id taken from a counter on first use).
GT_FUNCTION(0x08B5C2B0u, LocaleId_index_of, Word, (Game &game, Ptr<Object_08B5C2B0> p)) {
    u32 id = p->locale_id;
    if (id == 0u) {
        GT_FRAME(0x10u);
        id = exchange_and_add(game, &g_locale_id_counter, 1u) + 1u;
        p->locale_id = id;
    }
    return id - 1u;
}

// Releases the two owner tables and their entries, then the six member slots, and hands the remaining member block on.
GT_FUNCTION(0x08B5CA20u, release_tables_and_strings, Void, (Game &game, Ptr<Object_08B5CA20> self)) {
    GT_FRAME(0x10u);
    const OnException nothing_leaves([&] { func_08B6459C(game); });
    const auto release_entries = [&](u32 table_offset) {
        u32 index = 0u;
        while (index < self->table_count) {
            const Ptr<Object_08B5CA20_entry> entry = word(game, word(game, self + table_offset) + (index << 2));
            if (entry != 0u) {
                if (exchange_and_add(game, address_of(entry->reference_count), 0xFFFFFFFFu) == 1u) {
                    catching(game, [&] {
                        call_virtual(game, entry, 4u, {entry});
                    }, [&](u32 exception) {
                        begin_catch(game, exception);
                        end_catch(game);
                    });
                }
            }
            ++index;
        }
        return index;
    };
    u32 table = self->f4;
    if (table != 0u) {
        if (self->table_count == 0u) {
            operator_delete_array(game, table);
        } else {
            (void)release_entries(4u);
            table = self->f4;
            if (table != 0u) operator_delete_array(game, table);
        }
    }
    table = self->second_table;
    if (table != 0u) {
        if (self->table_count == 0u) {
            operator_delete_array(game, table);
        } else {
            (void)release_entries(0xCu);
            table = self->second_table;
            if (table != 0u) operator_delete_array(game, table);
        }
    }
    u32 members = self->member_count;
    if (members == 0u) return;
    u32 offset = 0u;
    do {
        const u32 item = word(game, members + offset);
        offset += 4u;
        if (item != 0u) {
            operator_delete_array(game, item);
            members = self->member_count;
        }
    } while (offset != 0x18u);
    if (members == 0u) return;
    frame.close();
    operator_delete_array(game, members);
}

// Fills the registry object's two 14-entry tables, builds and registers the static objects, then looks up four names and
// stores their objects in the table at +0xC. Arguments: self = registry object, first = its first word.
void zero_words(Game &game, u32 base, u32 from, u32 to) {
    for (u32 offset = from; offset <= to; offset += 4u) put(game, base + offset, 0u);
}

GT_FUNCTION(0x08B5D788u, construct_global_locale_object, Word, (Game &game, Ptr<Object_08B5D3DC> self, u32 first)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B5D788_result> table_b = &g_first_table;
    const Ptr<Object_08B5D3DC_first> table_a = &g_second_table;
    self->f0 = first;
    self->facet_count = 14u;
    self->f10 = 0u;
    self->first_table = table_a;
    self->second_table = table_b;
    for (u32 index = 0; index < 14u; ++index) {
        table_b[index].f0 = 0u;
        table_a[index].previous = 0u;
    }
    self->f10 = pointer_cast<Object_08B5E2CC_table_object>(&g_table_object);
    const Ptr<Object_08B5D788_defaults> defaults = func_08B5C274(game);
    g_table_object = &g_table_text;
    g_table_text->f0 = defaults->f0;
    g_locale_default_f1 = defaults->f1;
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) put(game, self->f10 + offset, 0u);

    Ctype_construct(game, &g_stream_ctype_facet, 0u, 0u, 1u);
    install_facet(game, self, &g_locale_facet_2, pointer_cast<Object_08B5D3DC_2>(&g_stream_ctype_facet));
    Codecvt_construct_4(game, &g_flag_codecvt_facet, 1u);
    install_facet(game, self, &g_locale_facet_1, pointer_cast<Object_08B5D3DC_2>(&g_flag_codecvt_facet));

    const Ptr<Object_08C595BC> slot_a = &g_word_locale_payload;
    const Ptr<Object_08B60F40> slot_b = &g_word_object;
    slot_a->method_table = methods_08CDBAD8;
    slot_b->f4 = 1u;
    slot_b->inner = slot_a;
    slot_a->f4 = 1u;
    slot_a->f8 = 0u;
    slot_a->fC = 0u;
    slot_a->f10 = 0u;
    zero_words(game, slot_a, 0x14u, 0x20u);
    slot_a->f24 = 0u;
    slot_a->f25 = 0u;
    slot_a->owns_buffers = 0u;
    slot_b->method_table = methods_08CDB798;
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(slot_b));
    install_facet(game, self, &g_number_format_facet, pointer_cast<Object_08B5D3DC_2>(slot_b));

    g_08D72408 = 1u;
    g_plain_a_facet->method_table = methods_08CDB958;
    install_facet(game, self, &g_locale_facet_plain_a, pointer_cast<Object_08B5D3DC_2>(&g_plain_a_facet));
    g_08D72400 = 1u;
    g_plain_b_facet->method_table = methods_08CDB998;
    install_facet(game, self, &g_locale_facet_plain_b, pointer_cast<Object_08B5D3DC_2>(&g_plain_b_facet));

    const Ptr<Object_08C5A97C> entry_c = &g_08D72418;
    entry_c->f4 = 1u;
    entry_c->method_table = methods_08CDB7C0;
    const u32 made = get_or_init_global_word(game);
    entry_c->f8 = made;
    install_facet(game, self, &g_locale_facet_entry_c, pointer_cast<Object_08B5D3DC_2>(entry_c));

    const u32 bases[2] = {&g_byte_locale_payload, &g_second_locale_payload};
    const u32 holders[2] = {&g_byte_object, &g_second_object};
    const u32 base_types[2] = {methods_08CDBAB8, methods_08CDBAC8};
    const u32 holder_types[2] = {methods_08CDB838, methods_08CDB800};
    const u32 names[2] = {&g_money_parse_facet, &g_money_format_facet};
    for (int which = 0; which < 2; ++which) {
        const Ptr<Object_08C58EBC> base = bases[which];
        const Ptr<Object_08B60910> holder = holders[which];
        base->method_table = base_types[which];
        holder->f4 = 1u;
        holder->money_punctuation = base;
        base->f4 = 1u;
        base->f8 = 0u;
        base->fC = 0u;
        base->f10 = 0u;
        base->f11 = 0u;
        base->f12 = 0u;
        zero_words(game, base, 0x14u, 0x34u);
        base->f43 = 0u;
        holder->method_table = holder_types[which];
        if (which == 0) initialize_money_punctuation(game, holder);
        else initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(holder));
        install_facet(game, self, names[which], pointer_cast<Object_08B5D3DC_2>(holder));
    }

    g_08D723D4 = 1u;
    g_plain_c_facet->method_table = methods_08CDB900;
    install_facet(game, self, &g_locale_facet_plain_c, pointer_cast<Object_08B5D3DC_2>(&g_plain_c_facet));
    g_08D723CC = 1u;
    g_plain_d_facet->method_table = methods_08CDB918;
    install_facet(game, self, &g_locale_facet_plain_d, pointer_cast<Object_08B5D3DC_2>(&g_plain_d_facet));

    const Ptr<Object_08C5A260> big = &g_wide_locale_object;
    big->f4 = 1u;
    big->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    zero_words(game, big, 0x8u, 0xC0u);
    big->fC4 = 0u;
    Timepunct_construct_4(game, &g_wide_timepunct_facet, big, 1u);
    install_facet(game, self, &g_time_format_facet, pointer_cast<Object_08B5D3DC_2>(&g_wide_timepunct_facet));

    g_08D723B0 = 1u;
    g_plain_e_facet->method_table = methods_08CDB9F8;
    install_facet(game, self, &g_locale_facet_plain_e, pointer_cast<Object_08B5D3DC_2>(&g_plain_e_facet));
    g_08D723A8 = 1u;
    g_plain_f_facet->method_table = methods_08CDB9C8;
    install_facet(game, self, &g_locale_facet_plain_f, pointer_cast<Object_08B5D3DC_2>(&g_plain_f_facet));
    Messages_construct_2(game, &g_locale_messages, 1u);
    install_facet(game, self, &g_locale_facet_last_object, pointer_cast<Object_08B5D3DC_2>(&g_locale_messages));

    const struct { u32 name; u32 object; } registered[4] = {
        {&g_number_format_facet, &g_word_locale_payload}, {&g_money_parse_facet, &g_byte_locale_payload}, {&g_money_format_facet, &g_second_locale_payload}, {&g_time_format_facet, &g_wide_locale_object},
    };
    Ptr<Object_08B5D788_result> last = 0u;
    for (const auto &entry : registered) {
        const Ptr<Object_08B5D788_result> table = self->second_table;
        const u32 index = LocaleId_index_of(game, entry.name);
        last = (index << 2) + table;
        last->f0 = entry.object;
    }
    return last;
}

// 0x08B5E2CC (this = a0, value = a value stored at this + 0): fills a registry descriptor and installs the fourteen table
// entries it points at. this + 0 is the value, +4 / +0xC are the two 14-word tables, +8 is the count 14 and +0x10 the second
// table object (0x08D726C0) whose 1 fixed word and 5 zero words are filled here. Each table object below is a
// {vtable, flag = 1, one-word payload} triple whose payload gets its own initialiser (0x08B64CD0, 0x08B647C0, 0x08B60DB8,
// 0x08B60910, 0x08B60C98, 0x08C5E298, 0x08C5DC90) and is then registered by 0x08B5D3DC(this, key, object); every object is
// re-initialised here on each call, the flag word included (a stale flag made the register step count up). v0 = the address
// of the last table slot written (0x08D72644 + 4 * the last key's index), v1 = 0x08D721DC.
GT_FUNCTION(0x08B5E2CCu, construct_locale_registry_descriptor, Word, (Game &game, Ptr<Object_08B5D3DC> self, u32 value)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B5D788_result> first_table = &g_first_table;
    const Ptr<Object_08B5D3DC_first> second_table = &g_second_table;
    const Ptr<Object_08B5E2CC_table_object> table_object = pointer_cast<Object_08B5E2CC_table_object>(&g_table_object);
    const Ptr<Object_08B5E2CC_table_text> table_text = &g_table_text;
    const Ptr<Object_08B64CD0> stream = &g_stream_ctype_facet;
    const Ptr<Object_08B646D8> flag_object = &g_flag_codecvt_facet;

    self->f0 = value;
    self->facet_count = 0xEu;
    self->f10 = 0u;
    self->first_table = second_table;
    self->second_table = first_table;
    for (u32 i = 0u; i != 0xEu; ++i) {
        first_table[i].f0 = 0u;
        second_table[i].previous = 0u;
    }

    // The second table object: its vtable word, then the helper's constant moved into the byte pair and five words cleared.
    self->f10 = table_object;
    table_object->table_text = table_text;
    const Ptr<Object_08B5E2CC_text> text = func_08B5C274(game);
    table_text->f0 = text->f0;
    table_text->f1 = text->f1;
    for (u32 offset = 4u; offset != 0x18u; offset += 4u) put(game, table_object + offset, 0u);

    // The stream-like object at 0x08D72424 (value = a2 = 0, a3 = 1).
    Ctype_construct(game, stream, 0u, 0u, 1u);
    install_facet(game, self, &g_locale_facet_2, pointer_cast<Object_08B5D3DC_2>(stream));
    // A flag-only object at 0x08D723F0 (value = 1).
    Codecvt_construct_4(game, flag_object, 1u);
    install_facet(game, self, &g_locale_facet_1, pointer_cast<Object_08B5D3DC_2>(flag_object));

    // 0x08D7240C: vtable 0x08CDB798, one-word payload at 0x08D7232C (vtable 0x08CDBAD8, flag 1, the rest cleared to +0x64).
    const Ptr<Object_08C595BC> word_payload = &g_word_locale_payload;
    const Ptr<Object_08B60F40> word_object = &g_word_object;
    word_payload->method_table = methods_08CDBAD8;
    word_object->f4 = 1u;
    word_object->inner = word_payload;
    word_payload->f4 = 1u;
    word_payload->f8 = 0u;
    word_payload->fC = 0u;
    word_payload->f10 = 0u;
    word_payload->f14 = 0u;
    word_payload->f18 = 0u;
    word_payload->f1C = 0u;
    word_payload->f20 = 0u;
    word_payload->f24 = 0u;
    word_payload->f25 = 0u;
    word_payload->owns_buffers = 0u;
    word_object->method_table = methods_08CDB798;
    initialize_number_punctuation(game, pointer_cast<Object_08B60DB8>(word_object));
    install_facet(game, self, &g_number_format_facet, pointer_cast<Object_08B5D3DC_2>(word_object));

    // Two more {vtable, flag = 1} objects.
    const Ptr<Object_08C59B3C> plain_a = &g_plain_a_facet;
    plain_a->f4 = 1u;
    plain_a->method_table = methods_08CDB958;
    install_facet(game, self, &g_locale_facet_plain_a, pointer_cast<Object_08B5D3DC_2>(plain_a));
    const Ptr<Object_08C59E90> plain_b = &g_plain_b_facet;
    plain_b->f4 = 1u;
    plain_b->method_table = methods_08CDB998;
    install_facet(game, self, &g_locale_facet_plain_b, pointer_cast<Object_08B5D3DC_2>(plain_b));

    // 0x08D72418: {vtable 0x08CDB7C0, flag 1, the shared word 0x08B5C230()}.
    const Ptr<Object_08C5A97C> shared_object = &g_08D72418;
    shared_object->f4 = 1u;
    shared_object->method_table = methods_08CDB7C0;
    shared_object->f8 = get_or_init_global_word(game);
    install_facet(game, self, &g_locale_facet_entry_c, pointer_cast<Object_08B5D3DC_2>(shared_object));

    // 0x08D723D8: vtable 0x08CDB838, one-word payload at 0x08D722A4 (vtable 0x08CDBAB8, flag 1, bytes +0x10..+0x12 and
    // +0x43 and words +8..+0x34 cleared).
    const Ptr<Object_08C58EBC> byte_payload = &g_byte_locale_payload;
    const Ptr<Object_08B60910> byte_object = &g_byte_object;
    byte_payload->method_table = methods_08CDBAB8;
    byte_object->f4 = 1u;
    byte_object->money_punctuation = byte_payload;
    byte_payload->f4 = 1u;
    byte_payload->f8 = 0u;
    byte_payload->fC = 0u;
    byte_payload->f10 = 0u;
    byte_payload->f11 = 0u;
    byte_payload->f12 = 0u;
    byte_payload->f14 = 0u;
    byte_payload->f18 = 0u;
    byte_payload->f1C = 0u;
    byte_payload->f20 = 0u;
    byte_payload->f24 = 0u;
    byte_payload->f28 = 0u;
    byte_payload->f2C = 0u;
    byte_payload->f30 = 0u;
    byte_payload->f34 = 0u;
    byte_payload->f43 = 0u;
    byte_object->method_table = methods_08CDB838;
    initialize_money_punctuation(game, byte_object);
    install_facet(game, self, &g_money_parse_facet, pointer_cast<Object_08B5D3DC_2>(byte_object));

    // 0x08D723E4: the same shape with 0x08CDB800 / 0x08D722E8 (vtable 0x08CDBAC8).
    const Ptr<Object_08C5905C> second_payload = &g_second_locale_payload;
    const Ptr<Object_08B60A94> second_object = &g_second_object;
    second_payload->method_table = methods_08CDBAC8;
    second_object->f4 = 1u;
    second_object->inner = second_payload;
    second_payload->f4 = 1u;
    second_payload->f8 = 0u;
    second_payload->fC = 0u;
    second_payload->f10 = 0u;
    second_payload->f11 = 0u;
    second_payload->f12 = 0u;
    second_payload->f14 = 0u;
    second_payload->f18 = 0u;
    second_payload->f1C = 0u;
    second_payload->f20 = 0u;
    second_payload->f24 = 0u;
    second_payload->f28 = 0u;
    second_payload->f2C = 0u;
    second_payload->f30 = 0u;
    second_payload->f34 = 0u;
    second_payload->f43 = 0u;
    second_object->method_table = methods_08CDB800;
    initialize_international_money_punctuation(game, pointer_cast<Object_08B60C98>(second_object));
    install_facet(game, self, &g_money_format_facet, pointer_cast<Object_08B5D3DC_2>(second_object));

    // Two more {vtable, flag = 1} objects.
    const Ptr<Object_08C592D4> plain_c = &g_plain_c_facet;
    plain_c->f4 = 1u;
    plain_c->method_table = methods_08CDB900;
    install_facet(game, self, &g_locale_facet_plain_c, pointer_cast<Object_08B5D3DC_2>(plain_c));
    const Ptr<Object_08C593D8> plain_d = &g_plain_d_facet;
    plain_d->f4 = 1u;
    plain_d->method_table = methods_08CDB918;
    install_facet(game, self, &g_locale_facet_plain_d, pointer_cast<Object_08B5D3DC_2>(plain_d));

    // 0x08D721DC: {vtable 0x08CDB7E0, flag 1, zeros to +0xC0, a zero byte at +0xC4}, then 0x08C5DC90(0x08D723B4, it, 1).
    const Ptr<Object_08C5A260> wide_object = &g_wide_locale_object;
    const Ptr<Object_08B610C0> wide_payload = &g_wide_timepunct_facet;
    wide_object->f4 = 1u;
    wide_object->method_table = pointer_cast<Object_08C5A260_0>(methods_08CDB7E0);
    for (u32 offset = 8u; offset != 0xC4u; offset += 4u) put(game, wide_object + offset, 0u);
    wide_object->fC4 = 0u;
    Timepunct_construct_4(game, wide_payload, wide_object, 1u);
    install_facet(game, self, &g_time_format_facet, pointer_cast<Object_08B5D3DC_2>(wide_payload));

    // Two more {vtable, flag = 1} objects (their vtable and flag word are written here too) and the 0x08C5E298 one.
    const Ptr<Object_08C5A530> plain_e = &g_plain_e_facet;
    plain_e->f4 = 1u;
    plain_e->method_table = methods_08CDB9F8;
    install_facet(game, self, &g_locale_facet_plain_e, pointer_cast<Object_08B5D3DC_2>(plain_e));
    const Ptr<Object_08C5A310> plain_f = &g_plain_f_facet;
    plain_f->f4 = 1u;
    plain_f->method_table = methods_08CDB9C8;
    install_facet(game, self, &g_locale_facet_plain_f, pointer_cast<Object_08B5D3DC_2>(plain_f));
    const Ptr<Object_08C5A5F4> last_object = &g_locale_messages;
    Messages_construct_2(game, last_object, 1u);
    install_facet(game, self, &g_locale_facet_last_object, pointer_cast<Object_08B5D3DC_2>(last_object));

    // The four lookups: the index of each key from 0x08B5C2B0 picks the slot in this + 0xC that receives the object.
    const u32 a = LocaleId_index_of(game, &g_number_format_facet);
    self->second_table[a].f0 = pointer_cast<Object_08C5A260>(word_payload);
    const u32 b = LocaleId_index_of(game, &g_money_parse_facet);
    self->second_table[b].f0 = pointer_cast<Object_08C5A260>(byte_payload);
    const u32 c = LocaleId_index_of(game, &g_money_format_facet);
    self->second_table[c].f0 = pointer_cast<Object_08C5A260>(second_payload);
    const u32 d = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08B5D788_result> slot = self->second_table + 4u * d;
    slot->f0 = wide_object;
    return slot;
}

GT_FUNCTION(0x08B5E940u, RuntimeError_what, Word, (Game &game, Ptr<Object_08B5E940> self)) {
    return self->message;
}

GT_FUNCTION(0x08B5E948u, LogicError_what, Word, (Game &game, Ptr<Object_08B5E948> self)) {
    return self->message;
}

GT_FUNCTION(0x08B5E9F8u, LogicError_construct_2, Word, (Game &game, Ptr<Object_08B5E9F8> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAEC8;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5EA48u, LogicError_construct, Word, (Game &game, Ptr<Object_08B5E9F8> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAEC8;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5EA98u, destroy_out_of_range_domain_base, Word, (Game &game, Ptr<Object_08B5E9F8> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5E9F8> self = value;
        const u32 characters = self->characters;
        const u32 rep = characters - 0xCu;
        self->method_table = methods_08CDAEC8;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

GT_FUNCTION(0x08B5EB38u, OutOfRange_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAD50;
    return methods_08CDAD50;
}

GT_FUNCTION(0x08B5EB68u, OutOfRange_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAD50;
    return methods_08CDAD50;
}

GT_FUNCTION(0x08B5EB98u, LengthError_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAD88;
    return methods_08CDAD88;
}

GT_FUNCTION(0x08B5EBC8u, LengthError_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAD88;
    return methods_08CDAD88;
}

GT_FUNCTION(0x08B5EBF8u, InvalidArgument_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDADC8;
    return methods_08CDADC8;
}

GT_FUNCTION(0x08B5EC28u, InvalidArgument_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDADC8;
    return methods_08CDADC8;
}

GT_FUNCTION(0x08B5EC58u, DomainError_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAE00;
    return methods_08CDAE00;
}

GT_FUNCTION(0x08B5EC88u, DomainError_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    LogicError_construct_2(game, pointer_cast<Object_08B5E9F8>(self), source);
    *self = methods_08CDAE00;
    return methods_08CDAE00;
}

GT_FUNCTION(0x08B5ECB8u, LogicError_destroy, Word, (Game &game, Ptr<Object_08B5E9F8> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5E9F8> self = value;
        const u32 characters = self->characters;
        const u32 rep = characters - 0xCu;
        self->method_table = methods_08CDAEC8;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

GT_FUNCTION(0x08B5EE00u, RuntimeError_construct, Word, (Game &game, Ptr<Object_08B5E950> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAEE0;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5EE50u, RuntimeError_construct_2, Word, (Game &game, Ptr<Object_08B5E950> self, u32 source)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDAEE0;
    return share_counted_buffer_3(game, self + 4u, source);
}

GT_FUNCTION(0x08B5EEA0u, destroy_range_overflow_error_base, Word, (Game &game, Ptr<Object_08B5E950> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5E950> self = value;
        const u32 characters = self->characters;
        const u32 rep = characters - 0xCu;
        self->method_table = methods_08CDAEE0;
        if (rep != &g_empty_string_rep) {
            if (static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08C74884(game, rep);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

GT_FUNCTION(0x08B5EF40u, UnderflowError_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDACA8;
    return methods_08CDACA8;
}

GT_FUNCTION(0x08B5EF70u, UnderflowError_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDACA8;
    return methods_08CDACA8;
}

GT_FUNCTION(0x08B5EFA0u, OverflowError_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDACE0;
    return methods_08CDACE0;
}

GT_FUNCTION(0x08B5EFD0u, OverflowError_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDACE0;
    return methods_08CDACE0;
}

GT_FUNCTION(0x08B5F000u, RangeError_construct, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDAD18;
    return methods_08CDAD18;
}

GT_FUNCTION(0x08B5F030u, RangeError_construct_2, Word, (Game &game, Ptr<u32> self, u32 source)) {
    GT_FRAME(0x10u);
    RuntimeError_construct(game, pointer_cast<Object_08B5E950>(self), source);
    *self = methods_08CDAD18;
    return methods_08CDAD18;
}

// 0x08B5F060: destructor of a shared-string holder (vtable 0x08CDAEE0, string at +4): releases the string unless it is the empty one, then 0x08B640F4 on self (the empty one 0x08D77498; a count <= 0 goes to 0x08C74884).
GT_FUNCTION(0x08B5F060u, RuntimeError_destroy, Word, (Game &game, Ptr<Object_08B5E950> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08B5E950> self = value;
        self->method_table = methods_08CDAEE0;
        const u32 characters = self->characters;
        const u32 header = characters - 0xCu;
        if (header != &g_empty_string_rep) {
            const u32 count = exchange_and_add(game, characters - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) func_08C74884(game, header);
        }
        return func_08B640F4(game, address_of(self->method_table));
    }
}

// tree_increment(node) -> the next node in order of a red-black tree (parent +4, left +8, right +12; the header's right is the leftmost):
// the leftmost node of the right subtree, else up while the node is its parent's right child (the node itself for the end).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a node that is not its parent's right child and has
// no parent (answers the node itself).
GT_FUNCTION(0x08B5F100u, tree_increment, Word, (Game &game, Ptr<Object_08B5F100> node)) {
    const Ptr<Object_08B5F100_result> right = node->right;
    if (right != 0u) {
        Ptr<Object_08B5F100_result> leftmost = right;
        for (Ptr<Object_08B5F100_result> left = leftmost->left; left != 0u; left = leftmost->left) leftmost = left;
        return leftmost;
    }
    Ptr<Object_08B5F100_child> parent = node->parent;
    if (parent->fC != node) {
        // The node is not its parent's right child: the answer is the parent, or the node itself when it has none.
        return parent == 0u ? node.address : parent.address;
    }
    Ptr<Object_08B5F100_child> child = parent;
    parent = child->parent;
    while (parent->fC == child) {
        child = parent;
        parent = child->parent;
    }
    // The header case: the climb ends on a node whose right child is the parent itself.
    return child->fC == parent ? child : parent;
}

GT_FUNCTION(0x08B5F16Cu, func_08B5F16C, Word, (Game &game, u32 node)) {
    return tree_increment(game, node);
}

// get_previous_tree_node(node) -> the node before `node` in a red-black tree (std::_Rb_tree_decrement; nodes {color, parent, left, right}, red = 0): the
// right child of the header when node is the red header, else the rightmost node of the left subtree, else the first ancestor reached from a right
// side.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the red header (the right child answers).
GT_FUNCTION(0x08B5F174u, get_previous_tree_node, Word, (Game &game, Ptr<Object_08B5F174> node)) {
    if (node->node_colour == 0u && node->parent.root->parent == node) {
        return node->rightmost.f0;
    }
    const Ptr<Object_08B5F174> left = node->leftmost.leftmost;
    if (left != 0u) {
        Ptr<Object_08B5F174> rightmost = left;
        for (Ptr<Object_08B5F174> next = rightmost->rightmost.f0; next != 0u; next = rightmost->rightmost.f0) rightmost = next;
        return rightmost;
    }
    Ptr<Object_08B5F174> parent = pointer_cast<Object_08B5F174>(node->parent.root);
    if (node == parent->leftmost.leftmost) {
        Ptr<Object_08B5F174> child = parent;
        for (;;) {
            parent = pointer_cast<Object_08B5F174>(child->parent.root);
            if (child != parent->leftmost.leftmost) break;
            child = parent;
        }
    }
    return parent;
}

GT_FUNCTION(0x08B5F1F0u, func_08B5F1F0, Word, (Game &game, Ptr<Object_08B5F174> node)) {
    return get_previous_tree_node(game, node);
}

GT_FUNCTION(0x08B5F1F8u, rotate_tree_left, Void, (Game &game, Ptr<Object_08B5F174> node, Ptr<Object_08B5F1F8_1> head_slot)) {
    const Ptr<Object_08B5F174> replacement = node->rightmost.f0;
    const Ptr<Object_08B5F174> inner = replacement->leftmost.leftmost;
    node->rightmost.f0 = inner;
    if (inner != 0u) inner->parent.root = pointer_cast<Object_08B5F2B8_1>(node);
    const Ptr<Object_08B5F174> parent = pointer_cast<Object_08B5F174>(node->parent.root);
    replacement->parent.root = pointer_cast<Object_08B5F2B8_1>(parent);
    const Ptr<Object_08B5F174> head = pointer_cast<Object_08B5F174>(head_slot->root);
    if (node == head) {
        head_slot->root = pointer_cast<Object_08B5F2B8_1>(replacement);
    } else {
        const Ptr<Object_08B5F174> parent_child = parent->leftmost.leftmost;
        if (node == parent_child) parent->leftmost.leftmost = replacement;
        else parent->rightmost.f0 = replacement;
    }
    node->parent.root = pointer_cast<Object_08B5F2B8_1>(replacement);
    replacement->leftmost.leftmost = node;
}

GT_FUNCTION(0x08B5F258u, rotate_tree_right, Void, (Game &game, Ptr<Object_08B5F174> node, Ptr<Object_08B5F1F8_1> head_slot)) {
    const Ptr<Object_08B5F174> replacement = node->leftmost.leftmost;
    const Ptr<Object_08B5F174> inner = replacement->rightmost.f0;
    node->leftmost.leftmost = inner;
    if (inner != 0u) inner->parent.root = pointer_cast<Object_08B5F2B8_1>(node);
    const Ptr<Object_08B5F174> parent = pointer_cast<Object_08B5F174>(node->parent.root);
    replacement->parent.root = pointer_cast<Object_08B5F2B8_1>(parent);
    const Ptr<Object_08B5F174> head = pointer_cast<Object_08B5F174>(head_slot->root);
    if (node == head) {
        head_slot->root = pointer_cast<Object_08B5F2B8_1>(replacement);
    } else {
        const Ptr<Object_08B5F174> parent_child = parent->rightmost.f0;
        if (node == parent_child) parent->rightmost.f0 = replacement;
        else parent->leftmost.leftmost = replacement;
    }
    node->parent.root = pointer_cast<Object_08B5F2B8_1>(replacement);
    replacement->rightmost.f0 = node;
}

// The insert-and-rebalance of a red-black tree whose header holds root / leftmost / rightmost at +4 / +8 / +0xC and whose nodes hold colour / parent / left /
// right at +0 / +4 / +8 / +0xC (colour 0 = red). The new node is linked under `parent` (right child when the low byte of `side_argument` is 0, else left; the
// header's leftmost / rightmost / root are updated), then the red-parent fix-ups run with the two rotations rotate_tree_left / rotate_tree_right
// (on the grandparent and &header[4]) until the node is the root or its parent is black. The root ends black.
// Branches the routes do not take: none (all 13 branch outcomes of the coverage run were taken).
GT_FUNCTION(0x08B5F2B8u, tree_insert_and_rebalance, Void, (Game &game, u32 side_argument, Ptr<Object_08B5F2B8_1> node, Ptr<Object_08B5F2B8_1> parent, Ptr<Object_08B5F174> header)) {
    GT_FRAME(0x20u);
    const u32 side = side_argument & 0xFFu;
    const Ptr<Object_08B5F1F8_1> root_ref = address_of(header->parent);
    node->parent = parent;
    node->f8 = 0u;
    node->fC = 0u;
    node->f0 = 0u;
    u32 root;
    if (side == 0u) {
        parent->fC = node;
        root = header->parent.root;
        if (header->rightmost.f0 == parent) header->rightmost.f0 = pointer_cast<Object_08B5F174>(node);
    } else {
        parent->f8 = node;
        if (header == parent) {
            root = node;
            parent->fC = node;
            parent->parent = node;
        } else {
            const Ptr<Object_08B5F2B8_1> leftmost = pointer_cast<Object_08B5F2B8_1>(header->leftmost.leftmost);
            root = header->parent.root;
            if (parent == leftmost) header->leftmost.leftmost = pointer_cast<Object_08B5F174>(node);
        }
    }
    Ptr<Object_08B5F2B8_1> current = node;
    while (current != root) {
        Ptr<Object_08B5F2B8_1> above = current->parent;
        if (above->f0 != 0u) break;
        const Ptr<Object_08B5F2B8_1> grandparent = above->parent;
        const bool left = (above == grandparent->f8);
        const Ptr<u32> uncle = word(game, grandparent + (left ? 0xCu : 8u));
        if (uncle != 0u && *uncle == 0u) {
            above->f0 = 1u;
            *uncle = 1u;
            grandparent->f0 = 0u;
            current = grandparent;
            continue;
        }
        const u32 first_rotation = left ? 0x08B5F1F8u : 0x08B5F258u;
        const u32 second_rotation = left ? 0x08B5F258u : 0x08B5F1F8u;
        if (current == word(game, above + (left ? 0xCu : 8u))) {
            call_address(game, first_rotation, {above, root_ref});
            current = above;
            above = above->parent;
        }
        above->f0 = 1u;
        grandparent->f0 = 0u;
        call_address(game, second_rotation, {grandparent, root_ref});
        root = root_ref->root;
    }
    Ptr<Object_08B5F2B8_1>(root)->f0 = 1u;
}

// unlink_tree_node_and_rebalance(z = a0, header = a1): the erase-and-rebalance of the red-black tree whose header holds root / leftmost / rightmost at +4 / +8 / +0xC and whose nodes hold colour / parent / left / right at +0 / +4 / +8 / +0xC (red = 0, black = 1) - the library routine that unlinks node z.
// y = z when z has at most one child (x = that child), else y = the leftmost node of z's right subtree (x = y's right child). When y != z, y takes z's place (links, colour swapped with z) and y = z afterwards; when y == z, x takes its place under z's parent and the header's leftmost / rightmost are fixed (z's parent when it has no
// other child on that side, else the minimum / maximum below x). When the removed colour is black the fix-up loop runs (x is the node that is one black short, x_parent its parent): sibling red -> recolour and rotate (rotate_tree_left = rotate left, rotate_tree_right = rotate right, a0 = node, a1 = &header[4]);
// both nephews black -> sibling red and climb; else the far-nephew arm with at most one extra rotation; then x is painted black. v0 = the removed node (z).
// Branches the routes do not take (checked against the asm by hand): the weakest proof of the batch (84 compared cases in the batch gates, 3,000 dense cases of the race route all equal with memory changed, but the coverage run lists most arms as never taken): z with a single left child, a successor deeper than z's right child (the y_parent / x_parent arm), z being the root, the leftmost / rightmost fix-ups, and in the fix-up loop the red-sibling arm, the inner rotation and most of the mirror (right-child) arm. Each was checked against the asm by hand (the layout is libstdc++'s erase-and-rebalance).
GT_FUNCTION(0x08B5F444u, unlink_tree_node_and_rebalance, Word, (Game &game, Ptr<Object_08B5F174> z, Ptr<Object_08B5F174> header)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B5F1F8_1> root_ref = address_of(header->parent);
    const Ptr<Object_08B5F444_leftmost_ref> leftmost_ref = address_of(header->leftmost);
    const Ptr<Object_08B5F444_rightmost_ref> rightmost_ref = address_of(header->rightmost);
    auto parent_of = [&](Ptr<Object_08B5F174> node) { return u32(node->parent.root); };
    auto left_of = [&](Ptr<Object_08B5F174> node) { return u32(node->leftmost.leftmost); };
    auto right_of = [&](Ptr<Object_08B5F174> node) { return u32(node->rightmost.f0); };
    auto rotate_left = [&](Ptr<Object_08B5F174> node) { (void)rotate_tree_left(game, node, root_ref); };
    auto rotate_right = [&](Ptr<Object_08B5F174> node) { (void)rotate_tree_right(game, node, root_ref); };
    Ptr<Object_08B5F174> y = z;
    u32 x;
    u32 x_parent;
    const Ptr<Object_08B5F174> z_left = left_of(z);
    if (z_left == 0u) {
        x = right_of(z);
    } else if (right_of(z) == 0u) {
        x = z_left;
    } else {
        y = right_of(z);
        while (left_of(y) != 0u) y = left_of(y);
        x = right_of(y);
    }
    if (y != z) {
        const Ptr<Object_08B5F174> z_right = right_of(z);
        z_left->parent.root = pointer_cast<Object_08B5F2B8_1>(y);
        y->leftmost.leftmost = z_left;
        if (y != z_right) {
            x_parent = parent_of(y);
            if (x != 0u) Ptr<Object_08B5F174>(x)->parent.root = pointer_cast<Object_08B5F2B8_1>(Ptr<Object_08B5F174>(x_parent));
            const Ptr<Object_08B5F174> y_parent = parent_of(y);
            y->rightmost.f0 = z_right;
            const Ptr<Object_08B5F174> z_right_again = right_of(z);
            y_parent->leftmost.leftmost = x;
            z_right_again->parent.root = pointer_cast<Object_08B5F2B8_1>(y);
        } else {
            x_parent = y;
        }
        const Ptr<Object_08B5F174> z_parent = parent_of(z);
        if (root_ref->root == z) {
            root_ref->root = pointer_cast<Object_08B5F2B8_1>(y);
        } else if (left_of(z_parent) == z) {
            z_parent->leftmost.leftmost = y;
        } else {
            z_parent->rightmost.f0 = y;
        }
        const u32 y_colour = y->node_colour;
        const u32 z_colour = z->node_colour;
        y->parent.root = pointer_cast<Object_08B5F2B8_1>(z_parent);
        y->node_colour = z_colour;
        z->node_colour = y_colour;
        y = z;
    } else {
        x_parent = parent_of(y);
        if (x != 0u) Ptr<Object_08B5F174>(x)->parent.root = pointer_cast<Object_08B5F2B8_1>(Ptr<Object_08B5F174>(x_parent));
        if (root_ref->root == z) {
            root_ref->root = pointer_cast<Object_08B5F2B8_1>(Ptr<Object_08B5F174>(x));
        } else {
            const Ptr<Object_08B5F174> z_parent = parent_of(z);
            if (left_of(z_parent) == z) z_parent->leftmost.leftmost = x; else z_parent->rightmost.f0 = x;
        }
        if (leftmost_ref->leftmost == z) {
            if (right_of(z) == 0u) {
                leftmost_ref->leftmost = parent_of(z);
            } else {
                Ptr<Object_08B5F174> node = x;
                while (left_of(node) != 0u) node = left_of(node);
                leftmost_ref->leftmost = node;
            }
        }
        if (rightmost_ref->f0 == z) {
            if (left_of(z) == 0u) {
                rightmost_ref->f0 = parent_of(z);
            } else {
                Ptr<Object_08B5F174> node = x;
                while (right_of(node) != 0u) node = right_of(node);
                rightmost_ref->f0 = node;
            }
        }
    }
    const Ptr<Object_08B5F174> result = y;
    if (y->node_colour == 0u) return result;  // the removed node was red
    for (;;) {
        if (root_ref->root == x) break;
        if (x != 0u && Ptr<Object_08B5F174>(x)->node_colour != 1u) break;
        if (x == left_of(x_parent)) {
            Ptr<Object_08B5F174> w = right_of(x_parent);
            if (w->node_colour == 0u) {
                w->node_colour = 1u;
                Ptr<Object_08B5F174>(x_parent)->node_colour = 0u;
                rotate_left(x_parent);
                w = right_of(x_parent);
            }
            const Ptr<Object_08B5F174> wl = left_of(w);
            const Ptr<Object_08B5F174> wr = right_of(w);
            if ((wl == 0u || wl->node_colour == 1u) && (wr == 0u || wr->node_colour == 1u)) {
                w->node_colour = 0u;
                x = x_parent;
                x_parent = parent_of(x_parent);
                continue;
            }
            if (wr == 0u || wr->node_colour == 1u) {
                wl->node_colour = 1u;
                w->node_colour = 0u;
                rotate_right(w);
                w = right_of(x_parent);
            }
            const u32 colour = Ptr<Object_08B5F174>(x_parent)->node_colour;
            const Ptr<Object_08B5F174> far_nephew = right_of(w);
            w->node_colour = colour;
            Ptr<Object_08B5F174>(x_parent)->node_colour = 1u;
            if (far_nephew != 0u) far_nephew->node_colour = 1u;
            rotate_left(x_parent);
            break;
        }
        Ptr<Object_08B5F174> w = left_of(x_parent);
        if (w->node_colour == 0u) {
            w->node_colour = 1u;
            Ptr<Object_08B5F174>(x_parent)->node_colour = 0u;
            rotate_right(x_parent);
            w = left_of(x_parent);
        }
        const Ptr<Object_08B5F174> wr = right_of(w);
        const Ptr<Object_08B5F174> wl = left_of(w);
        if ((wr == 0u || wr->node_colour == 1u) && (wl == 0u || wl->node_colour == 1u)) {
            w->node_colour = 0u;
            x = x_parent;
            x_parent = parent_of(x_parent);
            continue;
        }
        if (wl == 0u || wl->node_colour == 1u) {
            wr->node_colour = 1u;
            w->node_colour = 0u;
            rotate_left(w);
            w = left_of(x_parent);
        }
        const u32 colour = Ptr<Object_08B5F174>(x_parent)->node_colour;
        const Ptr<Object_08B5F174> far_nephew = left_of(w);
        w->node_colour = colour;
        Ptr<Object_08B5F174>(x_parent)->node_colour = 1u;
        if (far_nephew != 0u) far_nephew->node_colour = 1u;
        rotate_right(x_parent);
        break;
    }
    if (x != 0u) Ptr<Object_08B5F174>(x)->node_colour = 1u;
    return y;
}

// Counts the list nodes up to the given one whose first word is 1.
GT_FUNCTION(0x08B5F7BCu, count_nodes_marked_one, Word, (Game &game, Ptr<Object_08B5F7BC> node, u32 last)) {
    u32 count = 0u;
    if (node != 0u) {
        for (;;) {
            if (node->mark == 1u) ++count;
            if (node == last) break;
            node = node->next;
        }
    }
    return count;
}

// 0x08B5F7EC (a0 = stream, a1 = string, answer = delimiter): the C++ library's getline(stream, string, delimiter). The
// sentry (0x08C55FDC) not ok sets flag 4 and answers the stream, otherwise the string is cleared (0x08C74B68) and the
// streambuf window at +8 / +0xC is scanned in chunks of min(0x3FFFFFFC - consumed, available, signed): 0x08B79998
// finds the delimiter and 0x08C75AF8 appends the run before it. A chunk under two bytes appends the current character
// itself (size at data - 0xC, capacity at data - 8, flag at data - 4, 0x08C75840 grows, the terminator comes from
// 0x08CDBE28) and reads the next one. The end marker (-1) ends the line with flag 2, the delimiter consumes one byte and
// ends it, more than 0x3FFFFFFB consumed ends it with flag 4, and a line with nothing consumed ORs 4 in. Slot 0x28 fills
// and peeks, 0x24 reads and advances. v0 = the stream on every exit.
GT_FUNCTION(0x08B5F7ECu, read_line_until_delimiter, Word, (Game &game, Ptr<u32> stream, Ptr<Object_08B5F7EC_1> out, u32 answer)) {
    const u32 delimiter = static_cast<u32>(static_cast<s32>(static_cast<s8>(answer)));  // seb s7, answer
    const u32 delimiter_byte = delimiter & 0xFFu;                                                    // andi s6, s7, 0xFF
    GT_FRAME(0x50u);
    GT_LOCAL(u8, local_0, 0u);
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(stream), 1u);
    if (local_0 == 0u) {
        const Ptr<Object_08B5F7EC_base> base = stream + word(game, *stream - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->f14 | 4u);
        return stream;
    }
    replace_with_gap(game, pointer_cast<Object_08C74B68>(out), 0u, word(game, out->f0 - 0xCu), 0u);
    const Ptr<Object_08B5F7EC_buffer> buffer = word(game, stream + word(game, *stream - 0xCu) + 0x78u);
    const auto read_advance = [&]() { return call_pointer(game, buffer->method_table->f24, {buffer}).v0; };
    const auto fill_peek = [&]() { return call_pointer(game, buffer->method_table->f28, {buffer}).v0; };
    const auto window_empty = [&]() { return buffer->current >= buffer->end; };
    u32 current = window_empty() ? read_advance() : u32(buffer->current->f0);
    GT_LOCAL(u8, terminator, 0x10u);
    terminator = static_cast<u8>(g_text_terminator);
    u32 consumed = 0u;  // s5
    u32 finish = 0u;    // v1 at the shared exit 08B5F9A0
    // The delimiter: one byte consumed and counted, the window advanced or refilled through slot 0x28.
    const auto take_delimiter = [&]() {
        ++consumed;
        if (window_empty()) {
            fill_peek();
        } else {
            buffer->current = buffer->current + 1u;
        }
    };
    catching(game, [&] {
        for (;;) {
            if (current == 0xFFFFFFFFu) {
                finish = 2u;
                break;
            }
            if (delimiter_byte == current) {
                take_delimiter();
                finish = 0u;
                break;
            }
            const Ptr<Object_08B5F7EC_at_> start = buffer->current;
            const u32 available = buffer->end - start;
            const u32 budget = 0x3FFFFFFCu - consumed;
            const u32 chunk = static_cast<s32>(budget) < static_cast<s32>(available) ? budget : available;
            if (static_cast<s32>(chunk) < 2) {
                // Fewer than two bytes left in the window: append the current character, then pull the next one.
                const Ptr<u8> data = out->f0;
                const u32 size = word(game, data - 0xCu);
                const u32 capacity = word(game, data - 8u);
                const u32 grown = size + 1u;
                if (capacity < grown || static_cast<s32>(word(game, data - 4u)) > 0)
                    reserve_string_capacity_2(game, pointer_cast<Object_08C75840>(out), grown);
                const Ptr<u8> held = out->f0;
                put8(game, held + word(game, held - 0xCu), static_cast<u8>(current));
                const Ptr<u8> base = out->f0;
                put(game, base - 4u, 0u);
                put(game, base - 0xCu, grown);
                base[grown] = u8(terminator);
                ++consumed;
                const Ptr<Object_08B5F7EC_at_> next = buffer->current;  // read again: the append may have changed it
                if (next < buffer->end) {
                    const u32 byte = next->f0;
                    buffer->current = next + 1u;
                    if (byte + 1u == 0u) {
                        current = 0xFFFFFFFFu;
                    } else {
                        current = window_empty() ? read_advance() : u32(buffer->current->f0);
                    }
                } else {
                    const u32 peeked = fill_peek();
                    if (peeked == 0xFFFFFFFFu) {
                        current = 0xFFFFFFFFu;
                    } else {
                        current = window_empty() ? read_advance() : u32(buffer->current->f0);
                    }
                }
            } else {
                // 0x08B79998 takes the sign-extended character and 0x08C75AF8 appends the run before the delimiter.
                const u32 found = find_byte_in_memory(game, address_of(start->f0), delimiter, chunk);
                const Ptr<Object_08B5F7EC_at_> from = buffer->current;
                const u32 taken = found != 0u ? found - from : chunk;
                func_08C75AF8(game, out, from, taken);
                consumed += taken;
                const Ptr<Object_08B5F7EC_at_> at = buffer->current + taken;
                buffer->current = at;
                current = at < buffer->end ? u32(at->f0) : read_advance();
            }
            if (0x3FFFFFFBu < consumed) {  // out of budget: the end marker, the delimiter or a line too long
                if (current == 0xFFFFFFFFu) {
                    finish = 2u;
                    break;
                }
                if (delimiter_byte == current) {
                    take_delimiter();
                    finish = 0u;
                    break;
                }
                finish = 4u;
                break;
            }
        }
    }, [&](u32 exception) {
        mark_stream(game, stream, exception);
    });
    if (consumed == 0u) finish |= 4u;
    if (finish != 0u) {
        const Ptr<Object_08B5F7EC_base_v3> base = stream + word(game, *stream - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(base), base->f14 | finish);
    }
    return stream;
}

} // namespace gt::game
