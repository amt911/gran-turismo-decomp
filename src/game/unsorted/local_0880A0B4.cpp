// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08C9E.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/textures.hpp"
#include "gt/vfpu.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

u32 current_entry(Game &game, u32 self) {
    return word(game, self + 0xB0u) + (word(game, self + 0xB4u) << 6);
}

u32 element118(Game &game, u32 owner, u32 i) {
    return get_indexed_state_member(game, owner, i);
}

u32 cache_slot(Runtime &rt, u32 table, u32 key, u32 stamp_at) {
    const u32 stamp = word(rt, stamp_at);
    const u32 hash = (static_cast<u32>(static_cast<s32>(key) >> 3) ^ (stamp >> 4)) & 0x7FFu;
    return table + (hash << 4);
}

u32 point_data(Runtime &rt, u32 self, u32 bit, u32 base) {
    const u32 which = (word(rt, self + 0x140u) >> bit) & 1u;
    return word(rt, self + which * 12u + base);
}

u32 link_slot(Game &game, u32 link) {
    return get_entry_data(game, word(game, link + 0x8u), word(game, link + 0x4u));
}

void copy_words(Runtime &rt, u32 to, u32 from) {
    const u32 a = word(rt, from);
    const u32 b = word(rt, from + 0x4u);
    const u32 c = word(rt, from + 0x8u);
    const u32 d = word(rt, from + 0xCu);
    put(rt, to, a);
    put(rt, to + 0x4u, b);
    put(rt, to + 0x8u, c);
    put(rt, to + 0xCu, d);
}

u32 object8_byte(Game &game, u32 car, u32 offset) {
    const u32 object = word(game, car + 0x8u);
    return u8_at(game, object + offset);
}

enum class SourceResult { Value, NonZero, IsTwo };

u32 bswap32(u32 value) {
    return ((value & 0xFFu) << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

// The virtual at `slot` of *holder (object, holder, a, b), 0 when either is null.
u32 holder_call4(Game &game, u32 holder, u32 a, u32 b, u32 slot) {
    const u32 object = holder != 0u ? word(game, holder) : 0u;
    if (object == 0u) {
        return 0u;
    }
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + slot), {object, holder, a, b}).v0;
}

// The virtual at `slot` of *holder (object, holder, x), 0 when either is null (as get_voice_from_holder).
u32 holder_call_or0(Game &game, u32 holder, u32 x, u32 slot) {
    const u32 object = holder != 0u ? word(game, holder) : 0u;
    if (object == 0u) {
        return 0u;
    }
    low_word_before(game, word(game, object));
    return call_address(game, word(game, word(game, object) + slot), {object, holder, x}).v0;
}

u32 entry_1088(Game &game, u32 self, u32 i) {
    return word(game, self + 0x10u) + i * 1088u;
}

// The virtual at `slot` of *holder (object, holder, a, b, c); nothing (or 0, `zero_on_null`) when
// either is null. `c_mask` is applied to c first (0xFF for a bool argument).
void holder_call5_void(Game &game, u32 holder, u32 a, u32 b, u32 unmasked_c, u32 slot, u32 c_mask, bool zero_on_null) {
    const u32 c = unmasked_c & c_mask;
    const u32 object = holder != 0u ? word(game, holder) : 0u;
    if (object == 0u) {
        return;
    }
    call_address(game, word(game, word(game, object) + slot), {object, holder, a, b, c, b});
}

u32 mirror_target(Game &game, u32 self) {
    u32 answer = 0u;
    const u32 mirror = word(game, self + 0x2E4u);
    if (mirror == 0u) return 0u;
    answer = word(game, self + 0x1Cu);
    return answer == 0u ? mirror : 0u;
}

u32 checked_target(Game &game, u32 self) {
    const u32 object = word(game, self);
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    return object;
}

// Bit 19 of the flags at +0x60 set to `on`; unless bit 18 was set, sets it too and calls
// func_08A10820(this, the object at +0x74 if its +0x4 is set, else 0).
void update_flags(Game &game, u32 self, bool on) {
    u32 answer = 0u;
    const u32 flags = on ? word(game, self + 0x60u) | 0x80000u : word(game, self + 0x60u) & ~0x80000u;
    put(game, self + 0x60u, flags);
    if ((flags & 0x40000u) != 0u) return;
    put(game, self + 0x60u, flags | 0x40000u);
    u32 object = word(game, self + 0x74u);
    if (object != 0u) {
        answer = word(game, object + 0x4u);
        if (answer == 0u) object = 0u;
    }
    func_08A10820(game, self, object);
}

// When mWidget_get_packing(this) allows it: sets bit `bit` of the flags at +0x30 of the object at +0x80 to
// the bool argument, and marks +0xE4 (bit 2).
u32 allowed_bit(Game &game, u32 self, u32 on_word, unsigned bit) {
    const u32 on = on_word & 0xFFu;
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = mWidget_get_packing(game, self);
    }
    if (allowed == 0u) {
        return allowed;
    }
    const u32 object = word(game, self + 0x80u);
    const u32 flags = (word(game, object + 0x30u) & ~(1u << bit)) | ((on & 1u) << bit);
    put(game, object + 0x30u, flags);
    const u32 marks = word(game, self + 0xE4u) | 4u;
    put(game, self + 0xE4u, marks);
    return object;
}

// When mWidget_get_packing(this) allows it: sets bit `bit` of the flags at +0x30 of the object at +0x80 to
// the bool argument, and marks +0xE4 (bit 2).
void allowed_bit_void(Game &game, u32 self, u32 on_word, unsigned bit) {
    const u32 on = on_word & 0xFFu;
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = mWidget_get_packing(game, self);
    }
    if (allowed == 0u) {
        return;
    }
    const u32 object = word(game, self + 0x80u);
    const u32 flags = (word(game, object + 0x30u) & ~(1u << bit)) | ((on & 1u) << bit);
    put(game, object + 0x30u, flags);
    const u32 marks = word(game, self + 0xE4u) | 4u;
    put(game, self + 0xE4u, marks);
}

// When mWidget_get_packing(this) allows it and it changes: the signed halfword at `offset` of the object at
// +0x80 = value, and marks +0xE4 (bit 2).
void allowed_half(Game &game, u32 self, u32 value, u32 offset) {
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = mWidget_get_packing(game, self);
    }
    if (allowed == 0u) {
        return;
    }
    const u32 object = word(game, self + 0x80u);
    const auto old = static_cast<u32>(s16_at(game, object + offset));
    if (old == value) {
        return;
    }
    put16(game, object + offset, static_cast<u16>(value));
    const u32 marks = word(game, self + 0xE4u) | 4u;
    put(game, self + 0xE4u, marks);
}

// `push_back(x)` on the word vector at `vector` (begin, end, capacity); `grow(vector, end, &x)` when full.
u32 push_word_u32(Game &game, u32 owner, u32 x, u32 vector, u32 grow) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 vec = owner + vector;
    GT_FRAME(0x20u);
    put(game, frame.at(0u), x);
    u32 end = word(game, vec + 0x4u);
    answer = word(game, vec + 0x8u); result = answer;
    if (end == answer) {
        return call_address(game, grow, {vec, end, frame.at(0u)}).v0;
    }
    if (end != 0u) {
        put(game, end, x);
        end = word(game, vec + 0x4u);
    }
    put(game, vec + 0x4u, end + 4u);
    return result;
}

// `push_back(x)` on the word vector at `vector` (begin, end, capacity); `grow(vector, end, &x)` when full.
void push_word_void(Game &game, u32 owner, u32 x, u32 vector, u32 grow) {
    u32 answer = 0u;
    const u32 vec = owner + vector;
    GT_FRAME(0x20u);
    put(game, frame.at(0u), x);
    u32 end = word(game, vec + 0x4u);
    answer = word(game, vec + 0x8u);
    if (end == answer) {
        call_address(game, grow, {vec, end, frame.at(0u)});
        return;
    }
    if (end != 0u) {
        put(game, end, x);
        end = word(game, vec + 0x4u);
    }
    put(game, vec + 0x4u, end + 4u);
}

u32 push_word(Game &game, u32 owner, u32 x, u32 vector, u32 grow) {
    u32 result = 0u;
    u32 answer = 0u;
    const u32 vec = owner + vector;
    GT_FRAME(0x20u);
    put(game, frame.at(0u), x);
    u32 end = word(game, vec + 0x4u);
    answer = word(game, vec + 0x8u); result = answer;
    if (end == answer) {
        return call_address(game, grow, {vec, end, frame.at(0u)}).v0;
    }
    if (end != 0u) {
        put(game, end, x);
        end = word(game, vec + 0x4u);
    }
    put(game, vec + 0x4u, end + 4u);
    return result;
}

void release_block576(Game &game, u32 self) {
    const u32 block = word(game, self + 0x10u);
    if (block == 0u) return;
    put(game, self + 0x10u, 0u);
    {
        GT_FRAME(0x10u);
        (void)destroy_symbol_keyed_subtree(game, block, word(game, block + 0x8u));
    }
    free_memory(game, block);
}

// When mWidget_get_packing(this) allows it: a field (`mask` at `shift`) of the flags at +0x30 of the object at
// +0x80 set to `value`, marking +0xE4 (bit 2) — only when it changes, for `if_changed`.
u32 allowed_field(Game &game, u32 self, u32 raw_value, unsigned shift, u32 mask, bool if_changed) {
    u32 result = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 updated_flags = 0u;
    const u32 value = raw_value & (if_changed && mask == 3u ? 0xFFFFFFFFu : 0xFFu);
    {
        GT_FRAME(0x10u);
        answer = mWidget_get_packing(game, self); result = answer;
    }
    if (answer == 0u) return result;
    const u32 object = word(game, self + 0x80u);
    const u32 flags = word(game, object + 0x30u);
    answer_2 = (flags >> shift) & mask; result = answer_2;
    updated_flags = (flags & ~(mask << shift)) | ((value & mask) << shift);
    if (if_changed && answer_2 == value) return result;
    put(game, object + 0x30u, updated_flags);
    answer_3 = word(game, self + 0xE4u) | 4u; result = answer_3;
    put(game, self + 0xE4u, answer_3);
    return result;
}

// When mWidget_get_packing(this) allows it: a field (`mask` at `shift`) of the flags at +0x30 of the object at
// +0x80 set to `value`, marking +0xE4 (bit 2) — only when it changes, for `if_changed`.
void allowed_field_void(Game &game, u32 self, u32 raw_value, unsigned shift, u32 mask, bool if_changed) {
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 updated_flags = 0u;
    const u32 value = raw_value & (if_changed && mask == 3u ? 0xFFFFFFFFu : 0xFFu);
    {
        GT_FRAME(0x10u);
        answer = mWidget_get_packing(game, self);
    }
    if (answer == 0u) return;
    const u32 object = word(game, self + 0x80u);
    const u32 flags = word(game, object + 0x30u);
    answer_2 = (flags >> shift) & mask;
    updated_flags = (flags & ~(mask << shift)) | ((value & mask) << shift);
    if (if_changed && answer_2 == value) return;
    put(game, object + 0x30u, updated_flags);
    answer_3 = word(game, self + 0xE4u) | 4u;
    put(game, self + 0xE4u, answer_3);
}

float blend_by_progress(Game &game, u32 self, float x, u32 far, u32 near, bool near_in_record) {
    GT_FRAME(0x20u);
    const float t = func_089559C4(game, self) + x;
    const u32 record = func_089551B0(game, self);
    const float far_value = float_at(game, record + far);
    float near_value;
    if (near_in_record) near_value = float_at(game, func_089551B0(game, self) + near);
    else near_value = float_at(game, word(game, self + 0x8u) + near);
    return hot::psp_mul(t, far_value) + hot::psp_mul(near_value, 1.0f - t);
}

u32 object64_query(Game &game, u32 self, u32 a1) {
    const u32 object = word(game, word(game, self + 0xCu) + 0x40u);
    if (object == 0u) return 0u;
    return call_address(game, word(game, word(game, object) + 0x1Cu), {object, a1}).v0;
}

bool range_nonempty(Game &game, u32 x) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 range_end = 0u;
    answer = word(game, x + 0xCu);
    range_end = word(game, x + 0x4u);
    if (answer == 0u && range_end == 0u) return false;
    answer_2 = word(game, x);
    return answer_2 != range_end;
}

void apply_two_flags(Game &game, u32 object) {
    const auto first = s8_at(game, object + 0x150u);
    const auto second = s8_at(game, object + 0x151u);
    if ((first | second) == 0) return;
    {
        GT_FRAME(0x10u);
        (void)render::set_texture_option(game, 5u, first == 0 ? 1u : 0u);
    }
    render::set_texture_option(game, 6u, second == 0 ? 1u : 0u);
}

void release_string(Game &game, u32 data) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    GT_FRAME(0x20u);
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        (void)String_free_block(game, rep);
}

void release_string_v0(Game &game, u32 data, bool data_in_v0 = true) {
    u32 answer = 0u;
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    GT_FRAME(0x20u);
    answer = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(answer) <= 0) String_free_block(game, rep);
}

float blend_indexed(Game &game, u32 self, u32 i, float x, u32 far, u32 near_fn, u32 near) {
    GT_FRAME(0x20u);
    const float t = func_089559C4(game, self) + x;
    const u32 record = func_089551B0(game, self);
    const float far_value = float_at(game, record + (i << 2) + far);
    const float near_value = float_at(game, call_address(game, near_fn, {self, i}).v0 + near);
    return hot::psp_mul(t, far_value) + hot::psp_mul(near_value, 1.0f - t);
}

// The status refresh of refresh_status_bits / refresh_status_2 (inside call_enter_hook / call_leave_hook).
void refresh_status(Game &game, u32 self, u32 query, u32 keep_mask, bool flag6_gate) {
    const u32 handle = word(game, self + 0x98u);
    if (static_cast<s32>(handle) < 0) return;
    GT_FRAME(0x10u);
    (void)call_enter_hook(game);
    u32 status = word(game, self + 0xCu);
    const u32 bits = call_address(game, query, {handle}).v0;
    status = (status & ~keep_mask) | (bits & keep_mask);
    if (flag6_gate) status = (bits & 64u) != 0u ? status | 2u : status & ~2u;
    else status |= 32u;
    if ((bits & 4u) != 0u) status &= ~0x42u;
    if ((bits & 2u) == 0u) status = (status & ~2u) | 16u;
    put(game, self + 0xCu, status);
    call_leave_hook(game);
}

// Hands the property at this + `offset` to visitor's virtual +0x8 through a stack descriptor {vtable,
// empty name, -1, &field}; the descriptor's name string is released afterwards.
void visit_property_void(Game &game, u32 self, u32 visitor, u32 vtable, u32 offset) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    u32 name;
    {
        GT_FRAME(0x30u);
        put(game, frame.at(8u), kEmptyString);
        put(game, frame.at(12u), 0xFFFFFFFFu);
        put(game, frame.at(4u), vtable);
        put(game, frame.at(16u), self + offset);
        // `addiu a2, a0, offset; lw a3, 0(a1); lw v0, 8(a3); jalr v0` (all 119 users): the visitor's slot runs with
        // a2 = the field, a3 = its own vtable, v1 = -1 and v0 = itself.
        const u32 field = self + offset;
        const u32 visitor_vtable = word(game, visitor);
        call_pointer(game, word(game, visitor_vtable + 0x8u), {visitor, frame.at(4u), field, visitor_vtable});
        name = word(game, frame.at(8u));
        put(game, frame.at(4u), kPropertyBase);
    }
    release_string(game, name);
}

void visit_property(Game &game, u32 self, u32 visitor, u32 vtable, u32 offset) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    u32 name;
    {
        GT_FRAME(0x30u);
        put(game, frame.at(8u), kEmptyString);
        put(game, frame.at(12u), 0xFFFFFFFFu);
        put(game, frame.at(4u), vtable);
        put(game, frame.at(16u), self + offset);
        // `addiu a2, a0, offset; lw a3, 0(a1); lw v0, 8(a3); jalr v0` (all 119 users): the visitor's slot runs with
        // a2 = the field, a3 = its own vtable, v1 = -1 and v0 = itself.
        const u32 field = self + offset;
        const u32 visitor_vtable = word(game, visitor);
        call_pointer(game, word(game, visitor_vtable + 0x8u), {visitor, frame.at(4u), field, visitor_vtable});
        name = word(game, frame.at(8u));
        put(game, frame.at(4u), kPropertyBase);
    }
    release_string(game, name);
}

// When mWidget_get_packing allows: bits `a` and `b` of the +0x80 object's flags set, or bit `b` cleared; marks +0xE4.
u32 allowed_pair(Game &game, u32 self, u32 on_word, u32 a, u32 b) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        answer = mWidget_get_packing(game, self); result = answer;
    }
    if (answer == 0u) return result;
    const u32 object = word(game, self + 0x80u);
    if (on != 0u) {
        put(game, object + 0x30u, word(game, object + 0x30u) | a);
        const u32 again = word(game, self + 0x80u);
        put(game, again + 0x30u, word(game, again + 0x30u) | b);
    } else {
        put(game, object + 0x30u, word(game, object + 0x30u) & ~b);
    }
    answer_2 = word(game, self + 0xE4u) | 4u; result = answer_2;
    put(game, self + 0xE4u, answer_2);
    return result;
}

// The deleting destructor tail of the display nodes with a vector at +0xA8: `destroy(begin, end, &t)`,
// the storage freed (elements of 1 << shift bytes), mInterpolator_destroy_2, then 184 bytes freed.
void delete_node_with_vector(Game &game, u32 self, u32 vt0, u32 vt56, u32 destroy, unsigned shift, bool release_first) {
    put(game, self, vt0);
    put(game, self + 0x38u, vt56);
    GT_FRAME(0x20u);
    (void)call_address(game, destroy, {word(game, self + 0xA8u), word(game, self + 0xACu), frame.at(0u)});
    if (const u32 data = word(game, self + 0xA8u); data != 0u) {
        if (release_first) (void)gt_libc_free(game, data);
        else {
            const auto bytes = static_cast<u32>((static_cast<s32>(word(game, self + 0xB0u) - data) >> shift) << shift);
            (void)free_memory(game, data);
        }
    }
    (void)mInterpolator_destroy_2(game, self);
    free_memory(game, self);
}

void null_check(Game &game, u32 object, u32 message) {
    if (object == 0u) (void)gt_core_null_object_check(game);
}

// out = the shared object at `global` (Holder_copy), created on first use: `size` bytes built by
// `construct`, retained (gt_core_object_retain) and registered under `name` (append_node_locked) with the registry
// acquire_initialized_instance gives (`message` when it is missing).
void shared_singleton(Game &game, u32 out, u32 global, u32 size, u32 construct, u32 message, u32 name) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (word(game, global) == 0u) {
        const u32 object = allocate_memory(game, size, 4u);
        (void)call_address(game, construct, {object});
        put(game, global, object);
        (void)gt_core_object_retain(game, object);
        (void)acquire_initialized_instance(game, address_of(local_0));
        const u32 registry = local_0;
        if (registry == 0u) (void)gt_core_null_object_check(game);
        (void)append_node_locked(game, registry, name);
        (void)gt_core_holder_destroy(game, &local_0);
    }
    put(game, frame.at(4u), word(game, global));
    Holder_copy(game, out, frame.at(4u));
}

// out = an int value (adhoc_new_integer_object) from this +0x14 (mine) and what *holder's virtual `slot` returns
// (other): `op` '*', '+', '-', '&' or '|' combines them; 'g' (other >= mine), 'l' (other < mine), 'L'
// (other <= mine) and 'n' (other != mine) compare them (signed).
void int_value_op(Game &game, u32 self, u32 out, u32 arguments, char op, u32 slot = 0x3Cu) {
    const u32 object = word(game, arguments);
    const u32 mine = word(game, self + 0x14u);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 other = call_address(game, word(game, word(game, object) + slot), {object}).v0;
    const auto m = static_cast<s32>(mine), o = static_cast<s32>(other);
    u32 value = 0u;
    switch (op) {
    case '*': value = mine * other; break;
    case '+': value = mine + other; break;
    case '-': value = mine - other; break;
    case '&': value = mine & other; break;
    case '|': value = mine | other; break;
    case 'n': value = mine != other ? 1u : 0u; break;
    case 'g': value = o < m ? 0u : 1u; break;
    case 'l': value = o < m ? 1u : 0u; break;
    case 'L': value = m < o ? 0u : 1u; break;
    }
    (void)adhoc_new_integer_object(game, address_of(local_0), value);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

s32 trunc_word(float value) {
    constexpr s32 kMin = -2147483647 - 1, kMax = 2147483647;
    if (!std::isfinite(value)) return std::isinf(value) && std::signbit(value) ? kMin : kMax;
    const double input = value;
    if (input <= -2147483648.0) return kMin;
    if (input >= 2147483647.0) return kMax;
    return gt::trunc_word(input);
}

u32 read_property(Game &game, u32 visitor, u32 vtable, bool byte_value, u32 frame_bytes = 0x30u) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    Frame frame(game, frame_bytes);  // the original's: the visitor can keep the descriptor's address
    const u32 descriptor = frame.at(byte_value ? 4u : 8u);
    const u32 value = frame.at(byte_value ? 1u : 4u);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor + 0xCu, value);
    put(game, descriptor, vtable);
    // `lw a2, 0(a1); lw v0, 8(a2); jalr v0`: the visitor's slot runs with a2 = its own vtable and v0 = itself (every
    // one of the 73 users has that prologue).
    const u32 visitor_vtable = word(game, visitor);
    call_pointer(game, word(game, visitor_vtable + 0x8u), {visitor, descriptor, visitor_vtable});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
    return byte_value ? u8_at(game, value) : word(game, value);
}

// Copies a float[4] into the 44-byte transform at +0xD0 (created by create_transform when missing) at
// `offset`, then sets `flag` in its +0x28.
u32 set_transform_part(Game &game, u32 self, u32 source, u32 offset, u32 flag) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 transform = word(game, self + 0xD0u);
    if (transform == 0u) {
        GT_FRAME(0x10u);
        transform = create_transform(game);
        put(game, self + 0xD0u, transform);
    }
    const u32 at = transform + offset;
    if (at != source) {
        const u32 w = word(game, source + 0xCu);
        const u32 x = word(game, source);
        const u32 y = word(game, source + 0x4u);
        const u32 z = word(game, source + 0x8u);
        put(game, at + 0xCu, w);
        put(game, at + 0x0u, x);
        put(game, at + 0x4u, y);
        put(game, at + 0x8u, z);
        transform = word(game, self + 0xD0u);
    }
    answer = word(game, transform + 0x28u) | flag; result = answer;
    put(game, transform + 0x28u, answer);
    return result;
}

// Copies a float[4] into the 44-byte transform at +0xD0 (created by create_transform when missing) at
// `offset`, then sets `flag` in its +0x28.
void set_transform_part_void(Game &game, u32 self, u32 source, u32 offset, u32 flag) {
    u32 answer = 0u;
    u32 transform = word(game, self + 0xD0u);
    if (transform == 0u) {
        GT_FRAME(0x10u);
        transform = create_transform(game);
        put(game, self + 0xD0u, transform);
    }
    const u32 at = transform + offset;
    if (at != source) {
        const u32 w = word(game, source + 0xCu);
        const u32 x = word(game, source);
        const u32 y = word(game, source + 0x4u);
        const u32 z = word(game, source + 0x8u);
        put(game, at + 0xCu, w);
        put(game, at + 0x0u, x);
        put(game, at + 0x4u, y);
        put(game, at + 0x8u, z);
        transform = word(game, self + 0xD0u);
    }
    answer = word(game, transform + 0x28u) | flag;
    put(game, transform + 0x28u, answer);
}

void copy60(Runtime &rt, u32 dest, u32 source) {
    for (u32 i = 0; i < 60u; i += 4u) put(rt, dest + i, word(rt, source + i));
}

// out = an int value of this +0x14 divided by what the held object's virtual +0x3C returns (asked twice):
// the quotient, or the remainder — MIPS division, so a zero divisor gives -1 / 1 and leaves the dividend
// as the remainder, and INT_MIN / -1 stays INT_MIN.
void int_value_div(Game &game, u32 self, u32 out, u32 holder, bool remainder) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 object = word(game, holder);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x3Cu), {object});
    object = word(game, holder);
    const auto mine = static_cast<s32>(word(game, self + 0x14u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    const auto other = static_cast<s32>(call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0);
    u32 quotient;
    u32 rest;
    if (other == 0) {
        quotient = mine >= 0 ? 0xFFFFFFFFu : 1u;
        rest = static_cast<u32>(mine);
    } else if (mine == -2147483647 - 1 && other == -1) {
        quotient = 0x80000000u;
        rest = 0u;
    } else {
        quotient = static_cast<u32>(mine / other);
        rest = static_cast<u32>(mine % other);
    }
    (void)adhoc_new_integer_object(game, address_of(local_0), remainder ? rest : quotient);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Reads a float[4] property (descriptor vtable 0x08CCDA20) into a zeroed local, then `apply(this, &v)`.
void read_vec4_then(Game &game, u32 self, u32 visitor, u32 apply) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    GT_FRAME(0x50u);
    const u32 value = frame.at(4u);
    const u32 descriptor = frame.at(20u);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor, methods_08CCDA20);
    for (u32 at = 0; at < 16u; at += 4u) put(game, value + at, 0u);
    put(game, descriptor + 0xCu, value);
    ;  // `lw v1, 0(a1); lw v0, 8(v1); jalr v0`
    call_pointer(game, word(game, word(game, visitor) + 0x8u), {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
    call_address(game, apply, {self, value});
}

bool fetch_record(Game &game, u32 self, u32 key_at, u32 out) {
    const u32 low = word(game, self + key_at);
    const u32 high = word(game, self + key_at + 4u);
    const u32 store = SpecDB_instance(game);
    if (has_key_for_ids(game, store, 0u, low, high) == 0u) return false;
    (void)load_record_by_key(game, SpecDB_instance(game), 0u, low, high, out);
    return true;
}

// out = {0, 0, w, h} for the size get_rectangle_by_mode reports, or with a transform (+0xD0) and a positive size its
// four factors at `offset` applied (w, h, w, h).
void scaled_size(Game &game, u32 out, u32 x, u32 offset) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    (void)get_rectangle_by_mode(game, x, 0u, 0u, &local_0, &local_4);
    const float w = local_0, h = local_4;
    put(game, out + 0x0u, 0u);
    put(game, out + 0x4u, 0u);
    put(game, out + 0x8u, std::bit_cast<u32>(w));
    put(game, out + 0xCu, std::bit_cast<u32>(h));
    if (word(game, x + 0xD0u) == 0u || (!(0.0f < w) && !(0.0f < h))) return;
    auto factor = [&](u32 i) { return float_at(game, word(game, x + 0xD0u) + offset + 4u * i); };
    put(game, out + 0x0u, std::bit_cast<u32>(hot::psp_mul(w, factor(0u))));
    put(game, out + 0x4u, std::bit_cast<u32>(hot::psp_mul(factor(1u), h)));
    put(game, out + 0x8u, std::bit_cast<u32>(hot::psp_mul(factor(2u), w)));
    put(game, out + 0xCu, std::bit_cast<u32>(hot::psp_mul(factor(3u), h)));
}

// bind_member_slot_twenty and its twins: the binding of this's +0x0 object's member at `member` to the target's
// virtual +0x74 index (func_08BAA3A8, its result into out +0x25), then the transform construct_ordered_pair_fields builds
// with the 8-byte constant at `constant` handed to call_method_on_each_with_args.
u32 bind_member(Game &game, u32 self, u32 out, u32 target, u32 member, u32 constant) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08BAA444_3, local_0, 0u);
    GT_LOCAL(Object_08BAA778, local_50, 0x50u);
    const u32 object = word(game, self) + member;
    const u32 index = call_pointer(game, word(game, word(game, target) + 0x74u), {target}).v0;
    put8(game, out + 37u, static_cast<u8>(func_08BAA3A8(game, object, index)));
    const u32 base = word(game, self);
    put(game, frame.at(20u), 0u);
    put(game, frame.at(16u), word(game, base));
    local_0.f0 = word(game, constant);
    put(game, frame.at(12u), word(game, base + 4u));
    local_0.f4 = word(game, constant + 4u);
    put(game, frame.at(8u), 0u);
    (void)construct_ordered_pair_fields(game, frame.at(64u), out, target, &local_0);
    for (u32 i = 0; i < 16u; i += 4u) put(game, frame.at(24u + i), word(game, frame.at(64u + i)));
    return call_method_on_each_with_args(game, &local_50, frame.at(16u), frame.at(8u), frame.at(24u));
}

// A colour property (descriptor vtable 0x08CCE190: a float[4] defaulting to 1 and a word to -1) read into the
// colour at this + `offset` (kVec4Assign, then +0x10).
void read_color_into(Game &game, u32 self, u32 visitor, u32 offset) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    const u32 colour = self + offset;
    GT_FRAME(0x60u);
    const u32 value = frame.at(32u);
    const u32 descriptor = frame.at(4u);
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, descriptor + 0x4u, kEmptyString);
    put(game, value, one);
    put(game, descriptor + 0x8u, 0xFFFFFFFFu);
    put(game, descriptor, methods_08CCE190);
    for (const u32 at : {12u, 8u, 4u}) put(game, value + at, one);
    put(game, value + 16u, 0xFFFFFFFFu);
    put(game, descriptor + 0xCu, value);
    ;  // `move v1, a0; li a2, -1; lw a3, 0(a1); lw v0, 8(a3); jalr v0`
    const u32 visitor_vtable = word(game, visitor);
    call_pointer(game, word(game, word(game, visitor) + 0x8u), {visitor, descriptor, 0xFFFFFFFFu, visitor_vtable});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 0x4u));
    if (colour == value) return;
    Vector4_assign(game, colour, value);
    put(game, colour + 16u, word(game, value + 16u));
}

// out = a bool value comparing this's string (+0x14) with the one the held object's virtual +0xC gives — by
// memcmp (gt_libc_memcmp) over the shorter length, then by length: 'l' (mine < other), '=' or '!'.
void string_compare_value(Game &game, u32 self, u32 out, u32 arguments, char mode) {
    const u32 object = word(game, arguments);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[3], local_8, 8u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {address_of(local_4), object});
    const u32 other = local_4;
    const u32 mine = word(game, self + 20u);
    // the not-equal variant compares the other way round; equality does not care
    const u32 first = mode == '!' ? other : mine;
    const u32 second = mode == '!' ? mine : other;
    const u32 first_length = word(game, first - 12u);
    const u32 second_length = word(game, second - 12u);
    local_8[1] = first_length;
    local_8[2] = second_length;
    u32 order = first_length - second_length;
    const u32 shorter = second_length < first_length ? second_length : first_length;
    if (const u32 compared = gt_libc_memcmp(game, first, second, shorter); compared != 0u) order = compared;
    const u32 flag = mode == 'l' ? order >> 31 : mode == '=' ? (order == 0u ? 1u : 0u) : (order != 0u ? 1u : 0u);
    (void)adhoc_new_bool_object(game, address_of(local_8[0]), flag);
    if (out != address_of(local_8[0])) (void)gt_core_holder_reset(game, out, local_8[0]);
    (void)gt_core_holder_destroy(game, &local_8[0]);
    release_string(game, local_4);
}

