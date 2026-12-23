// Structured rewrites of functions from 08C57324 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C57324 {

using namespace gt::game::structured;

namespace {

// The next byte of the stream buffer without consuming it; the virtual reader at +0x24 when the buffer is used up.
static u32 peek_byte_673(Runtime &rt, AllegrexContext &ctx, u32 reader) {
    const u32 position = word(rt, reader + 8u);
    if (position < word(rt, reader + 0xCu)) return u8_at(rt, position);
    return call_virtual(rt, ctx, reader, 0x24u, {reader});
}

// The narrow form of a character, cached in the facet at +0x11D; virtual +0x20 (default 0) fills an empty entry.
static s32 narrow_character_673(Runtime &rt, AllegrexContext &ctx, u32 facet, s32 character) {
    const u32 entry = facet + (static_cast<u32>(character) & 0xFFu) + 0x11Du;
    const s32 cached = s8_at(rt, entry);
    if (cached != 0) return cached;
    const u32 result = call_virtual(rt, ctx, facet, 0x20u, {facet, static_cast<u32>(character), 0u});
    if (result != 0u) put8(rt, entry, result);
    return static_cast<s8>(result);
}

} // namespace

// Stream read of one byte into *destination: +4 of the stream says whether one was read; end of input and a failed read
// are OR-ed into the state word of the base object. Returns the stream.
void func_08C57324(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, stream + 4u, 0u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 1u});
    u32 state = 0u;
    if (u8_at(rt, frame.at(0u)) != 0u) {
        const u32 buffer = word(rt, stream + word(rt, word(rt, stream) - 0xCu) + 0x78u);
        const u32 position = word(rt, buffer + 8u);
        u32 character;
        if (position < word(rt, buffer + 0xCu)) {
            character = u8_at(rt, position);
            put(rt, buffer + 8u, position + 1u);
        } else {
            character = call_virtual(rt, ctx, buffer, 0x28u, {buffer});
        }
        if (character == 0xFFFFFFFFu) {
            state = 2u;
        } else {
            put(rt, stream + 4u, 1u);
            put8(rt, destination, character);
        }
    }
    if (word(rt, stream + 4u) == 0u) state |= 4u;
    if (state != 0u) {
        const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | state});
    }
    give(ctx, stream);
}

// Stream extraction into *out through the handler at +0x84 of the base object (virtual +0xC), OR-ing the flags it
// reports into the state word; a missing handler throws. Returns the stream.
void func_08C581D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), stream, 0u});
    if (u8_at(rt, frame.at(0u)) == 0u) {
        give(ctx, stream);
        return;
    }
    put(rt, frame.at(4u), 0u);  // the flags the handler reports
    const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
    const u32 handler = word(rt, base + 0x84u);
    if (handler == 0u) {
        call(rt, ctx, 0x08B5A9FCu);
        give(ctx, stream);
        return;
    }
    const u32 table = word(rt, handler);
    put(rt, frame.at(0x1Cu), word(rt, base + 0x78u));
    put(rt, frame.at(0x18u), 0xFFFFFFFFu);
    put(rt, frame.at(0x20u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0u);
    const u32 method = word(rt, table + 0xCu);
    give_pair(ctx, method, 0xFFFFFFFFu);
    call_full(rt, ctx, method,
              {handler, frame.at(0x1Cu), frame.at(0x14u), base, frame.at(4u), frame.at(8u), table});
    u32 flags = word(rt, frame.at(4u));
    if ((flags & 4u) != 0u) {
        flags |= 4u;
        put(rt, frame.at(4u), flags);
    } else {
        put(rt, out, word(rt, frame.at(8u)));
    }
    if (flags != 0u) {
        const u32 object = stream + word(rt, word(rt, stream) - 0xCu);
        call(rt, ctx, 0x08C54CFCu, {object, word(rt, object + 0x14u) | flags, flags});
    }
    give(ctx, stream);
}

