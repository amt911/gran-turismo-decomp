// Structured rewrites of functions from 08AE4994 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4994 {

using namespace gt::game::structured;

namespace {

// The node itself, or null when its word at +8 is negative (the mark that ends these chains).
static u32 node_or_end_112(Runtime &rt, u32 node) { return s32_at(rt, node + 8u) < 0 ? 0u : node; }

} // namespace

} // namespace st_08AE4994
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE4994;

// Walks the global list for nodes with the object's type and offers each of their children, with `value`, to 0x08AE8684.
// Returns 1 as soon as one child accepts it, 0 otherwise. a0 = object, a1 = value.
GT_FUNCTION(0x08AE4994u, func_08AE4994, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 head = word(game, 0x08D40938u);
    const s32 type = s16_at(game, word(game, word(game, object + 0x10u) + 0x10u) + 0x12u);
    for (u32 node = node_or_end_112(game, head); node != 0u; node = node_or_end_112(game, word(game, node + 4u))) {
        if (s16_at(game, word(game, node + 0x10u) + 0x12u) != type) continue;
        for (u32 child = node_or_end_112(game, word(game, node + 0x18u)); child != 0u;
             child = node_or_end_112(game, word(game, child + 4u))) {
            if ((func_08AE8684(game, static_cast<u32>(s16_at(game, child + 0x1Au)), value) & 1u) != 0u) {
                return 1u;
            }
        }
    }
    return 0u;
}

// Gets a value from 0x08AE4A7C and sends the object (a0) the three-word block {2, value, 1} when a3 is non-zero,
// {4, value, 0} otherwise.
GT_FUNCTION(0x08AE4AFCu, func_08AE4AFC, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 enabled)) {
    Frame frame(game, 0x30u);
    const u32 value = func_08AE4A7C(game, object, a1, a2);
    const u32 type = enabled != 0u ? 2u : 4u;
    put(game, frame.at(0u), type);
    put(game, frame.at(4u), value);
    put(game, frame.at(8u), enabled != 0u ? 1u : 0u);
    func_08AE39C4(game, object, frame.at(0u));
}

// Sends a note command for one channel of the object (a1): a2 = channel, a3 = payload, dropped when the second query is 0.
// A channel set in the mask at +0x58 with no payload sends nothing; one set in +0x56 sends a 0xA marker first.
GT_FUNCTION(0x08AE577Cu, func_08AE577C, Void, (Game &game, u32, u32 object, u32 channel, u32 payload)) {
    Frame frame(game, 0x60u);
    const u32 first = call_pointer(game, word(game, object + 0x34u), {object, object, channel, payload}).v0;
    const u32 second = call_pointer(game, word(game, object + 0x34u), {object}).v0;
    const u32 held = u16_at(game, object + 0x58u);
    if (second == 0u) payload = 0u;
    if (((held >> (channel & 31u)) & 1u) != 0u && payload == 0u) {
        return;
    }
    if (((u16_at(game, object + 0x56u) >> (channel & 31u)) & 1u) != 0u) {
        put(game, frame.at(0u), 0xAu);
        put(game, frame.at(4u), channel);
        func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), frame.at(0u));
    }
    const u32 packed = (channel << 24) | first;
    const u32 opcode = payload != 0u ? 5u : 6u;
    put(game, frame.at(0u), opcode);
    if (payload != 0u) {
        put(game, frame.at(0xCu), second << 5);
        put(game, frame.at(8u), first);
    } else {
        put(game, frame.at(8u), 0u);
    }
    put(game, frame.at(4u), packed);
    func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), frame.at(0u));
}

// Queries the object (a0) twice through its method at +0x34 and sends it the command {0xD, a1, 5, second answer}.
GT_FUNCTION(0x08AE5BFCu, func_08AE5BFC, Void, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x50u);
    call_pointer(game, word(game, object + 0x34u), {object, value});
    const u32 answer = call_pointer(game, word(game, object + 0x34u), {object}).v0;
    const u32 id = static_cast<u32>(s16_at(game, object + 0x1Au));
    put(game, frame.at(0u), 0xDu);
    put(game, frame.at(4u), value);
    put(game, frame.at(8u), 5u);
    put(game, frame.at(0xCu), answer);
    func_08AE85E8(game, id, frame.at(0u));
}

