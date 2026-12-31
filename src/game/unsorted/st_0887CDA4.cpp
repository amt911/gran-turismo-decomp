// Structured rewrites of functions from 0887CDA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887CDA4 {

using namespace gt::game::structured;

namespace {

// The string of child `index` of the data node, read through the node handle at `handle` (made, read, released).
static u32 read_child_string_026(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 node, u32 index) {
    call(rt, ctx, 0x08AC2730u, {handle, node, index});
    const u32 text = call(rt, ctx, 0x08AC2900u, {handle});
    call(rt, ctx, 0x08AC26DCu, {handle});
    return text;
}

// Drops one use of the counted string held at `holder`: its header is 0xC before the text, the count 4 before it; the
// shared empty string is left alone. `scratch` is the stack byte the deallocator is given.
static void release_name_026(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 scratch) {
    constexpr u32 empty_header = data_shared_empty_cell;
    const u32 text = word(rt, holder);
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B93554u, {header, scratch});
}

} // namespace

} // namespace st_0887CDA4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0887CDA4;

// Constructor of the object at `object`: runs the initialiser of each member, then writes the default values
// (1000.0, 1.0, 0.9, 200.0, 100.0, 0.7, 0.3, 0.2, 400.0 and zeros) and the flag byte at +0x3F8. Returns 1.
GT_FUNCTION(0x0887CDA4u, construct_allocated_block, Word, (Game &game, Ptr<Object_0887C894> object)) {
    GT_FRAME(0x30u);
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    object->near_depth = 1.0f;
    func_08BA22D4(game);
    object->power = 0.9f;
    func_08BA21E4(game);
    object->far_depth = 1000.0f;
    func_08BA20F4(game);
    object->mesh_ambient = 1.0f;
    func_08BA2004(game);
    object->f14 = 0u;
    func_08BA1F14(game);
    object->f18 = 200.0f;
    func_08BA1E24(game);
    object->f1C = 0u;
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    object->fog_start = 100.0f;
    func_08BA1588(game);
    object->fog_end = 1000.0f;
    func_08BA1498(game);
    object->f38 = 0.0f;
    func_08BA1AB8(game);
    construct_records_and_static_entry(game, object + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08B9FC30(game);
    object->f3F4 = 0.0f;
    object->f3F0 = 0.0f;
    object->f3EC = 0.0f;
    func_08B9FB40(game);
    init_static_object_once_3(game);
    object->f3EC = 0.0f;
    object->f3F0 = 0.0f;
    object->f3F4 = 0.0f;
    object->f3F8 = 1u;
    func_08B9FA50(game);

    object->f0 = 1u;
    object->part.f4 = 1.0f;
    object->part.f20.x = 0.7f;
    object->part.f20.z = 0.7f;
    object->part.f20.y = 0.7f;
    object->part.f20.w = 1.0f;
    object->part.f30.x = 1.0f;
    object->part.f30.w = 1.0f;
    object->part.f30.y = 1.0f;
    object->part.f30.z = 1.0f;
    object->part.f10 = 0u;
    object->part.f1C = 1.0f;
    object->part.f14 = 0u;
    object->part.f18 = 0u;
    object->f3DC = 0.3f;
    object->f3E4 = 0.3f;
    object->f3E8 = 1.0f;
    object->f3E0 = 0.3f;
    object->near_depth = 1.0f;
    object->far_depth = 400.0f;
    object->f3EC = 0.2f;
    object->f3F4 = 0.2f;
    object->f3F0 = 0.2f;
    return 1u;
}

// Fills the owner's record (+0x58) from a name string "prefix:middle%suffix", unless bit 0 of the record's +0x26 is set:
// stores the displayed text(s), two values from owner+0x60 and the kind byte. Returns that bit.
GT_FUNCTION(0x0887DF4Cu, fill_record_from_name_text, Void, (Game &game, Ptr<Object_0887D38C> owner, Ptr<u8> text)) {
    const Ptr<Object_08BA42D0> slot = address_of(owner->slot);
    GT_FRAME(0x230u);
    if ((u16_at(game, slot->target + 0x26u) & 1u) == 0u) {
        const u32 prefix = frame.at(0x0u);
        const u32 suffix = frame.at(0x20u);
        const u32 middle = frame.at(0x40u);
        put8(game, middle, 0u);
        put8(game, suffix, 0u);
        put8(game, prefix, 0u);
        u32 middle_start = 0u;
        u32 middle_length = 0u;
        s32 character = s8(*text);
        if (character != 0) {
            s32 colon = -1;
            s32 percent = -1;
            u32 length = 0u;
            do {
                if (character == ':') colon = signed_of(length);
                else if (character == '%') percent = signed_of(length);
                ++length;
                character = s8(text[length]);
            } while (character != 0);
            if (colon >= 0) {
                gt_libc_memcpy(game, prefix, text, static_cast<u32>(colon));
                middle_start = static_cast<u32>(colon) + 1u;
                put8(game, prefix + static_cast<u32>(colon), 0u);
            }
            middle_length = length - middle_start;
            if (percent >= 0) {
                const u32 suffix_length = length - static_cast<u32>(percent) - 1u;
                gt_libc_memcpy(game, suffix, address_of(text[percent + 1u]), suffix_length);
                middle_length = static_cast<u32>(percent) - middle_start;
                put8(game, suffix + suffix_length, 0u);
            }
        }
        gt_libc_memcpy(game, middle, address_of(text[middle_start]), middle_length);
        put8(game, middle + middle_length, 0u);

        Ptr<u8> name = text;
        Ptr<u8> second_name = 0u;
        if (gt_libc_strcmp(game, prefix, text_08CA0338) == 0u) {
            name = frame.at(0x100u);
            gt_libc_sprintf(game, name, text_08CA0340, middle);
            if (func_0886AF64(game, owner->f60) != 0u) {
                const u32 buffer = frame.at(0x180u);
                gt_libc_sprintf(game, buffer, text_08CA0354, middle);
                second_name = buffer;
            }
        }

        const Ptr<Object_0887DF4C_first_target> flagged = slot->target;
        flagged->flags |= 0x10000u;
        const Ptr<Object_0887DF4C_first_target> first_target = slot->target;
        const u32 first_value = func_0886B0A4(game, owner->f60);
        first_target->f8 = first_value;
        const Ptr<Object_0887DF4C_first_target> second_target = slot->target;
        const u32 second_value = func_0886B0C8(game, owner->f60);
        second_target->f4 = second_value;

        const Ptr<Object_0887DF4C_first_target> record = slot->target;
        if (second_name != 0u) {
            put8(game, record + 0x24u, 2u);
            const u32 second_length = gt_libc_strlen(game, second_name);
            assign_chars_2(game, address_of(record->name), second_name, second_length);
            const u32 name_length = gt_libc_strlen(game, name);
            assign_chars_2(game, record + 0x10u, name, name_length);
        } else {
            put8(game, record + 0x24u, 1u);
            const u32 name_length = gt_libc_strlen(game, name);
            assign_chars_2(game, address_of(record->name), name, name_length);
        }
        build_name_record_from_pair(game, slot);
        increment_held_first_counter(game, owner->f60);
    }
}

// Destructor: stamps vtable 0x08CC1058, releases the member at +0x70 through the allocator at +0x74, then runs the
// base destructors.
GT_FUNCTION(0x0887E360u, Class_08CC1058_destroy_and_free, Void, (Game &game, Ptr<Object_0887E240> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CC1058;
        const Ptr<Object_0887E360_allocator> allocator = pointer_cast<Object_0887E360_allocator>(object->allocator.method_table);
        if (allocator != 0u) {
            call_virtual(game, allocator, 0u, {allocator, object->allocator.f0});
            object->allocator.method_table = 0u;
            object->allocator.f0 = 0u;
        }
        func_0886A858(game, pointer_cast<Object_08854CAC>(object));
    }
    operator_delete(game, object);
}

// Constructor: vtable 0x08CC10C8, a new 0x14-byte member at +0x70 and at +0x74 the address of a static table that is set
// up on first use.
GT_FUNCTION(0x0887EB44u, construct_replacement_object, Void, (Game &game, Ptr<Object_0887E8F0> object, Ptr<u8> name, u32 index)) {
    constexpr Ptr<s8> guard = &g_replacement_object_is_ready;
    constexpr Ptr<Object_08BA458C> table = pointer_cast<Object_08BA458C>(&g_replacement_object_methods);
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(object), name, index);
        object->method_table = methods_08CC10C8;
        const Ptr<Object_0886AAA4_1> member = static_cast<u32>(operator_new(game, 0x14u));
        construct_member_and_static_handle(game, pointer_cast<Object_08880468>(member));
        object->member = member;
        if (*guard == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
                table->method_table = methods_08CC1100;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
    }
    const Ptr<Object_0886AAA4_1> member = object->member;
    object->table = table;
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), member);
}