// Skips the white space (class bit 3 of the locale table) at the front of a stream; reaching the end sets state bit 1.
// Returns the stream.
void func_08C58700(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B5C450u, {frame.at(0u), stream + word(rt, word(rt, stream) - 0xCu) + 0x6Cu});
    const u32 classes = call(rt, ctx, 0x08B64C80u, {frame.at(0u)});
    call(rt, ctx, 0x08B5D34Cu, {frame.at(0u)});
    const u32 reader = word(rt, stream + word(rt, word(rt, stream) - 0xCu) + 0x78u);
    u32 character = peek_byte_673(rt, ctx, reader);
    if (character != 0xFFFFFFFFu) {
        if ((s8_at(rt, word(rt, classes + 0x18u) + (character & 0xFFu)) & 8) == 0) {
            give(ctx, stream);
            return;
        }
        for (;;) {
            const u32 position = word(rt, reader + 8u);
            if (position < word(rt, reader + 0xCu)) {
                character = u8_at(rt, position);
                put(rt, reader + 8u, position + 1u);
            } else {
                character = call_virtual(rt, ctx, reader, 0x28u, {reader});
            }
            if (character == 0xFFFFFFFFu) break;
            character = peek_byte_673(rt, ctx, reader);
            if (character == 0xFFFFFFFFu) break;
            if ((s8_at(rt, word(rt, classes + 0x18u) + (character & 0xFFu)) & 8) == 0) {
                give(ctx, stream);
                return;
            }
        }
    }
    const u32 base = stream + word(rt, word(rt, stream) - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {base, word(rt, base + 0x14u) | 2u});
    give(ctx, stream);
}

// Calls virtual +8 of the object with copies of the two 8-byte values a1 and a2 point at, and the low byte of a3.
void func_08C5921C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 left = argument(ctx, 1);
    const u32 right = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 table = word(rt, object);
    const u32 right_low = word(rt, right);
    const u32 left_high = word(rt, left + 4u);
    const u32 left_low = word(rt, left);
    const u32 right_high = word(rt, right + 4u);
    const u32 method = word(rt, table + 8u);
    put(rt, frame.at(0x14u), left_high);
    put(rt, frame.at(0x10u), left_low);
    put(rt, frame.at(0xCu), right_high);
    put(rt, frame.at(0x8u), right_low);
    give_pair(ctx, method, left_high);
    call(rt, ctx, method,
         {object, frame.at(0x10u), frame.at(0x8u), flag, argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), left_low});
}

// Destructor: sets the vtable 0x08CDBAD8, frees the three buffers at +8, +0x14 and +0x1C when the flag at +0x64 says
// they are owned, then runs the base destructors.
void func_08C596A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owns_buffers = u8_at(rt, object + 0x64u);
        put(rt, object, 0x08CDBAD8u);
        give(ctx, 0x08CDBAD8u);
        if (owns_buffers != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu}) {
                const u32 buffer = word(rt, object + offset);
                give(ctx, buffer);
                if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer});
            }
        }
        call(rt, ctx, 0x08B5C280u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Calls virtual +0xC of the object with a copy of the (word, byte) record at a1, a2 and the signed byte a3; returns the
// call's v0 and, in v1, the stack word whose low byte is the call's v1.
void func_08C59BE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 flag = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, object);
    const u32 tag = u8_at(rt, record + 4u);
    const u32 value = word(rt, record);
    const u32 method = word(rt, table + 0xCu);
    put8(rt, frame.at(0xCu), tag);
    put(rt, frame.at(0x8u), value);
    give_pair(ctx, method, tag);
    const u32 result = call(rt, ctx, method,
                            {object, frame.at(0x8u), argument(ctx, 2), flag, argument(ctx, 4), table, value,
                             argument(ctx, 7)});
    put8(rt, frame.at(4u), given_high(ctx));
    give_pair(ctx, result, word(rt, frame.at(4u)));
}

// Forwards to virtual +0x10 of the object with the arguments unchanged.
void func_08C5A5E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x10u), {});
}

// Writes the digits of the 64-bit number (a2 low, a3 high) backwards from `end` (a0), at least one; t0 is the digit
// table and t1 the format flags (octal, hexadecimal with 0x4000 choosing the second alphabet, else decimal). Returns the length.
void func_08C5B850(Runtime &rt, AllegrexContext &ctx) {
    const u32 end = argument(ctx, 0);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    const u32 base_flags = flags & 0x4Au;
    u32 cursor = end;
    if (base_flags == 0x40u) {
        do {
            const u32 digit = u8_at(rt, table + (low & 7u) + 4u);
            low = (high << 29u) | (low >> 3u);
            high >>= 3u;
            put8(rt, --cursor, digit);
        } while ((low | high) != 0u);
    } else if (base_flags == 8u) {
        const u32 digits = table + ((flags & 0x4000u) != 0u ? 0x14u : 4u);
        do {
            const u32 digit = u8_at(rt, digits + (low & 0xFu));
            low = (high << 28u) | (low >> 4u);
            high >>= 4u;
            put8(rt, --cursor, digit);
        } while ((low | high) != 0u);
    } else {
        do {
            const u32 last_digit = call(rt, ctx, 0x08B708C4u, {low, high, 10u, 0u});
            put8(rt, --cursor, u8_at(rt, table + last_digit + 4u));
            const u64 rest = call_wide(rt, ctx, 0x08B702B4u, {low, high, 10u, 0u});
            low = static_cast<u32>(rest);
            high = static_cast<u32>(rest >> 32);
        } while ((low | high) != 0u);
    }
    give(ctx, end - cursor);
}

