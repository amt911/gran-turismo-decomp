// Functions from 088D4000 on, in address order.
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088D4014u, func_088D4014, Void, (Game &game, Ptr<Object_088D4014> output, Ptr<Object_088D2A74> object, s32 step)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_088D2F9C, record, 0u);

    func_088D2F9C(game, &record);
    const u32 part = func_088DB5C4(game, object->f0);
    const u32 count = func_088D9F80(game, object->f0);
    if (part == 0u) {
        func_088D3E98(game, pointer_cast<Object_088D2F9C>(output), object, static_cast<u32>(step), 0xFFFFFFFFu);
        return;
    }
    // v0 stays the count's value for the clamp below (a non-positive count answers 1).
    float divisor = static_cast<float>(static_cast<s32>(count));
    u32 limit = count;
    if (static_cast<s32>(count) <= 0) {
        limit = 1u;
        divisor = 1.0f;
    }
    const s32 clamped = (step < static_cast<s32>(limit)) ? step : static_cast<s32>(limit) - 1;
    const float base = func_088FB028(game, part);
    step = clamped;
    const float distance = hot::psp_mul(base / divisor, static_cast<float>(step));
    record.f18 = distance;
    const Ptr<Object_088C9544_1> holder = pointer_cast<Object_088C9544_1>(object->f0->f5E8.f28.fC);
    func_088D390C(game, holder, &record, pointer_cast<Vector3>(&record.fC.x), 6u, distance, 0.0f);

    const u32 w0 = record.f0;
    const u32 w1 = record.f4;
    const u32 w2 = record.f8;
    const u32 w3 = bits(record.fC.x);
    const u32 w4 = bits(record.fC.y);
    const u32 w5 = bits(record.fC.z);
    const u32 w6 = bits(record.f18);
    const u32 w7 = record.f1C;
    output->f0 = w0;
    output->f4 = w1;
    output->f8 = w2;
    output->fC = w3;
    output->f14 = w5;
    output->f10 = w4;
    output->f20 = 1u;
    output->f18 = w6;
    output->f1C = w7;
    record.f20 = 1u;
}

// func_088D414C(out, obj, a2, a3 = kind): a default value d = sp + 0xFC and the 0x24-byte record sp + 0xD8 are made (func_088D2F9C(out, obj, a2, a3), func_088D2F9C(d, obj, a2, a3), r = func_088D3E98(sp + 0xD8, obj, a2, func_088D4FA8(obj[0] + 4)), func_088D2FC8(d, r) copies it into d). With t = the word 0x08CDD244 + 24 * kind and
// m = (kind == 7 ? 0 : a2): t = 0: func_088D3424(sp + 0xB4, obj, 0, m); 1: func_088D3424(sp + 0x90, obj, 1, m); 2 and 3: func_088D3DA0(sp + 0x6C or sp + 0x48, obj, a2 (m), kind); 4: func_088D3D10(sp + 0x24, obj); 5: func_088D4014(sp, obj, m); the built record is copied into out by func_088D2FC8(out, record). If the byte out[0x20] is still 0, d is copied into out. v0 = out.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088D414Cu, func_088D414C, Void, (Game &game, Ptr<Object_088D2FC8> out, Ptr<Object_088D2A74> obj, u32 arg2, u32 kind)) {
    GT_FRAME(0x140u);
    GT_LOCAL(Object_088D2FC8, standard, 0xFCu);
    func_088D2F9C(game, pointer_cast<Object_088D2F9C>(out));
    func_088D2F9C(game, pointer_cast<Object_088D2F9C>(&standard));
    const u32 timing = RaceParameter_rolling_player_grid(game, obj->f0 + 4u);
    GT_LOCAL(Object_088D2F9C, built, 0xD8u);
    func_088D3E98(game, &built, obj, arg2, timing);
    func_088D2FC8(game, &standard, pointer_cast<Object_088D2FC8>(&built));
    const u32 type = word(game, data_08CDD244 + 24u * kind);
    const u32 m = kind == 7u ? 0u : arg2;
    Ptr<Object_088D2FC8> record = 0u;
    bool built_any = true;
    switch (type < 6u ? type : 6u) {
    case 0:
        record = frame.at(0xB4u);
        func_088D3424(game, record, obj, 0u, m);
        break;
    case 1:
        record = frame.at(0x90u);
        func_088D3424(game, record, obj, 1u, m);
        break;
    case 2:
        record = frame.at(0x6Cu);
        func_088D3DA0(game, pointer_cast<Object_088D2F9C>(record), obj, m, kind);
        break;
    case 3:
        record = frame.at(0x48u);
        func_088D3DA0(game, pointer_cast<Object_088D2F9C>(record), obj, m, kind);
        break;
    case 4:
        record = frame.at(0x24u);
        func_088D3D10(game, pointer_cast<Object_088D2F9C>(record), obj);
        break;
    case 5:
        record = frame.at(0u);
        func_088D4014(game, pointer_cast<Object_088D4014>(record), obj, m);
        break;
    default:
        built_any = false;
        break;
    }
    if (built_any) (void)func_088D2FC8(game, out, record);
    if (out->f20 == 0u) (void)func_088D2FC8(game, out, &standard);
}

// 0x088D4310 (a0 = array base): for a non-null base, calls 0x08B09290 on the three 0x28-byte elements at base+0x50,
// base+0x28 and base+0x00 in that order. v0 is unchanged for a null base.
GT_FUNCTION(0x088D4310u, func_088D4310, Void, (Game &game, u32 base)) {
    GT_FRAME(0x10u);
    if (base != 0u) {
        u32 element = base + 0x50u;
        for (u32 remaining = 3u; remaining > 0u; --remaining) {
            func_08B09290(game);
            element -= 0x28u;
        }
    }
}

GT_FUNCTION(0x088D435Cu, func_088D435C, Void, (Game &game, u32 base)) {
    GT_FRAME(0x10u);
    if (base != 0u)
        for (u32 index = 3u; index != 0u; --index) func_08B09290(game);
}

GT_FUNCTION(0x088D43A8u, func_088D43A8, Void, (Game &game, Ptr<Object_088D43A8> self)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, pointer_cast<u8>(self), 0u, 0x78u);
    self->f7A = 0xFFu;
    self->f78 = 0u;
    self->f79 = 0u;
}

// func_088D441C(this): func_08B09F98 on the three 40-byte entries from this, then func_088D43E4(this) (tail call).
GT_FUNCTION(0x088D441Cu, func_088D441C, Void, (Game &game, Ptr<Object_088D43A8> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 k = 0u; k < 3u; ++k) (void)func_08B09F98(game, address_of(self->f0[k]));
    }
    func_088D43E4(game, self);
}

// Calls 0x08B09F98 three times with this, this + 0x28 and this + 0x50; then tail call 0x088D43E4 with this.
GT_FUNCTION(0x088D446Cu, func_088D446C, Word, (Game &game, Ptr<Object_088D43A8> self)) {
    GT_FRAME(0x10u);
    u32 node = self;
    for (u32 n = 0u; n < 3u; ++n) {
        func_08B09F98(game, node);
        node += 0x28u;
    }
    frame.close();
    return func_088D43E4(game, self);
}

