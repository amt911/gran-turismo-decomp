// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 keep_temporary(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

void copy_words16(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 16u) {
        const u32 a = word(rt, source + offset);
        const u32 b = word(rt, source + offset + 4u);
        const u32 c = word(rt, source + offset + 8u);
        const u32 d = word(rt, source + offset + 12u);
        put(rt, destination + offset, a);
        put(rt, destination + offset + 4u, b);
        put(rt, destination + offset + 8u, c);
        put(rt, destination + offset + 12u, d);
    }
}

u32 word_unaligned(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) | (u8_at(rt, address + 3u) << 24);
}

void own_put_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 index = 0u; index < 4u; ++index) put8(rt, address + index, value >> (index * 8u));
}

u32 pool_release(Game &game, u32 bp) {
    constexpr u32 state = &g_pool_state;
    u32 at = word(game, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const u32 next = word(game, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(game, state + 0x20u, word(game, state + 0x20u) - word(game, bp + 4u));
    const u32 size = word(game, bp + 4u);
    const u32 after = word(game, at);
    u32 result = bp + (size << 3);
    if (result != after) {
        put(game, bp, after);
    } else {
        result = size + word(game, after + 4u);
        put(game, bp + 4u, result);
        put(game, bp, word(game, after));
    }
    const u32 at_size = word(game, at + 4u);
    result = (at_size << 3) + at;
    if (bp != result) {
        put(game, at, bp);
    } else {
        result = at_size + word(game, bp + 4u);
        put(game, at + 4u, result);
        put(game, at, word(game, bp));
    }
    put(game, state + 0x14u, at);
    return result;
}

void pool_setup(Game &game) {
    constexpr u32 state = &g_pool_state;
    constexpr u32 guard = &g_pool_state_is_ready;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, state + 0x18u, 0x1001u);
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put(game, state + 8u, 0u);
    put(game, state + 0x14u, &g_pool_list_sentinel);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0xCu, &g_pool_list_sentinel);
    put(game, state + 0x10u, 0u);
    cxa_guard_release(game, guard);
    libc_atexit(game, 0x088B8234u);
}

u32 checked(Game &game, u32 object, u32 message) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

u32 call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    u32 answer = 0u;
    u32 method_address = 0u;
    low_word_before(game, word(game, object)); answer = word(game, object);
    method_address = word(game, answer + slot);
    return call_address(game, method_address, arguments).v0;
}

} // namespace

