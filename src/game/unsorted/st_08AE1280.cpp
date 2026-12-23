// Structured rewrites of functions from 08AE1280 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE1280 {

using namespace gt::game::structured;

namespace {

// A list node, or 0 when its key at +8 is negative (the end of the list). v0 is left at that test's result.
static u32 live_node_111(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const bool ended = s32_at(rt, node + 8u) < 0;
    give(ctx, ended ? 1u : 0u);
    return ended ? 0u : node;
}

} // namespace

// Lists the entries of `object` in a stack buffer (0x08ADE3A8) and hands them to 0x08AE0F64 with the amount, clamped to
// [-0x80, 0x80] and converted, and the float scale.
void func_08AE1280(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 amount = signed_of(argument(ctx, 1));
    const float scale = float_argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u, {object, static_cast<u32>(amount)}, {scale});
    const u32 entries = frame.alloca_bytes(word(rt, 0x08D4069Cu) * 4u, 0xFu, 4u);
    const u32 count = call(rt, ctx, 0x08ADE3A8u, {entries, object, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    const s32 clamped = amount < -0x80 ? -0x80 : (amount < 0x80 ? amount : 0x80);
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(clamped)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {scale});
}

// Lists the entries of `object` in a stack buffer (0x08ADE4AC) and hands them to 0x08AE0F64 with the amount, clamped to
// [-0x80, 0x80] and converted, and the float scale.
void func_08AE1554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 amount = signed_of(argument(ctx, 1));
    const float scale = float_argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AEB808u, {object, static_cast<u32>(amount)}, {scale});
    const u32 entries = frame.alloca_bytes(word(rt, 0x08D4069Cu) * 4u, 0xFu, 4u);
    const u32 count = call(rt, ctx, 0x08ADE4ACu, {entries, object, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    const s32 clamped = amount < -0x80 ? -0x80 : (amount < 0x80 ? amount : 0x80);
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(clamped)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {scale});
}

// Lists entries in a stack buffer (0x08ADE2B4) and hands them to 0x08AE0F64 with the level, clamped to [-0x80, 0x80]
// and converted, and the float scale.
void func_08AE16EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AEB808u, {object}, {scale});
    const u32 entries = frame.alloca_bytes(word(rt, 0x08D4069Cu) * 4u, 0xFu, 4u);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {entries, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    const s32 level = signed_of(object);
    const s32 clamped = level < -0x80 ? -0x80 : (level < 0x80 ? level : 0x80);
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(clamped)});
    call(rt, ctx, 0x08AE0F64u, {entries, count, converted}, {scale});
}

// Advances a position from `start` over `length` units, reporting through 0x08AE0CD8 every table entry (0xC bytes, time at +4) passed.
// Arguments: listener, loop start, loop end (negative: none), table, count, start, length, flags pointer (bit 8 set on wrap). Returns the position.
void func_08AE1D6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 listener = argument(ctx, 0);
    u32 loop_start = argument(ctx, 1);
    u32 loop_end = argument(ctx, 2);
    const u32 table = argument(ctx, 3);
    const s32 count = signed_of(argument(ctx, 4));
    u32 position = argument(ctx, 5);
    const s32 length = signed_of(argument(ctx, 6));
    const u32 flags = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    if ((loop_start | loop_end) == 0u) {
        loop_start = 0xFFFFFFFFu;
        loop_end = 0xFFFFFFFFu;
    }
    const bool loops = signed_of(loop_end) >= 0;
    for (s32 done = 0; done < length;) {
        s32 span = length - done;
        if (loops) {
            const s32 room = signed_of(loop_end - position);
            if (room < span) span = room;
        }
        const u32 span_end = position + static_cast<u32>(span);
        if (table != 0u && span > 0 && count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const s32 time = s32_at(rt, table + 4u + static_cast<u32>(index) * 0xCu);
                if (time >= signed_of(position) && time < signed_of(span_end)) {
                    call(rt, ctx, 0x08AE0CD8u, {listener, static_cast<u32>(index)});
                }
            }
        }
        position = span_end;
        if (loops && signed_of(span_end) >= signed_of(loop_end)) {
            position = loop_start;
            if (flags != 0u) put(rt, flags, word(rt, flags) | 0x100u);
        }
        done += span;
    }
    give(ctx, position);
}