GT_FUNCTION(0x088D44BCu, func_088D44BC, Word, (Game &game, u32 destination, Ptr<Object_08844478_1> a1)) {
    Ptr<Object_08844478_1> source = a1;
    for (; source != a1 + 0x80u; ++source, destination += 0x10u) {
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 third = source->f8;
        const u32 fourth = source->fC;
        put(game, destination, first);
        put(game, destination + 4u, second);
        put(game, destination + 8u, third);
        put(game, destination + 0xCu, fourth);
    }
    const u32 tail_high = source->f4;
    const u32 tail_low = source->f0;
    put(game, destination + 4u, tail_high);
    put(game, destination, tail_low);
    return tail_high;
}

// 0x088D4570 (a0 = array of 0x28-byte items, a1 = argument): three calls to 0x08B09F98 on items 0, 1, 2; then 0x088D43E4(a0),
// then a tail call 0x088D44BC(a0, a1). The loop decrement sits in the call's delay slot.
GT_FUNCTION(0x088D4570u, func_088D4570, Word, (Game &game, Ptr<Object_088D43A8> self, Ptr<Object_08844478_1> argument_value)) {
    {
        GT_FRAME(0x20u);
        u32 remaining = 3u;
        u32 item = self;
        do {
            remaining -= 1u;
            func_08B09F98(game, item);
            item += 0x28u;
        } while (remaining != 0u);
        func_088D43E4(game, self);
    }
    return func_088D44BC(game, self, argument_value);
}

// 0x088D464C (a0 = this, a1 and a2 = two parameters): one stack record is built by 0x08B09F98 and fed the two parameters
// through 0x08B09660 and 0x08B096A4, handed to 0x088D45D8(this, record) and released by 0x08B09290(record).
// v0 = the release's result.
GT_FUNCTION(0x088D464Cu, func_088D464C, Void, (Game &game, Ptr<Object_088D45D8> self, Ptr<u8> first, u32 second)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088D45D8_1, local_0, 0u);
    func_08B09F98(game, pointer_cast<Object_088D4768_1>(&local_0));
    func_08B09660(game, pointer_cast<u8>(&local_0), first);
    func_08B096A4(game, pointer_cast<Object_08B096A4>(&local_0), second);
    func_088D45D8(game, self, &local_0);
    func_08B09290(game);
}

// 0x088D46C0 (a0 = self, a1 / a2 = out words, a3 = request): with request -1 the counter byte at +0x7A steps by one
// (and wraps to 0 from 3); otherwise the byte is the request. The index (signed byte x 40) selects an entry through
// 0x08B09658 (stored at a1) and 0x08B09530 (stored at a2). v0 = 1.
GT_FUNCTION(0x088D46C0u, func_088D46C0, Word, (Game &game, Ptr<Object_088D46C0> self, Ptr<Object_088D46C0_1> out_first, Ptr<Object_088D46C0_2> out_second, u32 request)) {
    GT_FRAME(0x10u);
    u32 value = request;
    if (request == 0xFFFFFFFFu) {
        const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>((self->f7A + 1u))));
        self->f7A = next;
        value = next;
        if (static_cast<s32>(next) >= 3) {
            self->f7A = 0u;
            value = 0u;
        }
    } else {
        self->f7A = request;
    }
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    const u32 first = func_08B09658(game, self + index * 40u);
    out_first->f0 = first;
    const u32 again = static_cast<u32>(static_cast<s32>(static_cast<s8>(self->f7A)));
    const u32 second = func_08B09530(game, address_of(self->f0[again]));
    out_second->f0 = second;
    return 1u;
}

GT_FUNCTION(0x088D47D4u, func_088D47D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D47DCu, func_088D47DC, Void, (Game &)) {
}

GT_FUNCTION(0x088D47E4u, func_088D47E4, Word, (Game &)) {
    return 102u;
}

GT_FUNCTION(0x088D47ECu, func_088D47EC, Word, (Game &)) {
    return 288u;
}

GT_FUNCTION(0x088D47F4u, func_088D47F4, DoubleWord, (Game &game, Ptr<Object_088D47F4> first)) {
    (void)first;
    return func_08B29D9C(game, first->f0, 0x118u);
}

// Constants: func_088D4800 -> 144, func_088D06A4 -> 464, func_088A1978 -> 16, func_08894020 -> 48.
GT_FUNCTION(0x088D4800u, func_088D4800, Word, (Game &)) {
    return 144u;
}

GT_FUNCTION(0x088D4808u, func_088D4808, Word, (Game &)) {
    return 96u;
}

GT_FUNCTION(0x088D4810u, func_088D4810, DoubleWord, (Game &game, Ptr<Object_088D4810> first)) {
    (void)first;
    return func_08B29D9C(game, first->f0, 0x60u);
}

GT_FUNCTION(0x088D481Cu, func_088D481C, Void, (Game &)) {
}

// func_088D4824(dest = a0, source = a1): a0 and a1 each point at a block pointer; 0x116 bytes of the source block go to the destination block in four pieces: [0, 0x60) by words (16 bytes per turn: four loads, then four stores), [0x60, 0x82) (0x20 bytes of words or of halfwords, then one halfword at 0x80), [0x82, 0x112) in 8-byte halfword turns or 16-byte word turns
// (halfwords when either address + 0x60 / + 0x82 is not word aligned), and the last four bytes at 0x112 (two halfwords or one word). v0 = a0.
// Branches the routes do not take (checked against the asm by hand): the halfword arm of the first piece (taken when a base is not word aligned; both were aligned) and the word arm of the second piece (taken when both bases are 2 mod 4; the halfword arm of the second piece, whose address + 0x82 is never word aligned for aligned bases, always ran).
GT_FUNCTION(0x088D4824u, func_088D4824, Void, (Game &game, Ptr<Object_08861CB0_1> dest_ref, Ptr<Object_0885BE70_1> source_ref)) {
    auto copy_words = [&](u32 from, u32 to, u32 count16) {
        for (u32 i = 0u; i < count16; ++i) {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            put(game, to, w0);
            put(game, to + 4u, w1);
            put(game, to + 8u, w2);
            put(game, to + 0xCu, w3);
            from += 0x10u;
            to += 0x10u;
        }
    };
    auto copy_halves = [&](u32 from, u32 to, u32 count8) {
        for (u32 i = 0u; i < count8; ++i) {
            const u32 h0 = u16_at(game, from);
            const u32 h1 = u16_at(game, from + 2u);
            const u32 h2 = u16_at(game, from + 4u);
            const u32 h3 = u16_at(game, from + 6u);
            put16(game, to, h0);
            put16(game, to + 2u, h1);
            put16(game, to + 4u, h2);
            put16(game, to + 6u, h3);
            from += 8u;
            to += 8u;
        }
    };
    Ptr<Object_088D4824_from_copy_words> source = source_ref->f0;
    Ptr<Object_088D5AA8_result> target = dest_ref->f0;
    copy_words(source, target, 6u);
    source = source_ref->f0;
    target = dest_ref->f0;
    if (((source + 0x60u) | (target + 0x60u)) & 3u) {
        copy_halves(source + 0x60u, target + 0x60u, 4u);
    } else {
        copy_words(source + 0x60u, target + 0x60u, 2u);
    }
    target->f7A[3u] = source->f80;
    source = source_ref->f0;
    target = dest_ref->f0;
    if (((source + 0x82u) | (target + 0x82u)) & 3u) {
        copy_halves(source + 0x82u, target + 0x82u, 18u);
        const u32 h1 = u16_at(game, source + 0x114u);
        const u32 h0 = u16_at(game, source + 0x112u);
        put16(game, target + 0x114u, h1);
        put16(game, target + 0x112u, h0);
    } else {
        copy_words(source + 0x82u, target + 0x82u, 9u);
        put(game, target + 0x112u, word(game, source + 0x112u));
    }
}

