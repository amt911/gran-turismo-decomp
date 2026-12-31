// Functions from 08AD4000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08A009BC with other constants:
GT_FUNCTION(0x08AD4004u, func_08AD4004, Word, (Game &game, Ptr<Object_08AD4004> self)) {
    const u32 flags = self->flags | 0x8000u;
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08AD4014u, func_08AD4014, Word, (Game &game, Ptr<Object_08AD4004> self)) {
    return func_08AD4004(game, self);
}

// initialize_taken_pool_object(this, a, b): byte +0x4 = b with the second byte of that word cleared, +0x14 = a, +0x1C = 0, the half
// +0x6 = 0xEFFF, +0x8 = +0xC = +0x10 = +0x18 = 0.
GT_FUNCTION(0x08AD401Cu, initialize_taken_pool_object, Void, (Game &game, Ptr<Object_08AD401C> self, Ptr<Object_08869CCC_1> value, u32 slot_index)) {
    put8(game, self + 4u, slot_index & 255u);
    const u32 head = self->head;
    self->f14 = value;
    self->head = head & ~0xFF00u;
    self->f1C = 0u;
    put16(game, self + 6u, 0xEFFFu);
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f18 = 0u;
}

// func_08895F44 with other constants:
GT_FUNCTION(0x08AD406Cu, func_08AD406C, Word, (Game &game, Ptr<Object_08AD406C> self, u32 expected_value)) {
    const u32 value = self->f14;
    return value == expected_value ? 1u : 0u;
}

// func_08AD408C with other constants:
GT_FUNCTION(0x08AD407Cu, func_08AD407C, Word, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtable6D38 = methods_08CD6D38;
    *object = kVtable6D38;
    return kVtable6D38;
}

// Constructors: func_08AD408C (vtable), Class_08CD5F38_construct_2 (vtable, cleared fields), construct_scroll_box_base (the base
// constructor mBox_construct_2, then vtables at +0x38 and +0x0).
GT_FUNCTION(0x08AD408Cu, func_08AD408C, Void, (Game &game, Ptr<u32> object)) {
    constexpr u32 kVtable6D38 = methods_08CD6D38;
    *object = kVtable6D38;
}

GT_FUNCTION(0x08AD409Cu, func_08AD409C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    return methods_08CD6D70;
}

GT_FUNCTION(0x08AD40ACu, func_08AD40AC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    return methods_08CD6D70;
}

// Class_08CD6DA8_construct(this): Class_08CD6E20_construct(this), vtable 0x08CD6DA8, +0x68 = -1, +0x70 = +0x64 = +0x6C = 0.
GT_FUNCTION(0x08AD40BCu, Class_08CD6DA8_construct, Void, (Game &game, Ptr<Object_08AD40BC> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD6E20_construct(game, self);
    }
    self->method_table = methods_08CD6DA8;
    self->f68 = 0xFFFFFFFFu;
    self->f70 = 0u;
    self->f64 = 0u;
    self->f6C = 0u;
}