// The destructor of mColorFace_construct_2's panel: its member +0x10C (destroy_range_and_free), the vectors +0x100
// (destroy_element_range_2, freed whole), +0xF4 and +0xE8 (func_08BEEA84, storage freed), base mWidget_destroy_2; 432 bytes
// freed for `deleting`.
void destroy_panel_void(Game &game, u32 self, bool deleting) {
    put(game, self, methods_of_mColorFace);
    put(game, self + 56u, methods_08CBC4C0);
    GT_FRAME(0x20u);
    (void)destroy_range_and_free(game, self + 268u);
    (void)destroy_element_range_2(game, word(game, self + 256u), word(game, self + 260u));
    if (const u32 data = word(game, self + 256u); data != 0u) (void)gt_libc_free(game, data);
    for (const auto [vector, scratch] : {std::pair{244u, 1u}, std::pair{232u, 0u}}) {
        (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
        if (const u32 data = word(game, self + vector); data != 0u)
            (void)free_memory(game, data);
    }
    mWidget_destroy_2(game, self);
    if (deleting) free_memory(game, self);
}

u32 swap_bytes(u32 value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

void copy_flag_bits(Runtime &rt, u32 self, u32 source, u32 offset, unsigned count, u32 flags) {
    for (unsigned bit = 0; bit < count; ++bit) {
        flags = (flags & ~(1u << bit)) | (((word(rt, source + offset) >> bit) & 1u) << bit);
        put(rt, self + offset, flags);
    }
}

u32 channel_byte(float value) {
    const float scaled = hot::psp_mul(value, 255.0f);
    auto converted = static_cast<u32>(trunc_word(scaled));
    if (2147483648.0f <= scaled) converted = static_cast<u32>(trunc_word(scaled - 2147483648.0f)) | 0x80000000u;
    return converted < 256u ? converted : 255u;
}

u32 colour_from(Game &game, u32 self, u32 first) {
    return func_089324EC(game, self, u8_at(game, first), u8_at(game, first + 2u), u8_at(game, first + 1u));
}

// The constructor tail of func_089BCCDC / func_08A02C2C: after `base(this)`, every name of the list
// `first(0)` gives (next at +0xC) is copied (String_from_text / String_copy) and inserted with its node
// (find_or_insert_string_key_3).
void register_names(Game &game, u32 self, u32 base, u32 first) {
    GT_FRAME(0x50u);
    (void)call_address(game, base, {self});
    for (u32 node = call_address(game, first, {0u}).v0; node != 0u; node = word(game, node + 12u)) {
        (void)String_from_text(game, frame.at(4u), word(game, node), frame.at(2u));
        (void)String_copy(game, frame.at(16u), frame.at(4u));
        put(game, frame.at(20u), node);
        const u64 inserted = find_or_insert_string_key_3(game, self, frame.at(16u));
        put(game, frame.at(36u), static_cast<u32>(inserted >> 32));
        put(game, frame.at(8u), static_cast<u32>(inserted));
        put8(game, frame.at(12u), u8_at(game, frame.at(36u)));
        put(game, frame.at(32u), static_cast<u32>(inserted));
        release_string(game, word(game, frame.at(16u)));
        release_string(game, word(game, frame.at(4u)));
    }
}

void release_shared(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return;
    (void)call_address(game, word(game, word(game, control) + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return;
    (void)call_address(game, word(game, word(game, control) + 12u), {control});
}

void release_shared_v0(Game &game, u32 control) {
    if (control == 0u) return;
    const u32 uses = word(game, control + 4u);
    put(game, control + 4u, uses - 1u);
    if (uses != 1u) return;
    call_address(game, word(game, word(game, control) + 8u), {control});
    const u32 weak = word(game, control + 8u);
    put(game, control + 8u, weak - 1u);
    if (weak != 1u) return;
    call_address(game, word(game, word(game, control) + 12u), {control});
}

// For each of this's items (count: virtual `count`, item i as a shared pointer: virtual `get`) the filter
// accepts (its virtual +0x1C(i) gives a value), the item's virtual `apply`(x, value); then the item's
// reference is dropped.
void apply_to_items(Game &game, u32 self, u32 x, u32 filter, u32 count, u32 get, u32 apply) {
    if (filter == 0u) return;
    GT_FRAME(0x30u);
    const auto n = static_cast<s32>(call_address(game, word(game, word(game, self) + count), {self, x, filter}).v0);
    for (s32 i = 0; i < n; ++i) {
        const auto index = static_cast<u32>(i);
        (void)call_address(game, word(game, word(game, self) + get), {frame.at(0u), self, index});
        if (word(game, frame.at(0u)) != 0u) {
            if (const u32 value = call_address(game, word(game, word(game, filter) + 28u), {filter, index}).v0; value != 0u) {
                const u32 item = word(game, frame.at(0u));
                (void)call_address(game, word(game, word(game, item) + apply), {item, x, value});
            }
        }
        release_shared(game, word(game, frame.at(4u)));
    }
}

// Attaches a new 52-byte component (hCode_construct_2 of source's +0x28) as the holder at this + `member`, lets it
// read the source (load_from_stream), names it with the string at `name` (String_assign on its record's +0x2C)
// and gives the record this's +0x4 >> 8 at +0x30.
void attach_component_void(Game &game, u32 self, u32 source, u32 member, u32 name_holder, bool own_name) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 kind = word(game, source + 40u);
    const u32 component = allocate_memory(game, 52u, 4u);
    (void)hCode_construct_2(game, component, kind);
    local_0 = component;
    (void)Holder_copy(game, &local_4, address_of(local_0));
    if (self + member != address_of(local_4)) (void)gt_core_holder_reset(game, self + member, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    u32 held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)load_from_stream(game, held, source);
    held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const u32 name = own_name ? word(game, self + 8u) + 4u : word(game, name_holder) + 4u;
    u32 record = word(game, held + 48u);
    if (record == 0u) (void)gt_core_null_object_check(game);
    (void)String_assign(game, record + 44u, name);
    held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const u32 flags = word(game, self + 4u);
    record = word(game, held + 48u);
    if (record == 0u) (void)gt_core_null_object_check(game);
    put(game, record + 48u, flags >> 8);
}

u32 attach_component(Game &game, u32 self, u32 source, u32 member, u32 name_holder, bool own_name) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 kind = word(game, source + 40u);
    const u32 component = allocate_memory(game, 52u, 4u);
    (void)hCode_construct_2(game, component, kind);
    local_0 = component;
    (void)Holder_copy(game, &local_4, address_of(local_0));
    if (self + member != address_of(local_4)) (void)gt_core_holder_reset(game, self + member, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    u32 held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)load_from_stream(game, held, source);
    held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const u32 name = own_name ? word(game, self + 8u) + 4u : word(game, name_holder) + 4u;
    u32 record = word(game, held + 48u);
    if (record == 0u) (void)gt_core_null_object_check(game);
    (void)(result = String_assign(game, record + 44u, name));
    held = word(game, self + member);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const u32 flags = word(game, self + 4u);
    record = word(game, held + 48u);
    if (record == 0u) (void)gt_core_null_object_check(game);
    put(game, record + 48u, flags >> 8);
    return result;
}

// The steps of a settings object (get_root_transition of this): `apply(settings, this)` once mRootTransition_root_window — and,
// when `ready`, is_active — allow it.
void settings_step(Game &game, u32 self, bool ready, u32 apply, bool clear_flag) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)get_root_transition(game, address_of(local_0), self);
    const auto settings = [&] {
        const u32 object = local_0;
        null_check(game, object, text_08CA50AC);
        return object;
    };
    bool allowed = mRootTransition_root_window(game, settings()) != 0u;
    if (allowed && ready) allowed = is_active(game, settings()) != 0u;
    if (allowed) {
        if (clear_flag) put8(game, self + 108u, 0u);
        (void)call_address(game, apply, {settings(), self});
    }
    gt_core_holder_destroy(game, &local_0);
}

void push_value(Game &game, u32 vector, u32 item) {
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        (void)insert_into_holder_vector(game, vector, end, item);
        return;
    }
    if (end != 0u) {
        (void)Holder_copy_3(game, end, item);
        end = word(game, vector + 4u);
    }
    put(game, vector + 4u, end + 4u);
}

// A float setting of the options object (mScaleBar_holder_from): mode 0 reads it (`get`) into out as a value
// (adhoc_new_float_object), mode 1 sets it (`set`) from the held object's virtual +0x54.
void float_setting(Game &game, u32 out, u32 source, u32 mode, u32 holder, u32 get, u32 set) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        (void)mScaleBar_holder_from(game, address_of(local_4), source);
        const u32 options = local_4;
        if (options == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_float_object(game, address_of(local_0), call_address(game, get, {options}).f0);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)mScaleBar_holder_from(game, address_of(local_4), source);
        const u32 options = local_4;
        if (options == 0u) (void)gt_core_null_object_check(game);
        const u32 held = word(game, holder);
        if (held == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, set, {options}, {call_address(game, word(game, word(game, held) + 84u), {held}).f0});
        gt_core_holder_destroy(game, &local_4);
    }
}

struct TargetSetting {
    u32 make;
    u32 convert;
    u32 target_message;
    u32 held_message;
    u32 get;
    u32 set;
    bool as_bool;
    u32 slot;
};

void target_setting_void(Game &game, u32 out, u32 source, u32 n, u32 holder, const TargetSetting &setting) {
    const bool assign = static_cast<s32>(n) > 0;
    GT_FRAME(0x30u);
    const u32 made = frame.at(assign ? setting.slot : 4u);
    (void)call_address(game, setting.make, {made, source, n, holder});
    const u32 object = word(game, made);
    {
        u32 message = setting.target_message;
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    const u32 target = call_address(game, setting.convert, {object}).v0;
    (void)gt_core_holder_destroy(game, made);
    if (assign) {
        const u32 held = word(game, holder);
        {
            u32 message = setting.held_message;
            if (held == 0u) (void)gt_core_null_object_check(game);
        }
        const u32 value = call_address(game, word(game, word(game, held) + 60u), {held}).v0;
        call_address(game, setting.set, {target, setting.as_bool ? (value != 0u ? 1u : 0u) : value});
        return;
    }
    (void)adhoc_new_integer_object(game, frame.at(0u), call_address(game, setting.get, {target}).v0);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

void assign_shared(Game &game, u32 to, u32 from) {
    put(game, to, word(game, from));
    const u32 control = word(game, from + 4u);
    if (control == word(game, to + 4u)) return;
    if (control != 0u) put(game, control + 4u, word(game, control + 4u) + 1u);
    release_shared(game, word(game, to + 4u));
    put(game, to + 4u, control);
}

u32 member_setting(Game &game, u32 out, u32 context, u32 mode, u32 holder, bool get, u32 make, u32 owner_message, u32 held_message, u32 offset, bool is_float) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (get) {
        (void)call_address(game, make, {address_of(local_4), context, mode, holder});
        const u32 owner = local_4;
        if (owner == 0u) (void)gt_core_null_object_check(game);
        if (is_float)
            (void)adhoc_new_float_object(game, address_of(local_8), float_at(game, owner + offset));
        else
            (void)adhoc_new_integer_object(game, address_of(local_8), word(game, owner + offset));
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        return gt_core_holder_destroy(game, &local_4);
    }
    (void)call_address(game, make, {address_of(local_0), context, mode, holder});
    const u32 owner = local_0;
    if (owner == 0u) (void)gt_core_null_object_check(game);
    const u32 held = word(game, holder);
    if (held == 0u) (void)gt_core_null_object_check(game);
    const GuestResult value = call_address(game, word(game, word(game, held) + (is_float ? 84u : 60u)), {held});
    put(game, owner + offset, is_float ? std::bit_cast<u32>(value.f0) : value.v0);
    return gt_core_holder_destroy(game, &local_0);
}

void object0_byte(Runtime &rt, u32 self, u32 offset, u32 value) {
    put8(rt, word(rt, self) + offset, value);
}

void copy_block(Runtime &rt, u32 to, u32 from, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 forward_pair_484(Game &game, u32 self, u32 other_owner, u32 target) {
    const u32 object = word(game, self + 484u);
    if (object == 0u) return 0u;
    const u32 other = other_owner == 0u ? 0u : word(game, other_owner + 484u);
    GT_FRAME(0x10u);
    return call_address(game, target, {object, other}).v0;
}

void push_list_node(Runtime &rt, u32 self, u32 node, u32 head) {
    const u32 old = word(rt, head);
    put(rt, node + 4u, self);
    put(rt, node, old);
    put(rt, head, node);
}

u32 init_once(Game &game, u32 slot, u32 a, u32 b) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, slot); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    answer_2 = get_string_or_default(game, a, b); result = answer_2;
    put(game, slot, answer_2);
    return result;
}

u32 load_unaligned32(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) |
           (u8_at(rt, address + 3u) << 24);
}

void store_unaligned32(Runtime &rt, u32 address, u32 value) {
    for (u32 k = 0u; k < 4u; ++k) put8(rt, address + k, (value >> (8u * k)) & 255u);
}

float unsigned_to_float(u32 v) {
    if (static_cast<s32>(v) >= 0) return static_cast<float>(static_cast<s32>(v));
    const float half = static_cast<float>(static_cast<s32>((v & 1u) | (v >> 1)));
    return half + half;
}

// A destructor: vtable (and a second one at +0x38 when given), the member pair at `offset` released (the virtual +0x0 of the
// object +offset+4 with the word +offset, both cleared), `base(this)`, then free_memory(this, size, 4) (tail call).
void destructor_with_pair_void(Game &game, u32 self, u32 vtable, u32 vtable2, u32 offset, u32 base, u32 size) {
    put(game, self, vtable);
    if (vtable2 != 0u) put(game, self + 56u, vtable2);
    {
        GT_FRAME(0x10u);
        const u32 object = word(game, self + offset + 4u);
        if (object != 0u) {
            (void)call_address(game, word(game, word(game, object) + 0u), {object, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
        (void)call_address(game, base, {self});
    }
    free_memory(game, self);
}

void guarded_static_object(Game &game, u32 guard, u32 object, u32 vtable) {
    GT_FRAME(0x10u);
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, object, vtable);
    (void)cxa_guard_release(game, guard);
}

} // namespace

GT_FUNCTION(0x0880A0B4u, mRenderControl_destroy_and_free, Void, (Game &game, Ptr<mRenderControl> self)) {
    destructor_with_pair_void(game, self, methods_of_mRenderControl, methods_08CB9ED0, 280u, 0x08A0298Cu, 288u);
}

GT_FUNCTION(0x0880F634u, mRaceDisplayFace_destroy_and_free, Void, (Game &game, Ptr<mRaceDisplayFace> self)) {
    destructor_with_pair_void(game, self, methods_of_mRaceDisplayFace, methods_08CB99E0, 232u, 0x0896BC0Cu, 240u);
}

// set_effect_frame(this, i): the effect +0x94, unless in mode 2 (get_vertex_count), is set up (mode 6 at +0xE8,
// two slots each by resize_vertices / resize_texture_coords, a scale from the table +0x214 by its +0x8) by
// set_vertex_rect; then set_texcoord_rect gets entry i of that table (16 bytes from +0x300).
GT_FUNCTION(0x088102A8u, set_effect_frame, Void, (Game &game, Ptr<Object_088102A8> self, u32 i)) {
    const Ptr<mImageShape> effect = self->effect;
    if (effect == 0u) return;
    {
        GT_FRAME(0x20u);
        if (get_vertex_count(game, effect) != 2u) {
            const Ptr<Object_088102A8_table> table = self->table;
            const auto count = static_cast<u32>(trunc_word(table->count));
            const Ptr<Vector4> entry = address_of(table->entries[2u - count]);
            const float y = hot::psp_mul(entry->w, table->y_scale);
            const float x = hot::psp_mul(entry->z, table->x_scale);
            effect->digit_count = 6u;
            (void)resize_vertices(game, effect, 2u);
            (void)resize_texture_coords(game, effect, 2u);
            (void)set_vertex_rect(game, effect, 0u, 0.0f, 0.0f, x, y);
        }
    }
    const Ptr<Object_088102A8_table> table = self->table;
    const auto count = static_cast<u32>(trunc_word(table->count));
    const Ptr<Vector4> entry = address_of(table->entries[i - (count - 1u)]);
    const float entry_x = entry->x;
    const float entry_w = entry->w;
    const float entry_y = entry->y;
    const float entry_z = entry->z;
    set_texcoord_rect(game, effect, 0u, entry_x, entry_y, entry_z, entry_w);
}

// Destructors that release a member pair: mGadgetCondition_destroy_and_free / mGameCondition_destroy_and_free / mVoucher_destroy_and_free / mSaveDataUtilPSP_destroy_and_free (+0x14, base SlotObject_destroy,
// size 28), mRaceDisplayFace_destroy_and_free (+0xE8, base mWidget_destroy_2, size 240, two vtables), mRenderControl_destroy_and_free (+0x118, base mComposite_destroy_2,
// size 288, two vtables).
GT_FUNCTION(0x08844C18u, mGadgetCondition_destroy_and_free, Void, (Game &game, Ptr<mGadgetCondition> self)) {
    destructor_with_pair_void(game, self, methods_of_mGadgetCondition, 0u, 20u, 0x08A780B0u, 28u);
}

GT_FUNCTION(0x08845B38u, mGameCondition_destroy_and_free, Void, (Game &game, Ptr<mGameCondition> self)) {
    destructor_with_pair_void(game, self, methods_of_mGameCondition, 0u, 20u, 0x08A780B0u, 28u);
}

// MRaceParameter_race_limit_laps(holder *out, a, n, holder): an integer setting of the target mRaceParameter_holder_from gives
// (func_08846E50; race_parameter::race_limit_laps / race_parameter::set_race_limit_laps).
GT_FUNCTION(0x088492F8u, MRaceParameter_race_limit_laps, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, 0x08846E50u, text_08C9CBBC, text_08C9CB80, 0x088D5D98u, 0x088D5AB8u, false, 8u});
}

// MCarDriverParameter_manual(holder *out, a, n, holder): a boolean setting of the target mCarDriverParameter_holder_from gives
// (CarDriverParameter::manual / CarDriverParameter::set_manual).
GT_FUNCTION(0x0884DF90u, MCarDriverParameter_manual, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x0884D660u, 0x0884D3D8u, text_08C9D198, text_08C9D158, 0x08896FC0u, 0x08896FD0u, true, 4u});
}

// MCarDriverParameter_assist_asm(holder *out, a, n, holder): a boolean setting (CarDriverParameter::assist_asm / CarDriverParameter::set_assist_asm).
GT_FUNCTION(0x0884E088u, MCarDriverParameter_assist_asm, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x0884D660u, 0x0884D3D8u, text_08C9D198, text_08C9D158, 0x08896FF8u, 0x08897008u, true, 4u});
}

// MCarDriverParameter_physics_pro(holder *out, a, n, holder): a boolean setting (CarDriverParameter::physics_pro / CarDriverParameter::set_physics_pro).
GT_FUNCTION(0x0884E4FCu, MCarDriverParameter_physics_pro, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x0884D660u, 0x0884D3D8u, text_08C9D198, text_08C9D158, 0x08897014u, 0x08897024u, true, 4u});
}

// MCarDriverParameter_active_steering(holder *out, a, n, holder): an integer setting (CarDriverParameter::active_steering / CarDriverParameter::set_active_steering).
GT_FUNCTION(0x0884E6ECu, MCarDriverParameter_active_steering, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x0884D660u, 0x0884D3D8u, text_08C9D198, text_08C9D158, 0x08897048u, 0x08897054u, false, 4u});
}

// MCarParameter_deepCopy(_, a, n, holder): for n > 0, the list of the object mCarParameter_holder_from gives for a takes the one
// given for the holder (func_08854678 of each, CarParameter::deep_copy).
GT_FUNCTION(0x08854908u, MCarParameter_deepCopy, Void, (Game &game, u32, u32 target_holder, u32 count, u32 holder)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x30u);
    const auto list_of = [&](u32 slot, Ptr<Object_0881BF5C_2> arg) {
        (void)mCarParameter_holder_from(game, frame.at(slot), arg);
        const Ptr<Object_0881B068> object = word(game, frame.at(slot));
        null_check(game, object, text_08C9E188);
        const u32 list = func_08854678(game, object);
        (void)gt_core_holder_destroy(game, frame.at(slot));
        return list;
    };
    const Ptr<Object_0881AFA0_1> target = list_of(4u, target_holder);
    const Ptr<Object_0881AFA0_1> source = list_of(0u, holder);
    CarParameter_deep_copy(game, target, source);
}

// create_object_with_static_3(out): out = {a new 18096-byte object constructed by 0x08B907F8, the guarded static}.
GT_FUNCTION(0x08865D1Cu, create_object_with_static_3, Void, (Game &game, Ptr<Object_08860050> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0885DD70> created = static_cast<u32>(operator_new(game, 18096u));
        if (0x08B907F8u != 0u) (void)construct_large_scheduler_object(game, created);
        out->created_object = created;
    }
    guarded_static_object(game, &g_08D75228, &g_08D75260, methods_08CBF598);
    out->f4 = &g_08D75260;
}

// apply_filter_to_items(this, x, filter): apply_to_items with the virtuals +0x24, +0x28, +0xC.
GT_FUNCTION(0x08888848u, apply_filter_to_items, Void, (Game &game, Ptr<Object_088884F0> self, u32 x, Ptr<Object_08867D0C_1> filter)) {
    apply_to_items(game, self, x, filter, 36u, 40u, 12u);
}

// apply_filter_to_alternate_items(this, x, filter): apply_to_items with the virtuals +0x2C (count), +0x30 (get), +0x14 (apply).
GT_FUNCTION(0x08888C18u, apply_filter_to_alternate_items, Void, (Game &game, Ptr<Object_088884F0> self, u32 x, Ptr<Object_08867D0C_1> filter)) {
    apply_to_items(game, self, x, filter, 44u, 48u, 20u);
}

GT_FUNCTION(0x08889D90u, bind_member_slot_twenty, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 20u, data_08C89A54);
}

GT_FUNCTION(0x08889E74u, bind_member_slot_twenty_eight, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 28u, data_08C89A5C);
}

// Member bindings (bind_member): bind_member_slot_twenty_four (+0x18, 0x08C89A64), bind_member_slot_twenty_eight (+0x1C, 0x08C89A5C),
// bind_member_slot_twenty (+0x14, 0x08C89A54).
GT_FUNCTION(0x08889F64u, bind_member_slot_twenty_four, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 24u, data_08C89A64);
}

// create_default_object_pair_2(out): out = {a new 32-byte object (+0x1C = +0x18 = -1, the rest cleared), the guarded static}.
GT_FUNCTION(0x0888A600u, create_default_object_pair_2, Void, (Game &game, Ptr<Object_08889BB4> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBB988> created = static_cast<u32>(operator_new(game, 32u));
        created->f1C = 0xFFFFFFFFu;
        for (const u32 offset : {0u, 4u, 8u, 16u}) put(game, created + offset, 0u);
        created->second_list.f8 = 0xFFFFFFFFu;
        out->f0 = pointer_cast<Object_08893280>(created);
    }
    guarded_static_object(game, &g_default_object_pair_is_ready, &g_default_object_pair, methods_08CC1B48);
    out->deleter = pointer_cast<Object_08BBB6C8>(&g_default_object_pair);
}

// Class_08CC1D78_construct_2(out): out = {a new 33896-byte object constructed by 0x08893054, the guarded static}.
GT_FUNCTION(0x08893A2Cu, Class_08CC1D78_construct_2, Void, (Game &game, Ptr<Object_08889BB4> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08892A7C_object> created = static_cast<u32>(operator_new(game, 33896u));
        if (0x08893054u != 0u) (void)construct_grouped_record_tables(game, pointer_cast<Object_08893054>(created));
        out->f0 = pointer_cast<Object_08893280>(created);
    }
    guarded_static_object(game, &g_08D75EA8, &g_08D75EB0, methods_08CC1D78);
    out->deleter = pointer_cast<Object_08BBB6C8>(&g_08D75EB0);
}

// copy_block_contents(dst, src) -> dst: copies 36 bytes from the object *src to the object *dst.
GT_FUNCTION(0x08894098u, copy_block_contents, Void, (Game &game, Ptr<Object_08894098> self, Ptr<Object_08894098_1> object)) {
    const u32 source = object->f0;
    const u32 target = self->f0;
    copy_block(game, target, source, 36u);
}

// copy_record_data(dst, src): copies the 184 bytes of the objects (+0x0) of both.
GT_FUNCTION(0x08896EFCu, copy_record_data, Void, (Game &game, Ptr<Object_08896EFC> self, Ptr<Object_0885ED58_3> object)) {
    const Ptr<Object_08896EFC_source> source = object->source;
    const Ptr<Object_08896EFC_target> target = self->target;
    copy_block(game, target, source, 140u);
    u32 tail[11];
    for (u32 k = 0u; k < 11u; ++k) tail[k] = source->tail[k];
    target->tail_last = tail[10];
    for (u32 k = 0u; k < 10u; ++k) target->tail[k] = tail[k];
}

// Byte setters of the object (+0x0): func_0889715C (+0xB2 = v ^ 1), Organizer::disable_rendering_race (+0x9C = 0)
// (and CarParameter::set_target, +0x2C = v, src/game/car/car_parameter.cpp).
GT_FUNCTION(0x0889715Cu, func_0889715C, Void, (Game &game, Ptr<Object_0885C1D0_3> record, u32 flag)) {
    object0_byte(game, record, 178u, flag ^ 1u);
}

// func_0889717C(this) -> whether the big-endian word +0xA4 of the driver data (+0x0) is nonzero.
GT_FUNCTION(0x0889717Cu, func_0889717C, Word, (Game &game, Ptr<Object_0889717C> self)) {
    const u32 value = self->f0;
    return bswap32(word(game, value + 0xA4u)) != 0u ? 1u : 0u;
}

// Big-endian words of the object (+0x0): func_088975B4 (+0xA4 = the byte v) (and CarParameter::set_quality_flag,
// +0x30 = v, src/game/car/car_parameter.cpp).
GT_FUNCTION(0x088975B4u, func_088975B4, Void, (Game &game, Ptr<Object_0885C1D0_3> record, u32 negative)) {
    record->record->fA4 = bswap32(negative & 255u);
}

GT_FUNCTION(0x08899564u, func_08899564, Word, (Game &game, Ptr<Object_08898FF8> self, u32 key, u32 x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08899564_r> r = object64_query(game, self, key);
    return r != 0u ? call_pointer(game, r->method_table->f8, {r, x}).v0 : 0u;
}

// assign_shared_pointer(const shared *source, shared *dest): as assign_shared_pointer_temp.
GT_FUNCTION(0x0889B6B0u, assign_shared_pointer, Void, (Game &game, Ptr<Object_0889B6B0> source, Ptr<Object_0889B6B0_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->control;
    const u32 object = source->f0;
    if (control != 0u) control->reference_count += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->control) {
        if (control != 0u) control->reference_count += 1u;
        release_shared(game, dest->control);
        dest->control = control;
    }
    release_shared(game, control);
}

// The element of this->ptr18 at index i (index): 0 / 0.0 without ptr18.
// Class_08CC29A8_is_element_flag_set -> whether its byte at +0x10C is set; Class_08CC29A8_get_element_second_float / Class_08CC29A8_get_element_first_float -> its float at +0x3C / +0x24.
GT_FUNCTION(0x088A3EB8u, Class_08CC29A8_is_element_flag_set, Word, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->car;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3EB8_given>(element118(game, owner, index))->f10C != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088A3F10u, Class_08CC29A8_get_element_first_float, Float, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->car;
    float result = 0.0f;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3F10_given>(element118(game, owner, index))->f24;
    }
    return result;
}

GT_FUNCTION(0x088A3F40u, Class_08CC29A8_get_element_second_float, Float, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->car;
    float result = 0.0f;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3F40_given>(element118(game, owner, index))->f3C;
    }
    return result;
}

GT_FUNCTION(0x088A4570u, forward_member_pair_first, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB560u);
}

GT_FUNCTION(0x088A45B0u, forward_member_pair_second, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB57Cu);
}

// forward_member_pair_third / forward_member_pair_second / forward_member_pair_first(this, other) -> is_pair_flag_two_set / is_second_pair_flag_set / is_first_pair_flag_set(the
// member +0x1E4, other's +0x1E4 or 0); 0 without the member.
GT_FUNCTION(0x088A45F0u, forward_member_pair_third, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB598u);
}

// func_088A747C(this) -> the object's (+0x0) big-endian word +0x4.
GT_FUNCTION(0x088A747Cu, func_088A747C, Word, (Game &game, Ptr<Object_088A6F74> scene)) {
    return bswap32(scene->car_parameter->f4.f0);
}

