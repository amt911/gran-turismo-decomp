// Structured rewrites of functions from 08AE4994 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4994 {

using namespace gt::game::structured;

namespace {

// The node itself, or null when its word at +8 is negative (the mark that ends these chains).
static u32 node_or_end_112(Runtime &rt, u32 node) { return s32_at(rt, node + 8u) < 0 ? 0u : node; }

} // namespace

// Walks the global list for nodes with the object's type and offers each of their children, with `value`, to 0x08AE8684.
// Returns 1 as soon as one child accepts it, 0 otherwise. a0 = object, a1 = value.
void func_08AE4994(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 head = word(rt, 0x08D40938u);
    const s32 type = s16_at(rt, word(rt, word(rt, object + 0x10u) + 0x10u) + 0x12u);
    for (u32 node = node_or_end_112(rt, head); node != 0u; node = node_or_end_112(rt, word(rt, node + 4u))) {
        if (s16_at(rt, word(rt, node + 0x10u) + 0x12u) != type) continue;
        for (u32 child = node_or_end_112(rt, word(rt, node + 0x18u)); child != 0u;
             child = node_or_end_112(rt, word(rt, child + 4u))) {
            if ((call(rt, ctx, 0x08AE8684u, {static_cast<u32>(s16_at(rt, child + 0x1Au)), value}) & 1u) != 0u) {
                give(ctx, 1u);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Gets a value from 0x08AE4A7C and sends the object (a0) the three-word block {2, value, 1} when a3 is non-zero,
// {4, value, 0} otherwise.
void func_08AE4AFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 enabled = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 value = call(rt, ctx, 0x08AE4A7Cu, {object, argument(ctx, 1), argument(ctx, 2), enabled});
    const u32 type = enabled != 0u ? 2u : 4u;
    put(rt, frame.at(0u), type);
    put(rt, frame.at(4u), value);
    put(rt, frame.at(8u), enabled != 0u ? 1u : 0u);
    give(ctx, enabled != 0u ? 1u : 4u);
    call(rt, ctx, 0x08AE39C4u, {object, frame.at(0u)});
}

// Sends a note command for one channel of the object (a1): a2 = channel, a3 = payload, dropped when the second query is 0.
// A channel set in the mask at +0x58 with no payload sends nothing; one set in +0x56 sends a 0xA marker first.
void func_08AE577C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 channel = argument(ctx, 2);
    u32 payload = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const u32 first = call_pointer(rt, ctx, word(rt, object + 0x34u), {object, object, channel, payload});
    const u32 second = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    const u32 held = u16_at(rt, object + 0x58u);
    if (second == 0u) payload = 0u;
    if (((held >> (channel & 31u)) & 1u) != 0u && payload == 0u) {
        give(ctx, 1u);
        return;
    }
    if (((u16_at(rt, object + 0x56u) >> (channel & 31u)) & 1u) != 0u) {
        put(rt, frame.at(0u), 0xAu);
        put(rt, frame.at(4u), channel);
        give(ctx, 1u);
        call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), frame.at(0u)});
    }
    const u32 packed = (channel << 24) | first;
    const u32 opcode = payload != 0u ? 5u : 6u;
    put(rt, frame.at(0u), opcode);
    if (payload != 0u) {
        put(rt, frame.at(0xCu), second << 5);
        put(rt, frame.at(8u), first);
    } else {
        put(rt, frame.at(8u), 0u);
    }
    put(rt, frame.at(4u), packed);
    give(ctx, opcode);
    call(rt, ctx, 0x08AE85E8u, {static_cast<u32>(s16_at(rt, object + 0x1Au)), frame.at(0u)});
}

// Queries the object (a0) twice through its method at +0x34 and sends it the command {0xD, a1, 5, second answer}.
void func_08AE5BFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    call_pointer(rt, ctx, word(rt, object + 0x34u), {object, value, argument(ctx, 2), argument(ctx, 3)});
    const u32 answer = call_pointer(rt, ctx, word(rt, object + 0x34u), {object});
    const u32 id = static_cast<u32>(s16_at(rt, object + 0x1Au));
    put(rt, frame.at(0u), 0xDu);
    put(rt, frame.at(4u), value);
    put(rt, frame.at(8u), 5u);
    put(rt, frame.at(0xCu), answer);
    call(rt, ctx, 0x08AE85E8u, {id, frame.at(0u)});
}