// 0x08AD4100: base constructor, vtable at +0, -1 at +0x68, zero at +0x70/+0x64/+0x6C; v0 = the vtable.
GT_FUNCTION(0x08AD4100u, Class_08CD6DA8_construct_2, Word, (Game &game, Ptr<Object_08AD40BC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6E20_construct(game, self);
    self->method_table = methods_08CD6DA8;
    self->f68 = 0xFFFFFFFFu;
    self->f70 = 0u;
    self->f64 = 0u;
    self->f6C = 0u;
    return methods_08CD6DA8;
}

GT_FUNCTION(0x08AD4144u, func_08AD4144, Void, (Game &)) {
}

// 0x08AD414C: the same shape with vtable 0x08CD6DA8 and base destructor 0x08AD4430.
GT_FUNCTION(0x08AD414Cu, func_08AD414C, Void, (Game &game, Ptr<Object_08AD40BC> self)) {
    self->method_table = methods_08CD6DA8;
    func_08AD4430(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AD415Cu, func_08AD415C, Void, (Game &game, Ptr<Object_08AD40BC> self)) {
    self->method_table = methods_08CD6DA8;
    func_08AD4430(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AD416Cu, Class_08CD6DA8_destroy_and_free, Void, (Game &game, Ptr<Object_08AD40BC> self)) {
    self->method_table = methods_08CD6DA8;
    {
        GT_FRAME(0x10u);
        func_08AD4430(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Resets the three words at +0x68.
GT_FUNCTION(0x08AD41A0u, func_08AD41A0, Word, (Game &game, Ptr<Object_08AD41A0> self)) {
    self->f68 = 0xFFFFFFFFu;
    self->f70 = 0u;
    self->f6C = 0u;
    return 0xFFFFFFFFu;
}

// advance_timed_sequence(self; f12 = dt): a timed state. s = self[0x64] (a record {halfword type, halfword percent, halfword next}): s == 0 or
// query_exit_game_flag(self) != 0 ends with the tail call of the virtual slot 0 of self's vtable (self). Otherwise t = self[0x70] + dt is stored back;
// length = (float)s[2] / 100.0f and the fraction f = length == 0 ? 0 : t / length, clamped to 1.0f (a2 = 1 when f >= 1.0f, else 0).
// By the type s[0] (0 .. 5; the jump table at 0x08C907E0): 1: self[0x68] = s[2] and the reset below; 2: self[0x6C] = f; 3: self[0x6C] = 1.0f; 4:
// self[0x6C] = 1.0f - f; 5: self[0x6C] = 0; 0 and other: nothing. The reset (types 1 and any with a2 = 1): self[0x70] = 0 and self[0x64] = (s[4] == 0
// ? 0 : s + 4), the next record.
// leftover is what the asm leaves: the table slot address (0x08C907E0 + 4 * type) for types 0 .. 5, type * 4 above, the new self[0x64] after a reset.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08AD41B4u, advance_timed_sequence, Word, (Game &game, Ptr<Object_08AD41B4> self, u32, u32, float dt)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD41B4_result> record = self->record;
    if (record == 0u || query_exit_game_flag(game) != 0u) {
        return call_slot(game, self, 0u, {self}).v0;
    }
    const float elapsed = self->elapsed_time + dt;
    self->elapsed_time = elapsed;
    const u32 raw_length = record->raw_length;
    const float length = static_cast<float>(signed_of(raw_length)) / std::bit_cast<float>(0x42C80000u);
    float f = 0.0f;
    if (!(length == 0.0f)) f = elapsed / length;
    bool done;
    if (std::bit_cast<float>(0x3F800000u) <= f) {
        done = true;
        f = 1.0f;
    } else {
        done = false;
    }
    const u32 type = record->type;
    Ptr<Object_08AD41B4_result> leftover = type << 2u;
    bool reset = done;
    if (type < 6u) {
        leftover = methods_08C907E0 + 4u * type;
        switch (type) {
        case 1:
            self->raw_length = raw_length;
            reset = true;
            break;
        case 2:
            self->f6C = f;
            break;
        case 3:
            self->f6C = 1.0f;
            break;
        case 4:
            self->f6C = 1.0f - f;
            break;
        case 5:
            self->f6C = 0.0f;
            break;
        default:
            break;
        }
    }
    Ptr<Object_08AD41B4_result> result = leftover;
    if (reset) {
        self->elapsed_time = 0.0f;
        leftover = record + 4u;
        if (record->f4 == 0u) leftover = 0u;
        result = leftover;
        self->record = leftover;
    }
    return result;
}

GT_FUNCTION(0x08AD4304u, func_08AD4304, Void, (Game &)) {
}

// Keeps the pair's second word, hands the first to virtual +0x68 and finishes with virtual +0x58.
GT_FUNCTION(0x08AD4344u, store_pair_and_invoke_two_virtuals, Word, (Game &game, Ptr<Object_08AD4344> self, Ptr<Object_08AD4344_1> pair_value)) {
    u32 last = 0u;
    {
        GT_FRAME(0x10u);
        const u32 second = pair_value->f4;
        const Ptr<Object_08AD4344_table> table = self->f0;
        self->f64 = second;
        const u32 method = table->f68;
        call_pointer(game, method, {self, pair_value->f0, method});
        const Ptr<Object_08AD4344_table> vtable = self->f0;
        low_word_before(game, vtable);
        last = vtable->last;
    }
    return call_address(game, last, {self}).v0;
}

// Calls 08AD023C on self, then sets self's vtable to 08CD6E20 and stores self at the global 08D404DC.
GT_FUNCTION(0x08AD43C0u, Class_08CD6E20_construct, Void, (Game &game, Ptr<Object_08AD40BC> self)) {
    GT_FRAME(0x10u);
    {
        Class_08CD6B88_construct_2(game, pointer_cast<Object_08ACFF80>(self));
    }
    const u32 vtable = pointer_cast<Object_08AD4344_table>(methods_08CD6E20);
    self->method_table = vtable;
    g_current_instance = self;
}

// 0x08AD43F8: base 0x08AD023C(this), vtable at this, the singleton slot at 0x08D404DC holds this; v0 = vtable.
GT_FUNCTION(0x08AD43F8u, Class_08CD6E20_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD6B88_construct_2(game, pointer_cast<Object_08ACFF80>(self));
    *self = methods_08CD6E20;
    g_current_instance = self;
    return methods_08CD6E20;
}

GT_FUNCTION(0x08AD4430u, func_08AD4430, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6E20;
    g_current_instance = 0u;
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
}

// func_08ABCF2C with other constants:
GT_FUNCTION(0x08AD4448u, func_08AD4448, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6E20;
    g_current_instance = 0u;
    func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
}

// Class_08CD62B8_destroy_and_free with other constants:
GT_FUNCTION(0x08AD4460u, Class_08CD6E20_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        *self = methods_08CD6E20;
        g_current_instance = 0u;
        func_08ACFFC4(game, pointer_cast<Object_08ACFF80>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AD449Cu, func_08AD449C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD44A4u, func_08AD44A4, Void, (Game &)) {
}

GT_FUNCTION(0x08AD44ACu, func_08AD44AC, Void, (Game &)) {
}

// reset_static_event_handler_state(this): the 4 x 16 bytes from +0x9C cleared, gt_libc_memset(this, 0, 128), then +0x80 = 0x08AD45EC, +0xDC = 0, bytes
// +0x85 and +0x84 = 0, +0xE4 = +0xE0 = 0.
GT_FUNCTION(0x08AD454Cu, reset_static_event_handler_state, Void, (Game &game, Ptr<Object_08AD454C> self)) {
    for (u32 offset = 0u; offset < 64u; offset += 4u) put(game, self + 156u + offset, 0u);
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, address_of(self->f0), 0u, 128u);
    }
    self->fDC = 0u;
    self->f80 = 0x08AD45ECu;
    self->f85 = 0u;
    self->fE4 = 0u;
    self->fE0 = 0u;
    self->f84 = 0u;
}

GT_FUNCTION(0x08AD45ECu, func_08AD45EC, Void, (Game &)) {
}

GT_FUNCTION(0x08AD45F4u, prepare_animation_transform_and_dispatch, Void, (Game &game, Ptr<Object_08AD45F4> self, u32 first, u32 second)) {
    constexpr u32 kAnimationTable = methods_08C907F8;
    GT_FRAME(0x50u);
    const Ptr<Object_08AD45F4_record> record = address_of(self->records[self->record_index]);
    const u32 flags = self->flags;
    u32 mode = record->f0 != 1u ? 0u : 2u;
    mode |= flags;
    if (static_cast<s32>(mode) >= 4) mode = 0u;
    mode <<= 2;
    for (u32 offset = 0u; offset <= 0x30u; offset += 4u) put(game, self + offset, 0u);
    const s32 steps = static_cast<s32>(record->steps);
    const float angle = static_cast<float>(steps) * std::bit_cast<float>(0x40C90FDBu);
    const float scaled = angle * std::bit_cast<float>(0x37BE37C6u);
    const float squared = scaled * scaled;
    const float negative_half = scaled * -0.5f;
    const float half = scaled * 0.5f;
    const float root = std::sqrt(squared + 4.0f);
    const float cubic = scaled * half;
    const float turned = (cubic + negative_half * root) + 1.0f;
    self->f34 = turned;
    put_float(game, frame.at(0x14u), std::bit_cast<float>(0x39156593u));
    self->f38 = (1.0f - turned) * record->fC;
    func_08AD7334(game, frame.at(0u));
    func_08AD791C(game, frame.at(0u), record->fC, static_cast<float>(steps), 250.0f);
    // mtv zero,S012; lv.s S010,0xC(sp); lv.s S011,0x10(sp); vmov.s S013,S012; lv.s S000..S002 from sp+0/4/8; vmov.s S003,S012;
    // vneg.q C010,C010. The registers stay as the original leaves them: later graphics code reads them.
    vfpu::move_to(game.ctx, 0u, 65u);
    vfpu::load_scalar(game.rt, game.ctx, 1u, frame.at(0xCu));
    vfpu::load_scalar(game.rt, game.ctx, 33u, frame.at(0x10u));
    vfpu::unary(game.ctx, 0u, 97u, 65u, 1u);
    vfpu::load_scalar(game.rt, game.ctx, 0u, frame.at(0u));
    vfpu::load_scalar(game.rt, game.ctx, 32u, frame.at(4u));
    vfpu::load_scalar(game.rt, game.ctx, 64u, frame.at(8u));
    vfpu::unary(game.ctx, 0u, 96u, 65u, 1u);
    vfpu::unary(game.ctx, 2u, 1u, 1u, 4u);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + 0x40u + offset, 0u);  // C400 is zero here
    vfpu::store_quad(game.rt, game.ctx, 1u, self + 0x60u);
    vfpu::store_quad(game.rt, game.ctx, 0u, self + 0x70u);
    const u32 target = word(game, kAnimationTable + mode);
    self->target = target;
    call_pointer(game, target, {self, first, second});
}

// prepare_animation_after_preamble(this, a, b): func_08B2E924(...), then prepare_animation_transform_and_dispatch(this, a, b) (tail call).
GT_FUNCTION(0x08AD479Cu, prepare_animation_after_preamble, Void, (Game &game, Ptr<Object_08AD45F4> self, u32 a, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B2E924(game);
    }
    prepare_animation_transform_and_dispatch(game, self, a, b);
}

// Moves added_count/4 packed points at value (four at a time, at least one block of five kept in flight) by the offset and scales at
// accumulator, in place; flushes past 0x2274.
GT_FUNCTION(0x08AD4B78u, Class_08C907F8_filter_samples_one_pole, Word, (Game &game, Ptr<Object_08AD47E4> accumulator, u32 value, u32 added_count)) {
    u32 result = 0u;
    bool flush = false;
    {
        const Ptr<Object_08AD47E4> self = accumulator;
        u32 data = value;
        const u32 added = added_count;
        const u32 previous = self->sample_count;
        vfpu::vector_init(game.ctx, 3u, 4u, false);
        vfpu::load_quad(game.rt, game.ctx, 1u, self);
        self->sample_count = previous + added;
        vfpu::load_quad(game.rt, game.ctx, 4u, data);
        vfpu::unpack_ints(game.ctx, 3u, 2u, 4u, 2u);
        vfpu::unary(game.ctx, 0u, 0u, 3u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 0u, self + 0x34u);
        vfpu::int_to_float(game.ctx, 2u, 2u, 31u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 3u, self + 0x38u);
        vfpu::unary(game.ctx, 0u, 11u, 0u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 4u, 68u, 2u);
        vfpu::unary(game.ctx, 0u, 13u, 3u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 2u, 1u, 2u);
        vfpu::load_quad(game.rt, game.ctx, 6u, data + 0x10u);
        vfpu::int_to_float(game.ctx, 4u, 4u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 7u, data + 0x20u);
        vfpu::unpack_ints(game.ctx, 3u, 8u, 6u, 2u);
        vfpu::scale(game.ctx, 0u, 1u, 11u, 2u);
        const Frame frame(game, 0x20u);
        vfpu::int_to_float(game.ctx, 8u, 8u, 31u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 17u, frame.at(0x10u));
        vfpu::unpack_ints(game.ctx, 3u, 6u, 70u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 66u, 0u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 16u, frame.at(0u));
        vfpu::int_to_float(game.ctx, 6u, 6u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 5u, data + 0x30u);
        vfpu::unpack_ints(game.ctx, 3u, 9u, 7u, 2u);
        vfpu::scale(game.ctx, 2u, 65u, 11u, 2u);
        const s32 points = static_cast<s32>(added) >> 2;
        vfpu::scale(game.ctx, 1u, 1u, 13u, 4u);
        const s32 rest = points - 5;
        vfpu::int_to_float(game.ctx, 9u, 9u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 15u, data + 0x40u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 4u, 2u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 10u, 1u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 7u, 71u, 2u);
        vfpu::unary(game.ctx, 0u, 0u, 2u, 4u);
        vfpu::scale(game.ctx, 2u, 2u, 11u, 2u);
        vfpu::int_to_float(game.ctx, 7u, 7u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 3u, 69u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 68u, 2u, 2u);
        vfpu::unpack_ints(game.ctx, 3u, 5u, 5u, 2u);
        vfpu::int_to_float(game.ctx, 14u, 3u, 31u, 4u);
        vfpu::scale(game.ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 0u, 0u, 13u, 4u);
        vfpu::int_to_float(game.ctx, 12u, 5u, 31u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 8u, 1u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 74u, 0u, 4u);
        vfpu::scale(game.ctx, 2u, 1u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 72u, 2u, 2u);
        vfpu::scale(game.ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(game.ctx, 17u, 1u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::scale(game.ctx, 2u, 0u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 70u, 2u, 2u);
        vfpu::scale(game.ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 16u, 0u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 9u, 1u, 2u);
        vfpu::scale(game.ctx, 2u, 1u, 11u, 2u);
        vfpu::unary(game.ctx, 0u, 8u, 1u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 73u, 2u, 2u);
        vfpu::scale(game.ctx, 0u, 72u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 7u, 0u, 2u);
        vfpu::scale(game.ctx, 1u, 0u, 11u, 2u);
        vfpu::unary(game.ctx, 0u, 5u, 0u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 69u, 71u, 1u, 2u);
        vfpu::scale(game.ctx, 0u, 69u, 11u, 2u);
        if (rest > 0) {
            const s32 limit = points - 4;
            s32 done = 1;
            do {
                vfpu::float_to_int(game.ctx, 17u, 4u, 17u, 31u, 4u);
                vfpu::store_quad(game.rt, game.ctx, 10u, data);
                vfpu::scale(game.ctx, 17u, 8u, 13u, 4u);
                ++done;
                vfpu::binary(game.ctx, vfpu::Binary::Add, 8u, 12u, 0u, 2u);
                vfpu::float_to_int(game.ctx, 17u, 2u, 16u, 31u, 4u);
                vfpu::scale(game.ctx, 16u, 5u, 13u, 4u);
                vfpu::scale(game.ctx, 0u, 8u, 11u, 2u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 76u, 0u, 2u);
                vfpu::scale(game.ctx, 1u, 72u, 11u, 2u);
                vfpu::unpack_ints(game.ctx, 3u, 0u, 15u, 2u);
                vfpu::unpack_ints(game.ctx, 3u, 3u, 79u, 2u);
                vfpu::pack_ints(game.ctx, 3u, 10u, 4u, 4u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 5u, 14u, 1u, 2u);
                vfpu::load_quad(game.rt, game.ctx, 15u, data + 0x50u);
                vfpu::int_to_float(game.ctx, 12u, 0u, 31u, 4u);
                data += 0x10u;
                vfpu::pack_ints(game.ctx, 3u, 74u, 2u, 4u);
                vfpu::scale(game.ctx, 0u, 5u, 11u, 2u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 69u, 78u, 0u, 2u);
                vfpu::int_to_float(game.ctx, 14u, 3u, 31u, 4u);
                vfpu::scale(game.ctx, 0u, 69u, 11u, 2u);
            } while (limit != done);
        }
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 12u, 0u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 10u, data);
        vfpu::float_to_int(game.ctx, 17u, 1u, 16u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 6u, 15u, 2u);
        vfpu::unary(game.ctx, 0u, 2u, 0u, 4u);
        vfpu::scale(game.ctx, 0u, 0u, 11u, 2u);
        vfpu::int_to_float(game.ctx, 6u, 6u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 7u, 79u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 66u, 76u, 0u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 17u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 0u, 0u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 64u, 1u, 4u);
        vfpu::scale(game.ctx, 4u, 66u, 11u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 0u, data + 0x10u);
        vfpu::scale(game.ctx, 2u, 2u, 13u, 4u);
        vfpu::int_to_float(game.ctx, 7u, 7u, 31u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 4u, 14u, 4u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 2u, 2u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 2u, 2u, 4u);
        vfpu::scale(game.ctx, 3u, 8u, 13u, 4u);
        vfpu::unary(game.ctx, 0u, 1u, 4u, 4u);
        vfpu::scale(game.ctx, 4u, 4u, 11u, 2u);
        vfpu::scale(game.ctx, 5u, 5u, 13u, 4u);
        vfpu::float_to_int(game.ctx, 17u, 3u, 3u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 3u, 3u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 78u, 4u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 5u, 5u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 67u, 5u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 3u, data + 0x20u);
        vfpu::scale(game.ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(game.ctx, 1u, 1u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 66u, 1u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 2u, data + 0x30u);
        vfpu::scale(game.ctx, 1u, 0u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 70u, 1u, 2u);
        vfpu::scale(game.ctx, 2u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 0u, 0u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 7u, 2u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 0u, 0u, 4u);
        vfpu::scale(game.ctx, 3u, 2u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 66u, 71u, 3u, 2u);
        vfpu::scale(game.ctx, 1u, 2u, 13u, 4u);
        vfpu::scale(game.ctx, 2u, 66u, 11u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 64u, 1u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 0u, data + 0x40u);
        const u32 total = self->sample_count;
        const u32 full = (static_cast<s32>(total) < 0x2274 ? 1u : 0u) ^ 1u;
        vfpu::store_quad(game.rt, game.ctx, 2u, self);
        vfpu::load_quad(game.rt, game.ctx, 17u, frame.at(0x10u));
        vfpu::load_quad(game.rt, game.ctx, 16u, frame.at(0u));
        result = full;
        flush = full != 0u;
    }
    if (flush) return static_cast<u32>(compute_rms_and_peak_flags(game, accumulator));
    return result;
}

// Grows the bounds and the sum at a0 with the packed pairs at a1 (a2 halfwords); flushes past 0x2274.
GT_FUNCTION(0x08AD4DF4u, Class_08C907F8_accumulate_sample_levels, Word, (Game &game, Ptr<Object_08AD47E4> self, u32 data, u32 added)) {
    const u32 previous = self->sample_count;
    vfpu::vector_init(game.ctx, 6u, 4u, false);
    const u32 total = previous + added;
    self->sample_count = total;
    vfpu::unary(game.ctx, 0u, 0u, 6u, 4u);
    const s32 count = (static_cast<s32>(added) >> 1) - 1;
    vfpu::load_scalar(game.rt, game.ctx, 0u, data);
    vfpu::load_scalar(game.rt, game.ctx, 32u, data + 4u);
    vfpu::unpack_ints(game.ctx, 3u, 0u, 0u, 2u);
    vfpu::unary(game.ctx, 0u, 5u, 6u, 4u);
    vfpu::unary(game.ctx, 0u, 4u, 6u, 4u);
    vfpu::int_to_float(game.ctx, 2u, 0u, 31u, 4u);
    if (count > 0) {
        u32 cursor = data;
        for (s32 i = 0; i != count;) {
            vfpu::load_scalar(game.rt, game.ctx, 0u, cursor + 8u);
            vfpu::load_scalar(game.rt, game.ctx, 32u, cursor + 0xCu);
            cursor += 8u;
            vfpu::binary(game.ctx, vfpu::Binary::Mul, 1u, 2u, 2u, 4u);
            vfpu::unpack_ints(game.ctx, 3u, 0u, 0u, 2u);
            vfpu::prefix(game.ctx, 0u, 0xFE4u);
            vfpu::min_max(game.ctx, 4u, 2u, 4u, 4u, true);
            vfpu::int_to_float(game.ctx, 2u, 0u, 31u, 4u);
            ++i;
            vfpu::binary(game.ctx, vfpu::Binary::Add, 5u, 5u, 1u, 4u);
        }
    }
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 2u, 2u, 4u);
    vfpu::load_quad(game.rt, game.ctx, 3u, self + 0x20u);
    vfpu::prefix(game.ctx, 0u, 0xFE4u);
    vfpu::min_max(game.ctx, 1u, 2u, 4u, 4u, true);
    vfpu::load_quad(game.rt, game.ctx, 2u, self + 0x10u);
    const u32 below = static_cast<s32>(total) < 0x2274 ? 1u : 0u;
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 5u, 0u, 4u);
    const u32 full = below ^ 1u;
    vfpu::min_max(game.ctx, 1u, 1u, 2u, 4u, true);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 0u, 3u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 1u, self + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 0u, self + 0x20u);
    if (count > 0) ;
    if (full != 0u) {
        vfpu::store_quad(game.rt, game.ctx, 6u, self);
        return static_cast<u32>(compute_rms_and_peak_flags(game, self));
    }
    return full;
}

GT_FUNCTION(0x08AD4EA4u, reset_event_handler_returning_handler, Word, (Game &game, Ptr<Object_08AD4EA4> self)) {
    GT_FRAME(0x10u);
    for (u32 p = self + 0x9Cu, i = 0u; i < 4u; ++i, p += 0x10u) {
        Ptr<Object_08AD4EA4_p>(p)->f0 = 0u;
        Ptr<Object_08AD4EA4_p>(p)->f4 = 0u;
        Ptr<Object_08AD4EA4_p>(p)->f8 = 0u;
        Ptr<Object_08AD4EA4_p>(p)->fC = 0u;
    }
    gt_libc_memset(game, address_of(self->f0), 0u, 0x80u);
    self->fDC = 0u;
    self->f80 = 0x08AD45ECu;
    self->f85 = 0u;
    self->fE4 = 0u;
    self->fE0 = 0u;
    self->f84 = 0u;
    return 0x08AD45ECu;
}

// select_audio_output_entry(i): selects i (byte +0x85 of the state at 0x08CFFE40, refresh_cached_record_state), then
// set_audio_output_mode(handle) when get_audio_output_mode() isn't already entry i's handle (68-byte entries at 0x08D404E4).
GT_FUNCTION(0x08AD4F1Cu, select_audio_output_entry, Void, (Game &game, u32 i)) {
    g_audio_output_index = static_cast<u8>(i);
    u32 current;
    {
        GT_FRAME(0x10u);
        (void)refresh_cached_record_state(game, &g_audio_output_settings);
        current = get_audio_output_mode(game);
    }
    const u32 handle = word(game, &g_audio_output_entries + i * 68u);
    if (current != handle) set_audio_output_mode(game, handle);
}

// bind_named_slot(x, name) -> the slot (two of 8 bytes at 0x08D40588) get_value_or_default maps name to in the table
// 0x08D40580, filled with (x, index); 0 when out of range.
GT_FUNCTION(0x08AD4F8Cu, bind_named_slot, Word, (Game &game, Ptr<Object_08AC9294> x, Ptr<u8> name)) {
    u32 index;
    {
        GT_FRAME(0x10u);
        index = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_named_slot_table), name, 0xFFFFFFFFu);
    }
    if (!(index < 2u)) return 0u;
    const Ptr<Object_08AC9490_result> slot = data_named_slots + (index << 3);
    slot->f0 = x;
    slot->index = index;
    return slot;
}

