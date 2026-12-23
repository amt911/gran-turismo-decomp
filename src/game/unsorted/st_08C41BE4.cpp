// Structured rewrites of functions from 08C41BE4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Runs 0x08C4130C(object), then for each of the `count` words of *array calls 0x08C412A4(object, slot) and
// 0x08AF98C0(word, object). Does nothing more when *array is null.
void func_08C41BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0), array = argument(ctx, 1), count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C4130Cu, {object});
    if (word(rt, array) == 0u) return;
    for (u32 i = 0u; i != count; ++i) {
        call(rt, ctx, 0x08C412A4u, {object, word(rt, array) + 4u * i});
        const u32 element = word(rt, word(rt, array) + 4u * i);
        call(rt, ctx, 0x08AF98C0u, {element, object});
    }
}

// Returns the static object at 0x08D7728C, building it (and registering it with 0x08B64494) the first time its guard allows.
void func_08C44884(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 guard = 0x08D74FC0u;
    const u32 object = 0x08D7728Cu;
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, object + 8u, 0x08CD7988u);
        put(rt, object + 4u, 0x08D77298u);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {guard, 0x08D77298u});
    }
    give(ctx, object);
}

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

// Erases the 16-bit item at `at` from the array whose end pointer is array+4, moving the items after it down. Returns `at`.
void func_08C46DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0), at = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 next = at + 2u;
    u32 end = word(rt, array + 4u);
    if (next != end) {
        call(rt, ctx, guest::memmove, {at, next, end - next});
        end = word(rt, array + 4u);
    }
    put(rt, array + 4u, end - 2u);
    give(ctx, at);
}

// Sorts the 16-bit values [first, last) with the two-word comparator: 0x08C49038 sorts up to the first 16, then
// 0x08C48FC4 inserts each of the others.
void func_08C49140(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1), comparator = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const bool small = (signed_of(last - first) >> 1) < 0x11;
    const u32 second_word = word(rt, comparator + 4u);
    const u32 first_word = word(rt, comparator);
    put(rt, frame.at(0xCu), second_word);
    put(rt, frame.at(8u), first_word);
    give(ctx, small ? 1u : 0u);
    if (small) {
        call(rt, ctx, 0x08C49038u, {first, last, frame.at(8u)});
        return;
    }
    u32 cursor = first + 0x20u;
    call(rt, ctx, 0x08C49038u, {first, cursor, frame.at(8u)});
    const u32 reloaded = word(rt, frame.at(0xCu));
    give(ctx, reloaded);
    put(rt, frame.at(0u), first_word);
    put(rt, frame.at(4u), reloaded);
    while (cursor != last) {
        const u32 at = cursor;
        cursor += 2u;
        call(rt, ctx, 0x08C48FC4u, {at, static_cast<u32>(s16_at(rt, at)), frame.at(0u)});
    }
}

// Fills `count` consecutive 0x18-byte records starting at `dest` with a copy of the one at `source`; a null slot is skipped.
void func_08C4AEAC(Runtime &rt, AllegrexContext &ctx) {
    u32 slot = argument(ctx, 0);
    const u32 count = argument(ctx, 1), source = argument(ctx, 2);
    for (u32 done = 0u; done != count; ++done, slot += 0x18u) {
        if (slot == 0u) continue;
        u32 words[6];
        for (u32 i = 0u; i < 6u; ++i) words[i] = word(rt, source + 4u * i);
        for (u32 i = 0u; i < 6u; ++i) put(rt, slot + 4u * i, words[i]);
        give(ctx, words[0]);
    }
}

// Erases [dest, source) from the array of 16-bit pairs whose end pointer is array+4: copies the pairs from `source` down to
// `dest`, calls 0x08C4B164 on what is left over and moves the end back. Returns `dest`.
void func_08C4B174(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0), dest = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 pairs = signed_of(word(rt, array + 4u) - source) >> 2;
    u32 out = dest;
    u32 in = source;
    for (s32 i = 0; i < pairs; ++i, in += 4u, out += 4u) {
        const u32 low = u16_at(rt, in), high = u16_at(rt, in + 2u);
        put16(rt, out, low);
        put16(rt, out + 2u, high);
    }
    call(rt, ctx, 0x08C4B164u, {out, word(rt, array + 4u), frame.at(0u)});
    const u32 end = word(rt, array + 4u);
    put(rt, array + 4u, end - ((source - dest) & ~3u));
    give(ctx, dest);
}