// Format-string scanner over [t1, t2): plain characters go to the stream of the {stream, failed} state at a1; each '%'
// conversion (optionally modified by E or O) goes to virtual +8 of a0 with a2, a3 and t0. Returns the state's stream.
void func_08C5BA40(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 state = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 fill = static_cast<u32>(static_cast<s8>(argument(ctx, 3)));
    const u32 extra = argument(ctx, 4);
    u32 cursor = argument(ctx, 5);
    const u32 end = argument(ctx, 6);
    GuestFrame frame(ctx, 0x70u);
    const u32 failed = u8_at(rt, state + 4u);
    const u32 first_stream = word(rt, state);
    put8(rt, frame.at(0x14u), failed);
    put(rt, frame.at(0x10u), first_stream);
    const u32 facet = call(rt, ctx, 0x08B64C80u, {source + 0x6Cu});
    while (cursor != end) {
        if (narrow_character_673(rt, ctx, facet, s8_at(rt, cursor)) != '%') {
            if (u8_at(rt, frame.at(0x14u)) == 0u) {
                const u32 character = u8_at(rt, cursor);
                const u32 stream = word(rt, frame.at(0x10u));
                const u32 position = word(rt, stream + 0x14u);
                if (position < word(rt, stream + 0x18u)) {
                    put8(rt, position, character);
                    put(rt, stream + 0x14u, word(rt, stream + 0x14u) + 1u);
                } else {
                    const u32 written = call_virtual(rt, ctx, stream, 0x34u, {stream, character});
                    if (written == 0xFFFFFFFFu) put8(rt, frame.at(0x14u), 1u);
                }
            }
            cursor += 1u;
            continue;
        }
        if (cursor + 1u == end) break;
        s32 conversion = narrow_character_673(rt, ctx, facet, s8_at(rt, cursor + 1u));
        s32 modifier = 0;
        if (conversion == 'E' || conversion == 'O') {
            cursor += 2u;
            if (cursor == end) break;
            modifier = conversion;
            conversion = narrow_character_673(rt, ctx, facet, s8_at(rt, cursor));
        } else {
            cursor += 1u;
        }
        const u32 next_stream = call_virtual(rt, ctx, out, 8u,
                                             {out, frame.at(0x10u), source, fill, extra, static_cast<u32>(conversion),
                                              static_cast<u32>(modifier)});
        const u32 next_failed = given_high(ctx);
        put(rt, frame.at(0x10u), next_stream);
        put8(rt, frame.at(0x14u), next_failed);
        cursor += 1u;
    }
    give(ctx, word(rt, frame.at(0x10u)));
}

} // namespace st_08C57324
} // namespace gt::game

GT_DECOMP(0x08C57324u, gt::game::st_08C57324::func_08C57324, gt::ReturnKind::Word);
GT_DECOMP(0x08C581D0u, gt::game::st_08C57324::func_08C581D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C58700u, gt::game::st_08C57324::func_08C58700, gt::ReturnKind::Word);
GT_DECOMP(0x08C5921Cu, gt::game::st_08C57324::func_08C5921C, gt::ReturnKind::Word);
GT_DECOMP(0x08C596A4u, gt::game::st_08C57324::func_08C596A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C59BE8u, gt::game::st_08C57324::func_08C59BE8, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08C5A5E4u, gt::game::st_08C57324::func_08C5A5E4, gt::ReturnKind::Word);
GT_DECOMP(0x08C5B850u, gt::game::st_08C57324::func_08C5B850, gt::ReturnKind::Word);
GT_DECOMP(0x08C5BA40u, gt::game::st_08C57324::func_08C5BA40, gt::ReturnKind::Word);
