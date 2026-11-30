// Batch 473 (main session): two script-native functions of the Adhoc bridge, structured C from tools.disasm.
// Both are the same body compiled with different constants (descriptor table offsets, argument count, output slot and
// frame size), so the body is written once and parameterised; the two wrappers at the bottom are the originals.
//
// What the body does, from the asm (all offsets are the 0x08C5E4B0 variant's):
//  * It reserves a slot from the script engine (0x08B5C2B0 on the 0x08D77478 table), looks the slot up in the member
//    table at object+0x6C (else 0x08B5A9FC, which throws), reads the entry's descriptor (entry+8) and copies
//    `count` words of it (descriptor+0x48 / descriptor+0x94) into the frame.
//  * 0x08C5C4B4 (a 495-instruction parser, not decompiled yet) gets the two argument pairs (a1/a2), the object, the
//    error-flag word (t0) and the copied table, and returns a pair (v0, v1) plus an index at the frame word a3 points
//    to. The frame slots it writes through a1/a2 are re-stored with the results, as the original does.
//  * The pair is reduced to two "characters" (0xFFFFFFFF = none): if the flag word is zero and both are in the wrong
//    state, the text at table+4*index is walked against the streams (descriptor+0x2C / descriptor+0x64 is copied into
//    the frame again first); otherwise the pair is used directly.
//  * The tail reads one more character from each stream and sets bit 1 of the flag word when the two disagree about
//    being spent, then returns the value pair in v0/v1.
//
// Branches no input reaches: the original's second text walk (0x08C5E8F0-0x08C5EA08) only runs when the second
// strlen of the same text is larger than the first one, i.e. when a callee of the character read in between changed
// the text. It is kept here (it is two stream reads, a matching loop and the stream's scroll/consume operations).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_473 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// Sign-extended low byte, as `seb`.
inline s32 signed_byte(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }

// One character from a script stream: { object at +0 whose virtual slot 0x24 answers when the cursor is spent,
// cursor at +8, end at +0xC }. The byte is unsigned (`lbu`); -1 means the stream is spent.
u32 stream_byte(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 cursor = word(rt, stream + 8u);
    if (cursor < word(rt, stream + 0xCu)) return rt.memory().load8(cursor);
    return call_indirect(rt, ctx, word(rt, word(rt, stream) + 0x24u), {stream});
}

struct NativeShape {
    u32 frame_size;    // the original's `addiu $sp, $sp, -N`
    u32 first_table;   // descriptor offset of the copy taken before 0x08C5C4B4
    u32 second_table;  // descriptor offset of the copy taken before the text walk
    u32 count;         // words in both copies (also the parser's argument count, t1)
    u32 output_slot;   // word index in the caller's output array (t1) that receives the parser's index
};

