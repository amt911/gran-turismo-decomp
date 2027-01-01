// Functions that share the helpers of this file.
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 stream_peek(Game &game, u32 buffer) {
    const u32 cursor = word(game, buffer + 8u);
    if (cursor < word(game, buffer + 0xCu)) return u8_at(game, cursor);
    const u32 table = word(game, buffer);
    return call_pointer(game, word(game, table + 0x24u), {buffer}).v0;
}

u32 stream_take(Game &game, u32 buffer) {
    const u32 cursor = word(game, buffer + 8u);
    if (cursor < word(game, buffer + 0xCu)) {
        put(game, buffer + 8u, cursor + 1u);
        return u8_at(game, cursor);
    }
    const u32 table = word(game, buffer);
    return call_pointer(game, word(game, table + 0x28u), {buffer}).v0;
}

struct Member {
    u32 vector;       // begin, end, cap
    u32 index;        // the s16 key; the table object at index + 8
    u32 element_size; // 8 (0x08B01934) or 6 (0x08B0225C)
    u32 grow;         // the vector's growth function (0x08C47C08 / 0x08C47728)
    u32 update;       // the table's updater (0x08C46854 / 0x08C47DFC)
};

void copy_record(Runtime &rt, u32 destination, u32 source, u32 element_size) {
    put(rt, destination, word(rt, source));
    if (element_size == 8u) put(rt, destination + 4u, word(rt, source + 4u));
    else put16(rt, destination + 4u, u16_at(rt, source + 4u));
}

u32 member_record(Game &game, const Member &member, u32 frame, u32 record) {
    const s32 key = s16_at(game, member.index);
    if (key == -1) {
        const u32 end = word(game, member.vector + 4u);
        if (end == word(game, member.vector + 8u)) {
            call_address(game, member.grow, {member.vector, end, record});
        } else if (end != 0u) {
            copy_record(game, end, record, member.element_size);
            put(game, member.vector + 4u, end + member.element_size);
        } else {
            put(game, member.vector + 4u, member.element_size);
        }
        return word(game, member.vector + 4u) - member.element_size;
    }
    const u32 table = word(game, member.index + 8u);
    u32 indexed = 0u;
    if (key >= 0) indexed = word(game, table) + member.element_size * static_cast<u32>(key);
    // The structure handed to the updater (sp+0x18) and the two surrounding ones; the words at sp+0x38 / sp+0x48 are
    // the original's stale stack slots, so they are read, not invented.
    put(game, frame + 8u, word(game, frame + 0x48u));
    put(game, frame + 0xCu, table);
    put(game, frame + 0x10u, indexed);
    put(game, frame + 0x14u, 0u);
    put(game, frame + 0x3Cu, table);
    put(game, frame + 0x40u, indexed);
    put(game, frame + 0x44u, 0u);
    put(game, frame + 0x4Cu, table);
    put(game, frame + 0x50u, indexed);
    put(game, frame + 0x54u, 0u);
    put(game, frame + 0x18u, word(game, frame + 0x38u));
    put(game, frame + 0x1Cu, table);
    put(game, frame + 0x20u, indexed);
    put(game, frame + 0x24u, 0u);
    call_address(game, member.update, {frame + 0x60u, member.index, frame + 0x18u});
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame + 0x28u + offset, word(game, frame + 0x60u + offset));
    copy_record(game, indexed, record, member.element_size);
    return indexed;
}

u32 call_through(Game &game, u32 v0_before, u32 target, std::initializer_list<u32> arguments = {}) {
    low_word_before(game, v0_before);
    const u32 result = call_address(game, target, arguments, {}).v0;
    return result;
}

void release_cell(Game &game, u32 data, u32 flag_address) {
    const u32 cell = data - 0xCu;
    if (cell == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, cell);
    }
}

} // namespace