// Class_08CC5DC8_update_vehicle_view(self, key, unused, mode): self->+0x240 = key, bytes +0x24C / +0x24D = 0, self->+0x244 = get_vehicle_if_type_one(self,
// key, mode). Without that object, +0x248 = -1. With it: the 16 bytes of its virtual slot 0x38 result go to +0x50 and those of
// slot 0x3C to +0x60, +0x80 = +0x1F8; is_slot_loaded(key, mode) non-zero runs update_first_view_record(self, +0x1FC); a changed mode
// (+0x248) runs call_method_along_chain over the words +0x250 / +0x25C / +0x260 / +0x254 and is stored. The word +0x1FC selects
// (0x23-entry table, 7 by default) the value stored at +0x284. Then func_08B4E648(self + 0x10); the 0x1D0-byte block at
// self + 0x10 is copied to 13 frame slots, each followed by apply_argument_along_chain (when the slot index equals +0x284) or the virtual
// slot 8 of the word at +0x250 + 4 * index; the slot of index +0x284 is copied back. For +0x284 == 1 and byte +0x24C clear,
// +0x80 = 0x4251B9A7; for 4, 35.0. For +0x284 in 3..5 the object func_089260EC(self) answering virtual slot 8 with 8 or 0x10
// non-zero restores another frame block over self + 0x10 and sets byte +0x24E; byte +0xC0 = 1 when that flag changed.
// Last transform_vector4_by_matrix(self + 0x1E4, self + 0x10, frame {0, 0, 0, 1.0}) and update_word_for_state(self).
GT_FUNCTION(0x08921F70u, Class_08CC5DC8_update_vehicle_view, Word, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> key, u32, u32 mode)) {
    GT_FRAME(0x17D0u);
    self->key = key;
    self->f24C[0u] = 0u;
    self->f24C[1u] = 0u;
    const Ptr<Object_08920064_result> object = get_vehicle_if_type_one(game, self, key, mode);
    self->target_vehicle = object;
    const Ptr<Object_08BDCDC4_result> area = address_of(self->area);
    if (object == 0u) {
        self->index = 0xFFFFFFFFu;
    } else {
        const Ptr<u32> first = call_virtual(game, object, 0x38u, {object}).v0;
        for (u32 index = 0u; index < 4u; ++index) self->f50[index] = first[index];
        const Ptr<Object_08920064_result> holder = self->target_vehicle;
        const Ptr<u32> second = call_virtual(game, holder, 0x3Cu, {holder}).v0;
        for (u32 index = 0u; index < 4u; ++index) self->f60[index] = second[index];
        bits(self->f80) = bits(self->f1F8);
        if (is_slot_loaded(game, key, mode) != 0u) update_first_view_record(game, self, self->state);
        if (mode != self->index) {
            call_method_along_chain(game, pointer_cast<Object_089262EC>(self->slots[0u].f0));
            call_method_along_chain(game, pointer_cast<Object_089262EC>(self->slots[3u].f0));
            call_method_along_chain(game, pointer_cast<Object_089262EC>(self->slots[4u].f0));
            call_method_along_chain(game, pointer_cast<Object_089262EC>(self->slots[1u].f0));
            self->index = mode;
        }
        // The value stored at +0x284 for each selector word (7 for anything out of the table).
        static const u8 kSelected[35] = {0, 3, 7, 7, 7, 5, 4, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
                                                   7, 7, 7, 7, 7, 7, 7, 7, 1, 7, 2, 2, 9, 9, 0xC, 8, 0xB};
        const u32 selector = self->state;
        self->kind = selector < 0x23u ? kSelected[selector] : 7u;
        func_08B4E648(game, area);
        u32 current = self->kind;
        for (u32 index = 0u; index < 13u; ++index) {
            const u32 slot = frame.at(0x10u) + index * 0x1D0u;
            copy_words16(game, slot, area, 0x1D0u);
            if (current == index) {
                apply_argument_along_chain(game, pointer_cast<Object_0892632C>(self->slots[index].f0), slot);
                current = self->kind;
            } else if (index != 0xCu) {
                const u32 entry = self->slots[index].f0;
                call_virtual(game, entry, 8u, {entry, slot});
                current = self->kind;
            }
        }
        copy_words16(game, area, frame.at(0x10u) + current * 0x1D0u, 0x1D0u);
        current = self->kind;
        if (current == 1u && self->f24C[0u] == 0u) self->f80 = float_of(0x4251B9A7u);
        if (current == 4u) self->f80 = float_of(0x420C0000u);
        const u32 previous = self->f24C[2u];
        self->f24C[2u] = 0u;
        u32 flag = 0u;
        if (current - 3u < 3u) {
            u32 holder_object = func_089260EC(game, pointer_cast<Object_089260EC>(self));
            bool accepted = call_virtual(game, holder_object, 8u, {holder_object, 8u}).v0 != 0u;
            if (!accepted) {
                holder_object = func_089260EC(game, pointer_cast<Object_089260EC>(self));
                accepted = call_virtual(game, holder_object, 8u, {holder_object, 0x10u}).v0 != 0u;
                if (!accepted) flag = self->f24C[2u];
            }
            if (accepted) {
                copy_words16(game, area, frame.at(0x1230u), 0x1D0u);
                flag = 1u;
                self->f24C[2u] = 1u;
            }
        }
        if ((flag & 0xFFu) != previous) self->changed_flag = 1u;
    }
    put_float(game, frame.at(0xCu), float_of(0x3F800000u));
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    transform_vector4_by_matrix(game, self + 0x1E4u, area, frame.at(0u));
    return update_word_for_state(game, self);
}

