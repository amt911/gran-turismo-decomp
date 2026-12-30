// Structured rewrites of functions from 08AC9CC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D00.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, name, create): returns the looked-up entry + 0x28; on a miss with create (low byte) builds the entry: one object per word of a
// list for the name at 0x08CB4948, else a single object made from the name. Returns 0 when nothing is found or made.
GT_FUNCTION(0x08AC9CC8u, Class_08CD6890_find_or_load_bank_by_name, Word, (Game &game, Ptr<Object_08AC9294> self, Ptr<u8> name, u32 create_word)) {
    const u32 create = create_word & 0xFFu;
    GT_FRAME(0x1040u);
    GT_LOCAL(Object_08C3D074_2, local_4, 4u);
    constexpr u32 kListName = text_08CB4948;
    constexpr u32 kFormat = text_08CB4950;

    const u64 key = compute_rotating_string_hash(game, name);
    const Ptr<Object_08AC99A4_result> found = find_node_by_key_pair(game, static_cast<u32>(key), static_cast<u32>(key >> 32));
    if (found != 0u) {
        return found + 0x28u;
    }
    if (create == 0u) {
        return 0u;
    }

    u32 entry;
    GT_LOCAL(u32, text, 0x808u);
    if (gt_libc_strcmp(game, name, kListName) == 0u) {
        const u32 prefix = frame.at(8u);
        GT_LOCAL(u8, path, 0x408u);
        const u32 owner = func_08AD354C(game);
        const u32 label = get_dynres_string_member_value(game, pointer_cast<Object_08C1A0C4>(&g_bank_label));
        gt_libc_sprintf(game, prefix, kFormat, owner, label);
        const Ptr<u32> list = call_child_third_method(game, pointer_cast<Object_08C3CEDC>(&g_bank_list));
        if (*list == 0u) {
            return 0u;
        }
        u32 count = 1u;
        while (list[count] != 0u) ++count;

        entry = add_record_by_name_hash(game, kListName);
        const Ptr<Object_08C3D0C8> objects = address_of(Ptr<Object_08AC9240>(entry)->record_list);
        local_4.f0 = 0u;
        const Ptr<Object_08C3D0A4_1> end = objects->end;
        const Ptr<Object_08AC9CC8_begin> begin = objects->begin;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count < size) {
            erase_range_3(game, objects, begin + count * 4u, address_of(end->f0));
        } else {
            insert_word_copies(game, objects, end, count - size, &local_4);
        }

        u32 total = 0u;
        for (s32 index = 0; index < signed_of(count); ++index) {
            const Ptr<Object_08AD5358> object = static_cast<u32>(operator_new(game, 0x14u));
            Class_08CD6E90_construct_2(game, object);
            objects->begin->f0[index] = object;
            gt_libc_sprintf(game, address_of(path), kFormat, prefix, u32(list[index]));
            if (load_from_file(game, object, &path) != 0u) {
                reregister_sgxd_bank(game, object);
                total += collect_type_fourteen_entries(game, object->bank_handle, 0u);
            }
        }
        set_capacity(game, entry, total);

        u32 offset = 0u;
        for (s32 index = 0; index < signed_of(count); ++index) {
            const Ptr<Object_08AC9CC8_object> object = objects->begin->f0[index];
            const u32 resource = object->f10;
            const u32 bytes = collect_type_fourteen_entries(game, resource, &text);
            add_found_entries_as_slots(game, entry, resource, &text, bytes, static_cast<u32>(index), offset);
            offset += bytes;
        }
    } else {
        entry = add_record_by_name_hash(game, name);
        const Ptr<Object_08AD5358> object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CD6E90_construct_2(game, object);
        if (load_from_file(game, object, name) == 0u) {
            if (object != 0u) call_virtual(game, object, 4u, {object});
            remove_and_delete(game, entry);
            return 0u;
        }
        reregister_sgxd_bank(game, object);
        const u32 resource = object->bank_handle;
        const u32 bytes = collect_type_fourteen_entries(game, resource, &text);
        set_capacity(game, entry, bytes);

        // push the object on the entry's vector (end at +4, capacity end at +8)
        put(game, frame.at(0u), object);
        const Ptr<Object_08C3D0C8> objects = address_of(Ptr<Object_08AC9240>(entry)->record_list);
        Ptr<Object_08C3D0A4_1> end = objects->end;
        if (end == objects->capacity) {
            insert_single_word_into_vector(game, objects, end, frame.at(0u));
        } else {
            if (end != 0u) {
                put(game, end, object);
                end = objects->end;
            }
            objects->end = end + 4u;
        }
        add_found_entries_as_slots(game, entry, resource, &text, bytes, 0u, 0u);
    }

    if (entry == 0u) {
        return 0u;
    }
    Ptr<Object_08AC9240>(entry)->f28 = self;
    Ptr<Object_08AC9240>(entry)->f2C = entry;
    return entry + 0x28u;
}

