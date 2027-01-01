// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_shared(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return;
    u32 vtable = word(game, control);
    call_pointer(game, word(game, vtable + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return;
    vtable = word(game, control);
    call_pointer(game, word(game, vtable + 0xCu), {control});
}

void destroy_array(Game &game, u32 self) {
    constexpr u32 kElement = 0x2F8u;
    constexpr u32 kElementVtable = methods_08CC1AA8;
    u32 array = word(game, self + 0xC0u);
    if (array == 0u) return;
    for (u32 offset = 0u; offset != 0xBE0u; offset += kElement) {
        const u32 base = word(game, self + 0xC0u);
        reset_and_release_owner(game, base + offset);
    }
    array = word(game, self + 0xC0u);
    if (array == 0u) return;
    u32 element = array + word(game, array - 4u) * kElement;
    while (element != word(game, self + 0xC0u)) {
        element -= kElement;
        const u32 job = word(game, element + 0x2B0u);
        put(game, element + 0x2E8u, kElementVtable);
        RecursiveLock_acquire(game, job);
        if (word(game, job + 0x2Cu) == 0u) {
            RecursiveLock_release(game, job);
            const u32 slot = job + 0x34u;
            const u32 helper = word(game, slot + 4u);
            if (helper != 0u) {
                const u32 vtable = word(game, helper);
                call_pointer(game, word(game, vtable), {helper, word(game, job + 0x34u)});
                put(game, slot + 4u, 0u);
                put(game, job + 0x34u, 0u);
            }
            func_08B28BE0(game);
            operator_delete(game, job);
            continue;
        }
        u32 first = 0u;
        u32 second = 0u;
        put(game, job + 0x2Cu, word(game, job + 0x2Cu) - 1u);
        if (word(game, job + 0x2Cu) == 0u) {
            const u32 held = word(game, job + 0x34u);
            if (held != 0u) {
                second = word(game, job + 0x38u);
                first = held;
                put(game, job + 0x34u, 0u);
                put(game, job + 0x38u, 0u);
            }
            if (u8_at(game, job + 0x30u) != 0u) (void)pulse_first_waiter(game, job);
        }
        RecursiveLock_release(game, job);
        if (first != 0u) {
            const u32 vtable = word(game, first);
            call_pointer(game, word(game, vtable + 8u), {first});
        }
        if (second != 0u) {
            const u32 vtable = word(game, second);
            call_pointer(game, word(game, vtable), {second, first});
        }
    }
    operator_delete_array(game, word(game, self + 0xC0u) - 8u);
    put(game, self + 0xC0u, 0u);
}

void destroy_object(Game &game, u32 self) {
    GT_FRAME(0x30u);
    process_reached_deadlines(game, self, 1u);
    shut_down_service(game, self, 1u);
    {
        const u32 pointer = word(game, self + 0x77Cu);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x77Cu, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x780u);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x780u, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x61Cu);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x61Cu, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x620u);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x620u, 0u);
        }
    }
    const u32 owned = word(game, self + 0x594u);
    if (owned != 0u) {
        const u32 vtable = word(game, owned);
        call_pointer(game, word(game, vtable + 8u), {owned});
        put(game, self + 0x594u, 0u);
    }
    {
        const u32 pointer = word(game, self + 0x13Cu);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x13Cu, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x138u);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x138u, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x140u);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x140u, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x130u);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x130u, 0u);
        }
    }
    wait_while_object_busy(game, word(game, self + 0x63Cu));
    {
        const u32 object = word(game, self + 0x63Cu);
        if (object != 0u) {
            destroy_members(game, object);
            operator_delete(game, object);
            put(game, self + 0x63Cu, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x12Cu);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x12Cu, 0u);
        }
    }
    destroy_array(game, self);
    {
        const u32 object = word(game, self + 0x18u);
        if (object != 0u) {
            func_088FDFD8(game, object);
            operator_delete(game, object);
            put(game, self + 0x18u, 0u);
        }
    }
    {
        const u32 object = word(game, self + 0x14u);
        if (object != 0u) {
            release_contents_and_buffer(game, object);
            operator_delete(game, object);
            put(game, self + 0x14u, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x644u);
        if (pointer != 0u) {
            operator_delete_array(game, pointer);
            put(game, self + 0x644u, 0u);
        }
    }
    {
        const u32 object = word(game, self + 0x154u);
        if (object != 0u) {
            release_owner_4(game, object);
            operator_delete(game, object);
            put(game, self + 0x154u, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x598u);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x598u, 0u);
        }
    }
    deactivate_and_release(game, self + 0x718u);
    {
        const u32 pointer = word(game, self + 0x62Cu);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x62Cu, 0u);
        }
    }
    {
        const u32 pointer = word(game, self + 0x634u);
        if (pointer != 0u) {
            operator_delete(game, pointer);
            put(game, self + 0x634u, 0u);
        }
    }
    func_08B1A3F4(game, self + 0x718u);
    func_08B28BE0(game);

    release_shared(game, word(game, self + 0x6B8u));
    release_shared(game, word(game, self + 0x6B0u));
    release_shared(game, word(game, self + 0x6A8u));
    destroy_shared_entry_range_2(game, word(game, self + 0x698u), word(game, self + 0x69Cu), frame.at(1u));
    if (word(game, self + 0x698u) != 0u) (void)gt_libc_free(game, word(game, self + 0x698u));
    release_shared(game, word(game, self + 0x694u));
    release_shared(game, word(game, self + 0x68Cu));
    release_shared(game, word(game, self + 0x684u));
    release_shared(game, word(game, self + 0x67Cu));
    release_shared(game, word(game, self + 0x674u));
    release_shared(game, word(game, self + 0x66Cu));
    destroy_shared_entry_range_2(game, word(game, self + 0x65Cu), word(game, self + 0x660u), frame.at(0u));
    if (word(game, self + 0x65Cu) != 0u) (void)gt_libc_free(game, word(game, self + 0x65Cu));

    const u32 holder = self + 0x610u;
    const u32 helper = word(game, holder + 4u);
    if (helper != 0u) {
        const u32 vtable = word(game, helper);
        call_pointer(game, word(game, vtable), {helper, word(game, self + 0x610u)});
        put(game, holder + 4u, 0u);
        put(game, self + 0x610u, 0u);
    }
    LightMutex_delete_mutex(game, self + 0x5E8u);
    put(game, self + 0x5D8u, methods_08CC3728);
    put(game, self + 0x5E0u, methods_08CC3728);
    func_08AD0574(game);
    LightMutex_delete_mutex(game, self + 0xF0u);
    LightMutex_delete_mutex(game, self + 0xC8u);
    release_owned_object(game, self + 0xCu);
    release_owned_object(game, self + 4u);
}