// Destroys the tree from `node` on: for each node along +8, the subtree at +0xC is destroyed, the strings at +0x14 and +0x10
// are released and the node goes to 0x08B64654.
void func_08C4E874(Runtime &rt, AllegrexContext &ctx) {
    const u32 allocator = argument(ctx, 0);
    u32 node = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    while (node != 0u) {
        call(rt, ctx, 0x08C4E874u, {allocator, word(rt, node + 0xCu)});
        const u32 next = word(rt, node + 8u);
        release_text_447(rt, ctx, word(rt, node + 0x14u), frame.at(1u));
        release_text_447(rt, ctx, word(rt, node + 0x10u), frame.at(0u));
        call(rt, ctx, 0x08B64654u, {node});
        node = next;
    }
}

// Finds the string `*key_ref` in the tree of the map (header at map+4, root at map+8; node string at +0x10, children at +8 and
// +0xC). Returns the node with that string or the last one not below it; the header when the key is below it or there is none.
void func_08C4E950(Runtime &rt, AllegrexContext &ctx) {
    const u32 map = argument(ctx, 0), key_ref = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = map + 4u;
    u32 found = header;
    u32 node = word(rt, map + 8u);
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 node_length = word(rt, word(rt, node + 0x10u) - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < node_length ? key_length : node_length;
            s32 order = signed_of(node_length - key_length);
            const u32 compared = call(rt, ctx, guest::memcmp, {word(rt, node + 0x10u), key, shorter});
            if (compared != 0u) order = signed_of(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                found = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    u32 result = header;
    if (found != header) {
        const u32 key = word(rt, key_ref);
        const u32 key_length = word(rt, key - 0xCu);
        const u32 node_length = word(rt, word(rt, found + 0x10u) - 0xCu);
        const u32 shorter = node_length < key_length ? node_length : key_length;
        s32 order = signed_of(key_length - node_length);
        const u32 compared = call(rt, ctx, guest::memcmp, {key, word(rt, found + 0x10u), shorter});
        if (compared != 0u) order = signed_of(compared);
        if (order >= 0) result = found;
    }
    give(ctx, result);
}

// Destructor of the object (vtable 0x08CD93D8): 0x08C4F124 clears its contents (+8, +0xC), the block at +8 is freed, the
// vtable becomes the base's (0x08CD9428) and the object goes to 0x08B64654.
void func_08C4F1B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = word(rt, object + 8u);
    const u32 field_0c = word(rt, object + 0xCu);
    put(rt, object, 0x08CD93D8u);
    call(rt, ctx, 0x08C4F124u, {block, field_0c, frame.at(0u)});
    const u32 left = word(rt, object + 8u);
    if (left != 0u) call(rt, ctx, guest::free, {left});
    put(rt, object, 0x08CD9428u);
    give(ctx, 0x08CD9428u);
    call(rt, ctx, 0x08B64654u, {object});
}

// Inserts a copy of `source` before `position` in the vector (begin, end, capacity) of 0x10-byte elements
// {text bytes +0, length +4, flags +8 / +9, word +0xC}; a full vector moves to a block of twice the elements.
void func_08C5086C(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        const u32 elements = static_cast<u32>(signed_of(end - word(rt, vector)) >> 4);
        if (elements == 0x0FFFFFFFu) call(rt, ctx, 0x08B5ADDCu, {0x08CB5550u});
        u32 size = 0x10u;
        if (elements != 0u) {
            const u32 doubled = elements * 2u;
            size = doubled < elements ? 0xFFFFFFF0u : doubled * 0x10u;
        }
        const u32 block = call(rt, ctx, guest::malloc, {size});
        const u32 inserted = call(rt, ctx, 0x08C50794u, {word(rt, vector), position, block, frame.at(2u)});
        if (inserted != 0u) {
            put(rt, inserted + 4u, 0u);
            assign_text_447(rt, ctx, inserted, source);
            copy_fields_447(rt, inserted, source);
        }
        const u32 new_end =
            call(rt, ctx, 0x08C50794u, {position, word(rt, vector + 4u), inserted + 0x10u, frame.at(1u)});
        call(rt, ctx, 0x08C50744u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
        const u32 old_block = word(rt, vector);
        if (old_block != 0u) call(rt, ctx, guest::free, {old_block});
        put(rt, vector + 8u, block + size);
        put(rt, vector + 4u, new_end);
        put(rt, vector, block);
        give(ctx, block + size);
        return;
    }

    // Room left: the last element is duplicated past the end.
    if (end != 0u) {
        const u32 last = end - 0x10u;
        put(rt, end + 4u, 0u);
        assign_text_447(rt, ctx, end, last);
        copy_fields_447(rt, end, last);
        end = word(rt, vector + 4u);
    }
    end += 0x10u;
    put(rt, vector + 4u, end);

    // `source` may be one of the elements about to move, so it is copied aside first.
    const u32 copy = frame.at(4u);
    if (signed_of(assign_text_447(rt, ctx, copy, source)) > 0) end = word(rt, vector + 4u);
    const u32 first_flag = u8_at(rt, source + 8u);
    const u32 value = word(rt, source + 0xCu);
    const u32 second_flag = u8_at(rt, source + 9u);
    const s32 moves = signed_of(end - 0x20u - position) >> 4;
    put8(rt, copy + 8u, first_flag);
    put8(rt, copy + 9u, second_flag);
    put(rt, copy + 0xCu, value);

    if (moves > 0) {
        u32 target = end - 0x20u;
        for (s32 done = 0; done != moves; ++done, target -= 0x10u) {
            const u32 from = target - 0x10u;
            const u32 old_text = word(rt, target);
            if (old_text != 0u) call(rt, ctx, 0x08B61FC0u, {old_text});
            assign_text_447(rt, ctx, target, from);
            copy_fields_447(rt, target, from);
        }
    }

    if (position != copy) {
        const u32 old_text = word(rt, position);
        if (old_text != 0u) call(rt, ctx, 0x08B61FC0u, {old_text});
        assign_text_447(rt, ctx, position, copy);
    }
    const u32 copy_first_flag = u8_at(rt, copy + 8u);
    const u32 copy_value = word(rt, copy + 0xCu);
    const u32 copy_text = word(rt, copy);
    put8(rt, position + 8u, copy_first_flag);
    const u32 copy_second_flag = u8_at(rt, copy + 9u);
    put(rt, position + 0xCu, copy_value);
    put8(rt, position + 9u, copy_second_flag);
    give(ctx, copy_second_flag);
    if (copy_text != 0u) call(rt, ctx, 0x08B61FC0u, {copy_text});
}

// Destructor, the same as 0x08C4F1B4: clears the contents, frees the block at +8, sets the base vtable and hands the object
// to 0x08B64654.
void func_08C50E40(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = word(rt, object + 8u);
    const u32 field_0c = word(rt, object + 0xCu);
    put(rt, object, 0x08CD93D8u);
    call(rt, ctx, 0x08C4F124u, {block, field_0c, frame.at(0u)});
    const u32 left = word(rt, object + 8u);
    if (left != 0u) call(rt, ctx, guest::free, {left});
    put(rt, object, 0x08CD9428u);
    give(ctx, 0x08CD9428u);
    call(rt, ctx, 0x08B64654u, {object});
}

} // namespace st_08C41BE4
} // namespace gt::game