// --- 0x088D4988: a0 / a1 each point at a pointer to a record; a fixed set of fields of *a1 is copied into *a0. v0 = the last source address read (src + 6).
GT_FUNCTION(0x088D4988u, func_088D4988, Void, (Game &game, Ptr<Object_08861CB0_1> to, Ptr<Object_08861CB0_1> from)) {
    auto copy8 = [&](u32 offset) { put8(game, to->f0 + offset, u8_at(game, from->f0 + offset)); };
    auto copy16 = [&](u32 offset) { put16(game, to->f0 + offset, u16_at(game, from->f0 + offset)); };
    auto copy32 = [&](u32 offset) { put(game, to->f0 + offset, word(game, from->f0 + offset)); };
    copy16(0x4);
    copy16(0x6);
    copy8(0x24);
    copy8(0x25);
    copy16(0x8);
    copy16(0xA);
    copy16(0xC);
    copy16(0xE);
    copy32(0x10);
    copy32(0x14);
    for (const u32 offset : {0x48u, 0x4Au, 0x4Bu, 0x4Eu, 0x50u, 0x55u, 0x4Du}) copy8(offset);
    for (u32 i = 0; i < 4u; ++i) {
        copy16(0x40u + 2u * i);
        copy8(0x58u + i);
    }
    copy8(0x60);
    for (u32 i = 0; i < 4u; ++i) {
        copy8(0x61u + i);
        copy16(0x66u + 2u * i);
    }
    for (const u32 offset : {0x6Eu, 0x6Fu, 0x70u, 0x72u, 0x73u, 0x74u, 0x71u, 0x76u, 0x77u}) copy8(offset);
    for (u32 i = 0; i < 4u; ++i) copy16(0x7Au + 2u * i);
}

