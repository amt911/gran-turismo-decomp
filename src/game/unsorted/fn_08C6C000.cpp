// Functions from 08C6C000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C6C51Cu, func_08C6C51C, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, word(game, first));
    put(game, sp + 0x14u, word(game, first + 4u));
    put(game, sp + 8u, word(game, second));
    put(game, sp + 0xCu, word(game, second + 4u));
    return static_cast<u32>(func_08C6B8FC(game, self, sp + 0x10u, sp + 8u, a3, a4, a5));
}

GT_FUNCTION(0x08C6D258u, func_08C6D258, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, word(game, first));
    put(game, sp + 0x14u, word(game, first + 4u));
    put(game, sp + 8u, word(game, second));
    put(game, sp + 0xCu, word(game, second + 4u));
    return static_cast<u32>(func_08C6C56C(game, self, sp + 0x10u, sp + 8u, a3, a4, a5));
}

GT_FUNCTION(0x08C6E03Cu, func_08C6E03C, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, word(game, first));
    put(game, sp + 0x14u, word(game, first + 4u));
    put(game, sp + 8u, word(game, second));
    put(game, sp + 0xCu, word(game, second + 4u));
    return static_cast<u32>(func_08C6D2A8(game, self, sp + 0x10u, sp + 8u, a3, a4, a5));
}

// 0x08C6F4DC (a0 = object, a1 = an argument): 0x08C5477C(a0 + word(*a0 - 0xC), 0xA) then the tail call
// 0x08B5F7EC(a0, a1, that result).
GT_FUNCTION(0x08C6F4DCu, func_08C6F4DC, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 adjust = word(game, word(game, self) - 0xCu);
    const u32 answer = func_08C5477C(game, self + adjust, 0xAu);
    frame.close();
    return func_08B5F7EC(game, self, argument_value, answer);
}

GT_FUNCTION(0x08C6F528u, func_08C6F528, Word, (Game &game, u32 self)) {
    return word(game, self + 32u);
}

GT_FUNCTION(0x08C6F55Cu, func_08C6F55C, Word, (Game &game, u32 self)) {
    return func_08B7807C(game, word(game, self + 0x00000020u));
}

GT_FUNCTION(0x08C6F628u, func_08C6F628, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBDF0u);
    {
        Frame frame(game, 0x10u);
        func_08B5D34C(game, self + 0x1Cu);
    }
    func_08B64654(game, self);
}

// 0x08C6F78C: a1 is the index to use, or -1 to take the one at a0+0x24 (and if that is -1 too the call is skipped and v0 = v1 = -1).
// Otherwise 0x08B7EF8C(index, a0+0x20) runs and its v0 comes back in v0 and in v1; a0+0x24 is then set to -1.
GT_FUNCTION(0x08C6F78Cu, func_08C6F78C, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    if (index == 0xFFFFFFFFu) {
        index = word(game, object + 0x24u);
        if (index == 0xFFFFFFFFu) {
            put(game, object + 0x24u, 0xFFFFFFFFu);
            return 0xFFFFFFFFu;
        }
    }
    const u32 result = func_08B7EF8C(game, index, word(game, object + 0x20u));
    put(game, object + 0x24u, 0xFFFFFFFFu);
    return result;
}

