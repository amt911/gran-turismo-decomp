// New batch, main session 190: functions nothing had taken (the recompiler's output, none decompiled before), written as
// structured C by hand from `tools.disasm`; meant for verification afterwards. No names: none has evidence yet.
// Grouped by shape where the asm repeats: the conversion-through-a-temporary family (7 sites), the float-field family
// (6 sites) and the text-builder pairs (4 sites); the rest are single bodies.
//
// These addresses already have register-level drafts in other files, all left unregistered by earlier batches for lack of a
// comparable case: hot_batch_224.cpp (0884DDA8, 0884E370, 0884E5F4, 0884E8DC, 088561B0, 088562A8, 088573F8, 08981620,
// 08981718, 0898C440, 0898C538, 0898F454, 0898F54C), hot_batch_227.cpp (08856EF8, 08856FF8, 088570F8, 088572F8),
// hot_batch_88.cpp (0883365C, 08AB9B04 — sceUtility), hot_batch_111.cpp (088AAE08 — compared 0), hot_batch_87.cpp
// (0897BFEC — sceDisplay), hot_leaves.cpp (089D9850). The synthetic input shapes for these bodies live in
// /tmp/claude-1000/shapes_main190.txt (to be merged into config/synth_shapes.txt); the duplicate drafts must be deleted
// when this batch is verified.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_190_p16 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0/v1/f0/a1 hold what the callee left, as after the original's `jal` (a callee that never writes
// one leaves the caller's value: call_guest starts from this context).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// The same for a `lw v0, slot(vtable); jalr v0` call: v0 = the target on entry (a callee that never writes it returns the
// target), then v0/v1/f0/a1 as the callee left them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same for a callee taking float arguments ($f12 onward).
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The callee-saved registers a function keeps values in: stored into its frame where its prologue stores them (a callee can
// read the stack below its caller's frame), given back when it returns.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- conversion through a temporary string, 7 sites ---

// 0x0884DDA8 family (a0 = the output string, a1 unused, a2 = a count, a3 = pointer to the source object): a lookup into a
// stack temporary (asserted non-null), the conversion of it, then either the count is positive and the source object's
// virtual +0x3C is forwarded to the conversion's finish call, or the temporary is built from the fallback and assigned to
// the output. The temporary is always released; v0 is the last call's result.
void convert_from_source(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 missing_handle_message, u32 convert,
                         u32 missing_object_message, u32 finish, u32 fallback) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{20u, 0x20u}, {21u, 0x24u}, {19u, 0x1Cu}, {18u, 0x18u},
                                 {16u, 0x10u}, {31u, 0x28u}, {17u, 0x14u}});
    const u32 handle = frame.at(4u);
    call(rt, ctx, lookup, {handle});
    const u32 holder = word(rt, handle);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_handle_message});
    const u32 converted = call(rt, ctx, convert, {holder});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_object_message});
        const u32 value = call_virtual(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object}).v0;
        ctx.gpr[2] = call(rt, ctx, finish, {converted, value});
        return;
    }
    const u32 text = call(rt, ctx, fallback, {converted});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- a float field of a looked-up object, 6 sites ---

// 0x08981620 family (a0 = the output string, a1 unused, a2 = a count, a3 = pointer to the source object): with a count of at
// most 0 a float of the looked-up object is formatted and assigned to the output; otherwise the source object's virtual
// +0x54 supplies the float, which is written at +0xF0+write_offset and at +0xF0+second_write_offset of the looked-up
// object (and the flag byte at +0xF0+0xC4 set). v0 is the release call's result.
void update_float_field(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 read_offset, u32 write_offset,
                        u32 second_write_offset, u32 missing_object_message, u32 missing_source_message) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(0u);
        call(rt, ctx, lookup, {handle});
        const u32 holder = word(rt, handle);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_object_message});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_source_message});
        const float value = call_virtual(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}).f0;
        const u32 fields = holder + 0xF0u;
        put8(rt, fields + 0xC4u, 1u);
        put_float(rt, fields + write_offset, value);
        put_float(rt, fields + second_write_offset, value);
        call(rt, ctx, 0x08A5B9ECu, {handle});
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, lookup, {handle});
    const u32 object = word(rt, handle);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_object_message});
    const float value = float_at(rt, object + read_offset);
    const u32 text = frame.at(8u);
    call_floats(rt, ctx, 0x08A87EECu, {text}, {value});
    if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
    call(rt, ctx, 0x08A5B9ECu, {text});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {handle});
}

// The same as update_float_field, with the asm's `lw $a1` (the delay slot of the `beq` on `out == text`) made explicit: it runs
// on both paths, so the release of the text sees the text's word in $a1 even when no assignment is made. The other family
// members keep update_float_field until they are checked the same way.
void update_float_field_a1(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 read_offset, u32 write_offset,
                           u32 second_write_offset, u32 missing_object_message, u32 missing_source_message) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {18u, 0x18u}});
    // The s-registers hold what the original keeps in them at each call (a callee spills them to its frame).
    ctx.gpr[17] = out;
    ctx.gpr[16] = source;
    if (static_cast<s32>(count) > 0) {
        const u32 handle = frame.at(0u);
        call(rt, ctx, lookup, {handle});
        const u32 holder = word(rt, handle);
        ctx.gpr[17] = holder;
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_object_message});
        const u32 object = word(rt, source);
        ctx.gpr[16] = object;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_source_message});
        const float value = call_virtual(rt, ctx, word(rt, word(rt, object) + 0x54u), {object}).f0;
        const u32 fields = holder + 0xF0u;
        put8(rt, fields + 0xC4u, 1u);
        put_float(rt, fields + write_offset, value);
        put_float(rt, fields + second_write_offset, value);
        call(rt, ctx, 0x08A5B9ECu, {handle});
        return;
    }
    const u32 handle = frame.at(4u);
    ctx.gpr[18] = handle;
    call(rt, ctx, lookup, {handle});
    const u32 object = word(rt, handle);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {missing_object_message});
    const float value = float_at(rt, object + read_offset);
    const u32 text = frame.at(8u);
    ctx.gpr[16] = text;
    call_floats(rt, ctx, 0x08A87EECu, {text}, {value});
    const u32 text_word = word(rt, text);
    ctx.gpr[5] = text_word;  // the asm's `lw $a1` in the delay slot of the `beq` below: loaded on both paths
    if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, text_word});
    call(rt, ctx, 0x08A5B9ECu, {text});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {handle});
}