GT_FUNCTION(0x088D4C0Cu, RaceParameter_set_auto_start_with_session, Word, (Game &game, Ptr<Object_088D4C0C> self, u32 value)) {
    Ptr<Object_088D4C0C_result> result = 0u;
    Ptr<Object_088D4C0C_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f49 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C18u, RaceParameter_auto_end_session_with_finish, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    Ptr<Object_088D5AA8_result> kept_v1 = 0u;
    kept_v1 = self->f0;
    return u8_at(game, kept_v1 + 74u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4C28u, RaceParameter_set_auto_end_session_with_finish, Word, (Game &game, Ptr<Object_088D4C28> self, u32 value)) {
    Ptr<Object_088D4C28_result> result = 0u;
    Ptr<Object_088D4C28_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f4A = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C34u, RaceParameter_immediate_finish, Word, (Game &game, Ptr<Object_08861CB0_1> rules)) {
    Ptr<Object_088D5AA8_result> kept_v1 = 0u;
    kept_v1 = rules->f0;
    return u8_at(game, kept_v1 + 75u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4C44u, RaceParameter_set_immediate_finish, Word, (Game &game, Ptr<Object_088D4C44> self, u32 value)) {
    Ptr<Object_088D4C44_result> result = 0u;
    Ptr<Object_088D4C44_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f4B = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C60u, RaceParameter_set_endless, Word, (Game &game, Ptr<Object_088D4C60> self, u32 value)) {
    Ptr<Object_088D4C60_result> result = 0u;
    Ptr<Object_088D4C60_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f4D = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C78u, RaceParameter_set_course_layout_no, Word, (Game &game, Ptr<Object_088D4C78> self, u32 value)) {
    Ptr<Object_088D4C78_result> result = 0u;
    Ptr<Object_088D4C78_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f24 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4C90u, RaceParameter_set_lucky_slot_id, Word, (Game &game, Ptr<Object_088D4C90> self, u32 value)) {
    Ptr<Object_088D4C90_result> result = 0u;
    Ptr<Object_088D4C90_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f25 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CACu, RaceParameter_set_online_on, Word, (Game &game, Ptr<Object_088D4CAC> self, u32 value)) {
    Ptr<Object_088D4CAC_result> result = 0u;
    Ptr<Object_088D4CAC_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f4C = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CD0u, RaceParameter_set_grid_sort_type, Word, (Game &game, Ptr<Object_088D4CD0> self, u32 value)) {
    Ptr<Object_088D4CD0_result> result = 0u;
    Ptr<Object_088D4CD0_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f50 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4CE8u, RaceParameter_accumulation, Word, (Game &game, Ptr<Object_088D4CE8> self)) {
    u32 kept_v1 = 0u;
    kept_v1 = self->f0;
    return u8_at(game, kept_v1 + 81u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4CF8u, RaceParameter_set_accumulation, Word, (Game &game, Ptr<Object_088D4CF8> self, u32 value)) {
    Ptr<Object_088D4CF8_result> result = 0u;
    Ptr<Object_088D4CF8_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f51 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4D04u, func_088D4D04, Void, (Game &game, Ptr<Object_0885F844_1> self, u32 index, u32 value)) {
    u32 base = 0u;
    base = self->f0;
    put8(game, index + base + 0x58u, value);
}

GT_FUNCTION(0x088D4DACu, RaceParameter_set_with_ghost, Word, (Game &game, Ptr<Object_088D4DAC> self, u32 value)) {
    Ptr<Object_088D4DAC_result> result = 0u;
    Ptr<Object_088D4DAC_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f4F = static_cast<u8>(value);
    return result;
}

// func_088D4DB8(this) -> whether the byte at +0x54 of *this is nonzero.
GT_FUNCTION(0x088D4DB8u, func_088D4DB8, Word, (Game &game, Ptr<Object_088D4DB8> self)) {
    u32 kept_v1 = 0u;
    kept_v1 = self->f0;
    return u8_at(game, kept_v1 + 0x54u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4DC8u, func_088D4DC8, Void, (Game &game, Ptr<Object_088D4DC8> self, u32 value)) {
    Ptr<Object_088D4DC8_answer> answer = 0u;
    answer = self->f0;
    answer->f54 = static_cast<u8>(value);
}

GT_FUNCTION(0x088D4DE4u, RaceParameter_set_disable_collision, Word, (Game &game, Ptr<Object_088D4DE4> self, u32 value)) {
    Ptr<Object_088D4DE4_result> result = 0u;
    Ptr<Object_088D4DE4_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f55 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4DF0u, RaceParameter_penalty_condition, Word, (Game &game, Ptr<Object_08861CB0_1> body)) {
    Ptr<Object_088D5AA8_result> kept_v1 = 0u;
    kept_v1 = body->f0;
    return static_cast<u32>(s8_at(game, kept_v1 + 86u));
}

GT_FUNCTION(0x088D4DFCu, RaceParameter_set_penalty_condition, Word, (Game &game, Ptr<Object_088D4DFC> self, u32 value)) {
    Ptr<Object_088D4DFC_result> result = 0u;
    Ptr<Object_088D4DFC_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f56 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4E08u, func_088D4E08, Word, (Game &game, Ptr<Object_08861CB0_1> settings)) {
    Ptr<Object_088D5AA8_result> kept_v1 = 0u;
    kept_v1 = settings->f0;
    return u8_at(game, kept_v1 + 96u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D4E24u, func_088D4E24, Word, (Game &game, Ptr<u32> settings, u32 a1)) {
    return u8_at(game, a1 + *settings + 0x61u);
}

GT_FUNCTION(0x088D4E34u, func_088D4E34, Word, (Game &game, Ptr<u32> settings, u32 a1)) {
    return func_088D4E24(game, settings, a1);
}

GT_FUNCTION(0x088D4E4Cu, func_088D4E4C, Word, (Game &game, Ptr<Object_088D4E4C> self, u32 a1)) {
    const u32 record = self->f0;
    return u8_at(game, record + (a1 == 1u ? 0x72u : 0x6Eu));
}

// func_088D4E84(holder, side) -> side 1: the byte at +0x72 / 100; otherwise the byte at +0x6E / -100.
GT_FUNCTION(0x088D4E84u, func_088D4E84, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->f0;
    if (sign == 1u) {
        return static_cast<float>(static_cast<s32>(object->f72)) / 100.0f;
    } else {
        return static_cast<float>(static_cast<s32>(object->f6E)) / -100.0f;
    }
}

GT_FUNCTION(0x088D4EC8u, func_088D4EC8, Word, (Game &game, Ptr<Object_088D4EC8> self, u32 a1)) {
    const u32 record = self->f0;
    return u8_at(game, record + (a1 == 1u ? 0x73u : 0x6Fu));
}

// func_088D4F00(holder, which) -> the byte at +0x73 (which == 1) or +0x6F of *holder, as a float.
GT_FUNCTION(0x088D4F00u, func_088D4F00, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->f0;
    const u32 value = u8_at(game, object + (sign == 1u ? 0x73u : 0x6Fu));
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x088D4F2Cu, func_088D4F2C, Word, (Game &game, Ptr<Object_088D4F2C> self, u32 a1)) {
    const u32 record = self->f0;
    return u8_at(game, record + (a1 == 1u ? 0x74u : 0x70u));
}

// func_088D4F64(holder, side) -> 10 × the byte at +0x74 (side 1) or +0x70.
GT_FUNCTION(0x088D4F64u, func_088D4F64, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 sign)) {
    const Ptr<Object_088D5AA8_result> object = self->f0;
    const u32 at = sign == 1u ? 0x74u : 0x70u;
    return static_cast<float>(static_cast<s32>(u8_at(game, object + at))) * 10.0f;
}

GT_FUNCTION(0x088D4FB4u, RaceParameter_set_rolling_player_grid, Word, (Game &game, Ptr<Object_088D4FB4> converted, u32 value)) {
    Ptr<Object_088D4FB4_result> result = 0u;
    Ptr<Object_088D4FB4_result> answer = 0u;
    answer = converted->f0; result = answer;
    answer->f71 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4FC0u, func_088D4FC0, Word, (Game &game, Ptr<Object_08861CB0_1> self)) {
    Ptr<Object_088D5AA8_result> kept_v1 = 0u;
    kept_v1 = self->f0;
    return u8_at(game, kept_v1 + 0x75u);
}

GT_FUNCTION(0x088D4FCCu, func_088D4FCC, Word, (Game &game, Ptr<Object_088D4FCC> self, u32 value)) {
    Ptr<Object_088D4FCC_result> result = 0u;
    Ptr<Object_088D4FCC_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f75 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D4FD8u, func_088D4FD8, Void, (Game &game, Ptr<Object_088D4FD8> self, u32 index, u32 value)) {
    func_088EF554(game, address_of(self->f0->f82), index, value);
}

GT_FUNCTION(0x088D4FE4u, func_088D4FE4, Void, (Game &game, Ptr<Object_088D4FE4> self, u32 slot, u32 value)) {
    func_088EF470(game, address_of(self->f0->f82), slot, value);
}

GT_FUNCTION(0x088D4FF0u, func_088D4FF0, Word, (Game &game, Ptr<Object_08861CB0_1> body)) {
    return func_088EF50C(game, address_of(body->f0->f82));
}

GT_FUNCTION(0x088D4FFCu, RaceParameter_academy_event, Word, (Game &game, Ptr<Object_088D4FFC> self)) {
    u32 kept_v1 = 0u;
    kept_v1 = self->f0;
    return u8_at(game, kept_v1 + 87u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D500Cu, RaceParameter_set_academy_event, Word, (Game &game, Ptr<Object_088D500C> self, u32 value)) {
    Ptr<Object_088D500C_result> result = 0u;
    Ptr<Object_088D500C_result> answer = 0u;
    answer = self->f0; result = answer;
    answer->f57 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088D5018u, func_088D5018, Word, (Game &game, Ptr<Object_088D5018> self)) {
    u32 kept_v1 = 0u;
    kept_v1 = self->f0;
    return __builtin_bswap32(word(game, kept_v1 + 0u));
}

// 0x088D5108 (self = a pointer to the destination, a1 = the source; v0 = the source + 0x60): copies 0x60 bytes to
// *self in sixteen-byte steps, a word at a time when source and destination are both aligned and byte by byte (the
// unaligned lwl/lwr pair) otherwise, then answers the source plus the size 0x088D4808 reports (0x60).
GT_FUNCTION(0x088D5108u, func_088D5108, Void, (Game &game, Ptr<Object_08861CB0_1> self, u32 source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D5AA8_result> destination = self->f0;
    const auto unaligned = [&](Ptr<Object_088D5108_address_unaligned> address) {
        return u32(address->f0) | (u32(address->f1) << 8) | (u32(address->f2) << 16) | (u32(address->f3) << 24);
    };
    if (((source | destination) & 3u) != 0u) {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = unaligned(source + offset);
            const u32 w1 = unaligned(source + offset + 4u);
            const u32 w2 = unaligned(source + offset + 8u);
            const u32 w3 = unaligned(source + offset + 0xCu);
            put(game, destination + offset, w0);
            put(game, destination + offset + 4u, w1);
            put(game, destination + offset + 8u, w2);
            put(game, destination + offset + 0xCu, w3);
        }
    } else {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = word(game, source + offset);
            const u32 w1 = word(game, source + offset + 4u);
            const u32 w2 = word(game, source + offset + 8u);
            const u32 w3 = word(game, source + offset + 0xCu);
            put(game, destination + offset, w0);
            put(game, destination + offset + 4u, w1);
            put(game, destination + offset + 8u, w2);
            put(game, destination + offset + 0xCu, w3);
        }
    }
    {
        func_088D4808(game);
    }
}

// 0x088D51BC (a0 = the holder of the source blob, a1 = the destination): 0x088D47EC gives the blob's size, the
// destination is zeroed (0x08B36018) when that is longer than the 0x116 bytes copied, the blob (the word the holder
// points at) is copied and v0 = destination + size.
GT_FUNCTION(0x088D51BCu, func_088D51BC, Void, (Game &game, Ptr<Object_088D51BC> holder, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    const u32 size = func_088D47EC(game);
    if (static_cast<s32>(size) > 0x116) gt_libc_memset(game, destination, 0u, size);
    const Ptr<u8> source = holder->f0;
    for (u32 i = 0; i < 0x116u; ++i) destination[i] = source[i];
}

GT_FUNCTION(0x088D5938u, RaceParameter_time_to_finish, Word, (Game &game, Ptr<Object_0888BD14_1> self)) {
    Ptr<Object_088D5938_kept_v1> kept_v1 = 0u;
    kept_v1 = self->f0;
    return __builtin_bswap32(word(game, kept_v1 + 20u));
}

GT_FUNCTION(0x088D5948u, RaceParameter_set_time_to_finish, Word, (Game &game, Ptr<Object_088D5948> self, u32 a1)) {
    Ptr<Object_088D5948_result> result = 0u;
    Ptr<Object_088D5948_result> answer = 0u;
    answer = self->f0; result = answer;
    const u32 next_a1 = __builtin_bswap32(a1);
    answer->f14 = next_a1;
    return result;
}

GT_FUNCTION(0x088D5958u, RaceParameter_set_time_to_start, Void, (Game &game, Ptr<Object_088D5958> self, u32 a1)) {
    Ptr<Object_088D5958_answer> answer = 0u;
    answer = self->f0;
    const u32 next_a1 = __builtin_bswap32(a1);
    answer->f10 = next_a1;
}

GT_FUNCTION(0x088D5968u, RaceParameter_set_class_id, Word, (Game &game, Ptr<Object_088D5968> self, u32 a1)) {
    Ptr<Object_088D5968_result> result = 0u;
    Ptr<Object_088D5968_result> answer = 0u;
    answer = self->f0; result = answer;
    const u32 next_a1 = __builtin_bswap32(a1);
    answer->f1C = next_a1;
    return result;
}

// func_088D5948 with other constants:
GT_FUNCTION(0x088D5978u, func_088D5978, Word, (Game &game, Ptr<Object_088D5978> self, u32 a1)) {
    Ptr<Object_088D5978_result> result = 0u;
    Ptr<Object_088D5978_result> answer = 0u;
    answer = self->f0; result = answer;
    const u32 next_a1 = __builtin_bswap32(a1);
    answer->f20 = next_a1;
    return result;
}

// 0x088D5A34 (a0 = a pointer to a holder, a1 = a value): stores the value's halfword bytes swapped at holder + 0xC and, at
// holder + 8, 0x0200 when the value is zero and 0 otherwise (`wsbh` of the halfword 2 is 0x0200). v0 = the holder.
GT_FUNCTION(0x088D5A34u, RaceParameter_set_complete_laps, Word, (Game &game, Ptr<Object_088D5A34> self, u32 value)) {
    const Ptr<Object_088D5A34_result> holder = self->f0;
    holder->fC = (((value & 0xFFu) << 8) | ((value >> 8) & 0xFFu));
    const Ptr<Object_088D5A34_result> reloaded = self->f0;
    reloaded->f8 = value != 0u ? 0u : (((2u & 0xFFu) << 8) | ((2u >> 8) & 0xFFu));
    return reloaded;
}

// 0x088D5AA8 (self = object, a1 = a halfword): v0 = the word at +0; stores a1 bytes swapped at its +0xE.
GT_FUNCTION(0x088D5AA8u, RaceParameter_set_race_limit_minute, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 a1)) {
    const Ptr<Object_088D5AA8_result> holder = self->f0;
    holder->fE = static_cast<u16>(__builtin_bswap16(static_cast<u16>((a1))));
    return holder;
}

// Fills the record holder[0] with big-endian constants (word 0 = 0x66, halfwords 1 at +0xC and 4 at +0x18 / +0x1A / +0x36, words 0x1770 at +0x10 and
// 0xBB8 at +0x14, -1 at +0x20 / +0x28 / +0x2C, halfword 0x3E8 at +0x30 / +0x32 / +0x34, zero words at +0x1C / +0x38 / +0x3C), four -1 halfwords at +0x40
// with four zero bytes at +0x58, the bytes +0x25 = 0xFF, +0x4B = +0x49 = 1 and a run of zero bytes (+0x24, +0x26, +0x27, +0x48, +0x4A, +0x4C .. +0x57,
// +0x60 .. +0x64, +0x6E .. +0x70, +0x72 .. +0x79), four -1 halfwords at +0x66 and four at +0x7A, +0x71 = 0xFF; then the tail jump
// func_088EF51C(record + 0x82).
// Straight-line code and four counted loops: no branch is left for the routes to skip.
GT_FUNCTION(0x088D5AFCu, func_088D5AFC, Word, (Game &game, Ptr<Object_08861CB0_1> holder)) {
    const Ptr<Object_088D5AA8_result> record = holder->f0;
    const u32 four = (((4u & 0x00FF00FFu) << 8) | ((4u >> 8) & 0x00FF00FFu));
    const u32 minus_one_word = __builtin_bswap32(0xFFFFFFFFu);
    const u32 thousand = (((0x3E8u & 0x00FF00FFu) << 8) | ((0x3E8u >> 8) & 0x00FF00FFu));
    const u32 first_word = __builtin_bswap32(0x66u);
    const u32 one = (((1u & 0x00FF00FFu) << 8) | ((1u >> 8) & 0x00FF00FFu));
    const u32 word_6000 = __builtin_bswap32(0x1770u);
    const u32 word_3000 = __builtin_bswap32(0xBB8u);
    const u32 zero_half = (((0u & 0x00FF00FFu) << 8) | ((0u >> 8) & 0x00FF00FFu));
    const u32 zero_word = __builtin_bswap32(0u);
    record->f0 = first_word;
    record->fC = one;
    const u32 minus_one_half = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    record->fE = zero_half;
    record->f10 = word_6000;
    record->f14 = word_3000;
    record->f1A = four;
    record->f1C = zero_word;
    record->f2C = minus_one_word;
    record->f34 = thousand;
    record->f4 = zero_half;
    record->f6 = zero_half;
    record->f8 = zero_half;
    record->fA = zero_half;
    record->f36 = four;
    record->f18 = four;
    record->f20 = minus_one_word;
    record->f28 = minus_one_word;
    record->f30 = thousand;
    record->f32 = thousand;
    record->f38 = 0u;
    record->f3C = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        record->f40[i] = minus_one_half;
        record->f58[i] = 0u;
    }
    record->f4B = 1u;
    record->f25 = 0xFFFFFFFFu;
    const u32 later_minus_one_half = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    record->f48 = 0u;
    record->f49 = 1u;
    for (const u32 offset : {0x4Au, 0x4Cu, 0x4Du, 0x24u, 0x26u, 0x27u, 0x4Eu, 0x4Fu, 0x50u, 0x51u, 0x52u, 0x53u, 0x54u, 0x55u, 0x56u, 0x57u, 0x60u}) {
        put8(game, record + offset, 0u);
    }
    for (u32 i = 0u; i < 4u; ++i) {
        record->f61[i] = 0u;
        record->f66[i] = later_minus_one_half;
    }
    record->f71 = 0xFFFFFFFFu;
    for (const u32 offset : {0x6Eu, 0x6Fu, 0x70u, 0x72u, 0x73u, 0x74u, 0x75u, 0x76u, 0x77u, 0x78u, 0x79u}) put8(game, record + offset, 0u);
    for (u32 i = 0u; i < 4u; ++i) record->f7A[i] = (((0xFFFFFFFFu & 0x00FF00FFu) << 8) | ((0xFFFFFFFFu >> 8) & 0x00FF00FFu));
    return func_088EF51C(game, address_of(record->f82));
}

// func_088D5CF0(pair): deletes the owned object (+0x4, virtual +0x0 with +0x0) and clears both.
GT_FUNCTION(0x088D5CF0u, func_088D5CF0, Void, (Game &game, Ptr<Object_08861CB0_1> pair)) {
    const Ptr<Object_08BB8500> owner = pair->f4;
    if (owner == 0u) return;
    {
        GT_FRAME(0x10u);
        call_pointer(game, *owner->f0, {owner, pair->f0});
    }
    pair->f0 = 0u;
    pair->f4 = 0u;
}

GT_FUNCTION(0x088D5D44u, RaceParameter_class_id, Word, (Game &game, Ptr<Object_088D5D44> self)) {
    u32 kept_v1 = 0u;
    kept_v1 = self->f0;
    return __builtin_bswap32(word(game, kept_v1 + 28u));
}

// func_088D5EAC(this): spec_db::get_course_condition(func_088D5E80(this)) with its 64-bit result (tail call).
GT_FUNCTION(0x088D5EACu, func_088D5EAC, Word, (Game &game, u32 self)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x088D5E80u, {self});
    }
    return SpecDB_get_course_condition(game, result.v0, result.v1);
}

// 0x088D6114 (self = one record, object = another): both are compared by their 64-bit value at +0x28 (each word byte
// reversed, `wsbw`, through the stack at sp) and by their signed byte at +0x4C; 1 when both agree, else 0.
GT_FUNCTION(0x088D6114u, func_088D6114, Word, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_088D6114_1> object)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_088D5AA8_result> left = self->f0;
    const Ptr<Object_088D6114_right> right = object->f0;
    local_0 = right->f28;
    local_4 = right->f2C;
    const u32 left_high = __builtin_bswap32(left->f2C);
    const u32 left_low = __builtin_bswap32(left->f28);
    if (__builtin_bswap32((local_4)) != left_high) {
        return 0u;
    }
    if (__builtin_bswap32((local_0)) != left_low) {
        return 0u;
    }
    const s32 left_byte = left->f4C;
    const s32 right_byte = right->f4C;
    return left_byte == right_byte ? 1u : 0u;
}

