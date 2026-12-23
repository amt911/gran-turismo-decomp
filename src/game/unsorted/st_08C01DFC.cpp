// Structured rewrites of functions from 08C01DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C01DFC {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters are at `text` (header 0xC bytes before them; the static
// empty one at 0x08D74FD0 is never freed). `scratch` is a stack slot for the deallocation.
static void release_string_441(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// Erases the bytes [first, last) of the buffer whose end is at buffer+4: moves the tail down, runs 0x08C01DDC on what is left over and returns first.
void func_08C01DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0), first = argument(ctx, 1), last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 removed = last - first;
    const u32 tail = word(rt, buffer + 4u) - last;
    call(rt, ctx, guest::memmove, {first, last, tail});
    call(rt, ctx, 0x08C01DDCu, {tail + first, word(rt, buffer + 4u), frame.at(0u)});
    put(rt, buffer + 4u, word(rt, buffer + 4u) - removed);
    give(ctx, first);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, formats the
// float the second returns into a temporary string (0x08B8C5AC) and assigns it to destination. The fifth argument goes through 0x08AA2A30.
void func_08C054C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0), destination = argument(ctx, 1), source = argument(ctx, 2), key = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2A30u, {key});
    const u32 adjust = word(rt, entry + 0x18u);
    const u32 base = word(rt, source);
    const u32 member = word(rt, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(rt, object) + member;
        give(ctx, slot);
        function = word(rt, slot);
    }
    const u32 owner = call(rt, ctx, function, {object, adjust, member, function});

    const u32 next_adjust = word(rt, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, entry + 0x1Cu);
        next_function = word(rt, word(rt, next_object) + offset);
    } else {
        next_function = word(rt, entry + 0x1Cu);
    }
    give(ctx, next_function);
    const float value = call_float(rt, ctx, next_function, {next_object, converted});

    const u32 text = frame.at(0u);
    call(rt, ctx, 0x08B8C5ACu, {text}, {value});
    if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at object `base`, turns the second
// result into a value at `result` (0x08B88F44) and returns `result`.
void func_08C0632C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0), entry = argument(ctx, 1), base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 adjust = word(rt, entry + 0x18u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 member = word(rt, entry + 0x14u);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(rt, word(rt, object) + member);
    const u32 owner = call_pointer(rt, ctx, function, {object, member});

    const u32 next_adjust = word(rt, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, entry + 0x1Cu);
        next_function = word(rt, word(rt, next_object) + offset);
    } else {
        next_function = word(rt, entry + 0x1Cu);
    }
    const u32 value = call_pointer(rt, ctx, next_function, {next_object, owner});
    call(rt, ctx, 0x08B88F44u, {result, value});
    give(ctx, result);
}

// Calls 0x089641C4(element, extra) for each 16-byte element of [first, end).
void func_08C06634(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), end = argument(ctx, 1), extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != end; element += 0x10u) call(rt, ctx, 0x089641C4u, {element, extra});
}

// Destructor: sets the vtable 0x08CCFC90, destroys the members at +0x30 and +0x20, runs 0x089D6684 and ends in 0x08B64654.
void func_08C0C2C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCFC90u);
        give(ctx, 0x08CCFC90u);
        call(rt, ctx, 0x089F9B74u, {self + 0x30u});
        call(rt, ctx, 0x089F9B74u, {self + 0x20u});
        call(rt, ctx, 0x089D6684u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Builds a temporary from block+4 (0x089FA424), then calls two member-function pointers of the entry (+0x14/+0x18, then
// +0x1C/+0x20) starting at the object *source; the second gets the 0x08AA2A30 result of the block and the temporary.
void func_08C0C518(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0), source = argument(ctx, 2), block = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2A30u, {block});
    const u32 text = frame.at(0u);
    call(rt, ctx, 0x089FA424u, {text, block + 4u});
    const u32 adjust = word(rt, entry + 0x18u);
    const u32 base = word(rt, source);
    const u32 member = word(rt, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) {
        const u32 slot = word(rt, object) + member;
        give(ctx, slot);
        function = word(rt, slot);
    }
    const u32 owner = call(rt, ctx, function, {object, adjust, member, function});

    const u32 next_adjust = word(rt, entry + 0x20u);
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = word(rt, entry + 0x1Cu);
        next_function = word(rt, word(rt, next_object) + offset);
    } else {
        next_function = word(rt, entry + 0x1Cu);
    }
    call_pointer(rt, ctx, next_function, {next_object, converted, text});
    call(rt, ctx, 0x089F9B74u, {text});
}

// Calls 0x08C0E654(element, skipped) for every 12-byte element of [first, end) except `skipped`.
void func_08C0E814(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), end = argument(ctx, 1), skipped = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (first == end) return;
    for (u32 element = first; element != end; element += 0xCu) {
        if (element != skipped) {
            give(ctx, element);
            call(rt, ctx, 0x08C0E654u, {element, skipped});
        }
    }
    give(ctx, end);
}