// Constructor: two vtables (+0, +0x70), a new 0x54-byte block of four members at +0x74, the address of a lazily set up
// static at +0x78, then registers the members at +0x3C, +0 and +0x28 of the block with 0x0886AAA4.
GT_FUNCTION(0x0887F4FCu, construct_argument_child, Void, (Game &game, Ptr<Object_08875418_1> object, Ptr<u8> name, u32 index)) {
    constexpr Ptr<s8> guard = &g_argument_child_is_ready;
    constexpr Ptr<Object_08BA46C4> holder = pointer_cast<Object_08BA46C4>(&g_argument_child);
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(object), name, index);
        object->method_table = pointer_cast<Object_08BA5388>(methods_08CC1130);
        object->secondary_method_table = methods_08CC116C;
        const Ptr<Object_0887E1B0> block = static_cast<u32>(operator_new(game, 0x54u));
        construct_node_with_overrides(game, block);
        Class_08CBF868_construct_2(game, block + 0x14u);
        func_088710DC(game, block + 0x28u);
        Class_08CC16C0_construct_2(game, block + 0x3Cu);
        object->member_holder.f0 = block;
        if (*guard == 0) {
            if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
                holder->method_table = pointer_cast<Object_08BA46C4_0>(methods_08CC1198);
                cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
            }
        }
        const Ptr<Object_0887E1B0> last_member = object->member_holder.f0;
        object->member_holder.inner = pointer_cast<Object_0887F458_inner>(holder);
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), address_of(last_member->child));
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), object->member_holder.f0);
    }
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), object->member_holder.f0 + 0x28u);
}