// Sets the two levels (a1, a2, clamped to [-0x1000, 0x1000]) of category a0 (< 0x20) and, when they change, calls
// 0x08ADDF88 on every listed object of that category. A bad category is reported when the debug flag is set.
void func_08AE22E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 category = argument(ctx, 0);
    s32 first = signed_of(argument(ctx, 1));
    s32 second = signed_of(argument(ctx, 2));
    GuestVarFrame frame(ctx, 0x30u);
    if (category >= 0x20u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) == 0u) {
            give(ctx, 0x08CE0000u);
            return;
        }
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xCF5u, 0x08C9140Cu, category});
        return;
    }
    first = first < -0x1000 ? -0x1000 : (first < 0x1000 ? first : 0x1000);
    second = second < -0x1000 ? -0x1000 : (second < 0x1000 ? second : 0x1000);
    const u32 settings = 0x08D40674u;
    const u32 entry = settings + category * 8u;
    if (word(rt, entry + 0x34u) == static_cast<u32>(first)) {
        const u32 current = word(rt, entry + 0x38u);
        give(ctx, current);
        if (current == static_cast<u32>(second)) return;
    }
    put(rt, entry + 0x38u, static_cast<u32>(second));
    put(rt, entry + 0x34u, static_cast<u32>(first));
    call(rt, ctx, 0x08AEB808u, {category, static_cast<u32>(first), static_cast<u32>(second)});
    const u32 objects = frame.alloca_bytes(word(rt, settings + 0x28u) * 4u, 0xFu, 4u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {objects}));
    call(rt, ctx, 0x08AEB82Cu);
    if (count <= 0) return;
    u32 slot = objects;
    s32 remaining = count;
    do {
        const u32 object = word(rt, slot);
        --remaining;
        slot += 4u;
        const s32 object_category = s16_at(rt, object + 0x20u);
        give(ctx, static_cast<u32>(object_category));
        if (static_cast<u32>(object_category) == category) call(rt, ctx, 0x08ADDF88u, {object, 1u});
    } while (remaining != 0);
}

// Starts the sound of object a0: gets a channel (0x08AE69F4), sends it a start message built from the object's fields and
// keeps the channel at +0x98 (-1 when none). Returns 1 on success, else 0; an object without a sound id is reported.
void func_08AE2714(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    const s32 sound = s16_at(rt, object + 0x22u);
    put(rt, object + 0x98u, 0xFFFFFFFFu);
    if (sound < 0) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91428u, 0x73u, 0x08C91438u, word(rt, object + 8u)});
        }
        give(ctx, 0u);
        return;
    }
    const u32 channel = call(rt, ctx, 0x08AE69F4u, {0u, object});
    if (signed_of(channel) < 0) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08AE2668u, {object, channel});
    const u32 range = word(rt, object + 0x14u);
    const u32 field_18 = word(rt, object + 0x18u);
    const u32 sound_id = static_cast<u32>(s16_at(rt, object + 0x22u));
    const u32 low = range & 0xFFFFu;
    const u32 message = frame.at(0u);
    put(rt, message, 2u);
    put(rt, message + 8u, static_cast<u32>(signed_of(range) >> 16));
    put(rt, message + 0x24u, 0xFFFFFFFFu);
    put(rt, message + 0xCu, low);
    put(rt, message + 0x10u, field_18);
    put(rt, message + 0x1Cu, sound_id);
    put(rt, message + 0x20u, 0x1000u);
    put(rt, message + 4u, 0u);
    put(rt, message + 0x14u, 0u);
    put(rt, message + 0x18u, 0u);
    put(rt, message + 0x28u, 0u);
    put(rt, message + 0x2Cu, 0u);
    put(rt, message + 0x30u, 0u);
    call(rt, ctx, 0x08AE85E8u, {channel, message, low, field_18, sound_id});
    put(rt, object + 0x98u, channel);
    give(ctx, 1u);
}

// Passes four values to 0x08AD9CD4 and stores its result in *a2 (after writing 0x10 to *a1). They come from the record
// 0x08ADBE98 finds for object a0 (id at +0x12), else from the two halves of its word at +0x14.
void func_08AE29E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 size_out = argument(ctx, 1);
    const u32 result_out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, size_out, 0x10u);
    const s32 id = s16_at(rt, object + 0x12u);
    u32 record = 0u;
    if (id >= 0) record = call(rt, ctx, 0x08ADBE98u, {static_cast<u32>(id), word(rt, object + 0x14u), 0u});
    u32 result;
    if (record != 0u) {
        const u32 fourth = word(rt, record + 0x14u);
        const u32 first = static_cast<u32>(s8_at(rt, record + 8u));
        const u32 second = static_cast<u32>(s8_at(rt, record + 9u));
        const u32 third = word(rt, record + 0x10u);
        result = call(rt, ctx, 0x08AD9CD4u, {first, second, third, fourth});
    } else {
        const u32 packed = word(rt, object + 0x14u);
        result = call(rt, ctx, 0x08AD9CD4u, {static_cast<u32>(signed_of(packed) >> 16), packed & 0xFFFFu, 0u, 0u});
    }
    put(rt, result_out, result);
}

