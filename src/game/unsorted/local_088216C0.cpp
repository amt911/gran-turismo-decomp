// Functions that share the helpers of this file.
#include "gt/types/0882.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table);
    return call_address(game, function, arguments);
}

void copy_block(Game &game, u32 to, u32 from) {
    for (u32 i = 0; i < 0xEDu; ++i) put8(game, to + i, static_cast<u8>(u8_at(game, from + i)));
}

void release_member(Game &game, u32 member) {
    if (member == 0u) return;
    u32 old = word(game, member + 4u);
    put(game, member + 4u, old - 1u);
    if (old != 1u) return;
    own_call_virtual(game, member, 8u, {member});
    old = word(game, member + 8u);
    put(game, member + 8u, old - 1u);
    if (old != 1u) return;
    own_call_virtual(game, member, 0xCu, {member});
}

s32 signed_square12(s32 value) {
    const s32 square = (static_cast<s32>(static_cast<u32>(value) * static_cast<u32>(value)) >> 12);
    return value < 0 ? -square : square;
}

} // namespace

// 0x088216C0 (a1 = mode, a2 = provider): with a1 > 0, builds the list from 0x08A98A70 / 0x08A98674(a2), walks its entries calling each one's
// virtual +0x84 / +0x50 and appending the result to a second list, then (unless a1 == 1 or the provider's virtual +0x3C is zero) re-reads the
// entries through 0x08821558. v0 = the last call's result (unchanged when a1 <= 0).
GT_FUNCTION(0x088216C0u, adhoc_init_01D3BC_sortCarCodeListByPower, Void, (Game &game, u32, s32 mode, u32 provider)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    put(game, frame.at(0x30u), provider);
    if (mode <= 0) return;
    hArray_new_object(game, &local_10);
    hArray_holder_from(game, &local_14, word(game, frame.at(0x30u)));
    for (u32 index = 0;; ++index) {
        Ptr<Object_088216C0_list> list = local_14;
        if (list == 0u) gt_core_null_object_check(game);
        const u32 begin = list->f14;
        const u32 end = list->f18;
        if (!(index < static_cast<u32>(static_cast<s32>(end - begin) >> 2))) break;
        list = local_14;
        if (list == 0u) gt_core_null_object_check(game);
        call_virtual(game, list, 0x84u, {address_of(local_C), list, index});
        Ptr<Object_0881B068> entry = local_C;
        if (entry == 0u) gt_core_null_object_check(game);
        const GuestResult size = call_virtual(game, entry, 0x50u, {entry});
        const u32 size_low = size.v0;
        const u32 size_high = size.v1;
        gt_core_holder_destroy(game, &local_C);
        create_car_parameter(game, frame.at(0x1Cu), 0u);
        make_car_parameter_holder(game, address_of(local_18), frame.at(0x1Cu), 0u);
        entry = local_18;
        if (entry == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088A61A4> resolved = func_08854678(game, entry);
        set_car_code(game, resolved, 0u, size_low, size_high);
        refresh_cached_performance_figures(game, resolved);
        Ptr<Object_08B8A03C> results = local_10;
        if (results == 0u) gt_core_null_object_check(game);
        ++results;
        const Ptr<Object_08B859C4_1> write = results->end;
        const u32 limit = results->capacity;
        if (write == limit) {
            insert_into_holder_vector(game, results, write, &local_18);
        } else {
            if (write != 0u) {
                Holder_copy_3(game, write, &local_18);
                results->end = results->end + 4u;
            } else {
                results->end = 4u;
            }
        }
        gt_core_holder_destroy(game, &local_18);
        release_info_and_object(game, frame.at(0x1Cu));
    }
    GT_LOCAL(Object_08821558, view, 8u);
    func_08A983E8(game, pointer_cast<u32>(&view), address_of(local_10));
    u32 flag = 1u;
    if (mode != 1) {
        const u32 queried = word(game, word(game, frame.at(0x30u)) + 4u);
        if (queried == 0u) gt_core_null_object_check(game);
        flag = call_virtual(game, queried, 0x3Cu, {queried}).v0 != 0u ? 1u : 0u;
    }
    sort_with_selected_comparator(game, &view, 0x088212F8u, flag);
    gt_core_holder_destroy(game, pointer_cast<u32>(&view));
    for (u32 index = 0;; ++index) {
        Ptr<Object_088216C0_list_v2> list = local_10;
        if (list == 0u) gt_core_null_object_check(game);
        const u32 begin = list->f14;
        const u32 end = list->f18;
        if (!(index < static_cast<u32>(static_cast<s32>(end - begin) >> 2))) break;
        list = local_10;
        if (list == 0u) gt_core_null_object_check(game);
        const u32 slot = index << 2;
        mCarParameter_holder_from(game, &local_4, list->f14 + slot);
        const Ptr<Object_0881B068> target = local_4;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 resolved = func_08854678(game, target);
        const u32 resolved_2 = gt_core_holder_destroy(game, &local_4); // s1 takes the result of 0x08854678 in the delay slot
        (void)resolved_2;
        const Ptr<Object_088216C0_owner> owner = local_14;
        if (owner == 0u) gt_core_null_object_check(game);
        const u64 pair = CarParameter_car_code(game, resolved);
        adhoc_new_long_object(game, &local_0, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
        const u32 destination = owner->destination_base + slot;
        if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
        gt_core_holder_destroy(game, &local_0);
    }
    gt_core_holder_destroy(game, &local_14);
    gt_core_holder_destroy(game, &local_10);
}

GT_FUNCTION(0x08AE8A1Cu, dispatch_scaled_voice_channel_events, Void, (Game &game, Ptr<Object_08AE8A1C> object, Ptr<Object_08AE8A1C_1> params)) {
    GT_FRAME(0x50u);
    s32 variant = 0;
    const s32 flags = params->flags;
    const Ptr<Object_08AE8A1C_table> table = object->table;
    s32 scale = object->scale;
    const Ptr<Object_08AE8A1C_extra> extra = table->extra;
    if ((flags & 0x10) != 0) scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(params->f8)) >> 12);
    if (table->f14 == 1u) {
        variant = object->variant;
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(table->variant_scales[variant].f0)))) >> 7);
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(table->variant_scales[variant].f1)))) >> 7);
        scale = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>((static_cast<s32>(extra->variant_scales[variant])))) >> 7);
    }
    s32 scale_x = scale;
    if ((flags & 4) != 0) scale_x = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(params->scale_x_factor)) >> 12);
    s32 scale_y = scale;
    if ((flags & 8) != 0) scale_y = (static_cast<s32>(static_cast<u32>(scale) * static_cast<u32>(params->scale_y_factor)) >> 12);
    const s32 factor_x = object->factor_x;
    const s32 factor_y = object->factor_y;
    const s32 mode = object->f50;
    const s32 x = (static_cast<s32>(static_cast<u32>(scale_x) * static_cast<u32>(factor_x)) >> 12);
    const s32 y = (static_cast<s32>(static_cast<u32>(scale_y) * static_cast<u32>(factor_y)) >> 12);
    s32 x_out = x;
    if (mode == 1) x_out = signed_square12(x);
    put(game, frame.at(4u), static_cast<u32>(x_out));
    s32 y_out = y;
    if (mode == 1) y_out = signed_square12(y);
    put(game, frame.at(8u), static_cast<u32>(y_out));
    s32 position = object->position;
    if ((flags & 0x20) != 0) position += params->fA;
    if (table->f14 == 1u) {
        position += (static_cast<s32>(table->variant_scales[variant].f2) - 0x40) << 4;
    }
    const u32 byte_flags = extra->f11;
    if ((byte_flags & 0xCu) != 0u) {
        const s32 base = static_cast<s32>(get_table_value_or_default(game, address_of(extra->base), 5u));
        position -= base;
        if ((byte_flags & 4u) != 0u) position = 0x2000 - position;
        if ((byte_flags & 8u) != 0u) position = 0;
        position += base;
    }
    put(game, frame.at(0u), byte_flags);
    put(game, frame.at(0xCu), static_cast<u32>(position));
    s32 limit = 0x1000;
    if ((flags & 0x1000) != 0) limit = params->f18;
    const u32 count_byte = object->cell.f6;
    put(game, frame.at(0x10u), static_cast<u32>(limit));
    put(game, frame.at(0x24u), static_cast<u32>(static_cast<s32>(static_cast<s8>(count_byte))));
    put(game, frame.at(0x20u), 0u);
    s32 first = object->f44;
    s32 second = object->f46;
    if ((flags & 0x40) != 0) first = (static_cast<s32>(static_cast<u32>(first) * static_cast<u32>(params->fC)) >> 12);
    if ((flags & 0x80) != 0) second = (static_cast<s32>(static_cast<u32>(second) * static_cast<u32>(params->second_factor)) >> 12);
    s32 first_out = first;
    if (mode == 1) first_out = signed_square12(first);
    put(game, frame.at(0x14u), static_cast<u32>(first_out));
    s32 second_out = second;
    if (mode == 1) second_out = signed_square12(second);
    put(game, frame.at(0x18u), static_cast<u32>(second_out));
    s32 count = static_cast<s8>(count_byte);
    if (count <= 0) return;
    u32 cell = object + 0x30u;
    for (s32 i = 0; i < count; ) {
        const s32 id = s16_at(game, cell + 8u);
        cell += 2u;
        if (id >= 0) {
            put(game, frame.at(0x1Cu), static_cast<u32>(i));
            dispatch_channel_event(game, static_cast<u32>(id), 4u, frame.at(0u), 0u);
            count = static_cast<s8>(object->cell.f6);
        }
        ++i;
        if (!(i < count)) break;
    }
}