// Hands (name, number) to the list at +0x50 of the object's block (+0x74), registering the list first if 0x0886A9A0(object, 5)
// says it is not. Returns 1 on success, otherwise calls 0x0886AA0C(object, 5) and returns 0.
GT_FUNCTION(0x0887F7E8u, add_entry_to_list, Void, (Game &game, Ptr<Object_0887F704> object, u32 name, u32 number)) {
    GT_FRAME(0x10u);
    if (get_child(game, pointer_cast<Object_0886A9A0>(object), 5u) == 0u) {
        attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(object), object->member_cell.f0 + 0x50u);
    }
    if (func_0886F874(game) == 0u) {
        remove_child(game, pointer_cast<Object_0886AA0C>(object), 5u);
    }
}

// Update: passes the time step (f12) to the member at +0x64 and to three members of the block at +0x74, then ends with a
// second call on the +0x64 member.
GT_FUNCTION(0x0887F9E0u, Class_08CC11C8_update_with_time_step, Word, (Game &game, Ptr<Object_0887F704> object, float step)) {
    {
        GT_FRAME(0x20u);
        func_0887C5A4(game, address_of(object->f64));
        func_0886F82C(game);
        swap_buffer_and_advance_time(game, object->member_cell.f0 + 0x4u, step);
        func_0886F86C(game);
    }
    return func_0887C5A4(game, address_of(object->f64));
}

// Destructor: unregisters entries 5, 2, 4, 6 and 3, releases the member at +0x74 through the allocator at +0x78, then
// runs the base destructor.
GT_FUNCTION(0x0887FBE0u, Class_08CC11C8_destroy, Word, (Game &game, Ptr<Object_0887F704> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = pointer_cast<Object_08BA47E0>(methods_08CC11C8);
        object->secondary_method_table = methods_08CC1204;
        for (const u32 entry : {5u, 2u, 4u, 6u, 3u}) remove_child(game, pointer_cast<Object_0886AA0C>(object), entry);
        const Ptr<Object_08BA4900> allocator = pointer_cast<Object_08BA4900>(object->member_cell.member);
        if (allocator != 0u) {
            call_virtual(game, allocator, 0u, {allocator, object->member_cell.f0});
            object->member_cell.member = 0u;
            object->member_cell.f0 = 0u;
        }
        object->secondary_method_table = methods_08CC1180;
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(object));
}