void func_08981620(Runtime &rt, AllegrexContext &ctx) {
    update_float_field_a1(rt, ctx, 0x0897E844u, 0x1ACu, 0xBCu, 0x40u, 0x08CA3400u, 0x08CA3390u);
}

// --- text-builder pairs, 4 sites ---

// a0 = the text, a2 = 0 for the read shape and nonzero for the write one, a3 = a pointer to the holder: read forms the text
// with `read_fn`, write stores the holder's virtual +0x3C result with `write_fn`. Both builders start at 0x088547C4 (the
// string 0x08C9E188 reports a missing handle, 0x08C9E14C a missing object).
void text_pair(Runtime &rt, AllegrexContext &ctx, u32 read_fn, u32 write_fn) {
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {31u, 0x1Cu}, {16u, 0x10u}});
    if (ctx.gpr[6] != 0u) {
        const u32 handle = ctx.gpr[29];
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
        const u32 object = call(rt, ctx, 0x08854678u, {owner});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        const u32 value = call_virtual(rt, ctx, word(rt, word(rt, subject) + 0x3Cu), {subject}).v0;
        call(rt, ctx, write_fn, {object, value});
        call(rt, ctx, 0x08A5B9ECu, {handle});
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 object = call(rt, ctx, 0x08854678u, {owner});
    const u32 value = call(rt, ctx, read_fn, {object});
    const u32 appended = frame.at(8u);
    call(rt, ctx, 0x08A85B1Cu, {appended, value});
    if (text != appended) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, appended)});
    call(rt, ctx, 0x08A5B9ECu, {appended});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {handle});
}


// 0x08B05500 (a0 = the record): two indices (the signed halves at +0x1C and +0x1E) select 0xF0-byte elements of the table
// the word at +0x24 points to; the second one walks the chain (each element's +0xE8 half indexes the next) calling
// 0x08B05444 on every element. The function also lays out a 0x40-byte iterator on its stack (never read by anyone: the
// callee's frame lies below it) and v0 ends as the last call's, the failing element's index, the table word, or the
// stack word at +0 that the asm loads before the walk.

// 0x08AB9B04 (no arguments): walks the global list at 0x08D7717C and inserts each node's record into the global table at
// 0x08CFFA10 (before the first entry whose +8 value is not below the node's), then runs +0x10 on every entry and tail-calls
// 0x08ABA264, which repeats the walk over the table at 0x08CFFA20.

// 0x0887C6AC (a0 = the new object, a1 = a value it keeps at +0): allocates a 0x368-byte container, stores a1 at its +0 and
// clears its 24 and 48 twelve-byte records (each through 0x08AC26A4 with a zero) and the two halves at +0x364/+0x366; the
// container goes to a0+4 and the lazily built global object at 0x08D75400 (guard byte 0x08D753F8, vtable 0x08CBFED8) to
// a0+8. v0 is the guard release's result, or 0x000A0000 when the object already existed.

// 0x089D9850 (a0 = destination object, a1 = pointer to the source object): builds a stack wrapper (vtable 0x08CCD9D8, the
// shared reference block, -1 at +0x10, its own address at +0x14) on the source's virtual +8, then runs 0x089D86E8 with the
// destination and the wrapper, releasing both reference blocks the way the smart-pointer temporaries are. v0 is the last
// release call's result, else the wrapper's first word.

// 0x0883365C (a0 = the output string): converts a looked-up object (0x088297A8/0x088294D0, asserted non-null) through
// 0x0885EE70, asks 0x08891608 whether there is anything, allocates 0x08892138's size with 0x08B2B5E0, fills it with
// 0x08B79A88 from 0x088915E0's count and formats it with 0x08A44D9C. v0 = 0 when there was nothing, else the release.

// 0x088AAE08 (a0 = self, a1 = second, a2 = third): fills a 0x20-byte local (0x088A6088, 0x088A0DD4), runs 0x08BAC9EC on the
// object's +0x4C, and when it produced an object decrements the counters at +4 and +8 (stopping at one the first time) and
// runs its virtuals +8 and +0xC. v0 = 0 without an object, 1 when a counter was not the last, else the last virtual's.

// 0x0897BFEC (a0 unused, a1 unused, a2 = count, a3 = argument): a lookup at 0x08978000 into sp+8; with a positive count also
// one at 0x08A5D2D4 into sp+4, whose object's virtual +0xC4 receives a temporary string (0x089788A8/0x08A85B1C); then
// 0x0897BC08 on the first lookup and its release. v0 = that release.

} // namespace
} // namespace new_batch_main_190_p16
} // namespace gt::game

#define NEW190(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_190_p16::name, gt::ReturnKind::kind)
NEW190(0x08981620u, func_08981620, Word);