// copy_header_by_format(this, void *out) -> whether this's format (+0x4) is known: 0 copies the 20-byte header at
// 0x08D4056C, 1 the 136-byte one at 0x08D404E4.
GT_FUNCTION(0x08AD52ACu, copy_header_by_format, Word, (Game &game, Ptr<Object_08AC9498_1> self, u32 out)) {
    const u32 format = self->f4;
    u32 source;
    u32 size;
    if (format == 0u) {
        source = &g_record_kind;
        size = 20u;
    } else if (format == 1u) {
        source = &g_audio_output_entries;
        size = 136u;
    } else {
        return 0u;
    }
    for (u32 i = 0u; i < size; i += 4u) put(game, out + i, word(game, source + i));
    return 1u;
}

GT_FUNCTION(0x08AD5358u, release_held_record, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    GT_FRAME(0x10u);
    const u32 handle = self->bank_handle;
    if (static_cast<s32>(handle) >= 0) {
        release_record_by_id(game, handle);
        self->bank_handle = 0xFFFFFFFFu;
    }
}

GT_FUNCTION(0x08AD53D8u, Class_08CD6E90_destroy_and_free, Void, (Game &game, Ptr<Object_08AD5358> self, u32, u32, u32, u32, u32, u32, u32)) {
    self->method_table = methods_08CD6E90;
    {
        GT_FRAME(0x10u);
        release_record_and_free_buffer(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AD540Cu, Class_08CD6E90_destroy, Void, (Game &game, Ptr<Object_08AD5358> self, u32, u32, u32, u32, u32, u32, u32)) {
    self->method_table = methods_08CD6E90;
    release_record_and_free_buffer(game, self);
}

GT_FUNCTION(0x08AD541Cu, func_08AD541C, Void, (Game &game, Ptr<Object_08AD5358> self, u32, u32, u32, u32, u32, u32, u32)) {
    self->method_table = methods_08CD6E90;
    release_record_and_free_buffer(game, self);
}

// reregister_sgxd_bank(this): release_held_record(this), then +0x10 = register_sgxd_bank(the member +0x4, 0).
GT_FUNCTION(0x08AD542Cu, reregister_sgxd_bank, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    GT_FRAME(0x10u);
    (void)release_held_record(game, self);
    self->bank_handle = register_sgxd_bank(game, self->buffer);
}

// 0x08AD5524: copies the pair at a1 into this+4/+8, clears the byte at +0xC, returns 1 (after 0x08AD5394(this)).
GT_FUNCTION(0x08AD5524u, set_borrowed_buffer, Word, (Game &game, Ptr<Object_08AD5358> self, Ptr<Object_08AC9B54_1> src)) {
    GT_FRAME(0x10u);
    release_record_and_free_buffer(game, self);
    const Ptr<Object_08ADB33C> first = src->f0;
    const u32 second = src->f4;
    self->is_owned = 0u;
    self->buffer = first;
    self->length = second;
    return 1u;
}

// Class_08CD6E90_construct_2 with other constants:
GT_FUNCTION(0x08AD556Cu, Class_08CD6E90_construct, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    self->bank_handle = 0xFFFFFFFFu;
    self->method_table = methods_08CD6E90;
    self->buffer = 0u;
    self->length = 0u;
    self->is_owned = 0u;
}

// Class_08CD6E90_construct_2(this): vtable 0x08CD6E90, +0x10 = -1, +0x4 = +0x8 = 0, byte +0xC = 0.
GT_FUNCTION(0x08AD5590u, Class_08CD6E90_construct_2, Void, (Game &game, Ptr<Object_08AD5358> self)) {
    self->bank_handle = 0xFFFFFFFFu;
    self->method_table = methods_08CD6E90;
    self->buffer = 0u;
    self->length = 0u;
    self->is_owned = 0u;
}

// set_defaults_2 with other constants:
GT_FUNCTION(0x08AD55B4u, set_defaults, Word, (Game &game, Ptr<Object_08AD55B4> self)) {
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f10 = 0xFFFFFFFFu;
    self->f20 = one;
    self->f24 = 0u;
    self->f0 = 0u;
    self->f4 = 0xFFFFFFFFu;
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) put(game, self + offset, 0u);
    self->f18 = one;
    self->f1C = one;
    return 0xFFFFFFFFu;
}

// set_defaults_2(this): defaults (-1 at +0x10 and +0x4, 1.0 at +0x18, +0x1C and +0x20, zero elsewhere).
GT_FUNCTION(0x08AD55ECu, set_defaults_2, Word, (Game &game, Ptr<Object_08AC91D0> self)) {
    const u32 one = std::bit_cast<u32>(1.0f);
    self->f10 = 0xFFFFFFFFu;
    self->f20 = one;
    self->f24 = 0u;
    self->f0 = 0u;
    self->f4 = 0xFFFFFFFFu;
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) put(game, self + offset, 0u);
    self->f18 = one;
    self->f1C = one;
    return 0xFFFFFFFFu;
}