// Reads one event from the stream (a0, read function at +0x34): tag, 7-bit-group length and up to 256 data bytes.
// Tag 0x2F sets the end flag (+0x55) and returns 1; tag 0x51 stores the 3-byte tempo / the half at +0x3E at +0x50 and
// returns the tempo; other tags return the first data byte.
void func_08AE5C60(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    const u32 tag = call_pointer(rt, ctx, word(rt, stream + 0x34u),
                                 {stream, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    u32 length = 0u;
    u32 byte;
    do {
        byte = call_pointer(rt, ctx, word(rt, stream + 0x34u), {stream});
        length = (length << 7) | (byte & 0x7Fu);
    } while ((byte & 0x80u) != 0u);
    const u32 count = length < 0x101u ? length : 0x100u;
    for (u32 i = 0u; i < count; ++i) {
        put8(rt, frame.at(i), call_pointer(rt, ctx, word(rt, stream + 0x34u), {stream}));
    }
    if (tag == 0x2Fu) {
        put8(rt, stream + 0x55u, 1u);
        give(ctx, 1u);
        return;
    }
    u32 result = u8_at(rt, frame.at(0u));
    if (tag == 0x51u) {
        result = (result << 16) | (u8_at(rt, frame.at(1u)) << 8) | u8_at(rt, frame.at(2u));
        const s32 division = s16_at(rt, stream + 0x3Eu);
        put_float(rt, stream + 0x50u, static_cast<float>(signed_of(result)) / static_cast<float>(division));
    }
    give(ctx, result);
}

// Creates a voice group from the record 0x08ADBE98(kind, mode) finds: builds a parameter block on the stack, lets
// 0x08AE70C0 allocate the result, starts each of its voices and fills in the result. Returns it, or 0.
// a0 = object, a1 = context, a2 = kind, a3 = mode, t0 = first, t1 = count, t2 = second, t3 = third.
void func_08AE7618(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    const u32 first = argument(ctx, 4);
    const u32 count = argument(ctx, 5);
    const u32 second = argument(ctx, 6);
    const u32 third = argument(ctx, 7);
    GuestFrame frame(ctx, 0xA0u);
    const u32 record = call(rt, ctx, 0x08ADBE98u, {kind, mode, frame.at(0x60u), mode});
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 source_step = 0u;  // added to the record's word index for every voice
    u32 layer_step = 1u;   // added to the block's word +0x1C for every voice
    s32 value;             // the block's word +0x20
    s32 voices;
    if ((word(rt, record) & 1u) != 0u) {
        voices = s8_at(rt, record + 9u);
        value = 1;
        source_step = 1u;
        layer_step = 0u;
    } else if (s8_at(rt, record + 8u) == 4) {
        value = s8_at(rt, record + 9u);
        voices = 1;
    } else {
        voices = s8_at(rt, record + 9u);
        value = voices;
    }

    const u32 node = word(rt, object + 0x10u);
    put(rt, frame.at(4u), first);
    put(rt, frame.at(0u), word(rt, node + 8u));
    if (signed_of(count) >= 0x80) {
        put(rt, frame.at(8u), count | 0x08000000u);
    } else if (signed_of(count) <= 0) {
        put(rt, frame.at(8u), 0u);
    } else {
        put(rt, frame.at(8u), (kind << 16) | count | 0x04000000u);
    }
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x10u), third);
    put(rt, frame.at(0x14u), static_cast<u32>(s16_at(rt, node + 0x20u)));
    const u32 type = static_cast<u32>(s8_at(rt, record + 8u));
    put(rt, frame.at(0x20u), static_cast<u32>(value));
    put(rt, frame.at(0x18u), type);
    put(rt, frame.at(0x24u), word(rt, record + 0x10u));
    put(rt, frame.at(0x28u), word(rt, record + 0x14u));
    put(rt, frame.at(0x30u), word(rt, record + 0x1Cu));
    const u32 loop_value = word(rt, record + 0x20u);
    put(rt, frame.at(0x34u), loop_value);
    put(rt, frame.at(0x38u), word(rt, record + 0x24u));
    const u32 field_28 = word(rt, record + 0x28u);
    put(rt, frame.at(0x40u), 0u);
    put(rt, frame.at(0x3Cu), field_28);
    const u32 looked_up = word(rt, frame.at(0x60u));
    const u32 field_2C = word(rt, record + 0x2Cu);
    put(rt, frame.at(0x48u), looked_up);
    put(rt, frame.at(0x44u), field_2C);
    put(rt, frame.at(0x4Cu), static_cast<u32>(s16_at(rt, node + 0x22u)));
    if ((u8_at(rt, node + 0x11u) & 0x10u) != 0u) {
        put(rt, frame.at(0x3Cu), loop_value);
        put(rt, frame.at(0x38u), 0u);
    }
    if ((u8_at(rt, node + 0x11u) & 0x20u) != 0u) {
        put(rt, frame.at(0x3Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x38u), 0xFFFFFFFFu);
    }
    put(rt, frame.at(0x50u), bit_field(u8_at(rt, node + 0x11u), 6u, 1u));

    const u32 result = call(rt, ctx, 0x08AE70C0u, {object, context, kind, static_cast<u32>(voices), frame.at(0u)});
    if (result == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, result + 0x3Cu, word(rt, frame.at(0x30u)));
    u32 layer = 0u;
    u32 source = 0u;
    for (s32 i = 0; i < voices; ++i) {
        const u32 voice = result + 0x38u + static_cast<u32>(i) * 2u;
        put(rt, frame.at(0x1Cu), layer);
        put(rt, frame.at(0x2Cu), word(rt, record + 0x30u + source * 4u));
        layer += layer_step;
        source += source_step;
        call(rt, ctx, 0x08AEF874u, {static_cast<u32>(s16_at(rt, voice)), 0u, frame.at(0u), 0u});
        call(rt, ctx, 0x08AEF874u, {static_cast<u32>(s16_at(rt, voice)), 7u, 0u, 0u});
    }
    put16(rt, result + 0x48u, u16_at(rt, record + 0x18u));
    put16(rt, result + 0x4Au, u16_at(rt, record + 0x1Au));
    const s32 samples = signed_of(word(rt, record + 0xCu) << 12);
    put16(rt, result + 0x4Cu, static_cast<u32>(samples / 44100));
    if ((word(rt, record) & 4u) != 0u) {
        const u32 converted = call(rt, ctx, 0x08ADCEC4u, {kind, mode, result + 0x30u});
        put(rt, result + 0x2Cu, converted);
    }
    put(rt, result + 0x54u, word(rt, frame.at(0x38u)));
    const u32 loop_end = word(rt, frame.at(0x3Cu));
    put(rt, result + 0x28u, record);
    put(rt, result + 0x58u, loop_end);
    give(ctx, result);
}

