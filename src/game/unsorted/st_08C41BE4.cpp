// Structured rewrites of functions from 08C41BE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C41BE4 {

using namespace gt::game::structured;

namespace {

// The text of the 0x10-byte element at `dest` becomes a copy of the one at `source` ({bytes +0, length +4}); whatever `dest`
// held is not freed. Returns the length.
static u32 assign_text_447(Runtime &rt, AllegrexContext &ctx, u32 dest, u32 source) {
    const u32 length = word(rt, source + 4u);
    put(rt, dest, 0u);
    put(rt, dest + 4u, length);
    if (signed_of(length) > 0) {
        put(rt, dest, call(rt, ctx, 0x08B6461Cu, {length}));
        for (s32 i = 0; i < s32_at(rt, dest + 4u); ++i) put8(rt, word(rt, dest) + i, u8_at(rt, word(rt, source) + i));
    }
    return length;
}
// The two flag bytes (+8, +9) and the word (+0xC) of such an element.
static void copy_fields_447(Runtime &rt, u32 dest, u32 source) {
    const u32 value = word(rt, source + 0xCu);
    const u32 first_flag = u8_at(rt, source + 8u), second_flag = u8_at(rt, source + 9u);
    put(rt, dest + 0xCu, value);
    put8(rt, dest + 8u, first_flag);
    put8(rt, dest + 9u, second_flag);
}
// Drops the counted string whose characters are at `text` (its header is 0xC before them), unless it is the shared empty one.
static void release_text_447(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    give(ctx, text);
    const u32 header = text - 0xCu;
    if (header == 0x08D77498u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {header, scratch});
}

} // namespace

// Forwards to 0x08C46DA4 with the second argument sign-extended from 16 bits and the arguments from the fourth on also
// stored in the frame.
void func_08C46DAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = static_cast<u32>(static_cast<s32>(static_cast<s16>(argument(ctx, 1))));
    const u32 third = argument(ctx, 2), fourth = argument(ctx, 3), fifth = argument(ctx, 4), sixth = argument(ctx, 5);
    const u32 seventh = argument(ctx, 6), eighth = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x1Cu), fourth);
    put(rt, frame.at(0x20u), fifth);
    put(rt, frame.at(0x24u), sixth);
    put(rt, frame.at(0x28u), seventh);
    put(rt, frame.at(0x2Cu), eighth);
    call(rt, ctx, 0x08C46DA4u, {first, second, third, fourth, fifth, sixth, seventh, eighth});
}

} // namespace st_08C41BE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C41BE4;

// Runs 0x08C4130C(object), then for each of the `count` words of *array calls 0x08C412A4(object, slot) and
// 0x08AF98C0(word, object). Does nothing more when *array is null.
GT_FUNCTION(0x08C41BE4u, func_08C41BE4, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 object = a0, array = a1, count = a2;
    Frame frame(game, 0x20u);
    func_08C4130C(game, object, a1);
    if (word(game, array) == 0u) return;
    for (u32 i = 0u; i != count; ++i) {
        func_08C412A4(game, object, word(game, array) + 4u * i);
        const u32 element = word(game, word(game, array) + 4u * i);
        func_08AF98C0(game, element, object);
    }
}

// Returns the static object at 0x08D7728C, building it (and registering it with 0x08B64494) the first time its guard allows.
GT_FUNCTION(0x08C44884u, func_08C44884, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 guard = 0x08D74FC0u;
    const u32 object = 0x08D7728Cu;
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, object + 8u, 0x08CD7988u);
        put(game, object + 4u, 0x08D77298u);
        put(game, object, 0u);
        func_08B64494(game, guard);
    }
    return object;
}

// Erases the 16-bit item at `at` from the array whose end pointer is array+4, moving the items after it down. Returns `at`.
GT_FUNCTION(0x08C46DDCu, func_08C46DDC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 array = a0, at = a1;
    Frame frame(game, 0x10u);
    const u32 next = at + 2u;
    u32 end = word(game, array + 4u);
    if (next != end) {
        gt_libc_memmove(game, at, next, end - next);
        end = word(game, array + 4u);
    }
    put(game, array + 4u, end - 2u);
}