GT_FUNCTION(0x088A91A0u, Class_08CC2CB8_get_gear_character, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 49u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = get_gear_character(game, source);
        switch (SourceResult::Value) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A91F4u, Class_08CC2CB8_is_car_value_nonzero, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_0895541C(game, source);
        switch (SourceResult::NonZero) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A9264u, Class_08CC2CB8_is_value_above_quarter, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = is_value_above_quarter(game, source);
        switch (SourceResult::NonZero) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A929Cu, Class_08CC2CB8_get_car_value_or_one, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 1u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_08955760(game, source);
        switch (SourceResult::Value) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A92D0u, Class_08CC2CB8_is_car_value_two, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_0895587C(game, source);
        switch (SourceResult::IsTwo) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A930Cu, Class_08CC2CB8_is_second_car_value_nonzero, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_08955888(game, source);
        switch (SourceResult::NonZero) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A9344u, Class_08CC2CB8_is_third_car_value_nonzero, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_08955894(game);
        switch (SourceResult::NonZero) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

// Queries on the source at +0xC: Class_08CC2CB8_has_nonzero_record_value (has_nonzero_record_value, else 0), Class_08CC2CB8_is_third_car_value_nonzero / Class_08CC2CB8_is_second_car_value_nonzero /
// Class_08CC2CB8_is_value_above_quarter / Class_08CC2CB8_is_car_value_nonzero (whether func_08955894 / func_08955888 / is_value_above_quarter / func_0895541C
// is set, else 0), Class_08CC2CB8_is_car_value_two (whether func_0895587C is 2, else 0), Class_08CC2CB8_get_car_value_or_one (func_08955760,
// else 1), Class_08CC2CB8_get_gear_character (get_gear_character, else 49).
GT_FUNCTION(0x088A937Cu, Class_08CC2CB8_has_nonzero_record_value, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->car;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = has_nonzero_record_value(game, source);
        switch (SourceResult::Value) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

// Through this->ptr8 (its +0xC owner) and the index at this->+4:
// Class_08CC2DF8_get_element_float -> the element's float at +0x54 (0.0 without ptr8).
GT_FUNCTION(0x088A96FCu, Class_08CC2DF8_get_element_float, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> ptr = self->child;
    float result = 0.0f;
    if (ptr != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A96FC_given>(element118(game, ptr->car, self->index))->f54;
    }
    return result;
}

// Class_08CC2DF8_get_element_four_floats(this, float out[4]) -> the element's floats at +0x100, +0x104, +0x108 and +0x30.
GT_FUNCTION(0x088A97A0u, Class_08CC2DF8_get_element_four_floats, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Object_088A97A0_1> out)) {
    const Ptr<Object_088A95A4_result> ptr = self->child;
    if (ptr == 0u) return;
    GT_FRAME(0x10u);
    const Ptr<Object_088A97A0_e> e = element118(game, ptr->car, self->index);
    out->f0 = e->f100;
    out->f4 = e->f104;
    out->f8 = e->f108;
    out->fC = e->f30;
}

// assign_shared_pointer with other constants:
GT_FUNCTION(0x088AB02Cu, assign_shared_pointer_refcounted, Void, (Game &game, Ptr<Object_088AB02C> source, Ptr<Object_088AB02C_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->control_block;
    const u32 object = source->f0;
    if (control != 0u) control->reference_count += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->control_block) {
        if (control != 0u) control->reference_count += 1u;
        release_shared(game, dest->control_block);
        dest->control_block = control;
    }
    release_shared(game, control);
}

// Entries of the 1088-byte table at +0x10: func_088AF28C(this, i) -> &entry i; func_088AF2E0 /
// func_088AF2C8(this, i) -> rebuild_box_corners / set_box_and_rebuild_corners(&entry i, the byte offset).
GT_FUNCTION(0x088AF28Cu, func_088AF28C, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    return entry_1088(game, self, index);
}

GT_FUNCTION(0x088AF2C8u, func_088AF2C8, Void, (Game &game, Ptr<Object_088AF0F8> layer, u32 index, float value_a, float value_b, float value_c, float value_d, float value_e, float value_f)) {
    const Ptr<Object_088AB45C> entry = entry_1088(game, layer, index);
    set_box_and_rebuild_corners(game, entry, value_a, value_b, value_c, value_d, value_e, value_f);
}

GT_FUNCTION(0x088AF2E0u, func_088AF2E0, Void, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    const Ptr<Object_088AB45C> entry = entry_1088(game, self, index);
    rebuild_box_corners(game, entry);
}

// pack_rgba_color(const float rgba[4]) -> the colour packed as 0xAABBGGRR (channel_byte each).
GT_FUNCTION(0x088CB53Cu, pack_rgba_color, Word, (Game &game, Ptr<Vector4> rgba)) {
    const u32 red = channel_byte(rgba->x);
    const u32 green = channel_byte(rgba->y);
    const u32 blue = channel_byte(rgba->z);
    const u32 alpha = channel_byte(rgba->w);
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

// Big-endian fields of *holder: func_088D5D34 (the word at +0x20), race_parameter::race_limit_laps / race_parameter::race_limit_minute (the
// halfwords at +0xC / +0xE), race_parameter::complete_type (the signed halfword at +0x8).
GT_FUNCTION(0x088D5D34u, func_088D5D34, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> object = self->inner;
    return bswap32(object->big_endian_word);
}

// get_course_code(this) -> the object's (+0x0) big-endian 64-bit value +0x28 (low word in v0, high in v1).
GT_FUNCTION(0x088D5E80u, get_course_code, DoubleWord, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> object = self->inner;
    return pair(bswap32(object->course_code_low), bswap32(object->course_code_high));
}

// get_race_entry_kind(this, i) -> the big-endian signed halfword i of func_088D4D88(this, i)'s table, or i
// itself when there is none or race_parameter::start_type(this) is 2.
GT_FUNCTION(0x088D636Cu, get_race_entry_kind, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 i)) {
    GT_FRAME(0x10u);
    const Ptr<u16> table = func_088D4D88(game, self);
    const u32 mode = RaceParameter_start_type(game, self);
    u32 result = i;
    if (mode != 2u && table != 0u)
        result = static_cast<u32>(static_cast<s32>(bswap32(table[i])) >> 16);
    return result;
}

GT_FUNCTION(0x088DAD14u, set_end_session_frames, Void, (Game &game, Ptr<Object_088DAD14> self, u32 seconds)) {
    self->end_session_frames = static_cast<u32>(trunc_word(hot::psp_mul(unsigned_to_float(seconds), std::bit_cast<float>(0x426FC28Fu))));
}

// set_no_input_limit_frames / set_end_session_frames(this, n): the unsigned n times 59.9... (0x426FC28F) truncated to a word, stored at +0x4C /
// +0x40.
GT_FUNCTION(0x088DAD54u, set_no_input_limit_frames, Void, (Game &game, Ptr<Object_088DAD54> self, u32 seconds)) {
    self->f4C = static_cast<u32>(trunc_word(hot::psp_mul(unsigned_to_float(seconds), std::bit_cast<float>(0x426FC28Fu))));
}

GT_FUNCTION(0x088E7178u, Class_08CC3778_get_linked_first_word, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->owner != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7178_given>(link_slot(game, link))->f14;
    }
    return value;
}

GT_FUNCTION(0x088E71B0u, Class_08CC3778_get_linked_second_word, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->owner != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E71B0_given>(link_slot(game, link))->f74;
    }
    return value;
}

GT_FUNCTION(0x088E7380u, Class_08CC3778_has_linked_first_flag, Word, (Game &game, Ptr<Object_088E70C0> owner)) {
    u32 answer = 0u;
    {
        const Ptr<Object_088E70C0> link = owner;
        u32 value = 0u;
        if (link->owner != 0u) {
            GT_FRAME(0x10u);
            value = Ptr<Object_088E7380_given>(link_slot(game, link))->f198;
        }
        answer = value;
    }
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E73BCu, Class_08CC3778_has_linked_second_flag, Word, (Game &game, Ptr<Object_088E70C0> owner)) {
    u32 answer = 0u;
    {
        const Ptr<Object_088E70C0> link = owner;
        u32 value = 0u;
        if (link->owner != 0u) {
            GT_FRAME(0x10u);
            value = Ptr<Object_088E73BC_given>(link_slot(game, link))->f199;
        }
        answer = value;
    }
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E7468u, Class_08CC3778_get_link_slot_value, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->owner != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7468_given>(link_slot(game, link))->f3C;
    }
    return value;
}

GT_FUNCTION(0x088E7568u, Class_08CC3778_get_linked_small_field, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->owner != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7568_given>(link_slot(game, link))->f26;
    }
    return value;
}

GT_FUNCTION(0x088E7EBCu, set_mirrored_index, Void, (Game &game, Ptr<Object_088E7E94> self, u32 index)) {
    self->mirrored_index = index;
    if (const Ptr<Object_088E7EBC_mirror> mirror = mirror_target(game, self); mirror != 0u)
        mirror->mirrored_index = static_cast<u8>(index);
}

// Mirrored setters (as set_mode): set_mirrored_word(this, x) (+0x2E0, mirrored at +0x30) and
// set_mirrored_index(this, x) (+0x2B8, mirrored as a byte at +0x3C).
GT_FUNCTION(0x088E8A24u, set_mirrored_word, Void, (Game &game, Ptr<Object_088E7E94> self, u32 value)) {
    self->mirrored_word = value;
    if (const Ptr<Object_088E8A24_mirror> mirror = mirror_target(game, self); mirror != 0u) mirror->mirrored_word = value;
}

// construct_2512_byte_target(this): vtable 0x08CC3B48u, +0x4 = 0, +0x8 = a new 2512-byte object constructed by 0x088F1BB8, +0xC = the guarded static.
GT_FUNCTION(0x088F2728u, construct_2512_byte_target, Void, (Game &game, Ptr<Object_088F1C40> self)) {
    self->method_table = methods_08CC3B48;
    self->f4 = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F1B60> created = static_cast<u32>(operator_new(game, 2512u));
        (void)func_088F1BB8(game, created);
        self->renderer.lock_base = pointer_cast<Object_088F1AC4>(created);
    }
    guarded_static_object(game, data_08D76008, data_guarded_target_handler, methods_08CC3B78);
    self->handler = data_guarded_target_handler;
}

// func_088F2AF8(this): vtable 0x08CC3BF8u, +0x4 = 0, +0x8 = a new 448-byte object constructed by 0x088F2C60, +0xC = the guarded static.
GT_FUNCTION(0x088F2AF8u, func_088F2AF8, Void, (Game &game, Ptr<Object_088F27F0> self)) {
    self->method_table = methods_08CC3BF8;
    self->f4 = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F2BA8> created = static_cast<u32>(operator_new(game, 448u));
        (void)Class_08CC3C58_construct(game, created);
        self->renderer.f0 = created;
    }
    guarded_static_object(game, data_guarded_object_guard, data_guarded_object_field, methods_08CC3C28);
    self->fC = data_guarded_object_field;
}

// get_selection_bytes(this, out): two (unaligned) words +0x24 and +0x28 copied to out and out + 4.
GT_FUNCTION(0x088F93ECu, get_selection_bytes, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 out)) {
    const u32 first = load_unaligned32(game, self + 36u);
    store_unaligned32(game, out, first);
    const u32 second = load_unaligned32(game, self + 40u);
    store_unaligned32(game, out + 4u, second);
    return out + 8u;  // the original's address arithmetic leaves out + 8 in v0
}

// assign_shared_pointer_temp(const shared *source, shared *dest): shared-pointer assignment through a temporary copy (use
// count +0x4 of the control block; release_shared for the old and the temporary).
GT_FUNCTION(0x088FC2FCu, assign_shared_pointer_temp, Void, (Game &game, Ptr<Object_088FC2FC> source, Ptr<Object_088FC2FC_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->control;
    const u32 object = source->f0;
    if (control != 0u) control->reference_count += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->control) {
        if (control != 0u) control->reference_count += 1u;
        release_shared(game, dest->control);
        dest->control = control;
    }
    release_shared(game, control);
}

// find_first_list_value_by_key(table, key) -> the second (big-endian) word of the first 32-byte entry whose first word is key, for
// a table whose (big-endian) self pointer +0x4 is itself; entries start at the pointer +0x14, count +0x10.
GT_FUNCTION(0x08907694u, find_first_list_value_by_key, Word, (Game &game, Ptr<Object_08907694> table, u32 key)) {
    if (table != bswap32(table->header_offset)) return 0u;
    const auto count = static_cast<s32>(bswap32(table->first_list_count));
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08907694_entry> entry = (static_cast<u32>(i) << 5) + bswap32(table->first_list_pointer);
        if (bswap32(entry->f0) == key) {
            return bswap32(entry->f4);
        }
    }
    return 0u;
}

// find_first_list_value_by_key with other constants:
GT_FUNCTION(0x08907730u, find_second_list_value_by_key, Word, (Game &game, Ptr<Object_08907730> table, u32 key)) {
    if (table != bswap32(table->self_reference)) return 0u;
    const auto count = static_cast<s32>(bswap32(table->count));
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08907730_entry> entry = (static_cast<u32>(i) << 5) + bswap32(table->f1C);
        if (bswap32(entry->key) == key) {
            return bswap32(entry->f4);
        }
    }
    return 0u;
}

// assign_and_set_up_resources(this, const shared_ptr *b, const shared_ptr *a): this's two shared pointers take a (+0x0)
// and b (+0x8); with b's object, relocate_to_new_base(it, a's object) and set_up_loaded_resources(it, 0).
GT_FUNCTION(0x08909FC8u, assign_and_set_up_resources, Void, (Game &game, Ptr<Object_08909FC8> self, Ptr<Object_08909FC8_1> b, Ptr<Object_08909FC8_1> a)) {
    {
        GT_FRAME(0x20u);
        assign_shared(game, self, a);
        assign_shared(game, self + 8u, b);
        if (self->f8 == 0u) return;
        (void)relocate_to_new_base(game, self->f8, self->new_base);
    }
    set_up_loaded_resources(game, self->f8);
}

// create_object_pair(out): out = {a new 24-byte object constructed by 0x08910EE0, the guarded static}.
GT_FUNCTION(0x08910FA0u, create_object_pair, Void, (Game &game, Ptr<Object_08910FA0> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08910EE0> created = static_cast<u32>(operator_new(game, 24u));
        if (0x08910EE0u != 0u) (void)init_created_object_fields(game, created);
        out->created_object = created;
    }
    guarded_static_object(game, table_object_pair_is_ready, &g_08D76A00, methods_08CC57C8);
    out->f4 = &g_08D76A00;
}

// fill_empty_shared_pointer(this, shared *slot): fills an empty shared pointer (+0x0 null) from create_pooled_from_pointer(this),
// taking a reference to the new control block and dropping the old one (release_shared).
GT_FUNCTION(0x08911D88u, fill_empty_shared_pointer, Void, (Game &game, Ptr<Object_08911D88> self, Ptr<Object_08911D88_1> slot)) {
    const Ptr<Object_08911D88_answer> answer = slot->answer;   // v0 holds the slot's word, then the new object, then what the releases leave
    if (answer != 0u) return;
    GT_FRAME(0x20u);
    (void)create_pooled_from_pointer(game, frame.at(0u), self);
    const Ptr<Object_08911D88_answer> answer_2 = word(game, frame.at(0u));
    slot->answer = answer_2;
    Ptr<Object_08911D88_control> control = word(game, frame.at(4u));
    if (control != slot->control) {
        if (control != 0u) {
            control->count += 1u;
        }
        release_shared_v0(game, slot->control);
        slot->control = control;
        control = word(game, frame.at(4u));
    }
    release_shared_v0(game, control);
}

// load_gear_ratios(this) -> whether the record (key +0x40, fetch_record) was found: with its flag (+0x25) set,
// a table built by build_parameters_from_spec is sampled (build_gear_ratio_table at row 10 x byte +0x122) into the twelve
// halfwords at +0x108.
GT_FUNCTION(0x0892ED70u, load_gear_ratios, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x700u);
    GT_LOCAL(Object_088A6068_1, local_48, 0x48u);
    if (!fetch_record(game, self, 64u, frame.at(24u))) {
        return 0u;
    }
    if (u8_at(game, frame.at(61u)) != 0u) {
        (void)build_parameters_from_spec(game, self, &local_48);
        (void)build_gear_ratio_table(game, pointer_cast<Object_0893C2C0>(&local_48), u8_at(game, self + 290u) * 10u, frame.at(0u), 1u);
        for (u32 i = 0; i < 24u; i += 2u) put16(game, self + 264u + i, static_cast<u16>(u16_at(game, frame.at(i))));
    }
    return 1u;
}

// load_halfwords_and_colors(this) -> as load_six_color_bytes for the record keyed by +0x40: its twelve halves copied to
// +0x108..+0x11E and two colours (+0x120 / +0x124 as a half, +0x122 as a byte).
GT_FUNCTION(0x089338C4u, load_halfwords_and_colors, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 64u);
    const u32 high = word(game, self + 68u);
    GT_FRAME(0x40u);
    if (has_key_for_ids(game, SpecDB_instance(game), 0u, low, high) == 0u) {
        return 0u;
    }
    const u32 record = frame.at(0u);
    (void)load_record_by_key(game, SpecDB_instance(game), 0u, low, high, record);
    u16 halves[12];
    for (u32 i = 0u; i < 12u; ++i) halves[i] = u16_at(game, record + i * 2u);
    for (u32 i = 0u; i < 10u; ++i) put16(game, self + 266u + i * 2u, halves[i]);
    put16(game, self + 264u, halves[11]);
    put16(game, self + 286u, halves[10]);
    const u32 first = func_089324EC(game, self, u16_at(game, record + 24u), u16_at(game, record + 28u), u16_at(game, record + 26u));
    put16(game, self + 288u, static_cast<u16>(first));
    put8(game, self + 290u, static_cast<u8>(static_cast<u8>(colour_from(game, self, record + 38u))));
    put16(game, self + 292u, static_cast<u16>(first));
    return 1u;
}

GT_FUNCTION(0x089339D4u, load_single_looked_up_value, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 56u, frame.at(0u))) {
        return 0u;
    }
    auto byte_at = [&](u32 at) { return u8_at(game, frame.at(at)); };
    put8(game, self + 294u, static_cast<u8>(func_089324EC(game, self, byte_at(18u), byte_at(20u), byte_at(19u))));
    return 1u;
}

GT_FUNCTION(0x08933B0Cu, load_two_looked_up_values, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 120u, frame.at(0u))) {
        return 0u;
    }
    auto byte_at = [&](u32 at) { return u8_at(game, frame.at(at)); };
    put8(game, self + 297u, static_cast<u8>(func_089324EC(game, self, byte_at(13u), byte_at(15u), byte_at(14u))));
    put8(game, self + 298u, static_cast<u8>(func_089324EC(game, self, byte_at(16u), byte_at(18u), byte_at(17u))));
    return 1u;
}

// Records of the store (fetch_record), unpacked: unpack_record_bytes (key +0xA8: bytes +0xA..+0xF into
// +0x12B..+0x130), load_two_looked_up_values (+0x78: two func_089324EC lookups into +0x129 / +0x12A), load_two_converted_bytes
// (+0x20: +0x127 / +0x128), load_single_looked_up_value (+0x38: +0x126).
GT_FUNCTION(0x08933BB4u, unpack_record_bytes, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 168u, frame.at(0u))) {
        return 0u;
    }
    put8(game, self + 304u, static_cast<u8>(u8_at(game, frame.at(15u))));
    for (u32 i = 0; i < 5u; ++i) put8(game, self + 299u + i, static_cast<u8>(u8_at(game, frame.at(10u + i))));
    return 1u;
}

// load_six_color_bytes(this) -> whether the record keyed by +0x50 (64-bit) exists in the table SpecDB_instance
// gives (has_key_for_ids); then its six colours (load_record_by_key fills a local) stored as bytes +0x148..+0x14D.
GT_FUNCTION(0x08933EB0u, load_six_color_bytes, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 80u);
    const u32 high = word(game, self + 84u);
    GT_FRAME(0x30u);
    if (has_key_for_ids(game, SpecDB_instance(game), 0u, low, high) == 0u) {
        return 0u;
    }
    (void)load_record_by_key(game, SpecDB_instance(game), 0u, low, high, frame.at(0u));
    u32 offset = 328u;
    for (const u32 at : {4u, 16u, 8u, 20u, 12u, 24u})
        put8(game, self + offset++, static_cast<u8>(static_cast<u8>((colour_from(game, self, frame.at(at))))));
    return 1u;
}

// compute_first_curve_limit(this, u16 *out) -> as compute_second_curve_limit with the row's first curve (+0x4..+0x10, the load
// factor from +0x0 and the record's +0x67C): out = the curve at |speed| as an unsigned half, the limit
// capped at +0x14.
GT_FUNCTION(0x0893AF20u, compute_first_curve_limit, Float, (Game &game, Ptr<Car> self, Ptr<u16> out)) {
    u32 pick;
    {
        GT_FRAME(0x10u);
        pick = func_08946708(game);
    }
    const Ptr<Object_0893AF20_row> row = &g_wheel_curve_table + pick * 52u;
    const Ptr<CarState> state = self->state;
    const float scale = self->record->f13FC;
    float speed = state->speed;
    const float weighted = hot::psp_mul(hot::psp_mul(row->base_value, scale), speed);
    const float damping = hot::psp_mul(row->damping, state->first_curve_damping);
    float limit = hot::psp_mul(hot::psp_mul(speed, weighted), 1.0f - damping);
    if (speed < 0.0f) speed = -speed;
    const float low_key = row->low_key;
    float value;
    if (speed < low_key) {
        value = row->fC;
    } else if (const float high_key = row->high_key; high_key < speed) {
        value = row->f10;
    } else {
        const float low = row->fC, high = row->f10;
        value = low + hot::psp_mul(speed - low_key, high - low) / (high_key - low_key);
    }
    auto converted = static_cast<u32>(trunc_word(value));
    if (2147483648.0f <= value) converted = static_cast<u32>(trunc_word(value - 2147483648.0f)) | 0x80000000u;
    *out = static_cast<u16>(converted);
    if (const float cap = row->cap; cap < limit) limit = cap;
    return limit;
}

// *flag_out = the word at 0x08D6950C; *scaled_out = 50 or (flag clear) 80 times a level 2..4 from the car record's +0x1360
// (1.1 x / 22.22, truncated, + 1); *hundreds_out = 100 x byte +0x140C; *thousands_out = 1000 x byte +0x140D.
GT_FUNCTION(0x0893C320u, get_scaled_record_values, Void, (Game &game, Ptr<Car> car, Ptr<Object_0893C320_1> flag_out, Ptr<u32> scaled_out, Ptr<u32> hundreds_out, Ptr<Object_0893C320_4> thousands_out)) {
    const Ptr<CarRecord> record = car->record;
    const u32 flag = g_unit_system->state;
    flag_out->f0 = flag;
    const float scaled = hot::psp_mul(record->target_speed, std::bit_cast<float>(0x3F8CCCCDu)) / std::bit_cast<float>(0x41B1C71Du);
    auto level = static_cast<s32>(static_cast<u32>(trunc_word(scaled)) + 1u);
    level = std::min(level, 4);
    if (level < 2) level = 2;
    const auto clamped_level = static_cast<u32>(level);
    *scaled_out = flag != 0u ? clamped_level * 50u : clamped_level * 80u;
    *hundreds_out = record->hundreds_value * 100u;
    const u32 thousands = record->thousands_value * 1000u;
    thousands_out->f0 = thousands;
}

GT_FUNCTION(0x0895534Cu, func_0895534C, Word, (Game &game, Ptr<Car> car)) {
    return object8_byte(game, car, 0x5F8u);
}

GT_FUNCTION(0x08955760u, func_08955760, Word, (Game &game, Ptr<Car> car)) {
    return object8_byte(game, car, 0x5F9u) == 1u ? 1u : 0u;
}

GT_FUNCTION(0x0895587Cu, func_0895587C, Word, (Game &game, Ptr<Car> car)) {
    return object8_byte(game, car, 0x730u);
}

// Bytes of the object at +0x8: func_08955888 (+0x731), func_0895587C (+0x730), func_0895534C (+0x5F8),
// func_08955760 (whether +0x5F9 is 1).
GT_FUNCTION(0x08955888u, func_08955888, Word, (Game &game, Ptr<Car> car)) {
    return object8_byte(game, car, 0x731u);
}

GT_FUNCTION(0x089559D0u, blend_fourth_progress_value, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x108u, 0x18u, true);
}

GT_FUNCTION(0x08955BC0u, blend_second_contact_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0xB8u, 0x0893C780u, 0x14u);
}

GT_FUNCTION(0x08955C44u, blend_first_contact_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0xA8u, 0x0893C780u, 0x10u);
}

GT_FUNCTION(0x08955CC8u, blend_fourth_indexed_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x88u, 0x08955300u, 0x20u);
}

GT_FUNCTION(0x08955D4Cu, blend_second_indexed_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x68u, 0x08955300u, 0x1Cu);
}

GT_FUNCTION(0x08955DD0u, blend_first_indexed_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x58u, 0x08955300u, 0x10u);
}

// Indexed progress blends: blend_third_indexed_value (+0x78 / get_indexed_state_member +0xC), blend_first_indexed_value (+0x58 / +0x10),
// blend_second_indexed_value (+0x68 / +0x1C), blend_fourth_indexed_value (+0x88 / +0x20), blend_first_contact_value (+0xA8 / func_0893C780
// +0x10), blend_second_contact_value (+0xB8 / +0x14).
GT_FUNCTION(0x08955E54u, blend_third_indexed_value, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x78u, 0x08955300u, 0xCu);
}

GT_FUNCTION(0x08955ED8u, blend_third_progress_value, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x30u, 0x14u, true);
}

GT_FUNCTION(0x08955F44u, blend_second_progress_value, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x2Cu, 0x10u, true);
}

// Progress blends (see blend_by_progress): blend_first_progress_value (+0x28 / record +0xC), blend_second_progress_value (+0x2C /
// +0x10), blend_third_progress_value (+0x30 / +0x14), blend_fourth_progress_value (+0x108 / +0x18), and against the owner's
// +0x704 / +0x70C / +0x708: blend_base_z_by_progress (+0x3C), blend_owner_third_value_by_progress (+0x44), func_08956338 (+0x40).
GT_FUNCTION(0x08955FB0u, blend_first_progress_value, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x28u, 0xCu, true);
}

GT_FUNCTION(0x08956338u, func_08956338, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x40u, 0x708u, false);
}

GT_FUNCTION(0x089563A0u, blend_owner_third_value_by_progress, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x44u, 0x70Cu, false);
}

GT_FUNCTION(0x08956408u, blend_base_z_by_progress, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x3Cu, 0x704u, false);
}

// copy_vec4_over_default_2 with other constants:
GT_FUNCTION(0x08964154u, copy_vec4_over_default, Word, (Game &game, u32 destination, u32 source)) {
    constexpr u32 kDefaultVec4 = data_default_vec4;
    copy_words(game, destination, kDefaultVec4);
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);  // lv.q C000 after the default is stored (from may be to)
    copy_words(game, destination, source);
    return kDefaultVec4;
}

// copy_vec4_over_default_2(vec4 *to, const vec4 *from): stores the default value, then *from, into *to.
GT_FUNCTION(0x0896418Cu, copy_vec4_over_default_2, Void, (Game &game, u32 destination, u32 source)) {
    constexpr u32 kDefaultVec4 = data_default_vec4;
    copy_words(game, destination, kDefaultVec4);
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);  // lv.q C000 after the default is stored (from may be to)
    copy_words(game, destination, source);
}

// Vector4_assign(vec4 *to, const vec4 *from) -> to, after copying the four words unless to == from.
GT_FUNCTION(0x089641C4u, Vector4_assign, Word, (Game &game, u32 destination, u32 source)) {
    if (destination != source) {
        vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);  // lv.q C000: the vector stays in the VFPU
        copy_words(game, destination, source);
    }
    return destination;
}

GT_FUNCTION(0x08966250u, mWidget_set_pack_shrink_y, Void, (Game &game, Ptr<Object_08965BE0> self, u32 on_word)) {
    allowed_bit_void(game, self, on_word, 11u);
}

GT_FUNCTION(0x089662A4u, mWidget_set_pack_shrink_x, Void, (Game &game, Ptr<Object_08965BE0> self, u32 on_word)) {
    allowed_bit_void(game, self, on_word, 10u);
}

// mWidget_set_pack_fill_x(this, on): as mWidget_set_pack_fill_y with bits 6 and 8.
GT_FUNCTION(0x089663BCu, mWidget_set_pack_fill_x, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_pair(game, self, on_word, 64u, 256u);
}

GT_FUNCTION(0x08966480u, mWidget_set_pack_expand_y, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_bit(game, self, on_word, 7u);
}

// Guarded setters on the object at +0x80: bits 6 / 7 / 10 of +0x30 (mWidget_set_pack_expand_x / mWidget_set_pack_expand_y /
// mWidget_set_pack_shrink_x), the halfwords +0x2A / +0x28 (mWidget_set_pack_pad_right / mWidget_set_pack_pad_left).
GT_FUNCTION(0x089665BCu, mWidget_set_pack_expand_x, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_bit(game, self, on_word, 6u);
}

GT_FUNCTION(0x089666F8u, mWidget_set_pack_side, Word, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    return allowed_field(game, self, value, 4u, 3u, true);
}

GT_FUNCTION(0x08966758u, mWidget_set_pack_allocate_h, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_field_void(game, self, value, 3u, 1u, true);
}

GT_FUNCTION(0x089667B8u, mWidget_set_pack_allocate_w, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_field_void(game, self, value, 2u, 1u, true);
}

// More guarded setters on the object at +0x80: halfwords +0x2E / +0x2C (mWidget_set_pack_pad_bottom / mWidget_set_pack_pad_top),
// the 2-bit field at bit 4 (mWidget_set_pack_side) and bits 3 / 2 (mWidget_set_pack_allocate_h / mWidget_set_pack_allocate_w) when they
// change, bit 11 (mWidget_set_pack_shrink_y).
GT_FUNCTION(0x089669C0u, mWidget_set_pack_pad_bottom, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Eu);
}

GT_FUNCTION(0x08966A18u, mWidget_set_pack_pad_top, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Cu);
}

GT_FUNCTION(0x08966A70u, mWidget_set_pack_pad_right, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Au);
}

GT_FUNCTION(0x08966AC8u, mWidget_set_pack_pad_left, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x28u);
}

GT_FUNCTION(0x08969064u, set_transform_second_part, Word, (Game &game, Ptr<Object_08969064> self, Ptr<Object_08969064_1> source)) {
    return set_transform_part(game, self, source, 0x10u, 2u);
}

// Transform parts (set_transform_part): set_transform_first_part (+0x0, flag 1), set_transform_second_part (+0x10, flag 2).
GT_FUNCTION(0x089690E4u, set_transform_first_part, Void, (Game &game, Ptr<Object_089690E4> self, Ptr<Object_089690E4_1> source)) {
    set_transform_part_void(game, self, source, 0x0u, 1u);
}

GT_FUNCTION(0x0896B260u, get_size_by_first_factors, Void, (Game &game, Ptr<Object_0896B260> out, Ptr<Object_08808D54> x)) {
    scaled_size(game, out, x, 0u);
}

// Scaled sizes (scaled_size): get_size_by_second_factors (factors +0x10), get_size_by_first_factors (+0x0).
GT_FUNCTION(0x0896B410u, get_size_by_second_factors, Void, (Game &game, Ptr<Object_0896B260> out, Ptr<Object_08808D54> x)) {
    scaled_size(game, out, x, 16u);
}

// mWidget_destroy_2(this): destructor — two vtables, free_if_not_null(+0x80), destroy_widget_member_and_free(+0xD0), the string
// +0xCC released, the member +0xA0, Class_08CCEF10_destroy(this + 0x84), then mNode_destroy_2(this).
GT_FUNCTION(0x0896BC0Cu, mWidget_destroy_2, Word, (Game &game, Ptr<mWidget> self)) {
    self->method_table = methods_of_mWidget;
    self->secondary_method_table = methods_08CB9530;
    {
        GT_FRAME(0x20u);
        (void)free_if_not_null(game, self->allocated_buffer);
        (void)destroy_widget_member_and_free(game, self->fD0);
    }
    release_string(game, self->tooltip_key);
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, address_of(self->core_holder));
    (void)Class_08CCEF10_destroy(game, address_of(self->child));
    return mNode_destroy_2(game, pointer_cast<mNode>(self));
}

