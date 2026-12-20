// 0x08837DB0 (a0 = an object, a1 = a pointer to a holder word, a2 = a parameter): a0's virtual slot +0x10 answers an object
// whose field +4 holds a container of 0x10-byte elements; per element the halfword at +0 becomes a string (0x08A85B1C) that
// the holder's virtual slot 0x9C turns into a second holder (out at sp + 0x2C); per 0x1C-byte sub-element of the element's
// +4 range that holder's slot 0x9C is asked again (with a string built by 0x088374A8 / 0x08B85EB8 / 0x08A6D2D4), and the
// answers' slot 0x3C supplies bytes stored into the 2-byte entries of the sub-element's two ranges. Written by hand from
// `tools/disasm`; the frame locals sit at the original's offsets because the callees read and write them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08837DB0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The argument registers set like the original sets them before the jal; the ones it leaves alone keep the caller's value.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: v1 = the object's vtable, v0 = the slot's function, then jalr v0 (a callee that never writes v0 hands the
// function's address on, so both registers are set like the original sets them).
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }

// The holder's virtual slot 0x9C, already read before the string conversion that precedes the call (a0 = out, a1 = the
// holder, a2 = the string): the conversion may change the holder's table.
u32 call_read_slot(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 out, u32 holder, u32 string) {
    ctx.gpr[2] = slot;
    return call_set(rt, ctx, slot, {out, holder, string});
}

// The release of a conversion temporary: its buffer goes through 0x08B60804 / 0x08B8542C unless it is the shared empty one;
// the second argument is the address of a flag byte in the caller's frame.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag_address) {
    const u32 buffer = word(rt, slot);
    if (buffer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {buffer - 0xCu, flag_address});
}

// The 2-byte entries of a range: each byte at +1 is converted to a string (out `string`), handed to the holder at `holder_slot`'s
// virtual slot 0x9C (answer at `answer`), and the answer's slot 0x3C supplies the byte stored at +0. `holder_slot` is re-read
// from the frame each time round, as the original's `lw s1` in the loop's delay slot does.
void convert_entries(Runtime &rt, AllegrexContext &ctx, GuestFrame &frame, u32 range_begin_at, u32 range_end_at, u32 holder_slot,
                     u32 string, u32 answer) {
    u32 entry = word(rt, range_begin_at);
    u32 holder = word(rt, holder_slot);
    for (;;) {
        if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BA2Cu});
        const u32 table = word(rt, holder);
        const u32 slot = word(rt, table + 0x9Cu);
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(string), byte_u(rt, entry + 1u)});
        ctx.gpr[3] = table;
        ctx.gpr[2] = slot;
        call_read_slot(rt, ctx, slot, frame.at(answer), holder, frame.at(string));
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(string)});
        const u32 writer = word(rt, frame.at(answer));
        if (writer != 0u) put8(rt, entry, call_virtual(rt, ctx, writer, 0x3Cu, {writer}));
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(answer)});
        entry += 2u;
        if (word(rt, range_end_at) == entry) break;
        holder = word(rt, holder_slot);
    }
}