// Reads one event from the stream (a0, read function at +0x34): tag, 7-bit-group length and up to 256 data bytes.
// Tag 0x2F sets the end flag (+0x55) and returns 1; tag 0x51 stores the 3-byte tempo / the half at +0x3E at +0x50 and
// returns the tempo; other tags return the first data byte.
GT_FUNCTION(0x08AE5C60u, func_08AE5C60, Void, (Game &game, u32 stream, u32 a1)) {
    Frame frame(game, 0x120u);
    const u32 tag = call_pointer(game, word(game, stream + 0x34u), {stream, a1}).v0;
    u32 length = 0u;
    u32 byte;
    do {
        byte = call_pointer(game, word(game, stream + 0x34u), {stream}).v0;
        length = (length << 7) | (byte & 0x7Fu);
    } while ((byte & 0x80u) != 0u);
    const u32 count = length < 0x101u ? length : 0x100u;
    for (u32 i = 0u; i < count; ++i) {
        put8(game, frame.at(i), call_pointer(game, word(game, stream + 0x34u), {stream}).v0);
    }
    if (tag == 0x2Fu) {
        put8(game, stream + 0x55u, 1u);
        return;
    }
    u32 result = u8_at(game, frame.at(0u));
    if (tag == 0x51u) {
        result = (result << 16) | (u8_at(game, frame.at(1u)) << 8) | u8_at(game, frame.at(2u));
        const s32 division = s16_at(game, stream + 0x3Eu);
        put_float(game, stream + 0x50u, static_cast<float>(signed_of(result)) / static_cast<float>(division));
    }
}

