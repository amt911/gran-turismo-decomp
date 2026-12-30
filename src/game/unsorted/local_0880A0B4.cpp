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
    return func_08955300(game, owner, i);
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
    return func_088DF13C(game, word(game, link + 0x8u), word(game, link + 0x4u));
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

// The virtual at `slot` of *holder (object, holder, x), 0 when either is null (as func_08ABBE00).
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

// When func_08966174(this) allows it: sets bit `bit` of the flags at +0x30 of the object at +0x80 to
// the bool argument, and marks +0xE4 (bit 2).
u32 allowed_bit(Game &game, u32 self, u32 on_word, unsigned bit) {
    const u32 on = on_word & 0xFFu;
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = func_08966174(game, self);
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

// When func_08966174(this) allows it: sets bit `bit` of the flags at +0x30 of the object at +0x80 to
// the bool argument, and marks +0xE4 (bit 2).
void allowed_bit_void(Game &game, u32 self, u32 on_word, unsigned bit) {
    const u32 on = on_word & 0xFFu;
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = func_08966174(game, self);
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

// When func_08966174(this) allows it and it changes: the signed halfword at `offset` of the object at
// +0x80 = value, and marks +0xE4 (bit 2).
void allowed_half(Game &game, u32 self, u32 value, u32 offset) {
    u32 allowed = 0u;
    {
        GT_FRAME(0x10u);
        allowed = func_08966174(game, self);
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
        (void)func_08C25BFC(game, block, word(game, block + 0x8u));
    }
    free_memory(game, block);
}

// When func_08966174(this) allows it: a field (`mask` at `shift`) of the flags at +0x30 of the object at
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
        answer = func_08966174(game, self); result = answer;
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

// When func_08966174(this) allows it: a field (`mask` at `shift`) of the flags at +0x30 of the object at
// +0x80 set to `value`, marking +0xE4 (bit 2) — only when it changes, for `if_changed`.
void allowed_field_void(Game &game, u32 self, u32 raw_value, unsigned shift, u32 mask, bool if_changed) {
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    u32 updated_flags = 0u;
    const u32 value = raw_value & (if_changed && mask == 3u ? 0xFFFFFFFFu : 0xFFu);
    {
        GT_FRAME(0x10u);
        answer = func_08966174(game, self);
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
    constexpr u32 kEmptyStringRep = &g_08D74FD0;
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    GT_FRAME(0x20u);
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        (void)String_free_block(game, rep);
}

void release_string_v0(Game &game, u32 data, bool data_in_v0 = true) {
    u32 answer = 0u;
    constexpr u32 kEmptyStringRep = &g_08D74FD0;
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

// The status refresh of func_08AE2B7C / func_08AE28E0 (inside func_08AEB808 / func_08AEB82C).
void refresh_status(Game &game, u32 self, u32 query, u32 keep_mask, bool flag6_gate) {
    const u32 handle = word(game, self + 0x98u);
    if (static_cast<s32>(handle) < 0) return;
    GT_FRAME(0x10u);
    (void)func_08AEB808(game);
    u32 status = word(game, self + 0xCu);
    const u32 bits = call_address(game, query, {handle}).v0;
    status = (status & ~keep_mask) | (bits & keep_mask);
    if (flag6_gate) status = (bits & 64u) != 0u ? status | 2u : status & ~2u;
    else status |= 32u;
    if ((bits & 4u) != 0u) status &= ~0x42u;
    if ((bits & 2u) == 0u) status = (status & ~2u) | 16u;
    put(game, self + 0xCu, status);
    func_08AEB82C(game);
}

// Hands the property at this + `offset` to visitor's virtual +0x8 through a stack descriptor {vtable,
// empty name, -1, &field}; the descriptor's name string is released afterwards.
void visit_property_void(Game &game, u32 self, u32 visitor, u32 vtable, u32 offset) {
    constexpr u32 kEmptyString = &g_08D74FDC;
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
    constexpr u32 kEmptyString = &g_08D74FDC;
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

// When func_08966174 allows: bits `a` and `b` of the +0x80 object's flags set, or bit `b` cleared; marks +0xE4.
u32 allowed_pair(Game &game, u32 self, u32 on_word, u32 a, u32 b) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    const u32 on = on_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        answer = func_08966174(game, self); result = answer;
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
// the storage freed (elements of 1 << shift bytes), func_089D8D30, then 184 bytes freed.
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
    (void)func_089D8D30(game, self);
    free_memory(game, self);
}

void null_check(Game &game, u32 object, u32 message) {
    if (object == 0u) (void)gt_core_null_object_check(game);
}

// out = the shared object at `global` (Holder_copy), created on first use: `size` bytes built by
// `construct`, retained (gt_core_object_retain) and registered under `name` (func_08A9BACC) with the registry
// func_08A9DD14 gives (`message` when it is missing).
void shared_singleton(Game &game, u32 out, u32 global, u32 size, u32 construct, u32 message, u32 name) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (word(game, global) == 0u) {
        const u32 object = allocate_memory(game, size, 4u);
        (void)call_address(game, construct, {object});
        put(game, global, object);
        (void)gt_core_object_retain(game, object);
        (void)func_08A9DD14(game, address_of(local_0));
        const u32 registry = local_0;
        if (registry == 0u) (void)gt_core_null_object_check(game);
        (void)func_08A9BACC(game, registry, name);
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
    constexpr u32 kEmptyString = &g_08D74FDC;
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

// Copies a float[4] into the 44-byte transform at +0xD0 (created by func_08968FE4 when missing) at
// `offset`, then sets `flag` in its +0x28.
u32 set_transform_part(Game &game, u32 self, u32 source, u32 offset, u32 flag) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 transform = word(game, self + 0xD0u);
    if (transform == 0u) {
        GT_FRAME(0x10u);
        transform = func_08968FE4(game);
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

// Copies a float[4] into the 44-byte transform at +0xD0 (created by func_08968FE4 when missing) at
// `offset`, then sets `flag` in its +0x28.
void set_transform_part_void(Game &game, u32 self, u32 source, u32 offset, u32 flag) {
    u32 answer = 0u;
    u32 transform = word(game, self + 0xD0u);
    if (transform == 0u) {
        GT_FRAME(0x10u);
        transform = func_08968FE4(game);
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
    constexpr u32 kEmptyString = &g_08D74FDC;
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
    if (func_089368DC(game, store, 0u, low, high) == 0u) return false;
    (void)func_08936584(game, SpecDB_instance(game), 0u, low, high, out);
    return true;
}

// out = {0, 0, w, h} for the size func_0896A35C reports, or with a transform (+0xD0) and a positive size its
// four factors at `offset` applied (w, h, w, h).
void scaled_size(Game &game, u32 out, u32 x, u32 offset) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    (void)func_0896A35C(game, x, 0u, 0u, &local_0, &local_4);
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

// func_08889D90 and its twins: the binding of this's +0x0 object's member at `member` to the target's
// virtual +0x74 index (func_08BAA3A8, its result into out +0x25), then the transform func_08BAA444 builds
// with the 8-byte constant at `constant` handed to func_08BAA778.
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
    (void)func_08BAA444(game, frame.at(64u), out, target, &local_0);
    for (u32 i = 0; i < 16u; i += 4u) put(game, frame.at(24u + i), word(game, frame.at(64u + i)));
    return func_08BAA778(game, &local_50, frame.at(16u), frame.at(8u), frame.at(24u));
}

// A colour property (descriptor vtable 0x08CCE190: a float[4] defaulting to 1 and a word to -1) read into the
// colour at this + `offset` (kVec4Assign, then +0x10).
void read_color_into(Game &game, u32 self, u32 visitor, u32 offset) {
    constexpr u32 kEmptyString = &g_08D74FDC;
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

// The destructor of func_08A08C20's panel: its member +0x10C (func_089F9B74), the vectors +0x100
// (func_08C12060, freed whole), +0xF4 and +0xE8 (func_08BEEA84, storage freed), base func_0896BC0C; 432 bytes
// freed for `deleting`.
void destroy_panel_void(Game &game, u32 self, bool deleting) {
    put(game, self, methods_08CBC288);
    put(game, self + 56u, methods_08CBC4C0);
    GT_FRAME(0x20u);
    (void)func_089F9B74(game, self + 268u);
    (void)func_08C12060(game, word(game, self + 256u), word(game, self + 260u));
    if (const u32 data = word(game, self + 256u); data != 0u) (void)gt_libc_free(game, data);
    for (const auto [vector, scratch] : {std::pair{244u, 1u}, std::pair{232u, 0u}}) {
        (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
        if (const u32 data = word(game, self + vector); data != 0u)
            (void)free_memory(game, data);
    }
    func_0896BC0C(game, self);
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
// (func_08BE9D90).
void register_names(Game &game, u32 self, u32 base, u32 first) {
    GT_FRAME(0x50u);
    (void)call_address(game, base, {self});
    for (u32 node = call_address(game, first, {0u}).v0; node != 0u; node = word(game, node + 12u)) {
        (void)String_from_text(game, frame.at(4u), word(game, node), frame.at(2u));
        (void)String_copy(game, frame.at(16u), frame.at(4u));
        put(game, frame.at(20u), node);
        const u64 inserted = func_08BE9D90(game, self, frame.at(16u));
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
// read the source (func_08A9109C), names it with the string at `name` (String_assign on its record's +0x2C)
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
    (void)func_08A9109C(game, held, source);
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
    (void)func_08A9109C(game, held, source);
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

// The steps of a settings object (func_089AA658 of this): `apply(settings, this)` once func_089A717C — and,
// when `ready`, func_089A7120 — allow it.
void settings_step(Game &game, u32 self, bool ready, u32 apply, bool clear_flag) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_089AA658(game, address_of(local_0), self);
    const auto settings = [&] {
        const u32 object = local_0;
        null_check(game, object, text_08CA50AC);
        return object;
    };
    bool allowed = func_089A717C(game, settings()) != 0u;
    if (allowed && ready) allowed = func_089A7120(game, settings()) != 0u;
    if (allowed) {
        if (clear_flag) put8(game, self + 108u, 0u);
        (void)call_address(game, apply, {settings(), self});
    }
    gt_core_holder_destroy(game, &local_0);
}

void push_value(Game &game, u32 vector, u32 item) {
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        (void)func_08B8A03C(game, vector, end, item);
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
    answer_2 = func_08B1D7F0(game, a, b); result = answer_2;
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
    destructor_with_pair_void(game, self, methods_08CB9C78, methods_08CB9ED0, 280u, 0x08A0298Cu, 288u);
}

GT_FUNCTION(0x0880F634u, mRaceDisplayFace_destroy_and_free, Void, (Game &game, Ptr<mRaceDisplayFace> self)) {
    destructor_with_pair_void(game, self, methods_08CB97A8, methods_08CB99E0, 232u, 0x0896BC0Cu, 240u);
}

// func_088102A8(this, i): the effect +0x94, unless in mode 2 (func_089DDC94), is set up (mode 6 at +0xE8,
// two slots each by func_089DE054 / func_089DE1BC, a scale from the table +0x214 by its +0x8) by
// func_089DAEA0; then func_089DB078 gets entry i of that table (16 bytes from +0x300).
GT_FUNCTION(0x088102A8u, func_088102A8, Void, (Game &game, Ptr<Object_088102A8> self, u32 i)) {
    const Ptr<mImageShape> effect = self->f94;
    if (effect == 0u) return;
    {
        GT_FRAME(0x20u);
        if (func_089DDC94(game, effect) != 2u) {
            const Ptr<Object_088102A8_table> table = self->f214;
            const auto count = static_cast<u32>(trunc_word(table->f8));
            const Ptr<Vector4> entry = address_of(table->f300[2u - count]);
            const float y = hot::psp_mul(entry->w, table->f4);
            const float x = hot::psp_mul(entry->z, table->f0);
            effect->fE8 = 6u;
            (void)func_089DE054(game, effect, 2u);
            (void)func_089DE1BC(game, effect, 2u);
            (void)func_089DAEA0(game, effect, 0u, 0.0f, 0.0f, x, y);
        }
    }
    const Ptr<Object_088102A8_table> table = self->f214;
    const auto count = static_cast<u32>(trunc_word(table->f8));
    const Ptr<Vector4> entry = address_of(table->f300[i - (count - 1u)]);
    const float entry_x = entry->x;
    const float entry_w = entry->w;
    const float entry_y = entry->y;
    const float entry_z = entry->z;
    func_089DB078(game, effect, 0u, entry_x, entry_y, entry_z, entry_w);
}

// Destructors that release a member pair: mGadgetCondition_destroy_and_free / mGameCondition_destroy_and_free / mVoucher_destroy_and_free / mSaveDataUtilPSP_destroy_and_free (+0x14, base SlotObject_destroy,
// size 28), mRaceDisplayFace_destroy_and_free (+0xE8, base func_0896BC0C, size 240, two vtables), mRenderControl_destroy_and_free (+0x118, base func_08A0298C,
// size 288, two vtables).
GT_FUNCTION(0x08844C18u, mGadgetCondition_destroy_and_free, Void, (Game &game, Ptr<mGadgetCondition> self)) {
    destructor_with_pair_void(game, self, methods_08CBD788, 0u, 20u, 0x08A780B0u, 28u);
}

GT_FUNCTION(0x08845B38u, mGameCondition_destroy_and_free, Void, (Game &game, Ptr<mGameCondition> self)) {
    destructor_with_pair_void(game, self, methods_08CBD678, 0u, 20u, 0x08A780B0u, 28u);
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

// func_08865D1C(out): out = {a new 18096-byte object constructed by 0x08B907F8, the guarded static}.
GT_FUNCTION(0x08865D1Cu, func_08865D1C, Void, (Game &game, Ptr<Object_08860050> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0885DD70> created = static_cast<u32>(operator_new(game, 18096u));
        if (0x08B907F8u != 0u) (void)func_08B907F8(game, created);
        out->f0 = created;
    }
    guarded_static_object(game, &g_08D75228, &g_08D75260, methods_08CBF598);
    out->f4 = &g_08D75260;
}

// func_08888848(this, x, filter): apply_to_items with the virtuals +0x24, +0x28, +0xC.
GT_FUNCTION(0x08888848u, func_08888848, Void, (Game &game, Ptr<Object_088884F0> self, u32 x, Ptr<Object_08867D0C_1> filter)) {
    apply_to_items(game, self, x, filter, 36u, 40u, 12u);
}

// func_08888C18(this, x, filter): apply_to_items with the virtuals +0x2C (count), +0x30 (get), +0x14 (apply).
GT_FUNCTION(0x08888C18u, func_08888C18, Void, (Game &game, Ptr<Object_088884F0> self, u32 x, Ptr<Object_08867D0C_1> filter)) {
    apply_to_items(game, self, x, filter, 44u, 48u, 20u);
}

GT_FUNCTION(0x08889D90u, func_08889D90, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 20u, data_08C89A54);
}

GT_FUNCTION(0x08889E74u, func_08889E74, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 28u, data_08C89A5C);
}

// Member bindings (bind_member): func_08889F64 (+0x18, 0x08C89A64), func_08889E74 (+0x1C, 0x08C89A5C),
// func_08889D90 (+0x14, 0x08C89A54).
GT_FUNCTION(0x08889F64u, func_08889F64, Word, (Game &game, Ptr<Object_08889BB4> self, Ptr<Object_08889D90_1> out, Ptr<Object_08867D0C_1> target)) {
    return bind_member(game, self, out, target, 24u, data_08C89A64);
}

// func_0888A600(out): out = {a new 32-byte object (+0x1C = +0x18 = -1, the rest cleared), the guarded static}.
GT_FUNCTION(0x0888A600u, func_0888A600, Void, (Game &game, Ptr<Object_08889BB4> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBB988> created = static_cast<u32>(operator_new(game, 32u));
        created->f1C = 0xFFFFFFFFu;
        for (const u32 offset : {0u, 4u, 8u, 16u}) put(game, created + offset, 0u);
        created->f10.f8 = 0xFFFFFFFFu;
        out->f0 = pointer_cast<Object_08893280>(created);
    }
    guarded_static_object(game, &g_08D75E78, &g_08D75E84, methods_08CC1B48);
    out->f4 = pointer_cast<Object_08BBB6C8>(&g_08D75E84);
}

// func_08893A2C(out): out = {a new 33896-byte object constructed by 0x08893054, the guarded static}.
GT_FUNCTION(0x08893A2Cu, func_08893A2C, Void, (Game &game, Ptr<Object_08889BB4> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08892A7C_object> created = static_cast<u32>(operator_new(game, 33896u));
        if (0x08893054u != 0u) (void)func_08893054(game, pointer_cast<Object_08893054>(created));
        out->f0 = pointer_cast<Object_08893280>(created);
    }
    guarded_static_object(game, &g_08D75EA8, &g_08D75EB0, methods_08CC1D78);
    out->f4 = pointer_cast<Object_08BBB6C8>(&g_08D75EB0);
}

// func_08894098(dst, src) -> dst: copies 36 bytes from the object *src to the object *dst.
GT_FUNCTION(0x08894098u, func_08894098, Void, (Game &game, Ptr<Object_08894098> self, Ptr<Object_08894098_1> object)) {
    const u32 source = object->f0;
    const u32 target = self->f0;
    copy_block(game, target, source, 36u);
}

// func_08896EFC(dst, src): copies the 184 bytes of the objects (+0x0) of both.
GT_FUNCTION(0x08896EFCu, func_08896EFC, Void, (Game &game, Ptr<Object_08896EFC> self, Ptr<Object_0885ED58_3> object)) {
    const Ptr<Object_08896EFC_source> source = object->f0;
    const Ptr<Object_08896EFC_target> target = self->f0;
    copy_block(game, target, source, 140u);
    u32 tail[11];
    for (u32 k = 0u; k < 11u; ++k) tail[k] = source->f8C[k];
    target->fB4 = tail[10];
    for (u32 k = 0u; k < 10u; ++k) target->f8C[k] = tail[k];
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
    record->f0->fA4 = bswap32(negative & 255u);
}

GT_FUNCTION(0x08899564u, func_08899564, Word, (Game &game, Ptr<Object_08898FF8> self, u32 key, u32 x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08899564_r> r = object64_query(game, self, key);
    return r != 0u ? call_pointer(game, r->f0->f8, {r, x}).v0 : 0u;
}

// func_0889B6B0(const shared *source, shared *dest): as func_088FC2FC.
GT_FUNCTION(0x0889B6B0u, func_0889B6B0, Void, (Game &game, Ptr<Object_0889B6B0> source, Ptr<Object_0889B6B0_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->f4;
    const u32 object = source->f0;
    if (control != 0u) control->f4 += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->f4) {
        if (control != 0u) control->f4 += 1u;
        release_shared(game, dest->f4);
        dest->f4 = control;
    }
    release_shared(game, control);
}

// The element of this->ptr18 at index i (index): 0 / 0.0 without ptr18.
// func_088A3EB8 -> whether its byte at +0x10C is set; func_088A3F40 / func_088A3F10 -> its float at +0x3C / +0x24.
GT_FUNCTION(0x088A3EB8u, func_088A3EB8, Word, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->f18;
    u32 result = 0u;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3EB8_given>(element118(game, owner, index))->f10C != 0u ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088A3F10u, func_088A3F10, Float, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->f18;
    float result = 0.0f;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3F10_given>(element118(game, owner, index))->f24;
    }
    return result;
}

GT_FUNCTION(0x088A3F40u, func_088A3F40, Float, (Game &game, Ptr<Object_088A3654> self, u32 index)) {
    const Ptr<Car> owner = self->f18;
    float result = 0.0f;
    if (owner != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A3F40_given>(element118(game, owner, index))->f3C;
    }
    return result;
}

GT_FUNCTION(0x088A4570u, func_088A4570, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB560u);
}

GT_FUNCTION(0x088A45B0u, func_088A45B0, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB57Cu);
}

// func_088A45F0 / func_088A45B0 / func_088A4570(this, other) -> func_088AB598 / func_088AB57C / func_088AB560(the
// member +0x1E4, other's +0x1E4 or 0); 0 without the member.
GT_FUNCTION(0x088A45F0u, func_088A45F0, Word, (Game &game, Ptr<Object_088A3654> self, Ptr<Object_088A4570_1> a1)) {
    return forward_pair_484(game, self, a1, 0x088AB598u);
}

// func_088A747C(this) -> the object's (+0x0) big-endian word +0x4.
GT_FUNCTION(0x088A747Cu, func_088A747C, Word, (Game &game, Ptr<Object_088A6F74> scene)) {
    return bswap32(scene->f0->f4.f0);
}

GT_FUNCTION(0x088A91A0u, func_088A91A0, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
    u32 result = 49u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_089554C8(game, source);
        switch (SourceResult::Value) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A91F4u, func_088A91F4, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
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

GT_FUNCTION(0x088A9264u, func_088A9264, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_0895589C(game, source);
        switch (SourceResult::NonZero) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

GT_FUNCTION(0x088A929Cu, func_088A929C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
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

GT_FUNCTION(0x088A92D0u, func_088A92D0, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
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

GT_FUNCTION(0x088A930Cu, func_088A930C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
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

GT_FUNCTION(0x088A9344u, func_088A9344, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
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

// Queries on the source at +0xC: func_088A937C (func_08955208, else 0), func_088A9344 / func_088A930C /
// func_088A9264 / func_088A91F4 (whether func_08955894 / func_08955888 / func_0895589C / func_0895541C
// is set, else 0), func_088A92D0 (whether func_0895587C is 2, else 0), func_088A929C (func_08955760,
// else 1), func_088A91A0 (func_089554C8, else 49).
GT_FUNCTION(0x088A937Cu, func_088A937C, Word, (Game &game, Ptr<Object_08899D84> self)) {
    const Ptr<Car> source = self->fC;
    u32 result = 0u;
    if (source != 0u) {
        GT_FRAME(0x10u);
        const u32 value = func_08955208(game, source);
        switch (SourceResult::Value) {
        case SourceResult::Value: result = value; break;
        case SourceResult::NonZero: result = value != 0u ? 1u : 0u; break;
        case SourceResult::IsTwo: result = value == 2u ? 1u : 0u; break;
        }
    }
    return result;
}

// Through this->ptr8 (its +0xC owner) and the index at this->+4:
// func_088A96FC -> the element's float at +0x54 (0.0 without ptr8).
GT_FUNCTION(0x088A96FCu, func_088A96FC, Float, (Game &game, Ptr<Object_088A95A4> self)) {
    const Ptr<Object_088A95A4_result> ptr = self->f8;
    float result = 0.0f;
    if (ptr != 0u) {
        GT_FRAME(0x10u);
        result = Ptr<Object_088A96FC_given>(element118(game, ptr->fC, self->f4))->f54;
    }
    return result;
}

// func_088A97A0(this, float out[4]) -> the element's floats at +0x100, +0x104, +0x108 and +0x30.
GT_FUNCTION(0x088A97A0u, func_088A97A0, Void, (Game &game, Ptr<Object_088A95A4> self, Ptr<Object_088A97A0_1> out)) {
    const Ptr<Object_088A95A4_result> ptr = self->f8;
    if (ptr == 0u) return;
    GT_FRAME(0x10u);
    const Ptr<Object_088A97A0_e> e = element118(game, ptr->fC, self->f4);
    out->f0 = e->f100;
    out->f4 = e->f104;
    out->f8 = e->f108;
    out->fC = e->f30;
}

// func_0889B6B0 with other constants:
GT_FUNCTION(0x088AB02Cu, func_088AB02C, Void, (Game &game, Ptr<Object_088AB02C> source, Ptr<Object_088AB02C_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->f4;
    const u32 object = source->f0;
    if (control != 0u) control->f4 += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->f4) {
        if (control != 0u) control->f4 += 1u;
        release_shared(game, dest->f4);
        dest->f4 = control;
    }
    release_shared(game, control);
}

// Entries of the 1088-byte table at +0x10: func_088AF28C(this, i) -> &entry i; func_088AF2E0 /
// func_088AF2C8(this, i) -> func_088AD76C / func_088AD9B8(&entry i, the byte offset).
GT_FUNCTION(0x088AF28Cu, func_088AF28C, Word, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    return entry_1088(game, self, index);
}

GT_FUNCTION(0x088AF2C8u, func_088AF2C8, Void, (Game &game, Ptr<Object_088AF0F8> layer, u32 index, float value_a, float value_b, float value_c, float value_d, float value_e, float value_f)) {
    const Ptr<Object_088AB45C> entry = entry_1088(game, layer, index);
    func_088AD9B8(game, entry, value_a, value_b, value_c, value_d, value_e, value_f);
}

GT_FUNCTION(0x088AF2E0u, func_088AF2E0, Void, (Game &game, Ptr<Object_088AF0F8> self, u32 index)) {
    const Ptr<Object_088AB45C> entry = entry_1088(game, self, index);
    func_088AD76C(game, entry);
}

// func_088CB53C(const float rgba[4]) -> the colour packed as 0xAABBGGRR (channel_byte each).
GT_FUNCTION(0x088CB53Cu, func_088CB53C, Word, (Game &game, Ptr<Vector4> rgba)) {
    const u32 red = channel_byte(rgba->x);
    const u32 green = channel_byte(rgba->y);
    const u32 blue = channel_byte(rgba->z);
    const u32 alpha = channel_byte(rgba->w);
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

// Big-endian fields of *holder: func_088D5D34 (the word at +0x20), race_parameter::race_limit_laps / race_parameter::race_limit_minute (the
// halfwords at +0xC / +0xE), race_parameter::complete_type (the signed halfword at +0x8).
GT_FUNCTION(0x088D5D34u, func_088D5D34, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> object = self->f0;
    return bswap32(object->f20);
}

// func_088D5E80(this) -> the object's (+0x0) big-endian 64-bit value +0x28 (low word in v0, high in v1).
GT_FUNCTION(0x088D5E80u, func_088D5E80, DoubleWord, (Game &game, Ptr<Object_08861CB0_1> self)) {
    const Ptr<Object_088D5AA8_result> object = self->f0;
    return pair(bswap32(object->f2C), bswap32(object->f28));
}

// func_088D636C(this, i) -> the big-endian signed halfword i of func_088D4D88(this, i)'s table, or i
// itself when there is none or race_parameter::start_type(this) is 2.
GT_FUNCTION(0x088D636Cu, func_088D636C, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 i)) {
    GT_FRAME(0x10u);
    const Ptr<u16> table = func_088D4D88(game, self);
    const u32 mode = RaceParameter_start_type(game, self);
    u32 result = i;
    if (mode != 2u && table != 0u)
        result = static_cast<u32>(static_cast<s32>(bswap32(table[i])) >> 16);
    return result;
}

GT_FUNCTION(0x088DAD14u, func_088DAD14, Void, (Game &game, Ptr<Object_088DAD14> self, u32 seconds)) {
    self->f40 = static_cast<u32>(trunc_word(hot::psp_mul(unsigned_to_float(seconds), std::bit_cast<float>(0x426FC28Fu))));
}

// func_088DAD54 / func_088DAD14(this, n): the unsigned n times 59.9... (0x426FC28F) truncated to a word, stored at +0x4C /
// +0x40.
GT_FUNCTION(0x088DAD54u, func_088DAD54, Void, (Game &game, Ptr<Object_088DAD54> self, u32 seconds)) {
    self->f4C = static_cast<u32>(trunc_word(hot::psp_mul(unsigned_to_float(seconds), std::bit_cast<float>(0x426FC28Fu))));
}

GT_FUNCTION(0x088E7178u, func_088E7178, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->f8 != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7178_given>(link_slot(game, link))->f14;
    }
    return value;
}

GT_FUNCTION(0x088E71B0u, func_088E71B0, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->f8 != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E71B0_given>(link_slot(game, link))->f74;
    }
    return value;
}

GT_FUNCTION(0x088E7380u, func_088E7380, Word, (Game &game, Ptr<Object_088E70C0> owner)) {
    u32 answer = 0u;
    {
        const Ptr<Object_088E70C0> link = owner;
        u32 value = 0u;
        if (link->f8 != 0u) {
            GT_FRAME(0x10u);
            value = Ptr<Object_088E7380_given>(link_slot(game, link))->f198;
        }
        answer = value;
    }
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E73BCu, func_088E73BC, Word, (Game &game, Ptr<Object_088E70C0> owner)) {
    u32 answer = 0u;
    {
        const Ptr<Object_088E70C0> link = owner;
        u32 value = 0u;
        if (link->f8 != 0u) {
            GT_FRAME(0x10u);
            value = Ptr<Object_088E73BC_given>(link_slot(game, link))->f199;
        }
        answer = value;
    }
    return answer != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088E7468u, func_088E7468, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->f8 != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7468_given>(link_slot(game, link))->f3C;
    }
    return value;
}

GT_FUNCTION(0x088E7568u, func_088E7568, Word, (Game &game, Ptr<Object_088E70C0> link)) {
    u32 value = 0u;
    if (link->f8 != 0u) {
        GT_FRAME(0x10u);
        value = Ptr<Object_088E7568_given>(link_slot(game, link))->f26;
    }
    return value;
}

GT_FUNCTION(0x088E7EBCu, func_088E7EBC, Void, (Game &game, Ptr<Object_088E7E94> self, u32 index)) {
    self->f2B8 = index;
    if (const Ptr<Object_088E7EBC_mirror> mirror = mirror_target(game, self); mirror != 0u)
        mirror->f3C = static_cast<u8>(index);
}

// Mirrored setters (as func_088E8A44): func_088E8A24(this, x) (+0x2E0, mirrored at +0x30) and
// func_088E7EBC(this, x) (+0x2B8, mirrored as a byte at +0x3C).
GT_FUNCTION(0x088E8A24u, func_088E8A24, Void, (Game &game, Ptr<Object_088E7E94> self, u32 value)) {
    self->f2E0 = value;
    if (const Ptr<Object_088E8A24_mirror> mirror = mirror_target(game, self); mirror != 0u) mirror->f30 = value;
}

// func_088F2728(this): vtable 0x08CC3B48u, +0x4 = 0, +0x8 = a new 2512-byte object constructed by 0x088F1BB8, +0xC = the guarded static.
GT_FUNCTION(0x088F2728u, func_088F2728, Void, (Game &game, Ptr<Object_088F1C40> self)) {
    self->f0 = methods_08CC3B48;
    self->f4 = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F1B60> created = static_cast<u32>(operator_new(game, 2512u));
        (void)func_088F1BB8(game, created);
        self->f8.f0 = pointer_cast<Object_088F1AC4>(created);
    }
    guarded_static_object(game, data_08D76008, data_08D76010, methods_08CC3B78);
    self->fC = data_08D76010;
}

// func_088F2AF8(this): vtable 0x08CC3BF8u, +0x4 = 0, +0x8 = a new 448-byte object constructed by 0x088F2C60, +0xC = the guarded static.
GT_FUNCTION(0x088F2AF8u, func_088F2AF8, Void, (Game &game, Ptr<Object_088F27F0> self)) {
    self->f0 = methods_08CC3BF8;
    self->f4 = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F2BA8> created = static_cast<u32>(operator_new(game, 448u));
        (void)func_088F2C60(game, created);
        self->f8.f0 = created;
    }
    guarded_static_object(game, data_08D76018, data_08D76074, methods_08CC3C28);
    self->fC = data_08D76074;
}

// func_088F93EC(this, out): two (unaligned) words +0x24 and +0x28 copied to out and out + 4.
GT_FUNCTION(0x088F93ECu, func_088F93EC, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 out)) {
    const u32 first = load_unaligned32(game, self + 36u);
    store_unaligned32(game, out, first);
    const u32 second = load_unaligned32(game, self + 40u);
    store_unaligned32(game, out + 4u, second);
    return out + 8u;  // the original's address arithmetic leaves out + 8 in v0
}

// func_088FC2FC(const shared *source, shared *dest): shared-pointer assignment through a temporary copy (use
// count +0x4 of the control block; release_shared for the old and the temporary).
GT_FUNCTION(0x088FC2FCu, func_088FC2FC, Void, (Game &game, Ptr<Object_088FC2FC> source, Ptr<Object_088FC2FC_1> dest)) {
    const Ptr<Object_0889B6B0_control> control = source->f4;
    const u32 object = source->f0;
    if (control != 0u) control->f4 += 1u;
    dest->f0 = object;
    GT_FRAME(0x10u);
    if (control != dest->f4) {
        if (control != 0u) control->f4 += 1u;
        release_shared(game, dest->f4);
        dest->f4 = control;
    }
    release_shared(game, control);
}

// func_08907694(table, key) -> the second (big-endian) word of the first 32-byte entry whose first word is key, for
// a table whose (big-endian) self pointer +0x4 is itself; entries start at the pointer +0x14, count +0x10.
GT_FUNCTION(0x08907694u, func_08907694, Word, (Game &game, Ptr<Object_08907694> table, u32 key)) {
    if (table != bswap32(table->f4)) return 0u;
    const auto count = static_cast<s32>(bswap32(table->f10));
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08907694_entry> entry = (static_cast<u32>(i) << 5) + bswap32(table->f14);
        if (bswap32(entry->f0) == key) {
            return bswap32(entry->f4);
        }
    }
    return 0u;
}

// func_08907694 with other constants:
GT_FUNCTION(0x08907730u, func_08907730, Word, (Game &game, Ptr<Object_08907730> table, u32 key)) {
    if (table != bswap32(table->f4)) return 0u;
    const auto count = static_cast<s32>(bswap32(table->f18));
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08907730_entry> entry = (static_cast<u32>(i) << 5) + bswap32(table->f1C);
        if (bswap32(entry->f0) == key) {
            return bswap32(entry->f4);
        }
    }
    return 0u;
}

// func_08909FC8(this, const shared_ptr *b, const shared_ptr *a): this's two shared pointers take a (+0x0)
// and b (+0x8); with b's object, func_08AF98F0(it, a's object) and func_08AF9010(it, 0).
GT_FUNCTION(0x08909FC8u, func_08909FC8, Void, (Game &game, Ptr<Object_08909FC8> self, Ptr<Object_08909FC8_1> b, Ptr<Object_08909FC8_1> a)) {
    {
        GT_FRAME(0x20u);
        assign_shared(game, self, a);
        assign_shared(game, self + 8u, b);
        if (self->f8 == 0u) return;
        (void)func_08AF98F0(game, self->f8, self->f0);
    }
    func_08AF9010(game, self->f8);
}

// func_08910FA0(out): out = {a new 24-byte object constructed by 0x08910EE0, the guarded static}.
GT_FUNCTION(0x08910FA0u, func_08910FA0, Void, (Game &game, Ptr<Object_08910FA0> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08910EE0> created = static_cast<u32>(operator_new(game, 24u));
        if (0x08910EE0u != 0u) (void)func_08910EE0(game, created);
        out->f0 = created;
    }
    guarded_static_object(game, table_08D769F8, &g_08D76A00, methods_08CC57C8);
    out->f4 = &g_08D76A00;
}

// func_08911D88(this, shared *slot): fills an empty shared pointer (+0x0 null) from func_08AB86C0(this),
// taking a reference to the new control block and dropping the old one (release_shared).
GT_FUNCTION(0x08911D88u, func_08911D88, Void, (Game &game, Ptr<Object_08911D88> self, Ptr<Object_08911D88_1> slot)) {
    const Ptr<Object_08911D88_answer> answer = slot->f0;   // v0 holds the slot's word, then the new object, then what the releases leave
    if (answer != 0u) return;
    GT_FRAME(0x20u);
    (void)func_08AB86C0(game, frame.at(0u), self);
    const Ptr<Object_08911D88_answer> answer_2 = word(game, frame.at(0u));
    slot->f0 = answer_2;
    Ptr<Object_08911D88_control> control = word(game, frame.at(4u));
    if (control != slot->f4) {
        if (control != 0u) {
            control->f4 += 1u;
        }
        release_shared_v0(game, slot->f4);
        slot->f4 = control;
        control = word(game, frame.at(4u));
    }
    release_shared_v0(game, control);
}

// func_0892ED70(this) -> whether the record (key +0x40, fetch_record) was found: with its flag (+0x25) set,
// a table built by func_0892E51C is sampled (func_089494D4 at row 10 x byte +0x122) into the twelve
// halfwords at +0x108.
GT_FUNCTION(0x0892ED70u, func_0892ED70, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x700u);
    GT_LOCAL(Object_088A6068_1, local_48, 0x48u);
    if (!fetch_record(game, self, 64u, frame.at(24u))) {
        return 0u;
    }
    if (u8_at(game, frame.at(61u)) != 0u) {
        (void)func_0892E51C(game, self, &local_48);
        (void)func_089494D4(game, pointer_cast<Object_0893C2C0>(&local_48), u8_at(game, self + 290u) * 10u, frame.at(0u), 1u);
        for (u32 i = 0; i < 24u; i += 2u) put16(game, self + 264u + i, static_cast<u16>(u16_at(game, frame.at(i))));
    }
    return 1u;
}

// func_089338C4(this) -> as func_08933EB0 for the record keyed by +0x40: its twelve halves copied to
// +0x108..+0x11E and two colours (+0x120 / +0x124 as a half, +0x122 as a byte).
GT_FUNCTION(0x089338C4u, func_089338C4, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 64u);
    const u32 high = word(game, self + 68u);
    GT_FRAME(0x40u);
    if (func_089368DC(game, SpecDB_instance(game), 0u, low, high) == 0u) {
        return 0u;
    }
    const u32 record = frame.at(0u);
    (void)func_08936584(game, SpecDB_instance(game), 0u, low, high, record);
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

GT_FUNCTION(0x089339D4u, func_089339D4, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 56u, frame.at(0u))) {
        return 0u;
    }
    auto byte_at = [&](u32 at) { return u8_at(game, frame.at(at)); };
    put8(game, self + 294u, static_cast<u8>(func_089324EC(game, self, byte_at(18u), byte_at(20u), byte_at(19u))));
    return 1u;
}

GT_FUNCTION(0x08933B0Cu, func_08933B0C, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 120u, frame.at(0u))) {
        return 0u;
    }
    auto byte_at = [&](u32 at) { return u8_at(game, frame.at(at)); };
    put8(game, self + 297u, static_cast<u8>(func_089324EC(game, self, byte_at(13u), byte_at(15u), byte_at(14u))));
    put8(game, self + 298u, static_cast<u8>(func_089324EC(game, self, byte_at(16u), byte_at(18u), byte_at(17u))));
    return 1u;
}

