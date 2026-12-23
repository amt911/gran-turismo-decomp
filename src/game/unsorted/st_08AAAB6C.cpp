// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `data`; the shared empty string is left alone.
static void release_string_104(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

// Looks `key` (argument 1) up in the map at self+8, inserting a new node when the key is not there, then hands the word at
// +4 of the node's value and the object at self+4 to 0x08A71B00.
void func_08AAAB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 holder = word(rt, self + 4u);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08CB30B0u});
    const u32 name = frame.at(4u);
    const u32 map = self + 8u;
    call(rt, ctx, 0x08B85EB8u, {name, key, frame.at(2u)});
    const u32 found = call(rt, ctx, 0x08C31D6Cu, {map, name});

    bool insert = self + 0xCu == found;
    if (!insert) {
        const u32 name_data = word(rt, name);
        const u32 name_length = word(rt, name_data - 0xCu);
        const u32 node_length = word(rt, word(rt, found + 0x10u) - 0xCu);
        const u32 shorter = node_length < name_length ? node_length : name_length;
        u32 difference = name_length - node_length;
        const u32 order = call(rt, ctx, guest::memcmp, {name_data, word(rt, found + 0x10u), shorter});
        if (order != 0u) difference = order;
        insert = signed_of(difference) < 0;
    }

    u32 node = found;
    if (insert) {
        const u32 entry = frame.at(0x10u);
        call(rt, ctx, 0x08B88F44u, {entry, name});
        put(rt, entry + 4u, 0u);
        node = call(rt, ctx, 0x08C335FCu, {map, found, entry});
        release_string_104(rt, ctx, word(rt, entry), frame.at(1u));
    }

    const u32 value = word(rt, node + 0x14u);
    give(ctx, value);
    call(rt, ctx, 0x08A71B00u, {holder, word(rt, value + 4u)});
    release_string_104(rt, ctx, word(rt, name), frame.at(0u));
}

// Destructor: releases the string at +0x18, the member at +0x10 and the weak reference at +0xC, then the base and the
// 0x24-byte storage of the object.
void func_08AAE7D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = word(rt, self + 0x18u);
    put(rt, self, 0x08CD55E8u);
    release_string_104(rt, ctx, text, frame.at(0u));
    call(rt, ctx, 0x08A69D68u, {self + 0x10u});
    const u32 weak = word(rt, self + 0xCu);
    give(ctx, weak);
    if (weak != 0u) call(rt, ctx, guest::object_release_weak, {weak});
    call(rt, ctx, 0x08A5BB5Cu, {self});
    call(rt, ctx, 0x08A5BC54u, {self, 0x24u, 4u});
}

// Destructor: destroys the elements of the vector at +0x3C and frees its storage, then tears down the member at +0x24 and
// the base of the object.
void func_08AAEA28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 elements = self + 0x3Cu;
    put(rt, self, 0x08CD5618u);
    call(rt, ctx, 0x08C2ADCCu, {word(rt, elements), word(rt, elements + 4u), frame.at(0u)});
    const u32 begin = word(rt, elements);
    const u32 bytes = (word(rt, elements + 8u) - begin) & ~3u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    const u32 member = self + 0x24u;
    call(rt, ctx, 0x08C2AE10u, {member, word(rt, member + 8u)});
    call(rt, ctx, 0x08AAE904u, {self});
}

// Sets up the object: passes a formatted text to its virtual +0x108, replaces the weak reference at +0x38, and registers
// two pairs of callbacks and three handlers on it.
void func_08AAF9C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3A60u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_104(rt, ctx, word(rt, text), frame.at(0u));

    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});

    // Each registration takes two {word, word} pairs copied to the frame, and their second words again in t0 and t1.
    u32 first_second = word(rt, 0x08C8FFF8u);
    u32 other_second = word(rt, 0x08C8FFF0u);
    u32 first_first = word(rt, 0x08C8FFF4u);
    u32 other_first = word(rt, 0x08C8FFECu);
    put(rt, object + 0x38u, handle);
    put(rt, frame.at(0x20u), first_first);
    put(rt, frame.at(0x24u), first_second);
    put(rt, frame.at(0x18u), other_first);
    put(rt, frame.at(0x1Cu), other_second);
    call(rt, ctx, 0x08C36F84u, {object, 0x08CB3A68u, frame.at(0x20u), frame.at(0x18u), first_second, other_second});

    first_second = word(rt, 0x08C8FFE8u);
    other_second = word(rt, 0x08C8FFE0u);
    first_first = word(rt, 0x08C8FFE4u);
    other_first = word(rt, 0x08C8FFDCu);
    put(rt, frame.at(0x10u), first_first);
    put(rt, frame.at(0x14u), first_second);
    put(rt, frame.at(8u), other_first);
    put(rt, frame.at(0xCu), other_second);
    call(rt, ctx, 0x08C36E08u, {object, 0x08CB3A70u, frame.at(0x10u), frame.at(8u), first_second, other_second});

    call(rt, ctx, 0x08C261D8u, {object, 0x08CF6FC0u, 0x08AAF4F4u});
    call(rt, ctx, 0x08C261D8u, {object, 0x08CF6F9Cu, 0x08AAF4FCu});
    call(rt, ctx, 0x08C261D8u, {object, 0x08CF6FC4u, 0x08AAF504u});
}

// Makes a 0x18-byte object from the low half of argument 1 and stores it through 0x08A76AB4 into argument 0.
void func_08AB022C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08AAFBF8u, {object, value});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {destination, frame.at(0u)});
}