// Initializes the manager at 0x08D40930 from the configuration a0: reads two counts, allocates both pools and sets up
// their free lists (0x08AD8C18). Returns 1, or 0 after freeing what it had when an allocation fails.
void func_08AE2D38(Runtime &rt, AllegrexContext &ctx) {
    const u32 config = argument(ctx, 0);
    const u32 manager = 0x08D40930u;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::memset, {manager, 0u, 0x48u});
    call(rt, ctx, 0x08AD8960u, {config, 0x08C91484u, manager + 0x28u, 0x20u});
    call(rt, ctx, 0x08AD8960u, {config, 0x08C91494u, manager + 0x40u, 0x20u});
    const u32 records = call(rt, ctx, 0x08AD84B4u, {word(rt, manager + 0x28u) * 36u, 1u});
    put(rt, manager + 0x24u, records);
    if (records != 0u) {
        const u32 record_count = word(rt, manager + 0x28u);
        put(rt, manager + 0x10u, 0u);
        put(rt, manager + 8u, manager + 4u);
        put(rt, manager + 0xCu, 0xFFFFFFFFu);
        put(rt, manager + 0x18u, manager + 0x14u);
        put(rt, manager + 0x1Cu, 0xFFFFFFFFu);
        put(rt, manager + 0x20u, 0u);
        put(rt, manager + 4u, manager + 4u);
        put(rt, manager + 0x14u, manager + 0x14u);
        call(rt, ctx, 0x08AD8C18u, {manager + 0x14u, records, record_count, 0x24u});
        const u32 voices = call(rt, ctx, 0x08AD84B4u, {word(rt, manager + 0x40u) * 0x8Cu, 1u});
        put(rt, manager + 0x3Cu, voices);
        if (voices != 0u) {
            const u32 voice_count = word(rt, manager + 0x40u);
            put(rt, manager + 0x34u, 0xFFFFFFFFu);
            put(rt, manager + 0x30u, manager + 0x2Cu);
            put(rt, manager + 0x38u, 0u);
            put(rt, manager + 0x2Cu, manager + 0x2Cu);
            call(rt, ctx, 0x08AD8C18u, {manager + 0x2Cu, voices, voice_count, 0x8Cu});
            put(rt, manager, 1u);
            give(ctx, 1u);
            return;
        }
    }
    const u32 voices = word(rt, manager + 0x3Cu);
    if (voices != 0u) call(rt, ctx, 0x08AD85C8u, {voices});
    const u32 allocated_records = word(rt, manager + 0x24u);
    if (allocated_records != 0u) call(rt, ctx, 0x08AD85C8u, {allocated_records});
    give(ctx, 0u);
}

// Walks the voices of a0 (list at +0x18); each one whose owner (+8) matches a1's (+4) gets the message {8, a1's value at +8}
// and is marked at +0x55.
void func_08AE39C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 head = word(rt, object + 0x18u);
    const u32 value = word(rt, request + 8u);
    u32 voice = live_node_111(rt, ctx, head);
    const u32 owner = word(rt, request + 4u);
    while (voice != 0u) {
        if (word(rt, voice + 8u) == owner) {
            put(rt, frame.at(0u), 8u);
            put(rt, frame.at(4u), value);
            call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, voice + 0x1Au)), frame.at(0u)});
            put8(rt, voice + 0x55u, 1u);
        }
        voice = live_node_111(rt, ctx, word(rt, voice + 4u));
    }
}