// func_088D61A4() -> whether func_088D6114() is not 0.
GT_FUNCTION(0x088D61A4u, func_088D61A4, Void, (Game &game, Ptr<Object_08861CB0_1> self, Ptr<Object_088D6114_1> object)) {
    GT_FRAME(0x10u);
    func_088D6114(game, self, object) != 0u ? 1u : 0u;
}

// Returns the int result of the callee as a float: f1 holds the integer's bits, f0 its conversion.
GT_FUNCTION(0x088D61E0u, func_088D61E0, Float, (Game &game, Ptr<Object_08861CB0_1> self, u32 index)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        value = func_088D61C4(game, self, index);
    }
    return static_cast<float>(static_cast<s32>(value));
}

// 0x088D6204 (self = object): v0 = the halfword at +0xA of word(self), bytes swapped and sign-extended from 16 bits
// (`wsbw` then `sra 16`).
GT_FUNCTION(0x088D6204u, RaceParameter_finish_type, Word, (Game &game, Ptr<Object_0888BD14_1> self)) {
    const Ptr<Object_088D5938_kept_v1> holder = self->f0;
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(
        __builtin_bswap16(static_cast<u16>((holder->fA))))));
}

// func_088D6218(this, i) -> the big-endian signed 16-bit value i of the table at *this + 0x7A.
GT_FUNCTION(0x088D6218u, func_088D6218, Word, (Game &game, Ptr<Object_08861CB0_1> self, u32 index)) {
    const u32 raw = self->f0->f7A[index];
    const u32 swapped = ((raw & 0xFFu) << 24) | ((raw >> 8) << 16);  // wsbw of a zero-extended half
    return static_cast<u32>(static_cast<s32>(swapped) >> 16);
}

