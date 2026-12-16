// New batch main-126 (draft, unverified): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C. Helpers follow new_batch_main_12_s2.cpp: a guest call that leaves
// v0/v1/f0/a1 as the callee left them, the compiler's virtual call, and the "null object" check that calls 0x08A5BB7C
// (and goes on, as the original does when it returns).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_126_s2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 and a1 as the callee left them (a 64-bit result, a stale a1 for a 64-bit argument pair).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: the callee is vtable[offset] of `object`; the object is a0.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call_keep(rt, ctx, function, arguments);
}
// `if (!object) 0x08A5BB7C(message)` — the call returns in the original, so the code goes on.
void require(Runtime &rt, AllegrexContext &ctx, u32 object, u32 message) {
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
}
// The sret tail: when the destination is not the temporary, move the value there, then release the temporary; v0 = the release's result.
void release_result(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// 0x0898BDB4 (a0 = destination, a2 = mode, a3 = pointer to an object): mode 0 builds a result from the byte at +0x128 / word at
// +0x12C of the record 0x089896CC returns (-1 when the byte is 0); mode 1 asks the object a3 points to (virtual 0x3C) and stores
// the answer into that record (byte 1 and the value, or byte 0 when negative); other modes return v0 = 1.

// 0x08A7210C (a0 = destination, a1 = name, a2 = mode, a3 = pair of objects): mode 3 clamps the length of one object (+4's virtual
// 0x3C) plus the other's (+8) against the size (virtual 0xD8) of the one at sp+8 built by 0x08A76ABC, and hands the slice (virtual
// 0xDC at the start) to the builder 0x08A71E70 makes; the result (0 when the start is past the end) goes into the destination.

// trunc.w.s: round toward zero, saturating like the FPU.
u32 trunc_word(float value) {
    if (!(value < 2147483648.0f)) return 0x7FFFFFFFu;
    if (value < -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

// 0x088DEF1C (a0 = object): walks the object's 0x2F8-byte slots (array at +0xC0, count 0x088D9F80); a ready slot is advanced by
// 0x088DE24C / 0x088DEDE0 / 0x088DE3F0 by its state word (+0x2C8) and reset on success; an idle one (when allowed) is started
// between 0x08B344E0 / 0x08B3457C; ends by a tail call of 0x088DD8E0(object).

// 0x0886C92C (a0 = destination of four floats, a1 = text "a b,c d,..."): zeroes the destination, then for up to four comma-separated
// fields strips the blanks, converts the text to a double (0x08B77BF4) and stores it as a float; releases the std::string reps;
// v0 = the destination.
void release_rep(Runtime &rt, AllegrexContext &ctx, u32 data, u32 empty_rep, u32 allocator) {
    const u32 rep = data - 0xCu;
    if (rep == empty_rep) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {rep, allocator});
}
void func_0886C92C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 destination = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    put(rt, destination, 0u);
    put(rt, destination + 4u, 0u);
    put(rt, destination + 8u, 0u);
    put(rt, destination + 12u, 0u);
    if (text == 0u || static_cast<std::int8_t>(rt.memory().load8(text)) == 0) {
        ctx.gpr[2] = destination;
        return;
    }
    const u32 whole = frame.at(4);
    const u32 field = frame.at(8);
    call(rt, ctx, 0x08B93CD8u, {whole, text, frame.at(2)});
    u32 start = 0u;
    u32 fields = 0u;
    u32 out = destination;
    u32 empty_rep;
    for (;;) {
        const u32 comma = call(rt, ctx, 0x08B93BCCu, {whole, 0x2Cu, start});
        const u32 span = comma - start;
        const u32 count = comma != 0xFFFFFFFFu ? span : 0xFFFFFFFFu;  // movn a3, a1, ~s3
        // a1 = comma - start, a2 = start and a3 = count are still set from the lines above (the asm passes them on).
        if (word(rt, word(rt, whole) - 0xCu) < start) call(rt, ctx, 0x08B5AEDCu, {0x08C9F728u, span, start, count});
        call(rt, ctx, 0x08B9479Cu, {field, whole, start, count});
        start = 0xFFFFFFFFu;
        u32 space;
        u32 spare_a3 = count;  // a3 as the inner loop's first pass sees it; the erase call below sets it to 0
        while ((space = call(rt, ctx, 0x08B93BCCu, {field, 0x20u, 0u})) != start) {
            const u32 length = word(rt, word(rt, field) - 0xCu);
            u32 rest = length - space;
            if (length < space) rest = call(rt, ctx, 0x08B5AEDCu, {0x08C9F740u, 0x20u, 0u, spare_a3});
            call(rt, ctx, 0x08B943A0u, {field, space, rest < 2u ? rest : 1u, 0u});
            spare_a3 = 0u;
        }
        const GuestResult number = call_keep(rt, ctx, 0x08B77BF4u, {word(rt, field)});
        const GuestResult single = call_keep(rt, ctx, 0x08B71EC8u, {number.v0, number.v1});
        put_float(rt, out, single.f0);
        if (comma == space) {
            empty_rep = 0x08D75298u;
            release_rep(rt, ctx, word(rt, field), empty_rep, frame.at(1));
            break;
        }
        empty_rep = word(rt, 0x08CB6050u);
        start = comma + 1u;
        release_rep(rt, ctx, word(rt, field), empty_rep, frame.at(1));
        ++fields;
        out += 4u;
        if (fields == 4u) break;
    }
    release_rep(rt, ctx, word(rt, whole), empty_rep, frame.at(0));
    ctx.gpr[2] = destination;
}

// 0x0888D5E4 (a0 = object, a1 = view, a2 = u16 ids, a3 = count): for each id whose record 0x088DA788 is of kind 1 and whose
// positions (the object's virtual 0xA0 samples, through 0x088D2C8C) all lie in [f21, f22] (the view's two 0x088D6218 numbers),
// takes the distance of the virtual 0x24 vector (scaled by 50 / 0.2777778), and hands it on to 0x0888C228 / 0x0888D088.

} // namespace
} // namespace new_batch_main_126_s2
} // namespace gt::game

#define NEW126(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_126_s2::name, gt::ReturnKind::kind)
NEW126(0x0886C92Cu, func_0886C92C, Word);
