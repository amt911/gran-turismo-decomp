// Structured rewrites of functions from 08AE1280 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08AE1280
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE1280;

// Advances a position from `start` over `length` units, reporting through 0x08AE0CD8 every table entry (0xC bytes, time at +4) passed.
// Arguments: listener, loop start, loop end (negative: none), table, count, start, length, flags pointer (bit 8 set on wrap). Returns the position.
GT_FUNCTION(0x08AE1D6Cu, func_08AE1D6C, Word,
            (Game &game, u32 listener, u32 loop_start, u32 loop_end, u32 table, s32 count, u32 position, s32 length, u32 flags)) {
    Frame frame(game, 0x50u);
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
                const s32 time = s32_at(game, table + 4u + static_cast<u32>(index) * 0xCu);
                if (time >= signed_of(position) && time < signed_of(span_end)) {
                    func_08AE0CD8(game, listener, static_cast<u32>(index));
                }
            }
        }
        position = span_end;
        if (loops && signed_of(span_end) >= signed_of(loop_end)) {
            position = loop_start;
            if (flags != 0u) put(game, flags, word(game, flags) | 0x100u);
        }
        done += span;
    }
    return position;
}

// Starts the sound of object a0: gets a channel (0x08AE69F4), sends it a start message built from the object's fields and
// keeps the channel at +0x98 (-1 when none). Returns 1 on success, else 0; an object without a sound id is reported.
GT_FUNCTION(0x08AE2714u, func_08AE2714, Word, (Game &game, u32 object, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x50u);
    const s32 sound = s16_at(game, object + 0x22u);
    put(game, object + 0x98u, 0xFFFFFFFFu);
    if (sound < 0) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91428u, 0x73u, 0x08C91438u, word(game, object + 8u));
        }
        return 0u;
    }
    const u32 channel = func_08AE69F4(game, 0u, object);
    if (signed_of(channel) < 0) {
        return 0u;
    }
    func_08AE2668(game);
    const u32 range = word(game, object + 0x14u);
    const u32 field_18 = word(game, object + 0x18u);
    const u32 sound_id = static_cast<u32>(s16_at(game, object + 0x22u));
    const u32 low = range & 0xFFFFu;
    const u32 message = frame.at(0u);
    put(game, message, 2u);
    put(game, message + 8u, static_cast<u32>(signed_of(range) >> 16));
    put(game, message + 0x24u, 0xFFFFFFFFu);
    put(game, message + 0xCu, low);
    put(game, message + 0x10u, field_18);
    put(game, message + 0x1Cu, sound_id);
    put(game, message + 0x20u, 0x1000u);
    put(game, message + 4u, 0u);
    put(game, message + 0x14u, 0u);
    put(game, message + 0x18u, 0u);
    put(game, message + 0x28u, 0u);
    put(game, message + 0x2Cu, 0u);
    put(game, message + 0x30u, 0u);
    func_08AE85E8(game, channel, message);
    put(game, object + 0x98u, channel);
    return 1u;
}

// Passes four values to 0x08AD9CD4 and stores its result in *a2 (after writing 0x10 to *a1). They come from the record
// 0x08ADBE98 finds for object a0 (id at +0x12), else from the two halves of its word at +0x14.
GT_FUNCTION(0x08AE29E4u, func_08AE29E4, Word, (Game &game, u32 object, u32 size_out, u32 result_out, u32, u32, u32, u32, u32)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    put(game, size_out, 0x10u);
    const s32 id = s16_at(game, object + 0x12u);
    u32 record = 0u;
    if (id >= 0) record = func_08ADBE98(game, static_cast<u32>(id), word(game, object + 0x14u), 0u);
    u32 result;
    if (record != 0u) {
        const u32 fourth = word(game, record + 0x14u);
        const u32 first = static_cast<u32>(s8_at(game, record + 8u));
        const u32 second = static_cast<u32>(s8_at(game, record + 9u));
        const u32 third = word(game, record + 0x10u);
        result = (returned = func_08AD9CD4(game, first, second, third, fourth));
    } else {
        const u32 packed = word(game, object + 0x14u);
        result = (returned = func_08AD9CD4(game, static_cast<u32>(signed_of(packed) >> 16), packed & 0xFFFFu, 0u, 0u));
    }
    put(game, result_out, result);
    return returned;
}

