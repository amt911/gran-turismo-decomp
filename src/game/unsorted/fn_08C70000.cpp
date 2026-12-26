// Functions from 08C70000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Ors a1 into the flags at +0xC of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C70034u, func_08C70034, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    const u32 base = self + word(game, table + 0xFFFFFFF4u);
    const u32 flags = word(game, base + 0xCu) | a1;
    put(game, base + 0xCu, flags);
    return self;
}

// func_08C557A8 with other constants:
GT_FUNCTION(0x08C70054u, func_08C70054, Word, (Game &game, u32 self, u32 a1)) {
    const u32 mask = ~a1;
    const u32 base = self + word(game, word(game, self) - 0xCu);
    const u32 state = word(game, base + 0xCu) & mask;
    put(game, base + 0xCu, state);
    return self;
}

GT_FUNCTION(0x08C7030Cu, func_08C7030C, Word, (Game &game, u32 a0)) {
    return func_08C70238(game, a0);
}

// Copies the two-word pair at `pair` into the sub-object at self + first[-3] (first = pair[0]), then calls
// 0x08C54A7C with that sub-object and the third argument.
GT_FUNCTION(0x08C7089Cu, func_08C7089C, Word, (Game &game, u32 self, u32 pair_value, u32 argument_value)) {
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    {
        Frame frame(game, 0x10u);
        put(game, self, first);
        put(game, self + word(game, first - 0xCu), second);
        const u32 inner = self + word(game, word(game, self) - 0xCu);
        return func_08C54A7C(game, inner, argument_value);
    }
}

// Copies the pair {word, word+4} from a1 into the object at a0 + word(a1[0] - 0xC); returns nothing.
GT_FUNCTION(0x08C70988u, func_08C70988, Void, (Game &game, u32 self, u32 src)) {
    const u32 first = word(game, src + 0x0u);
    const u32 second = word(game, src + 0x4u);
    const u32 offset = word(game, first - 0xCu);
    put(game, self + 0x0u, first);
    put(game, self + offset, second);
}

GT_FUNCTION(0x08C709A4u, func_08C709A4, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C709B8(game, a0 + offset);
}

GT_FUNCTION(0x08C709B8u, func_08C709B8, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    put(game, a0, 0x08CDBD94u);
    kept_v1 = 0x08CDB088u;
    answer = a0;
    const u32 next_a0 = a0 + (4u);
    put(game, answer + 4u, kept_v1);
    func_08B6543C(game, next_a0);
}

GT_FUNCTION(0x08C709DCu, func_08C709DC, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C709F0(game, a0 + offset);
}

// Installs the vtables at +0 and +4, constructs the member at +4, then tail-calls the base destructor with self.
GT_FUNCTION(0x08C709F0u, func_08C709F0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDBD94u);
        put(game, self + 4u, 0x08CDB088u);
        func_08B6543C(game, self + 4u);
    }
    func_08B64654(game, self);
}

// Installs a vtable and writes the second word at the offset the vtable gives.
GT_FUNCTION(0x08C70A34u, func_08C70A34, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 value = word(game, a1 + 4u);
    const u32 offset = word(game, table - 12u);
    put(game, self, table);
    put(game, self + offset, value);
    return offset;
}

GT_FUNCTION(0x08C70D24u, func_08C70D24, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C70A50(game, a0, a1);
}

// Picks the unsigned or signed form of a short by the stream base flags and formats it.
GT_FUNCTION(0x08C70D2Cu, func_08C70D2C, Word, (Game &game, u32 stream, u32 a1)) {
    const u32 wide = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
    const u32 vtable = word(game, stream);
    const u32 base = stream + word(game, vtable - 0xCu);
    const u32 flags = word(game, base + 0xCu);
    const u32 mode = flags & 0x4Au;
    const bool as_unsigned = mode == 0x40u || mode == 0x8u;
    return func_08C70A50(game, stream, as_unsigned ? (wide & 0xFFFFu) : wide);
}

GT_FUNCTION(0x08C70FD8u, func_08C70FD8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C70D64(game, a0, a1);
}

GT_FUNCTION(0x08C70FE0u, func_08C70FE0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C70D64(game, a0, a1 & 0xFFFFu);
}