// Stops the voices of the matching groups in the chain at a0+0x1C. a1 = query {kind, key, release}: the group's word +8
// (shifted by 24 unless kind is 6) must equal key; with release set each voice is also freed and its slot set to -1.
void func_08AE7E28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 query = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 candidate = word(rt, self + 0x1Cu);
    const u32 shift = word(rt, query) == 6u ? 0u : 0x18u;
    const u32 release = word(rt, query + 8u);
    u32 node = node_or_end_112(rt, candidate);
    const u32 key = word(rt, query + 4u);
    while (node != 0u) {
        if (static_cast<u32>(s32_at(rt, node + 8u) >> shift) == key) {
            for (s32 i = 0; i < s8_at(rt, node + 0x36u); ++i) {
                const u32 slot = node + 0x38u + static_cast<u32>(i) * 2u;
                const s32 voice = s16_at(rt, slot);
                if (voice < 0) continue;
                call(rt, ctx, 0x08AEF874u, {static_cast<u32>(voice), 2u, 0u, 0u});
                if (release != 0u) {
                    call(rt, ctx, 0x08AEF1A8u, {static_cast<u32>(s16_at(rt, slot))});
                    put16(rt, slot, 0xFFFFu);
                }
            }
        }
        candidate = word(rt, node + 4u);
        node = node_or_end_112(rt, candidate);
    }
    give(ctx, s32_at(rt, candidate + 8u) < 0 ? 1u : 0u);
}