// mWidget_load_scale(this, visitor): the property +0xB4 (descriptor vtable 0x08CCDA08).
GT_FUNCTION(0x08970758u, mWidget_load_scale, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 180u);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x089707F8u, mWidget_load_skew, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 172u);
}

GT_FUNCTION(0x08970898u, mWidget_load_center, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 164u);
}

GT_FUNCTION(0x089709D8u, mWidget_load_visible_condition, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(15u << 4u)) | ((value & 15u) << 4u);
}

GT_FUNCTION(0x08970EFCu, mWidget_load_pack_pad_left, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_pad_left(game, self, value);
}

GT_FUNCTION(0x08970FB4u, mWidget_load_pack_pad_right, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_pad_right(game, self, value);
}

GT_FUNCTION(0x0897106Cu, mWidget_load_pack_pad_top, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_pad_top(game, self, value);
}

// Property readers: int → mWidget_load_pack_pad_bottom (mWidget_set_pack_pad_bottom), mWidget_load_pack_side (mWidget_set_pack_side), mWidget_load_pack_pad_top
// (mWidget_set_pack_pad_top); byte → mWidget_load_pack_allocate_h (mWidget_set_pack_allocate_h), mWidget_load_pack_shrink_y (mWidget_set_pack_shrink_y); into flag bits —
// mNode_load_is_component (+0x60, 3), mWidget_load_tooltip (+0xE0, 23), mRootWindow_load_navigate_wraparound (+0x138, 4).
GT_FUNCTION(0x08971124u, mWidget_load_pack_pad_bottom, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_pad_bottom(game, self, value);
}

GT_FUNCTION(0x0897134Cu, mWidget_load_pack_side, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_side(game, self, value);
}

GT_FUNCTION(0x08971404u, mWidget_load_visible_compare, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(15u << 8u)) | ((value & 15u) << 8u);
}

// Property readers into flag bits (offset, bit): mWidget_load_visible (+0xE0, 14), mWidget_load_can_focus (+0xE0, 17),
// mWidget_load_is_face (+0xE0, 12), mActor_load_initial_pause (+0x60, 17), mActor_load_initial_playing (+0x60, 16); four-bit fields from int
// properties: mWidget_load_visible_compare (+0xE0 bits 8-11), mWidget_load_visible_condition (+0xE0 bits 4-7).
GT_FUNCTION(0x089717D0u, mWidget_load_visible, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 14u)) | ((value & 1u) << 14u);
}

GT_FUNCTION(0x0897188Cu, mWidget_load_tooltip, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 23u)) | ((value & 1u) << 23u);
}

GT_FUNCTION(0x08971AC0u, mWidget_load_pack_shrink_y, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_shrink_y(game, self, value);
}

GT_FUNCTION(0x08971B78u, mWidget_load_pack_shrink_x, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_shrink_x(game, self, value);
}

GT_FUNCTION(0x08971C30u, mWidget_load_pack_fill_y, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_fill_y(game, self, value);
}

GT_FUNCTION(0x08971CE8u, mWidget_load_pack_fill_x, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_fill_x(game, self, value);
}

GT_FUNCTION(0x08971DA0u, mWidget_load_pack_expand_y, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_expand_y(game, self, value);
}

GT_FUNCTION(0x08971E58u, mWidget_load_pack_expand_x, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_expand_x(game, self, value);
}

GT_FUNCTION(0x08971FD0u, mWidget_load_pack_allocate_h, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_allocate_h(game, self, value);
}

GT_FUNCTION(0x08972088u, mWidget_load_pack_allocate_w, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_allocate_w(game, self, value);
}

GT_FUNCTION(0x08972140u, mWidget_load_pack_allocate_y, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_allocate_y(game, self, value);
}

// Property reads (read_property / read_property_bits): mWidget_load_pack_allocate_x (a byte -> mWidget_set_pack_allocate_x(this, byte)), mBox_load_inner_pad_top (a word of the
// property vtable 0x08CCD978 -> set_width_2(this, word)); bits of the word +0x138: read_flag_bit_8 (bit 8), mRootWindow_load_navigate_start_front (bit 3),
// mRootWindow_load_noload (bit 2); of the word +0x14C: mListBox_load_ring (bit 2), mListBox_load_focus_active (bit 0); of +0x140: mImageShape_load_has_shadow (bit 4); floats stored
// at +0x74 (mWidget_load_y) and +0x70 (mWidget_load_x).
GT_FUNCTION(0x089721F8u, mWidget_load_pack_allocate_x, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_allocate_x(game, self, value);
}

GT_FUNCTION(0x089722B0u, mWidget_load_pack_children, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_pack_children(game, self, value);
}

// Property readers (read_property) applied by a setter: bytes — mWidget_load_packable (mWidget_set_packable), mWidget_load_pack_expand_x
// (mWidget_set_pack_expand_x), mWidget_load_pack_fill_x (mWidget_set_pack_fill_x), mWidget_load_pack_expand_y (mWidget_set_pack_expand_y), mWidget_load_pack_shrink_x
// (mWidget_set_pack_shrink_x), mWidget_load_focus (set_flag_bit_one), mWidget_load_pack_fill_y (mWidget_set_pack_fill_y); ints — mWidget_load_pack_pad_right
// (mWidget_set_pack_pad_right), mWidget_load_pack_pad_left (mWidget_set_pack_pad_left); floats — mWidget_load_pack_alignment_x (mWidget_set_pack_alignment_x), mWidget_load_pack_alignment_y
// (mWidget_set_pack_alignment_y).
GT_FUNCTION(0x08972368u, mWidget_load_packable, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    mWidget_set_packable(game, self, value);
}

GT_FUNCTION(0x08972594u, mWidget_load_is_face, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 12u)) | ((value & 1u) << 12u);
}

GT_FUNCTION(0x08972708u, mWidget_load_focus, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_flag_bit_one(game, self, value);
}

// Property readers: mWidget_load_cursor_target (byte into +0xE0 bit 24), mWidget_load_pack_children (byte, mWidget_set_pack_children).
GT_FUNCTION(0x0897287Cu, mWidget_load_cursor_target, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 24u)) | ((value & 1u) << 24u);
}

GT_FUNCTION(0x08972938u, mWidget_load_can_focus, Void, (Game &game, Ptr<mWidget> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 17u)) | ((value & 1u) << 17u);
}

GT_FUNCTION(0x08972C08u, mWidget_load_pack_alignment_y, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    mWidget_set_pack_alignment_y(game, self, std::bit_cast<float>(value));
}

GT_FUNCTION(0x08972CC0u, mWidget_load_pack_alignment_x, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    mWidget_set_pack_alignment_x(game, self, std::bit_cast<float>(value));
}

GT_FUNCTION(0x08972D78u, mWidget_load_opacity, Void, (Game &game, Ptr<Object_08972D78> self, Ptr<Object_08970758_1> visitor)) {
    self->opacity = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08972FB4u, mWidget_load_height, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->height = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

// Float properties stored then refreshed (func_08966040(this, 0)): mWidget_load_width (+0x78), mWidget_load_height (+0x7C).
GT_FUNCTION(0x08973074u, mWidget_load_width, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->width = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x08973134u, mWidget_load_y, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->y = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    (void)func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x089731F4u, mWidget_load_x, Void, (Game &game, Ptr<mWidget> self, u32 visitor)) {
    self->x = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    (void)func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x089732B4u, mWidget_load_cursor_angle, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->cursor_angle = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08973368u, mWidget_load_cursor_align_y, Void, (Game &game, Ptr<Object_08973368> self, Ptr<Object_08970758_1> visitor)) {
    self->cursor_align_y = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x0897341Cu, mWidget_load_cursor_align_x, Void, (Game &game, Ptr<Object_0897341C> self, Ptr<Object_08970758_1> visitor)) {
    self->cursor_align_x = read_property(game, visitor, methods_08CCD9F0, false);
}

// float[4] property readers (read_vec4_then): mWidget_load_navigate_source (set_transform_first_part), mWidget_load_navigate_target (set_transform_second_part).
GT_FUNCTION(0x089734D0u, mWidget_load_navigate_source, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    read_vec4_then(game, self, visitor, 0x089690E4u);
}

// Property visitors followed by a refresh: mWidget_load_geometry (0x08CCDA38, +0x70, then func_08966040(this, 2)),
// mColorFace_load_color (0x08CCFCB0, +0x10C, then update_all_levels_full_flag(this)); mImageFace_load_tex_env_color (0x08CCE190, +0x1C0) alone.
GT_FUNCTION(0x08973670u, mWidget_load_geometry, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCDA38, 0x70u);
    GT_FRAME(0x30u);
    func_08966040(game, self, 2u);
}

GT_FUNCTION(0x08973728u, mWidget_load_navigate_target, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    read_vec4_then(game, self, visitor, 0x08969064u);
}

// Property visitors (visit_property): mWidget_load_translate (vtable 0x08CCDA08, +0xBC), mRootWindow_load_display_priority (0x08CCD978, +0x134), mListBox_load_h_magnify (the float
// vtable, +0x138), mColorFace_load_MColorFace_penumbra_width (float, +0x158).
GT_FUNCTION(0x089737F8u, mWidget_load_translate, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 188u);
}

GT_FUNCTION(0x0897394Cu, mWidget_load_tooltip_key, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 0xCCu);
}

GT_FUNCTION(0x08973AA8u, mWidget_load_actor_list, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 0x84u);
}

// mVectorInterpolator_start_value(holder *out, a, mode, holder): mode 0 reads the first point of the object mVectorInterpolator_holder_from
// gives (mVectorInterpolator_getStartValue) into out as a pair value (make_float_pair_object); mode 1 sets it from the held pair
// (read_float_pair, set_all_start_values).
GT_FUNCTION(0x08974C20u, mVectorInterpolator_start_value, Void, (Game &game, u32 out, u32 a, u32 mode, Ptr<Object_08974C20_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08BE90D8_1, local_C, 0xCu);
    GT_LOCAL(Object_08974618_1, local_14, 0x14u);
    const auto object_of = [&](u32 slot) {
        const u32 object = word(game, frame.at(slot));
        null_check(game, object, text_08CA2D44);
        return object;
    };
    if (mode == 0u) {
        (void)mVectorInterpolator_holder_from(game, address_of(local_4), a);
        const Ptr<Object_08974788_result> point = mVectorInterpolator_getStartValue(game, object_of(4u), 0u);
        local_C.x = point->x;
        local_C.y = point->f4;
        (void)make_float_pair_object(game, address_of(local_8), &local_C);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)read_float_pair(game, pointer_cast<Object_089761DC>(&local_14), holder);
        (void)mVectorInterpolator_holder_from(game, frame.at(0u), a);
        (void)set_all_start_values(game, object_of(0u), &local_14);
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

GT_FUNCTION(0x08974E28u, mVectorInterpolator_destroy_and_free, Void, (Game &game, Ptr<mVectorInterpolator> self)) {
    delete_node_with_vector(game, self, methods_of_mVectorInterpolator, methods_08CCD174, 0x08BE5BC0u, 0u, true);
}

GT_FUNCTION(0x08975E7Cu, visit_32_byte_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 32u);
}

GT_FUNCTION(0x0897609Cu, visit_40_byte_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 40u);
}

GT_FUNCTION(0x0897613Cu, visit_168_byte_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDE20, 168u);
}

// mToolTipFace_destroy_and_free(this): the deleting destructor of a 576-byte list panel (vtables 0x08CCCAB8 / 0x08CCCCF4):
// locals +0x1F8 / +0x1F4, the list +0x1E4 (clear_string_list), string +0x1E0, then list_panel_teardown.
GT_FUNCTION(0x0897EA6Cu, mToolTipFace_destroy_and_free, Void, (Game &game, Ptr<mToolTipFace> self)) {
    self->method_table = pointer_cast<Object_08982BE8_vtable>(methods_of_mToolTipFace);
    self->members.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCCF4);
    GT_FRAME(0x30u);
    (void)gt_core_holder_destroy(game, self + 504u);
    (void)gt_core_holder_destroy(game, address_of(self->core_holder));
    (void)clear_string_list(game, self + 484u);
    release_string(game, self->text);
    {
        self->members.fB8 = float_of(methods_08CCE158);
        for (const auto [vector, scratch] : {std::pair{468u, 2u}, std::pair{444u, 1u}}) {
            (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
            if (const u32 data = word(game, self + vector); data != 0u)
                (void)free_memory(game, data);
        }
        release_string(game, self->members.right_vector.end);
        (void)func_0897D548(game, self + 240u);
        (void)mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// set_tooltip_text_from_object(_, a, b, holder): the editor object (mToolTipFace_holder_from) takes a text (set_text_and_restart_timer) — the held
// object's (its virtual +0xC), or empty without one.
GT_FUNCTION(0x0897F54Cu, set_tooltip_text_from_object, Void, (Game &game, u32, u32 source, u32, Ptr<Object_0897F54C_3> holder)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    if (holder->f0 == 0u) {
        (void)mToolTipFace_holder_from(game, address_of(local_10), source);
        const Ptr<mToolTipFace> editor = local_10;
        if (editor == 0u) (void)gt_core_null_object_check(game);
        put(game, frame.at(12u), kEmptyString);
        (void)set_text_and_restart_timer(game, editor, frame.at(12u));
        release_string(game, word(game, frame.at(12u)));
        gt_core_holder_destroy(game, &local_10);
        return;
    }
    (void)mToolTipFace_holder_from(game, address_of(local_8), source);
    const Ptr<mToolTipFace> editor = local_8;
    if (editor == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0897F54C_held> held = holder->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, held->method_table->fC, {frame.at(4u), held});
    (void)set_text_and_restart_timer(game, editor, frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, &local_8);
}

// mToolTipFace_draw_tooltip_text(this, x): the delegate's (+0x1F0) virtual +0xC when there is one; else, when enabled
// (+0x205), x's virtual +0x110(0) ... +0x114 around the part +0xF0 taking +0x224/+0x230 (apply_object_draw_settings,
// fetch_renderer_floats) and the name get_text_locked makes, handed to lay_out_text_with_entry_value.
GT_FUNCTION(0x0897FA08u, mToolTipFace_draw_tooltip_text, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (const Ptr<mToolTipFace> delegate = word(game, self + 496u); delegate != 0u) {
        call_slot(game, delegate, 12u, {delegate, x});
        return;
    }
    if (u8_at(game, self + 517u) == 0u) return;
    const Ptr<Object_0897D5D0> part = self + 240u;
    (void)call_slot(game, x, 272u, {x, 0u});
    bits(part->fB4) = bits(self->first_pair.z_position);
    bits(part->fB8) = bits(self->second_pair.z_position);
    (void)apply_object_draw_settings(game, part, x);
    (void)get_text_locked(game, address_of(local_4), self);
    (void)lay_out_text_with_entry_value(game, x, &local_4);
    release_string(game, local_4);
    (void)fetch_renderer_floats(game, part);
    call_pointer(game, x->method_table->draw_callback, {x});
}

GT_FUNCTION(0x0897FEBCu, mToolTipFace_action_type, Void, (Game &game, u32 out, u32 context, u32 mode, u32 holder)) {
    const bool get = static_cast<s32>(mode) <= 0;
    member_setting(game, out, context, mode, holder, get, 0x0897E844u, text_08CA3400, text_08CA3390, 492u, false);
}

// mToolTipFace_reset_text_and_values(this, x): resets an editor — notify_live_target_with_null, the text set to 0x08C8BF14 (set_text_and_restart_timer),
// mWidget_reset_value_and_destroy_tree, and the two values +0x1F4 / +0x1F8 to null.
GT_FUNCTION(0x08982144u, mToolTipFace_reset_text_and_values, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> x)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x40u);
    (void)notify_live_target_with_null(game, self);
    (void)String_from_text(game, frame.at(12u), table_08C8BF14, frame.at(1u));
    (void)set_text_and_restart_timer(game, self, frame.at(12u));
    release_string(game, word(game, frame.at(12u)));
    (void)mWidget_reset_value_and_destroy_tree(game, pointer_cast<Object_08969B48>(self), x);
    for (const auto [member, slot] : {std::pair{500u, 8u}, std::pair{504u, 4u}}) {
        (void)Holder_copy_2(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    }
}

GT_FUNCTION(0x08984C78u, MTextSetting_load_aligned, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put8(game, self + 56u, read_property(game, visitor, methods_08CCD9C0, true));
}

// MTextSetting_load_abbreviate(this, visitor): a byte property into +0x39.
GT_FUNCTION(0x08984D2Cu, MTextSetting_load_abbreviate, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put8(game, self + 57u, read_property(game, visitor, methods_08CCD9C0, true));
}

GT_FUNCTION(0x08984E9Cu, MTextSetting_load_multiline, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->is_multiline = 1u;
    put8(game, self + 54u, static_cast<u8>(value));
}

// MTextSetting_load_type_spacing (a float property into +0xA4) and MTextSetting_load_multiline (a byte property into +0x36), flag +0xC4 set.
GT_FUNCTION(0x08984F58u, MTextSetting_load_type_spacing, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->is_multiline = 1u;
    bits(self->type_spacing) = value;
}

// Float properties stored as they are: MTextSetting_load_nextline_offset (+0xA0, flag +0xC4), mWidget_load_cursor_align_y (+0xD8),
// mWidget_load_cursor_align_x (+0xD4).
GT_FUNCTION(0x08985014u, MTextSetting_load_nextline_offset, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->is_multiline = 1u;
    bits(self->nextline_offset) = value;
}

// MTextSetting_load_outline_value: a float property into +0x70.
GT_FUNCTION(0x089850D0u, MTextSetting_load_outline_value, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    bits(self->outline_value) = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08985184u, MTextSetting_load_shadow_value, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    bits(self->shadow_value) = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x089852ECu, MTextSetting_load_scale_y, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->is_multiline = 1u;
    bits(self->scale_y) = value;
    bits(self->height) = value;
}

// Float properties stored as they are: MTextSetting_load_scale_x (+0xBC and +0x40, flag +0xC4), MTextSetting_load_scale_y (+0xC0 and
// +0x44, flag +0xC4), MTextSetting_load_shadow_value (+0x48), mWidget_load_opacity (+0xC8); MTextSetting_load_align an int property (+0x3C).
GT_FUNCTION(0x089853ACu, MTextSetting_load_scale_x, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->is_multiline = 1u;
    bits(self->scale_x) = value;
    bits(self->width) = value;
}

GT_FUNCTION(0x0898546Cu, MTextSetting_load_shadow_color, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    read_color_into(game, self, visitor, 80u);
}

// Colour properties (read_color_into): MTextSetting_load_text_color (+0x10), MTextSetting_load_shadow_color (+0x50).
GT_FUNCTION(0x0898555Cu, MTextSetting_load_text_color, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    read_color_into(game, self, visitor, 16u);
}

GT_FUNCTION(0x08985710u, MTextSetting_load_align, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put(game, self + 60u, read_property(game, visitor, methods_08CCD978, false));
}

GT_FUNCTION(0x08985878u, func_08985878, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 228u);
}

GT_FUNCTION(0x08985918u, MTextSetting_load_TSTparam, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 204u);
}

// MTextSetting_load_outline_color(this, visitor): a colour property (descriptor vtable 0x08CCE190, a white local, -1) copied
// into the block +0x80 (Vector4_assign and its +0x10).
GT_FUNCTION(0x08985AB4u, MTextSetting_load_outline_color, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    GT_FRAME(0x60u);
    const u32 descriptor = frame.at(4u);
    const u32 value = frame.at(32u);
    put(game, descriptor + 4u, kEmptyString);
    put_float(game, value, 1.0f);
    put(game, descriptor + 8u, 0xFFFFFFFFu);
    put(game, descriptor, methods_08CCE190);
    for (const u32 at : {12u, 8u, 4u}) put_float(game, value + at, 1.0f);
    put(game, value + 16u, 0xFFFFFFFFu);
    put(game, descriptor + 12u, value);
    call_pointer(game, visitor->method_table->read_method, {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 4u));
    if (self + 128u != value) {
        (void)Vector4_assign(game, self + 128u, value);
        self->outline_color.f10 = word(game, value + 16u);
    }
}

// MTextSetting_load_num_proportional: a byte property into +0x35, flag +0xC4 set.
GT_FUNCTION(0x08985BA4u, MTextSetting_load_num_proportional, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->is_multiline = 1u;
    put8(game, self + 53u, static_cast<u8>(value));
}

// Class_08CCE1A8_destroy(this): destructor — vtable 0x08CCE1A8, the string +0x30, base destroy_text_reader.
GT_FUNCTION(0x08985FE4u, Class_08CCE1A8_destroy, Void, (Game &game, Ptr<Object_08970758_1> self)) {
    self->method_table = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    GT_FRAME(0x20u);
    release_string(game, self->name);
    destroy_text_reader(game, pointer_cast<Object_089EC798>(self));
}

// Class_08CCE1A8_parse_named_or_counted_node(parser, node): reads a token (read_and_store_token into a local string): a name (256) is given to
// the node (+0x4) and the node parses itself (virtual +0x8); "[" n "]" sets the node's count (+0x8) first
// and closes the scope (skip_brace_block); "}" marks the parser's end (+0x34 = 259).
GT_FUNCTION(0x08987A9Cu, Class_08CCE1A8_parse_named_or_counted_node, Void, (Game &game, Ptr<Object_08970758_1> parser, Ptr<Object_08987A9C_1> node)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    text = kEmptyString;
    const u32 token = read_and_store_token(game, parser, pointer_cast<Object_089868A8_1>(&text));
    if (token == 256u) {
        (void)String_assign(game, address_of(node->f4), &text);
        call_pointer(game, node->method_table->f8, {node, parser});
    } else if (token == 91u) {
        (void)read_and_store_token(game, parser, pointer_cast<Object_089868A8_1>(&text));
        const u32 count = func_08B77BFC(game, text);
        (void)read_and_store_token(game, parser, pointer_cast<Object_089868A8_1>(&text));
        (void)read_and_store_token(game, parser, pointer_cast<Object_089868A8_1>(&text));
        node->count = count;
        call_pointer(game, node->method_table->f8, {node, parser});
        (void)skip_brace_block(game, parser, 1u);
    } else if (token == 125u) {
        parser->token = 259u;
    }
    release_string(game, text);
}

// mTextFace_destroy_and_free(this): the deleting destructor of a 512-byte panel (vtables 0x08CBC030 / 0x08CBC26C): its
// string +0x1F4, local +0x1E0, then list_panel_teardown; 512 bytes freed.
GT_FUNCTION(0x089899ECu, mTextFace_destroy_and_free, Void, (Game &game, Ptr<Object_08969B48> self)) {
    self->method_table = methods_of_mTextFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    GT_FRAME(0x30u);
    release_string(game, self->text);
    (void)gt_core_holder_destroy(game, address_of(self->name_string));
    {
        self->f38.fB8 = float_of(methods_08CCE158);
        for (const auto [vector, scratch] : {std::pair{468u, 2u}, std::pair{444u, 1u}}) {
            (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
            if (const u32 data = word(game, self + vector); data != 0u)
                (void)free_memory(game, data);
        }
        release_string(game, self->f38.right_vector.end);
        (void)func_0897D548(game, self + 240u);
        (void)mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// mTextFace_refresh_text_from_view(this): after mNode_set_low_flags_to_one, the view (+0x1E0) is applied — set_text_2 with its name
// (make_string_locked), set_looked_up_text with its state (func_089CBF70) — and +0x1E8 is set when this's own name
// (get_name_string) is empty.
GT_FUNCTION(0x0898A314u, mTextFace_refresh_text_from_view, Void, (Game &game, Ptr<Object_08969B48> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mNode_set_low_flags_to_one(game, pointer_cast<mNode>(self));
    Ptr<Object_089CBF70> view = self->name_string;
    if (view == 0u) (void)gt_core_null_object_check(game);
    (void)make_string_locked(game, address_of(local_4), view);
    (void)set_text_2(game, self, &local_4);
    release_string(game, local_4);
    view = self->name_string;
    if (view == 0u) (void)gt_core_null_object_check(game);
    (void)set_looked_up_text(game, self, func_089CBF70(game, view));
    (void)get_name_string(game, frame.at(8u), self);
    if (word(game, word(game, frame.at(8u)) - 12u) == 0u) put8(game, self + 488u, 1u);
    release_string(game, word(game, frame.at(8u)));
}

GT_FUNCTION(0x0898A428u, mTextFace_set_mode_if_unnamed, Void, (Game &game, Ptr<Object_08969B48> self)) {
    u32 name;
    {
        GT_FRAME(0x20u);
        (void)mNode_set_low_flags_to_two(game, self);
        (void)get_name_string(game, frame.at(4u), self);
        name = word(game, frame.at(4u));
    }
    if (word(game, name - 12u) == 0u) put8(game, self + 0x1E8u, 2u);
    release_string(game, name);
}

// mTextFace_set_owner_and_restart_state(this): after mWidget_set_owner_value_and_mark_dirty, scales +0x1EC / +0x1F0 = 1, byte +0x1B4 = 1, the 64-bit stamp
// +0x1C8 = func_08B2E05C(); state +0x1E8 = 3 when the name get_name_string gives is empty.
GT_FUNCTION(0x0898A4ACu, mTextFace_set_owner_and_restart_state, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08809BB0_1> a1)) {
    GT_FRAME(0x20u);
    (void)mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), a1);
    const u32 one = std::bit_cast<u32>(1.0f);
    bits(self->timer) = one;
    put(game, self + 0x1ECu, one);
    put8(game, self + 0x1B4u, 1u);
    const u64 now = func_08B2E05C(game);
    self->timestamp_low = static_cast<u32>(now);
    self->timestamp_high = static_cast<u32>(now >> 32);
    (void)get_name_string(game, frame.at(4u), self);
    const u32 name = word(game, frame.at(4u));
    if (word(game, name - 12u) == 0u) put8(game, self + 0x1E8u, 3u);
    release_string(game, name);
}

// mTextFace_reset_value_and_clear_name(this): mWidget_reset_value_and_destroy_tree, the name swap_strings(&s, this + 0x1F4) read and released, then
// set_text_from_chars(this, the table at 0x08C8C0C4) in state 3 (+0x1E8).
GT_FUNCTION(0x0898A558u, mTextFace_reset_value_and_clear_name, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08809BB0_1> a1)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    u32 name;
    {
        GT_FRAME(0x20u);
        (void)mWidget_reset_value_and_destroy_tree(game, self, a1);
        put(game, frame.at(4u), kEmptyString);
        (void)swap_strings(game, frame.at(4u), address_of(self->text));
        name = word(game, frame.at(4u));
    }
    release_string(game, name);
    if (u8_at(game, self + 0x1E8u) != 3u) return;
    GT_FRAME(0x20u);
    set_text_from_chars(game, self, table_text_face_default_text);
}

// mTextFace_text(holder *out, a, n, holder): the string setting of the object mTextFace_holder_from gives — n == 0
// reads it (get_name_string, out = StringObject_make of it), n == 1 sets it to the held object's string (virtual
// +0xC, set_text_2) or, with an empty holder, to 0x08C8C0C4 (set_text_from_chars).
GT_FUNCTION(0x0898AF30u, mTextFace_text, Void, (Game &game, u32 out, u32 source, u32 n, Ptr<Object_0898AF30_3> holder)) {
    if (n > 1u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, made, 0x10u);
    (void)mTextFace_holder_from(game, address_of(made), source);
    const Ptr<Object_08969B48> object = made;
    if (n == 0u) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 8u);
        GT_LOCAL(u32, value, 0xCu);
        (void)get_name_string(game, address_of(text), object);
        (void)StringObject_make(game, &value, &text);
        if (out != address_of(value)) (void)gt_core_holder_reset(game, out, value);
        (void)gt_core_holder_destroy(game, &value);
        release_string(game, text);
    } else if (const Ptr<Object_0898AF30_held> held = holder->held_object; held != 0u) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (held == 0u) (void)gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 4u);
        call_pointer(game, held->method_table->fC, {address_of(text), held});
        (void)set_text_2(game, object, &text);
        release_string(game, text);
    } else {
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)set_text_from_chars(game, object, table_text_face_default_text);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0898D17Cu, visit_mode_property, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 0x1E9u);
}