// 0x08C71F74 (a0 = the stream object (iostream-like virtual base at its vtable[-3]), a1 = a value; v0 = a0): after 0x08C70314(&sentry, stream) the byte at frame + 0
// says whether the stream was ready; the second frame word is the stream the sentry works on. Ready with a value: 0x08B6065C(value, [base + 0x78]) = 0 sets error
// bits 4; ready without one, or not ready with none, sets bit 1; both go through 0x08C54CFC(base, bits | [base + 0x14]). When the flag word at base + 0xC has
// the bit 0x2000 and 0x08B62318() answers 0, the virtual +0x18 of the object at [sentry stream base + 0x78] runs and an answer of -1 sets bit 1 the same way.
GT_FUNCTION(0x08C71F74u, func_08C71F74, Word, (Game &game, u32 stream, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const auto virtual_base = [&](u32 object) { return object + word(game, word(game, object) - 0xCu); };
    func_08C70314(game, frame.at(0u), stream);
    const bool ready = u8_at(game, frame.at(0u)) != 0u;
    u32 error_bits = 0u;
    bool failed = false;
    if (ready) {
        if (value == 0u) {
            error_bits = 1u;
            failed = true;
        } else if (func_08B6065C(game, value, word(game, virtual_base(stream) + 0x78u)) == 0u) {
            error_bits = 4u;
            failed = true;
        }
    } else if (value == 0u) {
        error_bits = 1u;
        failed = true;
    }
    result = stream;
    if (failed) {
        const u32 base = virtual_base(stream);
        func_08C54CFC(game, base, error_bits | word(game, base + 0x14u));
        result = stream;
    }
    const u32 sentry_stream = word(game, frame.at(4u));
    if ((word(game, virtual_base(sentry_stream) + 0xCu) & 0x2000u) == 0u) return result;
    if (func_08B62318(game) != 0u) {
        return stream;
    }
    const u32 target = word(game, virtual_base(word(game, frame.at(4u))) + 0x78u);
    if (target == 0u) {
        return stream;
    }
    if (call_pointer(game, word(game, word(game, target) + 0x18u), {target}).v0 == 0xFFFFFFFFu) {
        const u32 base = virtual_base(word(game, frame.at(4u)));
        func_08C54CFC(game, base, word(game, base + 0x14u) | 1u);
    }
    return stream;
}

// 0x08C501D8: j 0x08C50034; nop
// 0x08C723C0: j 0x08C72194; addu a1, zero, zero
GT_FUNCTION(0x08C723C0u, func_08C723C0, Word, (Game &game, u32 a0)) {
    return func_08C72194(game, a0, 0x0u);
}

// ---- 0x08C723C8: 0x08C5477C(this + *(vtable - 0xC), 0xA); 0x08C72194(this, that); tail 0x08C7030C(that). ----
GT_FUNCTION(0x08C723C8u, func_08C723C8, Word, (Game &game, u32 self)) {
    const u32 vtable = word(game, self);
    const u32 offset = word(game, vtable - 0xCu);
    u32 second;
    {
        Frame frame(game, 0x10u);
        const u32 first = func_08C5477C(game, self + offset, 0xAu);
        second = func_08C72194(game, self, first);
    }
    return func_08C7030C(game, second);
}

GT_FUNCTION(0x08C72BD4u, func_08C72BD4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C728CC(game, a0, a1);
}

GT_FUNCTION(0x08C72BDCu, func_08C72BDC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C728CC(game, a0, a1);
}

GT_FUNCTION(0x08C72BE4u, func_08C72BE4, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDBDF0u);
    func_08B5D34C(game, a0 + 28u);
}

GT_FUNCTION(0x08C72BF8u, func_08C72BF8, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CDBDF0u);
    func_08B5D34C(game, a0 + 28u);
}

GT_FUNCTION(0x08C72C0Cu, func_08C72C0C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBDF0u);
    {
        Frame frame(game, 0x10u);
        func_08B5D34C(game, self + 0x1Cu);
    }
    func_08B64654(game, self);
}