// Sends a 32-bit value (from 0x08ADC094 for the object's kind and record+8) as two halves to every voice of the groups
// whose word +8 equals record+4. a0 = object, a1 = record. Bracketed by 0x08ADC1CC / 0x08ADC230.
void func_08AE8204(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 span = word(rt, record + 8u);
    const u32 group = word(rt, record + 4u);
    const u32 kind = static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + 0x12u));
    if (call(rt, ctx, 0x08ADC1CCu, {kind}) == 0u) return;
    const u32 handle =
        call(rt, ctx, 0x08ADC094u, {static_cast<u32>(s16_at(rt, word(rt, self + 0x10u) + 0x12u)), span});
    u32 candidate = word(rt, self + 0x1Cu);
    u32 node = node_or_end_112(rt, candidate);
    while (node != 0u) {
        if (word(rt, node + 8u) == group) {
            for (s32 i = 0; i < s8_at(rt, node + 0x36u); ++i) {
                const s32 voice = s16_at(rt, node + 0x38u + static_cast<u32>(i) * 2u);
                if (voice >= 0) {
                    call(rt, ctx, 0x08AEF874u, {static_cast<u32>(voice), 7u, handle >> 16, handle & 0xFFFFu});
                }
            }
        }
        candidate = word(rt, node + 4u);
        node = node_or_end_112(rt, candidate);
    }
    give(ctx, s32_at(rt, candidate + 8u) < 0 ? 1u : 0u);
    call(rt, ctx, 0x08ADC230u, {kind});
}

// Sets or clears flag 4 of the word at a0+0xC according to the word at a1+4; when that changes it, sends command 6 with
// that word to every voice of the groups chained at a0+0x1C.
void func_08AE850C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 enabled = word(rt, record + 4u);
    const u32 old_flags = word(rt, object + 0xCu);
    const u32 new_flags = enabled != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    if (old_flags == new_flags) {
        give(ctx, old_flags);
        return;
    }
    u32 candidate = word(rt, object + 0x1Cu);
    put(rt, object + 0xCu, new_flags);
    u32 node = node_or_end_112(rt, candidate);
    while (node != 0u) {
        for (s32 i = 0; i < s8_at(rt, node + 0x36u); ++i) {
            const s32 voice = s16_at(rt, node + 0x38u + static_cast<u32>(i) * 2u);
            if (voice >= 0) call(rt, ctx, 0x08AEF874u, {static_cast<u32>(voice), 6u, enabled, 0u});
        }
        candidate = word(rt, node + 4u);
        node = node_or_end_112(rt, candidate);
    }
    give(ctx, s32_at(rt, candidate + 8u) < 0 ? 1u : 0u);
}

// Formats into a local buffer with 0x08AEA178(a0, ...) and stores through a1 (if not null) the value of that text:
// a3 when empty, 0x08B77BFC(text) when it is only signs, dots and class-4 characters, else 0x08AEA0F0(a2, text, a3).
// Returns what 0x08AEA178 returned.
void func_08AEA27C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 table = argument(ctx, 2);
    const u32 fallback = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 length = call(rt, ctx, 0x08AEA178u, {source, frame.at(0u), 0x20u, 0x08C91D1Cu});
    u32 byte = u8_at(rt, frame.at(0u));
    if (byte == 0u) {
        if (out != 0u) put(rt, out, fallback);
        give(ctx, length);
        return;
    }
    u32 cursor = frame.at(0u);
    do {
        const s32 letter = static_cast<s8>(byte);
        const u32 letter_class = u8_at(rt, 0x08C96BD9u + static_cast<u32>(letter));
        ++cursor;
        if ((letter_class & 4u) == 0u && letter != '-' && letter != '+' && letter != '.') {
            if (out != 0u) {
                give(ctx, 0u);
                const u32 parsed = call(rt, ctx, 0x08AEA0F0u, {table, frame.at(0u), fallback});
                put(rt, out, parsed);
            }
            give(ctx, length);
            return;
        }
        byte = u8_at(rt, cursor);
    } while (byte != 0u);
    if (out != 0u) {
        give(ctx, length);
        const u32 number = call(rt, ctx, 0x08B77BFCu, {frame.at(0u)});
        put(rt, out, number);
    }
    give(ctx, length);
}