// Calls 0x08ACA02C with (0, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACA12Cu, func_08ACA12C, Word, (Game &game)) {
    return manage_shared_game_state(game, 0u, 0xFFFFu);
}

// Calls 0x08ACA02C with (1, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACA138u, func_08ACA138, Word, (Game &game)) {
    return manage_shared_game_state(game, 1u, 0xFFFFu);
}

// Maps the error code in handle to the 0x8000xxxx code the game reports; unknown codes give 0x80001063.
GT_FUNCTION(0x08ACA144u, translate_error_code, Word, (Game &, u32 handle)) {
    u32 result;
    switch (handle) {
    case 0x80550901u:
    case 0x80550902u:
    case 0x80550906u:
    case 0x80550912u:
    case 0x80550916u: result = 0x80001028u; break;
    case 0x80550904u:
    case 0x80550905u:
    case 0x80550907u:
    case 0x80550908u:
    case 0x80550909u: result = 0x80001029u; break;
    case 0x80550910u: result = 0x8000102Au; break;
    case 0x80550903u:
    case 0x80550911u: result = 0x8000102Bu; break;
    case 0x80550913u:
    case 0x80550917u: result = 0x8000102Cu; break;
    case 0x80550914u: result = 0x8000102Du; break;
    case 0x80550915u: result = 0x8000102Eu; break;
    case 0x80020193u:
    case 0x80020320u:
    case 0x80020323u:
    case 0x80020324u: result = 0x80001015u; break;
    case 0x80020321u: result = 0x80001016u; break;
    case 0x80020325u: result = 0x80001017u; break;
    case 0x80000001u: result = 0x8000102Fu; break;
    case 0x80010002u: result = 0x80001014u; break;
    default: result = 0x80001063u; break;
    }
    return result;
}

// (unused, object): when object is non-null and passes 0x08ACA4BC, calls 0x08B2EEB8 on 0x08D003E8 and returns 0; else 0x80001000.
GT_FUNCTION(0x08ACA4F4u, load_module_if_object_valid, Word, (Game &game, u32, Ptr<u32> object)) {
    GT_FRAME(0x10u);
    if (object == 0u || func_08ACA4BC(game, object) == 0u) {
        return 0x80001000u;
    }
    step_module_load(game, &g_module_entry);
    return 0u;
}

// (unused, object): when object is non-null and passes 0x08ACA4BC, calls 0x08B2EE2C on 0x08D003E8 and returns 0; else 0x80001000.
GT_FUNCTION(0x08ACA53Cu, unload_module_if_valid, Word, (Game &game, u32, Ptr<u32> object)) {
    GT_FRAME(0x10u);
    if (object == 0u || func_08ACA4BC(game, object) == 0u) {
        return 0x80001000u;
    }
    unload_module_2(game, &g_module_entry);
    return 0u;
}

// Calls 0x08ACA9B4 with (1, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACAA08u, func_08ACAA08, Word, (Game &game)) {
    return initialize_statics(game, 1u, 0xFFFFu);
}

// Calls 0x08ACA9B4 with (0, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACAA14u, func_08ACAA14, Word, (Game &game)) {
    return initialize_statics(game, 0u, 0xFFFFu);
}

// Calls 0x08ACB1C8 with (1, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACB2F4u, func_08ACB2F4, Word, (Game &game)) {
    return step_counter(game, 1u, 0xFFFFu);
}

// Calls 0x08ACB1C8 with (0, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACB300u, func_08ACB300, Word, (Game &game)) {
    return step_counter(game, 0u, 0xFFFFu);
}

// Calls 0x08ACB7CC with (1, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACB8F8u, func_08ACB8F8, Word, (Game &game)) {
    return step_counter_2(game, 1u, 0xFFFFu);
}

// Calls 0x08ACB7CC with (0, 0xFFFF) as a tail call.
GT_FUNCTION(0x08ACB904u, func_08ACB904, Word, (Game &game)) {
    return step_counter_2(game, 0u, 0xFFFFu);
}

} // namespace gt::game