// 0x08C72C44 (a0 = object, a1): func_08B5C450(a0, a1 + 0x1C) runs, then v0 = a0.
GT_FUNCTION(0x08C72C44u, func_08C72C44, Word, (Game &game, u32 self, u32 a1)) {
    u32 second = a1 + 0x1Cu;
    Frame frame(game, 0x10u);
    func_08B5C450(game, self, second);
    return self;
}

GT_FUNCTION(0x08C72C70u, func_08C72C70, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0xCu);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

// 0x08C72CF8 (a0 = destination, a1 = pointer to the object whose virtual +0x14 runs, a2 = an 8-word descriptor): the descriptor
// is copied to the stack at sp, the virtual gets (sp + 0x20, a1, sp) and the words it leaves at sp+0x20..0x3C are copied to the
// destination's +0..+0x1C; v0 = the destination.
GT_FUNCTION(0x08C72CF8u, func_08C72CF8, Word, (Game &game, u32 destination, u32 holder, u32 descriptor)) {
    Frame frame(game, 0x50u);
    const u32 object = word(game, holder);
    u32 values[8];
    for (u32 index = 0u; index < 8u; ++index) {
        values[index] = word(game, descriptor + index * 4u);
        put(game, frame.at(index * 4u), values[index]);
    }
    low_word_before(game, values[0]); call_address(game, word(game, object + 0x14u), {frame.at(0x20u), holder, frame.at(0u)});
    u32 output[8];
    for (u32 index = 0u; index < 8u; ++index) output[index] = word(game, frame.at(0x20u + index * 4u));
    for (u32 index = 0u; index < 8u; ++index) put(game, destination + index * 4u, output[index]);
    return destination;
}

GT_FUNCTION(0x08C72DB0u, func_08C72DB0, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x18u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C72DC4u, func_08C72DC4, Word, (Game &game, u32 self)) {
    return word(game, self + 8u);
}

GT_FUNCTION(0x08C72DCCu, func_08C72DCC, Word, (Game &game, u32 self)) {
    return word(game, self + 12u);
}

// Adds a1 to the field at +8.
GT_FUNCTION(0x08C72DD4u, func_08C72DD4, Word, (Game &game, u32 object, u32 a1)) {
    const u32 value = word(game, object + 0x8u) + a1;
    put(game, object + 0x8u, value);
    return value;
}