// Reads one tagged chunk (data node `node`) for `owner`: 'ITMF' creates the owner's item from a value and a name if it
// has none; 'RESF' adds a named entry, with or without an integer, according to its kind string.
GT_FUNCTION(0x0887FC90u, Class_08CC11C8_read_item_resource_chunk, Void, (Game &game, Ptr<Object_0887F704> owner, u32 node)) {
    constexpr u32 tag_itmf = 0x49544D46u;
    constexpr u32 tag_resf = 0x52455346u;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08AC2900, payload, 0x18u);
    GT_LOCAL(Object_0886C798, name, 0x1Cu);
    func_08AC26D4(game, pointer_cast<Object_08AC26D4>(&payload), 0u);
    const u32 tag = func_08AC2690(game, node);
    if (tag == tag_itmf) {
        const u32 value = read_child_string_026(game.rt, game.ctx, frame.at(0x8u), node, 0u);
        const u32 label = read_child_string_026(game.rt, game.ctx, frame.at(0x4u), node, 1u);
        if (value != 0u && label != 0u) {
            const Ptr<Object_0887F7C8_member> slot = pointer_cast<Object_0887F7C8_member>(owner->member_cell.f0);
            const Ptr<Object_0887E268> current = slot->current_item;
            if (current == 0u) {
                const Ptr<Object_0886AF24> context = owner->context;
                const Ptr<Object_0887E268> item = static_cast<u32>(operator_new(game, 0x78u));
                Class_08CC1090_construct_2(game, item, 0u, context);
                slot->current_item = item;
                const Ptr<Object_0887F7C8_member> holder = pointer_cast<Object_0887F7C8_member>(owner->member_cell.f0);
                if (holder->current_item != 0u) {
                    build_source_text_string(game, &name, owner->context, label);
                    func_0887E270(game);
                    func_0887E260(game);
                    release_name_026(game.rt, game.ctx, address_of(name), frame.at(0x0u));
                }
            }
        }
    } else if (tag == tag_resf) {
        const Ptr<u8> kind = read_child_string_026(game.rt, game.ctx, frame.at(0x14u), node, 0u);
        GT_LOCAL(u32, handle, 0x10u);
        lookup_variable_stride_entry(game, address_of(handle), node, 2u);
        const u32 child = handle;
        payload.f0 = child;
        func_08AC26DC(game);
        if (kind != 0u) {
            if (static_cast<u32>(libc_strcasecmp(game, kind, text_08CA03B8)) == 0u) {
                reset_state_fields(game, owner->member_cell.f0 + 0x28u);
                const Ptr<Object_0886AF24> context = owner->context;
                const u32 string = func_08AC2900(game, &payload);
                build_source_text_string(game, &name, context, string);
                set_member_source_from_text(game, owner, name.text);
                release_name_026(game.rt, game.ctx, address_of(name), frame.at(0x2u));
            } else if (static_cast<u32>(libc_strcasecmp(game, kind, text_08CA03BC)) == 0u) {
                const Ptr<Object_0886AF24> context = owner->context;
                const u32 string = func_08AC2900(game, &payload);
                build_source_text_string(game, &name, context, string);
                GT_LOCAL(Object_08AC28B8, extra, 0xCu);
                const u32 entry_name = name.text;
                lookup_variable_stride_entry(game, address_of(extra), node, 1u);
                const u32 number = func_08AC28B8(game, &extra);
                add_entry_to_list(game, owner, entry_name, number);
                func_08AC26DC(game);
                release_name_026(game.rt, game.ctx, address_of(name), frame.at(0x1u));
            } else if (static_cast<u32>(libc_strcasecmp(game, kind, text_08CA03C0)) != 0u) {
                libc_strcasecmp(game, kind, text_08CA03C4);
            }
        }
    }
    func_08AC26DC(game);
}

} // namespace gt::game
