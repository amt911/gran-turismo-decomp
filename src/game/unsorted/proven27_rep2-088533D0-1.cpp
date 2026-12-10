// New batch 192 (main session): script-attribute accessors, convert-and-assign members and two destructors that no route
// reaches, written as structured C from `tools/disasm` and meant for verification by synthetic cases. The input shapes
// the generator needs are listed per address in /tmp/claude-1000/shapes_main192.txt (format: config/synth_shapes.txt).
//  - 0x088530C4..0x08853AEC: eleven unsigned-halfword script attributes (one accessor each): a0 = the text, a2 = 0 to
//    read and > 0 to write, a3 = a pointer to the holder of the object the attribute belongs to; the same shape as
//    batch 20's attribute accessors;
//  - 0x0884A07C..0x0884B8C0: eight members of one class's convert-and-assign family: a2 > 0 converts and assigns,
//    a2 <= 0 reads the value into the caller's text;
//  - 0x089D05FC / 0x08A9DFEC: destructors that release their members, then their allocator blocks;
//  - 0x08AEED10: pushes a seven-word record into the ring buffer at 0x08D41AD0 under its semaphore.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace new_batch_main_192_p27 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers a function keeps values in: stored into its frame where its prologue stores them (a callee
// can read the stack below its caller's frame), given back when it returns.
class Saved {
public:
    Saved(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, std::initializer_list<std::pair<unsigned, u32>> slots)
        : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (const auto &[reg, offset] : slots) put(rt, frame.at(offset), ctx.gpr[reg]);
    }
    ~Saved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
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

