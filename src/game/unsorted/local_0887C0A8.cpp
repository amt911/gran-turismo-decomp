// Functions that share the helpers of this file.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct CallResult {
    u32 v0;
    float f0;
};

CallResult call_result(Game &game, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_address(game, target, arguments, {});
    return {result.v0, result.f0};
}

void copy_words(Game &game, u32 destination, u32 source, u32 bytes) {
    for (u32 at = 0u; at < bytes; at += 4u) put(game, destination + at, word(game, source + at));
}

} // namespace

// 0x0887C0A8 (a0 = state, a1 = owner): two lookups through owner+0x60's +0xF0 table become the floats at +8 / +0xC;
// owner+0x60's +0xF4 word is diffed against the state's old +0x18 (only-this-side bits at +0x20, shared at +0x1C), the
// three per-slot counters at +0x28..+0x30 are refreshed, the four +0x34..+0x40 counters are clamped to 60, and the two
// deltas are squared / 60, clamped to 0.25 and signed into +0x10 / +0x14. The second delta (i = 1: +0x3C - +0x34) is
// v0; the sign comes from `movz v0, -1, t0` — -1 for i = 0, +1 for i = 1 (the old draft had it the other way, hence
// v0 = -60 where the original answers 60).
GT_FUNCTION(0x0887C0A8u, update_input_state, Word, (Game &game, Ptr<Object_0887C0A8> self, Ptr<Object_0887C0A8_1> owner)) {
    GT_FRAME(0x10u);

    const u32 table = owner->table_source->fF0;
    const u32 first = get_signed_entry(game, table, 0u);
    self->f8 = call_result(game, 0x0887BF80u, {first, 0x7Fu, 0x7Fu, 0x28u}).f0;
    const u32 second = get_signed_entry(game, table, 1u);
    self->fC = call_result(game, 0x0887BF80u, {second, 0x7Fu, 0x7Fu, 0x28u}).f0;

    const u32 previous = self->previous_flags;
    const u32 flags = get_bit_set_word(game, owner->table_source->fF4, 0u);
    const u32 changed = previous ^ flags;
    const u32 shared = flags & changed;
    self->changed_flags = changed & ~flags;
    self->previous_flags = flags;
    self->shared_flags = shared;
    self->f24 = 0u;
    // Three flag words: a shared bit forces the slot to 0x1C and marks +0x24; a slot only this side owns counts down
    // to zero and is then set to 9.
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 mask = word(game, data_input_state_masks + 4u * i);
        const u32 own = mask & flags;
        if ((shared & mask) != 0u) {
            self->f24 |= own;
            self->f28[i] = 0x1Cu;
        } else if (own != 0u) {
            const u32 left = self->f28[i] - 1u;
            self->f28[i] = left;
            if (static_cast<s32>(left) <= 0) {
                self->f24 |= own;
                self->f28[i] = 9u;
            }
        }
    }
    // Bits 4..7 of the flags: bump the counter at +0x34..+0x40, capped at 60 (`min`, signed).
    for (u32 bit = 4u; bit < 8u; ++bit) {
        const Ptr<Object_0887C0A8_address> address = address_of(self->bit_counters[bit - 4u]);
        u32 value = 0u;
        if ((flags & (1u << bit)) != 0u) {
            const s32 bumped = signed_of(address->counter) + 1;
            value = static_cast<u32>(bumped < 0x3C ? bumped : 0x3C);
        }
        address->counter = value;
    }
    // Two signed deltas: i = 0 is +0x38 - +0x40, i = 1 is +0x3C - +0x34; squared / 60, at least 0.25, sign restored.
    s32 last = 0;
    for (u32 i = 0u; i < 2u; ++i) {
        const s32 high = s32_at(game, self + 0x40u - 4u * i);
        const s32 low = s32_at(game, self + 0x38u - 4u * i);
        const s32 delta = (i == 0u) ? (low - high) : (high - low);
        last = delta;
        self->f10[i] = 0.0f;
        if (delta != 0) {
            float value = static_cast<float>(delta) / 60.0f;
            value = value * value;
            if (value < 0.25f) value = 0.25f;
            value = delta < 0 ? value * -1.0f : value * 1.0f;
            self->f10[i] = value;
        }
    }
    return static_cast<u32>(last);
}