// mScrollRange_adjustment with other constants:
GT_FUNCTION(0x08993CACu, mScrollbar_adjustment, Void, (Game &game, u32 out, u32 source, u32 n, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const auto object_at = [&](u32 slot) {
        (void)mScrollbar_holder_from_2(game, frame.at(slot), source);
        const u32 object = word(game, frame.at(slot));
        null_check(game, object, text_08CA4160);
        return object;
    };
    if (n == 0u) {
        const Ptr<Object_08966DA4> object = object_at(12u);
        local_10 = get_valid_node(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)set_node(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<Object_08808D54> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)set_node(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

// read_int_property(this, visitor): the int property read into +0x134.
GT_FUNCTION(0x08994294u, read_int_property, Void, (Game &game, Ptr<Object_08994294> self, Ptr<Object_08970758_1> visitor)) {
    self->f134 = read_property(game, visitor, methods_08CCD978, false);
}

GT_FUNCTION(0x08994348u, mScrollbar_load_spacing, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 296u);
}

GT_FUNCTION(0x089943E8u, mScrollbar_load_homogeneous, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 292u);
}

// mScrollRange_adjustment(holder *out, a, n, holder): the object mScrollRange_holder_from gives; with n == 0 out holds its value
// (get_oriented_adjustment through Holder_copy_2), with n == 1 it takes the holder's (mAdjustment_holder_from_2, set_oriented_adjustment) or
// 0 when the holder is empty.
GT_FUNCTION(0x089955D4u, mScrollRange_adjustment, Void, (Game &game, u32 out, Ptr<Object_089953B4_1> source, u32 n, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const auto object_at = [&](u32 slot) {
        (void)mScrollRange_holder_from(game, frame.at(slot), source);
        const u32 object = word(game, frame.at(slot));
        null_check(game, object, text_08CA4294);
        return object;
    };
    if (n == 0u) {
        const Ptr<Object_08808D54> object = object_at(12u);
        local_10 = get_oriented_adjustment(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)set_oriented_adjustment(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<Object_08808D54> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)set_oriented_adjustment(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08995A78u, func_08995A78, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

GT_FUNCTION(0x08995B18u, mScrollRange_load_border_width, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

// mScrollRange_load_direction(this, visitor): the int property read into +0x120.
GT_FUNCTION(0x08995BB8u, mScrollRange_load_direction, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    self->style.style = read_property(game, visitor, methods_08CCD978, false);
}

GT_FUNCTION(0x089992D0u, mScrollClip_load_interpolate_ratio, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089995D4u, mScrollClip_load_interpolate_unit, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

GT_FUNCTION(0x08999B74u, mScrollBox_adjustment, Void, (Game &game, u32 out, u32 source, u32 n, Ptr<u32> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    const auto object_at = [&](u32 slot) {
        (void)mScrollBox_holder_from(game, frame.at(slot), source);
        const u32 object = word(game, frame.at(slot));
        null_check(game, object, text_08CA4598);
        return object;
    };
    if (n == 0u) {
        const Ptr<Object_089999CC> object = object_at(12u);
        local_10 = get_live_held_object(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)set_weak_held_object(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<mScrollBox> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)set_weak_held_object(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x0899B53Cu, mScrollArea_load_h_spacing, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE498, 296u);
}

// set_watch_from_arguments(_, a, n, const value *args): for n >= 2, the object mScriptWatcher_holder_from gives takes the context
// args[0] (mRenderContext_holder_from, at +0x28), the value args[1] (assign_held_reference_2) and the rest appended to its vector
// +0x2C.
GT_FUNCTION(0x0899BD6Cu, set_watch_from_arguments, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_0899BD6C_3> args)) {
    if (static_cast<s32>(n) < 2) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_0899BB04_1, local_8, 8u);
    (void)mScriptWatcher_holder_from(game, address_of(local_0), source);
    (void)mRenderContext_holder_from(game, &local_4, pointer_cast<Object_089AB2C4_1>(args));
    const auto object = [&] {
        const u32 value = local_0;
        null_check(game, value, text_08CA4750);
        return value;
    };
    put(game, object() + 40u, local_4);
    (void)Holder_copy_3(game, address_of(local_8), address_of(args->holder));
    (void)assign_held_reference_2(game, object(), &local_8);
    const Ptr<Object_08B8A03C> vector = object() + 44u;
    if (!(static_cast<s32>(n) < 3)) {
        for (u32 i = 2u; i != n; ++i) push_value(game, vector, args + 8u + (i - 2u) * 4u);
    }
    (void)gt_core_holder_destroy(game, &local_8.held_reference);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// mScaleBar_index(holder *out, _, mode, holder): the options' (mScaleBar_holder_from) rounded value (func_0899D064,
// half away from zero) read into out (adhoc_new_integer_object) in mode 0; set from the held object's virtual +0x54
// (set_clamped_value) in mode 1.
GT_FUNCTION(0x0899E9A8u, mScaleBar_index, Void, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899E9A8_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (mode == 0u) {
        (void)mScaleBar_holder_from(game, address_of(local_8), source);
        const Ptr<Object_0899D064> options = local_8;
        if (options == 0u) (void)gt_core_null_object_check(game);
        const float value = func_0899D064(game, options);
        (void)gt_core_holder_destroy(game, &local_8);
        const Ptr<u32> slot = 0.0f <= value ? frame.at(4u) : frame.at(0u);
        const float rounded = 0.0f <= value ? value + 0.5f : value - 0.5f;
        (void)adhoc_new_integer_object(game, slot, static_cast<u32>(trunc_word(rounded)));
        if (out != slot) (void)gt_core_holder_reset(game, out, *slot);
        gt_core_holder_destroy(game, slot);
    } else if (mode == 1u) {
        (void)mScaleBar_holder_from(game, address_of(local_C), source);
        const Ptr<Object_0899D06C> options = local_C;
        if (options == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_0899E9A8_held> held = holder->held_object;
        if (held == 0u) (void)gt_core_null_object_check(game);
        (void)set_clamped_value(game, options, call_pointer(game, held->method_table->f54, {held}).f0);
        gt_core_holder_destroy(game, &local_C);
    }
}

// mScaleBar_min(holder *out, _, mode, holder): float_setting with func_0899D0A8 / func_0899D0B0.
GT_FUNCTION(0x0899EC14u, mScaleBar_min, Void, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899EC14_3> holder)) {
    float_setting(game, out, source, mode, holder, 0x0899D0A8u, 0x0899D0B0u);
}

// mScaleBar_max(holder *out, _, mode, holder): float_setting with func_0899D144 / func_0899D14C.
GT_FUNCTION(0x0899ED14u, mScaleBar_max, Void, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899EC14_3> holder)) {
    float_setting(game, out, source, mode, holder, 0x0899D144u, 0x0899D14Cu);
}

GT_FUNCTION(0x0899EE14u, mScaleBar_display_min, Void, (Game &game, u32 out, u32 context, u32 mode, u32 holder)) {
    if (mode > 1u) return;
    member_setting(game, out, context, mode, holder, mode == 0u, 0x0899DD60u, text_08CA496C, text_08CA485C, 300u, true);
}

GT_FUNCTION(0x089A0158u, mScaleBar_load_step, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089A0360u, mScaleBar_load_value, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 288u);
}

GT_FUNCTION(0x089A0400u, visit_float_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

// Deleting destructors of display nodes (184 bytes): mScalarInterpolator_destroy_and_free (8-byte elements, destroy_scalar_interpolator_elements),
// mVectorInterpolator_destroy_and_free (destroy_vector_interpolator_elements, storage released with gt_libc_free).
GT_FUNCTION(0x089A1180u, mScalarInterpolator_destroy_and_free, Void, (Game &game, Ptr<mScalarInterpolator> self)) {
    delete_node_with_vector(game, self, methods_of_mScalarInterpolator, methods_08CCB5DC, 0x08BE5C0Cu, 3u, false);
}

GT_FUNCTION(0x089A2194u, visit_void_property_2, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 32u);
}

GT_FUNCTION(0x089A23A4u, visit_void_property_3, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 36u);
}

GT_FUNCTION(0x089A2444u, visit_void_property_4, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE700, 168u);
}

// mRootWindow_copy_from(this, source): copy — base mBox_copy_from, then from a non-null source +0x120 / +0x124, the
// three names +0x128..+0x130, +0x134 and flag bits 0..8 of +0x138.
GT_FUNCTION(0x089A42E8u, mRootWindow_copy_from, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08968668> source)) {
    {
        GT_FRAME(0x10u);
        (void)mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
        if (source == 0u) return;
        self->focus_flags = source->focus_flags;
        self->mode = source->mode;
        for (const u32 at : {296u, 300u, 304u}) (void)String_assign(game, self + at, source + at);
    }
    const u32 flags = word(game, self + 312u);
    put(game, self + 308u, word(game, source + 308u));
    copy_flag_bits(game, self, source, 312u, 9u, flags);
}

// update_tooltip_label(this): the label +0x148 shows the owner's text (set_localized_text with its +0xCC) when the owner
// (get_focused_widget) has bit 23 of +0xE0, else whatever set_text_and_restart_timer makes of it.
GT_FUNCTION(0x089A4CBCu, update_tooltip_label, Void, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    if (self->tooltip_face == 0u) return;
    GT_FRAME(0x20u);
    const Ptr<Object_089A4CBC_owner> owner = get_focused_widget(game, self);
    if (owner != 0u && (owner->flags & 0x800000u) != 0u) {
        set_localized_text(game, self->tooltip_face, address_of(owner->text));
        return;
    }
    put(game, frame.at(4u), kEmptyString);
    (void)set_text_and_restart_timer(game, self->tooltip_face, frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
}

// mRootWindow_destroy_tree_and_clear_state(this): mNode_destroy_tree_if_mode_one, reset_held_handle when +0x138 & 5 is 1, clear_tree_2, clear_tree_3, then
// the name swap_strings reads from +0x130 (released).
GT_FUNCTION(0x089A572Cu, mRootWindow_destroy_tree_and_clear_state, Void, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x20u);
    (void)mNode_destroy_tree_if_mode_one(game, pointer_cast<Object_08969B48>(self));
    if ((word(game, self + 312u) & 5u) == 1u) (void)reset_held_handle(game, self);
    (void)clear_tree_2(game, self);
    (void)clear_tree_3(game, self);
    put(game, frame.at(4u), kEmptyString);
    (void)swap_strings(game, frame.at(4u), self + 304u);
    release_string(game, word(game, frame.at(4u)));
}

// mRootWindow_destroy_and_free(this): the deleting destructor of a 400-byte class (vtables 0x08CBAD20 / 0x08CBAF78): its
// trees +0x16C (destroy_holder_tree) and +0x154 (destroy_weak_ref_tree), local +0x150, object +0x144 (gt_core_object_release_weak),
// member +0x13C (free_list_nodes), strings +0x130, +0x12C, +0x128; base mSBox_destroy_2.
GT_FUNCTION(0x089A5868u, mRootWindow_destroy_and_free, Void, (Game &game, Ptr<Object_08968668> self)) {
    self->method_table = pointer_cast<Object_089BC2CC_table>(methods_of_mRootWindow);
    self->secondary_method_table = methods_08CBAF78;
    GT_FRAME(0x20u);
    (void)destroy_holder_tree(game, address_of(self->tree), self->tree.root);
    (void)destroy_weak_ref_tree(game, self + 340u, word(game, self + 348u));
    (void)gt_core_holder_destroy(game, address_of(self->held_handle));
    if (const Ptr<Object_08808D54> object = self->focused_widget; object != 0u) (void)gt_core_object_release_weak(game, object);
    (void)free_list_nodes(game, address_of(self->focus_list));
    for (const u32 member : {304u, 300u, 296u}) release_string(game, word(game, self + member));
    (void)mSBox_destroy_2(game, pointer_cast<mSBox>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x089A5EF4u, mRootWindow_load_navigate_sound, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 296u);
}

GT_FUNCTION(0x089A60A4u, read_flag_bit_8, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 8u)) | ((value & 1u) << 8u));
}

GT_FUNCTION(0x089A621Cu, mRootWindow_load_navigate_insensitive, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 6u)) | ((value & 1u) << 6u));
}

GT_FUNCTION(0x089A6394u, mRootWindow_load_navigate_wraparound, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 4u)) | ((value & 1u) << 4u));
}

GT_FUNCTION(0x089A6450u, mRootWindow_load_navigate_start_front, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 3u)) | ((value & 1u) << 3u));
}

GT_FUNCTION(0x089A650Cu, mRootWindow_load_noload, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 2u)) | ((value & 1u) << 2u));
}

GT_FUNCTION(0x089A65C8u, mRootWindow_load_take_lower_memory, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 1u)) | ((value & 1u) << 1u));
}

GT_FUNCTION(0x089A6684u, mRootWindow_load_preload, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 0u)) | ((value & 1u) << 0u));
}

GT_FUNCTION(0x089A6740u, mRootWindow_load_navigate_clip_angle, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089A67E0u, mRootWindow_load_display_priority, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 308u);
}

GT_FUNCTION(0x089A6880u, mRootWindow_load_bgm, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 300u);
}

// func_089A8B20(this) -> &current entry + 0x10.
GT_FUNCTION(0x089A8B20u, func_089A8B20, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return current_entry(game, self) + 0x10u;
}

// func_089A8B38 / func_089A8B50(this) -> the current entry's float at +0 / +4.
GT_FUNCTION(0x089A8B38u, func_089A8B38, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<float> entry = current_entry(game, self);
    return *entry;
}

GT_FUNCTION(0x089A8B50u, func_089A8B50, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<Object_089A8B50_entry> entry = current_entry(game, self);
    return entry->f4;
}

// func_089A8B68 / func_089A8B80 / mRenderContext_get_opacity(this) -> the float at +0x8 / +0xC / +0x34 of the current entry.
GT_FUNCTION(0x089A8B68u, func_089A8B68, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<Object_089A8B68_entry> entry = current_entry(game, self);
    return entry->f8;
}

GT_FUNCTION(0x089A8B80u, func_089A8B80, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<Object_089A8B80_entry> entry = current_entry(game, self);
    return entry->fC;
}

// func_089A8B98(this) -> the current entry.
GT_FUNCTION(0x089A8B98u, func_089A8B98, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return current_entry(game, self);
}

// func_089A8B98 with other constants:
GT_FUNCTION(0x089A8BACu, func_089A8BAC, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return current_entry(game, self);
}

GT_FUNCTION(0x089A8BC0u, func_089A8BC0, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return current_entry(game, self);
}

// func_089A8B20 with other constants:
GT_FUNCTION(0x089A8BDCu, func_089A8BDC, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return current_entry(game, self) + 0x10u;
}

GT_FUNCTION(0x089A8BF4u, mRenderContext_get_opacity, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<Object_089A8BF4_entry> entry = current_entry(game, self);
    return entry->opacity;
}

// mRenderContext_set_opacity(value in $f12, this): the current entry's float at +0x34 = value.
GT_FUNCTION(0x089A8C0Cu, mRenderContext_set_opacity, Word, (Game &game, Ptr<Object_08809BB0_1> self, float value)) {
    const Ptr<Object_089A8C0C_result> entry = current_entry(game, self);
    entry->opacity = std::bit_cast<u32>(value);
    return entry;
}

// step_index_back(this, other): steps the current index (+0xB4) back by one; when the current entry's
// float at +0x34 is positive it first calls notify_delegate_step_back(this, other) and, if other's flag 0x2000
// (+0xE0) or 0x80 (+0xE4) is set, also decrements the counter at +0x13C.
GT_FUNCTION(0x089A8D6Cu, step_index_back, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> other)) {
    u32 index = self->history_count;
    if (0.0f < Ptr<Object_089A8D6C_given>(current_entry(game, self))->f34) {
        {
            GT_FRAME(0x10u);
            (void)notify_delegate_step_back(game, self, other);
        }
        const bool flagged = (other->state_flags & 0x2000u) != 0u || (other->layout_flags & 0x80u) != 0u;
        if (flagged) {
            const u32 counter = self->f13C;
            index = self->history_count;
            self->f13C = counter - 1u;
        } else {
            index = self->history_count;
        }
    }
    self->history_count = index - 1u;
}

// mRenderContext_pageOutRootTransition(this): settings_step with clear_root_transition_state.
GT_FUNCTION(0x089AB77Cu, mRenderContext_pageOutRootTransition, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, false, 0x089A7A38u, false);
}

// mRenderContext_syncOutRootTransition(this): run_object_with_strings_2(owner, this) for the owner get_root_transition gives, when it is attached
// (mRootTransition_root_window) and ready (is_active).
GT_FUNCTION(0x089AB800u, mRenderContext_syncOutRootTransition, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)get_root_transition(game, address_of(local_0), self);
    auto owner = [&]() {
        const u32 object = local_0;
        null_check(game, object, text_08CA50AC);
        return object;
    };
    if (mRootTransition_root_window(game, owner()) != 0u && is_active(game, owner()) != 0u)
        (void)run_object_with_strings_2(game, owner(), self);
    gt_core_holder_destroy(game, &local_0);
}

// mRenderContext_pageInRootTransition(this): settings_step with is_active and set_root_transition_state_two, +0x6C cleared first.
GT_FUNCTION(0x089AB8A8u, mRenderContext_pageInRootTransition, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, true, 0x089A7F7Cu, true);
}

// mRenderContext_syncInRootTransition(this): settings_step with is_active and run_and_wait_while_busy.
GT_FUNCTION(0x089AB954u, mRenderContext_syncInRootTransition, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, true, 0x089A7E14u, false);
}

GT_FUNCTION(0x089AD6FCu, append_pending_word, Word, (Game &game, Ptr<Object_08809BB0_1> container, Ptr<mRenderControl> x)) {
    return push_word_u32(game, container, x, 0x12Cu, 0x08BFAA94u);
}

// mProject_destroy_and_free(this): deleting destructor — vtables 0x08CBB320 / 0x08CBB578, member +0x120 (func_08B48804),
// local +0x11C, string +0x118, base mComposite_destroy_2, 304 bytes.
GT_FUNCTION(0x089B3ED8u, mProject_destroy_and_free, Void, (Game &game, Ptr<Object_089B3448> self)) {
    self->method_table = pointer_cast<Object_089B3448_0>(methods_of_mProject);
    self->second_method_table = methods_08CBB578;
    GT_FRAME(0x20u);
    (void)func_08B48804(game, self + 288u);
    (void)gt_core_holder_destroy(game, self + 284u);
    release_string(game, self->string);
    (void)mComposite_destroy_2(game, pointer_cast<mComposite>(self));
    free_memory(game, self);
}

// call_with_joined_path(a, b, c) -> func_089B3688(a, &name, c) for the name build_joined_path(&name, a, b) builds.
GT_FUNCTION(0x089B4754u, call_with_joined_path, Word, (Game &game, Ptr<Object_089B3448> a, Ptr<Object_08968668> b, u32 c)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)build_joined_path(game, address_of(local_4), a, b);
    const u32 result = func_089B3688(game, a, &local_4, c);
    release_string(game, local_4);
    return result;
}

// insert_child_before(list, node, before): retains node (gt_core_object_retain), detaches it from a previous parent
// (+0x48, func_089B8BAC), links it before `before` (or last) in the list (head +0xC, tail +0x10, links
// +0x50 / +0x54) under the node lock, counts it (+0x8) and tells it (set_reference_and_cached_word); then the node's
// virtual +0x108 gets its name (func_08A7BDB0) and the list's owner (+0x4) its virtual +0x188(node).
GT_FUNCTION(0x089B8C6Cu, insert_child_before, Void, (Game &game, Ptr<Object_089B8804> list, Ptr<Object_08808D54> node, Ptr<Object_08808D54> before)) {
    constexpr u32 kNestedLockMutex = &g_nested_lock_mutex;
    if (node == 0u) return;
    GT_FRAME(0x30u);
    (void)gt_core_object_retain(game, node);
    if (const Ptr<Object_089B8F38> parent = node->parent_container; parent != 0u) (void)func_089B8BAC(game, pointer_cast<Object_089B8804>(parent), node);
    (void)lock_recursive_mutex(game, kNestedLockMutex);
    const Ptr<Object_08808D54> previous = before != 0u ? Ptr<Object_08808D54>(before->prev_sibling) : Ptr<Object_08808D54>(list->tail);
    put(game, previous != 0u ? previous + 84u : list + 12u, node);
    put(game, before != 0u ? before + 80u : list + 16u, node);
    node->prev_sibling = previous;
    node->next_sibling = before;
    (void)set_reference_and_cached_word(game, node, pointer_cast<Object_089B8F38>(list));
    list->node_count += 1u;
    (void)unlock_mutex_2(game, kNestedLockMutex);
    const u32 named = node->method_table->registration_method;
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node)), frame.at(1u));
    (void)call_address(game, named, {node, frame.at(4u)});
    release_string(game, word(game, frame.at(4u)));
    const Ptr<Object_08808D54> owner = list->owner;
    call_pointer(game, owner->method_table->f188, {owner, node});
}

GT_FUNCTION(0x089B9D20u, func_089B9D20, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 100u);
}

GT_FUNCTION(0x089B9DC0u, mNodeGroup_load_nodes, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 100u);
}

// mNode_notify_items_and_require_script(this): every item (+0x54 chain) of every group (+0x18 chain from +0x44, items from +0xC)
// gets its virtual +0x130; then the name get_string_by_key builds from the context (get_shared_manager_singleton) goes to
// require_script_for_source when not empty.
GT_FUNCTION(0x089BCB40u, mNode_notify_items_and_require_script, Void, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    for (Ptr<Object_089BCB40_group> group = self->group_list; group != 0u; group = group->f18) {
        for (Ptr<Object_089B3448> item = group->item; item != 0u; item = item->next_item)
            call_pointer(game, item->method_table->f130, {item});
    }
    (void)get_shared_manager_singleton(game, address_of(local_4));
    const Ptr<Object_089C87A8_1> context = local_4;
    if (context == 0u) (void)gt_core_null_object_check(game);
    (void)get_string_by_key(game, &local_8, context, self);
    (void)gt_core_holder_destroy(game, &local_4);
    if (word(game, local_8 - 12u) != 0u) (void)require_script_for_source(game, address_of(local_8), self);
    release_string(game, local_8);
}

// func_089BCCDC(this): func_0897D578(this), then the names of func_08BFE6BC's list (register_names).
GT_FUNCTION(0x089BCCDCu, func_089BCCDC, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08BFE6BCu);
}

// mNode_copy_from(this, const node *source): copy — base hObject_copy_from, then the source's name (func_08A7BDB0)
// through this's virtual +0x108, its retained style (+0x3C when live), the transforms +0x40 / +0x4C cleared,
// the value +0x58 (assign_reference_2) and flag bits 2, 3 and 9 of +0x60 (4 and 7-8 cleared).
GT_FUNCTION(0x089BD1E0u, mNode_copy_from, Void, (Game &game, Ptr<mNode> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x30u);
    hObject_copy_from(game, pointer_cast<Object_08A7A3D4>(self), source);
    if (source == 0u) return;
    const u32 named = self->method_table->f108;
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(source)), frame.at(1u));
    (void)call_address(game, named, {self, frame.at(4u)});
    release_string(game, word(game, frame.at(4u)));
    Ptr<Object_089BBB3C_second> style = 0u;
    if (const Ptr<Object_089BBB3C_second> theirs = source->next_node; theirs != 0u && theirs->f4 != 0u) {
        style = theirs;
        (void)gt_core_object_retain_weak(game, theirs);
    }
    if (const Ptr<Object_089BBB3C_second> old = self->second_weak_ref; old != 0u) (void)gt_core_object_release_weak(game, old);
    self->second_weak_ref = style;
    if (const u32 old = self->first_weak_ref; old != 0u) (void)gt_core_object_release_weak(game, old);
    self->first_weak_ref = 0u;
    self->f4C = 0u;
    (void)assign_reference_2(game, address_of(self->alias_name), address_of(source->alias_name));
    u32 flags = self->flags;
    flags = (flags & ~4u) | (((source->alias_name.f8 >> 2) & 1u) << 2);
    self->flags = flags;
    flags = (flags & ~8u) | (((source->alias_name.f8 >> 3) & 1u) << 3);
    flags &= ~0x190u;
    self->flags = flags;
    flags = (flags & ~0x200u) | (((source->alias_name.f8 >> 9) & 1u) << 9);
    self->flags = flags;
      // the last value the original keeps in v0
}

GT_FUNCTION(0x089BE1B0u, mNode_load_is_component, Void, (Game &game, Ptr<mNode> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// mNode_load_has_script: a byte property into bit 2 of +0x60; a set one also marks the visitor (+0x2C = 1).
GT_FUNCTION(0x089BE32Cu, mNode_load_has_script, Void, (Game &game, Ptr<mNode> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true, 0x40u);
    self->flags = (self->flags & ~4u) | ((value & 1u) << 2);
    if (value != 0u) put8(game, visitor + 44u, 1u);
}

GT_FUNCTION(0x089C30F0u, mMoveActor_load_linear, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 202u);
}

GT_FUNCTION(0x089C3190u, mMoveActor_load_repeat, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 201u);
}

GT_FUNCTION(0x089C3230u, mMoveActor_load_out, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 200u);
}

GT_FUNCTION(0x089C32D0u, visit_property_id_203, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 203u);
}

GT_FUNCTION(0x089C3370u, mMoveActor_load_destination_mag, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 160u);
}

GT_FUNCTION(0x089C3410u, mMoveActor_load_source, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA38, 128u);
}

GT_FUNCTION(0x089C34B0u, mMoveActor_load_destination, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA38, 144u);
}

GT_FUNCTION(0x089C3550u, mMoveActor_load_ratio, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 196u);
}

// mRenderContextPSP_reset_virtual_texture_and_flags(this): use_virtual_texture(this + 0x188, 0, 0), then this's two flags.
GT_FUNCTION(0x089C4B24u, mRenderContextPSP_reset_virtual_texture_and_flags, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)use_virtual_texture(game, self + 0x188u, 0u, 0u);
    }
    apply_two_flags(game, self);
}

// register_children_by_path(this, a): for every child (+0xF4, then func_08968A38) of the node func_08A013B8 gives
// (asserting 0x08CA65FC when missing): set_reference_and_cached_word(child, 0), then register_tree_by_path(this, 4, child, the
// string 0x08C8CC2C).
GT_FUNCTION(0x089C8294u, register_children_by_path, Void, (Game &game, Ptr<mManager> self, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)func_08A013B8(game, address_of(local_8), source);
    const Ptr<Object_089C8294_node> node = local_8;
    if (node == 0u) (void)gt_core_null_object_check(game);
    for (Ptr<Object_08808D54> child = node->fF4; child != 0u; child = func_08968A38(game, child)) {
        (void)set_reference_and_cached_word(game, child, 0u);
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), table_08C8CC2C, frame.at(1u));
        (void)register_tree_by_path(game, self, 4u, child, &local_4);
        release_string(game, local_4);
    }
    gt_core_holder_destroy(game, &local_8);
}

// get_shared_manager_singleton(holder *out): out = the shared 128-byte object at 0x08D76DA4 (Holder_copy), created on
// first use (mManager_construct, retained, registered as 0x08C01CE4 with append_node_locked on acquire_initialized_instance's
// object).
GT_FUNCTION(0x089C9C34u, get_shared_manager_singleton, Void, (Game &game, u32 out)) {
    shared_singleton(game, out, table_manager_singleton, 128u, 0x089C99DCu, text_08CA6398, 0x08C01CE4u);
}

GT_FUNCTION(0x089CBC28u, func_089CBC28, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

GT_FUNCTION(0x089CBCC8u, mMBox_load_column, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 288u);
}

GT_FUNCTION(0x089CBD68u, mMBox_load_h_spacing, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089CBE08u, mMBox_load_column_spacing, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089CBEA8u, mMBox_load_v_spacing, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

// set_string_locked_2(this, const string *s): under the lock 0x08CF4F40, this's string +0x14 becomes a copy of s
// (String_from_text + String_assign), or empty (swap_strings) when s is.
GT_FUNCTION(0x089CC2C4u, set_string_locked_2, Void, (Game &game, Ptr<Object_089CBF70> self, Ptr<u32> source_string)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    const Ptr<u32> member = self + 20u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    (void)gt_libc_page_heap_heap_lock(game, &g_string_mutex);
    const Ptr<Object_08A8220C> text = *source_string;
    if (word(game, text - 12u) != 0u) {
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), pointer_cast<u8>(text), frame.at(2u));
        (void)String_assign(game, member, &local_4);
        release_string(game, local_4);
    } else {
        put(game, frame.at(8u), kEmptyString);
        (void)swap_strings(game, frame.at(8u), member);
        release_string(game, word(game, frame.at(8u)));
    }
    gt_libc_page_heap_heap_unlock(game, &g_string_mutex);
}

// Class_08CCF240_destroy_and_free(this): deleting destructor of a 24-byte record with three strings (+0x14, +0x10, +0xC): vtable
// 0x08CCF240, base func_08A5BB5C.
GT_FUNCTION(0x089CC3D4u, Class_08CCF240_destroy_and_free, Void, (Game &game, Ptr<Object_089CBF70> self)) {
    self->method_table = pointer_cast<Object_08989264_table>(methods_08CCF240);
    GT_FRAME(0x20u);
    for (const u32 at : {20u, 16u, 12u}) release_string(game, word(game, self + at));
    (void)func_08A5BB5C(game, pointer_cast<u32>(self));
    free_memory(game, self);
}

// Class_08CCF240_copy_from(this, other): copies other's strings +0xC / +0x10 (String_assign) and hands
// set_string_locked_2(this, &key) the key make_string_locked builds from other.
GT_FUNCTION(0x089CC7F8u, Class_08CCF240_copy_from, Void, (Game &game, Ptr<Object_089CBF70> self, Ptr<Object_089CBF70> other)) {
    u32 key;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_4, 4u);
        (void)String_assign(game, address_of(self->string), address_of(other->string));
        (void)String_assign(game, self + 0x10u, other + 0x10u);
        (void)make_string_locked(game, address_of(local_4), other);
        (void)set_string_locked_2(game, self, &local_4);
        key = local_4;
    }
    release_string(game, key);
}

// mListBox_copy_from(this, source): copy — base mScrollRange_copy_from, then from a non-null source +0x12C..+0x148, flag
// bits 0..6 of +0x14C and the name +0x150.
GT_FUNCTION(0x089CD39Cu, mListBox_copy_from, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_0896E9F4_1> source)) {
    {
        GT_FRAME(0x10u);
        mScrollRange_copy_from(game, pointer_cast<mScrollRange>(self), source);
    }
    if (source == 0u) return;
    for (u32 at = 300u; at <= 328u; at += 4u) put(game, self + at, word(game, source + at));
    copy_flag_bits(game, self, source, 332u, 7u, self->style.f5C);
    String_assign(game, self + 336u, source + 336u);
}

// mListBox_destroy_and_free(this): the deleting destructor of a 464-byte class (vtables 0x08CC9D60 / 0x08CC9FB8): its
// locals +0x188..+0x17C, the vectors +0x16C and +0x160 (elements destroy_listbox_vector_holders, storage freed), local +0x154,
// string +0x150; base mScrollRange_destroy_2.
GT_FUNCTION(0x089D03DCu, mListBox_destroy_and_free, Void, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    self->method_table = methods_of_mListBox;
    self->f38 = methods_08CC9FB8;
    GT_FRAME(0x30u);
    for (const u32 member : {392u, 388u, 384u, 380u}) (void)gt_core_holder_destroy(game, self + member);
    for (const u32 vector : {self + 364u, self + 352u}) {
        (void)destroy_listbox_vector_holders(game, word(game, vector), word(game, vector + 4u), frame.at(1u));
        if (const u32 data = word(game, vector); data != 0u)
            (void)free_memory(game, data);
    }
    (void)gt_core_holder_destroy(game, self + 340u);
    release_string(game, self->style.f60);
    (void)mScrollRange_destroy_2(game, pointer_cast<mScrollRange>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x089D3D5Cu, mListBox_load_step_min, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 300u);
}

