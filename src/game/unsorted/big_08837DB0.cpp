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

} // namespace
} // namespace big_08837DB0
} // namespace gt::game

#define BIG68(address, name, kind) GT_DECOMP(address, gt::game::big_08837DB0::name, gt::ReturnKind::kind)