// 0x0897B364 (a0 = object, a1 = a pointer stored at +0x14): constructor — two vtables, a self-linked pair at +0x18, two
// 0x58-byte tables copied from .rodata into +0x94 and +0xEC, the descriptor fields at +0x14A..+0x158, four one-argument
// initialisers at +0x19C..+0x1A8 and blocks of zeroed / 1.0f fields. v0 ends as the 0xFFFFFFFF stored at +0x1F0. The
// mask stored at +0x17C is 0x00FFFFFF (`lui 0xFF; ori 0xFFFF`), not 0xFFFFFFFF: the gate's byte at +0x17F was FF where
// the original had 0.
GT_FUNCTION(0x0897B364u, mUpdateContext_construct_2, Word, (Game &game, Ptr<mUpdateContext> self, u32 argument_value)) {
    GT_FRAME(0x10u);

    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08BEDD64> link = address_of(self->list);
    const Ptr<Object_08978950_bits> slot = self + 0x74u;
    self->method_table = pointer_cast<Object_08977674_0>(methods_of_mUpdateContext);
    self->list.next = pointer_cast<Object_08BEDD64_next>(link);
    self->owner = argument_value;
    link->f4 = link;
    LightMutex_create(game, address_of(self->mutex));
    RecursiveLock_reset(game, address_of(self->mutex.channel));
    slot->used_bits = 0u;
    slot->buffer_begin = 0u;
    self->mutex.channel.node.f8.count = 0u;
    self->mutex.channel.node.f8.interrupt_state = 0u;
    slot->buffer_end = 0u;
    put8(game, self + 0x88u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    copy_words(game, self + 0x94u, &g_update_context_table_b, 0x50u + 8u);
    copy_words(game, self + 0xECu, &g_08C8BE54, 0x50u + 8u);
    put16(game, self + 0x14Au, g_08C8BE50);
    put(game, self + 0x14Cu, g_08C8BE48);
    put16(game, self + 0x154u, g_08C8BE44);
    put(game, self + 0x150u, g_08C8BE4C);
    put(game, self + 0x158u, g_08C8BE40);
    put(game, self + 0x168u, 0x0Au);
    self->f174 = 0x14u;
    put(game, self + 0x16Cu, 0x12Cu);
    self->f176 = 6u;
    self->f170 = 1.0f;
    self->f17C = 0x00FFFFFFu;
    put(game, self + 0x144u, 0u);
    put8(game, self + 0x148u, 0u);
    put8(game, self + 0x149u, 0u);
    put16(game, self + 0x156u, 0u);
    put(game, self + 0x15Cu, 0u);
    put8(game, self + 0x160u, 0u);
    put(game, self + 0x164u, 0u);
    self->f178 = 0u;
    self->handle = 0u;
    self->second_list.next = self + 0x184u;
    self->second_list.prev = address_of(self->second_list);
    self->third_list.next = self + 0x18Cu;
    self->third_list.prev = address_of(self->third_list);
    self->f194 = 0u;
    self->f198 = 0u;
    for (u32 i = 0u; i < 4u; ++i) Holder_make_empty(game, self + 0x19Cu + 4u * i);
    put_float(game, self + 0x1D4u, 1.0f);
    self->f1AC = 0u;
    self->f1B0 = 0u;
    put8(game, self + 0x1B4u, 0u);
    put8(game, self + 0x1B5u, 0u);
    put(game, self + 0x1B8u, 0u);
    put_float(game, self + 0x1BCu, 1.0f);
    put(game, self + 0x1C0u, 0u);
    put_float(game, self + 0x1C4u, 1.0f);
    put(game, self + 0x1C8u, 0u);
    put(game, self + 0x1CCu, 0u);
    put_float(game, self + 0x1D0u, 1.0f);
    self->tail_fields.f0 = 0u;
    self->tail_fields.f4 = 0u;
    self->tail_fields.f8 = 0u;
    self->tail_fields.fC = 0u;
    self->tail_fields.f10 = 0xFFFFFFFFu;
    self->f200 = 0u;
    self->f201 = 0u;
    self->zoom_for_SD = 0u;
    self->is_SD = 0u;
    self->is_4x3 = 0u;
    return 0xFFFFFFFFu;
}

} // namespace gt::game