// mListBox_load_keep_scroll_point(this, visitor): a byte property into bit 3 of +0x14C.
GT_FUNCTION(0x089D4068u, mListBox_load_keep_scroll_point, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->style.f5C;
    self->style.f5C = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

GT_FUNCTION(0x089D4124u, mListBox_load_ring, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->style.f5C;
    self->style.f5C = (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

GT_FUNCTION(0x089D429Cu, mListBox_load_focus_active, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->style.f5C;
    self->style.f5C = (flags & ~(1u << 0u)) | ((value & 1u) << 0u);
}

GT_FUNCTION(0x089D4358u, mListBox_load_step_max, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 304u);
}

GT_FUNCTION(0x089D45A8u, mListBox_load_interpolate_ratio, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089D4648u, mListBox_load_h_magnify, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

// Property visitors (visit_property / read_property): mListBox_load_v_magnify (+0x13C) and func_08995A78 (+0x128) hand a float
// field to the visitor; mRootWindow_load_take_lower_memory / mRootWindow_load_navigate_insensitive read a byte into bit 1 / bit 6 of +0x138; MTextSetting_load_aligned a byte
// into +0x38; mWidget_load_cursor_angle a float into +0xDC.
GT_FUNCTION(0x089D46E8u, mListBox_load_v_magnify, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 316u);
}

// mListBox_load_scroll_point(this, visitor): the float property +0x140.
GT_FUNCTION(0x089D4788u, mListBox_load_scroll_point, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 320u);
}

// mListBox_load_x_alignment(this, visitor): the float property +0x144.
GT_FUNCTION(0x089D4828u, mListBox_load_x_alignment, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

// mListBox_load_y_alignment(this, visitor): the float property +0x148.
GT_FUNCTION(0x089D48C8u, mListBox_load_y_alignment, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

GT_FUNCTION(0x089D4A20u, mListBox_load_h_justify, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089D4AC0u, mListBox_load_v_justify, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

GT_FUNCTION(0x089D4B60u, mListBox_load_list_justify, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089D4C00u, mListBox_load_item_justify, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

// Settings of a member (member_setting): mKeyEvent_keysym (mKeyEvent_holder_from's +0x28, mode 0 get / 1 set),
// mScaleBar_display_min (the options' float +0x12C, mScaleBar_holder_from, mode 0 / 1), mToolTipFace_action_type (mToolTipFace_holder_from's
// +0x1EC: get for mode <= 0, else set).
GT_FUNCTION(0x089D6190u, mKeyEvent_keysym, Void, (Game &game, u32 out, u32 context, u32 mode, u32 holder)) {
    if (mode > 1u) return;
    member_setting(game, out, context, mode, holder, mode == 0u, 0x089D5DF4u, text_08CA6E2C, text_08CA6DE0, 40u, false);
}

GT_FUNCTION(0x089D7BE0u, register_listed_names_3, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08C04484u);
}

GT_FUNCTION(0x089D7DB8u, MInterpolatorSection_load_tension, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x18u);
}

// Property visitors (descriptor vtable, field): MInterpolatorSection_load_interpolation_period (0x08CCD9F0, +0x14), mInterpolator_load_attribute_name
// (0x08CCD9D8, +0x78), mWidget_load_actor_list (0x08CCD9A8, +0x84), mInterpolator_load_loop_count (0x08CCD978, +0x80),
// visit_mode_property (0x08CCD9C0, +0x1E9).
GT_FUNCTION(0x089D7E58u, MInterpolatorSection_load_interpolation_period, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x14u);
}

GT_FUNCTION(0x089D7EF8u, MInterpolatorSection_load_end_duration, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x10u);
}

GT_FUNCTION(0x089D7F98u, MInterpolatorSection_load_start_duration, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0xCu);
}

GT_FUNCTION(0x089D8038u, visit_float_property_2, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 28u);
}

GT_FUNCTION(0x089D9670u, mInterpolator_load_start_delay, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 132u);
}

GT_FUNCTION(0x089D9710u, mInterpolator_load_attribute_name, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 0x78u);
}

GT_FUNCTION(0x089D97B0u, mInterpolator_load_reverse, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 140u);
}

GT_FUNCTION(0x089D9944u, mInterpolator_load_loop_count, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 0x80u);
}

GT_FUNCTION(0x089D99E4u, mInterpolator_load_end_delay, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 136u);
}

GT_FUNCTION(0x089DAD9Cu, set_vertex, Void, (Game &game, Ptr<mImageShape> object, u32 index, float first, float second)) {
    const Ptr<Object_089DAD9C_point> point = point_data(game, object, 7u, 0xECu) + (index << 3);
    point->second_coord = std::bit_cast<u32>(second);
    point->first_coord = std::bit_cast<u32>(first);
}

// writes two consecutive pairs of floats, at `index` and `index + 1`
GT_FUNCTION(0x089DAF14u, set_vertex_pair, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first_at_0, float first_at_4, float second_at_0, float second_at_4)) {
    const Ptr<Object_089DAF14_first> first = point_data(game, self, 7u, 0xECu) + (index << 3);
    first->second_coord = std::bit_cast<u32>(first_at_4);
    first->first_coord = std::bit_cast<u32>(first_at_0);
    const Ptr<Object_089DAF14_second> second = point_data(game, self, 7u, 0xECu) + ((index + 1u) << 3);
    second->second_coord = std::bit_cast<u32>(second_at_4);
    second->first_coord = std::bit_cast<u32>(second_at_0);
}

// writes the two floats as the point at `index`, second one first
GT_FUNCTION(0x089DAF74u, set_texcoord, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first, float second)) {
    const Ptr<Object_089DAF74_point> point = point_data(game, self, 8u, 0x104u) + (index << 3);
    point->second_coord = std::bit_cast<u32>(second);
    point->first_coord = std::bit_cast<u32>(first);
}

// set_texcoord_rect(this, i, x, y, w, h): points i and i + 1 of the +0x104 vector = (x + 0, y + 0) and
// (x + w, y + h) — a rectangle's corners (the + 0.0f is the original's, kept for -0.0).
GT_FUNCTION(0x089DB078u, set_texcoord_rect, Void, (Game &game, Ptr<mImageShape> self, u32 index, float x, float y, float w, float h)) {
    const Ptr<Object_089DB078_first> first = point_data(game, self, 8u, 0x104u) + (index << 3);
    first->y = std::bit_cast<u32>(y + 0.0f);
    first->x = std::bit_cast<u32>(x + 0.0f);
    const float right = x + w;
    const float bottom = y + h;
    const Ptr<Object_089DB078_second> second = point_data(game, self, 8u, 0x104u) + ((index + 1u) << 3);
    second->bottom = std::bit_cast<u32>(bottom);
    second->right = std::bit_cast<u32>(right);
}

// writes two consecutive pairs of floats, at `index` and `index + 1`
GT_FUNCTION(0x089DB0ECu, set_texcoord_pair, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first_at_0, float first_at_4, float second_at_0, float second_at_4)) {
    const Ptr<Object_089DB0EC_first> first = point_data(game, self, 8u, 0x104u) + (index << 3);
    first->f4 = std::bit_cast<u32>(first_at_4);
    first->first_coord = std::bit_cast<u32>(first_at_0);
    const Ptr<Object_089DB0EC_second> second = point_data(game, self, 8u, 0x104u) + ((index + 1u) << 3);
    second->second_coord = std::bit_cast<u32>(second_at_4);
    second->f0 = std::bit_cast<u32>(second_at_0);
}

// set_vertex_color(self, index, const vec4 *value): item `index` of the vec4 vector at +0x11C (doubled by bit 9 of
// the word at +0x140) = value.
GT_FUNCTION(0x089DB204u, set_vertex_color, Void, (Game &game, Ptr<mImageShape> self, u32 index, u32 value)) {
    const u32 item = point_data(game, self, 9u, 0x11Cu) + (index << 4);
    Vector4_assign(game, item, value);
}

GT_FUNCTION(0x089DF118u, mImageShape_load_shadow_color, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 368u);
}

// mImageShape_load_base_color(this, visitor): the colour property +0x150.
GT_FUNCTION(0x089DF1B8u, mImageShape_load_base_color, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 336u);
}

GT_FUNCTION(0x089DF258u, visit_outline_color_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 400u);
}

GT_FUNCTION(0x089DF2F8u, mImageShape_load_shadow_dx, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 432u);
}

GT_FUNCTION(0x089DF398u, mImageShape_load_has_shadow, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 320u);
    put(game, self + 320u, (flags & ~(1u << 4u)) | ((value & 1u) << 4u));
}

GT_FUNCTION(0x089DF888u, mImageShape_load_shadow_dy, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 436u);
}

// mImageFace_destroy_and_free(this): destroy_panel_e24, deleting.
GT_FUNCTION(0x089E2660u, mImageFace_destroy_and_free, Void, (Game &game, Ptr<mImageFace> self)) {
    self->method_table = pointer_cast<Object_08966878_0>(methods_of_mImageFace);
    self->secondary_method_table = methods_08CBC71C;
    GT_FRAME(0x20u);
    for (const u32 member : {544u, 540u, 536u, 532u, 528u, 524u}) (void)gt_core_holder_destroy(game, self + member);
    for (const u32 member : {428u, 424u, 420u}) release_string(game, word(game, self + member));
    mColorFace_destroy_2(game, pointer_cast<Object_089E1F4C>(self));
    if (true) free_memory(game, self);
}

GT_FUNCTION(0x089E4270u, mImageFace_load_from_disk, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

GT_FUNCTION(0x089E432Cu, mImageFace_load_block, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

// mImageFace_load_cache(this, visitor): a byte property into bit 1 of +0x1B0.
GT_FUNCTION(0x089E43E8u, mImageFace_load_cache, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

// mImageFace_load_tex_blur_x(this, visitor): a float property into +0x1E0.
GT_FUNCTION(0x089E460Cu, mImageFace_load_tex_blur_x, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    self->tex_blur_x = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x089E47B4u, mImageFace_load_tex_env_color, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 0x1C0u);
}

// mImageFace_load_texcoord(this, visitor): a float-list property (descriptor vtable 0x08CCF778) whose first eight values
// become the two boxes +0x1E8..+0x204; then update_boxes_match_flag and the list is destroyed.
GT_FUNCTION(0x089E49C4u, mImageFace_load_texcoord, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kPropertyBase = methods_08CCD990;
    GT_FRAME(0x30u);
    const u32 list = frame.at(4u);
    const u32 descriptor = frame.at(16u);
    put(game, descriptor + 4u, kEmptyString);
    put(game, descriptor + 8u, 0xFFFFFFFFu);
    put(game, descriptor + 12u, list);
    put(game, descriptor, methods_08CCF778);
    for (const u32 at : {0u, 4u, 8u}) put(game, list + at, 0u);
    call_pointer(game, visitor->method_table->read_method, {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 4u));
    const u32 values = word(game, list);
    for (u32 k = 0u; k < 32u; k += 4u) put(game, self + 488u + k, word(game, values + k));
    (void)update_boxes_match_flag(game, self);
    (void)func_08BF0BF0(game, word(game, list), word(game, list + 4u));
    if (word(game, list) != 0u) (void)gt_libc_free(game, word(game, list));
}

// mIconBox_destroy_and_free(this): deleting destructor — vtables 0x08CC93B0 / 0x08CC9608 (+0x38), the name +0x1E0, the
// holders +0x190..+0x184, the two vectors +0x168 / +0x174 (destroy_listbox_vector_holders, freed), the holder +0x15C, base
// destroy_iconbox_base, 496 bytes.
GT_FUNCTION(0x089E69F4u, mIconBox_destroy_and_free, Void, (Game &game, Ptr<mIconBox> self)) {
    self->method_table = methods_of_mIconBox;
    self->secondary_method_table = methods_08CC9608;
    GT_FRAME(0x20u);
    release_string(game, self->text);
    for (const u32 at : {400u, 396u, 392u, 388u}) (void)gt_core_holder_destroy(game, self + at);
    for (u32 vector = self + 384u; vector != self + 360u;) {
        vector -= 12u;
        (void)destroy_listbox_vector_holders(game, Ptr<Object_089E67FC_cursor>(vector)->f0, Ptr<Object_089E67FC_cursor>(vector)->f4, frame.at(0u));
        const u32 begin = Ptr<Object_089E67FC_cursor>(vector)->f0;
        if (begin != 0u)
            (void)free_memory(game, begin);
    }
    (void)gt_core_holder_destroy(game, address_of(self->holder));
    (void)destroy_iconbox_base(game, self);
    free_memory(game, self);
}

GT_FUNCTION(0x089EBED8u, mIconBox_load_step_min, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 300u);
}

GT_FUNCTION(0x089EC278u, mIconBox_load_step_max, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 304u);
}

GT_FUNCTION(0x089EC318u, mIconBox_load_y_alignment, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 332u);
}

GT_FUNCTION(0x089EC3B8u, mIconBox_load_interpolate_ratio, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089EC458u, mIconBox_load_h_magnify, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

GT_FUNCTION(0x089EC4F8u, mIconBox_load_v_magnify, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 316u);
}

GT_FUNCTION(0x089EC598u, mIconBox_load_x_scroll_point, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 320u);
}

GT_FUNCTION(0x089EC638u, mIconBox_load_y_scroll_point, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089EC6D8u, mIconBox_load_x_alignment, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

// push_back_character(this, c): appends c to the vector at +0x14 (insert_word_before_position grows it); a newline (10)
// first takes one off +0xC.
GT_FUNCTION(0x089EC958u, push_back_character, Void, (Game &game, Ptr<Object_08970758_1> self, u32 character)) {
    if (character == 10u) self->line_number -= 1u;
    push_word(game, self, character, 0x14u, 0x08C0A8A0u);
}

// read_next_character(reader) -> the next character: one pushed back (the vector at +0x14) first, else from the
// source +0x10 (read_byte_2), CR LF and a lone CR read as LF (the character after a lone CR pushed back);
// LF counts a line (+0xC).
GT_FUNCTION(0x089EC9C8u, read_next_character, Word, (Game &game, Ptr<Object_08970758_1> self)) {
    const Ptr<Object_08C0A8A0> pushed = address_of(self->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0A8A0_2, local_0, 0u);
    u32 c;
    if (const Ptr<Object_08C0A860_1> end = pushed->end; (static_cast<s32>(end - pushed->start) >> 2) != 0) {
        c = word(game, end - 4u);
        pushed->end = end - 4u;
        local_0.character = c;
    } else {
        const auto next = [&] {
            const Ptr<Object_08A71A68> source = word(game, self + 16u);
            null_check(game, source, text_08CA7CD0);
            const u32 read = read_byte_2(game, source);
            local_0.character = read;
            return read;
        };
        c = next();
        if (c == 13u) {
            if (const u32 after = next(); after != 10u) {
                if (Ptr<Object_08C0A860_1> tail = pushed->end; tail == pushed->capacity) {
                    (void)insert_word_before_position(game, pushed, tail, &local_0);
                } else {
                    if (tail != 0u) {
                        tail->f0 = after;
                        tail = pushed->end;
                    }
                    pushed->end = tail + 4u;
                }
            }
            c = 10u;
            local_0.character = c;
        }
    }
    if (c == 10u) self->line_number += 1u;
    return c;
}

// destroy_text_reader(this): destructor of a text reader — vtable 0x08CCFA30, call_held_object_callback_before_release, the pushed-back
// vector +0x14 (func_08C0A850, storage freed), local +0x10, strings +0x8 / +0x4.
GT_FUNCTION(0x089ECC78u, destroy_text_reader, Void, (Game &game, Ptr<Object_089EC798> self)) {
    self->method_table = methods_08CCFA30;
    GT_FRAME(0x20u);
    (void)call_held_object_callback_before_release(game, self);
    (void)func_08C0A850(game, self->f14, self->f18);
    if (const u32 data = self->f14; data != 0u)
        (void)free_memory(game, data);
    (void)gt_core_holder_destroy(game, address_of(self->holder));
    release_string(game, self->string_data);
    release_string_v0(game, self->text);  // v0 ends as this last release leaves it
}

// set_function_and_arguments(_, _, n, const value *args): for positive n, the call object mFunctionEvent_holder_from gives receives the
// first argument (assign_held_object), its count (resize_holder_list(n - 1)) and the rest (func_089F107C(i, &arg)).
GT_FUNCTION(0x089F15E4u, set_function_and_arguments, Void, (Game &game, u32, u32 source, u32 value, u32 args)) {
    const auto n = static_cast<s32>(value);
    if (n <= 0) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089F1060_1, local_4, 4u);
    (void)mFunctionEvent_holder_from(game, address_of(local_0), source);
    (void)Holder_copy_3(game, address_of(local_4), args);
    auto target = [&]() {
        const u32 object = local_0;
        null_check(game, object, text_08CA8058);
        return object;
    };
    (void)assign_held_object(game, target(), &local_4);
    (void)resize_holder_list(game, target(), static_cast<u32>(n - 1));
    args += 4u;
    for (s32 i = 1; i < n; ++i, args += 4u) (void)func_089F107C(game, target(), static_cast<u32>(i - 1), args);
    (void)gt_core_holder_destroy(game, &local_4.held_object);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089F39D0u, mFrameImageFace_load_frame_width, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 620u);
}

// Property visitors (descriptor vtable, field): visit_float_property_3 (0x08CCD9F0, +0x270), MInterpolatorSection_load_tension
// (0x08CCD9F0, +0x18), MInterpolatorSection_load_start_duration (0x08CCD9F0, +0xC), MInterpolatorSection_load_end_duration (0x08CCD9F0, +0x10),
// mWidget_load_tooltip_key (0x08CCD9D8, +0xCC).
GT_FUNCTION(0x089F4830u, visit_float_property_3, Void, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x270u);
}

GT_FUNCTION(0x089F70B8u, func_089F70B8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 153u);
}

GT_FUNCTION(0x089F7158u, mFadeActor_load_out, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 152u);
}

GT_FUNCTION(0x089F71F8u, mFadeActor_load_destOver, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 148u);
}

GT_FUNCTION(0x089F75E0u, mFadeActor_load_destination, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 132u);
}

GT_FUNCTION(0x089F7680u, mFadeActor_load_velocity, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 136u);
}

GT_FUNCTION(0x089F7720u, mFadeActor_load_slope, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 140u);
}

GT_FUNCTION(0x089F77C0u, mFadeActor_load_srcOver, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 144u);
}

// Deleting destructors of display nodes (184 bytes): mFaceColorInterpolator_destroy_and_free (64-byte elements, destroy_face_color_interpolator_elements).
GT_FUNCTION(0x089F85E0u, mFaceColorInterpolator_destroy_and_free, Void, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    delete_node_with_vector(game, self, methods_of_mFaceColorInterpolator, methods_08CC7E24, 0x08BE5B74u, 6u, false);
}

GT_FUNCTION(0x089F9194u, func_089F9194, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFCB0, 32u);
}

GT_FUNCTION(0x089F93DCu, func_089F93DC, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFCB0, 48u);
}

GT_FUNCTION(0x089F947Cu, func_089F947C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFCC8, 168u);
}

// insert_by_descending_rank(list, holder): inserts the held item (insert_new_node_before) before the first node not ranked
// above it — nodes ordered by +0x18 (signed) then +0x14 (unsigned) of their item (+0x8), descending.
GT_FUNCTION(0x089FD5ACu, insert_by_descending_rank, Void, (Game &game, Ptr<Object_089FD5AC> list, Ptr<u32> holder)) {
    Ptr<Object_08BEDE24_1> node = list->head;
    {
        GT_FRAME(0x20u);
        const auto item_of = [&] {
            const Ptr<Object_0897783C_object> item = *holder;
            null_check(game, item, text_08CA879C);
            return item;
        };
        const auto other_of = [&](Ptr<Object_08BEDE24_1> at) {
            const Ptr<Object_089FD6E0_1> other = at->element_holder;
            null_check(game, other, text_08CA879C);
            return other;
        };
        while (node != list) {
            Ptr<Object_089FD5AC_item> item = pointer_cast<Object_089FD5AC_item>(item_of());
            Ptr<Object_089FD5AC_other> other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (static_cast<s32>(item->f18) < static_cast<s32>(other->f18)) {
                node = node->next;
                continue;
            }
            item = pointer_cast<Object_089FD5AC_item>(item_of());
            other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (static_cast<s32>(other->f18) < static_cast<s32>(item->f18)) break;
            item = pointer_cast<Object_089FD5AC_item>(item_of());
            other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (!(item->f14 < other->f14)) break;
            node = node->next;
        }
    }
    insert_new_node_before(game, list, pointer_cast<Object_089613A8>(node), holder);
}

GT_FUNCTION(0x089FECBCu, func_089FECBC, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 296u);
}

GT_FUNCTION(0x089FED5Cu, mDBox_load_homogeneous, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 292u);
}

GT_FUNCTION(0x08A00274u, mCompositeActor_load_children, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 120u);
}

GT_FUNCTION(0x08A00314u, mCompositeActor_load_loop_count, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFDC0, 148u);
}

// mComposite_destroy_and_free(this): deleting destructor — vtables 0x08CB9A00 / 0x08CB9C58, the values +0x10C / +0x108,
// the string +0x104, Class_08CCEF10_destroy(this + 0xE8), mWidget_destroy_2(this), then 288 bytes freed.
GT_FUNCTION(0x08A0284Cu, mComposite_destroy_and_free, Void, (Game &game, Ptr<mComposite> self)) {
    self->method_table = methods_of_mComposite;
    self->secondary_method_table = methods_08CB9C58;
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, self + 0x10Cu);
    (void)gt_core_holder_destroy(game, address_of(self->lookup_table));
    release_string(game, self->mask_path);
    (void)Class_08CCEF10_destroy(game, address_of(self->fE8));
    (void)mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    free_memory(game, self);
}

// mComposite_destroy_2(this): destructor — two vtables, the values +0x10C / +0x108, the string +0x104,
// Class_08CCEF10_destroy(this + 0xE8), then mWidget_destroy_2(this).
GT_FUNCTION(0x08A0298Cu, mComposite_destroy_2, Word, (Game &game, Ptr<mComposite> self)) {
    self->method_table = methods_of_mComposite;
    self->secondary_method_table = methods_08CB9C58;
    {
        GT_FRAME(0x20u);
        (void)gt_core_holder_destroy(game, self + 0x10Cu);
        (void)gt_core_holder_destroy(game, address_of(self->lookup_table));
    }
    release_string(game, self->mask_path);
    GT_FRAME(0x20u);
    (void)Class_08CCEF10_destroy(game, address_of(self->fE8));
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// func_08A02C2C(this): func_0896BF44(this), then the names of func_08C0F5BC's list.
GT_FUNCTION(0x08A02C2Cu, func_08A02C2C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08C0F5BCu);
}

// mComposite_load_clip: a byte property into bit 0 of +0x110 (set when nonzero).
GT_FUNCTION(0x08A03294u, mComposite_load_clip, Void, (Game &game, Ptr<Object_08A03294> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->flags = (self->flags & ~1u) | (value != 0u ? 1u : 0u);
}

GT_FUNCTION(0x08A06A7Cu, func_08A06A7C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 32u);
}

GT_FUNCTION(0x08A06CD4u, func_08A06CD4, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 64u);
}

GT_FUNCTION(0x08A06D74u, func_08A06D74, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFFA8, 168u);
}

// Panel destructors (destroy_panel): mColorFace_destroy_and_free (deleting), mColorFace_destroy_2.
GT_FUNCTION(0x08A08934u, mColorFace_destroy_and_free, Void, (Game &game, Ptr<Object_089E1F4C> self)) {
    destroy_panel_void(game, self, true);
}

// Constructor tails (register_names): register_names_from_push_node_list (base func_0896BF44, names from push_node_on_list_3),
// register_listed_names_3 (base func_0897D578, names from push_static_table_node).
GT_FUNCTION(0x08A093ECu, register_names_from_push_node_list, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08C12020u);
}

// mColorFace_load_MColorFace_shadow_dy(this, visitor): the float property +0x154 (visit_property).
GT_FUNCTION(0x08A0A1B8u, mColorFace_load_MColorFace_shadow_dy, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 340u);
}

// mColorFace_load_MColorFace_shadow_dx(this, visitor): the float property +0x150.
GT_FUNCTION(0x08A0A258u, mColorFace_load_MColorFace_shadow_dx, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 336u);
}

GT_FUNCTION(0x08A0A2F8u, mColorFace_load_MColorFace_glow_width, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 288u);
}

// mColorFace_load_MColorFace_umbra_color(this, visitor): the property +0x160 (descriptor vtable 0x08CCE190), then update_both_values_one_flag(this).
GT_FUNCTION(0x08A0A438u, mColorFace_load_MColorFace_umbra_color, Void, (Game &game, Ptr<Object_08A0761C> self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCE190, 352u);
    GT_FRAME(0x30u);
    update_both_values_one_flag(game, self);
}

GT_FUNCTION(0x08A0A654u, mColorFace_load_x_divide, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 232u);
}

// Property reads handed on: a byte to set_color_grid_enabled (mColorFace_load_is_divide_color) and mWidget_set_pack_allocate_y (mWidget_load_pack_allocate_y), an
// int to set_x_2 (mBox_load_inner_pad_left); a byte into bit 2 of +0x1B0 (mImageFace_load_block) and bit 0 of +0x138
// (mRootWindow_load_preload).
GT_FUNCTION(0x08A0A6F4u, mColorFace_load_is_divide_color, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_color_grid_enabled(game, self, value);
}

GT_FUNCTION(0x08A0A86Cu, mColorFace_load_y_divide, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 244u);
}

// Property visitors (descriptor vtable, field): mColorFace_load_color_divide (0x08CD0068, +0x100), mScrollArea_load_h_spacing
// (0x08CCE498, +0x128), mWidget_load_center (0x08CCDA08, +0xA4) and the float ones mIconBox_load_v_magnify (+0x13C),
// mIconBox_load_h_magnify (+0x138), mIconBox_load_x_alignment (+0x148), mIconBox_load_y_alignment (+0x14C), mImageShape_load_shadow_dy (+0x1B4),
// mImageShape_load_shadow_dx (+0x1B0), mListBox_load_interpolate_ratio (+0x134).
GT_FUNCTION(0x08A0A90Cu, mColorFace_load_color_divide, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CD0068, 256u);
}

GT_FUNCTION(0x08A0A9ACu, mColorFace_load_color, Void, (Game &game, Ptr<mColorFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCFCB0, 0x10Cu);
    GT_FRAME(0x30u);
    update_all_levels_full_flag(game, self);
}

GT_FUNCTION(0x08A0ACD0u, mColorFace_load_MColorFace_penumbra_width, Void, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 344u);
}

// register_singleton_instance_names(this): func_08A02C2C(this), then the names of func_08C14714's list (register_names).
GT_FUNCTION(0x08A0DF1Cu, register_singleton_instance_names, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A02C2Cu, 0x08C14714u);
}

// mBox_load_inner_pad_bottom(this, visitor): an int property handed to set_height_2.
GT_FUNCTION(0x08A0E564u, mBox_load_inner_pad_bottom, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_height_2(game, self, value);
}

GT_FUNCTION(0x08A0E61Cu, mBox_load_inner_pad_top, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_width_2(game, self, value);
}

// Property readers: mBox_load_inner_pad_right (int, set_y_2), mWidget_load_pack_allocate_w (byte, mWidget_set_pack_allocate_w), mImageFace_load_from_disk
// (byte into +0x1B0 bit 3); mInterpolator_load_reverse visits a byte at +0x8C.
GT_FUNCTION(0x08A0E6D4u, mBox_load_inner_pad_right, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_y_2(game, self, value);
}

GT_FUNCTION(0x08A0E78Cu, mBox_load_inner_pad_left, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (mWidget_load_packable).
    set_x_2(game, self, value);
}

// register_two_name_lists(this): func_089BCCDC(this), then the names of func_08C1482C's list (register_names).
GT_FUNCTION(0x08A10020u, register_two_name_lists, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089BCCDCu, 0x08C1482Cu);
}

GT_FUNCTION(0x08A109ECu, mActor_set_flag_bit_19, Void, (Game &game, Ptr<Object_089B5008> self)) {
    update_flags(game, self, true);
}

// Flag updates: mActor_clear_flag_bit_19 (clears bit 19), mActor_set_flag_bit_19 (sets it).
GT_FUNCTION(0x08A10A3Cu, mActor_clear_flag_bit_19, Void, (Game &game, Ptr<Object_089B5008> self)) {
    update_flags(game, self, false);
}

GT_FUNCTION(0x08A10E90u, mActor_load_initial_pause, Void, (Game &game, Ptr<mActor> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 17u)) | ((value & 1u) << 17u);
}

GT_FUNCTION(0x08A11008u, mActor_load_initial_playing, Void, (Game &game, Ptr<mActor> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->flags;
    self->flags = (flags & ~(1u << 16u)) | ((value & 1u) << 16u);
}

// Class_08CD03E0_bind_texture_and_apply_flags(this, x): when the virtual +0x20 gives r: render::use_texture(r's +0x18), then x's two flags
// (as mRenderContextPSP_reset_virtual_texture_and_flags).
GT_FUNCTION(0x08A125D0u, Class_08CD03E0_bind_texture_and_apply_flags, Void, (Game &game, Ptr<Object_08A1256C> self, Ptr<Object_08809BB0_1> x)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A125D0_answer> answer = call_pointer(game, self->method_table->f20, {self, x}).v0;
        if (answer == 0u) return;
        (void)render::use_texture(game, answer->texture);
    }
    apply_two_flags(game, x);
}

// get_content_rectangle(float out[4], node): the node's content rect inside its size (get_rectangle_by_mode): its margins
// (get_rectangle: left, right, top, bottom) scaled down to fit when they exceed the size, as left, top,
// width - right, height - bottom.
GT_FUNCTION(0x08A16EB8u, get_content_rectangle, Void, (Game &game, Ptr<Vector4> out, Ptr<Object_08966DA4> node)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    (void)get_rectangle(game, node, frame.at(8u), frame.at(12u), frame.at(16u), frame.at(20u));
    (void)get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, frame.at(0u), &local_4);
    const auto fit = [&](u32 first, u32 second, float size) {
        const u32 a = word(game, frame.at(first));
        const u32 b = word(game, frame.at(second));
        const float total = static_cast<float>(static_cast<s32>(a + b));
        if (!(0.0f < total) || !(size < total)) return std::pair{a, b};
        const float scale = size / total;
        const auto b_fit = static_cast<u32>(trunc_word(hot::psp_mul(scale, static_cast<float>(static_cast<s32>(b)))));
        const auto a_fit = static_cast<u32>(trunc_word(hot::psp_mul(scale, static_cast<float>(static_cast<s32>(a)))));
        put(game, frame.at(second), b_fit);
        put(game, frame.at(first), a_fit);
        return std::pair{a_fit, b_fit};
    };
    const float width = float_at(game, frame.at(0u));
    const auto [left, right] = fit(8u, 12u, width);
    const float height = local_4;
    const auto [top, bottom] = fit(16u, 20u, height);
    const auto as_float = [](u32 value) { return static_cast<float>(static_cast<s32>(value)); };
    out->x = as_float(left);
    out->w = height - as_float(bottom);
    out->y = width - as_float(right);
    out->z = as_float(top);
      // the last integer the original keeps in v0
}

// Class_08CD0658_destroy(this): destructor — vtable 0x08CD0658, the holder +0x24, the name +0x4, then base
// func_0897D548.
GT_FUNCTION(0x08A19DD4u, Class_08CD0658_destroy, Void, (Game &game, Ptr<Object_08A19688> self)) {
    self->method_table = methods_08CD0658;
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, address_of(self->core_holder));
    release_string(game, self->string);
    func_0897D548(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A1A0ACu, MMovieSetting_load_repeat, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 22u);
}

GT_FUNCTION(0x08A1A14Cu, MMovieSetting_load_audio, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 21u);
}

GT_FUNCTION(0x08A1A1ECu, MMovieSetting_load_interlace, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 20u);
}

GT_FUNCTION(0x08A1A340u, MMovieSetting_load_pixel_height, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 12u);
}

GT_FUNCTION(0x08A1A3E0u, MMovieSetting_load_pixel_width, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 8u);
}