// Converts the big-endian s16 rate of the record into a value per the byte divisor (180 when it is zero).
GT_FUNCTION(0x088D6234u, func_088D6234, Word, (Game &game, Ptr<Object_088D6234> self)) {
    const Ptr<Object_088D6234_record> record = self->f0;
    const u32 divisor = record->f61;
    u32 result = 0xB4u;
    if (divisor != 0u) {
        const float scale = static_cast<float>(divisor) / std::bit_cast<float>(0x40666666u);
        const u32 raw = record->f66;
        const s32 swapped = static_cast<s16>(((raw & 0xFFu) << 8) | (raw >> 8));
        const float value = static_cast<float>(-swapped) / scale;
        result = static_cast<u32>(gt::trunc_word(hot::psp_mul(value, 60.0f)));
    }
    return result;
}

// func_088D6310(x) -> whether race_parameter::with_ghost holds or race_parameter::race_type gives 2.
GT_FUNCTION(0x088D6310u, func_088D6310, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    if (RaceParameter_with_ghost(game, x) != 0u) return 1u;
    return RaceParameter_race_type(game, x) == 2u ? 1u : 0u;
}

// func_088D65DC(holder *out): make_with_static — a 280-byte object (func_088EF524 on +0x82), static
// 0x08D75FE0 (vtable 0x08CC36F8) — then func_088D5AFC(out).
GT_FUNCTION(0x088D65DCu, func_088D65DC, Void, (Game &game, Ptr<Object_08861CB0_1> out)) {
    {
        GT_FRAME(0x10u);
        {
            const Ptr<Object_088D5AA8_result> object = static_cast<u32>(func_08B62344(game, 280u));
            (void)func_088EF524(game, address_of(object->f82));
            out->f0 = object;
            if (g_08D75FD8->f0 == 0u && static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(&g_08D75FD8))) != 0u) {
                g_08D75FE0 = methods_08CC36F8;
                (void)func_08B64494(game, &g_08D75FD8);
            }
            out->f4 = pointer_cast<Object_08BB8500>(&g_08D75FE0);
        }
    }
    func_088D5AFC(game, out);
}

GT_FUNCTION(0x088D6910u, func_088D6910, Void, (Game &)) {
}

GT_FUNCTION(0x088D6918u, func_088D6918, Void, (Game &)) {
}

GT_FUNCTION(0x088D6920u, func_088D6920, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D6958u, func_088D6958, Word, (Game &game, Ptr<Object_088D6958> self, u32 chosen)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088D6958_found> found = func_088F8D58(game, self->f14C, chosen);
    u32 value = 0u;
    if (found != 0u) value = found->fC;
    return value;
}

GT_FUNCTION(0x088D6984u, func_088D6984, Void, (Game &)) {
}

// Constants and readers: func_088D698C (-1), func_088B4390 (549), race_parameter::rolling_player_grid / race_parameter::penalty_level (the
// signed byte at +0x71 / +0x48 of *this), func_088B1A18 / func_088B19F4 (the byte at +0x32A / +0x328 of
// the object at +0x4).
GT_FUNCTION(0x088D698Cu, func_088D698C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088D6994u, func_088D6994, Void, (Game &)) {
}

GT_FUNCTION(0x088D699Cu, func_088D699C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088D69A4u, func_088D69A4, Void, (Game &)) {
}

GT_FUNCTION(0x088D69ACu, func_088D69AC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088D6A50u, func_088D6A50, Void, (Game &game, Ptr<Object_08865F04_2> table, u32 index, Ptr<Object_08860AD8_2> source)) {
    const Ptr<Object_088E4B6C_2> entry = table->f598 + (index << 3);
    const u32 first = source->f0;
    const u32 second = source->f2;
    const u32 third = source->f4;
    const u32 fourth = source->f6;
    put16(game, entry, first);
    entry->f2 = second;
    entry->f4 = third;
    entry->f6 = fourth;
    entry->f0 = 0u;
    const Ptr<Object_088DE24C_2> listener = table->f5E8.f28.f2C.f4;
    if (listener != 0u) func_088E4B6C(game, listener, index, entry);
}