GT_DECOMP(0x08C41BE4u, gt::game::st_08C41BE4::func_08C41BE4, gt::ReturnKind::Word);
GT_DECOMP(0x08C44884u, gt::game::st_08C41BE4::func_08C44884, gt::ReturnKind::Word);
GT_DECOMP(0x08C46DACu, gt::game::st_08C41BE4::func_08C46DAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C46DDCu, gt::game::st_08C41BE4::func_08C46DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C49140u, gt::game::st_08C41BE4::func_08C49140, gt::ReturnKind::Word);
GT_DECOMP(0x08C4AEACu, gt::game::st_08C41BE4::func_08C4AEAC, gt::ReturnKind::Word);
GT_DECOMP(0x08C4B174u, gt::game::st_08C41BE4::func_08C4B174, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E874u, gt::game::st_08C41BE4::func_08C4E874, gt::ReturnKind::Word);
GT_DECOMP(0x08C4E950u, gt::game::st_08C41BE4::func_08C4E950, gt::ReturnKind::Word);
GT_DECOMP(0x08C4F1B4u, gt::game::st_08C41BE4::func_08C4F1B4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5086Cu, gt::game::st_08C41BE4::func_08C5086C, gt::ReturnKind::Word);
GT_DECOMP(0x08C50E40u, gt::game::st_08C41BE4::func_08C50E40, gt::ReturnKind::Word);