void func_08837DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 parameter = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    put(rt, frame.at(0x50u), argument);
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x10u);
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    const u32 result = call_set(rt, ctx, method, {self, parameter});
    const u32 container = word(rt, result + 4u);
    put(rt, frame.at(0x4Cu), container);
    u32 element = word(rt, container);
    if (element == word(rt, container + 4u)) {
        ctx.gpr[2] = element;  // v0 = the end it was compared with
        return;
    }
    put(rt, frame.at(0x40u), element);
    for (;;) {
        put(rt, frame.at(0x48u), element + 4u);
        const u32 selector = half_u(rt, element);
        const u32 holder = word(rt, word(rt, frame.at(0x50u)));
        if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BA2Cu});
        const u32 holder_table = word(rt, holder);
        const u32 holder_slot = word(rt, holder_table + 0x9Cu);
        call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x28u), selector});
        ctx.gpr[3] = holder_table;
        ctx.gpr[2] = holder_slot;
        call_read_slot(rt, ctx, holder_slot, frame.at(0x2Cu), holder, frame.at(0x28u));
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
        u32 middle = word(rt, frame.at(0x2Cu));
        u32 cursor = word(rt, element + 4u);
        if (middle != 0u && word(rt, element + 8u) != cursor) {
            put(rt, frame.at(0x44u), cursor);
            for (;;) {
                // 0x08837E84: the sub-element's +0 goes through 0x088374A8 and the holder's slot 0x9C into sp + 0x30.
                if (middle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BA2Cu});
                const u32 sub_table = word(rt, middle);
                const u32 sub_slot = word(rt, sub_table + 0x9Cu);
                ctx.gpr[2] = sub_table;
                ctx.gpr[3] = element + 4u;
                const u32 converted = call_set(rt, ctx, 0x088374A8u, {word(rt, cursor)});
                call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x20u), converted, frame.at(0x05u)});
                call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x24u), frame.at(0x20u)});
                ctx.gpr[3] = sub_table;
                ctx.gpr[2] = sub_slot;
                call_read_slot(rt, ctx, sub_slot, frame.at(0x30u), middle, frame.at(0x24u));
                call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
                release_text(rt, ctx, frame.at(0x20u), frame.at(2u));
                const u32 holder2 = word(rt, frame.at(0x30u));
                if (holder2 == 0u) {
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x30u)});
                } else {
                    // 0x08837F1C: the constant 0x08C9BB38 into sp + 0x18, answer at sp + 0x38 (fp).
                    const u32 table2 = word(rt, holder2);
                    const u32 slot2 = word(rt, table2 + 0x9Cu);
                    call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x18u), 0x08C9BB38u, frame.at(0x04u)});
                    call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x1Cu), frame.at(0x18u)});
                    ctx.gpr[3] = table2;
                    ctx.gpr[2] = slot2;
                    call_read_slot(rt, ctx, slot2, frame.at(0x38u), holder2, frame.at(0x1Cu));
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x1Cu)});
                    release_text(rt, ctx, frame.at(0x18u), frame.at(1u));
                    // Loop C: the 2-byte entries of the sub-element's +4 range, slot 0x9C of the sp + 0x38 holder.
                    if (word(rt, frame.at(0x38u)) != 0u && word(rt, cursor + 4u) != word(rt, cursor + 8u)) {
                        convert_entries(rt, ctx, frame, cursor + 4u, cursor + 8u, frame.at(0x38u), 0x14u, 0x34u);
                    }
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x38u)});
                    // 0x08838034: the constant 0x08C9BB40 into sp + 0xC, its answer at sp + 0x34.
                    const u32 holder4 = word(rt, frame.at(0x30u));
                    if (holder4 == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9BA2Cu});
                    const u32 table4 = word(rt, holder4);
                    const u32 slot4 = word(rt, table4 + 0x9Cu);
                    call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x0Cu), 0x08C9BB40u, frame.at(0x03u)});
                    call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x10u), frame.at(0x0Cu)});
                    ctx.gpr[3] = table4;
                    ctx.gpr[2] = slot4;
                    call_read_slot(rt, ctx, slot4, frame.at(0x34u), holder4, frame.at(0x10u));
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
                    release_text(rt, ctx, frame.at(0x0Cu), frame.at(0u));
                    // Loop D: the 2-byte entries of the sub-element's +0x10 range, answer at sp + 0x38 again.
                    if (word(rt, frame.at(0x34u)) != 0u && word(rt, cursor + 0x14u) != word(rt, cursor + 0x10u)) {
                        convert_entries(rt, ctx, frame, cursor + 0x10u, cursor + 0x14u, frame.at(0x34u), 0x08u, 0x38u);
                    }
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x34u)});
                    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x30u)});
                }
                // 0x08838180: the next sub-element, from the frame's cursor.
                const u32 end_marker = word(rt, word(rt, frame.at(0x48u)) + 4u);
                const u32 next = word(rt, frame.at(0x44u)) + 0x1Cu;
                put(rt, frame.at(0x44u), next);
                if (end_marker == next) break;
                middle = word(rt, frame.at(0x2Cu));
                cursor = next;
            }
        }
        // 0x088381A0
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x2Cu)});
        const u32 end = word(rt, word(rt, frame.at(0x4Cu)) + 4u);
        element = word(rt, frame.at(0x40u)) + 0x10u;
        put(rt, frame.at(0x40u), element);
        ctx.gpr[2] = end;
        if (element == end) return;
    }
}

} // namespace
} // namespace big_08837DB0
} // namespace gt::game

#define BIG68(address, name, kind) GT_DECOMP(address, gt::game::big_08837DB0::name, gt::ReturnKind::kind)
BIG68(0x08837DB0u, func_08837DB0, Word);