// Copies the 8-byte entry forwarded of the table into a2.
GT_FUNCTION(0x088D6AA0u, func_088D6AA0, Word, (Game &game, Ptr<Object_088D6AA0> self, u32 forwarded, Ptr<Object_0885E668_2> target)) {
    const Ptr<Object_088D6AA0_entry> table = self->f598;
    const Ptr<Object_088D6AA0_entry> entry = table + (forwarded << 3);
    const u16 fourth = entry->f6;
    const u16 first = entry->f0;
    const u16 second = entry->f2;
    const u16 third = entry->f4;
    target->f6 = fourth;
    target->f0 = first;
    target->f2 = second;
    target->f4 = third;
    return first;
}

GT_FUNCTION(0x088D6B38u, func_088D6B38, Word, (Game &game, Ptr<Object_088D6AD0> self)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_088E49D8> member = self->f640;
        u32 result = 1u;
        if (member != 0u) result = func_088E49D8(game, member);
        return result;
    }
}

// When the owner at self + 0x640 is absent, or 0x088E5218(owner) is non-zero: 0x088D4988(self + 4, a1), then
// 0x088DC974(self, 0x088D4CDC(self + 4)), and 0x088D5028(self + 4, *(self + 0x130) + 0x5C) is tail called; otherwise it
// returns with the owner test's own v0.
GT_FUNCTION(0x088D6B6Cu, func_088D6B6C, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0885F844_1> value)) {
    Ptr<Object_08861CB0_1> list = 0u;
    Ptr<u8> item = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> owner = self->f5E8.f28.f2C.f4;
        if (owner == 0u || func_088E5218(game, pointer_cast<u32>(owner)) != 0u) {
            list = address_of(self->f4[0u]);
            func_088D4988(game, list, pointer_cast<Object_08861CB0_1>(value));
            func_088DC974(game, self, RaceParameter_grid_sort_type(game, list));
            item = word(game, self + 0x130u) + 0x5Cu;
            tail = true;
        }
    }
    if (tail) func_088D5028(game, list, item);
}

// Finds a free slot for the index, records a handle, and either forwards to the handler at +0x640 or marks the slot in use.
GT_FUNCTION(0x088D6C00u, func_088D6C00, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    GT_FRAME(0x20u);
    const s32 limit = static_cast<s32>(func_088D9F80(game, self));
    const s32 count = static_cast<s32>(func_088DAA8C(game, self));
    if (!(count < limit)) return;
    if (signed_of(self->f58[index].f4) < 0) {
        self->f58[index].f0 = 0u;
        self->f58[index].f4 = 0u;
    }
    const Ptr<Object_088DE24C_2> owner = self->f5E8.f28.f2C.f4;
    if (owner != 0u) {
        frame.close();
        return func_088E469C(game, owner, index);
    }
    const s32 state = signed_of(self->f58[index].f4);
    if (state > 0) return;
    if (state == 0 && self->f58[index].f0 != 0u) return;
    self->f58[index].f0 = 0xFFFFFFFFu;
    self->f58[index].f4 = 0xFFFFFFFFu;
    u32 slot = 0u;
    for (;;) {
        const s32 slots = static_cast<s32>(func_088DAA8C(game, self));
        if (!(static_cast<s32>(slot) < slots)) return;
        const Ptr<Object_088D6C00_slot_address> slot_address = slot + word(game, self + 0x130u);
        if (slot_address->f50 == -1) break;
        ++slot;
    }
    const u64 handle = func_088D9C70(game, self);
    const u32 record = self->fC0 + ((index * 0x5Fu) << 3);
    self->f58[index].f0 = static_cast<u32>(handle);
    self->f58[index].f4 = static_cast<u32>(handle >> 32);
    func_088E7EBC(game, record, slot);
    const Ptr<Object_088D6C00_slot_address_v2> slot_address = slot + word(game, self + 0x130u);
    slot_address->f50 = index;
}

// 0x088D6DC0 (a0 = object): when the word at +0x640 is set, 0x088DAA84(object) == 0 gives v1 = 1; otherwise 0x088DAADC(object)
// == 0 gives v1 = 1, and a nonzero answer stores -1 at +0x2C, zeroes the bytes at +0x1D, +0x26 and +0x1C, and gives v1 = 0.
GT_FUNCTION(0x088D6DC0u, func_088D6DC0, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->f5E8.f28.f2C.f4 != 0u) {
        if (func_088DAA84(game, self) == 0u) {
            result = 1u;
        } else if (func_088DAADC(game, self) == 0u) {
            result = 1u;
        } else {
            self->f2C[0u].f0[0u] = 0xFFFFFFFFu;
            put8(game, self + 0x1Du, static_cast<u8>(0u));
            put8(game, self + 0x26u, static_cast<u8>(0u));
            put8(game, self + 0x1Cu, static_cast<u8>(0u));
            result = 0u;
        }
    }
    return result;
}

// Hands the object that func_088D9B9C finds at `index` to func_088E862C, with the low byte of `flag_word`.
GT_FUNCTION(0x088D6E2Cu, func_088D6E2C, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 flag_word)) {
    u32 found;
    const u32 flag = flag_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        found = func_088D9B9C(game, self, index);
    }
    func_088E862C(game, found, flag);
}

GT_FUNCTION(0x088D6E58u, func_088D6E58, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088FE2A4(game, word(game, self + 20u)) == 0u) return;
    if (func_088D9E58(game, self) == 0u) put8(game, self + 32u, 1u);
}

// func_088D6E9C(this): the byte +0x21 = 1 when func_088D9E58(this) is non-zero; func_088D6E58(this): the byte +0x20 = 1
// when func_088FE2A4(the object +0x14) is non-zero and func_088D9E58(this) is 0.
GT_FUNCTION(0x088D6E9Cu, func_088D6E9C, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9E58(game, self) != 0u) put8(game, self + 33u, 1u);
}

// func_088D6FD4(self, delta, flag, value) -> 0 or 1: unless func_088DAA84(self, delta, flag, value) holds, a set time
// (64-bit at self->+0x130 + 0x38) is cleared with +0x40 and func_088DC1B8(self, 2, 0, 0) runs (0 when none was set).
// Otherwise t = the 64-bit func_088D9C70(self) + delta; when func_088DAADC agrees and t has reached the limit at
// self->+0x130 + 0x40, nothing more happens. Else the byte self->+0x5B9 may be set to !flag (when self->+0x640 is set,
// func_088E5B9C of it agrees and the byte +0x13 of the timer block is clear), the timer's +0x40 becomes t (or 0 when
// +0x5B9 is set and +0x13 clear), self->+0x2C = value; the byte self->+0x26 = flag in both kept paths.
GT_FUNCTION(0x088D6FD4u, func_088D6FD4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 delta, u32 flag_word, u32 value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    if (func_088DAA84(game, self) == 0u) {
        const Ptr<Object_088DC180> timer = word(game, self + 0x130u);
        if ((timer->f38 | timer->f3C) == 0u) {
            return 0u;
        }
        timer->f38 = 0u;
        timer->f3C = 0u;
        const Ptr<Object_088DC180> block = word(game, self + 0x130u);
        block->f40 = 0u;
        block->f44 = 0u;
        func_088DC1B8(game, self, 2u);
        put8(game, self + 0x26u, flag);
        return 1u;
    }
    const u64 both = func_088D9C70(game, self);
    const u32 now = static_cast<u32>(both);
    const u32 low = now + delta;
    const u32 carry = low < now ? 1u : 0u;
    const u32 high = static_cast<u32>(both >> 32) + carry;
    if (func_088DAADC(game, self) != 0u) {
        const Ptr<Object_088DC180> block = word(game, self + 0x130u);
        const u32 limit_high = block->f44;
        const bool before = high < limit_high || (limit_high == high && low < block->f40);
        if (!before) {
            return 1u;
        }
    }
    const Ptr<Object_088DE24C_2> watcher = self->f5E8.f28.f2C.f4;
    Ptr<Object_088DC180> block = word(game, self + 0x130u);
    if (watcher != 0u) {
        const u32 agreed = func_088E5B9C(game, watcher);
        block = word(game, self + 0x130u);
        if (agreed != 0u && block->f13 == 0u) self->f5B9 = flag ^ 1u;
    }
    if (self->f5B9 != 0u && block->f13 == 0u) {
        block->f40 = 0u;
        block->f44 = 0u;
    } else {
        block->f40 = low;
        block->f44 = high;
    }
    self->f2C[0u].f0[0u] = value;
    put8(game, self + 0x26u, flag);
    return 1u;
}