// Records of the store (fetch_record), unpacked: func_08933BB4 (key +0xA8: bytes +0xA..+0xF into
// +0x12B..+0x130), func_08933B0C (+0x78: two func_089324EC lookups into +0x129 / +0x12A), func_08933A64
// (+0x20: +0x127 / +0x128), func_089339D4 (+0x38: +0x126).
GT_FUNCTION(0x08933BB4u, func_08933BB4, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    GT_FRAME(0x30u);
    if (!fetch_record(game, self, 168u, frame.at(0u))) {
        return 0u;
    }
    put8(game, self + 304u, static_cast<u8>(u8_at(game, frame.at(15u))));
    for (u32 i = 0; i < 5u; ++i) put8(game, self + 299u + i, static_cast<u8>(u8_at(game, frame.at(10u + i))));
    return 1u;
}

// func_08933EB0(this) -> whether the record keyed by +0x50 (64-bit) exists in the table SpecDB_instance
// gives (func_089368DC); then its six colours (func_08936584 fills a local) stored as bytes +0x148..+0x14D.
GT_FUNCTION(0x08933EB0u, func_08933EB0, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    const u32 low = word(game, self + 80u);
    const u32 high = word(game, self + 84u);
    GT_FRAME(0x30u);
    if (func_089368DC(game, SpecDB_instance(game), 0u, low, high) == 0u) {
        return 0u;
    }
    (void)func_08936584(game, SpecDB_instance(game), 0u, low, high, frame.at(0u));
    u32 offset = 328u;
    for (const u32 at : {4u, 16u, 8u, 20u, 12u, 24u})
        put8(game, self + offset++, static_cast<u8>(static_cast<u8>((colour_from(game, self, frame.at(at))))));
    return 1u;
}

// func_0893AF20(this, u16 *out) -> as func_0893B058 with the row's first curve (+0x4..+0x10, the load
// factor from +0x0 and the record's +0x67C): out = the curve at |speed| as an unsigned half, the limit
// capped at +0x14.
GT_FUNCTION(0x0893AF20u, func_0893AF20, Float, (Game &game, Ptr<Car> self, Ptr<u16> out)) {
    u32 pick;
    {
        GT_FRAME(0x10u);
        pick = func_08946708(game);
    }
    const Ptr<Object_0893AF20_row> row = &g_08CF2990 + pick * 52u;
    const Ptr<CarState> state = self->state;
    const float scale = self->record->f13FC;
    float speed = state->speed;
    const float weighted = hot::psp_mul(hot::psp_mul(row->f0, scale), speed);
    const float damping = hot::psp_mul(row->f18, state->f67C);
    float limit = hot::psp_mul(hot::psp_mul(speed, weighted), 1.0f - damping);
    if (speed < 0.0f) speed = -speed;
    const float low_key = row->f4;
    float value;
    if (speed < low_key) {
        value = row->fC;
    } else if (const float high_key = row->f8; high_key < speed) {
        value = row->f10;
    } else {
        const float low = row->fC, high = row->f10;
        value = low + hot::psp_mul(speed - low_key, high - low) / (high_key - low_key);
    }
    auto converted = static_cast<u32>(trunc_word(value));
    if (2147483648.0f <= value) converted = static_cast<u32>(trunc_word(value - 2147483648.0f)) | 0x80000000u;
    *out = static_cast<u16>(converted);
    if (const float cap = row->f14; cap < limit) limit = cap;
    return limit;
}

// *flag_out = the word at 0x08D6950C; *scaled_out = 50 or (flag clear) 80 times a level 2..4 from the car record's +0x1360
// (1.1 x / 22.22, truncated, + 1); *hundreds_out = 100 x byte +0x140C; *thousands_out = 1000 x byte +0x140D.
GT_FUNCTION(0x0893C320u, func_0893C320, Void, (Game &game, Ptr<Car> car, Ptr<Object_0893C320_1> flag_out, Ptr<u32> scaled_out, Ptr<u32> hundreds_out, Ptr<Object_0893C320_4> thousands_out)) {
    const Ptr<CarRecord> record = car->record;
    const u32 flag = g_08D6950C->f0;
    flag_out->f0 = flag;
    const float scaled = hot::psp_mul(record->f1360, std::bit_cast<float>(0x3F8CCCCDu)) / std::bit_cast<float>(0x41B1C71Du);
    auto level = static_cast<s32>(static_cast<u32>(trunc_word(scaled)) + 1u);
    level = std::min(level, 4);
    if (level < 2) level = 2;
    const auto clamped_level = static_cast<u32>(level);
    *scaled_out = flag != 0u ? clamped_level * 50u : clamped_level * 80u;
    *hundreds_out = record->f140C * 100u;
    const u32 thousands = record->f140D * 1000u;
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

GT_FUNCTION(0x089559D0u, func_089559D0, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x108u, 0x18u, true);
}

GT_FUNCTION(0x08955BC0u, func_08955BC0, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0xB8u, 0x0893C780u, 0x14u);
}

GT_FUNCTION(0x08955C44u, func_08955C44, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0xA8u, 0x0893C780u, 0x10u);
}

GT_FUNCTION(0x08955CC8u, func_08955CC8, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x88u, 0x08955300u, 0x20u);
}

GT_FUNCTION(0x08955D4Cu, func_08955D4C, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x68u, 0x08955300u, 0x1Cu);
}

GT_FUNCTION(0x08955DD0u, func_08955DD0, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x58u, 0x08955300u, 0x10u);
}

// Indexed progress blends: func_08955E54 (+0x78 / func_08955300 +0xC), func_08955DD0 (+0x58 / +0x10),
// func_08955D4C (+0x68 / +0x1C), func_08955CC8 (+0x88 / +0x20), func_08955C44 (+0xA8 / func_0893C780
// +0x10), func_08955BC0 (+0xB8 / +0x14).
GT_FUNCTION(0x08955E54u, func_08955E54, Float, (Game &game, Ptr<Car> car, u32 index, float progress_offset)) {
    return blend_indexed(game, car, index, progress_offset, 0x78u, 0x08955300u, 0xCu);
}

GT_FUNCTION(0x08955ED8u, func_08955ED8, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x30u, 0x14u, true);
}

GT_FUNCTION(0x08955F44u, func_08955F44, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x2Cu, 0x10u, true);
}

// Progress blends (see blend_by_progress): func_08955FB0 (+0x28 / record +0xC), func_08955F44 (+0x2C /
// +0x10), func_08955ED8 (+0x30 / +0x14), func_089559D0 (+0x108 / +0x18), and against the owner's
// +0x704 / +0x70C / +0x708: func_08956408 (+0x3C), func_089563A0 (+0x44), func_08956338 (+0x40).
GT_FUNCTION(0x08955FB0u, func_08955FB0, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x28u, 0xCu, true);
}

GT_FUNCTION(0x08956338u, func_08956338, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x40u, 0x708u, false);
}

GT_FUNCTION(0x089563A0u, func_089563A0, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x44u, 0x70Cu, false);
}

GT_FUNCTION(0x08956408u, func_08956408, Float, (Game &game, Ptr<Car> self, float f0)) {
    return blend_by_progress(game, self, f0, 0x3Cu, 0x704u, false);
}

// func_0896418C with other constants:
GT_FUNCTION(0x08964154u, func_08964154, Word, (Game &game, u32 destination, u32 source)) {
    constexpr u32 kDefaultVec4 = data_08C8B5A4;
    copy_words(game, destination, kDefaultVec4);
    vfpu::load_column(game.rt, game.ctx, 0u, 0u, source);  // lv.q C000 after the default is stored (from may be to)
    copy_words(game, destination, source);
    return kDefaultVec4;
}