GT_FUNCTION(0x08A1A480u, visit_void_property, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 28u);
}

GT_FUNCTION(0x08A1A520u, MMovieSetting_load_movie_name, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 4u);
}

GT_FUNCTION(0x08A1A5C0u, MMovieSetting_load_ac3, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 23u);
}

GT_FUNCTION(0x08A1A660u, MMovieSetting_load_audio_level, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 24u);
}

GT_FUNCTION(0x08A1B6B0u, mVoucher_destroy_and_free, Void, (Game &game, Ptr<mVoucher> self)) {
    destructor_with_pair_void(game, self, methods_of_mVoucher, 0u, 20u, 0x08A780B0u, 28u);
}

// MUnit_GetPowerForDisplay(this, n, x): with n > 0: the float virtual +0x54 of the object *x goes to UnitSystem_get_power_for_display(0x08D6950C, .); that + 0.5 truncated
// to an int goes to adhoc_new_integer_object(&local, .), the local assigned to this and released.
GT_FUNCTION(0x08A25B9Cu, MUnit_GetPowerForDisplay, Void, (Game &game, u32 self, u32 count, Ptr<Object_08A25B9C_2> x)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    const Ptr<Object_08A25B9C_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float value = call_pointer(game, object->method_table->f54, {object}).f0;
    const float scaled = UnitSystem_get_power_for_display(game, pointer_cast<Object_08B48C30>(&g_unit_system), value) + 0.5f;
    (void)adhoc_new_integer_object(game, frame.at(0u), static_cast<u32>(trunc_word(scaled)));
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// get_shared_instance(holder *out): the shared 40-byte mSound_construct object at 0x08D7715C (registered as
// 0x08C1B2BC).
GT_FUNCTION(0x08A36C3Cu, get_shared_instance, Void, (Game &game, u32 out)) {
    shared_singleton(game, out, table_shared_instance_singleton, 40u, 0x08A35594u, text_08CACEFC, 0x08C1B2BCu);
}

// mDomNode_get_item(holder *out, this, holder) -> out: the entry of this's map +0x14 named by the held object's
// text (virtual +0xC; find_mdom_node_item_by_text), else the null default func_08A40C34 makes.
GT_FUNCTION(0x08A418CCu, mDomNode_get_item, Word, (Game &game, Ptr<mDomNode> out, Ptr<mDomNode> self, Ptr<Object_08A418CC_2> holder)) {
    constexpr u32 kNullValue = &g_empty_holder;
    const Ptr<Object_08A418CC_object> object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fC, {address_of(local_8), object});
    const Ptr<Object_08C00B08_result> it = find_mdom_node_item_by_text(game, address_of(self->item_map), address_of(local_8));
    release_string(game, local_8);
    if (it != self + 24u) {
        (void)Holder_copy_3(game, out, address_of(it->f14));
    } else {
        (void)func_08A40C34(game, &local_4, kNullValue);
        (void)Holder_copy_3(game, out, &local_4);
        (void)gt_core_holder_destroy(game, &local_4);
    }
    return out;
}

// build_attribute_map(holder *out, const map *m) -> out: hMap_new_object(out, m), then each entry of m (+0x30 tree,
// first +0x38) is set on the result (its virtual +0xA0) as the key value (StringObject_make of +0x10) and the
// value of the entry object's name (+0x44 of +0x14).
GT_FUNCTION(0x08A419E0u, build_attribute_map, Void, (Game &game, Ptr<Object_08A419E0> out, Ptr<mDomNode> source)) {
    const u32 end = source + 48u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)hMap_new_object(game, pointer_cast<u32>(out));
    for (Ptr<Object_08A419E0_node> node = word(game, source + 56u); node != end; node = tree_increment(game, pointer_cast<Object_08B5F100>(node))) {
        const Ptr<Object_08A419E0_result> result = out->f0;
        if (result == 0u) (void)gt_core_null_object_check(game);
        const u32 set = result->f0->fA0;
        (void)StringObject_make(game, &local_C, address_of(node->name));
        const Ptr<Object_08A419E0_entry> entry = node->f14;
        if (entry == 0u) (void)gt_core_null_object_check(game);
        (void)String_copy(game, pointer_cast<Object_08B88F44>(&local_4), address_of(entry->f44));
        (void)StringObject_make(game, &local_8, &local_4);
        (void)call_address(game, set, {result, address_of(local_C), address_of(local_8)});
        (void)gt_core_holder_destroy(game, &local_8);
        release_string(game, local_4);
        (void)gt_core_holder_destroy(game, &local_C);
    }
}

// MDomNode_getAttribute(holder *out, a, n, holder): for n > 0, the entry of the table mDomNode_holder_from gives named by the
// held object's string (virtual +0xC, get_attribute); out = StringObject_make of a copy of its name (+0x44), or,
// without one and n >= 2, the second argument.
GT_FUNCTION(0x08A41CB0u, MDomNode_getAttribute, Void, (Game &game, u32 out, u32 source, u32 value, Ptr<Object_08A41CB0_3> holder)) {
    const auto n = static_cast<s32>(value);
    if (n <= 0) return;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, table, 0x10u);
    GT_LOCAL(u32, key, 0xCu);
    GT_LOCAL(u32, entry, 0x14u);
    (void)mDomNode_holder_from(game, &table, source);
    const Ptr<Object_08A40FB0_1> object = table;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 held = holder->held_value;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)call_slot(game, held, 12u, {address_of(key), held});
    (void)get_attribute(game, address_of(entry), object, address_of(key));
    release_string(game, key);
    (void)gt_core_holder_destroy(game, &table);
    const Ptr<Object_08A41CB0_found> found = entry;
    if (found != 0u) {
        GT_LOCAL(u32, name, 4u);
        GT_LOCAL(u32, made, 8u);
        (void)String_copy(game, pointer_cast<Object_08B88F44>(&name), address_of(found->f44));
        (void)StringObject_make(game, &made, &name);
        if (out != address_of(made)) (void)gt_core_holder_reset(game, out, made);
        (void)gt_core_holder_destroy(game, &made);
        release_string(game, name);
    } else if (!(n < 2) && holder + 4u != out) {
        (void)gt_core_holder_reset(game, out, holder->f4);
    }
    gt_core_holder_destroy(game, &entry);
}

// push_or_erase_by_key(this, const string *key, holder): with a held value, the map +0x14's entry for key
// (find_mdom_node_map_entry) takes it (push_back_value) — a new entry (mDomNodeList_new_object / func_08A40C44, inserted by
// insert_dom_node_string_key) when there is none; without one the key is erased (erase_dom_node_key_entries).
GT_FUNCTION(0x08A42F54u, push_or_erase_by_key, Void, (Game &game, Ptr<mDomNode> self, Ptr<u32> key, Ptr<u32> holder)) {
    const Ptr<Object_0896BF44> map = address_of(self->item_map);
    GT_FRAME(0x50u);
    if (*holder == 0u) {
        erase_dom_node_key_entries(game, map, key);
        return;
    }
    if (const Ptr<Object_08A42F54_it> it = find_mdom_node_map_entry(game, map, key); it != self + 24u) {
        const Ptr<Object_08A413B0> entry = it->f14;
        if (entry == 0u) (void)gt_core_null_object_check(game);
        push_back_value(game, entry, holder);
        return;
    }
    (void)mDomNodeList_new_object(game, frame.at(4u));
    const Ptr<Object_08A413B0> entry = word(game, frame.at(4u));
    if (entry == 0u) (void)gt_core_null_object_check(game);
    (void)push_back_value(game, entry, holder);
    (void)String_copy(game, frame.at(16u), key);
    (void)func_08A40C44(game, frame.at(20u), frame.at(4u));
    const u64 inserted = insert_dom_node_string_key(game, map, frame.at(16u));
    put(game, frame.at(36u), static_cast<u32>(inserted >> 32));
    put(game, frame.at(8u), static_cast<u32>(inserted));
    put(game, frame.at(32u), static_cast<u32>(inserted));
    put8(game, frame.at(12u), u8_at(game, frame.at(36u)));
    (void)gt_core_holder_destroy(game, frame.at(20u));
    release_string(game, word(game, frame.at(16u)));
    gt_core_holder_destroy(game, frame.at(4u));
}

// rename_from_argument(_, a, n, holder): with n == 1, the object stStructure_holder_from gives is renamed (its virtual
// +0x108) to the held object's text (virtual +0xC).
GT_FUNCTION(0x08A53C58u, rename_from_argument, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A53C58_3> holder)) {
    if (count != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)stStructure_holder_from(game, address_of(local_8), source);
    const Ptr<Object_08A53C58_object> object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 rename = object->method_table->f108;
    const Ptr<Object_08A53C58_held> held = holder->held;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)call_pointer(game, held->f0->fC, {address_of(local_4), held});
    (void)call_address(game, rename, {object, address_of(local_4)});
    release_string(game, local_4);
    gt_core_holder_destroy(game, &local_8);
}

// stString_get_value(holder *out, x, y) -> out: the value StringObject_make makes of a string — 0x08C8E9C8 when x has
// no +0x38, else y's +0x1C or its +0x18's +0xC (Holder_copy_3).
GT_FUNCTION(0x08A55690u, stString_get_value, Word, (Game &game, Ptr<stString> out, Ptr<stString> x, Ptr<Object_08A54104_1> y)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    u32 text = &g_st_string_text;
    if (x->value_size != 0u) {
        text = y->f1C;
        if (text == 0u) {
            const Ptr<Object_08A54104_owner> source = y->data_buffer;
            if (source == 0u) (void)gt_core_null_object_check(game);
            text = source->base_address;
        }
    }
    (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text, frame.at(1u));
    (void)StringObject_make(game, &local_8, &local_4);
    (void)Holder_copy_3(game, out, &local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    release_string(game, local_4);
    return out;
}

// stRecord_get_item(holder *out, x, holder) -> out: when x's object (+0x14) takes values (virtual +0x160), x's
// virtual +0x84(out, x, the held object's virtual +0x4C); else x's virtual +0x9C(out, x, holder) when the
// object allows it (virtual +0x164), an empty value otherwise.
GT_FUNCTION(0x08A56BD4u, stRecord_get_item, Word, (Game &game, Ptr<Object_08A54104_1> out, Ptr<Object_08A54104_1> x, Ptr<Object_08A56BD4_2> holder)) {
    GT_FRAME(0x20u);
    const auto object_of = [&] {
        const Ptr<Object_08A56358_result> object = x->object_ref;
        null_check(game, object, text_08CAF798);
        return object;
    };
    Ptr<Object_08A56BD4_object> object = pointer_cast<Object_08A56BD4_object>(object_of());
    if (call_pointer(game, object->f0->f160, {object}).v0 != 0u) {
        const Ptr<Object_08A56BD4_held> held = holder->held_object;
        const u32 apply = x->method_table->f84;
        if (held == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, held->f0->f4C, {held}).v0;
        (void)call_address(game, apply, {out, x, value});
    } else {
        object = pointer_cast<Object_08A56BD4_object>(object_of());
        if (call_pointer(game, object->f0->f164, {object}).v0 != 0u)
            call_pointer(game, x->method_table->f9C, {out, x, holder});
        else
            (void)Holder_make_empty(game, out);
    }
    return out;
}

// stArray_update_crc_with_label(this, handle *out): out = update_crc_msb_first of out with this's label — its object's name
// (+0x38, func_08A7BDB0) followed by +0x3C formatted with 0x08CAFB80 (gt_libc_sprintf).
GT_FUNCTION(0x08A5A924u, stArray_update_crc_with_label, Void, (Game &game, Ptr<stArray> self, Ptr<Object_08A5A924_1> out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_8, 8u);
    const Ptr<stArray> object = self->holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(object)), frame.at(1u));
    (void)gt_libc_sprintf(game, address_of(local_8), text_08CAFB80, u32(self->count));
    (void)String_append_text(game, frame.at(4u), &local_8, gt_libc_strlen(game, address_of(local_8)));
    const Ptr<u8> label = word(game, frame.at(4u));
    out->crc = update_crc_msb_first(game, out->crc, label, word(game, label - 12u));
    release_string(game, word(game, frame.at(4u)));
}

// remove_current_thread_entry(): under the lock get_static_light_mutex() (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): the entry of the current thread (key func_08B2E750()) in the map at 0x08CFF120
// is removed — its object's string released, the object freed (operator_delete), the node freed (unlink_tree_node_and_rebalance -> free_memory(node, 24, 4)) and the count
// +0x14 decremented.
GT_FUNCTION(0x08A5BD90u, remove_current_thread_entry, Void, (Game &game)) {
    constexpr Ptr<Object_08A5BD90_kMap> kMap = pointer_cast<Object_08A5BD90_kMap>(&g_thread_object_map);
    constexpr u32 kEnd = &g_thread_map_end;
    GT_FRAME(0x30u);
    put(game, frame.at(4u), func_08B2E750(game));
    const u32 lock = get_static_light_mutex(game);
    (void)gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B5F174> node = find_current_thread_map_node(game, pointer_cast<Object_08C1ECC0>(kMap), frame.at(4u));
    if (node != kEnd) {
        const Ptr<Object_08A5D460> object = node->entry.key;
        if (object != 0u) {
            release_string(game, object->function);
            (void)operator_delete(game, object);
        }
        const u32 removed = unlink_tree_node_and_rebalance(game, node, kEnd);
        (void)free_memory(game, removed);
        kMap->entry_count -= 1u;
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
}

// Class_08CD2EF8_attach_named_component(this, source): attach_component at +0x8 named by the shared string 0x08CF6FE8.
GT_FUNCTION(0x08A61EDCu, Class_08CD2EF8_attach_named_component, Void, (Game &game, Ptr<Object_08A61EDC> self, Ptr<Object_08A616DC_1> source)) {
    attach_component_void(game, self, source, 8u, table_method_object_symbol, false);
}

GT_FUNCTION(0x08A6217Cu, read_key_from_stream, Void, (Game &game, Ptr<Object_08A6217C> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->key), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

// Class_08CD2908_read_versioned_symbol_vector(this, stream): from version 6 (+0x28) on read_symbol_vector(this + 8, stream); before that a key
// read as a string (read_versioned_string, set_interned_name) wrapped in a one-element vector (make_single_element_vector) and set with
// assign_symbol_vector.
GT_FUNCTION(0x08A622CCu, Class_08CD2908_read_versioned_symbol_vector, Void, (Game &game, Ptr<Object_08A622CC> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A75BDC, local_C, 0xCu);
    if (!(static_cast<s32>(stream->version) < 6)) {
        read_symbol_vector(game, address_of(self->symbol), stream);
        return;
    }
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)make_single_element_vector(game, &local_C, pointer_cast<Object_08A6A23C_1>(&local_4));
    (void)assign_symbol_vector(game, address_of(self->symbol), pointer_cast<Object_08A75D88_1>(&local_C));
    (void)destroy_symbol_vector(game, pointer_cast<u32>(&local_C));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A623B8u, Class_08CD2930_read_key_from_stream, Void, (Game &game, Ptr<Object_08A623B8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

// Key readers (read_string_key): Class_08CD2958_read_key_from_stream, read_key_from_stream, Class_08CD2DE0_read_key_from_stream, Class_08CD2DB8_read_key_from_stream,
// Class_08CD2930_read_key_from_stream, Class_08CD3010_read_key_from_stream.
GT_FUNCTION(0x08A62468u, Class_08CD2958_read_key_from_stream, Void, (Game &game, Ptr<Object_08A62468> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

// Class_08CD29A8_read_key_and_symbols(this, stream): read_string_key, plus read_symbol_vector(this + 0xC, stream) before the string is
// released.
GT_FUNCTION(0x08A62518u, Class_08CD29A8_read_key_and_symbols, Void, (Game &game, Ptr<Object_08A62518> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    (void)Symbol_release(game, &local_4.name);
    read_symbol_vector(game, self + 0xCu, stream);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A626F8u, Class_08CD2DB8_read_key_from_stream, Void, (Game &game, Ptr<Object_08A626F8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A627A8u, Class_08CD2DE0_read_key_from_stream, Void, (Game &game, Ptr<Object_08A627A8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A62858u, Class_08CD3010_read_key_from_stream, Void, (Game &game, Ptr<Object_08A62858> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)read_versioned_string(game, stream, &local_8);
    (void)set_interned_name(game, &local_4, address_of(local_8));
    (void)assign_reference_2(game, address_of(self->symbol), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.name);
    release_string(game, local_8);
}

// Class_08CD2A20_read_key_and_attach_component(this, source): as Class_08CD2BB0_read_key_and_attach_component.
GT_FUNCTION(0x08A635E0u, Class_08CD2A20_read_key_and_attach_component, Void, (Game &game, Ptr<Object_08A635E0> self, Ptr<Object_08A616DC_1> stream)) {
    {
        GT_FRAME(0x30u);
        (void)read_key_from_stream(game, pointer_cast<Object_08A6217C>(self), stream);
    }
    attach_component(game, self, stream, 12u, 0u, true);
}

// Class_08CD2BB0_read_key_and_attach_component(this, source): read_key_from_stream, then attach_component at +0xC named by +0x8's string.
GT_FUNCTION(0x08A63714u, Class_08CD2BB0_read_key_and_attach_component, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08A616DC_1> stream)) {
    {
        GT_FRAME(0x30u);
        (void)read_key_from_stream(game, pointer_cast<Object_08A6217C>(self), stream);
    }
    attach_component(game, self, stream, 12u, 0u, true);
}

// Class_08CD2ED0_attach_named_component(this, source): attach_component at +0x8 named by the shared string 0x08CF7008.
GT_FUNCTION(0x08A63848u, Class_08CD2ED0_attach_named_component, Void, (Game &game, Ptr<Object_08A63848> self, Ptr<Object_08A616DC_1> source)) {
    attach_component_void(game, self, source, 8u, table_function_object_symbol, false);
}

GT_FUNCTION(0x08A6667Cu, Class_08CD2D18_destroy_and_free, Void, (Game &game, Ptr<Object_08A61740> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2D18;
    release_string(game, self->string);
    self->method_table = kScriptValueBase;
    GT_FRAME(0x20u);
    free_memory_2(game, self);
}

// Class_08CD2EA8_destroy_and_free(this): deleting destructor of a 12-byte script value holding a string (+0x8).
GT_FUNCTION(0x08A673A4u, Class_08CD2EA8_destroy_and_free, Void, (Game &game, Ptr<Object_08A61800> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->method_table = methods_08CD2EA8;
    GT_FRAME(0x20u);
    release_string(game, self->string);
    self->method_table = kScriptValueBase;
    free_memory_2(game, self);
}

// Symbol_from_text(holder *out, const char *text): out = the interned symbol find_or_create_name_entry(0x08CFF060, text)
// gives (the shared default at 0x08CFF0E0 for an empty text), retained (kRetain).
GT_FUNCTION(0x08A69B3Cu, Symbol_from_text, Void, (Game &game, Ptr<Object_08A69B3C> out, Ptr<u8> text)) {
    out->symbol = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (text != 0u && *text != 0u) {
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text, frame.at(1u));
        out->symbol = find_or_create_name_entry(game, &g_name_registry, &local_4);
        release_string(game, local_4);
    } else {
        out->symbol = g_shared_symbol_root;
    }
    const u32 symbol = out->symbol;
    if (symbol != 0u) increment_reference_count(game, symbol);
}

// set_key_from_object_text(_, _, mode, holder): in mode 1, the key +0x14 of the object convert_value_to_symbol gives = the key
// made (set_interned_name) of the held object's text (virtual +0xC).
GT_FUNCTION(0x08A6A308u, set_key_from_object_text, Void, (Game &game, u32, u32 a1, u32 mode, Ptr<Object_08A6A308_3> holder)) {
    if (mode != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69654, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)convert_value_to_symbol(game, &local_C, a1);
    const Ptr<Object_08A6A308_target> target = local_C;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A6A308_source> source = holder->f0;
    if (source == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, source->method_table->fC, {address_of(local_4), source});
    (void)set_interned_name(game, &local_8, address_of(local_4));
    (void)assign_reference_2(game, address_of(target->key), pointer_cast<Object_08A6A23C_1>(&local_8));
    (void)Symbol_release(game, &local_8.name);
    release_string(game, local_4);
    gt_core_holder_destroy(game, &local_C);
}

// Destructors releasing a string: hString_destroy_and_free (+0x14, then SlotObject_destroy, 24 bytes), Class_08CD2D18_destroy_and_free (+0x8,
// a script value, 12 bytes), mTextFace_set_mode_if_unnamed (sets the state +0x1E8 = 2 when get_name_string's name is empty).
GT_FUNCTION(0x08A6D508u, hString_destroy_and_free, Void, (Game &game, Ptr<hString> self)) {
    self->method_table = pointer_cast<u8>(methods_of_hString);
    release_string(game, self->string_data);
    GT_FRAME(0x20u);
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// concatenate_with_object_text(this, holder *out, _, holder): out = StringObject_make of this's string +0x14 joined
// (concatenate_strings) with the held object's text (virtual +0xC).
GT_FUNCTION(0x08A6D58Cu, concatenate_with_object_text, Void, (Game &game, Ptr<hString> self, u32 out, u32, Ptr<Object_08A6D58C_3> holder)) {
    const u32 object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)call_slot(game, object, 12u, {address_of(local_4), object});
    (void)concatenate_strings(game, address_of(local_8), address_of(self->string_data), &local_4);
    (void)StringObject_make(game, &local_C, &local_8);
    if (out != address_of(local_C)) (void)gt_core_holder_reset(game, out, local_C);
    (void)gt_core_holder_destroy(game, &local_C);
    release_string(game, local_8);
    release_string(game, local_4);
}

GT_FUNCTION(0x08A6D848u, compare_string_equal, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, '=');
}

GT_FUNCTION(0x08A6D94Cu, compare_string_not_equal, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, '!');
}

// String comparison values (string_compare_value): compare_string_less (less), compare_string_equal (equal),
// compare_string_not_equal (not equal).
GT_FUNCTION(0x08A6DC5Cu, compare_string_less, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, 'l');
}

// adhoc_init_26B010_beginWith(holder *out, const holder *a, n, const holder *b): out = whether the string of a (virtual
// +0xC) starts with b's (each character read through String_leak_hard when the string is shared); false for
// n <= 0.
GT_FUNCTION(0x08A6E3D0u, adhoc_init_26B010_beginWith, Void, (Game &game, u32 out, u32 a, u32 value, u32 b)) {
    const auto n = static_cast<s32>(value);
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    u32 result = 0u;
    if (n > 0) {
        GT_LOCAL(u32, text, 8u);
        GT_LOCAL(u32, prefix, 0xCu);
        const auto string_of = [&](Ptr<Object_08A6E3D0_holder_string_of> holder, u32 into) {
            const Ptr<Object_08A6E3D0_object> object = holder->f0;
            null_check(game, object, text_08CB06B8);
            call_pointer(game, object->method_table->fC, {into, object});
        };
        string_of(a, address_of(text));
        string_of(b, address_of(prefix));
        const auto length = [&](Ptr<u32> s) { return static_cast<s32>(word(game, *s - 12u)); };
        const s32 text_length = length(&text), prefix_length = length(&prefix);
        result = prefix_length < 1 ? 1u : 0u;
        if (text_length != 0 && !(text_length < prefix_length)) {
            result = 1u;
            for (s32 i = 0; i < prefix_length; ++i) {
                if (static_cast<s32>(word(game, text - 4u)) >= 0) (void)String_leak_hard(game, &text);
                const u32 c = u8_at(game, text + static_cast<u32>(i));
                if (static_cast<s32>(word(game, prefix - 4u)) >= 0) (void)String_leak_hard(game, &prefix);
                if (c != u8_at(game, prefix + static_cast<u32>(i))) {
                    result = 0u;
                    break;
                }
            }
        }
        release_string(game, prefix);
        release_string(game, text);
    }
    (void)adhoc_new_bool_object(game, address_of(local_4), result);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// hString_assign_value(this, holder): the string +0x14 takes the held object's string (virtual +0xC).
GT_FUNCTION(0x08A7004Cu, hString_assign_value, Void, (Game &game, Ptr<hString> self, Ptr<Object_08A7004C_1> object)) {
    const Ptr<Object_08A7004C_held> held = object->f0;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, held->method_table->fC, {address_of(local_4), held});
    (void)String_assign(game, address_of(self->string_data), &local_4);
    release_string(game, local_4);
}

// hString_converted(this, _, holder) -> this: the virtual +0xC of the object *holder (gt_core_null_object_check(message) when null) fills a string local; StringObject_make makes a
// second local from it, Holder_copy_3(this, .) takes it; both released.
GT_FUNCTION(0x08A700F0u, hString_converted, Word, (Game &game, Ptr<hString> self, Ptr<hString>, Ptr<Object_08A700F0_2> holder)) {
    const Ptr<Object_08A700F0_object> object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->f0->fC, {address_of(local_4), object});
    (void)StringObject_make(game, &local_8, &local_4);
    (void)Holder_copy_3(game, self, &local_8);
    (void)gt_core_holder_destroy(game, &local_8);
    release_string(game, local_4);
    return self;
}

// read_symbol_vector(vector, stream): reads a counted list of values (func_08AA6404 count; each a text, read_versioned_string,
// made a value by set_interned_name and stored by assign_reference_2) into the vector, resized first
// (erase_symbol_range / insert_symbol_copies with an empty value).
GT_FUNCTION(0x08A75F54u, read_symbol_vector, Void, (Game &game, Ptr<u32> vector, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 0xCu);
    GT_LOCAL(Object_08AA6404_1, count, 0x10u);
    GT_LOCAL(u32, filler, 4u);
    GT_LOCAL(Object_08A69654, value, 8u);
    text = kEmptyString;
    (void)func_08AA6404(game, stream, &count);
    const u32 n = count.count;
    (void)get_global_reference(game, &filler);
    const Ptr<Object_08838DA8_1> begin = *vector;
    const Ptr<Object_08838DA8_1> end = vector[1u];
    const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (n < size) (void)erase_symbol_range(game, pointer_cast<Object_08C24FDC>(vector), begin + n * 4u, end);
    else (void)insert_symbol_copies(game, pointer_cast<Object_089E8408_current>(vector), end, n - size, &filler);
    (void)Symbol_release(game, &filler);
    for (s32 i = 0; i < static_cast<s32>(count.count); ++i) {
        (void)read_versioned_string(game, stream, &text);
        const Ptr<Object_08838DA8_1> items = *vector;
        (void)set_interned_name(game, &value, address_of(text));
        (void)assign_reference_2(game, items + static_cast<u32>(i) * 4u, pointer_cast<Object_08A6A23C_1>(&value));
        (void)Symbol_release(game, &value.name);
    }
    // v0 is the count when the loop never ran, else the loop test's 0; the release then leaves it as its calls do.
    release_string_v0(game, text, false);
}

// hObject_release_block576_tree(this): func_08A5B8B8(this), then the block at +0x10 released (as destroy_tree).
GT_FUNCTION(0x08A77FF8u, hObject_release_block576_tree, Void, (Game &game, Ptr<hObject> self)) {
    {
        GT_FRAME(0x10u);
        func_08A5B8B8(game);
    }
    release_block576(game, self);
}

// hModule_name(holder *out, a, mode, holder): mode 0 reads the node's (hModule_holder_from) name (func_08A7BDB0)
// into out as a value; mode 1 renames it (its virtual +0x108) with the held text (convert_to_string,
// func_08A6BF80).
GT_FUNCTION(0x08A7F258u, hModule_name, Void, (Game &game, u32 out, u32 a, u32 mode, Ptr<u32> holder)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    if (mode == 0u) {
        (void)hModule_holder_from(game, &local_C, a);
        const u32 node = local_C;
        if (node == 0u) (void)gt_core_null_object_check(game);
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), func_08A7BDB0(game, node), frame.at(1u));
        (void)StringObject_make(game, &local_8, &local_4);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        release_string(game, local_4);
        gt_core_holder_destroy(game, &local_C);
    } else if (mode == 1u) {
        (void)hModule_holder_from(game, &local_C, a);
        (void)convert_to_string(game, &local_10, holder);
        const Ptr<Object_08A7F258_node_v2> node = local_C;
        if (node == 0u) (void)gt_core_null_object_check(game);
        const u32 rename = node->f0->f108;
        const u32 text = local_10;
        if (text == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, rename, {node, func_08A6BF80(game, text)});
        (void)gt_core_holder_destroy(game, &local_10);
        gt_core_holder_destroy(game, &local_C);
    }
}

// build_qualified_path(string *out, node, stop, const char *separator) -> out: the node's path — its parents' path up
// to `stop` (recursively) and the separator, then its own name (func_08A7BCC0, quote_identifier_if_needed).
GT_FUNCTION(0x08A7F8E8u, build_qualified_path, Void, (Game &game, Ptr<u32> out, Ptr<Object_08808D54> node, u32 stop, Ptr<u8> separator)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    *out = kEmptyString;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (get_live_attached_object_2(game, node) != 0u && stop != get_live_attached_object_2(game, node)) {
        const Ptr<Object_08808D54> parent = get_live_attached_object_2(game, node);
        (void)build_qualified_path(game, &local_8, parent, stop, separator);
        (void)String_copy(game, pointer_cast<Object_08B88F44>(&local_C), &local_8);
        (void)String_append_text(game, pointer_cast<Object_08BEED1C>(&local_C), separator, gt_libc_strlen(game, separator));
        (void)String_assign(game, out, &local_C);
        release_string(game, local_C);
        release_string(game, local_8);
    }
    const Ptr<Object_08A7F8E8_name> name = func_08A7BCC0(game, node);
    (void)quote_identifier_if_needed(game, frame.at(4u), name->identifier);
    (void)append_byte_string_in_place(game, pointer_cast<Object_08B89054>(out), frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08A85DF8u, subtract_values, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '-');
}

// Int value operators (int_value_op): multiply_values (product), int_value_less_or_equal (at least).
GT_FUNCTION(0x08A85E78u, multiply_values, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '*');
}

GT_FUNCTION(0x08A85EFCu, divide_values, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 holder)) {
    int_value_div(game, self, out, holder, false);
}

// Int value division (int_value_div): modulo_values (remainder).
GT_FUNCTION(0x08A85FBCu, modulo_values, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 holder)) {
    int_value_div(game, self, out, holder, true);
}

GT_FUNCTION(0x08A86194u, int_value_not_equal, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'n');
}

GT_FUNCTION(0x08A86218u, int_value_greater_than, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'l');
}

GT_FUNCTION(0x08A86298u, int_value_greater_or_equal, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'L');
}

GT_FUNCTION(0x08A8639Cu, int_value_less_or_equal, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'g');
}

// Int value operators (int_value_op): int_value_bitwise_and (mask, virtual +0x4C), int_value_greater_than (other < mine),
// int_value_greater_or_equal (other <= mine), subtract_values (difference).
GT_FUNCTION(0x08A86648u, int_value_bitwise_and, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '&', 0x4Cu);
}