// Calls two member-function pointers of the entry (+0x14/+0x18, then +0x1C/+0x20) starting at the object *source, converts the
// second result to a string and then to a second one (0x08B88F44, 0x08BE9EEC), assigns that to destination and frees both.
void func_08C0FC84(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0), destination = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 adjust = word(rt, entry + 0x18u);
    const u32 base = word(rt, source);
    const u32 member = word(rt, entry + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    u32 function = member;
    if ((adjust & 1u) != 0u) function = word(rt, word(rt, object) + member);
    const u32 owner = call_pointer(rt, ctx, function, {object, member, base});

    const u32 next_adjust = word(rt, entry + 0x20u);
    u32 next_function;
    if ((next_adjust & 1u) != 0u) {
        const u32 adjusted = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
        const u32 table = word(rt, adjusted);
        next_function = word(rt, table + word(rt, entry + 0x1Cu));
        give(ctx, adjusted);
    } else {
        next_function = word(rt, entry + 0x1Cu);
        give(ctx, 0u);
    }
    const u32 next_object = owner + static_cast<u32>(signed_of(next_adjust) >> 1);
    const u32 value = call(rt, ctx, next_function, {next_object, next_adjust, owner});

    const u32 text = frame.at(4u), name = frame.at(8u);
    call(rt, ctx, 0x08B88F44u, {text, value});
    call(rt, ctx, 0x08BE9EECu, {name, text});
    const u32 characters = word(rt, name);
    if (destination != name) call(rt, ctx, guest::holder_reset, {destination, characters});
    call(rt, ctx, guest::holder_destroy, {name});
    release_string_441(rt, ctx, word(rt, text), frame.at(0u));
}

// Calls 0x089FB570(element, extra) for each 16-byte element of [first, end).
void func_08C1222C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), end = argument(ctx, 1), extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != end; element += 0x10u) call(rt, ctx, 0x089FB570u, {element, extra});
}

// std::vector<float> (begin, end, capacity end at +0/+4/+8): inserts *value at position, doubling the storage when it is full.
void func_08C13880(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    u32 end = word(rt, vector + 4u);
    const u32 capacity_end = word(rt, vector + 8u);
    if (end != capacity_end) {
        if (end != 0u) {
            put_float(rt, end, float_at(rt, end - 4u));
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 4u);
        const u32 bytes = (end - 4u - position) & ~3u;
        const float item = float_at(rt, value);
        give(ctx, capacity_end);
        call(rt, ctx, guest::memmove, {end - bytes, position, bytes});
        put_float(rt, position, item);
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - word(rt, vector)) >> 2);
    give(ctx, size);
    if (size == 0x3FFFFFFFu) size = call(rt, ctx, 0x08B5ADDCu, {0x08CA91F0u});
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        const bool overflow = doubled < size;
        give(ctx, overflow ? 1u : 0u);
        bytes = overflow ? 0xFFFFFFFCu : doubled * 4u;
    }
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 gap = call(rt, ctx, 0x08BEF178u, {word(rt, vector), position, storage, frame.at(2u)});
    if (gap != 0u) put_float(rt, gap, float_at(rt, value));
    const u32 new_end = call(rt, ctx, 0x08BEF178u, {position, word(rt, vector + 4u), gap + 4u, frame.at(1u)});
    call(rt, ctx, 0x08BEF140u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old = word(rt, vector);
    const s32 capacity = signed_of(word(rt, vector + 8u) - old) >> 2;
    give(ctx, static_cast<u32>(capacity));
    if (old != 0u) call(rt, ctx, 0x08A5BC54u, {old, static_cast<u32>(capacity) * 4u, 4u});
    put(rt, vector + 8u, storage + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, storage);
    give(ctx, storage + bytes);
}

// Destroys and frees the 0x10-byte object given as the second argument (0x08B5C094, weak release of +0xC, string at +8);
// returns its first word as it was on entry.
void func_08C18DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 first_word = word(rt, object);
    call(rt, ctx, 0x08B5C094u, {object});
    const u32 owned = word(rt, object + 0xCu);
    give(ctx, owned);
    if (owned != 0u) call(rt, ctx, guest::object_release_weak, {owned});
    release_string_441(rt, ctx, word(rt, object + 8u), frame.at(0u));
    call(rt, ctx, 0x08A5BC54u, {object, 0x10u, 4u});
    give(ctx, first_word);
}

// Allocates a 0x14-byte object, initialises it with 0x08C1A5EC from the word at +0xC of the argument and 0.0f, and returns it.
void func_08C1A62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 source = word(rt, self + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, 0x08C1A5ECu, {object, source}, {0.0f});
    give(ctx, object);
}

} // namespace st_08C01DFC
} // namespace gt::game

GT_DECOMP(0x08C01DFCu, gt::game::st_08C01DFC::func_08C01DFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C054C4u, gt::game::st_08C01DFC::func_08C054C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C0632Cu, gt::game::st_08C01DFC::func_08C0632C, gt::ReturnKind::Word);
GT_DECOMP(0x08C06634u, gt::game::st_08C01DFC::func_08C06634, gt::ReturnKind::Word);
GT_DECOMP(0x08C0C2C4u, gt::game::st_08C01DFC::func_08C0C2C4, gt::ReturnKind::Word);
GT_DECOMP(0x08C0C518u, gt::game::st_08C01DFC::func_08C0C518, gt::ReturnKind::Word);
GT_DECOMP(0x08C0E814u, gt::game::st_08C01DFC::func_08C0E814, gt::ReturnKind::Word);
GT_DECOMP(0x08C0FC84u, gt::game::st_08C01DFC::func_08C0FC84, gt::ReturnKind::Word);
GT_DECOMP(0x08C1222Cu, gt::game::st_08C01DFC::func_08C1222C, gt::ReturnKind::Word);
GT_DECOMP(0x08C13880u, gt::game::st_08C01DFC::func_08C13880, gt::ReturnKind::Word);
GT_DECOMP(0x08C18DDCu, gt::game::st_08C01DFC::func_08C18DDC, gt::ReturnKind::Word);
GT_DECOMP(0x08C1A62Cu, gt::game::st_08C01DFC::func_08C1A62C, gt::ReturnKind::Word);