// Stops the voices of the matching groups in the chain at a0+0x1C. a1 = query {kind, key, release}: the group's word +8
// (shifted by 24 unless kind is 6) must equal key; with release set each voice is also freed and its slot set to -1.
GT_FUNCTION(0x08AE7E28u, func_08AE7E28, Word, (Game &game, u32 self, u32 query, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    u32 candidate = word(game, self + 0x1Cu);
    const u32 shift = word(game, query) == 6u ? 0u : 0x18u;
    const u32 release = word(game, query + 8u);
    u32 node = node_or_end_112(game, candidate);
    const u32 key = word(game, query + 4u);
    while (node != 0u) {
        if (static_cast<u32>(s32_at(game, node + 8u) >> shift) == key) {
            for (s32 i = 0; i < s8_at(game, node + 0x36u); ++i) {
                const u32 slot = node + 0x38u + static_cast<u32>(i) * 2u;
                const s32 voice = s16_at(game, slot);
                if (voice < 0) continue;
                func_08AEF874(game, static_cast<u32>(voice), 2u, 0u, 0u);
                if (release != 0u) {
                    func_08AEF1A8(game, static_cast<u32>(s16_at(game, slot)));
                    put16(game, slot, 0xFFFFu);
                }
            }
        }
        candidate = word(game, node + 4u);
        node = node_or_end_112(game, candidate);
    }
    return s32_at(game, candidate + 8u) < 0 ? 1u : 0u;
}

// Sends a 32-bit value (from 0x08ADC094 for the object's kind and record+8) as two halves to every voice of the groups
// whose word +8 equals record+4. a0 = object, a1 = record. Bracketed by 0x08ADC1CC / 0x08ADC230.
GT_FUNCTION(0x08AE8204u, func_08AE8204, Word, (Game &game, u32 self, u32 record)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 span = word(game, record + 8u);
    const u32 group = word(game, record + 4u);
    const u32 kind = static_cast<u32>(s16_at(game, word(game, self + 0x10u) + 0x12u));
    if ((result = func_08ADC1CC(game, kind)) == 0u) return result;
    const u32 handle =
        func_08ADC094(game, static_cast<u32>(s16_at(game, word(game, self + 0x10u) + 0x12u)), span);
    u32 candidate = word(game, self + 0x1Cu);
    u32 node = node_or_end_112(game, candidate);
    while (node != 0u) {
        if (word(game, node + 8u) == group) {
            for (s32 i = 0; i < s8_at(game, node + 0x36u); ++i) {
                const s32 voice = s16_at(game, node + 0x38u + static_cast<u32>(i) * 2u);
                if (voice >= 0) {
                    func_08AEF874(game, static_cast<u32>(voice), 7u, handle >> 16, handle & 0xFFFFu);
                }
            }
        }
        candidate = word(game, node + 4u);
        node = node_or_end_112(game, candidate);
    }
    return func_08ADC230(game, kind);
}

// Sets or clears flag 4 of the word at a0+0xC according to the word at a1+4; when that changes it, sends command 6 with
// that word to every voice of the groups chained at a0+0x1C.
GT_FUNCTION(0x08AE850Cu, func_08AE850C, Word, (Game &game, u32 object, u32 record, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 enabled = word(game, record + 4u);
    const u32 old_flags = word(game, object + 0xCu);
    const u32 new_flags = enabled != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    if (old_flags == new_flags) {
        return old_flags;
    }
    u32 candidate = word(game, object + 0x1Cu);
    put(game, object + 0xCu, new_flags);
    u32 node = node_or_end_112(game, candidate);
    while (node != 0u) {
        for (s32 i = 0; i < s8_at(game, node + 0x36u); ++i) {
            const s32 voice = s16_at(game, node + 0x38u + static_cast<u32>(i) * 2u);
            if (voice >= 0) func_08AEF874(game, static_cast<u32>(voice), 6u, enabled, 0u);
        }
        candidate = word(game, node + 4u);
        node = node_or_end_112(game, candidate);
    }
    return s32_at(game, candidate + 8u) < 0 ? 1u : 0u;
}

// Formats into a local buffer with 0x08AEA178(a0, ...) and stores through a1 (if not null) the value of that text:
// a3 when empty, 0x08B77BFC(text) when it is only signs, dots and class-4 characters, else 0x08AEA0F0(a2, text, a3).
// Returns what 0x08AEA178 returned.
GT_FUNCTION(0x08AEA27Cu, func_08AEA27C, Word, (Game &game, u32 source, u32 out, u32 table, u32 fallback)) {
    Frame frame(game, 0x40u);
    const u32 length = func_08AEA178(game, source, frame.at(0u), 0x20u, 0x08C91D1Cu);
    u32 byte = u8_at(game, frame.at(0u));
    if (byte == 0u) {
        if (out != 0u) put(game, out, fallback);
        return length;
    }
    u32 cursor = frame.at(0u);
    do {
        const s32 letter = static_cast<s8>(byte);
        const u32 letter_class = u8_at(game, 0x08C96BD9u + static_cast<u32>(letter));
        ++cursor;
        if ((letter_class & 4u) == 0u && letter != '-' && letter != '+' && letter != '.') {
            if (out != 0u) {
                const u32 parsed = func_08AEA0F0(game, table, frame.at(0u), fallback);
                put(game, out, parsed);
            }
            return length;
        }
        byte = u8_at(game, cursor);
    } while (byte != 0u);
    if (out != 0u) {
        const u32 number = func_08B77BFC(game, frame.at(0u));
        put(game, out, number);
    }
    return length;
}

// Takes a slot from 0x08C7AB48 for the object (a0) by its code at +0x30 (0x1000 or 0x1001) while that code's count is
// below its limit, stores it at +0x34 and counts it under the semaphore. Returns 1 if it did, else 0.
GT_FUNCTION(0x08AEC6F8u, func_08AEC6F8, Word, (Game &game, u32 self)) {
    const u32 pool = 0x08D41AD0u;
    Frame frame(game, 0x10u);
    func_08AEC800(game, self);
    const s32 code = s16_at(game, self + 0x30u);
    bool available = false;
    if (code == 0x1000) {
        available = s32_at(game, pool + 0x48Cu) < s32_at(game, pool + 0x484u);
    } else if (code == 0x1001) {
        available = s32_at(game, pool + 0x488u) < s32_at(game, pool + 0x480u);
    }
    if (!available) {
        return 0u;
    }
    const u32 slot = call_address(game, 0x08C7AB48u, {static_cast<u32>(code)}).v0;
    if (signed_of(slot) < 0) {
        return 0u;
    }
    put8(game, self + 0x34u, slot);
    call_address(game, 0x08C7AA20u, {word(game, pool + 0x474u), 1u, 0u});
    const s32 counted = s16_at(game, self + 0x30u);
    if (counted == 0x1000) {
        put(game, pool + 0x48Cu, word(game, pool + 0x48Cu) + 1u);
    } else if (counted == 0x1001) {
        put(game, pool + 0x488u, word(game, pool + 0x488u) + 1u);
    }
    call_address(game, 0x08C7AA08u, {word(game, pool + 0x474u), 1u});
    return 1u;
}

// Consumes a1 words of the ring buffer a0: adds a1 to the 64-bit total at +0x60A8, advances the position at +0x2094 by
// a1 * 4 modulo the size at +0x2098 and, under the semaphore at +0x1C, takes a1 * 4 off the fill count at +0x209C.
GT_FUNCTION(0x08AED010u, func_08AED010, Void, (Game &game, u32 self, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 bytes = amount * 4u;
    const u32 position = word(game, self + 0x2094u) + bytes;
    const u32 size = word(game, self + 0x2098u);
    u64 total = static_cast<u64>(word(game, self + 0x60ACu)) << 32 | word(game, self + 0x60A8u);
    total += static_cast<u64>(static_cast<s64>(signed_of(amount)));
    put(game, self + 0x60A8u, static_cast<u32>(total));
    put(game, self + 0x60ACu, static_cast<u32>(total >> 32));
    if (size == 0u) {
        game.rt.unsupported(0x08AED068u, 0x000001CDu, "special? not lowered yet");
        return;
    }
    const u32 semaphore = word(game, self + 0x1Cu);
    put(game, self + 0x2094u, static_cast<u32>(remainder(signed_of(position), signed_of(size))));
    call_address(game, 0x08C7AA20u, {semaphore, 1u, 0u});
    const u32 filled = word(game, self + 0x209Cu);
    const u32 lock = word(game, self + 0x1Cu);
    put(game, self + 0x209Cu, filled - bytes);
    call_address(game, 0x08C7AA08u, {lock, 1u});
}

} // namespace gt::game