// Initializes the manager at 0x08D40930 from the configuration a0: reads two counts, allocates both pools and sets up
// their free lists (0x08AD8C18). Returns 1, or 0 after freeing what it had when an allocation fails.
GT_FUNCTION(0x08AE2D38u, func_08AE2D38, Word, (Game &game, u32 config)) {
    const u32 manager = 0x08D40930u;
    Frame frame(game, 0x20u);
    gt_libc_memset(game, manager, 0u, 0x48u);
    func_08AD8960(game, config, 0x08C91484u, manager + 0x28u, 0x20u);
    func_08AD8960(game, config, 0x08C91494u, manager + 0x40u, 0x20u);
    const u32 records = func_08AD84B4(game, word(game, manager + 0x28u) * 36u, 1u);
    put(game, manager + 0x24u, records);
    if (records != 0u) {
        const u32 record_count = word(game, manager + 0x28u);
        put(game, manager + 0x10u, 0u);
        put(game, manager + 8u, manager + 4u);
        put(game, manager + 0xCu, 0xFFFFFFFFu);
        put(game, manager + 0x18u, manager + 0x14u);
        put(game, manager + 0x1Cu, 0xFFFFFFFFu);
        put(game, manager + 0x20u, 0u);
        put(game, manager + 4u, manager + 4u);
        put(game, manager + 0x14u, manager + 0x14u);
        func_08AD8C18(game, manager + 0x14u, records, record_count, 0x24u);
        const u32 voices = func_08AD84B4(game, word(game, manager + 0x40u) * 0x8Cu, 1u);
        put(game, manager + 0x3Cu, voices);
        if (voices != 0u) {
            const u32 voice_count = word(game, manager + 0x40u);
            put(game, manager + 0x34u, 0xFFFFFFFFu);
            put(game, manager + 0x30u, manager + 0x2Cu);
            put(game, manager + 0x38u, 0u);
            put(game, manager + 0x2Cu, manager + 0x2Cu);
            func_08AD8C18(game, manager + 0x2Cu, voices, voice_count, 0x8Cu);
            put(game, manager, 1u);
            return 1u;
        }
    }
    const u32 voices = word(game, manager + 0x3Cu);
    if (voices != 0u) func_08AD85C8(game, voices);
    const u32 allocated_records = word(game, manager + 0x24u);
    if (allocated_records != 0u) func_08AD85C8(game, allocated_records);
    return 0u;
}

// Marks (+0x55) every voice whose group header or own fields match object a0's id and the keys a1, a2. Mode a3: 0 and 1
// first send the voice message 11 or 8; any other mode only marks it.
GT_FUNCTION(0x08AE430Cu, func_08AE430C, Void, (Game &game, u32 object, u32 first_key, u32 second_key, s32 mode)) {
    Frame frame(game, 0x80u);
    const u32 head = word(game, 0x08D40938u);
    const u32 info = word(game, object + 0x24u);
    u32 group = live_node_111(game.rt, game.ctx, head);
    const s32 id = s16_at(game, info);
    while (group != 0u) {
        const u32 header = word(game, group + 0x10u);
        const bool group_matches = header != 0u && s16_at(game, header + 0x12u) == id && word(game, header + 0x14u) == first_key &&
                                   word(game, header + 0x18u) == second_key;
        u32 voice = live_node_111(game.rt, game.ctx, word(game, group + 0x18u));
        while (voice != 0u) {
            if (group_matches || (s16_at(game, voice + 0x18u) == id && static_cast<u32>(s16_at(game, voice + 0x1Eu)) == first_key &&
                                  static_cast<u32>(s16_at(game, voice + 0x20u)) == second_key)) {
                if (mode == 1 || mode == 0) {
                    put(game, frame.at(0u), mode == 1 ? 8u : 0xBu);
                    func_08AE85E8(game, static_cast<u32>(s16_at(game, voice + 0x1Au)), frame.at(0u));
                }
                put8(game, voice + 0x55u, 1u);
            }
            voice = live_node_111(game.rt, game.ctx, word(game, voice + 4u));
        }
        group = live_node_111(game.rt, game.ctx, word(game, group + 4u));
    }
}

// Sends the message a1 (through 0x08AE85E8) to every voice of each group whose header has the same id (+0x12) as the
// header of object a0.
GT_FUNCTION(0x08AE4568u, func_08AE4568, Void, (Game &game, u32 object, u32 message)) {
    Frame frame(game, 0x20u);
    const u32 head = word(game, 0x08D40938u);
    const u32 parent = word(game, object + 0x10u);
    u32 group = live_node_111(game.rt, game.ctx, head);
    const u32 header = word(game, parent + 0x10u);
    const s32 id = s16_at(game, header + 0x12u);
    while (group != 0u) {
        if (s16_at(game, word(game, group + 0x10u) + 0x12u) == id) {
            u32 voice = live_node_111(game.rt, game.ctx, word(game, group + 0x18u));
            while (voice != 0u) {
                func_08AE85E8(game, static_cast<u32>(s16_at(game, voice + 0x1Au)), message);
                voice = live_node_111(game.rt, game.ctx, word(game, voice + 4u));
            }
        }
        group = live_node_111(game.rt, game.ctx, word(game, group + 4u));
    }
}

} // namespace gt::game

GT_DECOMP(0x08AE1280u, gt::game::st_08AE1280::func_08AE1280, gt::ReturnKind::Word);
GT_DECOMP(0x08AE1554u, gt::game::st_08AE1280::func_08AE1554, gt::ReturnKind::Word);
GT_DECOMP(0x08AE16ECu, gt::game::st_08AE1280::func_08AE16EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE22E8u, gt::game::st_08AE1280::func_08AE22E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AE39C4u, gt::game::st_08AE1280::func_08AE39C4, gt::ReturnKind::Word);