// apply_setting_defaults(self, unused, mode): initialises defaults in a settings record. mode 0xFFFFFFFF counts as 0. Byte +0 = 2;
// +0x11C / +0x112 take the constants at 0x08CDE69C / 0x08CDE69D when zero; +0x29 (when zero and byte +1 is not 4) = 0x1E / 0x32 /
// 0x64 by byte +0x128 (1 / 2 / other). func_089499F8(self) non-zero runs set_unset_value_to_limit(self). By byte +1: 8 sets byte +0xA8 = 5;
// 7 sets +0x129 = 8 and +0x12B = 0x19; 3 clears +0x11C / +0x112; 2 sets +0x15A = 1, clears them and, for mode 2 / 3, +0xA8 = 3 and
// adds the constants at 0x08CDE710 / 0x08CDE711 / 0x08CF3651 / 0x08CF3652 to the fields +0x66 / +0x7E / +0x9A / +0x9C / +0x92..+0x95
// and sets +0x68 / +0x80 from 0x08CDE70F / 0x08CDE70E. Halfwords +0x12 / +0x14 default to half of +0x10. Two 6-byte tables
// (0x08C8B494, 0x08C8B48C) are copied to +0x19C / +0x1A2 (byte +0x182 = 6) and +0x190 / +0x196 (byte +0x181 = 6) when
// those are unset. Many byte defaults follow (+0x1AA = 0x64, +0x1AB = 0x3C, +0x1FF.. = 1, +0x1F6.. = 2) and for the six 0xC0-byte
// blocks at +0x210: bytes +0x6E..+0x72 default 0x64, +0x73 0x46, +2 0x2D, +0xC 6 (with the 6-byte tables at 0x08CDE1AC / 0x08CDE1A4
// copied to +0x50 / +0x56), and +0x64..+0x83 default to the bytes at self +0x274...
GT_FUNCTION(0x08957478u, apply_setting_defaults, Void, (Game &game, Ptr<Object_0893C2C0> self, u32, u32 mode)) {
    if (~mode == 0u) mode = 0u;
    GT_FRAME(0x20u);
    self->f0 = 2u;
    if (self->f11C == 0u) self->f11C = g_f11c_default;
    if (self->f112 == 0u) self->f112 = g_f112_default;
    if (self->f29 == 0u && self->type != 4u) {
        const u32 style = self->layout;
        self->f29 = style == 1u ? 0x1Eu : style == 2u ? 0x32u : 0x64u;
    }
    if (func_089499F8(game, self) != 0u) set_unset_value_to_limit(game, self);
    const u32 kind = self->type;
    if (kind == 8u) self->fA8 = 5u;
    if (kind == 7u) {
        self->drivetrain_type = 8u;
        self->f12B = 0x19u;
    }
    if (kind == 3u) {
        self->f11C = 0u;
        self->f112 = 0u;
    }
    if (kind == 2u) {
        self->f15A = 1u;
        self->f11C = 0u;
        self->f112 = 0u;
        if (mode - 2u < 2u) {
            self->fA8 = 3u;
            self->axle_suspension_params[0u].fE += g_axle_fe_default_increment;
            self->axle_suspension_params[1u].fE += g_axle_fe_default_increment;
            self->f92 += g_08CF3652;
            self->f93 += g_08CF3652;
            self->front_height_mm += g_ride_height_default_increment;
            self->rear_height_mm += g_ride_height_default_increment;
            self->f94 += g_08CF3651;
            self->f95 += g_08CF3651;
            self->axle_suspension_params[0u].f10 = g_axle_0_f10_default;
            self->axle_suspension_params[1u].f10 = g_axle_1_f10_default;
        }
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s16>(self->x_position))) == 0u) {
        const u32 width = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->default_width)));
        self->x_position = static_cast<u32>(signed_of((width >> 31) + width) >> 1);
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s16>(self->f14))) == 0u) {
        const u32 width = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->default_width)));
        self->f14 = static_cast<u32>(signed_of((width >> 31) + width) >> 1);
    }
    const u32 head_word = g_08C8B494;
    const u32 head_half = g_08C8B498;
    const u32 tail_half = g_setting_defaults_tail_half;
    const u32 tail_word = g_setting_defaults_tail_word;
    const u32 second = frame.at(6u);
    own_put_unaligned(game, second, tail_word);
    put(game, frame.at(0u), head_word);
    put16(game, frame.at(4u), head_half);
    put16(game, frame.at(0xAu), tail_half);
    // Copies the two 6-byte tables from the frame to the two consecutive slots at `first` and `first + 6`.
    const auto copy_tables = [&](Ptr<Object_08957478_first_copy_tables> first, Ptr<u8> marker, u32 marker_value) {
        const u32 head = word_unaligned(game, frame.at(0u));
        const u32 tail = (u8_at(game, second) | (u8_at(game, second + 1u) << 8) | (u8_at(game, second + 2u) << 16) | (u8_at(game, second + 3u) << 24));
        const u32 head_a = u8_at(game, frame.at(4u));
        const u32 head_b = u8_at(game, frame.at(5u));
        const u32 tail_a = u8_at(game, frame.at(0xAu));
        const u32 tail_b = u8_at(game, frame.at(0xBu));
        own_put_unaligned(game, first, head);
        own_put_unaligned(game, first + 6u, tail);
        first->f5 = head_b;
        first->fB = tail_b;
        *marker = marker_value;
        first->f4 = head_a;
        first->fA = tail_a;
    };
    if (self->f182 == 0u) copy_tables(address_of(self->second_curve_tables), address_of(self->f182), 6u);
    if (self->first_curve_tables.f5 == 0u) copy_tables(address_of(self->first_curve_tables), address_of(self->f181), 6u);
    if (self->f1AA[0u] == 0u) self->f1AA[0u] = 0x64u;
    if (self->f1AA[1u] == 0u) self->f1AA[1u] = 0x3Cu;
    self->f1F0[15u] = 1u;
    self->f1F0[23u] = 2u;
    self->f1E0 = 1u;
    self->f1F0[2u] = 1u;
    self->f1F0[3u] = 1u;
    self->f1F0[4u] = 1u;
    self->f1F0[5u] = 1u;
    self->f1F0[13u] = 1u;
    self->f1F0[14u] = 1u;
    self->f1F0[6u] = 2u;
    self->f1F0[20u] = 2u;
    self->f1F0[21u] = 2u;
    self->f1F0[22u] = 2u;
    Ptr<Object_08941D74_1> block = address_of(self->front_tyre_parameters);
    for (u32 index = 0u; index < 6u; ++index, ++block) {
        for (u32 offset = 0u; offset < 5u; ++offset) {
            if (block->f64[offset + 10u] == 0u) block->f64[offset + 10u] = 0x64u;
        }
        if (block->f64[15u] == 0u) block->f64[15u] = 0x46u;
    }
    const Ptr<Object_08941D74_1> first_block = address_of(self->front_tyre_parameters);
    if (first_block->f64[20u] == 0u) first_block->f64[20u] = first_block->f64[0u];
    if (first_block->f64[21u] == 0u) first_block->f64[21u] = first_block->f64[1u];
    if (first_block->f64[22u] == 0u) first_block->f64[22u] = first_block->f64[9u];
    block = first_block;
    for (u32 index = 0u; index < 6u; ++index, ++block) {
        if (block->angle == 0u) block->angle = 0x2Du;
        if (block->count_fifth == 0u) {
            block->count_fifth = 6u;
            for (u32 offset = 0u; offset < 6u; ++offset) {
                block->f50[offset] = table_setting_defaults_f50[offset];
                block->f56[offset] = table_setting_defaults_f56[offset];
            }
        }
        for (u32 offset = 0u; offset < 0x20u; ++offset) {
            if (block->f64[offset] == 0u) block->f64[offset] = self->front_tyre_parameters.f64[offset];
        }
    }
}