// --- the attribute accessor family (0x088530C4 .. 0x08853AEC) --------------------------------------------------
// a0 = the text a read goes into, a2 = 0 to read and > 0 to write, a3 = a pointer to the holder of the object the
// attribute belongs to. Write: build a handle at sp+8 (0x088547C4, the string 0x08C9D3BC reports a missing one), take the
// object 0x08854678 hands out, ask 0x088A6608 for the attribute's storage, and store the holder's virtual +0x3C result
// (a halfword) in it with 0x08C9D394 reporting a missing holder. Read: the same through 0x088A65E8, the halfword goes to
// 0x08A85B1C (a0 = sp) and 0x08A5BAD8 assigns the text over a0. v0 = the virtual's result on the write path, else the
// last call's.
void attribute_accessor(Runtime &rt, AllegrexContext &ctx, u32 field) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        ctx.gpr[17] = handle;
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        ctx.gpr[16] = owner;
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 middle = call(rt, ctx, 0x08854678u, {owner});
        ctx.gpr[16] = middle;
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 storage = call(rt, ctx, 0x088A6608u, {middle});
        ctx.gpr[17] = storage;
        const u32 subject = word(rt, holder);
        ctx.gpr[16] = subject;
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 vtable = word(rt, subject);
        ctx.gpr[3] = vtable;
        const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {subject});
        rt.memory().store16(storage + field, static_cast<std::uint16_t>(value));
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = frame.at(4u);
    ctx.gpr[18] = handle;
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    ctx.gpr[16] = owner;
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = call(rt, ctx, 0x08854678u, {owner});
    ctx.gpr[16] = middle;
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 storage = call(rt, ctx, 0x088A65E8u, {middle});
    const u32 value = rt.memory().load16(storage + field);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    if (text != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// A `jal` of 0x088533D0: v0, v1, f0 and a1 stay as the callee left them (they reach the next call or the exit).
u32 step_088533D0(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const gt::GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The attribute accessor of the halfword at +0x112 (see attribute_accessor above).
void func_088533D0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    ctx.gpr[17] = text;
    ctx.gpr[18] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        ctx.gpr[17] = handle;
        step_088533D0(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        ctx.gpr[16] = owner;
        if (owner == 0u) step_088533D0(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 middle = step_088533D0(rt, ctx, 0x08854678u, {owner});
        ctx.gpr[16] = middle;
        step_088533D0(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 storage = step_088533D0(rt, ctx, 0x088A6608u, {middle});
        ctx.gpr[17] = storage;
        const u32 subject = word(rt, holder);
        ctx.gpr[16] = subject;
        if (subject == 0u) step_088533D0(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 vtable = word(rt, subject);
        ctx.gpr[3] = vtable;
        const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {subject});
        rt.memory().store16(storage + 0x112u, static_cast<std::uint16_t>(value));
        return;
    }
    const u32 handle = frame.at(4u);
    ctx.gpr[18] = handle;
    step_088533D0(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    ctx.gpr[16] = owner;
    if (owner == 0u) step_088533D0(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = step_088533D0(rt, ctx, 0x08854678u, {owner});
    ctx.gpr[16] = middle;
    step_088533D0(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 storage = step_088533D0(rt, ctx, 0x088A65E8u, {middle});
    const u32 value = rt.memory().load16(storage + 0x112u);
    step_088533D0(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    const u32 built = word(rt, frame.at(0u));
    ctx.gpr[5] = built;  // loaded in the branch's delay slot: set on both paths
    if (text != frame.at(0u)) step_088533D0(rt, ctx, 0x08A5BAD8u, {text, built});
    step_088533D0(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// --- the convert-and-assign family (0x0884A07C .. 0x0884B8C0) -------------------------------------------------
// a0 = the output text/object, a1 = a second argument the builder takes, a2 > 0 to assign and <= 0 to read, a3 = a pointer
// to the holder. Both paths build a temporary at sp+8 (assign) or sp+4 (read) with 0x08847008, convert its object with
// 0x08846E50 and release the temporary with 0x08A5B9EC.
//  Assign: the holder's object runs its virtual +0x3C and its answer goes to `set` with the converted value; `flag`
//  selects the answer itself or its truth (a1 = v0, or sltu a1, zero, v0).
//  Read: the converted value goes to `get`, the text at sp is built with 0x08A85B1C, 0x08A5BAD8 assigns it over a0 when
//  a0 is not sp, and the text is released. v0 = the last call's result on that path.
void convert_and_assign(Runtime &rt, AllegrexContext &ctx, u32 set, u32 get, bool flag) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 output = ctx.gpr[4];
    const s32 mode = static_cast<s32>(ctx.gpr[6]);
    const u32 holder = ctx.gpr[7];
    ctx.gpr[17] = output;
    if (mode > 0) {
        const u32 temporary = frame.at(8u);
        ctx.gpr[19] = temporary;
        call(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
        const u32 object = word(rt, temporary);
        ctx.gpr[16] = object;
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 converted = call(rt, ctx, 0x08846E50u, {object});
        ctx.gpr[17] = converted;  // addu s1, v0 sits in the destructor call's delay slot
        call(rt, ctx, 0x08A5B9ECu, {temporary});
        const u32 subject = word(rt, holder);
        ctx.gpr[16] = subject;
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 vtable = word(rt, subject);
        ctx.gpr[3] = vtable;
        const u32 result = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {subject});
        const u32 answer = flag ? (result != 0u ? 1u : 0u) : result;
        call(rt, ctx, set, {converted, answer});
        return;
    }
    const u32 temporary = frame.at(4u);
    ctx.gpr[18] = temporary;
    call(rt, ctx, 0x08847008u, {temporary, ctx.gpr[5]});
    const u32 object = word(rt, temporary);
    ctx.gpr[16] = object;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call(rt, ctx, 0x08846E50u, {object});
    ctx.gpr[16] = converted;
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 text = call(rt, ctx, get, {converted});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (output != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// --- the destructors ------------------------------------------------------------------------------------------
// 0x089D05FC (a0 = this): stores the two vtables (0 and +0x38), releases the four handles at +0x188..+0x17C, then walks the
// two 0xC-byte elements at +0x16C and +0x160 downwards from end (+0x178) to begin (+0x160) releasing each one's block,
// releases +0x154, then the block at +0x150 (unless it is the empty sentinel 0x08D74FD0) and finally 0x08995714(this).

// 0x08A9DFEC (a0 = this): stores the vtable at 0, tells 0x08A9DCB0(1), releases +0x78, +0x74, +0x4C, then the allocator
// blocks at +0x48 and +0x44 (each unless it is the empty sentinel 0x08D74FD0; 0x08B8542C takes the block with sp+1 or sp as
// its second argument), the handles at +0x40, +0x3C, +0x38, +0x34, then +0x2C and +0x24, the pair at +0xC (+0x14 as the
// second argument), and finally this to 0x08A5BB5C.

// 0x08AEED10 (a0, a1, a2, a3, t0, t1, t2): under the semaphore at global +0x4F4 (locked with (sema, 1, 0)) the seven
// arguments are stored at entry `global +0x500 + (index << 5)` of a 32-byte record ring whose length is the word at +0x504,
// with a zero closing word; the index (+0x508) wraps, the counter at +0x510 is bumped, the semaphore at +0x4F8 is signalled
// and the one at +0x4F0 last, whose result is v0. A zero ring length makes the original break (div by zero).
} // namespace
} // namespace new_batch_main_192_p27
} // namespace gt::game

#define NEW192(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_192_p27::name, gt::ReturnKind::kind)
NEW192(0x088533D0u, func_088533D0, Word);