void push_string(Game &game, u32 vector, u32 value) {
    const u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        insert_symbol_at(game, vector, end, value);
        return;
    }
    if (end != 0u) (void)Symbol_copy(game, end, value);
    put(game, vector + 4u, (end != 0u ? word(game, vector + 4u) : 0u) + 4u);
}

} // namespace

GT_FUNCTION(0x088E2F80u, func_088E2F80, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    destroy_object(game, self);
}

GT_FUNCTION(0x088E379Cu, destroy_scene_object, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    destroy_object(game, self);
}

GT_FUNCTION(0x08A76330u, parse_name_path, Void, (Game &game, Ptr<Object_089E8408_current> self, Ptr<Object_08A76330_1> source)) {
    constexpr u32 kEmptyRep = &g_empty_string_sentinel;
    constexpr u32 kEmptyText = &g_empty_symbol;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69654, quoted, 4u);      // copy of a quoted token
    GT_LOCAL(Object_08A69654, identifier, 8u);  // copy of an identifier token
    GT_LOCAL(u32, current, 0xCu);   // the token being built
    const u32 vector = frame.at(0x10u);
    put(game, vector, 0u);
    put(game, vector + 4u, 0u);
    put(game, vector + 8u, 0u);
    Ptr<s8> text = source->text;

    while (*text != 0) {
        current = kEmptyRep + 0xCu;
        s32 c = *text;
        while ((c == 0xC || c == 0x20 || c == 0xA || c == 0xD || c == 0x9 || c == 0xB)) {
            ++text;
            c = *text;
        }
        if ((static_cast<u32>(c - 'A') < 26u || static_cast<u32>(c - 'a') < 26u) || c == '_') {
            u32 byte = static_cast<u32>(c);
            for (;;) {
                ++text;
                {
                    Ptr<u8> data = current;
                    const u32 length = word(game, data - 0xCu);
                    const Ptr<Object_08A76330_rep> rep = data - 0xCu;
                    const u32 grown = length + 1u;
                    if (rep->f4 < grown || static_cast<s32>(rep->f8) > 0) {
                        reserve_byte_string_capacity(game, &current, grown);
                        data = current;
                    }
                    put8(game, data + word(game, data - 0xCu), static_cast<u8>(byte));
                    data = current;
                    put(game, data - 4u, 0u);
                    put(game, data - 0xCu, grown);
                    data[grown] = 0u;
                }
                c = *text;
                if (c == 0 || !(static_cast<u32>(c - '0') < 10u || (static_cast<u32>(c - 'A') < 26u || static_cast<u32>(c - 'a') < 26u) || c == '_')) break;
                byte = static_cast<u32>(c);
            }
            set_interned_name(game, &identifier, address_of(current));
            push_string(game, vector, address_of(identifier));
            Symbol_release(game, &identifier.name);
        } else if (c == '\'') {
            ++text;
            c = *text;
            while (c != 0 && c != '\'') {
                if (c == '\\' && text[1u] == '\'') {
                    ++text;
                    c = *text;
                }
                if (c != 0) {
                    {
                        u32 c_given = static_cast<u32>(c);
                        Ptr<u8> data = current;
                        const u32 length = word(game, data - 0xCu);
                        const Ptr<Object_08A76330_rep_v2> rep = data - 0xCu;
                        const u32 grown = length + 1u;
                        if (rep->f4 < grown || static_cast<s32>(rep->f8) > 0) {
                            reserve_byte_string_capacity(game, &current, grown);
                            data = current;
                        }
                        put8(game, data + word(game, data - 0xCu), static_cast<u8>(c_given));
                        data = current;
                        put(game, data - 4u, 0u);
                        put(game, data - 0xCu, grown);
                        data[grown] = 0u;
                    }
                    ++text;
                }
                c = *text;
            }
            if (c == '\'') {
                set_interned_name(game, &quoted, address_of(current));
                ++text;
                push_string(game, vector, address_of(quoted));
                Symbol_release(game, &quoted.name);
            }
        } else if (c == ':') {
            if (text[1u] != ':') {
                ++text;
            } else {
                const u32 end = word(game, vector + 4u);
                const u32 begin = word(game, vector);
                text += 2u;
                if (begin == end) push_string(game, vector, kEmptyText);
            }
        }
        // Any other character is left in place, as in the original.
        const u32 data = current;
        const u32 rep = data - 0xCu;
        if (rep != kEmptyRep) {
            if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, rep);
            }
        }
    }

    assign_name_path(game, self, vector);
    release_symbol_range(game, word(game, vector), word(game, vector + 4u));
    const u32 begin = word(game, vector);
    if (begin != 0u) (void)free_memory(game, begin);
}

} // namespace gt::game