// 0x08B23454 (a0 = destination block of 0xED bytes, a1 = source {+4 = provider, +8 = flag}): asks the provider (virtual +8) for a block
// (a null provider: the empty block 0x08B215B8), passes it through 0x08B22E94 when the flag is set, and copies the result to a0.
// v0 = a0.
GT_FUNCTION(0x08B23454u, Class_08CD95C0_get_provider_packet, Word, (Game &game, Ptr<Object_08B22C04> destination, Ptr<Object_08B23454_1> source)) {
    GT_FRAME(0x4C0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08B218A4, local_1DC, 0x1DCu);
    const u32 provider = source->provider;
    GT_LOCAL(Object_08B215B8, shaped, 0xEEu); // s1
    if (provider != 0u) {
        own_call_virtual(game, provider, 8u, {frame.at(0x2D0u), provider});
        copy_block(game, address_of(local_1DC), frame.at(0x2D0u));
        const Ptr<Object_08B22E94_2> flag = source->f8;
        if (flag == 0u) {
            copy_block(game, destination, address_of(local_1DC));
            return destination;
        }
        build_remapped_packet(game, frame.at(0x3C0u), &local_1DC, flag);
        copy_block(game, address_of(local_0), frame.at(0x3C0u));
        copy_block(game, address_of(shaped), address_of(local_0));
    } else {
        build_packet(game, &shaped, 0u, 0u, 0u, 0u);
    }
    copy_block(game, destination, address_of(shaped));
    return destination;
}

// 0x08BCFAC0 (a1 = object): releases the seven shared members at +0x40, +0x38, +0x2C, +0x24, +0x1C, +0x14, +0xC (in that order), then a tail
// call of 0x08B64654(a1). A null a1 returns at once.
GT_FUNCTION(0x08BCFAC0u, Class_08CC5370_release_members_and_delete, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        static constexpr u32 offsets[] = {0x40u, 0x38u, 0x2Cu, 0x24u, 0x1Cu, 0x10u + 4u, 0xCu};
        for (const u32 offset : offsets) release_member(game, word(game, object + offset));
    }
    operator_delete(game, object);
}

} // namespace gt::game