// is_handle_flag_set(this) -> bit 1 of get_entry_word_2(the handle at +0x10), 0 for a negative handle;
// Class_08CD6890_is_object_handle_flag_set(-, obj) -> that for the object at obj's +0x4, as a byte.
GT_FUNCTION(0x08AD5624u, is_handle_flag_set, Word, (Game &game, Ptr<Object_08AD5624> self, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>, Ptr<Object_08AC9470_1>)) {
    const u32 handle = self->handle;
    u32 result = 0u;
    if (static_cast<s32>(handle) >= 0) {
        GT_FRAME(0x10u);
        result = (get_entry_word_2(game, handle) >> 1) & 1u;
    }
    return result;
}

// stop_and_forget_slot(this, flag): stop_active_slot(the handle at +0x10, !flag) and forgets the handle (-1).
GT_FUNCTION(0x08AD5658u, stop_and_forget_slot, Word, (Game &game, Ptr<Object_08AD5658> self, u32 flag)) {
    const u32 inverted = (flag & 0xFFu) ^ 1u;
    const u32 handle = self->handle;
    if (static_cast<s32>(handle) < 0) return handle;
    {
        GT_FRAME(0x10u);
        (void)stop_active_slot(game, handle, inverted);
    }
    self->handle = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// Forwarders: func_08AD569C(a) -> stop_and_forget_slot(a, 1); func_089CBFD4(this) -> String_assign(this + 0xC);
// func_08969160(key) -> func_089BAC44(key, the table at 0x08CF6ED8).
GT_FUNCTION(0x08AD569Cu, func_08AD569C, Void, (Game &game, Ptr<Object_08AD5658> self)) {
    stop_and_forget_slot(game, self, 1u);
}

// func_0898930C with other constants:
GT_FUNCTION(0x08AD56A4u, func_08AD56A4, Word, (Game &game, Ptr<Object_08AD5658> self, u32, u32, u32, u32, u32, u32, u32)) {
    return stop_and_forget_slot(game, self, 1u);
}

// play_requested_sound(this, keep): an audible request (+0x1C nonzero) of kind +0x0 resolves its sound — kind 0
// post_slot_descriptor_request(+0x4, +0xC, keep), 1 post_slot_data_request(+0x4, +0x8, +0xC, keep), 2 post_table_entry_request(...) — into
// +0x10, played by apply_sound_settings when found; +0x10 = -1 afterwards unless keep's bit 0 is set.
GT_FUNCTION(0x08AD572Cu, play_requested_sound, Void, (Game &game, Ptr<Object_08AD56AC> self, u32 keep)) {
    if (self->scale == 0.0f) return;
    GT_FRAME(0x10u);
    switch (self->request_type) {
    case 0u: self->target = post_slot_descriptor_request(game, self->slot_id, self->descriptor_index, keep); break;
    case 1u:
        self->target = post_slot_data_request(game, self->slot_id, self->data_index, self->descriptor_index, keep);
        break;
    case 2u:
        self->target = post_table_entry_request(game, self->slot_id, self->data_index, self->descriptor_index, keep);
        break;
    default: break;
    }
    if (static_cast<s32>(self->target) >= 0) (void)apply_sound_settings(game, self);
    if ((keep & 1u) == 0u) self->target = 0xFFFFFFFFu;
}

// Picks the handler by the counter at +0x10 and the float at +0x1C.
GT_FUNCTION(0x08AD57F8u, dispatch_by_counter_and_float, Void, (Game &game, Ptr<Object_08AD57F8> self, Ptr<Object_08AC960C_1>, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    const u32 count = self->count;
    u32 handler = 0x08AD572Cu;
    if (static_cast<s32>(count) >= 0) {
        handler = self->f1C == 0.0f ? 0x08AD5658u : 0x08AD56ACu;
    }
    call_address(game, handler, {self, 1u, second, third, fourth, fifth, sixth, seventh});
}

GT_FUNCTION(0x08AD589Cu, Class_08CD6EA0_destroy_and_free, Void, (Game &game, Ptr<Object_08AD5834> self, u32, u32, u32, u32, u32, u32, u32)) {
    {
        GT_FRAME(0x10u);
        {
            self->entries[0u].f0 = methods_08CD6EA0;
            release_all_held_records(game, self);
            func_08AD7DF8(game, pointer_cast<Object_08AD7CC0>(self));
        }
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AD58D8u, Class_08CD6EA0_destroy, Word, (Game &game, Ptr<Object_08AD5834> self)) {
    self->entries[0u].f0 = methods_08CD6EA0;
    {
        GT_FRAME(0x10u);
        release_all_held_records(game, self);
    }
    return func_08AD7DF8(game, pointer_cast<Object_08AD7CC0>(self));
}

// Stores f12 into slot `index` (below 2) of the float array at +0x104.
GT_FUNCTION(0x08AD5990u, set_float_at_index, Word, (Game &game, Ptr<Object_08AD5990> self, u32 index, float value)) {
    const u32 entry = index * 4u + self;
    if (static_cast<s32>(index) < 2) self->f104[index] = value;
    return entry;
}

// Whether two slots hold the same byte (same index: yes; a negative one: no).
GT_FUNCTION(0x08AD59ACu, Class_08CD6EA0_is_same_slot_byte, Word, (Game &game, Ptr<Object_08AD5834> self, u32 first, u32 second)) {
    u32 same = 1u;
    if (first != second) {
        same = 0u;
        if (static_cast<s32>(first) >= 0 && static_cast<s32>(second) >= 0) {
            const u8 a = u8_at(game, first + self + 0x64u);
            const u8 b = u8_at(game, second + self + 0x64u);
            same = a == b ? 1u : 0u;
        }
    }
    return same;
}

// Writes to *object the word the signed slot table at +0x64 selects for table_index.
GT_FUNCTION(0x08AD59E4u, Class_08CD6EA0_load_value_for_table_index, Word, (Game &game, Ptr<Object_08AD5834> self, Ptr<Object_08AD59E4_1> object, u32 table_index)) {
    const s32 slot = s8_at(game, table_index + self + 0x64u);
    const Ptr<Object_08AD59E4_destination> destination = object->destination;
    const u32 entry = static_cast<u32>(slot) * 4u + self;
    const u32 value = self->table_values[slot];
    destination->f0 = value;
    return entry;
}

// Class_08CD6EA0_apply_channel_sound_settings(this, i): channel i's voice (+0x4 + 16 i, its handle +0x4) gets its scaled settings —
// set_sound_parameter_from_float / set_sound_gain_from_float from the gain +0x10 + 16 i times +0x104 / +0x108, the hook at 0x08CDFA84
// with +0x30 / 4, set_sound_setting_from_float with +0xC + 16 i times +0x38; nothing for a negative handle.
GT_FUNCTION(0x08AD5A04u, Class_08CD6EA0_apply_channel_sound_settings, Void, (Game &game, Ptr<Object_08AD5834> self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Ptr<Object_08AD5A04_voice> voice = pointer_cast<Object_08AD5A04_voice>(self->entries[index].f4);
    const u32 handle = voice->f4;
    if (static_cast<s32>(handle) < 0) return;
    const float gain = float_of(self->entries[index + 1u].f0);
    {
        GT_FRAME(0x20u);
        (void)set_sound_parameter_from_float(game, handle, hot::psp_mul(gain, self->parameter_scale));
        (void)set_sound_gain_from_float(game, handle, hot::psp_mul(gain, self->gain_scale));
        const u32 hook = methods_08CDFA84[0u];
        (void)call_address(game, hook, {handle}, {hot::psp_mul(self->f30, 0.25f)});
    }
    const float scaled_setting = hot::psp_mul(self->entries[index].fC, self->scale);
    set_sound_setting_from_float(game, handle, scaled_setting);
}

// Takes the entry's pending id (leaving -1) and releases it when it was one.
GT_FUNCTION(0x08AD5B4Cu, Class_08CD6EA0_stop_entry_pending_slot, Word, (Game &game, Ptr<Object_08AD5834> self, u32 index, u32, u32, u32, u32, u32, u32)) {
    const Ptr<Object_08AD5AC4_result> entry = address_of(self->entries[index]);
    const Ptr<Object_08AD5B4C_holder> holder = entry->f4;
    const u32 id = holder->id;
    holder->id = 0xFFFFFFFFu;
    if (static_cast<s32>(id) < 0) return 0xFFFFFFFFu;
    return stop_active_slot(game, id, 1u);
}

// 0x08AD5C34 (a0 = object): the constructor: 0x08AD7CC0 runs, the vtable 0x08CD6EA0 goes at +0, 0x08C3E0BC(+0x48, a0)
// links the object, +0x10C is cleared, two pairs of -1 with their own addresses at +4 / +0x14, 32 zero bytes from +0x64
// with -1 words from +0x84, the float 1.0f at +0x104 and a zero at +0x108. v0 = a0 + 0x80 (the asm's last addiu).
GT_FUNCTION(0x08AD5C34u, Class_08CD6EA0_construct_2, Word, (Game &game, Ptr<Object_08AD5834> self)) {
    GT_FRAME(0x10u);
    Class_08CD6FC8_construct(game, pointer_cast<Object_08AD7CC0>(self));
    self->entries[0u].f0 = methods_08CD6EA0;
    func_08C3E0BC(game, address_of(self->registry_node), self);
    self->is_registered = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        self->registry_node.key[i * 2u] = 0xFFFFFFFFu;
        self->registry_node.key[i * 2u + 1u] = 0xFFFFFFFFu;
        self->entries[i].f4 = self + 0x54u + i * 8u;
    }
    for (u32 i = 0u; i < 0x20u; ++i) {
        self->table_indices[i] = 0u;
        self->table_values[i] = 0xFFFFFFFFu;
    }
    self->parameter_scale = float_of(0x3F800000u);
    self->gain_scale = 0.0f;
    return self + 4u * 0x20u;
}

// Class_08CD6EA0_register_once(this): once (+0x10C), func_08AD828C(this), then append_node_locked_2(kRegistry0598, this + 0x48);
// Class_08CD6EA0_unregister_and_reset(this): the reverse — remove_node_locked(kRegistry0598, this + 0x48), then Class_08CD6FC8_reset_both_records(this).
GT_FUNCTION(0x08AD5DFCu, Class_08CD6EA0_register_once, Void, (Game &game, Ptr<Object_08AD5834> self)) {
    constexpr u32 kRegistry0598 = &g_registered_global;
    const u32 answer = self->is_registered;
    if (answer != 0u) return;
    self->is_registered = 1u;
    {
        GT_FRAME(0x10u);
        func_08AD828C(game);
    }
    append_node_locked_2(game, kRegistry0598, address_of(self->registry_node));
}

// func_08ABA200 with other constants:
GT_FUNCTION(0x08AD5E4Cu, manage_cd6ed8_global, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CD6ED8_construct(game, pointer_cast<u32>(&g_registered_global));
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    g_registered_global->method_table = methods_08CD6ED8;
    return destroy_class_base_with_light_mutex(game, &g_registered_global);
}

GT_FUNCTION(0x08AD5EB0u, func_08AD5EB0, Void, (Game &game, Ptr<Object_08AD5EB0> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08AD5EBCu, func_08AD5EBC, Void, (Game &game, Ptr<Object_08AD1F9C_2> self)) {
    self->flags = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08AD5EC8u, func_08AD5EC8, Void, (Game &game)) {
    broadcast_listeners_before_voice_action(game);
}

GT_FUNCTION(0x08AD5ED0u, func_08AD5ED0, Void, (Game &game)) {
    broadcast_listeners_after_voice_action(game);
}

// call_virtual_30_if_object(-, obj, x) -> the virtual +0x30 (obj, x), 0 for a null obj.
GT_FUNCTION(0x08AD5ED8u, call_virtual_30_if_object, Word, (Game &game, Ptr<Object_08AD1D38_1>, Ptr<Object_08AD5ED8_1> object, Ptr<Object_08AD1F9C_2> x)) {
    u32 result = 0u;
    if (object != 0u) {
        GT_FRAME(0x10u);
        result = call_pointer(game, object->method_table->f30, {object, x}).v0;
    }
    return result;
}

GT_FUNCTION(0x08AD5F10u, func_08AD5F10, Float, (Game &)) {
    return 0.0f;
}

// Class_08CD6EE8_release_voice(this): releases the object at +0x28 with release_voice_object inside broadcast_listeners_before_voice_action /
// broadcast_listeners_after_voice_action, and clears it.
GT_FUNCTION(0x08AD5F18u, Class_08CD6EE8_release_voice, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    const Ptr<Object_08ABBEF8> answer = self->voice;
    if (answer == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)broadcast_listeners_before_voice_action(game);
        (void)release_voice_object(game, self->voice);
        broadcast_listeners_after_voice_action(game);
    }
    self->voice = 0u;
}

GT_FUNCTION(0x08AD5F5Cu, func_08AD5F5C, Void, (Game &)) {
}

// Stores the float at +0x30 when a1 is null, then continues with the member at +0x28.
GT_FUNCTION(0x08AD5F64u, func_08AD5F64, Void, (Game &game, Ptr<Object_08AD5F18> self, u32 a1, float value)) {
    if (a1 == 0u) self->factor = value;
    func_08ABC034(game, self->voice, a1);
}

// Product of the floats at +0xC and +0x30.
GT_FUNCTION(0x08AD5F74u, func_08AD5F74, Float, (Game &game, Ptr<Object_08AD5F18> self)) {
    const float factor = self->factor;
    const float value = self->gain;
    return hot::psp_mul(value, factor);
}

// func_08AD5F74 with other constants:
GT_FUNCTION(0x08AD5F84u, func_08AD5F84, Float, (Game &game, Ptr<Object_08AD5F18> self)) {
    const float factor = self->factor;
    const float value = self->gain;
    return hot::psp_mul(value, factor);
}

// Class_08CD6EE8_play_voice_once(this, volume): plays the voice (+0x28) once — unless already started (+0x20) or, when it
// loops (+0x21) and was set up (+0x1D), query_held_object_2 reports it gone (then +0x20 = 1): volume (+0xC times
// volume), pitch (+0x10 x +0x14), pan (+0x18, byte +0x1C / 127) and start_voice_playback.
GT_FUNCTION(0x08AD5F94u, Class_08CD6EE8_play_voice_once, Void, (Game &game, Ptr<Object_08AD5F18> self, float volume)) {
    u32 voice;
    {
        GT_FRAME(0x20u);
        if (self->pending != 0u && self->f1D != 0u &&
            query_held_object_2(game, self->voice) == 0u) {
            self->f20 = 1u;
            return;
        }
        const u32 answer = self->f20;
        if (answer != 0u) return;
        const float gain = self->gain;
        self->f1D = 1u;
        (void)set_volume(game, pointer_cast<Object_08ABBFAC>(self->voice), hot::psp_mul(gain, volume));
        (void)set_pitch(game, pointer_cast<Object_08ABBF80>(self->voice), hot::psp_mul(self->pitch, self->f14));
        const float pan = hot::psp_mul(static_cast<float>(self->pan_scale), std::bit_cast<float>(0x3C010204u));
        (void)set_pan(game, pointer_cast<Object_08ABBF54>(self->voice), self->f18, pan);
        voice = self->voice;
    }
    start_voice_playback(game, voice);
}

// Clears two state bytes and releases the member at +0x28.
GT_FUNCTION(0x08AD6068u, func_08AD6068, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    const Ptr<Object_08ABBEF8> member = self->voice;
    self->f1D = 0u;
    self->f20 = 0u;
    set_held_object_flag(game, member, 0u);
}

// Raises the flag at +0x20 when +0x21 is set, then hands the object at +0x28 on.
GT_FUNCTION(0x08AD6080u, Class_08CD6EE8_raise_pending_flag_on_held_object, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    const bool pending = self->pending != 0u;
    if (pending) self->f20 = 1u;
    set_held_object_flag(game, self->voice, 1u);
}

GT_FUNCTION(0x08AD609Cu, Class_08CD6EE8_query_held_voice, Word, (Game &game, Ptr<Object_08AD5F18> self)) {
    GT_FRAME(0x10u);
    return query_held_object_2(game, self->voice);
}

GT_FUNCTION(0x08AD60B8u, func_08AD60B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    operator_delete(game, self);
}

// Class_08CD6EE8_release_voice with other constants:
GT_FUNCTION(0x08AD60C8u, Class_08CD6F28_release_voice_between_listener_events, Void, (Game &game, Ptr<Object_08AD60C8> self)) {
    const Ptr<Object_08ABB5F0> answer = self->answer;
    if (answer == 0u) return;
    {
        GT_FRAME(0x10u);
        (void)broadcast_listeners_before_voice_action(game);
        (void)release_held_voice(game, self->answer);
        broadcast_listeners_after_voice_action(game);
    }
    self->answer = 0u;
}

// Whether the pair matches the one kept at +0x28/+0x2C (only when +0x24 is set).
GT_FUNCTION(0x08AD610Cu, Class_08CD6F28_is_stored_pair_match, Word, (Game &game, Ptr<Object_08AD610C> self, Ptr<Object_08AD610C_1> key)) {
    u32 found = 0u;
    if (self->f24 != 0u && self->key_first == key->key_first &&
        self->key_second == key->f4) {
        found = 1u;
    }
    return found;
}

// func_08AD5F64 with other constants:
GT_FUNCTION(0x08AD6180u, func_08AD6180, Void, (Game &game, Ptr<Object_08AD6180> self, u32 a1, float value)) {
    if (a1 == 0u) self->f30 = value;
    func_08ABB788(game, self->f24, a1);
}

GT_FUNCTION(0x08AD6190u, func_08AD6190, Float, (Game &game, Ptr<Object_08AD6190> self)) {
    const float factor = self->factor;
    const float value = self->fC;
    return hot::psp_mul(value, factor);
}

GT_FUNCTION(0x08AD61A0u, func_08AD61A0, Float, (Game &game, Ptr<Object_08AD61A0> self)) {
    const float factor = self->factor;
    const float value = self->fC;
    return hot::psp_mul(value, factor);
}

// Class_08CD6F28_stop_started_voice(this): once (+0x1D), stop_started_voice(the object at +0x24) between broadcast_listeners_before_voice_action /
// broadcast_listeners_after_voice_action.
GT_FUNCTION(0x08AD6294u, Class_08CD6F28_stop_started_voice, Void, (Game &game, Ptr<Object_08AD6294> self)) {
    const u32 answer = self->answer;
    if (answer == 0u) return;
    self->answer = 0u;
    {
        GT_FRAME(0x10u);
        (void)broadcast_listeners_before_voice_action(game);
        stop_started_voice(game, self->f24);
    }
    broadcast_listeners_after_voice_action(game);
}

GT_FUNCTION(0x08AD62ECu, func_08AD62EC, Word, (Game &game, Ptr<Object_08AD62EC> self)) {
    return self->f1D != 0u ? 1u : 0u;
}

// Whether the key matches the entry at +0x2C/+0x24 (only when +0x28 is set).
GT_FUNCTION(0x08AD62F8u, Class_08CD6EE8_is_stored_key_match, Word, (Game &game, Ptr<Object_08AD5F18> self, Ptr<Object_08AD62F8_1> key)) {
    u32 found = 0u;
    if (self->voice != 0u && self->key == key->f0) {
        const u32 number = (key->key >> 1) & 0xFFFFu;
        if (self->sample_number == number) found = 1u;
    }
    return found;
}

// shut_down_and_release_item(this, x): x's virtuals +0x1C, +0x2C and +0x0, then release_pool_item(this + 0x8, x).
GT_FUNCTION(0x08AD6398u, shut_down_and_release_item, Void, (Game &game, Ptr<Object_08AD1D38_1> self, Ptr<Object_08AD6334_1> x)) {
    {
        GT_FRAME(0x10u);
        for (const u32 slot : {0x1Cu, 0x2Cu, 0x0u}) call_pointer(game, word(game, x->method_table + slot), {x});
    }
    release_pool_item(game, address_of(self->pool), x);
}

// Class_08CD6F28_bind_looked_up_buffer(this, const pair *source) -> whether an unbound this (+0x24 null) bound the source's even-sized
// buffer: +0x24 = query_held_object(data, source) (sized by set_voice_buffer_size), +0x28 / +0x2C = data / size, +0x22 = 2.
GT_FUNCTION(0x08AD6458u, Class_08CD6F28_bind_looked_up_buffer, Word, (Game &game, Ptr<Object_08AD6458> self, Ptr<Object_08AD6458_1> source)) {
    if (self->f24 != 0u || source->f0 == 0u || ((source->flags ^ 1u) & 1u) == 0u) return 0u;
    GT_FRAME(0x10u);
    const u32 bound = query_held_object(game, source->f0);
    if (bound == 0u) {
        return 0u;
    }
    (void)set_voice_buffer_size(game, bound, source->flags);
    self->f24 = bound;
    self->f28 = source->f0;
    self->f22 = 2u;
    self->f2C = source->flags;
    return 1u;
}

// Class_08CD6EE8_bind_voice_sample_buffer(this, const pair *source) -> whether an unbound this (+0x28 null) bound the source's
// buffer: +0x28 = get_voice_from_holder(data, size / 2), +0x2C = data, +0x22 = 1, +0x24 = size / 2.
GT_FUNCTION(0x08AD6570u, Class_08CD6EE8_bind_voice_sample_buffer, Word, (Game &game, Ptr<Object_08AD5F18> self, Ptr<Object_08AD6570_1> source)) {
    if (self->voice != 0u || source->f0 == 0u) return 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08ABBEF8> bound = get_voice_from_holder(game, source->f0, source->f4 >> 1);
    if (bound == 0u) {
        return 0u;
    }
    self->voice = bound;
    self->key = source->f0;
    self->f22 = 1u;
    self->sample_number = static_cast<u16>(source->f4 >> 1);
    return 1u;
}

// get_value_range_for_key(_, out, _, key) -> whether get_values_for_key(key, &low, &high) found it; out = {low,
// high * 2 + 1}.
GT_FUNCTION(0x08AD6600u, get_value_range_for_key, Word, (Game &game, Ptr<Object_08AD1D38_1>, Ptr<Object_08AD1F9C_2> out, Ptr<Object_08AD1D38_1>, u32 key)) {
    out->f0 = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    u32 result = 0u;
    if (get_values_for_key(game, key, &local_0, &local_4) != 0u) {
        out->flags = (local_4 << 1) | 1u;
        out->f0 = local_0;
        result = 1u;
    }
    return result;
}

// update_voice_states(this, volume): refreshes the voices — the active set +0x40 recomputed into +0x90 against
// +0x60 / +0x80 (assign_bits / subtract_bits); voices in +0x80 get their virtual +0x1C, those in +0x90 +0x20,
// those in +0x60 +0x18(volume x +0x0); then +0x40 = +0x60 (members by find_next_set_bit, voices Class_08CD6FA8_get_slot_address).
GT_FUNCTION(0x08AD665Cu, update_voice_states, Void, (Game &game, Ptr<Object_08AD1D38_1> self, float volume)) {
    const Ptr<Object_08B2A908> active = address_of(self->active_voices);
    const u32 playing = self + 96u;
    const u32 stopping = self + 128u;
    const u32 changed = self + 144u;
    {
        GT_FRAME(0x30u);
        (void)assign_bits(game, changed, pointer_cast<Object_08B2AABC_1>(active));
        (void)subtract_bits(game, changed, playing);
        (void)subtract_bits(game, changed, stopping);
        const auto each = [&](u32 set, u32 offset, bool with_volume, float scaled) {
            for (auto i = static_cast<s32>(find_next_set_bit(game, set, 0u)); i >= 0;
                 i = static_cast<s32>(find_next_set_bit(game, set, static_cast<u32>(i) + 1u))) {
                const Ptr<Object_08AD665C_voice> voice = Class_08CD6FA8_get_slot_address(game, address_of(self->pool), static_cast<u32>(i));
                if (with_volume) (void)call_pointer(game, word(game, voice->method_table + offset), {voice}, {scaled});
                else (void)call_pointer(game, word(game, voice->method_table + offset), {voice});
            }
        };
        each(stopping, 28u, false, 0.0f);
        each(changed, 32u, false, 0.0f);
        const float scaled = hot::psp_mul(self->volume_scale, volume);
        each(playing, 24u, true, scaled);
    }
    assign_bits(game, pointer_cast<Object_08B2AABC>(active), playing);
}

// Rounds the element size up to a multiple of 4, sets up `self` and its member at f1C, allocates room for `count` elements and
// passes the block, its size and the element size on.
GT_FUNCTION(0x08AD67E0u, create_element_pool, Word, (Game &game, Ptr<Object_08AD6334> self, u32 element_size, u32 count)) {
    const u32 aligned_size = (element_size + 3u) & ~3u;
    const u32 total_size = count * aligned_size;
    u32 block = 0u;
    {
        GT_FRAME(0x20u);
        Class_08CD6FA8_construct(game, self);
        construct_bitset_for_pool(game, address_of(self->allocation_bitmap), count);
        block = allocate_with_retry(game, total_size);
    }
    return initialize_pool_2(game, pointer_cast<Object_08AD68C8>(self), block, total_size, aligned_size);
}

// ---- 0x08AD68C8: 0x08B35254(0x08B2B6F4(this)); when this->+0x20, 0x08B64654(it); tail 0x08C3E128(this). ----
GT_FUNCTION(0x08AD68C8u, func_08AD68C8, Word, (Game &game, Ptr<Object_08AD68C8> self)) {
    GT_FRAME(0x10u);
    const u32 list = func_08B2B6F4(game, self);
    gt_libc_free(game, list);
    const u32 object = self->f20;
    if (object != 0u) operator_delete(game, object);
    frame.close();
    return Class_08CD6FA8_destroy(game, pointer_cast<Object_08AD6334>(self));
}

GT_FUNCTION(0x08AD6A00u, func_08AD6A00, Void, (Game &game, Ptr<Object_08AD6A00> first, Ptr<Object_08AD6A00_1> middle, Ptr<Object_08AD6A00> last)) {
    partial_sort_wide_keys(game, first, middle, last);
}

GT_FUNCTION(0x08AD6C94u, func_08AD6C94, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    return methods_08CD6F68;
}

GT_FUNCTION(0x08AD6CA4u, func_08AD6CA4, Word, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->method_table = methods_08CD6F68;
    return methods_08CD6F68;
}

GT_FUNCTION(0x08AD6CB4u, func_08AD6CB4, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->method_table = methods_08CD6F68;
    operator_delete(game, self);
}

// start_pooled_voice(this, request) -> the voice acquire_pool_item takes from the pool +0x8, prepared
// (Class_08CD6EE8_construct_2 / construct_scaled_object by bit 0 of the request's +0x4) and started (virtual +0x28); one that
// fails is released (shut_down_and_release_item) and 0 returned. Either way it is linked (Class_08CD6FA8_get_slot_index) into the
// lists +0x40 / +0x50 (set_bit_4); a started one gets the virtual +0xC(0) at volume 1.
GT_FUNCTION(0x08AD6D8Cu, start_pooled_voice, Word, (Game &game, Ptr<Object_08AD1D38_1> self, Ptr<Object_08AD1F9C_2> request)) {
    const Ptr<Object_08AD6334> pool = address_of(self->pool);
    GT_FRAME(0x20u);
    const Ptr<Object_08AD63FC_result> voice = acquire_pool_item(game, pool);
    if (voice == 0u) return voice;
    (void)call_address(game, (request->flags & 1u) != 0u ? 0x08AD6C34u : 0x08AD6D28u, {voice});
    Ptr<Object_08AD63FC_result> started = voice;
    if (call_pointer(game, voice->f0->f28, {voice, request}).v0 == 0u) {
        started = 0u;
        (void)shut_down_and_release_item(game, self, pointer_cast<Object_08AD6334_1>(voice));
    }
    const u32 link = Class_08CD6FA8_get_slot_index(game, pool, voice);
    (void)set_bit_4(game, address_of(self->active_voices), link, 0u);
    (void)set_bit_4(game, address_of(self->keep_voices), link, 0u);
    if (started != 0u) (void)call_slot(game, started, 12u, {started, 0u}, {1.0f});
    return started;
}

GT_FUNCTION(0x08AD6E9Cu, func_08AD6E9C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    return methods_08CD6F68;
}

GT_FUNCTION(0x08AD6EACu, func_08AD6EAC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    return methods_08CD6F68;
}

// select_voices_within_budget(self) -> v0 = self + 0x60: builds bit sets. A set is a pair {.., data pointer at +4} whose bit i is the word (i >> 5) of the data at bit mask 1 << (~i & 31) (the most significant bit first); self + 0x24 is the set walked by find_next_set_bit(set, from) (the next index at or after `from`, negative when none). intersect_bits(self + 0x40, self + 0x24) runs, then the sets self + 0x80 and self + 0x70 are cleared (clear_all_bits). cursor = self[0x34] (the output array of 8-byte entries {index, float}).
// For every index i of self + 0x24: o = Class_08CD6FA8_get_slot_address(self + 8, i); the byte o[0x1E] sets bit i of self + 0x80; with o[0x1F]: w = o[8]; with the byte o[0x21] set: o[0x1E] clears bit i of the set self + 0x50, else the bit is set when w == 0.0f or the byte o[0x20] is set; is_bit_set_3(self + 0x50, i) non-zero gives w = 0, else w = FLT_MAX (0x7F7FFFFF) when the byte o[0x1D] is set and w + w otherwise, and bit i of self + 0x70 is set; with o[0x21] clear, w = o[8] * 0x3F35C28F when the byte o[0x1D] is zero.
// A positive w pushes {i, w} at cursor (cursor += 8). Then end = min(cursor, self[0x34] + 8 * halfword self[6]) (unsigned), func_08AD6A00(self[0x34], end, cursor) (a forwarder to partial_sort_wide_keys(first, middle, last)), the set self + 0x60 is cleared and, with budget = the byte self[6], the entries from the re-read self[0x34] below end set their bit in self + 0x60 while budget >= the byte Class_08CD6FA8_get_slot_address(self + 8, index)[0x22] (budget -= it, kept to 8 bits). subtract_bits(self + 0x70, self + 0x60) and unite_bits(self + 0x50, self + 0x70) end.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, o + 0x1Eu) != 0u) set_bit(sorted, index);`; `if (byte_u(rt, o + 0x21u) != 0u) {`; `if (byte_u(rt, o + 0x1Eu) != 0u) {`; `} else if (original == 0.0f || byte_u(rt, o + 0x20u) != 0u) {`; `if (call_set(rt, ctx, 0x08B2A908u, {keep, index}) != 0u) {`; `if (byte_u(rt, o + 0x1Du) == 0u) w = original + original;`; `if (0.0f < w) {`; `} while (entry < end);`
GT_FUNCTION(0x08AD6EBCu, select_voices_within_budget, Word, (Game &game, Ptr<Object_08AD1D38_1> self)) {
    GT_FRAME(0x60u);
    const Ptr<Object_08B2AB4C_1> walked = self + 0x24u;
    const Ptr<Object_08B2A908> keep = address_of(self->keep_voices);
    const Ptr<Object_08B2ABE4_1> found = address_of(self->found_voices);
    const u32 chosen = self + 0x60u;
    const u32 sorted = self + 0x80u;
    const Ptr<Object_08AD6334> objects = address_of(self->pool);
    const auto bit_address = [&](Ptr<Object_08AD6EBC_set_bit_address> set, u32 index) { return set->f4 + ((index >> 5u) << 2u); };
    const auto bit_mask = [](u32 index) { return 1u << ((~index) & 31u); };
    const auto set_bit = [&](u32 set, u32 index) {
        const Ptr<u32> address = bit_address(set, index);
        *address |= bit_mask(index);
    };
    intersect_bits(game, address_of(self->active_voices), walked);
    clear_all_bits(game, sorted);
    clear_all_bits(game, pointer_cast<Object_08B2A8E0>(found));
    const Ptr<Object_08AD6A00> begin = self->voices;
    Ptr<Object_08AD6A00> cursor = begin;
    s32 next_index = signed_of(find_next_set_bit(game, pointer_cast<Object_08B2A868>(walked), 0u));
    while (next_index >= 0) {
        const u32 index = static_cast<u32>(next_index);
        const Ptr<Object_08AD6EBC_o> o = Class_08CD6FA8_get_slot_address(game, objects, index);
        if (o->f1E != 0u) set_bit(sorted, index);
        if (o->f1F != 0u) {
            const float original = o->f8;
            float w = original;
            if (o->f21 != 0u) {
                if (o->f1E != 0u) {
                    const Ptr<u32> address = bit_address(pointer_cast<Object_08AD6EBC_set_bit_address>(keep), index);
                    *address &= ~bit_mask(index);
                } else if (original == 0.0f || o->f20 != 0u) {
                    set_bit(keep, index);
                }
                if (is_bit_set_3(game, keep, index) != 0u) {
                    w = 0.0f;
                } else {
                    w = std::bit_cast<float>(0x7F7FFFFFu);
                    if (o->f1D == 0u) w = original + original;
                    set_bit(found, index);
                }
            } else if (o->f1D == 0u) {
                w = hot::psp_mul(original, std::bit_cast<float>(0x3F35C28Fu));
            }
            if (0.0f < w) {
                cursor->key_low = index;
                cursor->key_high = std::bit_cast<u32>(w) | (index >> 31u);
                ++cursor;
            }
        }
        next_index = signed_of(find_next_set_bit(game, pointer_cast<Object_08B2A868>(walked), index + 1u));
    }
    const u32 limit = begin + (u32(self->voice_count) << 3u);
    const u32 end = cursor < limit ? cursor.address : limit;
    func_08AD6A00(game, begin, end, cursor);  // the forwarder jumps to partial_sort_wide_keys(first, middle, last): a2 is the cursor the asm still holds
    clear_all_bits(game, chosen);
    u32 budget = u8_at(game, self + 6u);
    Ptr<Object_08AD6A00> entry = self->voices;
    if (entry < end) {
        do {
            const u32 index = entry->key_low;
            const Ptr<Object_08AD6EBC_o_v2> o = Class_08CD6FA8_get_slot_address(game, objects, index);
            const u32 cost = o->f22;
            const bool short_of_budget = budget < cost;
            budget = (budget - cost) & 0xFFu;
            if (short_of_budget) break;
            set_bit(chosen, index);
            ++entry;
        } while (entry < end);
    }
    subtract_bits(game, pointer_cast<Object_08B2ACDC>(found), chosen);
    unite_bits(game, keep, found);
    return chosen;
}

GT_FUNCTION(0x08AD7334u, func_08AD7334, Void, (Game &game, Ptr<Object_08AD7314> block)) {
    reset_five_words(game, block);
}

// Sets the float and clears the four words after it.
GT_FUNCTION(0x08AD733Cu, func_08AD733C, Void, (Game &game, Ptr<Object_08AD733C> self, float initial_value)) {
    self->f0 = initial_value;
    self->f10 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08AD7354u, func_08AD7354, Void, (Game &game, Ptr<Object_08AD733C> self, float initial_value)) {
    func_08AD733C(game, self, initial_value);
}

// Scales the second float argument by the field at +0x14 and forwards.
GT_FUNCTION(0x08AD7460u, func_08AD7460, Word, (Game &game, Ptr<Object_08AD735C> self, float gain, float angle, float divisor, float level)) {
    const float angle_scale = self->angle_scale;
    const float scaled_angle = hot::psp_mul(angle_scale, angle);
    return compute_high_shelf_coefficients(game, self, gain, scaled_angle, divisor, level);
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
GT_FUNCTION(0x08AD746Cu, compute_first_order_lowpass, Word, (Game &game, Ptr<Object_08AD746C> out, float scale, float angle)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float first = local_0;
    const float second = local_4;
    const float denominator = (first + second) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float inverse = 1.0f / denominator;
    scale = hot::psp_mul(scale, inverse);
    const float side = hot::psp_mul(first, scale);
    out->fifth_coefficient = hot::psp_mul(inverse, 0.0f);
    out->second_coefficient = side;
    out->third_coefficient = hot::psp_mul(scale, 0.0f);
    out->fourth_coefficient = hot::psp_mul(difference, inverse);
    out->first_coefficient = side;
    return result;
}

// Calls 0x08AD746C with `second` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD74F8u, func_08AD74F8, Word, (Game &game, Ptr<Object_08AD746C> out, float scale, float second)) {
    const float factor = out->factor;
    const float scaled_second = hot::psp_mul(factor, second);
    return compute_first_order_lowpass(game, out, scale, scaled_second);
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
GT_FUNCTION(0x08AD7504u, compute_first_order_highpass, Word, (Game &game, Ptr<Object_08AD7504> out, float scale, float angle)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float second = local_4;
    const float first = local_0;
    const float side = second + 1.0f;
    const float denominator = (second + first) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float negated = -side;
    const float inverse = 1.0f / denominator;
    scale = hot::psp_mul(scale, inverse);
    out->fifth_coefficient = hot::psp_mul(inverse, 0.0f);
    out->first_coefficient = hot::psp_mul(side, scale);
    out->second_coefficient = hot::psp_mul(negated, scale);
    out->third_coefficient = hot::psp_mul(scale, 0.0f);
    out->fourth_coefficient = hot::psp_mul(difference, inverse);
    return result;
}

// Calls 0x08AD7504 with `second` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD759Cu, func_08AD759C, Word, (Game &game, Ptr<Object_08AD7504> out, float scale, float second)) {
    const float factor = out->factor;
    const float scaled_second = hot::psp_mul(factor, second);
    return compute_first_order_highpass(game, out, scale, scaled_second);
}

GT_FUNCTION(0x08AD75A8u, compute_lowpass_biquad, Word, (Game &game, Ptr<Object_08AD75A8> out, float scale, float angle, float divisor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float half_sine = hot::psp_mul(local_0, 0.5f);
    const float cosine = local_4;
    const float complement = 1.0f - cosine;
    const float ratio = half_sine / divisor;
    const float doubled = hot::psp_mul(cosine, -2.0f);
    const float half_complement = hot::psp_mul(complement, 0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    const float edge = hot::psp_mul(half_complement, scale);
    out->fifth_coefficient = hot::psp_mul(difference, inverse);
    out->second_coefficient = hot::psp_mul(complement, scale);
    out->third_coefficient = edge;
    out->fourth_coefficient = hot::psp_mul(doubled, inverse);
    out->first_coefficient = edge;
    return result;
}

// Calls 0x08AD75A8 with `angle` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD7658u, func_08AD7658, Word, (Game &game, Ptr<Object_08AD75A8> out, float scale, float angle, float divisor)) {
    const float factor = out->factor;
    const float scaled_angle = hot::psp_mul(factor, angle);
    return compute_lowpass_biquad(game, out, scale, scaled_angle, divisor);
}

GT_FUNCTION(0x08AD7664u, compute_highpass_biquad, Word, (Game &game, Ptr<Object_08AD7664> out, float scale, float angle, float divisor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float half_sine = hot::psp_mul(local_0, 0.5f);
    const float cosine = local_4;
    const float ratio = half_sine / divisor;
    const float negated_sum = -1.0f - cosine;
    const float doubled = hot::psp_mul(cosine, -2.0f);
    const float half_sum = hot::psp_mul(negated_sum, -0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    const float edge = hot::psp_mul(half_sum, scale);
    out->fifth_coefficient = hot::psp_mul(difference, inverse);
    out->second_coefficient = hot::psp_mul(negated_sum, scale);
    out->third_coefficient = edge;
    out->fourth_coefficient = hot::psp_mul(doubled, inverse);
    out->first_coefficient = edge;
    return result;
}

// Calls 0x08AD7664 with `angle` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD7724u, func_08AD7724, Word, (Game &game, Ptr<Object_08AD7664> out, float scale, float angle, float divisor)) {
    const float factor = out->factor;
    const float scaled_angle = hot::psp_mul(factor, angle);
    return compute_highpass_biquad(game, out, scale, scaled_angle, divisor);
}

GT_FUNCTION(0x08AD7730u, compute_bandpass_coefficients, Word, (Game &game, Ptr<Object_08AD7730> out, float scale, float angle, float divisor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float ratio = hot::psp_mul(local_0, 0.5f) / divisor;
    const float doubled = hot::psp_mul(local_4, -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float negated = -ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    out->fifth_coefficient = hot::psp_mul(difference, inverse);
    out->first_coefficient = hot::psp_mul(ratio, scale);
    out->second_coefficient = hot::psp_mul(scale, 0.0f);
    out->third_coefficient = hot::psp_mul(negated, scale);
    out->fourth_coefficient = hot::psp_mul(doubled, inverse);
    return result;
}

// Calls 0x08AD7730 with `angle` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD77E4u, func_08AD77E4, Word, (Game &game, Ptr<Object_08AD7730> out, float scale, float angle, float divisor)) {
    const float factor = out->factor;
    const float scaled_angle = hot::psp_mul(factor, angle);
    return compute_bandpass_coefficients(game, out, scale, scaled_angle, divisor);
}

// Calls 0x08AD77F0 with `angle` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD792Cu, func_08AD792C, Word, (Game &game, Ptr<Object_08AD77F0> self, float gain, float angle, float width)) {
    const float factor = self->scale_factor;
    const float scaled_angle = hot::psp_mul(factor, angle);
    return compute_bandwidth_bandpass_coefficients(game, self, gain, scaled_angle, width);
}

// Builds the five projection terms from a scale, an angle and an aspect divisor.
GT_FUNCTION(0x08AD7938u, compute_notch_coefficients, Word, (Game &game, Ptr<Object_08AD7938> out, float scale, float angle, float divisor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float ratio = hot::psp_mul(local_0, 0.5f) / divisor;
    const float doubled = hot::psp_mul(local_4, -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    out->fifth_coefficient = hot::psp_mul(difference, inverse);
    out->second_coefficient = hot::psp_mul(doubled, scale);
    out->third_coefficient = scale;
    out->fourth_coefficient = hot::psp_mul(doubled, inverse);
    out->first_coefficient = scale;
    return result;
}

// Calls 0x08AD7938 with `second` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD79DCu, func_08AD79DC, Word, (Game &game, Ptr<Object_08AD7938> out, float scale, float second, float divisor)) {
    const float factor = out->factor;
    const float scaled_second = hot::psp_mul(factor, second);
    return compute_notch_coefficients(game, out, scale, scaled_second, divisor);
}

// Five matrix terms from an angle, a scale and a divisor.
GT_FUNCTION(0x08AD79E8u, compute_allpass_coefficients, Word, (Game &game, Ptr<Object_08AD79E8> out, float scale, float angle, float divisor)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const u32 result = compute_sine_cosine(game, address_of(local_0), &local_4, angle);
    const float ratio = hot::psp_mul(local_0, 0.5f) / divisor;
    const float doubled = hot::psp_mul(local_4, -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    out->fifth_coefficient = hot::psp_mul(difference, inverse);
    out->first_coefficient = hot::psp_mul(difference, scale);
    out->second_coefficient = hot::psp_mul(doubled, scale);
    out->third_coefficient = hot::psp_mul(sum, scale);
    out->fourth_coefficient = hot::psp_mul(doubled, inverse);
    return result;
}

// Calls 0x08AD79E8 with `angle` multiplied by the object's factor at f14.
GT_FUNCTION(0x08AD7A94u, func_08AD7A94, Word, (Game &game, Ptr<Object_08AD79E8> out, float scale, float angle, float divisor)) {
    const float factor = out->factor;
    const float scaled_angle = hot::psp_mul(factor, angle);
    return compute_allpass_coefficients(game, out, scale, scaled_angle, divisor);
}

// Scales the angle by the float at self+0x14 and tail-calls 0x08AD7AA0.
GT_FUNCTION(0x08AD7B84u, func_08AD7B84, Word, (Game &game, Ptr<Object_08AD7AA0> self, float gain, float angle, float divisor, float ratio)) {
    const float angle_scale = self->angle_scale;
    const float scaled_angle = hot::psp_mul(angle_scale, angle);
    return compute_peaking_coefficients(game, self, gain, scaled_angle, divisor, ratio);
}

// Scales the angle by the float at self+0x14 and tail-calls 0x08AD7B90.
GT_FUNCTION(0x08AD7C94u, func_08AD7C94, Word, (Game &game, Ptr<Object_08AD7B90> self, float gain, float angle, float divisor, float level)) {
    const float angle_scale = self->angle_scale;
    const float scaled_angle = hot::psp_mul(angle_scale, angle);
    return compute_low_shelf_coefficients(game, self, gain, scaled_angle, divisor, level);
}

GT_FUNCTION(0x08AD7CC0u, Class_08CD6FC8_construct, Void, (Game &game, Ptr<Object_08AD7CC0> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CD6FC8;
    self->f2C = 0xC8u;
    self->f38 = 1.0f;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f30 = 0u;
    self->f34 = 1.0f;
    self->f3C = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    for (u32 entry = 0; entry < 2u; ++entry) {
        const Ptr<Object_08AD7CA0> sub_object = address_of(self->records[entry]);
        reset_cd6fc8_subobject(game, sub_object);
        sub_object->f0 = 0u;
    }
}

GT_FUNCTION(0x08AD7DF8u, func_08AD7DF8, Word, (Game &game, Ptr<Object_08AD7CC0> self)) {
    self->method_table = methods_08CD6FC8;
    return methods_08CD6FC8;
}

GT_FUNCTION(0x08AD7E08u, Class_08CD6FC8_destroy, Word, (Game &game, Ptr<Object_08AD7CC0> self)) {
    self->method_table = methods_08CD6FC8;
    return methods_08CD6FC8;
}

GT_FUNCTION(0x08AD7E18u, Class_08CD6FC8_destroy_and_free, Void, (Game &game, Ptr<Object_08AD7CC0> self)) {
    self->method_table = methods_08CD6FC8;
    operator_delete(game, self);
}

// The record's level (2^-14 units) times the object's scale and the sine of a quarter turn taken by how far `value` is into the record's range
GT_FUNCTION(0x08AD7EB0u, compute_crossfade_amplitude, Void, (Game &game, Ptr<Object_08AD7E28> object, u32 side, s32 value)) {
    const Ptr<Object_08AD7E28_entry> own = object + side * 16u + 4u;
    const Ptr<Object_08AD7EB0_other_side> other_side = object + (1u - side) * 16u;
    const s32 own_index = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(own->next_index)))));
    const s32 other_index = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(other_side->entry.next_index)))));
    const Ptr<Object_08AD7E28_record> table = object->record_table;
    const Ptr<Object_08AD7E28_record> other_record = table + (static_cast<u32>(other_index) << 4);
    const Ptr<Object_08AD7E28_record> record = table + (static_cast<u32>(own_index) << 4);
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu);
    float angle = half_pi;
    if (!(other_index < 0)) {
        bool have_ratio = false;
        float ratio = 0.0f;
        const s32 own_start = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(record->start_level))));
        if (value < own_start) {
            const s32 other_end = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(other_record->end_level))));
            ratio = static_cast<float>(value - other_end) / static_cast<float>(own_start - other_end);
            have_ratio = true;
        } else {
            const s32 own_end = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(record->end_level))));
            if (own_end < value) {
                const s32 other_start = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(other_record->start_level))));
                ratio = static_cast<float>(other_start - value) / static_cast<float>(other_start - own_end);
                have_ratio = true;
            }
        }
        if (have_ratio) {
            angle = hot::psp_mul(ratio, half_pi);
            if (!(0.0f < ratio)) {
                own->fC = 0.0f;
                return;
            }
        }
    }
    const float scale = object->scale;
    const float level = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(record->level)))));
    // sine of the angle by its Taylor polynomial
    const float squared = hot::psp_mul(angle, angle);
    const float ninth = hot::psp_mul(squared, std::bit_cast<float>(0x362E9C4Au)) - std::bit_cast<float>(0x394FB221u);
    const float fifth = hot::psp_mul(squared, ninth) + std::bit_cast<float>(0x3C08873Eu);
    const float third = hot::psp_mul(squared, fifth) - std::bit_cast<float>(0x3E2AAAA4u);
    const float sine = hot::psp_mul(angle, hot::psp_mul(squared, third) + 1.0f);
    const float amplitude = hot::psp_mul(hot::psp_mul(level, std::bit_cast<float>(0x38800000u)), scale);
    own->fC = std::fabs(hot::psp_mul(sine, amplitude));
}

} // namespace gt::game