// MRenderContext_translate(out, unused, count, args): out is assigned a value object built from the arguments. count == 2:
// mRootWindow_holder_from(frame +0x40, args) fills a string; with args->+4 == 0 the value is the literal 0x08C8C74C (String_from_text +
// StringObject_make), else convert_to_string(frame +0x3C, args + 4) fills a second string, resolve_translation_lookup_target(frame +0x40's object) and
// call_with_joined_path(that, +0x3C's object, func_08A6BF80(...)) look something up and, when found, its text becomes the value;
// otherwise out takes the +0x3C value. count >= 3 (else v0 = 1): mNode_holder_from / resolve_translation_lookup_target give a key, the object at
// args->+4 fills frame +0x3C (virtual slot 0xC) and the one at args->+8 (when set) frame +0x40; func_089B3688(key, +0x3C,
// +0x40 strings) finds the entry whose text becomes the value (String_from_text + StringObject_make) or, without one, out takes
// *(args + 8). The frame strings are released at the end (empty rep 0x08D74FD0, release String_free_block).
GT_FUNCTION(0x089AE690u, MRenderContext_translate, Void, (Game &game, u32 out, u32, u32 count, Ptr<Object_089AE690_3> args)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_089B3688_2, local_18, 0x18u);
    GT_LOCAL(Object_08B85EB8, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_40, 0x40u);
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    constexpr u32 kRelease = 0x08B8542Cu;
    // A value object from the C string `text` through the frame string at `string` and the value at `value`, assigned to out.
    const auto text_value = [&](u32 text, u32 string, u32 value, u32 tag, u32 release_tag) {
        String_from_text(game, frame.at(string), text, frame.at(tag));
        StringObject_make(game, frame.at(value), frame.at(string));
        keep_temporary(game, out, frame.at(value));
        release_string(game, frame.at(string), kEmpty, kRelease, frame.at(release_tag));
    };
    if (count == 2u) {
        mRootWindow_holder_from(game, address_of(local_40), address_of(args->root_window_holder));
        if (args->f4 == 0u) {
            text_value(table_render_context_text, 0x34u, 0x38u, 0xDu, 7u);
        } else {
            convert_to_string(game, frame.at(0x3Cu), address_of(args->f4));
            const Ptr<Object_08968668> first = checked(game, local_40, text_08CA5170);
            const Ptr<Object_089B3448> key = resolve_translation_lookup_target(game, first);
            const u32 second_raw = word(game, frame.at(0x3Cu));
            const Ptr<Object_08968668> first_object = local_40;
            const u32 second = checked(game, second_raw, text_08CA517C);
            const u32 second_value = func_08A6BF80(game, second);
            const u32 found = call_with_joined_path(game, key, first_object, second_value);
            if (found != 0u) {
                text_value(found, 0x2Cu, 0x30u, 0xCu, 6u);
            } else {
                {
                    u32 temporary = frame.at(0x3Cu);
                    if (out != temporary) gt_core_holder_reset(game, out, word(game, temporary));
                    gt_core_holder_destroy(game, temporary);
                }
                gt_core_holder_destroy(game, &local_40);
                return;
            }
            gt_core_holder_destroy(game, frame.at(0x3Cu));
        }
        gt_core_holder_destroy(game, &local_40);
        return;
    }
    if (signed_of(count) < 3) {
        return;
    }
    mNode_holder_from(game, address_of(local_28), args);
    const Ptr<Object_08968668> holder = checked(game, local_28, text_08CA5184);
    const Ptr<Object_089B3448> key = resolve_translation_lookup_target(game, holder);
    gt_core_holder_destroy(game, &local_28);
    const u32 first = checked(game, args->f4, text_08CA50BC);
    call_virtual(game, first, 0xCu, {frame.at(0x3Cu), first});
    const Ptr<Object_089AE690_second> second = args->f8;
    if (second == 0u) {
        text_value(table_render_context_text, 0x20u, 0x24u, 0xBu, 5u);
    } else {
        call_virtual_v1(game, second, 0xCu, {address_of(local_40), second});
        String_from_text(game, &local_1C, word(game, frame.at(0x3Cu)), frame.at(0xAu));
        String_from_text(game, pointer_cast<Object_08B85EB8>(&local_18), local_40, frame.at(9u));
        const u32 entry = func_089B3688(game, key, pointer_cast<u32>(&local_1C), &local_18);
        release_string(game, address_of(local_18), kEmpty, kRelease, frame.at(4u));
        release_string(game, address_of(local_1C), kEmpty, kRelease, frame.at(3u));
        if (entry != 0u) {
            text_value(entry, 0x10u, 0x14u, 8u, 2u);
        } else if (args + 8u != out) {
            gt_core_holder_reset(game, out, args->f8);
        }
        release_string(game, address_of(local_40), kEmpty, kRelease, frame.at(1u));
    }
    release_string(game, frame.at(0x3Cu), kEmpty, kRelease, frame.at(0u));
}