// func_0896418C(vec4 *to, const vec4 *from): stores the default value, then *from, into *to.
GT_FUNCTION(0x0896418Cu, func_0896418C, Void, (Game &game, u32 destination, u32 source)) {
    constexpr u32 kDefaultVec4 = data_08C8B5A4;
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

GT_FUNCTION(0x08966250u, func_08966250, Void, (Game &game, Ptr<Object_08965BE0> self, u32 on_word)) {
    allowed_bit_void(game, self, on_word, 11u);
}

GT_FUNCTION(0x089662A4u, func_089662A4, Void, (Game &game, Ptr<Object_08965BE0> self, u32 on_word)) {
    allowed_bit_void(game, self, on_word, 10u);
}

// func_089663BC(this, on): as func_089662F8 with bits 6 and 8.
GT_FUNCTION(0x089663BCu, func_089663BC, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_pair(game, self, on_word, 64u, 256u);
}

GT_FUNCTION(0x08966480u, func_08966480, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_bit(game, self, on_word, 7u);
}

// Guarded setters on the object at +0x80: bits 6 / 7 / 10 of +0x30 (func_089665BC / func_08966480 /
// func_089662A4), the halfwords +0x2A / +0x28 (func_08966A70 / func_08966AC8).
GT_FUNCTION(0x089665BCu, func_089665BC, Word, (Game &game, Ptr<Object_08808D54> self, u32 on_word)) {
    return allowed_bit(game, self, on_word, 6u);
}

GT_FUNCTION(0x089666F8u, func_089666F8, Word, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    return allowed_field(game, self, value, 4u, 3u, true);
}

GT_FUNCTION(0x08966758u, func_08966758, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_field_void(game, self, value, 3u, 1u, true);
}

GT_FUNCTION(0x089667B8u, func_089667B8, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_field_void(game, self, value, 2u, 1u, true);
}

// More guarded setters on the object at +0x80: halfwords +0x2E / +0x2C (func_089669C0 / func_08966A18),
// the 2-bit field at bit 4 (func_089666F8) and bits 3 / 2 (func_08966758 / func_089667B8) when they
// change, bit 11 (func_08966250).
GT_FUNCTION(0x089669C0u, func_089669C0, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Eu);
}

GT_FUNCTION(0x08966A18u, func_08966A18, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Cu);
}

GT_FUNCTION(0x08966A70u, func_08966A70, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x2Au);
}

GT_FUNCTION(0x08966AC8u, func_08966AC8, Void, (Game &game, Ptr<Object_08965BE0> self, u32 value)) {
    allowed_half(game, self, value, 0x28u);
}

GT_FUNCTION(0x08969064u, func_08969064, Word, (Game &game, Ptr<Object_08969064> self, Ptr<Object_08969064_1> source)) {
    return set_transform_part(game, self, source, 0x10u, 2u);
}

// Transform parts (set_transform_part): func_089690E4 (+0x0, flag 1), func_08969064 (+0x10, flag 2).
GT_FUNCTION(0x089690E4u, func_089690E4, Void, (Game &game, Ptr<Object_089690E4> self, Ptr<Object_089690E4_1> source)) {
    set_transform_part_void(game, self, source, 0x0u, 1u);
}

GT_FUNCTION(0x0896B260u, func_0896B260, Void, (Game &game, Ptr<Object_0896B260> out, Ptr<Object_08808D54> x)) {
    scaled_size(game, out, x, 0u);
}

// Scaled sizes (scaled_size): func_0896B410 (factors +0x10), func_0896B260 (+0x0).
GT_FUNCTION(0x0896B410u, func_0896B410, Void, (Game &game, Ptr<Object_0896B260> out, Ptr<Object_08808D54> x)) {
    scaled_size(game, out, x, 16u);
}

// func_0896BC0C(this): destructor — two vtables, func_08965B78(+0x80), func_08968F98(+0xD0), the string
// +0xCC released, the member +0xA0, Class_08CCEF10_destroy(this + 0x84), then func_089BBAC8(this).
GT_FUNCTION(0x0896BC0Cu, func_0896BC0C, Word, (Game &game, Ptr<mWidget> self)) {
    self->f0 = methods_08CB92F8;
    self->f38 = methods_08CB9530;
    {
        GT_FRAME(0x20u);
        (void)func_08965B78(game, self->f80);
        (void)func_08968F98(game, self->fD0);
    }
    release_string(game, self->fCC);
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, address_of(self->fA0));
    (void)Class_08CCEF10_destroy(game, address_of(self->f84));
    return func_089BBAC8(game, pointer_cast<mNode>(self));
}

// func_08970758(this, visitor): the property +0xB4 (descriptor vtable 0x08CCDA08).
GT_FUNCTION(0x08970758u, func_08970758, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 180u);
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x089707F8u, func_089707F8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 172u);
}

GT_FUNCTION(0x08970898u, func_08970898, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 164u);
}

GT_FUNCTION(0x089709D8u, func_089709D8, Void, (Game &game, Ptr<Object_089709D8> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(15u << 4u)) | ((value & 15u) << 4u);
}

GT_FUNCTION(0x08970EFCu, func_08970EFC, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966AC8(game, self, value);
}

GT_FUNCTION(0x08970FB4u, func_08970FB4, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966A70(game, self, value);
}

GT_FUNCTION(0x0897106Cu, func_0897106C, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966A18(game, self, value);
}

// Property readers: int → func_08971124 (func_089669C0), func_0897134C (func_089666F8), func_0897106C
// (func_08966A18); byte → func_08971FD0 (func_08966758), func_08971AC0 (func_08966250); into flag bits —
// func_089BE1B0 (+0x60, 3), func_0897188C (+0xE0, 23), func_089A6394 (+0x138, 4).
GT_FUNCTION(0x08971124u, func_08971124, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089669C0(game, self, value);
}

GT_FUNCTION(0x0897134Cu, func_0897134C, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089666F8(game, self, value);
}

GT_FUNCTION(0x08971404u, func_08971404, Void, (Game &game, Ptr<Object_08971404> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(15u << 8u)) | ((value & 15u) << 8u);
}

// Property readers into flag bits (offset, bit): func_089717D0 (+0xE0, 14), func_08972938 (+0xE0, 17),
// func_08972594 (+0xE0, 12), func_08A10E90 (+0x60, 17), func_08A11008 (+0x60, 16); four-bit fields from int
// properties: func_08971404 (+0xE0 bits 8-11), func_089709D8 (+0xE0 bits 4-7).
GT_FUNCTION(0x089717D0u, func_089717D0, Void, (Game &game, Ptr<Object_089717D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 14u)) | ((value & 1u) << 14u);
}

GT_FUNCTION(0x0897188Cu, func_0897188C, Void, (Game &game, Ptr<Object_0897188C> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 23u)) | ((value & 1u) << 23u);
}

GT_FUNCTION(0x08971AC0u, func_08971AC0, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966250(game, self, value);
}

GT_FUNCTION(0x08971B78u, func_08971B78, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089662A4(game, self, value);
}

GT_FUNCTION(0x08971C30u, func_08971C30, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089662F8(game, self, value);
}

GT_FUNCTION(0x08971CE8u, func_08971CE8, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089663BC(game, self, value);
}

GT_FUNCTION(0x08971DA0u, func_08971DA0, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966480(game, self, value);
}

GT_FUNCTION(0x08971E58u, func_08971E58, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089665BC(game, self, value);
}

GT_FUNCTION(0x08971FD0u, func_08971FD0, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966758(game, self, value);
}

GT_FUNCTION(0x08972088u, func_08972088, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089667B8(game, self, value);
}

GT_FUNCTION(0x08972140u, func_08972140, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966818(game, self, value);
}

// Property reads (read_property / read_property_bits): func_089721F8 (a byte -> func_08966878(this, byte)), func_08A0E61C (a word of the
// property vtable 0x08CCD978 -> func_08A0D4F8(this, word)); bits of the word +0x138: func_089A60A4 (bit 8), func_089A6450 (bit 3),
// func_089A650C (bit 2); of the word +0x14C: func_089D4124 (bit 2), func_089D429C (bit 0); of +0x140: func_089DF398 (bit 4); floats stored
// at +0x74 (func_08973134) and +0x70 (func_089731F4).
GT_FUNCTION(0x089721F8u, func_089721F8, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08966878(game, self, value);
}

GT_FUNCTION(0x089722B0u, func_089722B0, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_089689C8(game, self, value);
}

// Property readers (read_property) applied by a setter: bytes — func_08972368 (func_0896A7B0), func_08971E58
// (func_089665BC), func_08971CE8 (func_089663BC), func_08971DA0 (func_08966480), func_08971B78
// (func_089662A4), func_08972708 (func_0896601C), func_08971C30 (func_089662F8); ints — func_08970FB4
// (func_08966A70), func_08970EFC (func_08966AC8); floats — func_08972CC0 (func_08966204), func_08972C08
// (func_089661B8).
GT_FUNCTION(0x08972368u, func_08972368, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_0896A7B0(game, self, value);
}

GT_FUNCTION(0x08972594u, func_08972594, Void, (Game &game, Ptr<Object_08972594> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 12u)) | ((value & 1u) << 12u);
}

GT_FUNCTION(0x08972708u, func_08972708, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_0896601C(game, self, value);
}

// Property readers: func_0897287C (byte into +0xE0 bit 24), func_089722B0 (byte, func_089689C8).
GT_FUNCTION(0x0897287Cu, func_0897287C, Void, (Game &game, Ptr<Object_0897287C> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 24u)) | ((value & 1u) << 24u);
}

GT_FUNCTION(0x08972938u, func_08972938, Void, (Game &game, Ptr<Object_08972938> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fE0;
    self->fE0 = (flags & ~(1u << 17u)) | ((value & 1u) << 17u);
}

GT_FUNCTION(0x08972C08u, func_08972C08, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_089661B8(game, self, std::bit_cast<float>(value));
}

GT_FUNCTION(0x08972CC0u, func_08972CC0, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_08966204(game, self, std::bit_cast<float>(value));
}

GT_FUNCTION(0x08972D78u, func_08972D78, Void, (Game &game, Ptr<Object_08972D78> self, Ptr<Object_08970758_1> visitor)) {
    self->fC8 = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08972FB4u, func_08972FB4, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->f7C = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

// Float properties stored then refreshed (func_08966040(this, 0)): func_08973074 (+0x78), func_08972FB4 (+0x7C).
GT_FUNCTION(0x08973074u, func_08973074, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->f78 = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x08973134u, func_08973134, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->f74 = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    (void)func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x089731F4u, func_089731F4, Void, (Game &game, Ptr<Object_089731F4> self, u32 visitor)) {
    self->f70 = read_property(game, visitor, methods_08CCD9F0, false);
    GT_FRAME(0x30u);
    (void)func_08966040(game, pointer_cast<Object_08966040>(self), 0u);
}

GT_FUNCTION(0x089732B4u, func_089732B4, Void, (Game &game, Ptr<mComposite> self, Ptr<Object_08970758_1> visitor)) {
    self->fDC = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08973368u, func_08973368, Void, (Game &game, Ptr<Object_08973368> self, Ptr<Object_08970758_1> visitor)) {
    self->fD8 = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x0897341Cu, func_0897341C, Void, (Game &game, Ptr<Object_0897341C> self, Ptr<Object_08970758_1> visitor)) {
    self->fD4 = read_property(game, visitor, methods_08CCD9F0, false);
}

// float[4] property readers (read_vec4_then): func_089734D0 (func_089690E4), func_08973728 (func_08969064).
GT_FUNCTION(0x089734D0u, func_089734D0, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    read_vec4_then(game, self, visitor, 0x089690E4u);
}

// Property visitors followed by a refresh: func_08973670 (0x08CCDA38, +0x70, then func_08966040(this, 2)),
// func_08A0A9AC (0x08CCFCB0, +0x10C, then func_08A06ED8(this)); func_089E47B4 (0x08CCE190, +0x1C0) alone.
GT_FUNCTION(0x08973670u, func_08973670, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCDA38, 0x70u);
    GT_FRAME(0x30u);
    func_08966040(game, self, 2u);
}

GT_FUNCTION(0x08973728u, func_08973728, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    read_vec4_then(game, self, visitor, 0x08969064u);
}

// Property visitors (visit_property): func_089737F8 (vtable 0x08CCDA08, +0xBC), func_089A67E0 (0x08CCD978, +0x134), func_089D4648 (the float
// vtable, +0x138), func_08A0ACD0 (float, +0x158).
GT_FUNCTION(0x089737F8u, func_089737F8, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 188u);
}

GT_FUNCTION(0x0897394Cu, func_0897394C, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 0xCCu);
}

GT_FUNCTION(0x08973AA8u, func_08973AA8, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 0x84u);
}

// mVectorInterpolator_start_value(holder *out, a, mode, holder): mode 0 reads the first point of the object mVectorInterpolator_holder_from
// gives (func_08974788) into out as a pair value (func_08BE90D8); mode 1 sets it from the held pair
// (func_08BE9098, func_08974618).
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
        const Ptr<Object_08974788_result> point = func_08974788(game, object_of(4u), 0u);
        local_C.f0 = point->f0;
        local_C.f4 = point->f4;
        (void)func_08BE90D8(game, address_of(local_8), &local_C);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)func_08BE9098(game, pointer_cast<Object_089761DC>(&local_14), holder);
        (void)mVectorInterpolator_holder_from(game, frame.at(0u), a);
        (void)func_08974618(game, object_of(0u), &local_14);
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

GT_FUNCTION(0x08974E28u, mVectorInterpolator_destroy_and_free, Void, (Game &game, Ptr<mVectorInterpolator> self)) {
    delete_node_with_vector(game, self, methods_08CCCF88, methods_08CCD174, 0x08BE5BC0u, 0u, true);
}

GT_FUNCTION(0x08975E7Cu, func_08975E7C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 32u);
}

GT_FUNCTION(0x0897609Cu, func_0897609C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA08, 40u);
}

GT_FUNCTION(0x0897613Cu, func_0897613C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDE20, 168u);
}

// mToolTipFace_destroy_and_free(this): the deleting destructor of a 576-byte list panel (vtables 0x08CCCAB8 / 0x08CCCCF4):
// locals +0x1F8 / +0x1F4, the list +0x1E4 (func_08BEEE28), string +0x1E0, then list_panel_teardown.
GT_FUNCTION(0x0897EA6Cu, mToolTipFace_destroy_and_free, Void, (Game &game, Ptr<mToolTipFace> self)) {
    self->f0 = pointer_cast<Object_08982BE8_vtable>(methods_08CCCAB8);
    self->f38.f0 = pointer_cast<Object_0897D5D0_0>(methods_08CCCCF4);
    GT_FRAME(0x30u);
    (void)gt_core_holder_destroy(game, self + 504u);
    (void)gt_core_holder_destroy(game, address_of(self->f1F4));
    (void)func_08BEEE28(game, self + 484u);
    release_string(game, self->f1E0);
    {
        self->f38.fB8 = float_of(methods_08CCE158);
        for (const auto [vector, scratch] : {std::pair{468u, 2u}, std::pair{444u, 1u}}) {
            (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
            if (const u32 data = word(game, self + vector); data != 0u)
                (void)free_memory(game, data);
        }
        release_string(game, self->f38.fE4.f4);
        (void)func_0897D548(game, self + 240u);
        (void)func_0896BC0C(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// func_0897F54C(_, a, b, holder): the editor object (mToolTipFace_holder_from) takes a text (func_0897F1D8) — the held
// object's (its virtual +0xC), or empty without one.
GT_FUNCTION(0x0897F54Cu, func_0897F54C, Void, (Game &game, u32, u32 source, u32, Ptr<Object_0897F54C_3> holder)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_10, 0x10u);
    if (holder->f0 == 0u) {
        (void)mToolTipFace_holder_from(game, address_of(local_10), source);
        const Ptr<mToolTipFace> editor = local_10;
        if (editor == 0u) (void)gt_core_null_object_check(game);
        put(game, frame.at(12u), kEmptyString);
        (void)func_0897F1D8(game, editor, frame.at(12u));
        release_string(game, word(game, frame.at(12u)));
        gt_core_holder_destroy(game, &local_10);
        return;
    }
    (void)mToolTipFace_holder_from(game, address_of(local_8), source);
    const Ptr<mToolTipFace> editor = local_8;
    if (editor == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_0897F54C_held> held = holder->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, held->f0->fC, {frame.at(4u), held});
    (void)func_0897F1D8(game, editor, frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, &local_8);
}

// func_0897FA08(this, x): the delegate's (+0x1F0) virtual +0xC when there is one; else, when enabled
// (+0x205), x's virtual +0x110(0) ... +0x114 around the part +0xF0 taking +0x224/+0x230 (func_08983F74,
// func_08983440) and the name func_0897F134 makes, handed to func_089A9478.
GT_FUNCTION(0x0897FA08u, func_0897FA08, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (const Ptr<mToolTipFace> delegate = word(game, self + 496u); delegate != 0u) {
        call_slot(game, delegate, 12u, {delegate, x});
        return;
    }
    if (u8_at(game, self + 517u) == 0u) return;
    const Ptr<Object_0897D5D0> part = self + 240u;
    (void)call_slot(game, x, 272u, {x, 0u});
    bits(part->fB4) = bits(self->f21C.f8);
    bits(part->fB8) = bits(self->f228.f8);
    (void)func_08983F74(game, part, x);
    (void)func_0897F134(game, address_of(local_4), self);
    (void)func_089A9478(game, x, &local_4);
    release_string(game, local_4);
    (void)func_08983440(game, part);
    call_pointer(game, x->f0->f114, {x});
}

GT_FUNCTION(0x0897FEBCu, mToolTipFace_action_type, Void, (Game &game, u32 out, u32 context, u32 mode, u32 holder)) {
    const bool get = static_cast<s32>(mode) <= 0;
    member_setting(game, out, context, mode, holder, get, 0x0897E844u, text_08CA3400, text_08CA3390, 492u, false);
}

// func_08982144(this, x): resets an editor — func_0897E3D0, the text set to 0x08C8BF14 (func_0897F1D8),
// func_0896D6A4, and the two values +0x1F4 / +0x1F8 to null.
GT_FUNCTION(0x08982144u, func_08982144, Void, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> x)) {
    constexpr u32 kNullValue = &g_08CF6ED8;
    GT_FRAME(0x40u);
    (void)func_0897E3D0(game, self);
    (void)String_from_text(game, frame.at(12u), table_08C8BF14, frame.at(1u));
    (void)func_0897F1D8(game, self, frame.at(12u));
    release_string(game, word(game, frame.at(12u)));
    (void)func_0896D6A4(game, pointer_cast<Object_08969B48>(self), x);
    for (const auto [member, slot] : {std::pair{500u, 8u}, std::pair{504u, 4u}}) {
        (void)Holder_copy_2(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    }
}

GT_FUNCTION(0x08984C78u, func_08984C78, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put8(game, self + 56u, read_property(game, visitor, methods_08CCD9C0, true));
}

// func_08984D2C(this, visitor): a byte property into +0x39.
GT_FUNCTION(0x08984D2Cu, func_08984D2C, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put8(game, self + 57u, read_property(game, visitor, methods_08CCD9C0, true));
}

GT_FUNCTION(0x08984E9Cu, func_08984E9C, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->fC4 = 1u;
    put8(game, self + 54u, static_cast<u8>(value));
}

// func_08984F58 (a float property into +0xA4) and func_08984E9C (a byte property into +0x36), flag +0xC4 set.
GT_FUNCTION(0x08984F58u, func_08984F58, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->fC4 = 1u;
    bits(self->fA4) = value;
}

// Float properties stored as they are: func_08985014 (+0xA0, flag +0xC4), func_08973368 (+0xD8),
// func_0897341C (+0xD4).
GT_FUNCTION(0x08985014u, func_08985014, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->fC4 = 1u;
    bits(self->fA0) = value;
}

// func_089850D0: a float property into +0x70.
GT_FUNCTION(0x089850D0u, func_089850D0, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    bits(self->f70) = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x08985184u, func_08985184, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    bits(self->f48) = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x089852ECu, func_089852EC, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->fC4 = 1u;
    bits(self->fC0) = value;
    bits(self->f44) = value;
}

// Float properties stored as they are: func_089853AC (+0xBC and +0x40, flag +0xC4), func_089852EC (+0xC0 and
// +0x44, flag +0xC4), func_08985184 (+0x48), func_08972D78 (+0xC8); func_08985710 an int property (+0x3C).
GT_FUNCTION(0x089853ACu, func_089853AC, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9F0, false);
    self->fC4 = 1u;
    bits(self->fBC) = value;
    bits(self->f40) = value;
}

GT_FUNCTION(0x0898546Cu, func_0898546C, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    read_color_into(game, self, visitor, 80u);
}

// Colour properties (read_color_into): func_0898555C (+0x10), func_0898546C (+0x50).
GT_FUNCTION(0x0898555Cu, func_0898555C, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    read_color_into(game, self, visitor, 16u);
}

GT_FUNCTION(0x08985710u, func_08985710, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    put(game, self + 60u, read_property(game, visitor, methods_08CCD978, false));
}

GT_FUNCTION(0x08985878u, func_08985878, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 228u);
}

GT_FUNCTION(0x08985918u, func_08985918, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 204u);
}

// func_08985AB4(this, visitor): a colour property (descriptor vtable 0x08CCE190, a white local, -1) copied
// into the block +0x80 (Vector4_assign and its +0x10).
GT_FUNCTION(0x08985AB4u, func_08985AB4, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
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
    call_pointer(game, visitor->f0->f8, {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 4u));
    if (self + 128u != value) {
        (void)Vector4_assign(game, self + 128u, value);
        self->f80.f10 = word(game, value + 16u);
    }
}