// Marks (+0x55) every voice whose group header or own fields match object a0's id and the keys a1, a2. Mode a3: 0 and 1
// first send the voice message 11 or 8; any other mode only marks it.
void func_08AE430C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first_key = argument(ctx, 1);
    const u32 second_key = argument(ctx, 2);
    const s32 mode = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x80u);
    const u32 head = word(rt, 0x08D40938u);
    const u32 info = word(rt, object + 0x24u);
    u32 group = live_node_111(rt, ctx, head);
    const s32 id = s16_at(rt, info);
    while (group != 0u) {
        const u32 header = word(rt, group + 0x10u);
        const bool group_matches = header != 0u && s16_at(rt, header + 0x12u) == id && word(rt, header + 0x14u) == first_key &&
                                   word(rt, header + 0x18u) == second_key;
        u32 voice = live_node_111(rt, ctx, word(rt, group + 0x18u));
        while (voice != 0u) {
            if (group_matches || (s16_at(rt, voice + 0x18u) == id && static_cast<u32>(s16_at(rt, voice + 0x1Eu)) == first_key &&
                                  static_cast<u32>(s16_at(rt, voice + 0x20u)) == second_key)) {
                if (mode == 1 || mode == 0) {
                    put(rt, frame.at(0u), mode == 1 ? 8u : 0xBu);
                    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, voice + 0x1Au)), frame.at(0u)});
                }
                put8(rt, voice + 0x55u, 1u);
            }
            voice = live_node_111(rt, ctx, word(rt, voice + 4u));
        }
        group = live_node_111(rt, ctx, word(rt, group + 4u));
    }
}

// Sends the message a1 (through 0x08AE85E8) to every voice of each group whose header has the same id (+0x12) as the
// header of object a0.
void func_08AE4568(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 message = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, 0x08D40938u);
    const u32 parent = word(rt, object + 0x10u);
    u32 group = live_node_111(rt, ctx, head);
    const u32 header = word(rt, parent + 0x10u);
    const s32 id = s16_at(rt, header + 0x12u);
    while (group != 0u) {
        if (s16_at(rt, word(rt, group + 0x10u) + 0x12u) == id) {
            u32 voice = live_node_111(rt, ctx, word(rt, group + 0x18u));
            while (voice != 0u) {
                call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, voice + 0x1Au)), message});
                voice = live_node_111(rt, ctx, word(rt, voice + 4u));
            }
        }
        group = live_node_111(rt, ctx, word(rt, group + 4u));
    }
}

// Builds the message {0xC, a1, table[a2], index or table[a3], scaled time of t0, t1} and sends it to all voices of the
// group (t2 != 0) or to voice a0 alone. Modes a2 whose table entry is negative do nothing.
void func_08AE4688(Runtime &rt, AllegrexContext &ctx) {
    const u32 voice = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    const u32 time = argument(ctx, 4);
    const u32 field_14 = argument(ctx, 5);
    const u32 to_group = argument(ctx, 6);
    GuestFrame frame(ctx, 0x50u);
    const u32 table = 0x08CDFCC4u;
    const s32 selected = s32_at(rt, table + mode * 4u);
    if (selected < 0) {
        give(ctx, mode == 0x18u ? 1u : 0u);
        return;
    }
    const float weight = float_at(rt, 0x08CB612Cu);
    u32 other = index;
    if (mode == 0x10u || mode == 0x18u || mode == 0x20u || mode == 0x28u) other = word(rt, table + index * 4u);
    const u32 message = frame.at(0u);
    put(rt, message, 0xCu);
    put(rt, message + 4u, value);
    put(rt, message + 8u, static_cast<u32>(selected));
    put(rt, message + 0xCu, other);
    const u32 scaled = call(rt, ctx, 0x08AE4120u, {voice, time}, {weight});
    put(rt, message + 0x10u, scaled);
    put(rt, message + 0x14u, field_14);
    if (to_group != 0u) {
        call(rt, ctx, 0x08AE4568u, {voice, message});
    } else {
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, voice + 0x1Au)), message});
    }
}

} // namespace st_08AE1280
} // namespace gt::game

GT_DECOMP(0x08AE1280u, gt::game::st_08AE1280::func_08AE1280, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1554u, gt::game::st_08AE1280::func_08AE1554, gt::ReturnKind::Word);
GT_DECOMP(0x08AE16ECu, gt::game::st_08AE1280::func_08AE16EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1D6Cu, gt::game::st_08AE1280::func_08AE1D6C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE22E8u, gt::game::st_08AE1280::func_08AE22E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2714u, gt::game::st_08AE1280::func_08AE2714, gt::ReturnKind::Word);
GT_DECOMP(0x08AE29E4u, gt::game::st_08AE1280::func_08AE29E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE2D38u, gt::game::st_08AE1280::func_08AE2D38, gt::ReturnKind::Word);
GT_DECOMP(0x08AE39C4u, gt::game::st_08AE1280::func_08AE39C4, gt::ReturnKind::Word);
GT_DECOMP(0x08AE430Cu, gt::game::st_08AE1280::func_08AE430C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4568u, gt::game::st_08AE1280::func_08AE4568, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4688u, gt::game::st_08AE1280::func_08AE4688, gt::ReturnKind::Word);