// insert_word_into_pool_vector(vector, position, value): the libstdc++ vector<word>::_M_insert_aux with the pool allocator inlined (the
// allocator of allocate_pool_block: state 0x08D75F5C, first-use set-up behind the guard byte 0x08D75F50). With room: the last word
// is copied one past the end, the end moves and [position, end - 1) is moved up one word (gt_libc_memmove) before
// *position = *value. Full: size words double (a word at the maximum 0x3FFFFFFF, throw_length_error(0x08CA0A48); -4 bytes on
// overflow); (bytes + 7) / 8 + 1 units are taken from the pool's ring (split or unlinked; a pass without fit asks
// allocate_aligned_with_retry(0x10, units * 8) for more, records it with insert_word_with_malloc_growth and merges it into the ring), the prefix is copied
// (copy_words_for_pool_vector_insert), the new word stored, the suffix copied, the old range destroyed (func_08BB1B8C) and its block returned to
// the ring; begin / end / capacity are replaced.
GT_FUNCTION(0x08BB3B64u, insert_word_into_pool_vector, Void, (Game &game, Ptr<Object_08BB3B64> vector, Ptr<Object_08BB1CDC_1> position, Ptr<Object_08BB3B64_2> value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BB13D4_2, local_4, 4u);
    constexpr Ptr<Object_08BB13D4> state = &g_pool_state;
    constexpr Ptr<u8> guard = pointer_cast<u8>(&g_pool_state_is_ready);
    Ptr<Object_08BB1CDC_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            end->f0 = word(game, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        const u32 bytes = (end - 4u - position) & ~3u;
        const Ptr<Object_08BB3B64_copy> copy = value->copy;
        gt_libc_memmove(game, end - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = copy;
        return;
    }
    const u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) throw_length_error(game, text_08CA0A48);
    u32 bytes;
    if (size == 0u) {
        bytes = 4u;
    } else {
        bytes = (size << 1) < size ? 0xFFFFFFFCu : (size << 1) << 2;
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard))) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, g_pool_vector_is_ready)) != 0u) {
            state->f18 = 0x1001u;
            state->name = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            state->f10 = 0u;
            state->end = 0u;
            state->capacity = 0u;
            state->f14 = pointer_cast<Object_08BB1544_name>(&g_pool_list_sentinel);
            state->f1C = 0u;
            state->f20 = 0u;
            state->f24 = 0u;
            state->begin = 0u;
            cxa_guard_release(game, g_pool_vector_is_ready);
            libc_atexit(game, 0x088B8234u);
        }
    }
    const u32 need = ((bytes + 7u) >> 3) + 1u;
    Ptr<Object_08BB1544_name> previous = state->f14;
    Ptr<Object_08BB1544_name> block = previous->next_block;
    u32 found_size = block->entries[0u].f0;
    Ptr<Object_08BB1B8C> pointer = 0u;
    for (;;) {
        if (!(found_size < need)) {
            u32 chosen = block;
            if (need == found_size) {
                previous->next_block = block->next_block;
            } else {
                const u32 rest = found_size - need;
                block->entries[0u].f0 = rest;
                chosen = block + (rest << 3);
                put(game, chosen + 4u, need);
            }
            const u32 used = need + state->f20;
            const u32 peak = state->f24;
            state->f14 = previous;
            state->f20 = used;
            if (peak < used) state->f24 = used;
            pointer = chosen + 8u;
            break;
        }
        if (state->f14 != block) {
            previous = block;
            block = previous->next_block;
            found_size = block->entries[0u].f0;
            continue;
        }
        u32 units = state->f18;
        if (!(need < units)) units = need;
        const u32 memory = allocate_aligned_with_retry(game, 0x10u, units << 3);
        local_4.f0 = memory;
        if (memory == 0u) break;
        const u32 growth = state->f18;
        Ptr<Object_08BB1314_1> vector_end = state->end;
        const u32 vector_capacity = state->capacity;
        state->f18 = growth + (growth >> 1);
        if (vector_end == vector_capacity) {
            insert_word_with_malloc_growth(game, state, pointer_cast<Object_08BB13D4_1>(vector_end), &local_4);
        } else {
            if (vector_end != 0u) {
                vector_end->f0 = memory;
                vector_end = state->end;
            }
            state->end = vector_end + 4u;
        }
        const Ptr<Object_08BB1544_name> fresh = local_4.f0;
        state->f1C = units + state->f1C;
        fresh->entries[0u].f0 = units;
        const u32 total = units + state->f20;
        state->f20 = total;
        if (fresh + 8u != 0u) {
            Ptr<Object_08BB1544_name> at = state->f14;
            for (;;) {
                const bool below = at < fresh;
                const Ptr<Object_08BB1544_name> next = at->next_block;
                if (below && fresh < next) break;
                if (at < next) {
                    at = next;
                    continue;
                }
                if (below || fresh < next) break;
                at = next;
            }
            state->f20 = total - fresh->entries[0u].f0;
            const u32 fresh_size = fresh->entries[0u].f0;
            const Ptr<Object_08BB1544_name> after = at->next_block;
            if (fresh + (fresh_size << 3) != after) {
                fresh->next_block = after;
            } else {
                const u32 after_size = after->entries[0u].f0;
                const Ptr<Object_08BB1544_name> after_next = after->next_block;
                fresh->entries[0u].f0 = fresh_size + after_size;
                fresh->next_block = after_next;
            }
            const u32 at_size = at->entries[0u].f0;
            if (fresh != at + (at_size << 3)) {
                at->next_block = fresh;
            } else {
                const u32 merged = fresh->entries[0u].f0;
                const Ptr<Object_08BB1544_name> merged_next = fresh->next_block;
                at->entries[0u].f0 = at_size + merged;
                at->next_block = merged_next;
            }
            state->f14 = at;
        }
        previous = state->f14;
        if (previous == 0u) break;
        block = previous->next_block;
        found_size = block->entries[0u].f0;
    }
    const Ptr<Object_08BB1B8C> begin_now = vector->begin;
    const Ptr<Object_08BB1B8C> slot = copy_words_for_pool_vector_insert(game, begin_now, position, pointer);
    Ptr<Object_08BB1B8C> after_slot = slot;
    if (slot != 0u) slot->f0 = value->copy;
    ++after_slot;
    const Ptr<Object_08BB1CDC_1> new_end = copy_words_for_pool_vector_insert(game, position, vector->end, after_slot);
    func_08BB1B8C(game, vector->begin, vector->end);
    const Ptr<Object_08BB1B8C> old_begin = vector->begin;
    if (old_begin != 0u) {
        pool_setup(game);
        pool_release(game, old_begin - 8u);
    }
    vector->capacity = bytes + pointer;
    vector->end = new_end;
    vector->begin = pointer;
}

} // namespace gt::game