// ---------------------------------------------------------------------------------------------------
// 0x08C6FA80 (a0 = string object, a1 = sink): decode the object's stream into the sink in 0x80-byte writes.
// 0x08C55FDC(frame) probes the object; a zero byte returns early with the +0x14 flag or-ed with 4. Otherwise
// 0x08C74B68(sink, 0, object's most-derived offset, 0) resets the sink and the object's header (self + the offset
// word at -0xC of its first word) gives the byte limit at +8 (below one becomes 0x3FFFFFFC) and the conversion
// table through 0x08B5C450 / 0x08B64C80 / 0x08B5D34C. Codes come from the stream at word(header+0x78): its buffer
// [word(+8), word(+0xC)) answers `lbu`, a run-out asks its virtual 0x24 (and 0x28 when the read byte's cursor runs
// out). A code the table marks with bit 3 stops the run; codes are collected in the 0x80-byte buffer and written
// with 0x08C75AF8 when full or at the end. The last code read (0xFFFFFFFF at the end) then picks the tail flag
// (2 when the stream ended, 0 otherwise) that 0x08C54CFC sets on +0x14 — with 4 as well when nothing was consumed.
// v0 = the object.
GT_FUNCTION(0x08C6FA80u, func_08C6FA80, Word, (Game &game, u32 self, u32 sink)) {
    Frame frame(game, 0xC0u);
    const u32 buffer = frame.at(8u);
    func_08C55FDC(game, frame.at(0u), self, 0u);
    if (u8_at(game, frame.at(0u)) == 0u) {
        const u32 early = self + word(game, word(game, self) - 0xCu);
        func_08C54CFC(game, early, word(game, early + 0x14u) | 4u);
        return self;
    }
    func_08C74B68(game, sink, 0u, word(game, word(game, sink) - 0xCu), 0u);
    const u32 header = self + word(game, word(game, self) - 0xCu);
    const s32 declared = signed_of(word(game, header + 8u));
    const u32 limit = declared < 1 ? 0x3FFFFFFCu : static_cast<u32>(declared);
    func_08B5C450(game, frame.at(4u), header + 0x6Cu);
    const u32 table = func_08B64C80(game, frame.at(4u));
    func_08B5D34C(game, frame.at(4u));
    const u32 stream = word(game, self + word(game, word(game, self) - 0xCu) + 0x78u);
    const auto marked = [&](u32 code) { return (u8_at(game, word(game, table + 0x18u) + (code & 0xFFu)) & 8u) != 0u; };
    const auto next_code = [&](u32 slot) {
        const u32 cursor = word(game, stream + 8u);
        return cursor < word(game, stream + 0xCu) ? u8_at(game, cursor) : call_virtual(game, stream, slot, {stream}).v0;
    };
    u32 code = next_code(0x24u);
    u32 consumed = 0u;
    u32 stored = 0u;
    if (limit != 0u && code != 0xFFFFFFFFu && !marked(code)) {
        put8(game, buffer, code);
        stored = 1u;
        for (;;) {
            // One code: the cursor advances (the byte just read decides which path answered) and the next code is
            // peeked; a run-out asks the stream's virtual 0x28 first.
            const u32 cursor = word(game, stream + 8u);
            if (cursor < word(game, stream + 0xCu)) {
                ++consumed;
                const u32 byte = u8_at(game, cursor);
                put(game, stream + 8u, cursor + 1u);
                code = byte + 1u != 0u ? next_code(0x24u) : 0xFFFFFFFFu;
            } else {
                code = call_virtual(game, stream, 0x28u, {stream}).v0 + 1u != 0u
                           ? next_code(0x24u)
                           : 0xFFFFFFFFu;
            }
            if (consumed >= limit) break;
            if (code == 0xFFFFFFFFu) break;
            if (marked(code)) break;
            if (stored == 0x80u) {
                func_08C75AF8(game, sink, buffer, 0x80u);
                stored = 0u;
            }
            put8(game, buffer + stored, code);
            ++stored;
        }
    }
    func_08C75AF8(game, sink, buffer, stored);
    const u32 flag = ~code != 0u ? 0u : 2u;
    const u32 tail = self + word(game, word(game, self) - 0xCu);
    put(game, tail + 8u, 0u);
    if (consumed == 0u) (void)func_08C54CFC(game, tail, word(game, tail + 0x14u) | (flag | 4u));
    else if (flag != 0u) (void)func_08C54CFC(game, tail, word(game, tail + 0x14u) | flag);
    return self;
}

// Constructor: stores vtable 0x08CDBDF0, zeroes +4..+0x18, calls 0x08B5E0EC on a0 + 0x1C, then sets vtable 0x08CDBD28,
// the word at +0x24 to -1 and the word at +0x20 to a1.
GT_FUNCTION(0x08C6FD74u, func_08C6FD74, Void, (Game &game, u32 self, u32 arg)) {
    const Frame frame(game, 0x10u);
    put(game, self + 0x0u, 0x08CDBDF0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    func_08B5E0EC(game, self + 0x1Cu);
    put(game, self + 0x24u, 0xFFFFFFFFu);
    put(game, self + 0x0u, 0x08CDBD28u);
    put(game, self + 0x20u, arg);
}

// func_08C6FDE4: the record at a0 is set up (vtable, zeroed words), a base call on a0+0x1C, then its vtable and fields.
GT_FUNCTION(0x08C6FDE4u, func_08C6FDE4, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDBDF0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    func_08B5E0EC(game, self + 0x1Cu);
    put(game, self + 0x24u, 0xFFFFFFFFu);
    put(game, self, 0x08CDBD28u);
    put(game, self + 0x20u, a1);
    return 0x08CDBD28u;
}

GT_FUNCTION(0x08C6FE54u, func_08C6FE54, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDBDF0u);
    func_08B5D34C(game, a0 + 28u);
}

GT_FUNCTION(0x08C6FE74u, func_08C6FE74, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, self);
        low_word_before(game, table); call_address(game, a1, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C6FEDCu, func_08C6FEDC, Word, (Game &game, u32 self)) {
    return u8_at(game, self);
}

// Stores a1 at +4 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C6FF50u, func_08C6FF50, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    const u32 base = self + word(game, table + 0xFFFFFFF4u);
    put(game, base + 0x4u, a1);
    return self;
}

// Stores a1 at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C6FF68u, func_08C6FF68, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    const u32 base = self + word(game, table + 0xFFFFFFF4u);
    put(game, base + 0x8u, a1);
    return self;
}

// func_08C5573C with other constants:
GT_FUNCTION(0x08C6FFE8u, func_08C6FFE8, Word, (Game &game, u32 stream, u32 base)) {
    const u32 ios = stream + word(game, word(game, stream) - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    put(game, ios + 0xCu, (word(game, ios + 0xCu) & 0xFFFFFFB5u) | bits);
    return stream;
}

} // namespace gt::game