// func_08985BA4: a byte property into +0x35, flag +0xC4 set.
GT_FUNCTION(0x08985BA4u, func_08985BA4, Void, (Game &game, Ptr<Object_0897D5D0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->fC4 = 1u;
    put8(game, self + 53u, static_cast<u8>(value));
}

// Class_08CCE1A8_destroy(this): destructor — vtable 0x08CCE1A8, the string +0x30, base func_089ECC78.
GT_FUNCTION(0x08985FE4u, Class_08CCE1A8_destroy, Void, (Game &game, Ptr<Object_08970758_1> self)) {
    self->f0 = pointer_cast<Object_089FB5B4_vtable>(methods_08CCE1A8);
    GT_FRAME(0x20u);
    release_string(game, self->f30);
    func_089ECC78(game, pointer_cast<Object_089EC798>(self));
}

// func_08987A9C(parser, node): reads a token (func_08987A74 into a local string): a name (256) is given to
// the node (+0x4) and the node parses itself (virtual +0x8); "[" n "]" sets the node's count (+0x8) first
// and closes the scope (func_0898682C); "}" marks the parser's end (+0x34 = 259).
GT_FUNCTION(0x08987A9Cu, func_08987A9C, Void, (Game &game, Ptr<Object_08970758_1> parser, Ptr<Object_08987A9C_1> node)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    text = kEmptyString;
    const u32 token = func_08987A74(game, parser, pointer_cast<Object_089868A8_1>(&text));
    if (token == 256u) {
        (void)String_assign(game, address_of(node->f4), &text);
        call_pointer(game, node->f0->f8, {node, parser});
    } else if (token == 91u) {
        (void)func_08987A74(game, parser, pointer_cast<Object_089868A8_1>(&text));
        const u32 count = func_08B77BFC(game, text);
        (void)func_08987A74(game, parser, pointer_cast<Object_089868A8_1>(&text));
        (void)func_08987A74(game, parser, pointer_cast<Object_089868A8_1>(&text));
        node->f8 = count;
        call_pointer(game, node->f0->f8, {node, parser});
        (void)func_0898682C(game, parser, 1u);
    } else if (token == 125u) {
        parser->f34 = 259u;
    }
    release_string(game, text);
}

// mTextFace_destroy_and_free(this): the deleting destructor of a 512-byte panel (vtables 0x08CBC030 / 0x08CBC26C): its
// string +0x1F4, local +0x1E0, then list_panel_teardown; 512 bytes freed.
GT_FUNCTION(0x089899ECu, mTextFace_destroy_and_free, Void, (Game &game, Ptr<Object_08969B48> self)) {
    self->f0 = methods_08CBC030;
    self->f38.f0 = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    GT_FRAME(0x30u);
    release_string(game, self->f1F4);
    (void)gt_core_holder_destroy(game, address_of(self->f1E0));
    {
        self->f38.fB8 = float_of(methods_08CCE158);
        for (const auto [vector, scratch] : {std::pair{468u, 2u}, std::pair{444u, 1u}}) {
            (void)func_08BEEA84(game, word(game, self + vector), word(game, self + vector + 4u));
            if (const u32 data = word(game, self + vector); data != 0u)
                (void)free_memory(game, data);
        }
        release_string(game, self->f38.fE4.f4);
        (void)func_0897D548(game, self + 240u);
        (void)func_0896BC0C(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// func_0898A314(this): after func_089BA59C, the view (+0x1E0) is applied — func_0898952C with its name
// (func_089CBFE4), func_0898A220 with its state (func_089CBF70) — and +0x1E8 is set when this's own name
// (func_0898944C) is empty.
GT_FUNCTION(0x0898A314u, func_0898A314, Void, (Game &game, Ptr<Object_08969B48> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_089BA59C(game, pointer_cast<Object_089BA59C>(self));
    Ptr<Object_089CBF70> view = self->f1E0;
    if (view == 0u) (void)gt_core_null_object_check(game);
    (void)func_089CBFE4(game, address_of(local_4), view);
    (void)func_0898952C(game, self, &local_4);
    release_string(game, local_4);
    view = self->f1E0;
    if (view == 0u) (void)gt_core_null_object_check(game);
    (void)func_0898A220(game, self, func_089CBF70(game, view));
    (void)func_0898944C(game, frame.at(8u), self);
    if (word(game, word(game, frame.at(8u)) - 12u) == 0u) put8(game, self + 488u, 1u);
    release_string(game, word(game, frame.at(8u)));
}

GT_FUNCTION(0x0898A428u, func_0898A428, Void, (Game &game, Ptr<Object_08969B48> self)) {
    u32 name;
    {
        GT_FRAME(0x20u);
        (void)func_089BA5F8(game, self);
        (void)func_0898944C(game, frame.at(4u), self);
        name = word(game, frame.at(4u));
    }
    if (word(game, name - 12u) == 0u) put8(game, self + 0x1E8u, 2u);
    release_string(game, name);
}

// func_0898A4AC(this): after func_0896B0E4, scales +0x1EC / +0x1F0 = 1, byte +0x1B4 = 1, the 64-bit stamp
// +0x1C8 = func_08B2E05C(); state +0x1E8 = 3 when the name func_0898944C gives is empty.
GT_FUNCTION(0x0898A4ACu, func_0898A4AC, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08809BB0_1> a1)) {
    GT_FRAME(0x20u);
    (void)func_0896B0E4(game, pointer_cast<Object_08808D54>(self), a1);
    const u32 one = std::bit_cast<u32>(1.0f);
    bits(self->f1F0) = one;
    put(game, self + 0x1ECu, one);
    put8(game, self + 0x1B4u, 1u);
    const u64 now = func_08B2E05C(game);
    self->f1C8 = static_cast<u32>(now);
    self->f1CC = static_cast<u32>(now >> 32);
    (void)func_0898944C(game, frame.at(4u), self);
    const u32 name = word(game, frame.at(4u));
    if (word(game, name - 12u) == 0u) put8(game, self + 0x1E8u, 3u);
    release_string(game, name);
}

// func_0898A558(this): func_0896D6A4, the name func_08BEEF60(&s, this + 0x1F4) read and released, then
// func_0898A0CC(this, the table at 0x08C8C0C4) in state 3 (+0x1E8).
GT_FUNCTION(0x0898A558u, func_0898A558, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08809BB0_1> a1)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    u32 name;
    {
        GT_FRAME(0x20u);
        (void)func_0896D6A4(game, self, a1);
        put(game, frame.at(4u), kEmptyString);
        (void)func_08BEEF60(game, frame.at(4u), address_of(self->f1F4));
        name = word(game, frame.at(4u));
    }
    release_string(game, name);
    if (u8_at(game, self + 0x1E8u) != 3u) return;
    GT_FRAME(0x20u);
    func_0898A0CC(game, self, table_08C8C0C4);
}

// mTextFace_text(holder *out, a, n, holder): the string setting of the object mTextFace_holder_from gives — n == 0
// reads it (func_0898944C, out = StringObject_make of it), n == 1 sets it to the held object's string (virtual
// +0xC, func_0898952C) or, with an empty holder, to 0x08C8C0C4 (func_0898A0CC).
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
        (void)func_0898944C(game, address_of(text), object);
        (void)StringObject_make(game, &value, &text);
        if (out != address_of(value)) (void)gt_core_holder_reset(game, out, value);
        (void)gt_core_holder_destroy(game, &value);
        release_string(game, text);
    } else if (const Ptr<Object_0898AF30_held> held = holder->f0; held != 0u) {
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (held == 0u) (void)gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 4u);
        call_pointer(game, held->f0->fC, {address_of(text), held});
        (void)func_0898952C(game, object, &text);
        release_string(game, text);
    } else {
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)func_0898A0CC(game, object, table_08C8C0C4);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0898D17Cu, func_0898D17C, Void, (Game &game, Ptr<Object_08969B48> self, Ptr<Object_08970758_1> visitor)) {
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
        local_10 = func_08993668(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)func_08993480(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<Object_08808D54> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)func_08993480(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

// func_08994294(this, visitor): the int property read into +0x134.
GT_FUNCTION(0x08994294u, func_08994294, Void, (Game &game, Ptr<Object_08994294> self, Ptr<Object_08970758_1> visitor)) {
    self->f134 = read_property(game, visitor, methods_08CCD978, false);
}

GT_FUNCTION(0x08994348u, func_08994348, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 296u);
}

GT_FUNCTION(0x089943E8u, func_089943E8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 292u);
}

// mScrollRange_adjustment(holder *out, a, n, holder): the object mScrollRange_holder_from gives; with n == 0 out holds its value
// (func_089952D8 through Holder_copy_2), with n == 1 it takes the holder's (mAdjustment_holder_from_2, func_089952F4) or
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
        local_10 = func_089952D8(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)func_089952F4(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<Object_08808D54> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)func_089952F4(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x08995A78u, func_08995A78, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

GT_FUNCTION(0x08995B18u, func_08995B18, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

// func_08995BB8(this, visitor): the int property read into +0x120.
GT_FUNCTION(0x08995BB8u, func_08995BB8, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    self->fF0.f30 = read_property(game, visitor, methods_08CCD978, false);
}

GT_FUNCTION(0x089992D0u, func_089992D0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089995D4u, func_089995D4, Void, (Game &game, u32 self, u32 visitor)) {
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
        local_10 = func_089999CC(game, object);
        (void)Holder_copy_2(game, address_of(local_14), address_of(local_10));
        if (out != address_of(local_14)) (void)gt_core_holder_reset(game, out, local_14);
        (void)gt_core_holder_destroy(game, &local_14);
        gt_core_holder_destroy(game, &local_C);
        return;
    }
    if (n != 1u) return;
    if (*holder == 0u) {
        (void)func_08999898(game, object_at(8u), 0u);
        gt_core_holder_destroy(game, &local_8);
        return;
    }
    const Ptr<mScrollBox> object = object_at(4u);
    (void)mAdjustment_holder_from_2(game, frame.at(0u), holder);
    (void)func_08999898(game, object, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, &local_4);
}

GT_FUNCTION(0x0899B53Cu, func_0899B53C, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE498, 296u);
}

// func_0899BD6C(_, a, n, const value *args): for n >= 2, the object mScriptWatcher_holder_from gives takes the context
// args[0] (mRenderContext_holder_from, at +0x28), the value args[1] (func_0899BB04) and the rest appended to its vector
// +0x2C.
GT_FUNCTION(0x0899BD6Cu, func_0899BD6C, Void, (Game &game, u32, u32 source, u32 n, Ptr<Object_0899BD6C_3> args)) {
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
    (void)Holder_copy_3(game, address_of(local_8), address_of(args->f4));
    (void)func_0899BB04(game, object(), &local_8);
    const Ptr<Object_08B8A03C> vector = object() + 44u;
    if (!(static_cast<s32>(n) < 3)) {
        for (u32 i = 2u; i != n; ++i) push_value(game, vector, args + 8u + (i - 2u) * 4u);
    }
    (void)gt_core_holder_destroy(game, &local_8.f0);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// mScaleBar_index(holder *out, _, mode, holder): the options' (mScaleBar_holder_from) rounded value (func_0899D064,
// half away from zero) read into out (adhoc_new_integer_object) in mode 0; set from the held object's virtual +0x54
// (func_0899D06C) in mode 1.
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
        const Ptr<Object_0899E9A8_held> held = holder->f0;
        if (held == 0u) (void)gt_core_null_object_check(game);
        (void)func_0899D06C(game, options, call_pointer(game, held->f0->f54, {held}).f0);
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

GT_FUNCTION(0x089A0158u, func_089A0158, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089A0360u, func_089A0360, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 288u);
}

GT_FUNCTION(0x089A0400u, func_089A0400, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

// Deleting destructors of display nodes (184 bytes): mScalarInterpolator_destroy_and_free (8-byte elements, func_08BE5C0C),
// mVectorInterpolator_destroy_and_free (func_08BE5BC0, storage released with gt_libc_free).
GT_FUNCTION(0x089A1180u, mScalarInterpolator_destroy_and_free, Void, (Game &game, Ptr<mScalarInterpolator> self)) {
    delete_node_with_vector(game, self, methods_08CCB3F0, methods_08CCB5DC, 0x08BE5C0Cu, 3u, false);
}

GT_FUNCTION(0x089A2194u, func_089A2194, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 32u);
}

GT_FUNCTION(0x089A23A4u, func_089A23A4, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 36u);
}

GT_FUNCTION(0x089A2444u, func_089A2444, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE700, 168u);
}

// mRootWindow_copy_from(this, source): copy — base mBox_copy_from, then from a non-null source +0x120 / +0x124, the
// three names +0x128..+0x130, +0x134 and flag bits 0..8 of +0x138.
GT_FUNCTION(0x089A42E8u, mRootWindow_copy_from, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08968668> source)) {
    {
        GT_FRAME(0x10u);
        (void)mBox_copy_from(game, self, pointer_cast<Object_0896E9F4_1>(source));
        if (source == 0u) return;
        self->f124 = source->f124;
        self->f120 = source->f120;
        for (const u32 at : {296u, 300u, 304u}) (void)String_assign(game, self + at, source + at);
    }
    const u32 flags = word(game, self + 312u);
    put(game, self + 308u, word(game, source + 308u));
    copy_flag_bits(game, self, source, 312u, 9u, flags);
}

// func_089A4CBC(this): the label +0x148 shows the owner's text (func_0897F34C with its +0xCC) when the owner
// (func_089A3130) has bit 23 of +0xE0, else whatever func_0897F1D8 makes of it.
GT_FUNCTION(0x089A4CBCu, func_089A4CBC, Void, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    if (self->f148 == 0u) return;
    GT_FRAME(0x20u);
    const Ptr<Object_089A4CBC_owner> owner = func_089A3130(game, self);
    if (owner != 0u && (owner->fE0 & 0x800000u) != 0u) {
        func_0897F34C(game, self->f148, address_of(owner->fCC));
        return;
    }
    put(game, frame.at(4u), kEmptyString);
    (void)func_0897F1D8(game, self->f148, frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
}

// func_089A572C(this): func_089BA5D4, func_089A30D4 when +0x138 & 5 is 1, func_089A5314, func_089A56E0, then
// the name func_08BEEF60 reads from +0x130 (released).
GT_FUNCTION(0x089A572Cu, func_089A572C, Void, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x20u);
    (void)func_089BA5D4(game, pointer_cast<Object_08969B48>(self));
    if ((word(game, self + 312u) & 5u) == 1u) (void)func_089A30D4(game, self);
    (void)func_089A5314(game, self);
    (void)func_089A56E0(game, self);
    put(game, frame.at(4u), kEmptyString);
    (void)func_08BEEF60(game, frame.at(4u), self + 304u);
    release_string(game, word(game, frame.at(4u)));
}

// mRootWindow_destroy_and_free(this): the deleting destructor of a 400-byte class (vtables 0x08CBAD20 / 0x08CBAF78): its
// trees +0x16C (func_08BF7980) and +0x154 (func_08BF738C), local +0x150, object +0x144 (gt_core_object_release_weak),
// member +0x13C (func_08BF5ADC), strings +0x130, +0x12C, +0x128; base func_089A29E4.
GT_FUNCTION(0x089A5868u, mRootWindow_destroy_and_free, Void, (Game &game, Ptr<Object_08968668> self)) {
    self->f0 = pointer_cast<Object_089BC2CC_table>(methods_08CBAD20);
    self->f38 = methods_08CBAF78;
    GT_FRAME(0x20u);
    (void)func_08BF7980(game, address_of(self->f16C), self->f16C.f8);
    (void)func_08BF738C(game, self + 340u, word(game, self + 348u));
    (void)gt_core_holder_destroy(game, address_of(self->f150));
    if (const Ptr<Object_08808D54> object = self->f144; object != 0u) (void)gt_core_object_release_weak(game, object);
    (void)func_08BF5ADC(game, address_of(self->f13C));
    for (const u32 member : {304u, 300u, 296u}) release_string(game, word(game, self + member));
    (void)func_089A29E4(game, pointer_cast<mSBox>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x089A5EF4u, func_089A5EF4, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 296u);
}

GT_FUNCTION(0x089A60A4u, func_089A60A4, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 8u)) | ((value & 1u) << 8u));
}

GT_FUNCTION(0x089A621Cu, func_089A621C, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 6u)) | ((value & 1u) << 6u));
}

GT_FUNCTION(0x089A6394u, func_089A6394, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 4u)) | ((value & 1u) << 4u));
}

GT_FUNCTION(0x089A6450u, func_089A6450, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 3u)) | ((value & 1u) << 3u));
}

GT_FUNCTION(0x089A650Cu, func_089A650C, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 2u)) | ((value & 1u) << 2u));
}

GT_FUNCTION(0x089A65C8u, func_089A65C8, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 1u)) | ((value & 1u) << 1u));
}

GT_FUNCTION(0x089A6684u, func_089A6684, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 312u);
    put(game, self + 312u, (flags & ~(1u << 0u)) | ((value & 1u) << 0u));
}

GT_FUNCTION(0x089A6740u, func_089A6740, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089A67E0u, func_089A67E0, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 308u);
}

GT_FUNCTION(0x089A6880u, func_089A6880, Void, (Game &game, u32 self, u32 visitor)) {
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

// func_089A8B68 / func_089A8B80 / func_089A8BF4(this) -> the float at +0x8 / +0xC / +0x34 of the current entry.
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

GT_FUNCTION(0x089A8BF4u, func_089A8BF4, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const Ptr<Object_089A8BF4_entry> entry = current_entry(game, self);
    return entry->f34;
}

// func_089A8C0C(value in $f12, this): the current entry's float at +0x34 = value.
GT_FUNCTION(0x089A8C0Cu, func_089A8C0C, Word, (Game &game, Ptr<Object_08809BB0_1> self, float value)) {
    const Ptr<Object_089A8C0C_result> entry = current_entry(game, self);
    entry->f34 = std::bit_cast<u32>(value);
    return entry;
}

// func_089A8D6C(this, other): steps the current index (+0xB4) back by one; when the current entry's
// float at +0x34 is positive it first calls func_089A8D3C(this, other) and, if other's flag 0x2000
// (+0xE0) or 0x80 (+0xE4) is set, also decrements the counter at +0x13C.
GT_FUNCTION(0x089A8D6Cu, func_089A8D6C, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> other)) {
    u32 index = self->fB4;
    if (0.0f < Ptr<Object_089A8D6C_given>(current_entry(game, self))->f34) {
        {
            GT_FRAME(0x10u);
            (void)func_089A8D3C(game, self, other);
        }
        const bool flagged = (other->fE0 & 0x2000u) != 0u || (other->fE4 & 0x80u) != 0u;
        if (flagged) {
            const u32 counter = self->f13C;
            index = self->fB4;
            self->f13C = counter - 1u;
        } else {
            index = self->fB4;
        }
    }
    self->fB4 = index - 1u;
}

// func_089AB77C(this): settings_step with func_089A7A38.
GT_FUNCTION(0x089AB77Cu, func_089AB77C, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, false, 0x089A7A38u, false);
}

// func_089AB800(this): func_089A7C80(owner, this) for the owner func_089AA658 gives, when it is attached
// (func_089A717C) and ready (func_089A7120).
GT_FUNCTION(0x089AB800u, func_089AB800, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_089AA658(game, address_of(local_0), self);
    auto owner = [&]() {
        const u32 object = local_0;
        null_check(game, object, text_08CA50AC);
        return object;
    };
    if (func_089A717C(game, owner()) != 0u && func_089A7120(game, owner()) != 0u)
        (void)func_089A7C80(game, owner(), self);
    gt_core_holder_destroy(game, &local_0);
}

// func_089AB8A8(this): settings_step with func_089A7120 and func_089A7F7C, +0x6C cleared first.
GT_FUNCTION(0x089AB8A8u, func_089AB8A8, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, true, 0x089A7F7Cu, true);
}

// func_089AB954(this): settings_step with func_089A7120 and func_089A7E14.
GT_FUNCTION(0x089AB954u, func_089AB954, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    settings_step(game, self, true, 0x089A7E14u, false);
}

GT_FUNCTION(0x089AD6FCu, func_089AD6FC, Word, (Game &game, Ptr<Object_08809BB0_1> container, Ptr<mRenderControl> x)) {
    return push_word_u32(game, container, x, 0x12Cu, 0x08BFAA94u);
}

// mProject_destroy_and_free(this): deleting destructor — vtables 0x08CBB320 / 0x08CBB578, member +0x120 (func_08B48804),
// local +0x11C, string +0x118, base func_08A0298C, 304 bytes.
GT_FUNCTION(0x089B3ED8u, mProject_destroy_and_free, Void, (Game &game, Ptr<Object_089B3448> self)) {
    self->f0 = pointer_cast<Object_089B3448_0>(methods_08CBB320);
    self->f38 = methods_08CBB578;
    GT_FRAME(0x20u);
    (void)func_08B48804(game, self + 288u);
    (void)gt_core_holder_destroy(game, self + 284u);
    release_string(game, self->f118);
    (void)func_08A0298C(game, pointer_cast<mComposite>(self));
    free_memory(game, self);
}

// func_089B4754(a, b, c) -> func_089B3688(a, &name, c) for the name func_089B4614(&name, a, b) builds.
GT_FUNCTION(0x089B4754u, func_089B4754, Word, (Game &game, Ptr<Object_089B3448> a, Ptr<Object_08968668> b, u32 c)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    (void)func_089B4614(game, address_of(local_4), a, b);
    const u32 result = func_089B3688(game, a, &local_4, c);
    release_string(game, local_4);
    return result;
}

// func_089B8C6C(list, node, before): retains node (gt_core_object_retain), detaches it from a previous parent
// (+0x48, func_089B8BAC), links it before `before` (or last) in the list (head +0xC, tail +0x10, links
// +0x50 / +0x54) under the node lock, counts it (+0x8) and tells it (func_089BA6CC); then the node's
// virtual +0x108 gets its name (func_08A7BDB0) and the list's owner (+0x4) its virtual +0x188(node).
GT_FUNCTION(0x089B8C6Cu, func_089B8C6C, Void, (Game &game, Ptr<Object_089B8804> list, Ptr<Object_08808D54> node, Ptr<Object_08808D54> before)) {
    constexpr u32 kNestedLockMutex = &g_08CF4C2C;
    if (node == 0u) return;
    GT_FRAME(0x30u);
    (void)gt_core_object_retain(game, node);
    if (const Ptr<Object_089B8F38> parent = node->f48; parent != 0u) (void)func_089B8BAC(game, pointer_cast<Object_089B8804>(parent), node);
    (void)func_08B344EC(game, kNestedLockMutex);
    const Ptr<Object_08808D54> previous = before != 0u ? Ptr<Object_08808D54>(before->f50) : Ptr<Object_08808D54>(list->f10);
    put(game, previous != 0u ? previous + 84u : list + 12u, node);
    put(game, before != 0u ? before + 80u : list + 16u, node);
    node->f50 = previous;
    node->f54 = before;
    (void)func_089BA6CC(game, node, pointer_cast<Object_089B8F38>(list));
    list->f8 += 1u;
    (void)func_08B34584(game, kNestedLockMutex);
    const u32 named = node->f0->f108;
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node)), frame.at(1u));
    (void)call_address(game, named, {node, frame.at(4u)});
    release_string(game, word(game, frame.at(4u)));
    const Ptr<Object_08808D54> owner = list->f4;
    call_pointer(game, owner->f0->f188, {owner, node});
}

GT_FUNCTION(0x089B9D20u, func_089B9D20, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 100u);
}

GT_FUNCTION(0x089B9DC0u, func_089B9DC0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 100u);
}

// func_089BCB40(this): every item (+0x54 chain) of every group (+0x18 chain from +0x44, items from +0xC)
// gets its virtual +0x130; then the name func_089C87A8 builds from the context (func_089C9C34) goes to
// func_089C5BB8 when not empty.
GT_FUNCTION(0x089BCB40u, func_089BCB40, Void, (Game &game, Ptr<Object_089B3448> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    for (Ptr<Object_089BCB40_group> group = self->f44; group != 0u; group = group->f18) {
        for (Ptr<Object_089B3448> item = group->fC; item != 0u; item = item->f54)
            call_pointer(game, item->f0->f130, {item});
    }
    (void)func_089C9C34(game, address_of(local_4));
    const Ptr<Object_089C87A8_1> context = local_4;
    if (context == 0u) (void)gt_core_null_object_check(game);
    (void)func_089C87A8(game, &local_8, context, self);
    (void)gt_core_holder_destroy(game, &local_4);
    if (word(game, local_8 - 12u) != 0u) (void)func_089C5BB8(game, address_of(local_8), self);
    release_string(game, local_8);
}

// func_089BCCDC(this): func_0897D578(this), then the names of func_08BFE6BC's list (register_names).
GT_FUNCTION(0x089BCCDCu, func_089BCCDC, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08BFE6BCu);
}