// Makes a 0x18-byte object from the low byte of argument 1 and stores it through 0x08A76AB4 into argument 0.
void func_08AB19B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08AB137Cu, {object, value});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {destination, frame.at(0u)});
}

// Sets up the object: passes a formatted text to its virtual +0x108, replaces the weak reference at +0x38, registers its
// handlers and then every entry of a constant table of 0xC-byte entries, up to the terminating name.
void func_08AB27D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x160u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB3B58u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_104(rt, ctx, word(rt, text), frame.at(0u));

    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, guest::object_release_weak, {old});
    put(rt, object + 0x38u, handle);

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08AB1B70u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08AB186Cu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB3B60u, 0x08AB1490u, 0x08AB1490u});

    const u32 table = frame.at(8u);
    for (u32 offset = 0u; offset < 0x138u; offset += 4u) put(rt, table + offset, word(rt, 0x08C9016Cu + offset));
    for (u32 entry = table; word(rt, word(rt, entry)) != word(rt, 0x08CF6FDCu); entry += 0xCu) {
        call(rt, ctx, 0x08C379F8u, {object, word(rt, entry), entry + 4u});
    }
    give(ctx, word(rt, 0x08CF6FDCu));
}

// Makes a 0x28-byte object from argument 1 and stores it through 0x08A70EC8 into argument 0.
void func_08AB2F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x08AB2B1Cu, {object, source});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A70EC8u, {destination, frame.at(0u)});
}

// Reads a line from the reader (argument 1) into a new string (argument 0), up to and including the newline or until the
// reader answers -1. Returns the string.
void func_08AB3330(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 reader = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    put(rt, string, 0x08D74FDCu);
    u32 character;
    do {
        character = call(rt, ctx, 0x08AB2B50u, {reader});
        if (character == 0xFFFFFFFFu) break;
        u32 data = word(rt, string);
        const u32 length = word(rt, data - 0xCu) + 1u;
        // Grow when the capacity is too small or the buffer is shared.
        if (word(rt, data - 8u) < length || s32_at(rt, data - 4u) > 0) {
            call(rt, ctx, 0x08B864ECu, {string, length, data});
        }
        data = word(rt, string);
        const u32 end = data + word(rt, data - 0xCu);
        const u32 terminator = u8_at(rt, 0x08CB7430u);
        put8(rt, end, character);
        data = word(rt, string);
        put(rt, data - 4u, 0u);
        put(rt, data - 0xCu, length);
        put8(rt, data + length, terminator);
    } while (character != 0xAu);
    give(ctx, string);
}

// Destructor: releases the strings at +0x2C and +0x28, destroys the vector at +0x1C and frees its storage, then the base.
void func_08AB5264(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 elements = self + 0x1Cu;
    const u32 second_text = word(rt, self + 0x2Cu);
    put(rt, self, 0x08CD5798u);
    release_string_104(rt, ctx, second_text, frame.at(2u));
    release_string_104(rt, ctx, word(rt, self + 0x28u), frame.at(1u));
    call(rt, ctx, 0x08C2BF24u, {word(rt, elements), word(rt, elements + 4u), frame.at(0u)});
    const u32 begin = word(rt, elements);
    const u32 bytes = (word(rt, elements + 8u) - begin) & ~3u;
    give(ctx, begin);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

// Makes a 0x20-byte object from argument 1 and stores it through 0x08A7026C into argument 0.
void func_08AB5A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x20u, 4u});
    call(rt, ctx, 0x08AB54CCu, {object, source});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A7026Cu, {destination, frame.at(0u)});
}

// Makes a 0x28-byte object from argument 1 and stores it through 0x08A70EC8 into argument 0.
void func_08AB634C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x08AB5EC8u, {object, source});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A70EC8u, {destination, frame.at(0u)});
}

} // namespace st_08AAAB6C
} // namespace gt::game

GT_DECOMP(0x08AAAB6Cu, gt::game::st_08AAAB6C::func_08AAAB6C, gt::ReturnKind::Word);
GT_DECOMP(0x08AAE7D4u, gt::game::st_08AAAB6C::func_08AAE7D4, gt::ReturnKind::Word);
GT_DECOMP(0x08AAEA28u, gt::game::st_08AAAB6C::func_08AAEA28, gt::ReturnKind::Word);
GT_DECOMP(0x08AAF9C8u, gt::game::st_08AAAB6C::func_08AAF9C8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB022Cu, gt::game::st_08AAAB6C::func_08AB022C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB19B0u, gt::game::st_08AAAB6C::func_08AB19B0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB27D8u, gt::game::st_08AAAB6C::func_08AB27D8, gt::ReturnKind::Word);
GT_DECOMP(0x08AB2F10u, gt::game::st_08AAAB6C::func_08AB2F10, gt::ReturnKind::Word);
GT_DECOMP(0x08AB3330u, gt::game::st_08AAAB6C::func_08AB3330, gt::ReturnKind::Word);
GT_DECOMP(0x08AB5264u, gt::game::st_08AAAB6C::func_08AB5264, gt::ReturnKind::Word);
GT_DECOMP(0x08AB5A08u, gt::game::st_08AAAB6C::func_08AB5A08, gt::ReturnKind::Word);
GT_DECOMP(0x08AB634Cu, gt::game::st_08AAAB6C::func_08AB634C, gt::ReturnKind::Word);