// Sorts the 16-bit values [first, last) with the two-word comparator: 0x08C49038 sorts up to the first 16, then
// 0x08C48FC4 inserts each of the others.
GT_FUNCTION(0x08C49140u, func_08C49140, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 first = a0, last = a1, comparator = a2;
    Frame frame(game, 0x20u);
    const bool small = (signed_of(last - first) >> 1) < 0x11;
    const u32 second_word = word(game, comparator + 4u);
    const u32 first_word = word(game, comparator);
    put(game, frame.at(0xCu), second_word);
    put(game, frame.at(8u), first_word);
    if (small) {
        func_08C49038(game, first, last, frame.at(8u));
        return;
    }
    u32 cursor = first + 0x20u;
    func_08C49038(game, first, cursor, frame.at(8u));
    const u32 reloaded = word(game, frame.at(0xCu));
    put(game, frame.at(0u), first_word);
    put(game, frame.at(4u), reloaded);
    while (cursor != last) {
        const u32 at = cursor;
        cursor += 2u;
        func_08C48FC4(game, at, static_cast<u32>(s16_at(game, at)), frame.at(0u));
    }
}

// Fills `count` consecutive 0x18-byte records starting at `dest` with a copy of the one at `source`; a null slot is skipped.
GT_FUNCTION(0x08C4AEACu, func_08C4AEAC, Void, (Game &game, u32 slot, u32 a1, u32 a2)) {
    const u32 count = a1, source = a2;
    for (u32 done = 0u; done != count; ++done, slot += 0x18u) {
        if (slot == 0u) continue;
        u32 words[6];
        for (u32 i = 0u; i < 6u; ++i) words[i] = word(game, source + 4u * i);
        for (u32 i = 0u; i < 6u; ++i) put(game, slot + 4u * i, words[i]);
    }
}

// Erases [dest, source) from the array of 16-bit pairs whose end pointer is array+4: copies the pairs from `source` down to
// `dest`, calls 0x08C4B164 on what is left over and moves the end back. Returns `dest`.
GT_FUNCTION(0x08C4B174u, func_08C4B174, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 array = a0, dest = a1, source = a2;
    Frame frame(game, 0x20u);
    const s32 pairs = signed_of(word(game, array + 4u) - source) >> 2;
    u32 out = dest;
    u32 in = source;
    for (s32 i = 0; i < pairs; ++i, in += 4u, out += 4u) {
        const u32 low = u16_at(game, in), high = u16_at(game, in + 2u);
        put16(game, out, low);
        put16(game, out + 2u, high);
    }
    func_08C4B164(game, out, word(game, array + 4u));
    const u32 end = word(game, array + 4u);
    put(game, array + 4u, end - ((source - dest) & ~3u));
}

// Destroys the tree from `node` on: for each node along +8, the subtree at +0xC is destroyed, the strings at +0x14 and +0x10
// are released and the node goes to 0x08B64654.
GT_FUNCTION(0x08C4E874u, func_08C4E874, Void, (Game &game, u32 allocator, u32 node)) {
    Frame frame(game, 0x30u);
    while (node != 0u) {
        func_08C4E874(game, allocator, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        release_text_447(game.rt, game.ctx, word(game, node + 0x14u), frame.at(1u));
        release_text_447(game.rt, game.ctx, word(game, node + 0x10u), frame.at(0u));
        func_08B64654(game, node);
        node = next;
    }
}

// Destructor of the object (vtable 0x08CD93D8): 0x08C4F124 clears its contents (+8, +0xC), the block at +8 is freed, the
// vtable becomes the base's (0x08CD9428) and the object goes to 0x08B64654.
GT_FUNCTION(0x08C4F1B4u, func_08C4F1B4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, object + 8u);
    const u32 field_0c = word(game, object + 0xCu);
    put(game, object, 0x08CD93D8u);
    func_08C4F124(game, block, field_0c);
    const u32 left = word(game, object + 8u);
    if (left != 0u) gt_libc_free(game, left);
    put(game, object, 0x08CD9428u);
    func_08B64654(game, object);
}