// mNode_copy_from(this, const node *source): copy — base hObject_copy_from, then the source's name (func_08A7BDB0)
// through this's virtual +0x108, its retained style (+0x3C when live), the transforms +0x40 / +0x4C cleared,
// the value +0x58 (func_08A6A23C) and flag bits 2, 3 and 9 of +0x60 (4 and 7-8 cleared).
GT_FUNCTION(0x089BD1E0u, mNode_copy_from, Void, (Game &game, Ptr<mNode> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x30u);
    hObject_copy_from(game, pointer_cast<Object_08A7A3D4>(self), source);
    if (source == 0u) return;
    const u32 named = self->f0->f108;
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(source)), frame.at(1u));
    (void)call_address(game, named, {self, frame.at(4u)});
    release_string(game, word(game, frame.at(4u)));
    Ptr<Object_089BBB3C_second> style = 0u;
    if (const Ptr<Object_089BBB3C_second> theirs = source->f3C; theirs != 0u && theirs->f4 != 0u) {
        style = theirs;
        (void)gt_core_object_retain_weak(game, theirs);
    }
    if (const Ptr<Object_089BBB3C_second> old = self->f3C; old != 0u) (void)gt_core_object_release_weak(game, old);
    self->f3C = style;
    if (const u32 old = self->f40; old != 0u) (void)gt_core_object_release_weak(game, old);
    self->f40 = 0u;
    self->f4C = 0u;
    (void)func_08A6A23C(game, address_of(self->f58), address_of(source->f58));
    u32 flags = self->f60;
    flags = (flags & ~4u) | (((source->f58.f8 >> 2) & 1u) << 2);
    self->f60 = flags;
    flags = (flags & ~8u) | (((source->f58.f8 >> 3) & 1u) << 3);
    flags &= ~0x190u;
    self->f60 = flags;
    flags = (flags & ~0x200u) | (((source->f58.f8 >> 9) & 1u) << 9);
    self->f60 = flags;
      // the last value the original keeps in v0
}

GT_FUNCTION(0x089BE1B0u, func_089BE1B0, Void, (Game &game, Ptr<Object_089BE1B0> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f60;
    self->f60 = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

// func_089BE32C: a byte property into bit 2 of +0x60; a set one also marks the visitor (+0x2C = 1).
GT_FUNCTION(0x089BE32Cu, func_089BE32C, Void, (Game &game, Ptr<Object_089BE32C> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true, 0x40u);
    self->f60 = (self->f60 & ~4u) | ((value & 1u) << 2);
    if (value != 0u) put8(game, visitor + 44u, 1u);
}

GT_FUNCTION(0x089C30F0u, func_089C30F0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 202u);
}

GT_FUNCTION(0x089C3190u, func_089C3190, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 201u);
}

GT_FUNCTION(0x089C3230u, func_089C3230, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 200u);
}

GT_FUNCTION(0x089C32D0u, func_089C32D0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 203u);
}

GT_FUNCTION(0x089C3370u, func_089C3370, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 160u);
}

GT_FUNCTION(0x089C3410u, func_089C3410, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA38, 128u);
}

GT_FUNCTION(0x089C34B0u, func_089C34B0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCDA38, 144u);
}

GT_FUNCTION(0x089C3550u, func_089C3550, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 196u);
}

// func_089C4B24(this): func_08AFA5E4(this + 0x188, 0, 0), then this's two flags.
GT_FUNCTION(0x089C4B24u, func_089C4B24, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08AFA5E4(game, self + 0x188u, 0u, 0u);
    }
    apply_two_flags(game, self);
}

// func_089C8294(this, a): for every child (+0xF4, then func_08968A38) of the node func_08A013B8 gives
// (asserting 0x08CA65FC when missing): func_089BA6CC(child, 0), then func_089C79F0(this, 4, child, the
// string 0x08C8CC2C).
GT_FUNCTION(0x089C8294u, func_089C8294, Void, (Game &game, Ptr<mManager> self, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)func_08A013B8(game, address_of(local_8), source);
    const Ptr<Object_089C8294_node> node = local_8;
    if (node == 0u) (void)gt_core_null_object_check(game);
    for (Ptr<Object_08808D54> child = node->fF4; child != 0u; child = func_08968A38(game, child)) {
        (void)func_089BA6CC(game, child, 0u);
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), table_08C8CC2C, frame.at(1u));
        (void)func_089C79F0(game, self, 4u, child, &local_4);
        release_string(game, local_4);
    }
    gt_core_holder_destroy(game, &local_8);
}

// func_089C9C34(holder *out): out = the shared 128-byte object at 0x08D76DA4 (Holder_copy), created on
// first use (mManager_construct, retained, registered as 0x08C01CE4 with func_08A9BACC on func_08A9DD14's
// object).
GT_FUNCTION(0x089C9C34u, func_089C9C34, Void, (Game &game, u32 out)) {
    shared_singleton(game, out, table_08D76DA4, 128u, 0x089C99DCu, text_08CA6398, 0x08C01CE4u);
}

GT_FUNCTION(0x089CBC28u, func_089CBC28, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

GT_FUNCTION(0x089CBCC8u, func_089CBCC8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 288u);
}

GT_FUNCTION(0x089CBD68u, func_089CBD68, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089CBE08u, func_089CBE08, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 292u);
}

GT_FUNCTION(0x089CBEA8u, func_089CBEA8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 296u);
}

// func_089CC2C4(this, const string *s): under the lock 0x08CF4F40, this's string +0x14 becomes a copy of s
// (String_from_text + String_assign), or empty (func_08BEEF60) when s is.
GT_FUNCTION(0x089CC2C4u, func_089CC2C4, Void, (Game &game, Ptr<Object_089CBF70> self, Ptr<u32> source_string)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    const Ptr<u32> member = self + 20u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    (void)gt_libc_page_heap_heap_lock(game, &g_08CF4F40);
    const Ptr<Object_08A8220C> text = *source_string;
    if (word(game, text - 12u) != 0u) {
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), pointer_cast<u8>(text), frame.at(2u));
        (void)String_assign(game, member, &local_4);
        release_string(game, local_4);
    } else {
        put(game, frame.at(8u), kEmptyString);
        (void)func_08BEEF60(game, frame.at(8u), member);
        release_string(game, word(game, frame.at(8u)));
    }
    gt_libc_page_heap_heap_unlock(game, &g_08CF4F40);
}

// Class_08CCF240_destroy_and_free(this): deleting destructor of a 24-byte record with three strings (+0x14, +0x10, +0xC): vtable
// 0x08CCF240, base func_08A5BB5C.
GT_FUNCTION(0x089CC3D4u, Class_08CCF240_destroy_and_free, Void, (Game &game, Ptr<Object_089CBF70> self)) {
    self->f0 = pointer_cast<Object_08989264_table>(methods_08CCF240);
    GT_FRAME(0x20u);
    for (const u32 at : {20u, 16u, 12u}) release_string(game, word(game, self + at));
    (void)func_08A5BB5C(game, pointer_cast<u32>(self));
    free_memory(game, self);
}

// func_089CC7F8(this, other): copies other's strings +0xC / +0x10 (String_assign) and hands
// func_089CC2C4(this, &key) the key func_089CBFE4 builds from other.
GT_FUNCTION(0x089CC7F8u, func_089CC7F8, Void, (Game &game, Ptr<Object_089CBF70> self, Ptr<Object_089CBF70> other)) {
    u32 key;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_4, 4u);
        (void)String_assign(game, address_of(self->fC), address_of(other->fC));
        (void)String_assign(game, self + 0x10u, other + 0x10u);
        (void)func_089CBFE4(game, address_of(local_4), other);
        (void)func_089CC2C4(game, self, &local_4);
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
    copy_flag_bits(game, self, source, 332u, 7u, self->fF0.f5C);
    String_assign(game, self + 336u, source + 336u);
}

// mListBox_destroy_and_free(this): the deleting destructor of a 464-byte class (vtables 0x08CC9D60 / 0x08CC9FB8): its
// locals +0x188..+0x17C, the vectors +0x16C and +0x160 (elements func_08C02614, storage freed), local +0x154,
// string +0x150; base func_08995714.
GT_FUNCTION(0x089D03DCu, mListBox_destroy_and_free, Void, (Game &game, Ptr<Object_0896E9F4_1> self)) {
    self->f0 = methods_08CC9D60;
    self->f38 = methods_08CC9FB8;
    GT_FRAME(0x30u);
    for (const u32 member : {392u, 388u, 384u, 380u}) (void)gt_core_holder_destroy(game, self + member);
    for (const u32 vector : {self + 364u, self + 352u}) {
        (void)func_08C02614(game, word(game, vector), word(game, vector + 4u), frame.at(1u));
        if (const u32 data = word(game, vector); data != 0u)
            (void)free_memory(game, data);
    }
    (void)gt_core_holder_destroy(game, self + 340u);
    release_string(game, self->fF0.f60);
    (void)func_08995714(game, pointer_cast<mScrollRange>(self));
    free_memory(game, self);
}

GT_FUNCTION(0x089D3D5Cu, func_089D3D5C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 300u);
}

// func_089D4068(this, visitor): a byte property into bit 3 of +0x14C.
GT_FUNCTION(0x089D4068u, func_089D4068, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fF0.f5C;
    self->fF0.f5C = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

GT_FUNCTION(0x089D4124u, func_089D4124, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fF0.f5C;
    self->fF0.f5C = (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

GT_FUNCTION(0x089D429Cu, func_089D429C, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->fF0.f5C;
    self->fF0.f5C = (flags & ~(1u << 0u)) | ((value & 1u) << 0u);
}

GT_FUNCTION(0x089D4358u, func_089D4358, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 304u);
}

GT_FUNCTION(0x089D45A8u, func_089D45A8, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089D4648u, func_089D4648, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

// Property visitors (visit_property / read_property): func_089D46E8 (+0x13C) and func_08995A78 (+0x128) hand a float
// field to the visitor; func_089A65C8 / func_089A621C read a byte into bit 1 / bit 6 of +0x138; func_08984C78 a byte
// into +0x38; func_089732B4 a float into +0xDC.
GT_FUNCTION(0x089D46E8u, func_089D46E8, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 316u);
}

// func_089D4788(this, visitor): the float property +0x140.
GT_FUNCTION(0x089D4788u, func_089D4788, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 320u);
}

// func_089D4828(this, visitor): the float property +0x144.
GT_FUNCTION(0x089D4828u, func_089D4828, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

// func_089D48C8(this, visitor): the float property +0x148.
GT_FUNCTION(0x089D48C8u, func_089D48C8, Void, (Game &game, Ptr<Object_0896E9F4_1> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

GT_FUNCTION(0x089D4A20u, func_089D4A20, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089D4AC0u, func_089D4AC0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

GT_FUNCTION(0x089D4B60u, func_089D4B60, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089D4C00u, func_089D4C00, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

// Settings of a member (member_setting): mKeyEvent_keysym (mKeyEvent_holder_from's +0x28, mode 0 get / 1 set),
// mScaleBar_display_min (the options' float +0x12C, mScaleBar_holder_from, mode 0 / 1), mToolTipFace_action_type (mToolTipFace_holder_from's
// +0x1EC: get for mode <= 0, else set).
GT_FUNCTION(0x089D6190u, mKeyEvent_keysym, Void, (Game &game, u32 out, u32 context, u32 mode, u32 holder)) {
    if (mode > 1u) return;
    member_setting(game, out, context, mode, holder, mode == 0u, 0x089D5DF4u, text_08CA6E2C, text_08CA6DE0, 40u, false);
}

GT_FUNCTION(0x089D7BE0u, func_089D7BE0, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0897D578u, 0x08C04484u);
}

GT_FUNCTION(0x089D7DB8u, func_089D7DB8, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x18u);
}

// Property visitors (descriptor vtable, field): func_089D7E58 (0x08CCD9F0, +0x14), func_089D9710
// (0x08CCD9D8, +0x78), func_08973AA8 (0x08CCD9A8, +0x84), func_089D9944 (0x08CCD978, +0x80),
// func_0898D17C (0x08CCD9C0, +0x1E9).
GT_FUNCTION(0x089D7E58u, func_089D7E58, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x14u);
}

GT_FUNCTION(0x089D7EF8u, func_089D7EF8, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x10u);
}

GT_FUNCTION(0x089D7F98u, func_089D7F98, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0xCu);
}

GT_FUNCTION(0x089D8038u, func_089D8038, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 28u);
}

GT_FUNCTION(0x089D9670u, func_089D9670, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 132u);
}

GT_FUNCTION(0x089D9710u, func_089D9710, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 0x78u);
}

GT_FUNCTION(0x089D97B0u, func_089D97B0, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 140u);
}

GT_FUNCTION(0x089D9944u, func_089D9944, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 0x80u);
}

GT_FUNCTION(0x089D99E4u, func_089D99E4, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 136u);
}

GT_FUNCTION(0x089DAD9Cu, func_089DAD9C, Void, (Game &game, Ptr<mImageShape> object, u32 index, float first, float second)) {
    const Ptr<Object_089DAD9C_point> point = point_data(game, object, 7u, 0xECu) + (index << 3);
    point->f4 = std::bit_cast<u32>(second);
    point->f0 = std::bit_cast<u32>(first);
}

// writes two consecutive pairs of floats, at `index` and `index + 1`
GT_FUNCTION(0x089DAF14u, func_089DAF14, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first_at_0, float first_at_4, float second_at_0, float second_at_4)) {
    const Ptr<Object_089DAF14_first> first = point_data(game, self, 7u, 0xECu) + (index << 3);
    first->f4 = std::bit_cast<u32>(first_at_4);
    first->f0 = std::bit_cast<u32>(first_at_0);
    const Ptr<Object_089DAF14_second> second = point_data(game, self, 7u, 0xECu) + ((index + 1u) << 3);
    second->f4 = std::bit_cast<u32>(second_at_4);
    second->f0 = std::bit_cast<u32>(second_at_0);
}

// writes the two floats as the point at `index`, second one first
GT_FUNCTION(0x089DAF74u, func_089DAF74, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first, float second)) {
    const Ptr<Object_089DAF74_point> point = point_data(game, self, 8u, 0x104u) + (index << 3);
    point->f4 = std::bit_cast<u32>(second);
    point->f0 = std::bit_cast<u32>(first);
}

// func_089DB078(this, i, x, y, w, h): points i and i + 1 of the +0x104 vector = (x + 0, y + 0) and
// (x + w, y + h) — a rectangle's corners (the + 0.0f is the original's, kept for -0.0).
GT_FUNCTION(0x089DB078u, func_089DB078, Void, (Game &game, Ptr<mImageShape> self, u32 index, float x, float y, float w, float h)) {
    const Ptr<Object_089DB078_first> first = point_data(game, self, 8u, 0x104u) + (index << 3);
    first->f4 = std::bit_cast<u32>(y + 0.0f);
    first->f0 = std::bit_cast<u32>(x + 0.0f);
    const float right = x + w;
    const float bottom = y + h;
    const Ptr<Object_089DB078_second> second = point_data(game, self, 8u, 0x104u) + ((index + 1u) << 3);
    second->f4 = std::bit_cast<u32>(bottom);
    second->f0 = std::bit_cast<u32>(right);
}

// writes two consecutive pairs of floats, at `index` and `index + 1`
GT_FUNCTION(0x089DB0ECu, func_089DB0EC, Void, (Game &game, Ptr<mImageShape> self, u32 index, float first_at_0, float first_at_4, float second_at_0, float second_at_4)) {
    const Ptr<Object_089DB0EC_first> first = point_data(game, self, 8u, 0x104u) + (index << 3);
    first->f4 = std::bit_cast<u32>(first_at_4);
    first->f0 = std::bit_cast<u32>(first_at_0);
    const Ptr<Object_089DB0EC_second> second = point_data(game, self, 8u, 0x104u) + ((index + 1u) << 3);
    second->f4 = std::bit_cast<u32>(second_at_4);
    second->f0 = std::bit_cast<u32>(second_at_0);
}

// func_089DB204(self, index, const vec4 *value): item `index` of the vec4 vector at +0x11C (doubled by bit 9 of
// the word at +0x140) = value.
GT_FUNCTION(0x089DB204u, func_089DB204, Void, (Game &game, Ptr<mImageShape> self, u32 index, u32 value)) {
    const u32 item = point_data(game, self, 9u, 0x11Cu) + (index << 4);
    Vector4_assign(game, item, value);
}

GT_FUNCTION(0x089DF118u, func_089DF118, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 368u);
}

// func_089DF1B8(this, visitor): the colour property +0x150.
GT_FUNCTION(0x089DF1B8u, func_089DF1B8, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 336u);
}

GT_FUNCTION(0x089DF258u, func_089DF258, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 400u);
}

GT_FUNCTION(0x089DF2F8u, func_089DF2F8, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 432u);
}

GT_FUNCTION(0x089DF398u, func_089DF398, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = word(game, self + 320u);
    put(game, self + 320u, (flags & ~(1u << 4u)) | ((value & 1u) << 4u));
}

GT_FUNCTION(0x089DF888u, func_089DF888, Void, (Game &game, Ptr<mImageShape> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 436u);
}

// mImageFace_destroy_and_free(this): destroy_panel_e24, deleting.
GT_FUNCTION(0x089E2660u, mImageFace_destroy_and_free, Void, (Game &game, Ptr<mImageFace> self)) {
    self->f0 = pointer_cast<Object_08966878_0>(methods_08CBC4E0);
    self->f38 = methods_08CBC71C;
    GT_FRAME(0x20u);
    for (const u32 member : {544u, 540u, 536u, 532u, 528u, 524u}) (void)gt_core_holder_destroy(game, self + member);
    for (const u32 member : {428u, 424u, 420u}) release_string(game, word(game, self + member));
    func_08A08B2C(game, pointer_cast<Object_089E1F4C>(self));
    if (true) free_memory(game, self);
}

GT_FUNCTION(0x089E4270u, func_089E4270, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f1B0;
    self->f1B0 = (flags & ~(1u << 3u)) | ((value & 1u) << 3u);
}

GT_FUNCTION(0x089E432Cu, func_089E432C, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f1B0;
    self->f1B0 = (flags & ~(1u << 2u)) | ((value & 1u) << 2u);
}

// func_089E43E8(this, visitor): a byte property into bit 1 of +0x1B0.
GT_FUNCTION(0x089E43E8u, func_089E43E8, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f1B0;
    self->f1B0 = (flags & ~(1u << 1u)) | ((value & 1u) << 1u);
}

// func_089E460C(this, visitor): a float property into +0x1E0.
GT_FUNCTION(0x089E460Cu, func_089E460C, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    self->f1E0 = read_property(game, visitor, methods_08CCD9F0, false);
}

GT_FUNCTION(0x089E47B4u, func_089E47B4, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE190, 0x1C0u);
}

// func_089E49C4(this, visitor): a float-list property (descriptor vtable 0x08CCF778) whose first eight values
// become the two boxes +0x1E8..+0x204; then func_089E00E4 and the list is destroyed.
GT_FUNCTION(0x089E49C4u, func_089E49C4, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    constexpr u32 kPropertyBase = methods_08CCD990;
    GT_FRAME(0x30u);
    const u32 list = frame.at(4u);
    const u32 descriptor = frame.at(16u);
    put(game, descriptor + 4u, kEmptyString);
    put(game, descriptor + 8u, 0xFFFFFFFFu);
    put(game, descriptor + 12u, list);
    put(game, descriptor, methods_08CCF778);
    for (const u32 at : {0u, 4u, 8u}) put(game, list + at, 0u);
    call_pointer(game, visitor->f0->f8, {visitor, descriptor});
    put(game, descriptor, kPropertyBase);
    release_string(game, word(game, descriptor + 4u));
    const u32 values = word(game, list);
    for (u32 k = 0u; k < 32u; k += 4u) put(game, self + 488u + k, word(game, values + k));
    (void)func_089E00E4(game, self);
    (void)func_08BF0BF0(game, word(game, list), word(game, list + 4u));
    if (word(game, list) != 0u) (void)gt_libc_free(game, word(game, list));
}

// mIconBox_destroy_and_free(this): deleting destructor — vtables 0x08CC93B0 / 0x08CC9608 (+0x38), the name +0x1E0, the
// holders +0x190..+0x184, the two vectors +0x168 / +0x174 (func_08C02614, freed), the holder +0x15C, base
// func_0899AFCC, 496 bytes.
GT_FUNCTION(0x089E69F4u, mIconBox_destroy_and_free, Void, (Game &game, Ptr<mIconBox> self)) {
    self->f0 = methods_08CC93B0;
    self->f38 = methods_08CC9608;
    GT_FRAME(0x20u);
    release_string(game, self->f1E0);
    for (const u32 at : {400u, 396u, 392u, 388u}) (void)gt_core_holder_destroy(game, self + at);
    for (u32 vector = self + 384u; vector != self + 360u;) {
        vector -= 12u;
        (void)func_08C02614(game, Ptr<Object_089E67FC_cursor>(vector)->f0, Ptr<Object_089E67FC_cursor>(vector)->f4, frame.at(0u));
        const u32 begin = Ptr<Object_089E67FC_cursor>(vector)->f0;
        if (begin != 0u)
            (void)free_memory(game, begin);
    }
    (void)gt_core_holder_destroy(game, address_of(self->f15C));
    (void)func_0899AFCC(game, self);
    free_memory(game, self);
}

GT_FUNCTION(0x089EBED8u, func_089EBED8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 300u);
}

GT_FUNCTION(0x089EC278u, func_089EC278, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 304u);
}

GT_FUNCTION(0x089EC318u, func_089EC318, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 332u);
}

GT_FUNCTION(0x089EC3B8u, func_089EC3B8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 308u);
}

GT_FUNCTION(0x089EC458u, func_089EC458, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 312u);
}

GT_FUNCTION(0x089EC4F8u, func_089EC4F8, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 316u);
}

GT_FUNCTION(0x089EC598u, func_089EC598, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 320u);
}

GT_FUNCTION(0x089EC638u, func_089EC638, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 324u);
}

GT_FUNCTION(0x089EC6D8u, func_089EC6D8, Void, (Game &game, Ptr<mIconBox> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 328u);
}

// func_089EC958(this, c): appends c to the vector at +0x14 (func_08C0A8A0 grows it); a newline (10)
// first takes one off +0xC.
GT_FUNCTION(0x089EC958u, func_089EC958, Void, (Game &game, Ptr<Object_08970758_1> self, u32 character)) {
    if (character == 10u) self->fC -= 1u;
    push_word(game, self, character, 0x14u, 0x08C0A8A0u);
}

// func_089EC9C8(reader) -> the next character: one pushed back (the vector at +0x14) first, else from the
// source +0x10 (func_08A71A68), CR LF and a lone CR read as LF (the character after a lone CR pushed back);
// LF counts a line (+0xC).
GT_FUNCTION(0x089EC9C8u, func_089EC9C8, Word, (Game &game, Ptr<Object_08970758_1> self)) {
    const Ptr<Object_08C0A8A0> pushed = address_of(self->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0A8A0_2, local_0, 0u);
    u32 c;
    if (const Ptr<Object_08C0A860_1> end = pushed->f4; (static_cast<s32>(end - pushed->f0) >> 2) != 0) {
        c = word(game, end - 4u);
        pushed->f4 = end - 4u;
        local_0.f0 = c;
    } else {
        const auto next = [&] {
            const Ptr<Object_08A71A68> source = word(game, self + 16u);
            null_check(game, source, text_08CA7CD0);
            const u32 read = func_08A71A68(game, source);
            local_0.f0 = read;
            return read;
        };
        c = next();
        if (c == 13u) {
            if (const u32 after = next(); after != 10u) {
                if (Ptr<Object_08C0A860_1> tail = pushed->f4; tail == pushed->f8) {
                    (void)func_08C0A8A0(game, pushed, tail, &local_0);
                } else {
                    if (tail != 0u) {
                        tail->f0 = after;
                        tail = pushed->f4;
                    }
                    pushed->f4 = tail + 4u;
                }
            }
            c = 10u;
            local_0.f0 = c;
        }
    }
    if (c == 10u) self->fC += 1u;
    return c;
}