// --- 0x089CA474 ---
// a0 = the output string cell, a1 = a name, a2 = 1 (a fixed text, 08B8A4C0 with 0x08CA668C and 8) or 2 (a string
// from a3 + 4's virtual +0xC, appended with 08B855E0), a3 = the source object. Continues only while the cell at
// sp+0xC holds a non-empty string (word at cell - 0xC): builds two temporaries (089C5850, 089BAC14), a third from
// the source's virtual +0xC, joins them with 089CA288 into the output cell and releases everything. v0 is the last
// release's answer.
GT_FUNCTION(0x089CA474u, MManager_loadWidget, Void, (Game &game, u32 out, u32 name, u32 kind, Ptr<Object_089CA474_3> source)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 empty = &g_empty_string_sentinel;
    local_C = empty + 0xCu;
    if (kind == 1u) {
        assign_chars(game, &local_C, text_08CA668C, 8u);
    } else if (kind == 2u) {
        const Ptr<Object_089CA474_inner> inner = source->f4;
        if (inner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089CA474_vtable> vtable = inner->f0;
        const u32 target = vtable->fC;
        call_through(game, vtable, target, {address_of(local_8), inner});
        String_assign(game, &local_C, &local_8);
        release_cell(game, local_8, frame.at(2u));
    }
    const u32 handle = local_C;
    if (word(game, handle - 0xCu) == 0u) {
    } else {
        GT_LOCAL(u32, text, 0x10u);
        GT_LOCAL(Object_089CA288_1, value, 0x14u);
        mManager_holder_from(game, &text, name);
        func_089BAC14(game, address_of(value));
        const Ptr<Object_089C4FD4> first = text;
        if (first == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089CA474_inner_v2> inner = source->f0;
        if (inner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089CA474_vtable_v2> vtable = inner->f0;
        const u32 target = vtable->fC;
        call_through(game, vtable, target, {address_of(local_4), inner});
        load_object_from_path(game, first, &value, address_of(local_4), pointer_cast<Object_089C8818_2>(&local_C));
        release_cell(game, local_4, frame.at(1u));
        if (out != address_of(value)) gt_core_holder_reset(game, out, value.f0);
        gt_core_holder_destroy(game, &value.f0);
        gt_core_holder_destroy(game, &text);
    }
    release_cell(game, local_C, frame.at(0u));
}

// --- 0x08A24E54 ---
// a0 = an object whose +0x58 stream exists (nothing happens, v0 = 0, when it is null): re-reads the stream's name
// (08A23838, 08ABBB60, 08B85EB8 into the frame) and assigns it to the two string cells at +0x64 and +0x68
// (08B89124, 08B855E0), giving each copy to a two-base temporary over +0x10 / +0x34 (08AC08D4, 08AC0B68), then
// releases the temporaries and the three frame cells from the last one back.
GT_FUNCTION(0x08A24E54u, refresh_stream_name_strings, Void, (Game &game, Ptr<Object_08A23838> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08AC0880_2, local_1C, 0x1Cu);
    GT_LOCAL(Object_08AC0880_2, local_2C, 0x2Cu);
    if (self->holder == 0u) {
        return;
    }
    delete_held_objects(game, self);
    const Ptr<Object_08ABBB60> stream = self->holder;
    const u32 empty = &g_empty_string_sentinel;
    local_14 = empty + 0xCu;
    local_10 = empty + 0xCu;
    GT_LOCAL(u32, text, 0x18u);
    const u32 name = get_object_value_or_default(game, stream);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(5u));
    concatenate_strings(game, address_of(local_C), address_of(self->string), &text);
    String_assign(game, &local_10, &local_C);
    release_cell(game, local_C, frame.at(4u));
    concatenate_strings(game, address_of(local_8), self + 0x68u, &text);
    String_assign(game, &local_14, &local_8);
    release_cell(game, local_8, frame.at(3u));
    // The two two-base temporaries over self + 0x10 and self + 0x34 (0x08AB930C / 0x08AB91D8 per base pair).
    local_2C.lower_first = 0x08AB930Cu;
    local_2C.lower_second = self + 0x10u;
    local_2C.upper_first = 0x08AB91D8u;
    local_2C.upper_second = self + 0x10u;
    forward_with_zeroed_record(game, local_10, &local_2C);
    local_1C.lower_first = 0x08AB930Cu;
    local_1C.lower_second = self + 0x34u;
    local_1C.upper_first = 0x08AB91D8u;
    local_1C.upper_second = self + 0x34u;
    forward_with_zeroed_record(game, local_14, &local_1C);
    run_two_steps(game);
    release_cell(game, text, frame.at(2u));
    release_cell(game, local_14, frame.at(1u));
    release_cell(game, local_10, frame.at(0u));
}

GT_FUNCTION(0x08B01934u, add_tagged_record, Word, (Game &game, Ptr<Object_08AFD994_1> self, u32 value, u32 tag)) {
    constexpr u32 kRecordValueMask = 0x7FFFu;
    constexpr u32 kHalfWordMask = 0xFFFFu;
    constexpr u32 kRecordSentinel = 0xFFFFu;
    GT_FRAME(0x80u);
    const u32 base = frame.at(0u);
    // The record: the 15-bit value above bit 0 (the asm clears bit 0 first, so the stack word it loads is dead), the
    // 16-bit tag, then the sentinel word.
    const u32 record0 = ((value & kRecordValueMask) << 1) | ((tag & kHalfWordMask) << 16);
    put(game, base, record0);
    put16(game, base + 2u, static_cast<u16>(tag));
    put16(game, base + 6u, static_cast<u16>(kRecordSentinel));
    put16(game, base + 4u, static_cast<u16>(kRecordSentinel));
    const Member member{self + 0x44u, self + 0x50u, 8u, 0x08C47C08u, 0x08C46854u};
    return member_record(game, member, base, base);
}

GT_FUNCTION(0x08B0225Cu, add_sentinel_record, Word, (Game &game, Ptr<Object_08AFD994_1> self)) {
    GT_FRAME(0x80u);
    const u32 base = frame.at(0u);
    // The record is the constant sentinel {0xFFFF, 0x0000, 0xFFFF}; the second argument register is reused as its first
    // word and neither of the function's value arguments is read.
    put(game, base, 0xFFFFu);
    put16(game, base + 4u, 0xFFFFu);
    const Member member{self + 0x7Cu, self + 0x88u, 6u, 0x08C47728u, 0x08C47DFCu};
    return member_record(game, member, base, base);
}

// 0x08C57080 (a0 = stream object, a1 = output bytes, a2 = limit, adjusted = delimiter byte): 0x08C55FDC(sp, self, 1) writes
// a status byte at sp; a zero byte ends with no data. Otherwise the buffer at self + word(self[0] - 0xC) + 0x78 is
// peeked and its characters copied to the output until the delimiter, end of buffer or the limit; each copy bumps the
// counter at self + 4. The end sets (self + word(self[0] - 0xC)) + 0x14 to its old value OR-ed with 2 (end of buffer),
// 4 (nothing copied) or 0. v0 = self on every exit, as the asm leaves it.
GT_FUNCTION(0x08C57080u, read_until_delimiter, Word, (Game &game, Ptr<Object_08C57080> self, Ptr<u8> output, s32 limit, u32 adjusted)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 delimiter = adjusted & 0xFFu;
    self->f4 = 0u;
    forward_locale_digit_step(game, &local_0, pointer_cast<Object_08C55FDC_1>(self), 1u);
    u32 state = 0u;
    if (local_0 != 0u) {
        catching(game, [&]() {
            const Ptr<Object_08C57080_buffer> buffer = word(game, self + word(game, self->method_table - 0xCu) + 0x78u);
            u32 character = stream_peek(game, buffer);
            for (;;) {
                if (!(static_cast<s32>(self->f4 + 1u) < limit)) {
                    state = character != 0xFFFFFFFFu ? 0u : 2u;
                    break;
                }
                if (character == 0xFFFFFFFFu) {
                    state = 2u;
                    break;
                }
                if (character == delimiter) break;
                *output = character;
                ++output;
                self->f4 += 1u;
                character = stream_take(game, buffer);
                if (character != 0xFFFFFFFFu) character = stream_peek(game, buffer);
            }
        }, [&](u32 exception) {
            mark_stream(game, self, exception);
            state = 0u;
        });
    }
    if (limit > 0) *output = 0u;
    if (self->f4 == 0u) state |= 4u;
    if (state != 0u) {
        const Ptr<Object_08C57080_derived> derived = self + word(game, self->method_table - 0xCu);
        Ios_clear(game, pointer_cast<Object_08C54CFC>(derived), derived->flags | state);
    }
    return self;
}

} // namespace gt::game