// Takes a slot from 0x08C7AB48 for the object (a0) by its code at +0x30 (0x1000 or 0x1001) while that code's count is
// below its limit, stores it at +0x34 and counts it under the semaphore. Returns 1 if it did, else 0.
void func_08AEC6F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 pool = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEC800u, {self});
    const s32 code = s16_at(rt, self + 0x30u);
    bool available = false;
    if (code == 0x1000) {
        available = s32_at(rt, pool + 0x48Cu) < s32_at(rt, pool + 0x484u);
    } else if (code == 0x1001) {
        available = s32_at(rt, pool + 0x488u) < s32_at(rt, pool + 0x480u);
    }
    if (!available) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = call(rt, ctx, 0x08C7AB48u, {static_cast<u32>(code)});
    if (signed_of(slot) < 0) {
        give(ctx, 0u);
        return;
    }
    put8(rt, self + 0x34u, slot);
    call(rt, ctx, 0x08C7AA20u, {word(rt, pool + 0x474u), 1u, 0u});
    const s32 counted = s16_at(rt, self + 0x30u);
    if (counted == 0x1000) {
        put(rt, pool + 0x48Cu, word(rt, pool + 0x48Cu) + 1u);
    } else if (counted == 0x1001) {
        put(rt, pool + 0x488u, word(rt, pool + 0x488u) + 1u);
    }
    call(rt, ctx, 0x08C7AA08u, {word(rt, pool + 0x474u), 1u});
    give(ctx, 1u);
}

// Consumes a1 words of the ring buffer a0: adds a1 to the 64-bit total at +0x60A8, advances the position at +0x2094 by
// a1 * 4 modulo the size at +0x2098 and, under the semaphore at +0x1C, takes a1 * 4 off the fill count at +0x209C.
void func_08AED010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 bytes = amount * 4u;
    const u32 position = word(rt, self + 0x2094u) + bytes;
    const u32 size = word(rt, self + 0x2098u);
    u64 total = static_cast<u64>(word(rt, self + 0x60ACu)) << 32 | word(rt, self + 0x60A8u);
    total += static_cast<u64>(static_cast<s64>(signed_of(amount)));
    put(rt, self + 0x60A8u, static_cast<u32>(total));
    put(rt, self + 0x60ACu, static_cast<u32>(total >> 32));
    give(ctx, amount);
    if (size == 0u) {
        rt.unsupported(0x08AED068u, 0x000001CDu, "special? not lowered yet");
        return;
    }
    const u32 semaphore = word(rt, self + 0x1Cu);
    put(rt, self + 0x2094u, static_cast<u32>(remainder(signed_of(position), signed_of(size))));
    call(rt, ctx, 0x08C7AA20u, {semaphore, 1u, 0u});
    const u32 filled = word(rt, self + 0x209Cu);
    const u32 lock = word(rt, self + 0x1Cu);
    put(rt, self + 0x209Cu, filled - bytes);
    call(rt, ctx, 0x08C7AA08u, {lock, 1u});
}

} // namespace st_08AE4994
} // namespace gt::game

GT_DECOMP(0x08AE4994u, gt::game::st_08AE4994::func_08AE4994, gt::ReturnKind::Word);
GT_DECOMP(0x08AE4AFCu, gt::game::st_08AE4994::func_08AE4AFC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE577Cu, gt::game::st_08AE4994::func_08AE577C, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5BFCu, gt::game::st_08AE4994::func_08AE5BFC, gt::ReturnKind::Word);
GT_DECOMP(0x08AE5C60u, gt::game::st_08AE4994::func_08AE5C60, gt::ReturnKind::Word);
GT_DECOMP(0x08AE7618u, gt::game::st_08AE4994::func_08AE7618, gt::ReturnKind::Word);
GT_DECOMP(0x08AE7E28u, gt::game::st_08AE4994::func_08AE7E28, gt::ReturnKind::Word);
GT_DECOMP(0x08AE8204u, gt::game::st_08AE4994::func_08AE8204, gt::ReturnKind::Word);
GT_DECOMP(0x08AE850Cu, gt::game::st_08AE4994::func_08AE850C, gt::ReturnKind::Word);
GT_DECOMP(0x08AEA27Cu, gt::game::st_08AE4994::func_08AEA27C, gt::ReturnKind::Word);
GT_DECOMP(0x08AEC6F8u, gt::game::st_08AE4994::func_08AEC6F8, gt::ReturnKind::Word);
GT_DECOMP(0x08AED010u, gt::game::st_08AE4994::func_08AED010, gt::ReturnKind::Word);