// func_089ECC78(this): destructor of a text reader — vtable 0x08CCFA30, func_089EC798, the pushed-back
// vector +0x14 (func_08C0A850, storage freed), local +0x10, strings +0x8 / +0x4.
GT_FUNCTION(0x089ECC78u, func_089ECC78, Void, (Game &game, Ptr<Object_089EC798> self)) {
    self->f0 = methods_08CCFA30;
    GT_FRAME(0x20u);
    (void)func_089EC798(game, self);
    (void)func_08C0A850(game, self->f14, self->f18);
    if (const u32 data = self->f14; data != 0u)
        (void)free_memory(game, data);
    (void)gt_core_holder_destroy(game, address_of(self->f10));
    release_string(game, self->f8);
    release_string_v0(game, self->f4);  // v0 ends as this last release leaves it
}

// func_089F15E4(_, _, n, const value *args): for positive n, the call object mFunctionEvent_holder_from gives receives the
// first argument (func_089F1060), its count (func_089F1550(n - 1)) and the rest (func_089F107C(i, &arg)).
GT_FUNCTION(0x089F15E4u, func_089F15E4, Void, (Game &game, u32, u32 source, u32 value, u32 args)) {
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
    (void)func_089F1060(game, target(), &local_4);
    (void)func_089F1550(game, target(), static_cast<u32>(n - 1));
    args += 4u;
    for (s32 i = 1; i < n; ++i, args += 4u) (void)func_089F107C(game, target(), static_cast<u32>(i - 1), args);
    (void)gt_core_holder_destroy(game, &local_4.f0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x089F39D0u, func_089F39D0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 620u);
}

// Property visitors (descriptor vtable, field): func_089F4830 (0x08CCD9F0, +0x270), func_089D7DB8
// (0x08CCD9F0, +0x18), func_089D7F98 (0x08CCD9F0, +0xC), func_089D7EF8 (0x08CCD9F0, +0x10),
// func_0897394C (0x08CCD9D8, +0xCC).
GT_FUNCTION(0x089F4830u, func_089F4830, Void, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 0x270u);
}

GT_FUNCTION(0x089F70B8u, func_089F70B8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 153u);
}

GT_FUNCTION(0x089F7158u, func_089F7158, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 152u);
}

GT_FUNCTION(0x089F71F8u, func_089F71F8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 148u);
}

GT_FUNCTION(0x089F75E0u, func_089F75E0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 132u);
}

GT_FUNCTION(0x089F7680u, func_089F7680, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 136u);
}

GT_FUNCTION(0x089F7720u, func_089F7720, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 140u);
}

GT_FUNCTION(0x089F77C0u, func_089F77C0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 144u);
}

// Deleting destructors of display nodes (184 bytes): mFaceColorInterpolator_destroy_and_free (64-byte elements, func_08BE5B74).
GT_FUNCTION(0x089F85E0u, mFaceColorInterpolator_destroy_and_free, Void, (Game &game, Ptr<mFaceColorInterpolator> self)) {
    delete_node_with_vector(game, self, methods_08CC7C38, methods_08CC7E24, 0x08BE5B74u, 6u, false);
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

// func_089FD5AC(list, holder): inserts the held item (func_08C0ED84) before the first node not ranked
// above it — nodes ordered by +0x18 (signed) then +0x14 (unsigned) of their item (+0x8), descending.
GT_FUNCTION(0x089FD5ACu, func_089FD5AC, Void, (Game &game, Ptr<Object_089FD5AC> list, Ptr<u32> holder)) {
    Ptr<Object_08BEDE24_1> node = list->f0;
    {
        GT_FRAME(0x20u);
        const auto item_of = [&] {
            const Ptr<Object_0897783C_object> item = *holder;
            null_check(game, item, text_08CA879C);
            return item;
        };
        const auto other_of = [&](Ptr<Object_08BEDE24_1> at) {
            const Ptr<Object_089FD6E0_1> other = at->f8;
            null_check(game, other, text_08CA879C);
            return other;
        };
        while (node != list) {
            Ptr<Object_089FD5AC_item> item = pointer_cast<Object_089FD5AC_item>(item_of());
            Ptr<Object_089FD5AC_other> other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (static_cast<s32>(item->f18) < static_cast<s32>(other->f18)) {
                node = node->f0;
                continue;
            }
            item = pointer_cast<Object_089FD5AC_item>(item_of());
            other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (static_cast<s32>(other->f18) < static_cast<s32>(item->f18)) break;
            item = pointer_cast<Object_089FD5AC_item>(item_of());
            other = pointer_cast<Object_089FD5AC_other>(other_of(node));
            if (!(item->f14 < other->f14)) break;
            node = node->f0;
        }
    }
    func_08C0ED84(game, list, pointer_cast<Object_089613A8>(node), holder);
}

GT_FUNCTION(0x089FECBCu, func_089FECBC, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 296u);
}

GT_FUNCTION(0x089FED5Cu, func_089FED5C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 292u);
}

GT_FUNCTION(0x08A00274u, func_08A00274, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9A8, 120u);
}

GT_FUNCTION(0x08A00314u, func_08A00314, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCFDC0, 148u);
}

// mComposite_destroy_and_free(this): deleting destructor — vtables 0x08CB9A00 / 0x08CB9C58, the values +0x10C / +0x108,
// the string +0x104, Class_08CCEF10_destroy(this + 0xE8), func_0896BC0C(this), then 288 bytes freed.
GT_FUNCTION(0x08A0284Cu, mComposite_destroy_and_free, Void, (Game &game, Ptr<mComposite> self)) {
    self->f0 = methods_08CB9A00;
    self->f38 = methods_08CB9C58;
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, self + 0x10Cu);
    (void)gt_core_holder_destroy(game, address_of(self->f108));
    release_string(game, self->f104);
    (void)Class_08CCEF10_destroy(game, address_of(self->fE8));
    (void)func_0896BC0C(game, pointer_cast<mWidget>(self));
    free_memory(game, self);
}

// func_08A0298C(this): destructor — two vtables, the values +0x10C / +0x108, the string +0x104,
// Class_08CCEF10_destroy(this + 0xE8), then func_0896BC0C(this).
GT_FUNCTION(0x08A0298Cu, func_08A0298C, Word, (Game &game, Ptr<mComposite> self)) {
    self->f0 = methods_08CB9A00;
    self->f38 = methods_08CB9C58;
    {
        GT_FRAME(0x20u);
        (void)gt_core_holder_destroy(game, self + 0x10Cu);
        (void)gt_core_holder_destroy(game, address_of(self->f108));
    }
    release_string(game, self->f104);
    GT_FRAME(0x20u);
    (void)Class_08CCEF10_destroy(game, address_of(self->fE8));
    return func_0896BC0C(game, pointer_cast<mWidget>(self));
}

// func_08A02C2C(this): func_0896BF44(this), then the names of func_08C0F5BC's list.
GT_FUNCTION(0x08A02C2Cu, func_08A02C2C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08C0F5BCu);
}

// func_08A03294: a byte property into bit 0 of +0x110 (set when nonzero).
GT_FUNCTION(0x08A03294u, func_08A03294, Void, (Game &game, Ptr<Object_08A03294> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    self->f110 = (self->f110 & ~1u) | (value != 0u ? 1u : 0u);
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

// Panel destructors (destroy_panel): mColorFace_destroy_and_free (deleting), func_08A08B2C.
GT_FUNCTION(0x08A08934u, mColorFace_destroy_and_free, Void, (Game &game, Ptr<Object_089E1F4C> self)) {
    destroy_panel_void(game, self, true);
}

// Constructor tails (register_names): func_08A093EC (base func_0896BF44, names from func_08C12020),
// func_089D7BE0 (base func_0897D578, names from func_08C04484).
GT_FUNCTION(0x08A093ECu, func_08A093EC, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x0896BF44u, 0x08C12020u);
}

// func_08A0A1B8(this, visitor): the float property +0x154 (visit_property).
GT_FUNCTION(0x08A0A1B8u, func_08A0A1B8, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 340u);
}

// func_08A0A258(this, visitor): the float property +0x150.
GT_FUNCTION(0x08A0A258u, func_08A0A258, Void, (Game &game, u32 self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 336u);
}

GT_FUNCTION(0x08A0A2F8u, func_08A0A2F8, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 288u);
}

// func_08A0A438(this, visitor): the property +0x160 (descriptor vtable 0x08CCE190), then func_08A0761C(this).
GT_FUNCTION(0x08A0A438u, func_08A0A438, Void, (Game &game, Ptr<Object_08A0761C> self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCE190, 352u);
    GT_FRAME(0x30u);
    func_08A0761C(game, self);
}

GT_FUNCTION(0x08A0A654u, func_08A0A654, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 232u);
}

// Property reads handed on: a byte to func_08A09530 (func_08A0A6F4) and func_08966818 (func_08972140), an
// int to func_08A0D4B0 (func_08A0E78C); a byte into bit 2 of +0x1B0 (func_089E432C) and bit 0 of +0x138
// (func_089A6684).
GT_FUNCTION(0x08A0A6F4u, func_08A0A6F4, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08A09530(game, self, value);
}

GT_FUNCTION(0x08A0A86Cu, func_08A0A86C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCE178, 244u);
}

// Property visitors (descriptor vtable, field): func_08A0A90C (0x08CD0068, +0x100), func_0899B53C
// (0x08CCE498, +0x128), func_08970898 (0x08CCDA08, +0xA4) and the float ones func_089EC4F8 (+0x13C),
// func_089EC458 (+0x138), func_089EC6D8 (+0x148), func_089EC318 (+0x14C), func_089DF888 (+0x1B4),
// func_089DF2F8 (+0x1B0), func_089D45A8 (+0x134).
GT_FUNCTION(0x08A0A90Cu, func_08A0A90C, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CD0068, 256u);
}

GT_FUNCTION(0x08A0A9ACu, func_08A0A9AC, Void, (Game &game, Ptr<mColorFace> self, Ptr<Object_08970758_1> visitor)) {
    visit_property(game, self, visitor, methods_08CCFCB0, 0x10Cu);
    GT_FRAME(0x30u);
    func_08A06ED8(game, self);
}

GT_FUNCTION(0x08A0ACD0u, func_08A0ACD0, Void, (Game &game, Ptr<Object_089E1C90> self, Ptr<Object_08970758_1> visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 344u);
}

// func_08A0DF1C(this): func_08A02C2C(this), then the names of func_08C14714's list (register_names).
GT_FUNCTION(0x08A0DF1Cu, func_08A0DF1C, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x08A02C2Cu, 0x08C14714u);
}

// func_08A0E564(this, visitor): an int property handed to func_08A0D024.
GT_FUNCTION(0x08A0E564u, func_08A0E564, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08A0D024(game, self, value);
}

GT_FUNCTION(0x08A0E61Cu, func_08A0E61C, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08A0D4F8(game, self, value);
}

// Property readers: func_08A0E6D4 (int, func_08A0D4D4), func_08972088 (byte, func_089667B8), func_089E4270
// (byte into +0x1B0 bit 3); func_089D97B0 visits a byte at +0x8C.
GT_FUNCTION(0x08A0E6D4u, func_08A0E6D4, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08A0D4D4(game, self, value);
}

GT_FUNCTION(0x08A0E78Cu, func_08A0E78C, Void, (Game &game, Ptr<mVBox> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD978, false);
    GT_FRAME(0x30u);
    // s2 = this, as every user's prologue sets it: a callee's saved copy stays on the stack, where 0x0896A09C later
    // reads it as a slot nobody wrote (func_08972368).
    func_08A0D4B0(game, self, value);
}

// func_08A10020(this): func_089BCCDC(this), then the names of func_08C1482C's list (register_names).
GT_FUNCTION(0x08A10020u, func_08A10020, Void, (Game &game, Ptr<Object_0896BF44> self)) {
    register_names(game, self, 0x089BCCDCu, 0x08C1482Cu);
}

GT_FUNCTION(0x08A109ECu, func_08A109EC, Void, (Game &game, Ptr<Object_089B5008> self)) {
    update_flags(game, self, true);
}

// Flag updates: func_08A10A3C (clears bit 19), func_08A109EC (sets it).
GT_FUNCTION(0x08A10A3Cu, func_08A10A3C, Void, (Game &game, Ptr<Object_089B5008> self)) {
    update_flags(game, self, false);
}

GT_FUNCTION(0x08A10E90u, func_08A10E90, Void, (Game &game, Ptr<Object_08A10E90> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f60;
    self->f60 = (flags & ~(1u << 17u)) | ((value & 1u) << 17u);
}

GT_FUNCTION(0x08A11008u, func_08A11008, Void, (Game &game, Ptr<Object_08A11008> self, Ptr<Object_08970758_1> visitor)) {
    const u32 value = read_property(game, visitor, methods_08CCD9C0, true);
    const u32 flags = self->f60;
    self->f60 = (flags & ~(1u << 16u)) | ((value & 1u) << 16u);
}

// func_08A125D0(this, x): when the virtual +0x20 gives r: render::use_texture(r's +0x18), then x's two flags
// (as func_089C4B24).
GT_FUNCTION(0x08A125D0u, func_08A125D0, Void, (Game &game, Ptr<Object_08A1256C> self, Ptr<Object_08809BB0_1> x)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A125D0_answer> answer = call_pointer(game, self->f0->f20, {self, x}).v0;
        if (answer == 0u) return;
        (void)render::use_texture(game, answer->f18);
    }
    apply_two_flags(game, x);
}

// func_08A16EB8(float out[4], node): the node's content rect inside its size (func_0896A35C): its margins
// (func_08A0D048: left, right, top, bottom) scaled down to fit when they exceed the size, as left, top,
// width - right, height - bottom.
GT_FUNCTION(0x08A16EB8u, func_08A16EB8, Void, (Game &game, Ptr<Vector4> out, Ptr<Object_08966DA4> node)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    (void)func_08A0D048(game, node, frame.at(8u), frame.at(12u), frame.at(16u), frame.at(20u));
    (void)func_0896A35C(game, pointer_cast<Object_08965BE0>(node), 0u, 0u, frame.at(0u), &local_4);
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
    self->f0 = methods_08CD0658;
    GT_FRAME(0x20u);
    (void)gt_core_holder_destroy(game, address_of(self->f24));
    release_string(game, self->f4);
    func_0897D548(game, address_of(self->f0));
}

GT_FUNCTION(0x08A1A0ACu, func_08A1A0AC, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 22u);
}

GT_FUNCTION(0x08A1A14Cu, func_08A1A14C, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 21u);
}

GT_FUNCTION(0x08A1A1ECu, func_08A1A1EC, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 20u);
}

GT_FUNCTION(0x08A1A340u, func_08A1A340, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 12u);
}

GT_FUNCTION(0x08A1A3E0u, func_08A1A3E0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 8u);
}

GT_FUNCTION(0x08A1A480u, func_08A1A480, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD978, 28u);
}

GT_FUNCTION(0x08A1A520u, func_08A1A520, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9D8, 4u);
}

GT_FUNCTION(0x08A1A5C0u, func_08A1A5C0, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9C0, 23u);
}

GT_FUNCTION(0x08A1A660u, func_08A1A660, Void, (Game &game, u32 self, u32 visitor)) {
    visit_property_void(game, self, visitor, methods_08CCD9F0, 24u);
}

GT_FUNCTION(0x08A1B6B0u, mVoucher_destroy_and_free, Void, (Game &game, Ptr<mVoucher> self)) {
    destructor_with_pair_void(game, self, methods_08CD0C48, 0u, 20u, 0x08A780B0u, 28u);
}

// MUnit_GetPowerForDisplay(this, n, x): with n > 0: the float virtual +0x54 of the object *x goes to UnitSystem_get_power_for_display(0x08D6950C, .); that + 0.5 truncated
// to an int goes to adhoc_new_integer_object(&local, .), the local assigned to this and released.
GT_FUNCTION(0x08A25B9Cu, MUnit_GetPowerForDisplay, Void, (Game &game, u32 self, u32 count, Ptr<Object_08A25B9C_2> x)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x20u);
    const Ptr<Object_08A25B9C_object> object = x->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float value = call_pointer(game, object->f0->f54, {object}).f0;
    const float scaled = UnitSystem_get_power_for_display(game, pointer_cast<Object_08B48C30>(&g_08D6950C), value) + 0.5f;
    (void)adhoc_new_integer_object(game, frame.at(0u), static_cast<u32>(trunc_word(scaled)));
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// func_08A36C3C(holder *out): the shared 40-byte mSound_construct object at 0x08D7715C (registered as
// 0x08C1B2BC).
GT_FUNCTION(0x08A36C3Cu, func_08A36C3C, Void, (Game &game, u32 out)) {
    shared_singleton(game, out, table_08D7715C, 40u, 0x08A35594u, text_08CACEFC, 0x08C1B2BCu);
}

// mDomNode_get_item(holder *out, this, holder) -> out: the entry of this's map +0x14 named by the held object's
// text (virtual +0xC; func_08C1BD3C), else the null default func_08A40C34 makes.
GT_FUNCTION(0x08A418CCu, mDomNode_get_item, Word, (Game &game, Ptr<mDomNode> out, Ptr<mDomNode> self, Ptr<Object_08A418CC_2> holder)) {
    constexpr u32 kNullValue = &g_08CF6ED8;
    const Ptr<Object_08A418CC_object> object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, object->f0->fC, {address_of(local_8), object});
    const Ptr<Object_08C00B08_result> it = func_08C1BD3C(game, address_of(self->f14), address_of(local_8));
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

// func_08A419E0(holder *out, const map *m) -> out: hMap_new_object(out, m), then each entry of m (+0x30 tree,
// first +0x38) is set on the result (its virtual +0xA0) as the key value (StringObject_make of +0x10) and the
// value of the entry object's name (+0x44 of +0x14).
GT_FUNCTION(0x08A419E0u, func_08A419E0, Void, (Game &game, Ptr<Object_08A419E0> out, Ptr<mDomNode> source)) {
    const u32 end = source + 48u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)hMap_new_object(game, pointer_cast<u32>(out));
    for (Ptr<Object_08A419E0_node> node = word(game, source + 56u); node != end; node = func_08B5F100(game, pointer_cast<Object_08B5F100>(node))) {
        const Ptr<Object_08A419E0_result> result = out->f0;
        if (result == 0u) (void)gt_core_null_object_check(game);
        const u32 set = result->f0->fA0;
        (void)StringObject_make(game, &local_C, address_of(node->f10));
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
// held object's string (virtual +0xC, func_08A40FB0); out = StringObject_make of a copy of its name (+0x44), or,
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
    const u32 held = holder->f0;
    if (held == 0u) (void)gt_core_null_object_check(game);
    (void)call_slot(game, held, 12u, {address_of(key), held});
    (void)func_08A40FB0(game, address_of(entry), object, address_of(key));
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

// func_08A42F54(this, const string *key, holder): with a held value, the map +0x14's entry for key
// (func_08C1BB98) takes it (func_08A413B0) — a new entry (mDomNodeList_new_object / func_08A40C44, inserted by
// func_08C1BF48) when there is none; without one the key is erased (func_08C1C42C).
GT_FUNCTION(0x08A42F54u, func_08A42F54, Void, (Game &game, Ptr<mDomNode> self, Ptr<u32> key, Ptr<u32> holder)) {
    const Ptr<Object_0896BF44> map = address_of(self->f14);
    GT_FRAME(0x50u);
    if (*holder == 0u) {
        func_08C1C42C(game, map, key);
        return;
    }
    if (const Ptr<Object_08A42F54_it> it = func_08C1BB98(game, map, key); it != self + 24u) {
        const Ptr<Object_08A413B0> entry = it->f14;
        if (entry == 0u) (void)gt_core_null_object_check(game);
        func_08A413B0(game, entry, holder);
        return;
    }
    (void)mDomNodeList_new_object(game, frame.at(4u));
    const Ptr<Object_08A413B0> entry = word(game, frame.at(4u));
    if (entry == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A413B0(game, entry, holder);
    (void)String_copy(game, frame.at(16u), key);
    (void)func_08A40C44(game, frame.at(20u), frame.at(4u));
    const u64 inserted = func_08C1BF48(game, map, frame.at(16u));
    put(game, frame.at(36u), static_cast<u32>(inserted >> 32));
    put(game, frame.at(8u), static_cast<u32>(inserted));
    put(game, frame.at(32u), static_cast<u32>(inserted));
    put8(game, frame.at(12u), u8_at(game, frame.at(36u)));
    (void)gt_core_holder_destroy(game, frame.at(20u));
    release_string(game, word(game, frame.at(16u)));
    gt_core_holder_destroy(game, frame.at(4u));
}

// func_08A53C58(_, a, n, holder): with n == 1, the object stStructure_holder_from gives is renamed (its virtual
// +0x108) to the held object's text (virtual +0xC).
GT_FUNCTION(0x08A53C58u, func_08A53C58, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_08A53C58_3> holder)) {
    if (count != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)stStructure_holder_from(game, address_of(local_8), source);
    const Ptr<Object_08A53C58_object> object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 rename = object->f0->f108;
    const Ptr<Object_08A53C58_held> held = holder->f0;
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
    u32 text = &g_08C8E9C8;
    if (x->f38 != 0u) {
        text = y->f1C;
        if (text == 0u) {
            const Ptr<Object_08A54104_owner> source = y->f18;
            if (source == 0u) (void)gt_core_null_object_check(game);
            text = source->fC;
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
        const Ptr<Object_08A56358_result> object = x->f14;
        null_check(game, object, text_08CAF798);
        return object;
    };
    Ptr<Object_08A56BD4_object> object = pointer_cast<Object_08A56BD4_object>(object_of());
    if (call_pointer(game, object->f0->f160, {object}).v0 != 0u) {
        const Ptr<Object_08A56BD4_held> held = holder->f0;
        const u32 apply = x->f0->f84;
        if (held == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, held->f0->f4C, {held}).v0;
        (void)call_address(game, apply, {out, x, value});
    } else {
        object = pointer_cast<Object_08A56BD4_object>(object_of());
        if (call_pointer(game, object->f0->f164, {object}).v0 != 0u)
            call_pointer(game, x->f0->f9C, {out, x, holder});
        else
            (void)Holder_make_empty(game, out);
    }
    return out;
}

// func_08A5A924(this, handle *out): out = func_08B29E00 of out with this's label — its object's name
// (+0x38, func_08A7BDB0) followed by +0x3C formatted with 0x08CAFB80 (gt_libc_sprintf).
GT_FUNCTION(0x08A5A924u, func_08A5A924, Void, (Game &game, Ptr<stArray> self, Ptr<Object_08A5A924_1> out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u8, local_8, 8u);
    const Ptr<stArray> object = self->f38;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)String_from_text(game, frame.at(4u), func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(object)), frame.at(1u));
    (void)gt_libc_sprintf(game, address_of(local_8), text_08CAFB80, u32(self->f3C));
    (void)String_append_text(game, frame.at(4u), &local_8, gt_libc_strlen(game, address_of(local_8)));
    const Ptr<u8> label = word(game, frame.at(4u));
    out->f0 = func_08B29E00(game, out->f0, label, word(game, label - 12u));
    release_string(game, word(game, frame.at(4u)));
}

