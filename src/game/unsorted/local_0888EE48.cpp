// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kRegistrations[][2] = {
    {0x08CAC3C8u, 0x08A2E410u}, {0x08CAC3DCu, 0x08A2EDE4u}, {0x08CAC3E8u, 0x08A2DFCCu}, {0x08CAC3F4u, 0x08A2EEDCu},
    {0x08CAC40Cu, 0x08A2E39Cu}, {0x08CAC424u, 0x08A2F1C8u}, {0x08CAC440u, 0x08A2E328u}, {0x08CAC45Cu, 0x08A2DFD8u},
    {0x08CAC468u, 0x08A2DFE4u}, {0x08CAC474u, 0x08A2F29Cu}, {0x08CAC484u, 0x08A2F34Cu}, {0x08CAC494u, 0x08A2F3FCu},
    {0x08CAC49Cu, 0x08A2F494u}, {0x08CAC4ACu, 0x08A2E264u}, {0x08CAC4C0u, 0x08A2E128u}, {0x08CAC4D0u, 0x08A2F4E8u},
    {0x08CAC4E0u, 0x08A2F530u}, {0x08CAC4F0u, 0x08A2DFF8u}, {0x08CAC504u, 0x08A2E000u}, {0x08CAC518u, 0x08A2DFF0u},
    {0x08CAC524u, 0x08A2F5B0u}, {0x08CAC530u, 0x08A2F628u}, {0x08CAC544u, 0x08A2F6A0u}, {0x08CAC550u, 0x08A2F750u},
    {0x08CAC560u, 0x08A2E008u}, {0x08CAC570u, 0x08A2E014u}, {0x08CAC580u, 0x08A2E660u}, {0x08CAC58Cu, 0x08A2E6D4u},
    {0x08CAC5A8u, 0x08A2E0A8u}, {0x08CAC5B4u, 0x08A2F800u}, {0x08CAC5BCu, 0x08A2F858u}, {0x08CAC5C8u, 0x08A2F8A8u},
    {0x08CAC5DCu, 0x08A2DF3Cu}, {0x08CAC5F0u, 0x08A2FB84u}, {0x08CAC608u, 0x08A2FE90u}, {0x08CAC624u, 0x08A3013Cu},
    {0x08CAC640u, 0x08A30418u}, {0x08CAC658u, 0x08A30468u}, {0x08CAC678u, 0x08A30594u}, {0x08CAC698u, 0x08A30870u},
    {0x08CAC6ACu, 0x08A308C0u}, {0x08CAC6C4u, 0x08A30918u}, {0x08CAC6E0u, 0x08A2DF60u}, {0x08CAC6F8u, 0x08A2DF84u},
    {0x08CAC710u, 0x08A2DFA8u},
};

void copy_words(Runtime &rt, u32 to, u32 from, u32 count) {
    for (u32 index = 0u; index != count; ++index) put(rt, to + index * 4u, word(rt, from + index * 4u));
}

u32 word_unaligned(Runtime &rt, u32 address) {
    return u8_at(rt, address) | (u8_at(rt, address + 1u) << 8) | (u8_at(rt, address + 2u) << 16) |
           (u8_at(rt, address + 3u) << 24);
}

} // namespace

GT_FUNCTION(0x0888EE48u, func_0888EE48, Word, (Game &game, Ptr<Object_0888EA68> self, u32 first_argument, u32 second_argument)) {
    Frame frame(game, 0x50u);
    if (func_0888FC28(game, first_argument) == 0u) {
        return 0u;
    }
    if (self->f1D4 != 0u) func_0888EA68(game, self);
    func_0888F3CC(game, frame.at(0u));
    func_0888F53C(game, frame.at(0u), first_argument, second_argument);
    const u32 value = word(game, frame.at(4u));
    self->f0 = value;
    const u32 first = func_08890068(game, frame.at(0u));
    put(game, frame.at(0x10u), first);
    const u32 source = func_0888F548(game, frame.at(0u));
    copy_words(game, self + 8u, source, 94u);
    // The record count is stored big-endian: `wsbw $s0, word(+0xF0)`.
    const u32 count = __builtin_bswap32(self->fF0);
    self->f180 = count;
    if (static_cast<s32>(count) <= 0) {
        self->f184 = 0u;
    } else {
        const Ptr<Object_0888EA68_block> records = static_cast<u32>(func_08B6461C(game, count << 5u));
        self->f184 = records;
        const u32 base = __builtin_bswap32(self->fF4);
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(self->f180); ++index) {
            const Ptr<Object_0888EA68_block> target = records + index * 0x20u;
            const u32 from = base + index * 0x20u;
            for (u32 word_index = 0u; word_index != 8u; ++word_index)
                put(game, target + word_index * 4u, word_unaligned(game, from + word_index * 4u));
            target->f0[2u] = 0u; // the original swaps the index before the loop, so always 0
        }
    }
    func_08890478(game, frame.at(0u), address_of(self->f188));
    func_08890448(game, frame.at(0u), address_of(self->f190));
    func_08890418(game, frame.at(0u), address_of(self->f198));
    for (u32 slot = 0u; slot != 4u; ++slot) {
        if (func_0888FF7C(game, frame.at(0u), slot) == 0u) continue;
        const Ptr<Object_0881AFA0_1> registered = static_cast<u32>(func_08B62344(game, 8u));
        func_088A79AC(game, registered, 0u);
        self->f1A0[slot].f0 = registered;
        func_088902EC(game, frame.at(0u), slot, registered);
        if (static_cast<s32>(self->f1D0) < 0) {
            if (CarParameter_target(game, pointer_cast<Object_088A5928>(self->f1A0[slot].f0)) != 0u)
                self->f1D0 = slot;
        }
        for (u32 part = 0u; part != 2u; ++part) {
            if (func_08890004(game, frame.at(0u), slot, part) == 0u) continue;
            const Ptr<Object_08866510_4> block = static_cast<u32>(func_08B62344(game, 0x30u));
            func_08897B8C(game, block);
            put(game, self + 0x1B0u + slot * 8u + part * 4u, block);
            func_08890330(game, frame.at(0u), slot, part, block);
        }
    }
    if (word(game, frame.at(0x10u)) != 0u) func_08890554(game, frame.at(0u));
    self->f1D4 = 1u;
    func_0888F3E0(game);
    return 1u;
}

GT_FUNCTION(0x08A2E8CCu, func_08A2E8CC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 make = table->f108;  // the slot, read before the call (its delay slot)
    func_08B85EB8(game, frame.at(4u), 0x08CAC3BCu, frame.at(1u));
    call_pointer(game, make, {self, frame.at(4u)});
    const u32 made = word(game, frame.at(4u));
    if (made - 0xCu != 0x08D74FD0u) {
        // Not the static block: 0x08B60804 says whether the payload may be freed (a count); 0 when it may.
        if (static_cast<s32>(func_08B60804(game, made - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, made - 0xCu);
    }
    const Ptr<Object_08808D54> holder = func_08A76A94(game);
    if (holder != 0u) gt_core_object_retain_weak(game, holder);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, holder);
    result = func_08B8850C(game, self, 0x08CF6F14u, 0x08C1AA40u);
    for (const auto &registration : kRegistrations)
        result = func_08B87108(game, self, registration[0], registration[1]);
    return result;
}

} // namespace gt::game