void script_native(Runtime &rt, AllegrexContext &ctx, const NativeShape &shape) {
    const u32 a0 = ctx.gpr[4];
    const u32 pair1 = ctx.gpr[5];
    const u32 pair2 = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    const u32 flags = ctx.gpr[8];
    const u32 output = ctx.gpr[9];

    GuestFrame frame(ctx, shape.frame_size);
    const u32 table = frame.at(0x1Cu);                                   // `count` argument-descriptor words
    const u32 slot_output = frame.at(shape.frame_size - 0x4Cu);           // 0x54 / 0x64: the caller's t1
    const u32 slot_value = frame.at(shape.frame_size - 0x40u);            // 0x60 / 0x70: the returned v0
    const u32 slot_other = frame.at(shape.frame_size - 0x3Cu);            // 0x64 / 0x74: the returned v1
    const u32 slot_length = frame.at(shape.frame_size - 0x48u);           // 0x58 / 0x68: strlen of the walked text
    const u32 slot_pointer = frame.at(shape.frame_size - 0x50u);          // 0x50 / 0x60: the walk's text cursor

    u32 stream2 = word(rt, pair1);        // A: s6, the second stream
    u32 second_object = word(rt, pair2);  // A: s2, the second pair's object
    u32 value = word(rt, pair1 + 4u);     // A: s5, the first pair's value (later the parser's v0)
    u32 next = word(rt, pair2 + 4u);      // A: s4, the second pair's value

    put(rt, slot_output, output);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    put(rt, slot_value, 0u);
    put(rt, slot_other, 0u);

    const u32 holder = word(rt, object + 0x6Cu);
    const u32 entries = word(rt, holder + 8u);
    u32 entry = 0u;
    if (index < entries) entry = word(rt, word(rt, holder + 4u) + index * 4u);
    if (index >= entries || entry == 0u) {  // func_08B5A9FC: out-of-range, it does not return
        call(rt, ctx, 0x08B5A9FCu, {object + 0x6Cu});
        return;
    }

    call(rt, ctx, 0x08B64C80u, {object + 0x6Cu});
    const u32 descriptor = word(rt, entry + 8u);
    for (u32 i = 0u; i < shape.count; ++i) {
        put(rt, table + 4u * i, word(rt, descriptor + shape.first_table + 4u * i));
    }
    put(rt, frame.at(0x18u), value);
    put(rt, frame.at(0x14u), stream2);
    put(rt, frame.at(0x10u), next);
    put(rt, frame.at(0x0Cu), second_object);

    // a0/a1/a2: the two pairs and the caller's a0, a3: the parser's index output (frame+0), t0: the copied table
    // (it also writes the index there), t1: the count, t2: the object, t3: the flag word.
    const GuestResult parsed = call_guest(rt, ctx, 0x08C5C4B4u,
        {a0, frame.at(0x14u), frame.at(0x0Cu), frame.at(0u), table, shape.count, object, flags}, {});
    ctx.gpr[2] = parsed.v0;
    ctx.gpr[3] = parsed.v1;

    value = parsed.v0;
    u32 current = parsed.v1;
    put(rt, frame.at(shape.frame_size - 0x60u), parsed.v0);
    put(rt, frame.at(shape.frame_size - 0x5Cu), parsed.v1);
    put(rt, frame.at(0x14u), parsed.v0);
    put(rt, frame.at(0x18u), parsed.v1);

    u32 first = 0u;      // A: s1, a character of the first stream
    u32 s0_value = 0u;   // A: s0, a character of the second one

    if (word(rt, flags) != 0u) {
        first = parsed.v1;
        stream2 = second_object;
        s0_value = next;
    } else {
        if (parsed.v0 == 0u) {
            first = parsed.v1;
            current = 0xFFFFFFFFu;
        } else if (parsed.v1 == 0xFFFFFFFFu) {
            current = stream_byte(rt, ctx, parsed.v0);
            if (current != 0xFFFFFFFFu) {
                first = current;
            } else {
                first = 0xFFFFFFFFu;
                value = 0u;
            }
        } else {
            first = parsed.v1;
            current = parsed.v1;
        }

        // A: s6 becomes 0 here; the second pair (s2/s4) is reduced the same way into s6 and s4.
        stream2 = 0u;
        u32 second = 0xFFFFFFFFu;
        if (second_object != 0u) {
            if (next == 0xFFFFFFFFu) next = stream_byte(rt, ctx, second_object);
            if (next != 0xFFFFFFFFu) {
                stream2 = second_object;
                second = next;
            }
        }

        if ((current == 0xFFFFFFFFu) == (second == 0xFFFFFFFFu)) {
            s0_value = next;
        } else {
            // The pair disagrees: walk the text the parser selected (table+4*index).
            const u32 selected = word(rt, frame.at(0u));
            const u32 text = word(rt, table + 4u * selected);
            const u32 length = call(rt, ctx, 0x08B35F60u, {text});
            const u32 walker = word(rt, entry + 8u);
            for (u32 i = 0u; i < shape.count; ++i) {
                put(rt, table + 4u * i, word(rt, walker + shape.second_table + 4u * i));
            }
            const u32 text2 = word(rt, table + 4u * selected);
            const s32 terminator = static_cast<std::int8_t>(rt.memory().load8(text2 + length));
            u32 expected = 0xFFFFFFFFu;  // a1 = seb(s1), or -1 when there is no first stream
            if (value != 0u) {
                if (first == 0xFFFFFFFFu) {
                    first = stream_byte(rt, ctx, value);
                    if (first != 0xFFFFFFFFu) expected = static_cast<u32>(signed_byte(first));
                } else {
                    expected = static_cast<u32>(static_cast<s32>(signed_byte(first)));
                }
            }
            if (static_cast<u32>(terminator) == expected) {
                // The terminator matches: strlen of the same text, then the walk below (which runs only if the text
                // grew in between), then `s1 = s0; s0 = s2`.
                const u32 length2 = call(rt, ctx, 0x08B35F60u, {text2});
                put(rt, slot_length, length2);
                u32 walk_s0 = first;   // A: s0 = s1
                u32 walk_s2 = next;    // A: s2 = s4
                u32 counter = length;  // A: s3 = fp
                if (length < length2) {
                    u32 w_s0 = first;
                    u32 w_s1 = first;
                    u32 w_s2 = next;
                    u32 w_s3 = length;
                    u32 w_s5 = value;
                    u32 w_s6 = stream2;
                    u32 cursor = text2 + length;
                    put(rt, slot_pointer, cursor);
                    for (;;) {
                        // One character from each stream (A: s5/s0 and s6/s2).
                        if (w_s5 == 0u) {
                            w_s1 = w_s0;
                            w_s0 = 0xFFFFFFFFu;
                        } else {
                            w_s1 = w_s0;
                            if (w_s0 == 0xFFFFFFFFu) {
                                w_s0 = stream_byte(rt, ctx, w_s5);
                                if (w_s0 != 0xFFFFFFFFu) {
                                    w_s1 = w_s0;
                                } else {
                                    w_s1 = 0xFFFFFFFFu;
                                    w_s5 = 0u;
                                }
                            }
                        }
                        u32 probe = 0xFFFFFFFFu;  // v0 = value+1 below; 0 = no second character
                        if (w_s6 != 0u) {
                            if (w_s2 == 0xFFFFFFFFu) {
                                w_s2 = stream_byte(rt, ctx, w_s6);
                                probe = w_s2;
                                if (w_s2 == 0xFFFFFFFFu) w_s6 = 0u;
                            } else {
                                probe = w_s2;
                            }
                        }
                        const bool first_spent = w_s0 == 0xFFFFFFFFu;
                        probe += 1u;
                        w_s0 = w_s1;
                        if (first_spent == (probe == 0u)) break;  // both streams agree: done
                        // Compare the text's byte with the first stream's character.
                        const s32 text_byte = static_cast<std::int8_t>(rt.memory().load8(word(rt, slot_pointer)));
                        u32 expect = 0xFFFFFFFFu;
                        if (w_s5 != 0u) {
                            if (w_s1 == 0xFFFFFFFFu) {
                                const u32 fetched = stream_byte(rt, ctx, w_s5);
                                if (fetched != 0xFFFFFFFFu) {
                                    w_s0 = fetched;
                                    expect = static_cast<u32>(signed_byte(fetched));
                                } else {
                                    w_s5 = 0u;
                                }
                            } else {
                                expect = static_cast<u32>(signed_byte(w_s1));
                            }
                        }
                        if (static_cast<u32>(text_byte) != expect) break;
                        // Equal: consume one character of the first stream and advance the text cursor.
                        if (w_s5 != 0u) {
                            const u32 at = word(rt, w_s5 + 8u);
                            if (at < word(rt, w_s5 + 0xCu)) {
                                put(rt, w_s5 + 8u, at + 1u);
                            } else {
                                call_indirect(rt, ctx, word(rt, word(rt, w_s5) + 0x28u), {w_s5});
                            }
                            w_s0 = 0xFFFFFFFFu;
                        }
                        w_s3 += 1u;
                        cursor = word(rt, slot_pointer) + 1u;
                        put(rt, slot_pointer, cursor);
                        if (word(rt, slot_length) != w_s3) continue;
                        break;
                    }
                    walk_s0 = w_s0;
                    walk_s2 = w_s2;
                    counter = w_s3;
                }
                if (word(rt, slot_length) != counter) put(rt, flags, word(rt, flags) | 4u);
                first = walk_s0;
                s0_value = walk_s2;
            } else {
                s0_value = next;
            }
        }
    }

    // Tail: the parser's index goes to the caller's output array when no flag is set.
    if (word(rt, flags) == 0u) put(rt, word(rt, slot_output) + 4u * shape.output_slot, word(rt, frame.at(0u)));

    // One more character from the first stream, then from the second one; bit 1 says the two disagree.
    u32 fetched = 0xFFFFFFFFu;
    if (value != 0u) {
        if (first == 0xFFFFFFFFu) {
            fetched = stream_byte(rt, ctx, value);
            if (fetched != 0xFFFFFFFFu) {
                first = fetched;
            } else {
                first = 0xFFFFFFFFu;
                value = 0u;
            }
        } else {
            fetched = first;
        }
    }
    if (stream2 == 0u) {
        s0_value = 0xFFFFFFFFu;
    } else if (s0_value == 0xFFFFFFFFu) {
        s0_value = stream_byte(rt, ctx, stream2);
    }
    if (fetched != 0xFFFFFFFFu) {
        if (s0_value != 0xFFFFFFFFu) put(rt, flags, word(rt, flags) | 2u);
    } else if (s0_value == 0xFFFFFFFFu) {
        put(rt, flags, word(rt, flags) | 2u);
    }

    put(rt, slot_value, value);
    put(rt, slot_other, first);
    ctx.gpr[2] = word(rt, slot_value);
    ctx.gpr[3] = word(rt, slot_other);
}

} // namespace

// 0x08C5E4B0: descriptor tables at +0x48 and +0x2C, 7 arguments, the index goes to output word 6.
void func_08C5E4B0(Runtime &rt, AllegrexContext &ctx) {
    constexpr NativeShape shape{0xA0u, 0x48u, 0x2Cu, 7u, 6u};
    script_native(rt, ctx, shape);
}

// 0x08C5EB14: the same body with descriptor tables at +0x94 and +0x64, 12 arguments, output word 4.
void func_08C5EB14(Runtime &rt, AllegrexContext &ctx) {
    constexpr NativeShape shape{0xB0u, 0x94u, 0x64u, 0xCu, 4u};
    script_native(rt, ctx, shape);
}

} // namespace new_batch_main_473
} // namespace gt::game

#define MAIN473(address, name) GT_DECOMP(address, gt::game::new_batch_main_473::name, gt::ReturnKind::DoubleWord)
MAIN473(0x08C5E4B0u, func_08C5E4B0);
MAIN473(0x08C5EB14u, func_08C5EB14);