// func_08A5BD90(): under the lock func_08A5BC88() (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): the entry of the current thread (key func_08B2E750()) in the map at 0x08CFF120
// is removed — its object's string released, the object freed (operator_delete), the node freed (func_08B5F444 -> free_memory(node, 24, 4)) and the count
// +0x14 decremented.
GT_FUNCTION(0x08A5BD90u, func_08A5BD90, Void, (Game &game)) {
    constexpr Ptr<Object_08A5BD90_kMap> kMap = pointer_cast<Object_08A5BD90_kMap>(&g_08CFF120);
    constexpr u32 kEnd = &g_08CFF124;
    GT_FRAME(0x30u);
    put(game, frame.at(4u), func_08B2E750(game));
    const u32 lock = func_08A5BC88(game);
    (void)gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08B5F174> node = func_08C1ECC0(game, pointer_cast<Object_08C1ECC0>(kMap), frame.at(4u));
    if (node != kEnd) {
        const Ptr<Object_08A5D460> object = node->f10.f4;
        if (object != 0u) {
            release_string(game, object->f4);
            (void)operator_delete(game, object);
        }
        const u32 removed = func_08B5F444(game, node, kEnd);
        (void)free_memory(game, removed);
        kMap->f14 -= 1u;
    }
    (void)gt_libc_page_heap_heap_unlock(game, lock);
}

// func_08A61EDC(this, source): attach_component at +0x8 named by the shared string 0x08CF6FE8.
GT_FUNCTION(0x08A61EDCu, func_08A61EDC, Void, (Game &game, Ptr<Object_08A61EDC> self, Ptr<Object_08A616DC_1> source)) {
    attach_component_void(game, self, source, 8u, table_08CF6FE8, false);
}

GT_FUNCTION(0x08A6217Cu, func_08A6217C, Void, (Game &game, Ptr<Object_08A6217C> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

// func_08A622CC(this, stream): from version 6 (+0x28) on func_08A75F54(this + 8, stream); before that a key
// read as a string (func_08AA69A0, func_08A69654) wrapped in a one-element vector (func_08A75BDC) and set with
// func_08A75D88.
GT_FUNCTION(0x08A622CCu, func_08A622CC, Void, (Game &game, Ptr<Object_08A622CC> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A75BDC, local_C, 0xCu);
    if (!(static_cast<s32>(stream->f28) < 6)) {
        func_08A75F54(game, address_of(self->f8), stream);
        return;
    }
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A75BDC(game, &local_C, pointer_cast<Object_08A6A23C_1>(&local_4));
    (void)func_08A75D88(game, address_of(self->f8), pointer_cast<Object_08A75D88_1>(&local_C));
    (void)func_08A75A88(game, pointer_cast<u32>(&local_C));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A623B8u, func_08A623B8, Void, (Game &game, Ptr<Object_08A623B8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

// Key readers (read_string_key): func_08A62468, func_08A6217C, func_08A627A8, func_08A626F8,
// func_08A623B8, func_08A62858.
GT_FUNCTION(0x08A62468u, func_08A62468, Void, (Game &game, Ptr<Object_08A62468> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

// func_08A62518(this, stream): read_string_key, plus func_08A75F54(this + 0xC, stream) before the string is
// released.
GT_FUNCTION(0x08A62518u, func_08A62518, Void, (Game &game, Ptr<Object_08A62518> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    (void)Symbol_release(game, &local_4.f0);
    func_08A75F54(game, self + 0xCu, stream);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A626F8u, func_08A626F8, Void, (Game &game, Ptr<Object_08A626F8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A627A8u, func_08A627A8, Void, (Game &game, Ptr<Object_08A627A8> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

GT_FUNCTION(0x08A62858u, func_08A62858, Void, (Game &game, Ptr<Object_08A62858> self, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69654, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    local_8 = kEmptyString;
    (void)func_08AA69A0(game, stream, &local_8);
    (void)func_08A69654(game, &local_4, address_of(local_8));
    (void)func_08A6A23C(game, address_of(self->f8), pointer_cast<Object_08A6A23C_1>(&local_4));
    Symbol_release(game, &local_4.f0);
    release_string(game, local_8);
}

// func_08A635E0(this, source): as func_08A63714.
GT_FUNCTION(0x08A635E0u, func_08A635E0, Void, (Game &game, Ptr<Object_08A635E0> self, Ptr<Object_08A616DC_1> stream)) {
    {
        GT_FRAME(0x30u);
        (void)func_08A6217C(game, pointer_cast<Object_08A6217C>(self), stream);
    }
    attach_component(game, self, stream, 12u, 0u, true);
}

// func_08A63714(this, source): func_08A6217C, then attach_component at +0xC named by +0x8's string.
GT_FUNCTION(0x08A63714u, func_08A63714, Void, (Game &game, Ptr<Object_08A63714> self, Ptr<Object_08A616DC_1> stream)) {
    {
        GT_FRAME(0x30u);
        (void)func_08A6217C(game, pointer_cast<Object_08A6217C>(self), stream);
    }
    attach_component(game, self, stream, 12u, 0u, true);
}

// func_08A63848(this, source): attach_component at +0x8 named by the shared string 0x08CF7008.
GT_FUNCTION(0x08A63848u, func_08A63848, Void, (Game &game, Ptr<Object_08A63848> self, Ptr<Object_08A616DC_1> source)) {
    attach_component_void(game, self, source, 8u, table_08CF7008, false);
}

GT_FUNCTION(0x08A6667Cu, Class_08CD2D18_destroy_and_free, Void, (Game &game, Ptr<Object_08A61740> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->f0 = methods_08CD2D18;
    release_string(game, self->f8);
    self->f0 = kScriptValueBase;
    GT_FRAME(0x20u);
    free_memory_2(game, self);
}

// Class_08CD2EA8_destroy_and_free(this): deleting destructor of a 12-byte script value holding a string (+0x8).
GT_FUNCTION(0x08A673A4u, Class_08CD2EA8_destroy_and_free, Void, (Game &game, Ptr<Object_08A61800> self)) {
    constexpr u32 kScriptValueBase = methods_08CD3638;
    self->f0 = methods_08CD2EA8;
    GT_FRAME(0x20u);
    release_string(game, self->f8);
    self->f0 = kScriptValueBase;
    free_memory_2(game, self);
}

// Symbol_from_text(holder *out, const char *text): out = the interned symbol func_08AACAF8(0x08CFF060, text)
// gives (the shared default at 0x08CFF0E0 for an empty text), retained (kRetain).
GT_FUNCTION(0x08A69B3Cu, Symbol_from_text, Void, (Game &game, Ptr<Object_08A69B3C> out, Ptr<u8> text)) {
    out->f0 = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    if (text != 0u && *text != 0u) {
        (void)String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), text, frame.at(1u));
        out->f0 = func_08AACAF8(game, &g_08CFF060, &local_4);
        release_string(game, local_4);
    } else {
        out->f0 = g_08CFF0E0;
    }
    const u32 symbol = out->f0;
    if (symbol != 0u) func_08A69638(game, symbol);
}

// func_08A6A308(_, _, mode, holder): in mode 1, the key +0x14 of the object func_08A69ABC gives = the key
// made (func_08A69654) of the held object's text (virtual +0xC).
GT_FUNCTION(0x08A6A308u, func_08A6A308, Void, (Game &game, u32, u32 a1, u32 mode, Ptr<Object_08A6A308_3> holder)) {
    if (mode != 1u) return;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A69654, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    (void)func_08A69ABC(game, &local_C, a1);
    const Ptr<Object_08A6A308_target> target = local_C;
    if (target == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A6A308_source> source = holder->f0;
    if (source == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, source->f0->fC, {address_of(local_4), source});
    (void)func_08A69654(game, &local_8, address_of(local_4));
    (void)func_08A6A23C(game, address_of(target->f14), pointer_cast<Object_08A6A23C_1>(&local_8));
    (void)Symbol_release(game, &local_8.f0);
    release_string(game, local_4);
    gt_core_holder_destroy(game, &local_C);
}

// Destructors releasing a string: hString_destroy_and_free (+0x14, then SlotObject_destroy, 24 bytes), Class_08CD2D18_destroy_and_free (+0x8,
// a script value, 12 bytes), func_0898A428 (sets the state +0x1E8 = 2 when func_0898944C's name is empty).
GT_FUNCTION(0x08A6D508u, hString_destroy_and_free, Void, (Game &game, Ptr<hString> self)) {
    self->f0 = pointer_cast<u8>(methods_08CB7328);
    release_string(game, self->f14);
    GT_FRAME(0x20u);
    (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// func_08A6D58C(this, holder *out, _, holder): out = StringObject_make of this's string +0x14 joined
// (func_08B89124) with the held object's text (virtual +0xC).
GT_FUNCTION(0x08A6D58Cu, func_08A6D58C, Void, (Game &game, Ptr<hString> self, u32 out, u32, Ptr<Object_08A6D58C_3> holder)) {
    const u32 object = holder->f0;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)call_slot(game, object, 12u, {address_of(local_4), object});
    (void)func_08B89124(game, address_of(local_8), address_of(self->f14), &local_4);
    (void)StringObject_make(game, &local_C, &local_8);
    if (out != address_of(local_C)) (void)gt_core_holder_reset(game, out, local_C);
    (void)gt_core_holder_destroy(game, &local_C);
    release_string(game, local_8);
    release_string(game, local_4);
}

GT_FUNCTION(0x08A6D848u, func_08A6D848, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, '=');
}

GT_FUNCTION(0x08A6D94Cu, func_08A6D94C, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, '!');
}

// String comparison values (string_compare_value): func_08A6DC5C (less), func_08A6D848 (equal),
// func_08A6D94C (not equal).
GT_FUNCTION(0x08A6DC5Cu, func_08A6DC5C, Void, (Game &game, Ptr<hString> self, u32 out, u32, u32 arguments)) {
    string_compare_value(game, self, out, arguments, 'l');
}

// adhoc_init_26B010_beginWith(holder *out, const holder *a, n, const holder *b): out = whether the string of a (virtual
// +0xC) starts with b's (each character read through func_08B88FF8 when the string is shared); false for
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
            call_pointer(game, object->f0->fC, {into, object});
        };
        string_of(a, address_of(text));
        string_of(b, address_of(prefix));
        const auto length = [&](Ptr<u32> s) { return static_cast<s32>(word(game, *s - 12u)); };
        const s32 text_length = length(&text), prefix_length = length(&prefix);
        result = prefix_length < 1 ? 1u : 0u;
        if (text_length != 0 && !(text_length < prefix_length)) {
            result = 1u;
            for (s32 i = 0; i < prefix_length; ++i) {
                if (static_cast<s32>(word(game, text - 4u)) >= 0) (void)func_08B88FF8(game, &text);
                const u32 c = u8_at(game, text + static_cast<u32>(i));
                if (static_cast<s32>(word(game, prefix - 4u)) >= 0) (void)func_08B88FF8(game, &prefix);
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
    call_pointer(game, held->f0->fC, {address_of(local_4), held});
    (void)String_assign(game, address_of(self->f14), &local_4);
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

// func_08A75F54(vector, stream): reads a counted list of values (func_08AA6404 count; each a text, func_08AA69A0,
// made a value by func_08A69654 and stored by func_08A6A23C) into the vector, resized first
// (func_08C24FDC / func_08C254A8 with an empty value).
GT_FUNCTION(0x08A75F54u, func_08A75F54, Void, (Game &game, Ptr<u32> vector, Ptr<Object_08A616DC_1> stream)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 0xCu);
    GT_LOCAL(Object_08AA6404_1, count, 0x10u);
    GT_LOCAL(u32, filler, 4u);
    GT_LOCAL(Object_08A69654, value, 8u);
    text = kEmptyString;
    (void)func_08AA6404(game, stream, &count);
    const u32 n = count.f0;
    (void)func_08A696E4(game, &filler);
    const Ptr<Object_08838DA8_1> begin = *vector;
    const Ptr<Object_08838DA8_1> end = vector[1u];
    const auto size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (n < size) (void)func_08C24FDC(game, pointer_cast<Object_08C24FDC>(vector), begin + n * 4u, end);
    else (void)func_08C254A8(game, pointer_cast<Object_089E8408_current>(vector), end, n - size, &filler);
    (void)Symbol_release(game, &filler);
    for (s32 i = 0; i < static_cast<s32>(count.f0); ++i) {
        (void)func_08AA69A0(game, stream, &text);
        const Ptr<Object_08838DA8_1> items = *vector;
        (void)func_08A69654(game, &value, address_of(text));
        (void)func_08A6A23C(game, items + static_cast<u32>(i) * 4u, pointer_cast<Object_08A6A23C_1>(&value));
        (void)Symbol_release(game, &value.f0);
    }
    // v0 is the count when the loop never ran, else the loop test's 0; the release then leaves it as its calls do.
    release_string_v0(game, text, false);
}

// func_08A77FF8(this): func_08A5B8B8(this), then the block at +0x10 released (as func_08A7805C).
GT_FUNCTION(0x08A77FF8u, func_08A77FF8, Void, (Game &game, Ptr<Object_08A77FF8> self)) {
    {
        GT_FRAME(0x10u);
        func_08A5B8B8(game);
    }
    release_block576(game, self);
}

// hModule_name(holder *out, a, mode, holder): mode 0 reads the node's (hModule_holder_from) name (func_08A7BDB0)
// into out as a value; mode 1 renames it (its virtual +0x108) with the held text (func_08A6C410,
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
        (void)func_08A6C410(game, &local_10, holder);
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

// func_08A7F8E8(string *out, node, stop, const char *separator) -> out: the node's path — its parents' path up
// to `stop` (recursively) and the separator, then its own name (func_08A7BCC0, func_08A6A40C).
GT_FUNCTION(0x08A7F8E8u, func_08A7F8E8, Void, (Game &game, Ptr<u32> out, Ptr<Object_08808D54> node, u32 stop, Ptr<u8> separator)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    *out = kEmptyString;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (func_08A7C230(game, node) != 0u && stop != func_08A7C230(game, node)) {
        const Ptr<Object_08808D54> parent = func_08A7C230(game, node);
        (void)func_08A7F8E8(game, &local_8, parent, stop, separator);
        (void)String_copy(game, pointer_cast<Object_08B88F44>(&local_C), &local_8);
        (void)String_append_text(game, pointer_cast<Object_08BEED1C>(&local_C), separator, gt_libc_strlen(game, separator));
        (void)String_assign(game, out, &local_C);
        release_string(game, local_C);
        release_string(game, local_8);
    }
    const Ptr<Object_08A7F8E8_name> name = func_08A7BCC0(game, node);
    (void)func_08A6A40C(game, frame.at(4u), name->f0);
    (void)func_08B89054(game, pointer_cast<Object_08B89054>(out), frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08A85DF8u, func_08A85DF8, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '-');
}

// Int value operators (int_value_op): func_08A85E78 (product), func_08A8639C (at least).
GT_FUNCTION(0x08A85E78u, func_08A85E78, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '*');
}

GT_FUNCTION(0x08A85EFCu, func_08A85EFC, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 holder)) {
    int_value_div(game, self, out, holder, false);
}

// Int value division (int_value_div): func_08A85FBC (remainder).
GT_FUNCTION(0x08A85FBCu, func_08A85FBC, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 holder)) {
    int_value_div(game, self, out, holder, true);
}

GT_FUNCTION(0x08A86194u, func_08A86194, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'n');
}

GT_FUNCTION(0x08A86218u, func_08A86218, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'l');
}

GT_FUNCTION(0x08A86298u, func_08A86298, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'L');
}

GT_FUNCTION(0x08A8639Cu, func_08A8639C, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, 'g');
}

// Int value operators (int_value_op): func_08A86648 (mask, virtual +0x4C), func_08A86218 (other < mine),
// func_08A86298 (other <= mine), func_08A85DF8 (difference).
GT_FUNCTION(0x08A86648u, func_08A86648, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '&', 0x4Cu);
}

// Int value operators (int_value_op): func_08A866C8 (or, virtual +0x4C), func_08A86194 (not equal); division
// (int_value_div): func_08A85EFC (quotient).
GT_FUNCTION(0x08A866C8u, func_08A866C8, Void, (Game &game, Ptr<hInt> self, u32 out, u32, u32 arguments)) {
    int_value_op(game, self, out, arguments, '|', 0x4Cu);
}

// hFileStream_destroy_and_free(this): deleting destructor — vtable 0x08CCF110, func_08A88DA4, the owned buffer +0x138
// deleted when +0x144 says so, Class_08CD7B80_destroy(+0x20), the string +0x1C, func_08A72308, 328 bytes freed.
GT_FUNCTION(0x08A89258u, hFileStream_destroy_and_free, Void, (Game &game, Ptr<Object_08A88C48> self)) {
    self->f0 = pointer_cast<Object_08A88C48_table>(methods_08CCF110);
    GT_FRAME(0x20u);
    (void)func_08A88DA4(game, self);
    if (u8_at(game, self + 324u) != 0u)
        if (const Ptr<u8> buffer = self->f20.f20.fF8.f0; buffer != 0u) (void)operator_delete_array(game, buffer);
    (void)Class_08CD7B80_destroy(game, address_of(self->f20));
    release_string(game, self->f1C);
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
        const auto count = static_cast<u32>(static_cast<s32>(self->f14.f0[1u] - self->f14.f0[0u]) >> 2);
        if (key < count) {
            (void)call_pointer(game, self->f0->f84, {address_of(local_0), self, key});
            const Ptr<Object_08A99B64_item> item = local_0;
            if (item != 0u && call_pointer(game, item->f0->f28, {item}).v0 != 0u) {
                Ptr<Object_08A99B64_target> target = local_0;
                if (target == 0u) (void)gt_core_null_object_check(game);
                (void)call_pointer(game, target->f0->f64, {target, x});
                gt_core_holder_destroy(game, &local_0);
                return;
            }
            (void)gt_core_holder_destroy(game, &local_0);
        }
    }
    const u32 set = self->f0->f88;
    const Ptr<Object_08A99B64_key_source_v2> key_source = held();
    call_address(game, set, {self, call_pointer(game, key_source->f0->f4C, {key_source}).v0, x});
}

GT_FUNCTION(0x08AA2898u, func_08AA2898, Float, (Game &game, u32 self)) {
    const Ptr<Object_08AA2898_object> object = checked_target(game, self);
    const u32 value = object->f0;
    low_word_before(game, word(game, value + 0x54u));
    const u32 answer = word(game, value + 0x54u);
    return call_pointer(game, answer, {object}).f0;
}

// func_08AA2920(holder): the held object's virtual +0x4C.
GT_FUNCTION(0x08AA2920u, func_08AA2920, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2920_object> object = checked_target(game, self);
    return call_pointer(game, object->f0->f4C, {object}).v0;
}

// func_08AA2A30(p) -> the virtual +0x3C of *p (as func_08AA2898).
GT_FUNCTION(0x08AA2A30u, func_08AA2A30, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2A30_object> object = checked_target(game, self);
    const u32 value = object->f0;
    low_word_before(game, word(game, value + 0x3Cu));
    const u32 answer = word(game, value + 0x3Cu);
    return call_pointer(game, answer, {object}).v0;
}

// Smart-pointer virtuals: func_08AA2AFC(p) -> the virtual at +0x30 of *p; func_08AA2898(p) -> +0x54
// (as a tail call).
GT_FUNCTION(0x08AA2AFCu, func_08AA2AFC, Word, (Game &game, u32 self)) {
    const Ptr<Object_08AA2AFC_object> object = checked_target(game, self);
    GT_FRAME(0x10u);
    return call_pointer(game, object->f0->f30, {object}).v0;
}

// func_08AA4294(string *out): out = the string func_08AA45F8 makes, with 128 bytes reserved
// (func_08B864EC).
GT_FUNCTION(0x08AA4294u, func_08AA4294, Void, (Game &game, Ptr<Object_08A5D460> out)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    out->f4 = kEmptyString;
    out->f0 = 0u;
    (void)func_08B864EC(game, address_of(out->f4), 128u);
    (void)func_08AA45F8(game, address_of(local_4));
    (void)String_assign(game, address_of(out->f4), &local_4);
    release_string(game, local_4);
}

// func_08AA6740(this): constructor — base func_08A71E28, an empty tree at +0x4, an empty string vector at +0x1C
// (func_08C30E0C on a zero-size block), +0x28 = 12.
GT_FUNCTION(0x08AA6740u, func_08AA6740, Void, (Game &game, Ptr<Object_08AA6740> self, u32 source)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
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
    (void)func_08C30E0C(game, data, 0u, &local_4);
    release_string(game, local_4);
    self->f20 = self->f1C;
    self->f28 = 12u;
}

// func_08AACD84(this, entry): under the lock at +0x84, the pair {entry's name, its hash (gt_game_crc32)} is
// inserted into the table at +0x68 (func_08C34904).
GT_FUNCTION(0x08AACD84u, func_08AACD84, Void, (Game &game, Ptr<Object_08AACD84> self, Ptr<Object_08A69528> entry)) {
    GT_FRAME(0x30u);
    (void)gt_libc_page_heap_heap_lock(game, self + 0x84u);
    (void)String_copy(game, frame.at(4u), address_of(entry->f4));
    const Ptr<u8> name = entry->f4;
    put(game, frame.at(8u), gt_game_crc32(game, 0u, name, word(game, name - 12u)));
    (void)func_08C34904(game, address_of(self->f68), frame.at(4u));
    release_string(game, word(game, frame.at(4u)));
    gt_libc_page_heap_heap_unlock(game, self + 0x84u);
}

// func_08AAD8BC(table, holder *out, key, const stamp *) -> 1 and *out = the cached holder when the
// slot for (key, stamp) holds exactly that key, key's +0x14 word and stamp; else 0.
GT_FUNCTION(0x08AAD8BCu, func_08AAD8BC, Word, (Game &game, u32 kRegistry, u32 out, Ptr<Object_08808D54> key, Ptr<u32> stamp)) {
    u32 hit = 0u;
    if (key != 0u) {
        const Ptr<Object_08AAD8BC_slot> slot = cache_slot(game, kRegistry, key, stamp);
        if (slot->f0 == key && slot->f4 == key->f14 &&
            slot->f8 == *stamp) {
            hit = 1u;
            if (out != slot + 0xCu) {
                GT_FRAME(0x10u);
                (void)gt_core_holder_reset(game, out, slot->fC);
            }
        }
    }
    return hit;
}

// func_08AAD93C(table, key, const stamp *, const holder *value): stores (key, key's +0x14 word,
// stamp, value) in the key's slot.
GT_FUNCTION(0x08AAD93Cu, func_08AAD93C, Void, (Game &game, u32 table, Ptr<Object_08808D54> key, Ptr<Object_08A6A23C_1> stamp, Ptr<Object_08AAD93C_3> value)) {
    if (key == 0u) return;
    const Ptr<Object_08AAD93C_slot> slot = cache_slot(game, table, key, stamp);
    slot->f0 = key;
    slot->f4 = key->f14;
    {
        GT_FRAME(0x10u);
        func_08A6A23C(game, address_of(slot->f8), stamp);
    }
    if (slot + 0xCu != value) gt_core_holder_reset(game, slot + 0xCu, value->f0);
}

// func_08AB37F0(holder *out, x) -> out: out = the name (StringObject_make) a builder (func_08AB3560 /
// Class_08CD5768_destroy) writes for x's +0x14 (func_08A9E8E8).
GT_FUNCTION(0x08AB37F0u, func_08AB37F0, Void, (Game &game, u32 out, Ptr<hString> x, u32 count, Ptr<u32> items)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08AB34FC, local_8, 8u);
    local_4 = kEmptyString;
    (void)func_08AB3560(game, &local_8, address_of(local_4), count, items);
    (void)func_08A9E8E8(game, address_of(local_8), x->f14);
    (void)StringObject_make(game, out, &local_4);
    (void)Class_08CD5768_destroy(game, &local_8);
    release_string(game, local_4);
}

