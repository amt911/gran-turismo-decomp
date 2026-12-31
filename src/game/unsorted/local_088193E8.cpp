// Functions that share the helpers of this file.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 record_checked(Game &game, u32 sp) {
    const u32 record = word(game, sp + 0x94u);
    if (record == 0u) gt_core_null_object_check(game);
    return record;
}

void own_release_block(Game &game, u32 address, u32 allocator) {
    constexpr u32 kEmptyBlock = &g_empty_string_sentinel;
    const u32 data = word(game, address);
    const u32 block = data - 0xCu;
    if (block == kEmptyBlock) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, block);
}

} // namespace

GT_FUNCTION(0x088193E8u, MCalendar_getEvent, Void, (Game &game, u32 out, u32 a1_given, s32 count, Ptr<Object_088193E8_3> source)) {
    if (count <= 0) return;
    GT_FRAME(0x1D0u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> record_slot = sp + 0x94u;

    mCalendar_holder_from(game, sp + 0x90u, a1_given);
    u32 object = word(game, sp + 0x90u);
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08817DD0> owner = func_08817A54(game, object);
    gt_core_holder_destroy(game, sp + 0x90u);

    object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088193E8_vtable> vtable = Ptr<Object_088193E8_object_v2>(object)->f0;
    const u32 key = call_pointer(game, vtable->key_method, {object}).v0;
    const Ptr<Object_08817934> entry = get_record_at_index(game, owner, key);
    bool found = entry != 0u;
    if (found) found = get_entry_for_kind(game, entry) != 0u;
    if (!found) {
        const Ptr<u32> text = sp + 0x14u;
        Holder_copy_2(game, text, &g_empty_holder);
        if (out != text) gt_core_holder_reset(game, out, *text);
        gt_core_holder_destroy(game, text);
        return;
    }

    hArray_new_object(game, record_slot);
    Ptr<Object_0881B068> record = record_checked(game, sp);
    const u32 name = get_entry_for_kind(game, entry);
    {
        u32 temp = sp + 0x88u;
        Ptr<u32> slot = sp + 0x8Cu;
        String_from_text(game, temp, name, sp + 0x10u);
        StringObject_make(game, slot, temp);
        {
            const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
            Ptr<Object_08B859C4_1> finish = vec->end;
            if (finish == vec->capacity) {
                insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
            } else {
                if (finish != 0u) {
                    Holder_copy_3(game, finish, slot);
                    finish = vec->end;
                }
                vec->end = finish + 4u;
            }
            gt_core_holder_destroy(game, slot);
        }
        own_release_block(game, temp, sp + 0x8u);
    }

    const u32 kind = entry->kind;
    if (kind == 1u) {
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x84u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        const u32 label = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_mcalendar_garage_event_map), entry->label_key);
        {
            u32 temp = sp + 0x7Cu;
            Ptr<u32> slot = sp + 0x80u;
            String_from_text(game, temp, label, sp + 0xFu);
            StringObject_make(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x7u);
        }
        GuestResult pair = call_address(game, 0x089300C0u, {entry->f8});
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x78u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x74u;
            u32 value = entry->fC;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x70u;
            u32 value = entry->f10;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            u32 text = entry + 0x14u;
            u32 temp = sp + 0x68u;
            Ptr<u32> slot = sp + 0x6Cu;
            String_from_text(game, temp, text, sp + 0xEu);
            StringObject_make(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x6u);
        }
    } else if (kind == 2u) {
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x64u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x60u;
            u32 value = entry->label_key;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x5Cu;
            u32 value = entry->f6;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x58u;
            u32 value = entry->f7;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        const u32 value = entry->f8;
        if (value == 0x481907FFu) {
            record = record_checked(game, sp);
            {
                u32 temp = sp + 0x50u;
                Ptr<u32> slot = sp + 0x54u;
                String_from_text(game, temp, table_08C87DF8, sp + 0xDu);
                StringObject_make(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->end;
                    if (finish == vec->capacity) {
                        insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                    } else {
                        if (finish != 0u) {
                            Holder_copy_3(game, finish, slot);
                            finish = vec->end;
                        }
                        vec->end = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x5u);
            }
        } else {
            format_time(game, value, sp + 0x9Cu, 0x80u);
            record = record_checked(game, sp);
            {
                u32 text = sp + 0x9Cu;
                u32 temp = sp + 0x48u;
                Ptr<u32> slot = sp + 0x4Cu;
                String_from_text(game, temp, text, sp + 0xCu);
                StringObject_make(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->end;
                    if (finish == vec->capacity) {
                        insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                    } else {
                        if (finish != 0u) {
                            Holder_copy_3(game, finish, slot);
                            finish = vec->end;
                        }
                        vec->end = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x4u);
            }
        }
    } else if (kind == 3u) {
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x44u;
            u32 value = entry->f0;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        GuestResult pair = call_address(game, 0x089300C0u, {entry->f10});
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x40u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x3Cu;
            u32 value = entry->f14;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        pair = call_address(game, 0x089300B0u, {entry->f18});
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x38u;
            adhoc_new_long_object(game, slot, pair.a1, pair.v0, pair.v1);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = *record_slot;
        const u32 subtype = entry->label_key;
        if (record == 0u) gt_core_null_object_check(game);
        const u32 label = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&g_mcalendar_run_course_event_map), subtype);
        {
            u32 temp = sp + 0x30u;
            Ptr<u32> slot = sp + 0x34u;
            String_from_text(game, temp, label, sp + 0xBu);
            StringObject_make(game, slot, temp);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
            own_release_block(game, temp, sp + 0x3u);
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x2Cu;
            u32 value = entry->f8;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        record = record_checked(game, sp);
        {
            Ptr<u32> slot = sp + 0x28u;
            u32 value = entry->fC;
            adhoc_new_integer_object(game, slot, value);
            {
                const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                Ptr<Object_08B859C4_1> finish = vec->end;
                if (finish == vec->capacity) {
                    insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                } else {
                    if (finish != 0u) {
                        Holder_copy_3(game, finish, slot);
                        finish = vec->end;
                    }
                    vec->end = finish + 4u;
                }
                gt_core_holder_destroy(game, slot);
            }
        }
        if (subtype == 3u) {
            const Ptr<u32> temp = sp + 0x98u;
            adhoc_new_integer_object(game, temp, entry->integer_value);
            Ptr<Object_0881B068> item = *temp;
            if (item == 0u) gt_core_null_object_check(game);
            call_pointer(game, word(game, item->interface_objects[0u].begin + 0xCu), {sp + 0x9Cu, item});
            record = *record_slot;
            if (record == 0u) gt_core_null_object_check(game);
            {
                u32 text = word(game, sp + 0x9Cu);
                u32 temp = sp + 0x20u;
                Ptr<u32> slot = sp + 0x24u;
                String_from_text(game, temp, text, sp + 0xAu);
                StringObject_make(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->end;
                    if (finish == vec->capacity) {
                        insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                    } else {
                        if (finish != 0u) {
                            Holder_copy_3(game, finish, slot);
                            finish = vec->end;
                        }
                        vec->end = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x2u);
            }
            own_release_block(game, sp + 0x9Cu, sp + 0x1u);
            gt_core_holder_destroy(game, temp);
            // falls to the common tail below
        } else {
            format_time(game, entry->integer_value, sp + 0x11Cu, 0x80u);
            record = record_checked(game, sp);
            {
                u32 text = sp + 0x11Cu;
                u32 temp = sp + 0x18u;
                Ptr<u32> slot = sp + 0x1Cu;
                String_from_text(game, temp, text, sp + 0x9u);
                StringObject_make(game, slot, temp);
                {
                    const Ptr<Object_08B8A03C> vec = address_of(record->interface_objects[1u]);
                    Ptr<Object_08B859C4_1> finish = vec->end;
                    if (finish == vec->capacity) {
                        insert_into_holder_vector(game, vec, record->interface_objects[1u].end, slot);
                    } else {
                        if (finish != 0u) {
                            Holder_copy_3(game, finish, slot);
                            finish = vec->end;
                        }
                        vec->end = finish + 4u;
                    }
                    gt_core_holder_destroy(game, slot);
                }
                own_release_block(game, temp, sp + 0x0u);
            }
        }
    }
    if (out != record_slot) gt_core_holder_reset(game, out, *record_slot);
    gt_core_holder_destroy(game, record_slot);
}

} // namespace gt::game