// Int value operators (int_value_op): int_value_bitwise_or (or, virtual +0x4C), int_value_not_equal (not equal); division
// (int_value_div): divide_values (quotient).
GT_FUNCTION(0x08A866C8u, int_value_bitwise_or, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '|', 0x4Cu);
}

// hFileStream_destroy_and_free(this): deleting destructor — vtable 0x08CCF110, close_file_stream_state, the owned buffer +0x138
// deleted when +0x144 says so, Class_08CD7B80_destroy(+0x20), the string +0x1C, func_08A72308, 328 bytes freed.
GT_FUNCTION(0x08A89258u, hFileStream_destroy_and_free, Void, (Game &game, Ptr<Object_08A88C48> self)) {
    self->method_table = pointer_cast<Object_08A88C48_table>(methods_of_hFileStream);
    GT_FRAME(0x20u);
    (void)close_file_stream_state(game, self);
    if (u8_at(game, self + 324u) != 0u)
        if (const Ptr<u8> buffer = self->buffer.archive_data.file_request.method_table; buffer != 0u) (void)operator_delete_array(game, buffer);
    (void)Class_08CD7B80_destroy(game, address_of(self->buffer));
    release_string(game, self->text);
    (void)func_08A72308(game, pointer_cast<hStream>(self));
    free_memory(game, self);
}

// hArray_set_item(this, holder, x): sets the held key's (virtual +0x4C) item to x — through the existing item
// (this's virtual +0x84, live by its +0x28; its virtual +0x64(x)) when the key is in range of the item
// vector +0x14, else this's virtual +0x88(key, x).
GT_FUNCTION(0x08A99B64u, hArray_set_item, Void, (Game &game, Ptr<hArray> self, Ptr<Object_08A99B64_1> holder, Ptr<u32> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const auto held = [&] {
        const u32 object = holder->f0;
        null_check(game, object, text_08CB2328);
        return object;
    };
    if (*x != 0u) {
        const Ptr<Object_08A99B64_key_source> key_source = held();
        const u32 key = call_pointer(game, key_source->f0->f4C, {key_source}).v0;
        const auto count = static_cast<u32>(static_cast<s32>(self->elements.f0[1u] - self->elements.f0[0u]) >> 2);
        if (key < count) {
            (void)call_pointer(game, self->method_table->f84, {address_of(local_0), self, key});
            const Ptr<Object_08A99B64_item> item = local_0;
            if (item != 0u && call_pointer(game, item->method_table->f28, {item}).v0 != 0u) {
                Ptr<Object_08A99B64_target> target = local_0;
                if (target == 0u) (void)gt_core_null_object_check(game);
                (void)call_pointer(game, target->method_table->f64, {target, x});
                gt_core_holder_destroy(game, &local_0);
                return;
            }
            (void)gt_core_holder_destroy(game, &local_0);
        }
    }
    const u32 set = self->method_table->f88;
    const Ptr<Object_08A99B64_key_source_v2> key_source = held();
    call_address(game, set, {self, call_pointer(game, key_source->f0->f4C, {key_source}).v0, x});
}

GT_FUNCTION(0x08AA2898u, get_held_float, Float, (Game &game, u32 self)) {
    const Ptr<Object_08AA2898_object> object = checked_target(game, self);
    const u32 value = object->float_value;
    low_word_before(game, word(game, value + 0x54u));
    const u32 answer = word(game, value + 0x54u);
    return call_pointer(game, answer, {object}).f0;
}

// get_held_uint(holder): the held object's virtual +0x4C.
GT_FUNCTION(0x08AA2920u, get_held_uint, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2920_object> object = checked_target(game, self);
    return call_pointer(game, object->method_table->f4C, {object}).v0;
}

// get_held_integer(p) -> the virtual +0x3C of *p (as get_held_float).
GT_FUNCTION(0x08AA2A30u, get_held_integer, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2A30_object> object = checked_target(game, self);
    const u32 value = object->integer_value;
    low_word_before(game, word(game, value + 0x3Cu));
    const u32 answer = word(game, value + 0x3Cu);
    return call_pointer(game, answer, {object}).v0;
}

// Smart-pointer virtuals: get_held_bool(p) -> the virtual at +0x30 of *p; get_held_float(p) -> +0x54
// (as a tail call).
GT_FUNCTION(0x08AA2AFCu, get_held_bool, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2AFC_object> object = checked_target(game, self);
    GT_FRAME(0x10u);
    return call_pointer(game, object->method_table->f30, {object}).v0;
}

// construct_with_fixed_string(string *out): out = the string construct_fixed_string makes, with 128 bytes reserved
// (reserve_byte_string_capacity).
GT_FUNCTION(0x08AA4294u, construct_with_fixed_string, Void, (Game &game, Ptr<Object_08A5D460> out)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    out->function = kEmptyString;
    out->method_table = 0u;
    (void)reserve_byte_string_capacity(game, address_of(out->function), 128u);
    (void)construct_fixed_string(game, address_of(local_4));
    (void)String_assign(game, address_of(out->function), &local_4);
    release_string(game, local_4);
}

// construct_stream_entry(this): constructor — base func_08A71E28, an empty tree at +0x4, an empty string vector at +0x1C
// (fill_construct_strings on a zero-size block), +0x28 = 12.
GT_FUNCTION(0x08AA6740u, construct_stream_entry, Void, (Game &game, Ptr<Object_08AA6740> self, u32 source)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_08A71E28(game, pointer_cast<u32>(self), source);
    self->f14 = self + 8u;
    self->f10 = self + 8u;
    for (const u32 at : {24u, 8u, 12u, 28u, 32u, 36u}) put(game, self + at, 0u);
    const u32 data = allocate_memory(game, 0u, 4u);
    self->f1C = data;
    self->f20 = data;
    self->f24 = data;
    local_4 = kEmptyString;
    (void)fill_construct_strings(game, data, 0u, &local_4);
    release_string(game, local_4);
    self->f20 = self->f1C;
    self->f28 = 12u;
}

// erase_entry_by_name(this, entry): under the lock at +0x84, the pair {entry's name, its hash (gt_game_crc32)} is
// inserted into the table at +0x68 (erase_entries_in_key_range).
GT_FUNCTION(0x08AACD84u, erase_entry_by_name, Void, (Game &game, Ptr<Object_08AACD84> self, Ptr<Object_08A69528> entry)) {
    GT_FRAME(0x30u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x84u);
    (void)String_copy(game, frame.at(4u), address_of(entry->name_buffer));
    const Ptr<u8> name = entry->name_buffer;
    put(game, frame.at(8u), gt_game_crc32(game, 0u, name, word(game, name - 12u)));
    (void)erase_entries_in_key_range(game, address_of(self->f68), frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
    gt_libc_page_heap_heap_unlock(game, self + 0x84u);
}

// find_cached_holder(table, holder *out, key, const stamp *) -> 1 and *out = the cached holder when the
// slot for (key, stamp) holds exactly that key, key's +0x14 word and stamp; else 0.
GT_FUNCTION(0x08AAD8BCu, find_cached_holder, Word, (Game &game, u32 kRegistry, u32 out, Ptr<Object_08808D54> key, Ptr<u32> stamp)) {
    u32 hit = 0u;
    if (key != 0u) {
        const Ptr<Object_08AAD8BC_slot> slot = cache_slot(game, kRegistry, key, stamp);
        if (slot->key == key && slot->cache_key == key->cache_key &&
            slot->stamp == *stamp) {
            hit = 1u;
            if (out != slot + 0xCu) {
                GT_FRAME(0x10u);
                (void)gt_core_holder_reset(game, out, slot->holder);
            }
        }
    }
    return hit;
}

// store_cache_entry(table, key, const stamp *, const holder *value): stores (key, key's +0x14 word,
// stamp, value) in the key's slot.
GT_FUNCTION(0x08AAD93Cu, store_cache_entry, Void, (Game &game, u32 table, Ptr<Object_08808D54> key, Ptr<Object_08A6A23C_1> stamp, Ptr<Object_08AAD93C_3> value)) {
    if (key == 0u) return;
    const Ptr<Object_08AAD93C_slot> slot = cache_slot(game, table, key, stamp);
    slot->key = key;
    slot->cache_key = key->cache_key;
    {
        GT_FRAME(0x10u);
        assign_reference_2(game, address_of(slot->stamp), stamp);
    }
    if (slot + 0xCu != value) gt_core_holder_reset(game, slot + 0xCu, value->f0);
}

// make_formatted_string(holder *out, x) -> out: out = the name (StringObject_make) a builder (Class_08CD5768_construct_2 /
// Class_08CD5768_destroy) writes for x's +0x14 (print_formatted).
GT_FUNCTION(0x08AB37F0u, make_formatted_string, Void, (Game &game, u32 out, Ptr<hString> x, u32 count, Ptr<u32> items)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08AB34FC, local_8, 8u);
    local_4 = kEmptyString;
    (void)Class_08CD5768_construct_2(game, &local_8, address_of(local_4), count, items);
    (void)print_formatted(game, address_of(local_8), x->string_data);
    (void)StringObject_make(game, out, &local_4);
    (void)Class_08CD5768_destroy(game, &local_8);
    release_string(game, local_4);
}

// Class_08CD5768_read_next_item_text(string *out, cursor) -> out: the next item's text (its virtual +0xC) or empty; the cursor
// (+0x2C into +0x28, +0x24 items) advances either way.
GT_FUNCTION(0x08AB38ACu, Class_08CD5768_read_next_item_text, Word, (Game &game, Ptr<Object_08AB34FC> out, Ptr<Object_08AB34FC> cursor)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    out->method_table = kEmptyString;
    u32 index = cursor->index;
    const u32 item = cursor->items[index];
    if (item != 0u && static_cast<s32>(index) < static_cast<s32>(cursor->item_count)) {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_4, 4u);
        (void)call_slot(game, item, 0xCu, {address_of(local_4), item});
        (void)String_assign(game, pointer_cast<u32>(out), &local_4);
        release_string(game, local_4);
        index = cursor->index;
    }
    cursor->index = index + 1u;
    return out;
}

// Class_08CD5798_destroy_and_free(this): deleting destructor — vtable 0x08CD5798, strings +0x2C / +0x28, the vector +0x1C
// (func_08C2BF24, storage freed), base func_08A5BB5C, 60 bytes.
GT_FUNCTION(0x08AB5354u, Class_08CD5798_destroy_and_free, Void, (Game &game, Ptr<Object_08AB500C> self)) {
    self->method_table = methods_08CD5798;
    GT_FRAME(0x30u);
    release_string(game, self->second_text);
    release_string(game, self->first_text);
    (void)func_08C2BF24(game, self->elements.begin, self->elements.end);
    if (const Ptr<u32> data = pointer_cast<u32>(self->elements.begin); data != 0u)
        (void)free_memory(game, data);
    (void)func_08A5BB5C(game, address_of(self->method_table));
    free_memory(game, self);
}

// Class_08CD5F48_construct_2 with other constants:
GT_FUNCTION(0x08AB96C0u, Class_08CD5F48_construct, Void, (Game &game, Ptr<Object_08AB94E4> self)) {
    {
        self->method_table = methods_08CD5F48;
        push_list_node(game, self, self + 4u, &g_listeners_list_head);
    }
    func_08C3C048(game, address_of(self->fC), self);
}

// Class_08CD5F48_construct_2(this): vtable 0x08CD5F48, the node +0x4 pushed on the list at 0x08D7717C, then func_08C3C048(this + 0xC,
// this) (tail call).
GT_FUNCTION(0x08AB9BF4u, Class_08CD5F48_construct_2, Void, (Game &game, Ptr<Object_08AB94E4> self)) {
    {
        self->method_table = methods_08CD5F48;
        push_list_node(game, self, self + 4u, &g_listeners_list_head);
    }
    func_08C3C048(game, address_of(self->fC), self);
}

// Class_08CD5FB8_construct(this): vtable 0x08CD5FB8, the node +0x4 pushed on the list at 0x08D77180, func_08C3C138(this + 0xC,
// this), +0x18 = -1.
GT_FUNCTION(0x08ABA00Cu, Class_08CD5FB8_construct, Void, (Game &game, Ptr<Object_08AB9E30> self)) {
    {
        self->method_table = methods_08CD5FB8;
        push_list_node(game, self, self + 4u, &g_pending_items_list_head);
    }
    {
        GT_FRAME(0x10u);
        (void)func_08C3C138(game, address_of(self->fC), self);
    }
    self->fC.key[0u] = 0xFFFFFFFFu;
}

// Class_08CD6140_construct_2 with other constants:
GT_FUNCTION(0x08ABB368u, Class_08CD6140_construct, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    push_list_node(game, self, self + 4u, &g_listeners_list_head_2);
}

GT_FUNCTION(0x08ABBB90u, Class_08CD6140_construct_2, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    push_list_node(game, self, self + 4u, &g_listeners_list_head_2);
}

GT_FUNCTION(0x08ABBCB0u, Class_08CD61C0_construct, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    push_list_node(game, self, self + 4u, &g_handlers_list_head);
}

GT_FUNCTION(0x08ABC5E0u, Class_08CD61C0_construct_2, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    push_list_node(game, self, self + 4u, &g_handlers_list_head);
}

GT_FUNCTION(0x08ABC734u, Class_08CD6248_construct, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    push_list_node(game, self, self + 4u, &g_objects_list_head);
}

// Holder virtuals: forward_three_values_to_object (slot +0x40, five arguments), forward_values_flag_and_floats (slot +0x30, the last a
// bool, 0 without an object), forward_block_to_held_object (slot +0x20).
GT_FUNCTION(0x08ABC8B4u, forward_three_values_to_object, Void, (Game &game, Ptr<Object_08ABC8B4> holder, u32 a, u32 b, u32 a3)) {
    holder_call5_void(game, holder, a, b, a3, 0x40u, 0xFFFFFFFFu, false);
}

GT_FUNCTION(0x08ABC8F4u, func_08ABC8F4, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x60u);
}

GT_FUNCTION(0x08ABCA74u, get_group, Word, (Game &game, Ptr<Object_08ABCA48> holder, u32 x)) {
    return holder_call_or0(game, holder, x, 0x48u);
}

// Holder virtuals: get_group_2 / get_group (+0x4C / +0x48, 0 for null), set_voice_buffer_size (+0x3C),
// query_held_object (+0x34 with the object alone, 0 for null).
GT_FUNCTION(0x08ABCAA4u, get_group_2, Word, (Game &game, u32 holder, u32 x)) {
    return holder_call_or0(game, holder, x, 0x4Cu);
}

GT_FUNCTION(0x08ABCAD4u, forward_two_args_to_object, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x50u);
}

GT_FUNCTION(0x08ABCB0Cu, forward_value_pair_to_object, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x54u);
}

GT_FUNCTION(0x08ABCB44u, call_held_with_two_args, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x58u);
}

// Holder virtuals with two arguments: call_held_with_value_pair / call_held_with_two_args / forward_value_pair_to_object / forward_two_args_to_object /
// func_08ABC8F4 (+0x5C / +0x58 / +0x54 / +0x50 / +0x60).
GT_FUNCTION(0x08ABCB7Cu, call_held_with_value_pair, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x5Cu);
}

// List constructors (vtable, node +0x4 on a global list): Class_08CD6248_construct_2 (0x08CD6248, list 0x08D77190), Class_08CD61C0_construct_2
// (0x08CD61C0, 0x08D7718C), Class_08CD6140_construct_2 (0x08CD6140, 0x08D77188).
GT_FUNCTION(0x08ABCD64u, Class_08CD6248_construct_2, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    push_list_node(game, self, self + 4u, &g_objects_list_head);
}

// initialize_value_once(): the word 0x08CFFB48 = get_string_or_default(0x08CB45D4, 0x08CB45EC) the first time, unless 0x08CFFB44 is set.
GT_FUNCTION(0x08ABDD54u, initialize_value_once, Word, (Game &game)) {
    const u32 answer = g_once_initialized_value;
    const u32 result = answer;
    if (answer != 0u) return result;
    return init_once(game, table_once_initialized_value, text_08CB45D4, text_08CB45EC);
}

// make_object_static_pair_2(out): out = {a new 1-byte object, the guarded static}.
GT_FUNCTION(0x08ACB0D8u, make_object_static_pair_2, Void, (Game &game, Ptr<Object_08ACB0D8> out)) {
    {
        GT_FRAME(0x10u);
        const u32 created = static_cast<u32>(operator_new(game, 1u));
        if (0u != 0u) (void)call_address(game, 0u, {created});
        out->f0 = created;
    }
    guarded_static_object(game, &g_object_static_pair_is_ready, &g_object_static_pair_object, methods_08CD6940);
    out->f4 = &g_object_static_pair_object;
}

// create_object_with_static_2(out): out = {a new 152-byte object constructed by 0x08ACB168, the guarded static}.
GT_FUNCTION(0x08ACB6A0u, create_object_with_static_2, Void, (Game &game, Ptr<Object_08ACB6A0> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACB168> created = static_cast<u32>(operator_new(game, 152u));
        if (0x08ACB168u != 0u) (void)Class_08CD6970_construct(game, created);
        out->created_object = created;
    }
    guarded_static_object(game, table_static_object_is_ready, table_object_with_static_instance, methods_08CD69E8);
    out->table_object = table_object_with_static_instance;
}

// Class_08CD6B38_release_inactive_queue(this): after func_08B1C468 / func_08B1C3F8 / func_08B1C374, drains the other bank's queue
// (each shared pointer released, chunks walked back through +0x80) and posts func_08ABFC38 to the scheduler
// 0x08D771D0 (for_each_entry).
GT_FUNCTION(0x08ACF49Cu, Class_08CD6B38_release_inactive_queue, Void, (Game &game, Ptr<Object_08ACEFD4> self)) {
    {
        GT_FRAME(0x20u);
        (void)func_08B1C468(game);
        (void)func_08B1C3F8(game);
        (void)func_08B1C374(game);
        const u32 queue = (self + 128u + (self->lock.channel.owner_thread ^ 1u) * 24u);
        const Ptr<Object_08ACF49C_chunk> chunk = queue + 20u;
        const Ptr<Object_08ACF49C_cursor> cursor = queue + 24u;
        const u32 start = word(game, queue + 16u);
        while (cursor->current != start) {
            if (const Ptr<Object_08ACF49C_at_> at = cursor->current; at != chunk->head) {
                cursor->current = at - 8u;
            } else {
                const Ptr<Object_08ACF49C_at_> previous = at->previous;
                cursor->current = previous + 120u;
                chunk->head = previous;
            }
            release_shared(game, cursor->current->control);
        }
        put(game, queue + 28u, 0u);
    }
    for_each_entry(game, &g_screen_frame_entries, 0x08ABFC38u);
}

// Class_08CD6F28_update_and_start_voice(this, volume): applies a voice's settings (+0x24) — volume (+0xC x volume), looping by +0x34
// (set_voice_looping_flag / set_voice_loop_count_or_length with the loop count, or the truncated +0x10), pitch, pan (+0x18, byte +0x1C /
// 127) — and starts it (start_held_voice) the first time (+0x1D).
GT_FUNCTION(0x08AD61B0u, Class_08CD6F28_update_and_start_voice, Void, (Game &game, Ptr<Object_08AD61B0> self, float volume)) {
    u32 voice;
    {
        GT_FRAME(0x10u);
        (void)set_voice_volume(game, pointer_cast<Object_08ABB72C>(self->voice), hot::psp_mul(self->volume_scale, volume));
        if (const u32 loops = self->loops; loops != 0u) {
            (void)set_voice_looping_flag(game, self->voice, 1u);
            (void)set_voice_loop_count_or_length(game, pointer_cast<Object_08ABB6A4>(self->voice), self->loops);
            (void)set_voice_pitch_2(game, self->voice, hot::psp_mul(self->pitch_factor, self->pitch_scale));
        } else {
            (void)set_voice_looping_flag(game, self->voice, 0u);
            (void)set_voice_loop_count_or_length(game, pointer_cast<Object_08ABB6A4>(self->voice), static_cast<u32>(trunc_word(self->pitch_scale)));
            (void)set_voice_pitch_2(game, self->voice, self->pitch_factor);
        }
        const float pan = hot::psp_mul(static_cast<float>(self->pan_raw), std::bit_cast<float>(0x3C010204u));
        (void)set_voice_pan(game, pointer_cast<Object_08ABB6D4>(self->voice), self->pan, pan);
        const u32 answer = self->f1D;
        if (answer != 0u) return;
        voice = self->voice;
        self->f1D = 1u;
    }
    start_held_voice(game, pointer_cast<Object_08ABB64C>(Ptr<Object_08ABB57C>(voice)));
}

// Status refreshes: refresh_status_bits's twin refresh_status_2 (get_active_record_word, bits 0x160 kept, bit 1 from bit 6).
GT_FUNCTION(0x08AE28E0u, refresh_status_2, Void, (Game &game, Ptr<Object_08AE28E0> self)) {
    refresh_status(game, self, 0x08AE8658u, 0x160u, true);
}

// update_voice_volumes(volume): every live voice of the ring at 0x08D40938 loses its pending bits (+0xC & ~0x140)
// and, unless paused (bits 2 / 9), gets the master volume (x, scaled by 0x08CB6134 and truncated; times its
// sound's factor +0x14 in 4.12 when flagged +0x2 bit 10) through update_voice_list; a voice without a live
// next sound also drops bit 1.
GT_FUNCTION(0x08AE63E0u, update_voice_volumes, Void, (Game &game, float master_volume)) {
    const u32 head = g_voice_list;
    const auto volume = static_cast<u32>(trunc_word(hot::psp_mul(master_volume, g_master_volume_scale)));
    auto live = [&](Ptr<Object_08AE63E0_node_live> node) { return static_cast<s32>(node->f8) < 0 ? 0u : node.address; };
    GT_FRAME(0x10u);
    for (Ptr<Object_08AE6268> node = live(head); node != 0u; node = live(node->f4)) {
        const u32 flags = node->flags;
        const Ptr<Object_08AE63E0_sound> sound = address_of(node->state->f70);
        node->flags = flags & 0xFFFFFEBFu;
        if ((flags & 516u) != 0u) continue;
        u32 level = volume;
        if ((sound->flags & 1024u) != 0u) {
            const auto product = static_cast<u32>(static_cast<s32>(volume) *
                                                            sound->volume);
            level = static_cast<u32>(static_cast<s32>(product) >> 12);
        }
        (void)update_voice_list(game, node, level);
        if (live(pointer_cast<Object_08AE63E0_node_live>(node->first_voice)) == 0u) node->flags &= ~2u;
    }
}

// set_channel_volumes_from_floats(_, x, y): the entry get_active_record_3 finds (when try_add_use accepts it) takes (x, y), each
// clamped to [0, the limit at 0x08CB6164] and scaled by 0x08CB6168, as truncated halfwords (+0x14 / +0x16),
// then release_use.
GT_FUNCTION(0x08AF0A74u, set_channel_volumes_from_floats, Void, (Game &game, u32 index, float x, float y)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AEFCF0> entry = get_active_record_3(game, index, text_08C92358);
    if (entry == 0u) return;
    const u32 answer = try_add_use(game, entry);
    if (answer == 0u) return;
    const float limit = g_channel_volume_limit;
    auto clamp = [&](float value) {
        if (!(value < limit)) return limit;
        if (value < 0.0f) return 0.0f;
        return value;
    };
    const float scale = g_channel_volume_scale;
    const float cy = hot::psp_mul(clamp(y), scale), cx = hot::psp_mul(clamp(x), scale);
    entry->volume_low = static_cast<u16>(trunc_word(cy));
    entry->volume_high = static_cast<u16>(trunc_word(cx));
    release_use(game, entry);
}

// Word vectors: push_back_word(this, x) (at +0x4, grown by insert_word_element), append_pending_word (at +0x12C,
// insert_word_into_vector).
GT_FUNCTION(0x08AF2654u, push_back_word, Void, (Game &game, Ptr<Object_08869D1C_1> owner, u32 x)) {
    push_word_void(game, owner, x, 0x4u, 0x08C3F648u);
}

// rebase_and_clear_flag(this, x): clamp_element_flag_relocation(x, this + 4); clears bit 0 of the byte +0x0 when x's range is not
// empty (as rebase_and_mark_nonempty).
GT_FUNCTION(0x08AF7618u, rebase_and_clear_flag, Void, (Game &game, Ptr<Object_08AF7618> self, Ptr<Object_08AF7460_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)clamp_element_flag_relocation(game, x, address_of(self->f4));
    }
    if (!range_nonempty(game, x)) return;
    const u32 answer = self->flags & ~1u;
    self->flags = static_cast<u8>(answer);
}

// release_decoded_buffer(this): releases the decoded buffer +0x4 (restore_entry_blocks, then freed) after running the
// per-entry callback +0x18 over its entries (the +0x0 table's count +0xC, else the buffer's big-endian
// count).
GT_FUNCTION(0x08B0B630u, release_decoded_buffer, Void, (Game &game, Ptr<Object_08A3D710> self)) {
    if (self->table == 0u && self->block == 0u) return;
    u32 buffer;
    {
        GT_FRAME(0x10u);
        if (self->f18 != 0u) {
            for (s32 i = 0;; ++i) {
                const Ptr<Object_08B0B630_table> table = self->table;
                const u32 count = table != 0u ? u32(table->count) : swap_bytes(self->block->header[3u]);
                if (!(i < static_cast<s32>(count))) break;
                (void)call_pointer(game, self->f18, {self, static_cast<u32>(i)});
            }
        }
        buffer = self->block;
        if (buffer == 0u) return;
        self->block = 0u;
        (void)restore_entry_blocks(game, buffer);
    }
    gt_libc_free(game, buffer);
}

GT_FUNCTION(0x08B0CE8Cu, construct_and_register, Void, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->method_table = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
    push_list_node(game, self, self + 4u, &g_item_list_head);
}

// reset_request(request): resets a request — state +0x7C = 4, kind +0x94 = 5, its fields cleared and the
// 60-byte result (+0xA8) set from reset_fields_and_records.
GT_FUNCTION(0x08B0DF38u, reset_request, Void, (Game &game, Ptr<Object_08B0DF38> self)) {
    self->f7C = 4u;
    self->f94 = 5u;
    for (const u32 at : {48u, 52u, 56u, 80u, 84u, 88u}) put(game, self + at, 0u);
    self->f68 = 0u;
    for (const u32 at : {120u, 116u, 112u, 108u, 144u, 164u}) put(game, self + at, 0u);
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B0CE58, local_0, 0u);
    (void)reset_fields_and_records(game, &local_0);
    copy60(game, self + 168u, address_of(local_0));
    self->fF4 = 0u;
    self->fE8 = 0u;
    self->fE9 = 0u;
    self->fEC = 0u;
    self->fF0 = 0u;
}

// the base (construct_base_named_object), then the node at +0x4F0 pushed on the list at 0x08D77350
GT_FUNCTION(0x08B12180u, func_08B12180, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> text, u32 table, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)construct_base_named_object(game, self, text, table, third);
    }
    push_list_node(game, self, self + 1264u, &g_global_list_head);
}

// Class_08CD7D60_build_and_store_state(this, target): target +0xA8 = the 60-byte state this's virtual +0xA0(&s, target) builds.
GT_FUNCTION(0x08B12784u, Class_08CD7D60_build_and_store_state, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B0DC34> target)) {
    GT_FRAME(0x90u);
    (void)call_slot(game, self, 0xA0u, {frame.at(64u), self, target});
    for (u32 i = 0; i < 64u; i += 4u) put(game, frame.at(i), word(game, frame.at(64u + i)));
    copy60(game, target + 168u, frame.at(0u));
}

// the base (Class_08CD8ED0_construct_2), then the node at +0xA8 pushed on the list at 0x08D77350
GT_FUNCTION(0x08B14C80u, func_08B14C80, Void, (Game &game, Ptr<u32> self, u32 first_text, u32 second_text, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD8ED0_construct_2(game, self, first_text, second_text, third);
    }
    push_list_node(game, self, self + 168u, &g_global_list_head);
}

// func_08B14FA8 / func_08B14C80 / func_08B12180(self): the base (Class_08CD8FA0_construct_2 / Class_08CD8ED0_construct_2 / construct_base_named_object), then
// the node +0xA8 (+0x4F0 for the last) pushed on the list at 0x08D77350.
GT_FUNCTION(0x08B14FA8u, func_08B14FA8, Void, (Game &game, Ptr<u32> self, u32 first_text, u32 second_text, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD8FA0_construct_2(game, self, first_text, second_text, third);
    }
    push_list_node(game, self, self + 168u, &g_global_list_head);
}

GT_FUNCTION(0x08B1A744u, Class_08CD9328_construct, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    push_list_node(game, self, self + 4u, &g_passing_objects_list);
}

// Class_08CD9328_construct_2(this): vtable 0x08CD9328 and the node +0x4 pushed on the list at 0x08D773D8.
GT_FUNCTION(0x08B1A7FCu, Class_08CD9328_construct_2, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    push_list_node(game, self, self + 4u, &g_passing_objects_list);
}

// push_node_with_values with other constants:
GT_FUNCTION(0x08B1A9C4u, register_shutdown_callback, Void, (Game &game, Ptr<Object_08B1A9C4> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_shutdown_callbacks);
    self->fC = a2;
    self->callback = value;
}

// register_callback_3(this, a, b): +0x0 = a, +0x4 = b, the node +0x8 pushed on the list at 0x08D773E0.
GT_FUNCTION(0x08B1B858u, register_callback_3, Void, (Game &game, Ptr<Object_08B1B858> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    push_list_node(game, self, self + 8u, &g_registered_callbacks);
}

// register_callback_3 with other constants:
GT_FUNCTION(0x08B1B8CCu, register_callback_4, Void, (Game &game, Ptr<Object_08B1B8CC> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    push_list_node(game, self, self + 8u, &g_registered_callbacks);
}

GT_FUNCTION(0x08B2B080u, Class_08CDA6C0_construct, Void, (Game &game, Ptr<Object_08B2B080> self)) {
    self->method_table = methods_08CDA6C0;
    push_list_node(game, self, self + 4u, &g_hook_list_head);
}

GT_FUNCTION(0x08B2DE18u, construct_power_listener, Void, (Game &game, Ptr<Object_08B2DE18> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_power_listeners);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B3373Cu, add_umd_listener, Void, (Game &game, Ptr<Object_08B3373C> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_umd_listeners);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B3375Cu, add_umd_listener_2, Void, (Game &game, Ptr<Object_08B3375C> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_umd_listeners);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B34138u, add_listener, Void, (Game &game, Ptr<Object_08B34138> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_mode_handlers);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B34208u, add_listener_2, Void, (Game &game, Ptr<Object_08B34208> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_mode_handlers);
    self->fC = a2;
    self->f8 = value;
}

} // namespace gt::game