// Inserts a copy of `source` before `position` in the vector (begin, end, capacity) of 0x10-byte elements
// {text bytes +0, length +4, flags +8 / +9, word +0xC}; a full vector moves to a block of twice the elements.
GT_FUNCTION(0x08C5086Cu, func_08C5086C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 vector = a0, position = a1, source = a2;
    Frame frame(game, 0x40u);
    u32 end = word(game, vector + 4u);
    if (end == word(game, vector + 8u)) {
        const u32 elements = static_cast<u32>(signed_of(end - word(game, vector)) >> 4);
        if (elements == 0x0FFFFFFFu) func_08B5ADDC(game, 0x08CB5550u);
        u32 size = 0x10u;
        if (elements != 0u) {
            const u32 doubled = elements * 2u;
            size = doubled < elements ? 0xFFFFFFF0u : doubled * 0x10u;
        }
        const u32 block = static_cast<u32>(gt_libc_malloc(game, size));
        const u32 inserted = func_08C50794(game, word(game, vector), position, block);
        if (inserted != 0u) {
            put(game, inserted + 4u, 0u);
            assign_text_447(game.rt, game.ctx, inserted, source);
            copy_fields_447(game, inserted, source);
        }
        const u32 new_end =
            func_08C50794(game, position, word(game, vector + 4u), inserted + 0x10u);
        func_08C50744(game, word(game, vector), word(game, vector + 4u));
        const u32 old_block = word(game, vector);
        if (old_block != 0u) gt_libc_free(game, old_block);
        put(game, vector + 8u, block + size);
        put(game, vector + 4u, new_end);
        put(game, vector, block);
        return;
    }

    // Room left: the last element is duplicated past the end.
    if (end != 0u) {
        const u32 last = end - 0x10u;
        put(game, end + 4u, 0u);
        assign_text_447(game.rt, game.ctx, end, last);
        copy_fields_447(game, end, last);
        end = word(game, vector + 4u);
    }
    end += 0x10u;
    put(game, vector + 4u, end);

    // `source` may be one of the elements about to move, so it is copied aside first.
    const u32 copy = frame.at(4u);
    if (signed_of(assign_text_447(game.rt, game.ctx, copy, source)) > 0) end = word(game, vector + 4u);
    const u32 first_flag = u8_at(game, source + 8u);
    const u32 value = word(game, source + 0xCu);
    const u32 second_flag = u8_at(game, source + 9u);
    const s32 moves = signed_of(end - 0x20u - position) >> 4;
    put8(game, copy + 8u, first_flag);
    put8(game, copy + 9u, second_flag);
    put(game, copy + 0xCu, value);

    if (moves > 0) {
        u32 target = end - 0x20u;
        for (s32 done = 0; done != moves; ++done, target -= 0x10u) {
            const u32 from = target - 0x10u;
            const u32 old_text = word(game, target);
            if (old_text != 0u) func_08B61FC0(game, old_text);
            assign_text_447(game.rt, game.ctx, target, from);
            copy_fields_447(game, target, from);
        }
    }

    if (position != copy) {
        const u32 old_text = word(game, position);
        if (old_text != 0u) func_08B61FC0(game, old_text);
        assign_text_447(game.rt, game.ctx, position, copy);
    }
    const u32 copy_first_flag = u8_at(game, copy + 8u);
    const u32 copy_value = word(game, copy + 0xCu);
    const u32 copy_text = word(game, copy);
    put8(game, position + 8u, copy_first_flag);
    const u32 copy_second_flag = u8_at(game, copy + 9u);
    put(game, position + 0xCu, copy_value);
    put8(game, position + 9u, copy_second_flag);
    if (copy_text != 0u) func_08B61FC0(game, copy_text);
}

// Destructor, the same as 0x08C4F1B4: clears the contents, frees the block at +8, sets the base vtable and hands the object
// to 0x08B64654.
GT_FUNCTION(0x08C50E40u, func_08C50E40, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, object + 8u);
    const u32 field_0c = word(game, object + 0xCu);
    put(game, object, 0x08CD93D8u);
    func_08C4F124(game, block, field_0c);
    const u32 left = word(game, object + 8u);
    if (left != 0u) gt_libc_free(game, left);
    put(game, object, 0x08CD9428u);
    func_08B64654(game, object);
}

} // namespace gt::game

GT_DECOMP(0x08C46DACu, gt::game::st_08C41BE4::func_08C46DAC, gt::ReturnKind::Word);
