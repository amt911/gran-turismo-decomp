// Hot batch 312: script-binding registrations and a few other functions no route reaches, written by hand from
// `tools.disasm` and verified by synthetic cases (binding tables that register the methods of a script class, an
// index accessor, a line reader and a flag-array builder).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <iterator>
#include <utility>

namespace gt::game {
namespace hot_batch_312 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers (s0-s7, f20-f31): a function that sets them leaves the caller's values back on return.
class SavedRegisters {
public:
    explicit SavedRegisters(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
};

// The `std::string` representation every empty string shares.
constexpr u32 kEmptyStreamText = 0x08D74FD0u;

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared
// empty representation is left alone, otherwise 0x08B60804 decrements the count and 0x08B8542C frees the representation at zero or
// below. v0 / a0 / a1 are left as the original leaves them.
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data) {
    const u32 representation = data - 0xCu;
    ctx.gpr[3] = data;
    ctx.gpr[2] = kEmptyStreamText;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (representation == kEmptyStreamText) return;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    ctx.gpr[5] = frame.at(0u);
    if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
}

// One registration call of a script object, `target(object, name, ...)`: with a callback, optionally with a third argument (the same callback, zero or
// a value), after setting s0 or, for a record, with a copy of the member-pointer record `callback` (two words) stored in the frame at `extra`.
enum class StepKind { Callback, SameThird, ZeroThird, Third, SetS0, Record };

struct Step {
    u32 target;
    StepKind kind;
    u32 name;
    u32 callback;
    u32 extra;
};

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SlotRegisters {
public:
    SlotRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SlotRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SlotRegisters(const SlotRegisters &) = delete;
    SlotRegisters &operator=(const SlotRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// Constructor-time registration of a script object (a0 = the object) in a frame of `frame_bytes`: the constructor builds the string `text` into the
// slot at sp + 4 (0x08B85EB8), has the object's virtual +0x108 take it, drops it, asks `handle_source` for a handle (released 0x08A5BA08 when set) and
// replaces the handle kept at +0x38 (the old one released by 0x08A5B930); `call` then runs one registration, `target(object, ...)`, after the other.
// `saves` are the stores of the original's prologue.
// The destructor gives the frame and the callee-saved registers back; v0 is the last call's.
class ScriptRegistrationWithSource {
public:
    ScriptRegistrationWithSource(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 frame_bytes, u32 text, u32 handle_source,
                       std::initializer_list<SavedSlot> saves)
        : rt_(rt), ctx_(ctx), self_(ctx.gpr[4]), frame_(ctx, frame_bytes), saved_(rt, ctx, frame_, saves) {
        const u32 slot = frame_.at(4u);
        ctx_.gpr[18] = self_;
        ctx_.gpr[16] = slot;
        ctx_.gpr[2] = word(rt_, self_);
        ctx_.gpr[17] = word(rt_, ctx_.gpr[2] + 0x108u);
        call_set(rt_, ctx_, 0x08B85EB8u, {slot, text, frame_.at(1u)});
        call_set(rt_, ctx_, ctx_.gpr[17], {self_, slot});
        drop_string_reference(rt_, ctx_, frame_, word(rt_, slot));
        const u32 handle = call_set(rt_, ctx_, handle_source, {});
        ctx_.gpr[16] = handle;
        if (handle != 0u) call_set(rt_, ctx_, 0x08A5BA08u, {handle});
        const u32 previous = word(rt_, self_ + 0x38u);
        ctx_.gpr[2] = previous;
        ctx_.gpr[4] = previous;
        if (previous != 0u) call_set(rt_, ctx_, 0x08A5B930u, {previous});
        put(rt_, self_ + 0x38u, handle);
    }

    u32 object() const { return self_; }
    u32 slot(u32 offset) { return frame_.at(offset); }

    // One call `target(object, arguments...)`; the registers a0-a3 and t0-t3 hold the arguments afterwards as the callee left a copy of them.
    u32 call(u32 target, std::initializer_list<u32> arguments) {
        unsigned reg = 4u;
        ctx_.gpr[reg++] = self_;
        for (const u32 argument : arguments) {
            if (reg <= 11u) ctx_.gpr[reg++] = argument;
        }
        const GuestResult result = call_guest(rt_, ctx_, target, {}, {});
        ctx_.gpr[2] = result.v0;
        ctx_.gpr[3] = result.v1;
        ctx_.fpr[0] = result.f0;
        return result.v0;
    }

private:
    psprecomp::Runtime &rt_;
    psprecomp::AllegrexContext &ctx_;
    u32 self_;
    GuestFrame frame_;
    SlotRegisters saved_;
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_312
} // namespace gt::game

#define HOT312(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_312::name, gt::ReturnKind::kind)
// HOT312(0x08A3B5CCu, func_08A3B5CC, Word);  // no comparable synthetic case yet
// HOT312(0x08A2E8CCu, func_08A2E8CC, Word);  // no comparable synthetic case yet