// func_08AB38AC(string *out, cursor) -> out: the next item's text (its virtual +0xC) or empty; the cursor
// (+0x2C into +0x28, +0x24 items) advances either way.
GT_FUNCTION(0x08AB38ACu, func_08AB38AC, Word, (Game &game, Ptr<Object_08AB34FC> out, Ptr<Object_08AB34FC> cursor)) {
    constexpr u32 kEmptyString = &g_08D74FDC;
    out->f0 = kEmptyString;
    u32 index = cursor->f2C;
    const u32 item = cursor->f28[index];
    if (item != 0u && static_cast<s32>(index) < static_cast<s32>(cursor->f24)) {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_4, 4u);
        (void)call_slot(game, item, 0xCu, {address_of(local_4), item});
        (void)String_assign(game, pointer_cast<u32>(out), &local_4);
        release_string(game, local_4);
        index = cursor->f2C;
    }
    cursor->f2C = index + 1u;
    return out;
}

// Class_08CD5798_destroy_and_free(this): deleting destructor — vtable 0x08CD5798, strings +0x2C / +0x28, the vector +0x1C
// (func_08C2BF24, storage freed), base func_08A5BB5C, 60 bytes.
GT_FUNCTION(0x08AB5354u, Class_08CD5798_destroy_and_free, Void, (Game &game, Ptr<Object_08AB500C> self)) {
    self->f0 = methods_08CD5798;
    GT_FRAME(0x30u);
    release_string(game, self->f2C);
    release_string(game, self->f28);
    (void)func_08C2BF24(game, self->f1C.f0, self->f1C.f4);
    if (const Ptr<u32> data = pointer_cast<u32>(self->f1C.f0); data != 0u)
        (void)free_memory(game, data);
    (void)func_08A5BB5C(game, address_of(self->f0));
    free_memory(game, self);
}

// func_08AB9BF4 with other constants:
GT_FUNCTION(0x08AB96C0u, func_08AB96C0, Void, (Game &game, Ptr<Object_08AB94E4> self)) {
    {
        self->f0 = methods_08CD5F48;
        push_list_node(game, self, self + 4u, &g_08D7717C);
    }
    func_08C3C048(game, address_of(self->fC), self);
}

// func_08AB9BF4(this): vtable 0x08CD5F48, the node +0x4 pushed on the list at 0x08D7717C, then func_08C3C048(this + 0xC,
// this) (tail call).
GT_FUNCTION(0x08AB9BF4u, func_08AB9BF4, Void, (Game &game, Ptr<Object_08AB94E4> self)) {
    {
        self->f0 = methods_08CD5F48;
        push_list_node(game, self, self + 4u, &g_08D7717C);
    }
    func_08C3C048(game, address_of(self->fC), self);
}

// func_08ABA00C(this): vtable 0x08CD5FB8, the node +0x4 pushed on the list at 0x08D77180, func_08C3C138(this + 0xC,
// this), +0x18 = -1.
GT_FUNCTION(0x08ABA00Cu, func_08ABA00C, Void, (Game &game, Ptr<Object_08AB9E30> self)) {
    {
        self->f0 = methods_08CD5FB8;
        push_list_node(game, self, self + 4u, &g_08D77180);
    }
    {
        GT_FRAME(0x10u);
        (void)func_08C3C138(game, address_of(self->fC), self);
    }
    self->fC.fC[0u] = 0xFFFFFFFFu;
}

// func_08ABBB90 with other constants:
GT_FUNCTION(0x08ABB368u, func_08ABB368, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    push_list_node(game, self, self + 4u, &g_08D77188);
}

GT_FUNCTION(0x08ABBB90u, func_08ABBB90, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    push_list_node(game, self, self + 4u, &g_08D77188);
}

GT_FUNCTION(0x08ABBCB0u, func_08ABBCB0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    push_list_node(game, self, self + 4u, &g_08D7718C);
}

GT_FUNCTION(0x08ABC5E0u, func_08ABC5E0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    push_list_node(game, self, self + 4u, &g_08D7718C);
}

GT_FUNCTION(0x08ABC734u, func_08ABC734, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    push_list_node(game, self, self + 4u, &g_08D77190);
}

// Holder virtuals: func_08ABC8B4 (slot +0x40, five arguments), func_08ABC9D0 (slot +0x30, the last a
// bool, 0 without an object), func_08ABBE30 (slot +0x20).
GT_FUNCTION(0x08ABC8B4u, func_08ABC8B4, Void, (Game &game, Ptr<Object_08ABC8B4> holder, u32 a, u32 b, u32 a3)) {
    holder_call5_void(game, holder, a, b, a3, 0x40u, 0xFFFFFFFFu, false);
}

GT_FUNCTION(0x08ABC8F4u, func_08ABC8F4, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x60u);
}

GT_FUNCTION(0x08ABCA74u, func_08ABCA74, Word, (Game &game, Ptr<Object_08ABCA48> holder, u32 x)) {
    return holder_call_or0(game, holder, x, 0x48u);
}

// Holder virtuals: func_08ABCAA4 / func_08ABCA74 (+0x4C / +0x48, 0 for null), func_08ABB61C (+0x3C),
// func_08ABB550 (+0x34 with the object alone, 0 for null).
GT_FUNCTION(0x08ABCAA4u, func_08ABCAA4, Word, (Game &game, u32 holder, u32 x)) {
    return holder_call_or0(game, holder, x, 0x4Cu);
}

GT_FUNCTION(0x08ABCAD4u, func_08ABCAD4, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x50u);
}

GT_FUNCTION(0x08ABCB0Cu, func_08ABCB0C, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x54u);
}

GT_FUNCTION(0x08ABCB44u, func_08ABCB44, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x58u);
}

// Holder virtuals with two arguments: func_08ABCB7C / func_08ABCB44 / func_08ABCB0C / func_08ABCAD4 /
// func_08ABC8F4 (+0x5C / +0x58 / +0x54 / +0x50 / +0x60).
GT_FUNCTION(0x08ABCB7Cu, func_08ABCB7C, Word, (Game &game, u32 holder, u32 a, u32 b)) {
    return holder_call4(game, holder, a, b, 0x5Cu);
}

// List constructors (vtable, node +0x4 on a global list): func_08ABCD64 (0x08CD6248, list 0x08D77190), func_08ABC5E0
// (0x08CD61C0, 0x08D7718C), func_08ABBB90 (0x08CD6140, 0x08D77188).
GT_FUNCTION(0x08ABCD64u, func_08ABCD64, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    push_list_node(game, self, self + 4u, &g_08D77190);
}

// func_08ABDD54(): the word 0x08CFFB48 = func_08B1D7F0(0x08CB45D4, 0x08CB45EC) the first time, unless 0x08CFFB44 is set.
GT_FUNCTION(0x08ABDD54u, func_08ABDD54, Word, (Game &game)) {
    const u32 answer = g_08CFFB44;
    const u32 result = answer;
    if (answer != 0u) return result;
    return init_once(game, table_08CFFB48, text_08CB45D4, text_08CB45EC);
}

// func_08ACB0D8(out): out = {a new 1-byte object, the guarded static}.
GT_FUNCTION(0x08ACB0D8u, func_08ACB0D8, Void, (Game &game, Ptr<Object_08ACB0D8> out)) {
    {
        GT_FRAME(0x10u);
        const u32 created = static_cast<u32>(operator_new(game, 1u));
        if (0u != 0u) (void)call_address(game, 0u, {created});
        out->f0 = created;
    }
    guarded_static_object(game, &g_08D771A8, &g_08D771B0, methods_08CD6940);
    out->f4 = &g_08D771B0;
}

// func_08ACB6A0(out): out = {a new 152-byte object constructed by 0x08ACB168, the guarded static}.
GT_FUNCTION(0x08ACB6A0u, func_08ACB6A0, Void, (Game &game, Ptr<Object_08ACB6A0> out)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACB168> created = static_cast<u32>(operator_new(game, 152u));
        if (0x08ACB168u != 0u) (void)func_08ACB168(game, created);
        out->f0 = created;
    }
    guarded_static_object(game, table_08D771C8, table_08D77238, methods_08CD69E8);
    out->f4 = table_08D77238;
}

// func_08ACF49C(this): after func_08B1C468 / func_08B1C3F8 / func_08B1C374, drains the other bank's queue
// (each shared pointer released, chunks walked back through +0x80) and posts func_08ABFC38 to the scheduler
// 0x08D771D0 (func_08ABFF20).
GT_FUNCTION(0x08ACF49Cu, func_08ACF49C, Void, (Game &game, Ptr<Object_08ACEFD4> self)) {
    {
        GT_FRAME(0x20u);
        (void)func_08B1C468(game);
        (void)func_08B1C3F8(game);
        (void)func_08B1C374(game);
        const u32 queue = (self + 128u + (self->fB8.f28.f18 ^ 1u) * 24u);
        const Ptr<Object_08ACF49C_chunk> chunk = queue + 20u;
        const Ptr<Object_08ACF49C_cursor> cursor = queue + 24u;
        const u32 start = word(game, queue + 16u);
        while (cursor->f0 != start) {
            if (const Ptr<Object_08ACF49C_at_> at = cursor->f0; at != chunk->f0) {
                cursor->f0 = at - 8u;
            } else {
                const Ptr<Object_08ACF49C_at_> previous = at->f80;
                cursor->f0 = previous + 120u;
                chunk->f0 = previous;
            }
            release_shared(game, cursor->f0->f4);
        }
        put(game, queue + 28u, 0u);
    }
    func_08ABFF20(game, &g_08D771D0, 0x08ABFC38u);
}

// func_08AD61B0(this, volume): applies a voice's settings (+0x24) — volume (+0xC x volume), looping by +0x34
// (func_08ABB57C / func_08ABB6A4 with the loop count, or the truncated +0x10), pitch, pan (+0x18, byte +0x1C /
// 127) — and starts it (func_08ABB64C) the first time (+0x1D).
GT_FUNCTION(0x08AD61B0u, func_08AD61B0, Void, (Game &game, Ptr<Object_08AD61B0> self, float volume)) {
    u32 voice;
    {
        GT_FRAME(0x10u);
        (void)func_08ABB72C(game, pointer_cast<Object_08ABB72C>(self->f24), hot::psp_mul(self->fC, volume));
        if (const u32 loops = self->f34; loops != 0u) {
            (void)func_08ABB57C(game, self->f24, 1u);
            (void)func_08ABB6A4(game, pointer_cast<Object_08ABB6A4>(self->f24), self->f34);
            (void)func_08ABB700(game, self->f24, hot::psp_mul(self->f14, self->f10));
        } else {
            (void)func_08ABB57C(game, self->f24, 0u);
            (void)func_08ABB6A4(game, pointer_cast<Object_08ABB6A4>(self->f24), static_cast<u32>(trunc_word(self->f10)));
            (void)func_08ABB700(game, self->f24, self->f14);
        }
        const float pan = hot::psp_mul(static_cast<float>(self->f1C), std::bit_cast<float>(0x3C010204u));
        (void)func_08ABB6D4(game, pointer_cast<Object_08ABB6D4>(self->f24), self->f18, pan);
        const u32 answer = self->f1D;
        if (answer != 0u) return;
        voice = self->f24;
        self->f1D = 1u;
    }
    func_08ABB64C(game, pointer_cast<Object_08ABB64C>(Ptr<Object_08ABB57C>(voice)));
}

// Status refreshes: func_08AE2B7C's twin func_08AE28E0 (func_08AE8658, bits 0x160 kept, bit 1 from bit 6).
GT_FUNCTION(0x08AE28E0u, func_08AE28E0, Void, (Game &game, Ptr<Object_08AE28E0> self)) {
    refresh_status(game, self, 0x08AE8658u, 0x160u, true);
}

// func_08AE63E0(volume): every live voice of the ring at 0x08D40938 loses its pending bits (+0xC & ~0x140)
// and, unless paused (bits 2 / 9), gets the master volume (x, scaled by 0x08CB6134 and truncated; times its
// sound's factor +0x14 in 4.12 when flagged +0x2 bit 10) through func_08AE6268; a voice without a live
// next sound also drops bit 1.
GT_FUNCTION(0x08AE63E0u, func_08AE63E0, Void, (Game &game, float master_volume)) {
    const u32 head = g_08D40938;
    const auto volume = static_cast<u32>(trunc_word(hot::psp_mul(master_volume, g_08CB6134)));
    auto live = [&](Ptr<Object_08AE63E0_node_live> node) { return static_cast<s32>(node->f8) < 0 ? 0u : node.address; };
    GT_FRAME(0x10u);
    for (Ptr<Object_08AE6268> node = live(head); node != 0u; node = live(node->f4)) {
        const u32 flags = node->fC;
        const Ptr<Object_08AE63E0_sound> sound = address_of(node->f10->f70);
        node->fC = flags & 0xFFFFFEBFu;
        if ((flags & 516u) != 0u) continue;
        u32 level = volume;
        if ((sound->f2 & 1024u) != 0u) {
            const auto product = static_cast<u32>(static_cast<s32>(volume) *
                                                            sound->f14);
            level = static_cast<u32>(static_cast<s32>(product) >> 12);
        }
        (void)func_08AE6268(game, node, level);
        if (live(pointer_cast<Object_08AE63E0_node_live>(node->f18)) == 0u) node->fC &= ~2u;
    }
}

// func_08AF0A74(_, x, y): the entry func_08AEFD90 finds (when func_08AEFCF0 accepts it) takes (x, y), each
// clamped to [0, the limit at 0x08CB6164] and scaled by 0x08CB6168, as truncated halfwords (+0x14 / +0x16),
// then func_08AEFD48.
GT_FUNCTION(0x08AF0A74u, func_08AF0A74, Void, (Game &game, u32 index, float x, float y)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AEFCF0> entry = func_08AEFD90(game, index, text_08C92358);
    if (entry == 0u) return;
    const u32 answer = func_08AEFCF0(game, entry);
    if (answer == 0u) return;
    const float limit = g_08CB6164;
    auto clamp = [&](float value) {
        if (!(value < limit)) return limit;
        if (value < 0.0f) return 0.0f;
        return value;
    };
    const float scale = g_08CB6168;
    const float cy = hot::psp_mul(clamp(y), scale), cx = hot::psp_mul(clamp(x), scale);
    entry->f16 = static_cast<u16>(trunc_word(cy));
    entry->f14 = static_cast<u16>(trunc_word(cx));
    func_08AEFD48(game, entry);
}

// Word vectors: func_08AF2654(this, x) (at +0x4, grown by func_08C3F648), func_089AD6FC (at +0x12C,
// func_08BFAA94).
GT_FUNCTION(0x08AF2654u, func_08AF2654, Void, (Game &game, Ptr<Object_08869D1C_1> owner, u32 x)) {
    push_word_void(game, owner, x, 0x4u, 0x08C3F648u);
}

// func_08AF7618(this, x): func_08C4045C(x, this + 4); clears bit 0 of the byte +0x0 when x's range is not
// empty (as func_08AF7684).
GT_FUNCTION(0x08AF7618u, func_08AF7618, Void, (Game &game, Ptr<Object_08AF7618> self, Ptr<Object_08AF7460_1> x)) {
    {
        GT_FRAME(0x10u);
        (void)func_08C4045C(game, x, address_of(self->f4));
    }
    if (!range_nonempty(game, x)) return;
    const u32 answer = self->f0 & ~1u;
    self->f0 = static_cast<u8>(answer);
}

// func_08B0B630(this): releases the decoded buffer +0x4 (func_08B0B59C, then freed) after running the
// per-entry callback +0x18 over its entries (the +0x0 table's count +0xC, else the buffer's big-endian
// count).
GT_FUNCTION(0x08B0B630u, func_08B0B630, Void, (Game &game, Ptr<Object_08A3D710> self)) {
    if (self->f0 == 0u && self->f4 == 0u) return;
    u32 buffer;
    {
        GT_FRAME(0x10u);
        if (self->f18 != 0u) {
            for (s32 i = 0;; ++i) {
                const Ptr<Object_08B0B630_table> table = self->f0;
                const u32 count = table != 0u ? u32(table->fC) : swap_bytes(self->f4->f0[3u]);
                if (!(i < static_cast<s32>(count))) break;
                (void)call_pointer(game, self->f18, {self, static_cast<u32>(i)});
            }
        }
        buffer = self->f4;
        if (buffer == 0u) return;
        self->f4 = 0u;
        (void)func_08B0B59C(game, buffer);
    }
    gt_libc_free(game, buffer);
}

GT_FUNCTION(0x08B0CE8Cu, func_08B0CE8C, Void, (Game &game, Ptr<Object_08B0CE8C> self)) {
    self->f0 = pointer_cast<Object_08B0D01C_table>(methods_08CD7B98);
    push_list_node(game, self, self + 4u, &g_08D7734C);
}

// func_08B0DF38(request): resets a request — state +0x7C = 4, kind +0x94 = 5, its fields cleared and the
// 60-byte result (+0xA8) set from func_08B0CE58.
GT_FUNCTION(0x08B0DF38u, func_08B0DF38, Void, (Game &game, Ptr<Object_08B0DF38> self)) {
    self->f7C = 4u;
    self->f94 = 5u;
    for (const u32 at : {48u, 52u, 56u, 80u, 84u, 88u}) put(game, self + at, 0u);
    self->f68 = 0u;
    for (const u32 at : {120u, 116u, 112u, 108u, 144u, 164u}) put(game, self + at, 0u);
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08B0CE58, local_0, 0u);
    (void)func_08B0CE58(game, &local_0);
    copy60(game, self + 168u, address_of(local_0));
    self->fF4 = 0u;
    self->fE8 = 0u;
    self->fE9 = 0u;
    self->fEC = 0u;
    self->fF0 = 0u;
}

// the base (func_08B11BF0), then the node at +0x4F0 pushed on the list at 0x08D77350
GT_FUNCTION(0x08B12180u, func_08B12180, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> text, u32 table, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B11BF0(game, self, text, table, third);
    }
    push_list_node(game, self, self + 1264u, &g_08D77350);
}

// func_08B12784(this, target): target +0xA8 = the 60-byte state this's virtual +0xA0(&s, target) builds.
GT_FUNCTION(0x08B12784u, func_08B12784, Void, (Game &game, Ptr<Object_08B0CE24> self, Ptr<Object_08B0DC34> target)) {
    GT_FRAME(0x90u);
    (void)call_slot(game, self, 0xA0u, {frame.at(64u), self, target});
    for (u32 i = 0; i < 64u; i += 4u) put(game, frame.at(i), word(game, frame.at(64u + i)));
    copy60(game, target + 168u, frame.at(0u));
}

// the base (func_08B14BEC), then the node at +0xA8 pushed on the list at 0x08D77350
GT_FUNCTION(0x08B14C80u, func_08B14C80, Void, (Game &game, Ptr<u32> self, u32 first_text, u32 second_text, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B14BEC(game, self, first_text, second_text, third);
    }
    push_list_node(game, self, self + 168u, &g_08D77350);
}

// func_08B14FA8 / func_08B14C80 / func_08B12180(self): the base (func_08B14D28 / func_08B14BEC / func_08B11BF0), then
// the node +0xA8 (+0x4F0 for the last) pushed on the list at 0x08D77350.
GT_FUNCTION(0x08B14FA8u, func_08B14FA8, Void, (Game &game, Ptr<u32> self, u32 first_text, u32 second_text, u32 third)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B14D28(game, self, first_text, second_text, third);
    }
    push_list_node(game, self, self + 168u, &g_08D77350);
}

GT_FUNCTION(0x08B1A744u, func_08B1A744, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    push_list_node(game, self, self + 4u, &g_08D773D8);
}

// func_08B1A7FC(this): vtable 0x08CD9328 and the node +0x4 pushed on the list at 0x08D773D8.
GT_FUNCTION(0x08B1A7FCu, func_08B1A7FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9328;
    push_list_node(game, self, self + 4u, &g_08D773D8);
}

// func_08B1A8E4 with other constants:
GT_FUNCTION(0x08B1A9C4u, func_08B1A9C4, Void, (Game &game, Ptr<Object_08B1A9C4> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D773DC);
    self->fC = a2;
    self->f8 = value;
}

// func_08B1B858(this, a, b): +0x0 = a, +0x4 = b, the node +0x8 pushed on the list at 0x08D773E0.
GT_FUNCTION(0x08B1B858u, func_08B1B858, Void, (Game &game, Ptr<Object_08B1B858> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    push_list_node(game, self, self + 8u, &g_08D773E0);
}

// func_08B1B858 with other constants:
GT_FUNCTION(0x08B1B8CCu, func_08B1B8CC, Void, (Game &game, Ptr<Object_08B1B8CC> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    push_list_node(game, self, self + 8u, &g_08D773E0);
}

GT_FUNCTION(0x08B2B080u, func_08B2B080, Void, (Game &game, Ptr<Object_08B2B080> self)) {
    self->f0 = methods_08CDA6C0;
    push_list_node(game, self, self + 4u, &g_08D773F4);
}

GT_FUNCTION(0x08B2DE18u, func_08B2DE18, Void, (Game &game, Ptr<Object_08B2DE18> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D773F8);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B3373Cu, func_08B3373C, Void, (Game &game, Ptr<Object_08B3373C> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D77400);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B3375Cu, func_08B3375C, Void, (Game &game, Ptr<Object_08B3375C> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D77400);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B34138u, func_08B34138, Void, (Game &game, Ptr<Object_08B34138> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D77404);
    self->fC = a2;
    self->f8 = value;
}

GT_FUNCTION(0x08B34208u, func_08B34208, Void, (Game &game, Ptr<Object_08B34208> self, u32 value, u32 a2)) {
    push_list_node(game, self, self, &g_08D77404);
    self->fC = a2;
    self->f8 = value;
}

} // namespace gt::game