// 0x088D7158 (a0 = object, flag_word = a byte): two precondition checks, the byte `flag_word ^ 1` written at +0x13 of the word at +0x130
// (after 0x088E4120 on the member at +0x640 when the byte is 0), then either the 0x088D6FD4 path (which sets +0x1F) or
// 0x088DDB6C; v0 = v1 = 1 on both, 0 when a check fails.
GT_FUNCTION(0x088D7158u, func_088D7158, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    if (func_088D9E58(game, self) == 0u) {
        return 0u;
    }
    if (func_088DA0BC(game, self) == 0u) {
        return 0u;
    }
    const Ptr<Object_088DE24C_2> inner = self->f5E8.f28.f2C.f4;
    if (inner != 0u && flag == 0u) func_088E4120(game, inner);
    const Ptr<Object_088DC180> holder = word(game, self + 0x130u);
    holder->f13 = flag ^ 1u;
    if (func_088DAA84(game, self) != 0u) {
        func_088D6FD4(game, self, 0u, 0u, 0xFFFFFFFFu);
        put8(game, self + 0x1Fu, 1u);
    } else {
        func_088DDB6C(game, self);
    }
    return 1u;
}

GT_FUNCTION(0x088D76ECu, func_088D76EC, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    u32 tail_argument = 0u;
    bool tail = false;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088DE24C_2> listener = self->f5E8.f28.f2C.f4;
        if (listener != 0u) {
            const Ptr<Object_088D76EC_record> record = func_088D9B9C(game, self, index);
            if (record->f1C == 1u) {
                tail = true;
                tail_argument = record->f2E4;
            }
        }
    }
    if (tail) func_088E4704(game, self->f5E8.f28.f2C.f4, tail_argument);
}

// func_088D7744(this, flag) -> 1 and byte +0x5B6 = flag when +0x640 is 0 or flag is 0, else 0.
GT_FUNCTION(0x088D7744u, func_088D7744, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 a1)) {
    const u32 flag = a1 & 255u;
    if (self->f5E8.f28.f2C.f4 == 0u || flag == 0u) {
        self->f5B6 = flag;
    }
}

// func_088D776C(this, flag) -> 1 after storing the flag byte at +0x5B7, unless the child at +0x640
// exists and the flag is set (then 0).
GT_FUNCTION(0x088D776Cu, func_088D776C, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (self->f5E8.f28.f2C.f4 == 0u || flag == 0u) {
        self->f5B7 = static_cast<u8>(flag);
    }
}

// func_088D78D8(this, flag): byte +0x5B8 = flag, byte +0x25 = flag ^ 1.
GT_FUNCTION(0x088D78D8u, func_088D78D8, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 a1)) {
    const u32 flag = a1 & 255u;
    self->f5B8 = flag;
    put8(game, self + 37u, flag ^ 1u);
}

// Starts slot `index` of `self`: prepares it when needed, runs 0x088E84B0 and, when 0x088E8A84 accepts `arg`, runs the slot
// with `flag` (low byte). Returns 1 when it ran, else 0.
GT_FUNCTION(0x088D7B04u, func_088D7B04, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index, Ptr<Object_088A3710> arg, u32 flag)) {
    GT_FRAME(0x20u);
    flag &= 0xFFu;
    if (signed_of(index) < 0) {
        return 0u;
    }
    if (!(signed_of(index) < signed_of(func_088D9F80(game, self)))) {
        return 0u;
    }
    const Ptr<Object_088E7E94> slot = address_of(self->fC0->f0[index]);
    if (slot->f1C == 0u) {
        if (func_088DA4C8(game, self, 1u) == 0u) {
            return 0u;
        }
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (below) {
            const s32 state = signed_of(self->f58[index].f4);
            if (state < 0) {
                return 0u;
            }
            if (state == 0 && self->f58[index].f0 == 0u) {
                return 0u;
            }
        } else {
            func_088E7EBC(game, slot, index);
        }
        func_088CBFD4(game);
        func_088CB3A4(game);
    } else {
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (!below) {
            gt_libc_page_heap_heap_lock(game, self + 0xC8u);
            func_088E7EBC(game, slot, index);
            gt_libc_page_heap_heap_unlock(game, self + 0xC8u);
        }
    }
    func_088E84B0(game);
    if (slot->f4 == 1u) {
        return 0u;
    }
    func_088DE24C(game, self, 1u, 0u);
    u32 ran = 0u;
    if (func_088E8A84(game, slot, arg) != 0u) {
        const s32 limit = signed_of(func_088D9F80(game, self));
        const bool below = signed_of(func_088DAA8C(game, self)) < limit;
        if (below) func_088E89A4(game, slot);
        func_088D1FBC(game, pointer_cast<Object_088D1858_2>(self->f5E8.f28.f8), index, flag);
        ran = 1u;
    }
    func_088D9BBC(game, self, 0u, 0u);
    return ran;
}

// func_088D7F54(this, i) -> whether entry i (0x2F8 bytes, table at +0xC0) has its word at +0xC and its
// byte at +0x10 set.
GT_FUNCTION(0x088D7F54u, func_088D7F54, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 mode)) {
    const Ptr<Object_088E7E94> entry = address_of(self->fC0->f0[mode]);
    return (entry->fC != 0u && entry->f10 != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x088D7F94u, func_088D7F94, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088D7F9Cu, func_088D7F9C, Word, (Game &game, Ptr<Object_088D7F9C> self)) {
    return self->f650;
}

GT_FUNCTION(0x088D7FA4u, func_088D7FA4, Word, (Game &game, Ptr<Object_088D7FA4> self)) {
    return self->f654;
}

GT_FUNCTION(0x088D7FACu, func_088D7FAC, Word, (Game &game, Ptr<Object_088D7FAC> self)) {
    return self->f658;
}

// func_088D7FB4(this) -> whether func_088D9FAC holds and func_088FE2A4 of +0x14 too.
GT_FUNCTION(0x088D7FB4u, func_088D7FB4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9FAC(game, self) == 0u) return 0u;
    return func_088FE2A4(game, word(game, self + 20u)) != 0u ? 1u : 0u;
}

// func_088D7FF8(this) -> 0 when an entry (760 bytes from the array +0xC0) with its +0xC set has its byte +0x10 clear, else 1 (over the
// func_088D9F80(this) entries).
GT_FUNCTION(0x088D7FF8u, func_088D7FF8, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    for (s32 i = 0;; ++i) {
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (!(i < count)) {
            return 1u;
        }
        const Ptr<Object_088E7E94> entry = address_of(self->fC0->f0[i]);
        if (entry->fC != 0u && entry->f10 == 0u) {
            return 0u;
        }
    }
}

} // namespace gt::game
