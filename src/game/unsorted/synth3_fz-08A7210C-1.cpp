// New batch main-126 (draft, unverified): functions emitted by the recompiler that no src/ file defines or registers.
// Written by hand from `tools/disasm` as structured C. Helpers follow new_batch_main_12_s3.cpp: a guest call that leaves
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
namespace new_batch_main_126_s3 {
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
void func_08A7210C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 destination = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    const u32 pair = ctx.gpr[7];
    if (mode != 3u) {
        ctx.gpr[2] = 3u;
        return;
    }
    const u32 source_slot = frame.at(8);
    call(rt, ctx, 0x08A76ABCu, {source_slot, pair});
    u32 first = word(rt, pair + 4u);
    require(rt, ctx, first, 0x08CB0A60u);
    const u32 start = call_virtual(rt, ctx, first, 0x3Cu, {first}).v0;
    u32 second = word(rt, pair + 8u);
    require(rt, ctx, second, 0x08CB0A60u);
    u32 length = call_virtual(rt, ctx, second, 0x3Cu, {second}).v0;
    u32 source = word(rt, source_slot);
    require(rt, ctx, source, 0x08CB0A60u);
    u32 size = call_virtual(rt, ctx, source, 0xD8u, {source}).v0;
    u32 value = 0u;
    if (start < size) {
        source = word(rt, source_slot);
        require(rt, ctx, source, 0x08CB0A60u);
        size = call_virtual(rt, ctx, source, 0xD8u, {source, 0u}).v0;  // a1 = 0 from the delay slot at 0x08A721D8
        if (size < start + length) {
            source = word(rt, source_slot);
            require(rt, ctx, source, 0x08CB0A60u);
            length = call_virtual(rt, ctx, source, 0xD8u, {source, 0u}).v0 - start;
        }
        const u32 builder_slot = frame.at(4);
        call(rt, ctx, 0x08A71E70u, {builder_slot, name});
        const u32 builder = word(rt, builder_slot);
        require(rt, ctx, builder, 0x08CB0A94u);
        const u32 build = word(rt, word(rt, builder) + 0x10Cu);
        source = word(rt, source_slot);
        require(rt, ctx, source, 0x08CB0A60u);
        const u32 piece = call_virtual(rt, ctx, source, 0xDCu, {source, start}).v0;
        value = call(rt, ctx, build, {builder, piece, length});
        call(rt, ctx, 0x08A5B9ECu, {builder_slot});
    }
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0), value});
    release_result(rt, ctx, destination, frame.at(0));
    call(rt, ctx, 0x08A5B9ECu, {source_slot});
}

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

// 0x0888D5E4 (a0 = object, a1 = view, a2 = u16 ids, a3 = count): for each id whose record 0x088DA788 is of kind 1 and whose
// positions (the object's virtual 0xA0 samples, through 0x088D2C8C) all lie in [f21, f22] (the view's two 0x088D6218 numbers),
// takes the distance of the virtual 0x24 vector (scaled by 50 / 0.2777778), and hands it on to 0x0888C228 / 0x0888D088.

} // namespace
} // namespace new_batch_main_126_s3
} // namespace gt::game

#define NEW126(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_126_s3::name, gt::ReturnKind::kind)
NEW126(0x08A7210Cu, func_08A7210C, Word);