GT_FUNCTION(0x08C72DE4u, func_08C72DE4, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x20u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

GT_FUNCTION(0x08C72DF8u, func_08C72DF8, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

GT_FUNCTION(0x08C72E00u, func_08C72E00, Word, (Game &game, u32 self)) {
    return word(game, self + 24u);
}

GT_FUNCTION(0x08C72E08u, func_08C72E08, Word, (Game &game, u32 self)) {
    return word(game, self + 20u);
}

// Adds a1 to the word at self+0x14; returns the sum.
GT_FUNCTION(0x08C72E10u, func_08C72E10, Word, (Game &game, u32 self, u32 a1)) {
    const u32 sum = word(game, self + 0x14u) + a1;
    put(game, self + 0x14u, sum);
    return sum;
}

GT_FUNCTION(0x08C72E20u, func_08C72E20, Word, (Game &game, u32 a0)) {
    const u32 vtable = word(game, a0);
    const u32 method = word(game, vtable + 0x30u);
    low_word_before(game, method);
    return call_pointer(game, method, {a0}).v0;
}

// Constructor: vtable, six zero words, then the member at +0x1C.
GT_FUNCTION(0x08C72E34u, func_08C72E34, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBDF0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    func_08B5E0EC(game, self + 0x1Cu);
}

// func_08C72E34 with other constants:
GT_FUNCTION(0x08C72E64u, func_08C72E64, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDBDF0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    func_08B5E0EC(game, self + 0x1Cu);
}

GT_FUNCTION(0x08C72E94u, func_08C72E94, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    put(game, a0 + 0xCu, a3);
    put(game, a0 + 0x4u, a1);
    put(game, a0 + 0x8u, a2);
}

GT_FUNCTION(0x08C72EA4u, func_08C72EA4, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

// Initialises three fields.
GT_FUNCTION(0x08C72EACu, func_08C72EAC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    put(game, object + 0x18u, a2);
    put(game, object + 0x10u, a1);
    put(game, object + 0x14u, a1);
}

GT_FUNCTION(0x08C72EBCu, func_08C72EBC, Void, (Game &)) {
}

GT_FUNCTION(0x08C72EC4u, func_08C72EC4, Word, (Game &, u32 first)) {
    return first;
}

// Initialises the record: two -1 words and six zeros; returns it.
GT_FUNCTION(0x08C72ECCu, func_08C72ECC, Word, (Game &game, u32 self)) {
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    return self;
}

GT_FUNCTION(0x08C72EFCu, func_08C72EFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C72F04u, func_08C72F04, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C72F0Cu, func_08C72F0C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Copy constructor: copies the fields, then tail-calls the member copy at +0x1C.
GT_FUNCTION(0x08C72F14u, func_08C72F14, Word, (Game &game, u32 self, u32 source)) {
    const u32 last = word(game, source + 0x14u);
    const u32 first = word(game, source + 4u);
    const u32 second = word(game, source + 8u);
    put(game, self + 0x14u, last);
    const u32 third = word(game, source + 0xCu);
    const u32 fourth = word(game, source + 0x10u);
    const u32 fifth = word(game, source + 0x14u);
    put(game, self, 0x08CDBDF0u);
    put(game, self + 4u, first);
    put(game, self + 8u, second);
    put(game, self + 0xCu, third);
    put(game, self + 0x10u, fourth);
    put(game, self + 0x18u, fifth);
    return func_08B5C450(game, self + 0x1Cu, source + 0x1Cu);
}

// func_08C72F14 with other constants:
GT_FUNCTION(0x08C72F60u, func_08C72F60, Word, (Game &game, u32 self, u32 source)) {
    const u32 last = word(game, source + 0x14u);
    const u32 first = word(game, source + 4u);
    const u32 second = word(game, source + 8u);
    put(game, self + 0x14u, last);
    const u32 third = word(game, source + 0xCu);
    const u32 fourth = word(game, source + 0x10u);
    const u32 fifth = word(game, source + 0x14u);
    put(game, self, 0x08CDBDF0u);
    put(game, self + 4u, first);
    put(game, self + 8u, second);
    put(game, self + 0xCu, third);
    put(game, self + 0x10u, fourth);
    put(game, self + 0x18u, fifth);
    return func_08B5C450(game, self + 0x1Cu, source + 0x1Cu);
}

GT_FUNCTION(0x08C72FACu, func_08C72FAC, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08C72FB4u, func_08C72FB4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C72FBCu, func_08C72FBC, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Next byte of a buffered stream; the virtual refill (slot +0x28) when it is empty.
GT_FUNCTION(0x08C7303Cu, func_08C7303C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const u32 cursor = word(game, self + 0x8u);
    if (cursor < word(game, self + 0xCu)) {
        result = u8_at(game, cursor);
        put(game, self + 0x8u, cursor + 1u);
        return result;
    }
    const u32 vtable = word(game, self);
    const u32 method = word(game, vtable + 0x28u);
    low_word_before(game, method);
    return call_pointer(game, method, {self, cursor, cursor + 1u}).v0;
}

// Pops one byte from a buffered stack, or asks the virtual refill when empty.
GT_FUNCTION(0x08C730E4u, func_08C730E4, Word, (Game &game, u32 self)) {
    const u32 top = word(game, self + 0x8u);
    const u32 bottom = word(game, self + 0x4u);
    if (bottom < top) {
        put(game, self + 0x8u, top - 1u);
        return u8_at(game, top - 1u);
    }
    const u32 vtable = word(game, self);
    const u32 target = word(game, vtable + 0x2Cu);
    low_word_before(game, target);
    return call_pointer(game, target, {self, 0xFFFFFFFFu, top, top - 1u}).v0;
}

// Writes one byte to a buffered stream, or calls the virtual overflow when full.
GT_FUNCTION(0x08C7311Cu, func_08C7311C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 at = word(game, self + 0x14u);
    const u32 end = word(game, self + 0x18u);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
    if (at < end) {
        put8(game, at, static_cast<u8>(character));
        const u32 next = word(game, self + 0x14u) + 1u;
        put(game, self + 0x14u, next);
        return character & 0xFFu;
    }
    const u32 vtable = word(game, self);
    const u32 target = word(game, vtable + 0x34u);
    low_word_before(game, target);
    return call_pointer(game, target, {self, character & 0xFFu}).v0;
}

// func_08C72ECC with other constants:
GT_FUNCTION(0x08C7324Cu, func_08C7324C, Word, (Game &game, u32 self)) {
    put(game, self, 0xFFFFFFFFu);
    put(game, self + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset < 0x20u; offset += 4u) put(game, self + offset, 0u);
    return self;
}

GT_FUNCTION(0x08C73484u, func_08C73484, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// Stores a1 and returns it.
GT_FUNCTION(0x08C7348Cu, func_08C7348C, Word, (Game &game, u32 a0, u32 value)) {
    put(game, a0, value);
    return value;
}

// The top bit of the field at +8.
GT_FUNCTION(0x08C73498u, func_08C73498, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x8u) >> 31;
}

// The constant 0x3FFFFFFC.
GT_FUNCTION(0x08C734A4u, func_08C734A4, Word, (Game &)) {
    return 0x3FFFFFFCu;
}

// func_088E77B4 with other constants:
GT_FUNCTION(0x08C734B0u, func_08C734B0, Word, (Game &game, u32 a0)) {
    return (static_cast<s32>(word(game, a0 + 0x8u)) > 0) ? 1u : 0u;
}

GT_FUNCTION(0x08C734BCu, func_08C734BC, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x08C734C4u, func_08C734C4, Word, (Game &game, u32 a0)) {
    put(game, a0 + 0x8u, 4294967295u);
    return 4294967295u;
}

GT_FUNCTION(0x08C734D0u, func_08C734D0, Word, (Game &)) {
    return 0x08D77498u;
}

GT_FUNCTION(0x08C734DCu, func_08C734DC, Void, (Game &game, u32 self)) {
    put(game, self + 8u, 0u);
}

GT_FUNCTION(0x08C734E4u, func_08C734E4, Word, (Game &game, u32 self)) {
    return word(game, self) + static_cast<std::uint32_t>(-12);
}

// The first word plus a1.
GT_FUNCTION(0x08C734F0u, func_08C734F0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 base = word(game, a0);
    return base + a1;
}

GT_FUNCTION(0x08C734FCu, func_08C734FC, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08C73504u, func_08C73504, Word, (Game &game, u32 self)) {
    return word(game, self);
}

GT_FUNCTION(0x08C7350Cu, func_08C7350C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08C73518u, func_08C73518, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 0xFFFFFFF4u);
}

GT_FUNCTION(0x08C73524u, func_08C73524, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 0xFFFFFFF8u);
}

// Characters left after the position, at most the count asked for.
GT_FUNCTION(0x08C73564u, func_08C73564, Word, (Game &game, u32 a0, u32 a1, u32 wanted)) {
    const u32 data = word(game, a0);
    const u32 left = word(game, data - 0xCu) - a1;
    const bool shorter = wanted < left;
    return shorter ? wanted : left;
}

// The object adjusted by the offset stored 12 bytes before its vtable.
GT_FUNCTION(0x08C7357Cu, func_08C7357C, Word, (Game &game, u32 a0)) {
    const u32 table = word(game, a0);
    return table + word(game, table - 0xCu);
}

// True when the word 12 bytes before the table is zero.
GT_FUNCTION(0x08C7358Cu, func_08C7358C, Word, (Game &game, u32 a0)) {
    const u32 table = word(game, a0);
    return word(game, table - 0xCu) < 1u ? 1u : 0u;
}

// func_08B6278C with other constants:
GT_FUNCTION(0x08C73730u, func_08C73730, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 left = word(game, a0 + 0x0u);
    const u32 right = word(game, a1 + 0x0u);
    return left == right ? 1u : 0u;
}

GT_FUNCTION(0x08C73744u, func_08C73744, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 left = word(game, a0 + 0x0u);
    const u32 right = word(game, a1 + 0x0u);
    return left == right ? 1u : 0u;
}

// Copies one byte for a length of 1, else jumps to the general copy.
GT_FUNCTION(0x08C73758u, func_08C73758, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    if (a2 != 1u) {
        return gt_libc_memcpy(game, a0, a1, a2);
    }
    const u32 byte = u8_at(game, a1);
    put8(game, a0, static_cast<u8>(byte));
    return byte;
}

// Copies the byte at a1 to a0 when a2 == 1, else tail-calls func_08B79BAC.
GT_FUNCTION(0x08C73774u, func_08C73774, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    if (a2 == 1u) {
        const u32 value = u8_at(game, a1);
        put8(game, self, value);
        return value;
    }
    return gt_libc_memmove(game, self, a1, a2);
}

GT_FUNCTION(0x08C737B8u, func_08C737B8, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// Returns *(word at self) + the word at that address - 0xC.
GT_FUNCTION(0x08C737C0u, func_08C737C0, Word, (Game &game, u32 a0)) {
    const u32 base = word(game, a0 + 0x0u);
    return base + word(game, base - 0xCu);
}

// find_last_of(c, pos) over a copy-on-write string.
GT_FUNCTION(0x08C737D0u, func_08C737D0, Word, (Game &game, u32 a0, u32 a1, u32 position)) {
    const u32 data = word(game, a0);
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(a1);
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        for (u32 index = last + 1u; index != 0u; --index) {
            if (s8_at(game, data + index - 1u) == wanted) {
                result = index - 1u;
                break;
            }
        }
    }
    return result;
}

// find_last_not_of(c, pos) over a copy-on-write string.
GT_FUNCTION(0x08C7388Cu, func_08C7388C, Word, (Game &game, u32 a0, u32 a1, u32 position)) {
    const u32 data = word(game, a0);
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(a1);
    u32 result = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (position < last) last = position;
        u32 at = data + last;
        u32 done = 0u;
        do {
            if (s8_at(game, at) != wanted) {
                result = last - done;
                break;
            }
            --at;
            ++done;
        } while (done != last + 1u);
    }
    return result;
}

GT_FUNCTION(0x08C738DCu, func_08C738DC, Word, (Game &)) {
    return 0x08D77498u;
}

// True when the address lies outside the string's buffer.
GT_FUNCTION(0x08C738E8u, func_08C738E8, Word, (Game &game, u32 a0, u32 address)) {
    const u32 data = word(game, a0);
    u32 outside = 0u;
    if (address < data || data + word(game, data - 0xCu) < address) outside = 1u;
    return outside;
}

GT_FUNCTION(0x08C73918u, func_08C73918, Word, (Game &game, u32 self)) {
    return word(game, self);
}

// 0x08C73920 (a0 = string, a1 / a3 = the two arguments of 0x08B36170, a2 = the start position): walks backwards from
// min(a2, length - a3) (the length is the word at data - 0xC) while 0x08B36170(data + position, a1, a3) answers non-zero,
// and answers the position where it answers 0, or -1 when a3 is longer than the string or the walk runs out.
GT_FUNCTION(0x08C73920u, func_08C73920, Word, (Game &game, u32 self, u32 other, u32 position, u32 count)) {
    Frame frame(game, 0x40u);
    const u32 data = word(game, self);
    const u32 length = word(game, data - 0xCu);
    if (length < count) {
        return 0xFFFFFFFFu;
    }
    const u32 last = length - count;
    put(game, frame.at(0x10u), position);
    put(game, frame.at(0u), last);
    const u32 start = position < last ? position : last;  // `movz $v0, $sp, $a2`: the frame word unless a2 is below it
    put(game, frame.at(0x10u), start);
    u32 current = word(game, frame.at(0x10u));  // `lw $s0, 0x10($sp)`: the position is lived in the frame
    for (;;) {
        if (gt_libc_memcmp(game, data + current, other, count) == 0u) break;
        const u32 next = current - 1u;
        put(game, frame.at(0x10u), next);
        current = word(game, frame.at(0x10u));
        if (current == 0xFFFFFFFFu) break;
    }
    return current;
}

// Three-way comparison of two copy-on-write strings.
GT_FUNCTION(0x08C739D0u, func_08C739D0, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x20u);
    const u32 left = word(game, a0);
    const u32 right = word(game, a1);
    const u32 left_length = word(game, left - 0xCu);
    const u32 right_length = word(game, right - 0xCu);
    put(game, frame.at(0u), left_length);
    const u32 shorter = right_length < left_length ? frame.at(4u) : frame.at(0u);
    put(game, frame.at(4u), right_length);
    u32 result = gt_libc_memcmp(game, left, right, word(game, shorter));
    if (result == 0u) result = left_length - right_length;
    return result;
}

// 0x08C73A98 (a0 = string, a1 = the string 0x08B79998 gets, a2 = the first position, a3 = its third argument): when the
// count is non-zero and the position is below the length (the word at data - 0xC), tests the signed byte at data + position
// forward until 0x08B79998 answers non-zero, and answers that position, else -1. A zero count answers -1 before the data
// word is read at all: dereferencing a0 first walked the arena at +0 (the earlier draft faulted at address 0).
GT_FUNCTION(0x08C73A98u, func_08C73A98, Word, (Game &game, u32 self, u32 other, u32 position, u32 count)) {
    Frame frame(game, 0x20u);
    if (count == 0u) {
        return 0xFFFFFFFFu;
    }
    u32 data = word(game, self);
    while (position < word(game, data - 0xCu)) {
        const u32 character = static_cast<u32>(s8_at(game, data + position));
        if (func_08B79998(game, other, character, count) != 0u) {
            return position;
        }
        data = word(game, self);
        ++position;
    }
    return 0xFFFFFFFFu;
}

// 0x08C73CA4: calls 0x08B35F60(a1, a1, a2), then tail-calls 0x08C735D0(a0, a1, a2, result) with the caller's own arguments.
GT_FUNCTION(0x08C73CA4u, func_08C73CA4, Word, (Game &game, u32 self, u32 first, u32 third)) {
    u32 derived = 0u;
    {
        Frame frame(game, 0x10u);
        derived = gt_libc_strlen(game, first);
    }
    return func_08C735D0(game, self, first, third, derived);
}

// 0x08C73CF4: v0 = lookup(a1) becomes the fourth argument of the tail call (a0, a1, a2 pass through).
GT_FUNCTION(0x08C73CF4u, func_08C73CF4, Word, (Game &game, u32 self, u32 key, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return func_08C73920(game, self, key, third, answer);
}

// 0x08C73D44: the same shape as 0x08C73CF4, a different tail target.
GT_FUNCTION(0x08C73D44u, func_08C73D44, Word, (Game &game, u32 self, u32 key, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return func_08C73A98(game, self, key, third, answer);
}

// 0x08C73D94: the same shape as 0x08C73CF4, a different tail target.
GT_FUNCTION(0x08C73D94u, func_08C73D94, Word, (Game &game, u32 self, u32 key, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 answer = gt_libc_strlen(game, key);
    frame.close();
    return func_08C73B40(game, self, key, third, answer);
}

// 0x08C73DE4 (a0 = string object, a1 = needle, a2 = position): v0 = needle's length, then the search tail call
// 0x08C73C00(this, needle, position, length). The tail target answers v0.
GT_FUNCTION(0x08C73DE4u, func_08C73DE4, Word, (Game &game, u32 self, u32 needle, u32 position)) {
    u32 length;
    {
        Frame frame(game, 0x10u);
        length = gt_libc_strlen(game, needle);
    }
    return func_08C73C00(game, self, needle, position, length);
}

// 0x08C73E34: the same shape as 0x08C73DE4, searching backwards (tail call 0x08C7366C).
GT_FUNCTION(0x08C73E34u, func_08C73E34, Word, (Game &game, u32 self, u32 needle, u32 position)) {
    u32 length;
    {
        Frame frame(game, 0x10u);
        length = gt_libc_strlen(game, needle);
    }
    return func_08C7366C(game, self, needle, position, length);
}

// Copies one word and returns the destination.
GT_FUNCTION(0x08C73F3Cu, func_08C73F3C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 value = word(game, a1);
    put(game, self, value);
    return self;
}

// Sets the length of a string and writes the terminator.
GT_FUNCTION(0x08C73F64u, func_08C73F64, Word, (Game &game, u32 self, u32 length)) {
    const u8 terminator = u8_at(game, 0x08CDBE28u);
    const u32 end = self + length;
    put(game, self + 8u, 0u);
    put(game, self, length);
    put8(game, end + 0xCu, terminator);
    return end;
}

} // namespace gt::game
