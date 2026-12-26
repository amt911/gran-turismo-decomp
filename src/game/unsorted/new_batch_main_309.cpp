// ---- from main-session batch 297 (draft 4ba64c8c0089cec0980629754bdfc78364b50e62) ----
// New batch (main session 297): two large hand-written functions, written from `tools.disasm`. Delay slots are read as
// "before the call / branch" (including the branch-likely nullified ones), `v0` is set where the asm leaves it, and
// every callee-saved register the original keeps a value in (s0-s7, fp, f20-f21) is written where the asm writes it and
// put back at the end. The register `$a1` is read in a few places without a preceding load (`andi v0, $a1, 2`); those
// reads model the register, not a variable the asm loaded.
// Audits: `tools.sp_loads` lists the seven `lw $s2, 0x54($sp)` reloads of func_0897C698; they read back the state word
// the function stores at sp + 0x54 (modelled as `state_slot`), not a callee-saved save.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_297 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// f20-f31 are callee-saved too; the versions that touch them put them back at the end.
class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};

// 0x088BFE70 (a0 = the object, a1 = the two-float position that is read and steered): the steering/obstacle pass.
// The record at *(a0 + 0x24) holds the axis state (byte +0x10, +0x15, +0x51, +0x94, +0x96), the motion weight
// (float +0x20), the distance band (floats +0x58 / +0x5C), the turn-back rate (float +0x7C) and the last steering
// offsets (floats +0x80 / +0x84). *(a0 + 8) is the motion holder (+0x10..0x18 source point, +0x4F4 rate), *(a0 + 0x14)
// the object whose byte +8 / +9 gate the band and the reaction. The first 0x088BF1FC call fills sp + 0xC (the source
// point handed to both calls); the second fills sp + 4 (its x) and sp + 8 (its y). v0 is 0, or the obstacle result when
// the axis kind at +0x96 is none of 1, 2, 5.

// 0x0897C698 (a0 = the handler, a1 = the index, a2 = the held-button object, a3 = the record whose word +0x138 holds
// the option bits): spawns one holder per button that went down or up, from four 8-byte entry tables at 0x08CDE83C
// (four entries), 0x08CDE85C (four), and the two effect tables at 0x08CDE7C8 / 0x08CC62C8 (each ending on the sentinel
// 0x00FFFFFF in the word at the cursor, the mask and held id twelve and eight bytes below it). A holder is a 0x40-byte
// object with vtable 0x08CC9758 or a 0x3C-byte one with vtable 0x08CC9888, built by 0x089D6378(holder, a2, a3, id,
// a1 | 0x10, 0, f12, f13) with the two floats 0x089AA95C answered, wrapped by 0x089D5E8C into a stack slot and handed to
// 0x0897783C before 0x08A5B9EC releases the wrapper. v0 is the state word at sp + 0x54 (1 once a holder was spawned), or
// 1 from the axis-table hit at 0x08CDE83C.
} // namespace
} // namespace new_batch_main_297
} // namespace gt::game

#define MAIN297(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_297::name, gt::ReturnKind::kind)

// ---- from main-session batch 298 (draft 6ae91ee3f322dc5c66c6ea2755ed1309b2d40533) ----
// New batch 298 (main session): two functions no route reaches, written by hand from `tools.disasm` as structured C.
// This is a draft batch: the differential gate has not run on it.
//
//   0x088107A4  formats a value into the object's text slot and draws its digits as quads (a quad atlas reached
//               through the object's +0x224 word), then ends in a tail call.
//   0x088E379C  the destructor body of a large object: releases every owned pointer, tears the element array at
//               +0xC0 down, drops the members' reference counts and destroys the trailing member objects.
//
// Skipped on purpose — 0x08C5EB14 (429 instructions): a libstdc++-shaped numeric-extraction state machine whose
// blocks are entered from the middle through shared labels (two stream-buffer iterators kept in -1-sentinel state,
// several loops with more than one entry edge each). A structured rewrite of that shape would be a guess, not a
// decompilation, so it is left recompiled.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_298 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The FPU's callee-saved f20/f21: the originals keep them on their own stack across every call.
struct FloatSaved {
    AllegrexContext &ctx;
    float f20;
    float f21;
    explicit FloatSaved(AllegrexContext &c) : ctx(c), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~FloatSaved() {
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// ---- 0x088107A4 ----

// ---- 0x088E379C ----

// 0x088E379C (a0 = the object): the destructor body. Two base-part destructors, every owned pointer released, the
// element array at +0xC0 (four 0x2F8-byte elements filled through 0x088E8184, then every element the count at -4
// announces destroyed backwards), the shared members' reference counts dropped, two allocator-carrying members
// released through 0x08B8FE44 + 0x08B35254, and the trailing member objects destroyed. v0 = the last callee's.

} // namespace
} // namespace new_batch_main_298
} // namespace gt::game

#define NEW298(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_298::name, gt::ReturnKind::kind)

// ---- from main-session batch 299 (draft 78c314497340baaf60968ad6fcb6a697cb6a3762) ----
// New batch main 299: two 500-instruction bodies written by hand from `tools.disasm` as structured C. Both are drafts: no
// gate has run them yet (the input shapes they need are written next to the batch's PR).
//
// Delay slots are read as "before the branch / call"; the callee-saved registers the original keeps values in are set where
// the asm sets them and put back at the end; v0 ends as the asm leaves it. No names: none has evidence.
//
// 0x0888329C: `self` (a0) gets the resource at a1 applied to its per-object table, through the object func_0886F8D4 answers
// (see the comment on the function). 0x08A425E4: the serializer of a DOM node into an XML-like string (see its comment).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_299 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// --- shared helpers ------------------------------------------------------------------------------------------------------
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the caller's registers as after the original's `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with its argument registers set the way the original sets them before the `jal` (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments ($f12, $f13, ...) for a callee that reads them.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call, the `lw v1, 0(object); lw v0, slot(v1); jalr v0` shape: v1 = the vtable, v0 = the function, then the call.
inline u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// Four floats copied as words (the asm's four `lwc1` / `swc1` pairs).
inline void copy4(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}
// Allegrex `ins`: `size` bits of `value` (from bit 0) into `target` at `position`.
inline u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
inline s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// $f20 / $f21, which func_0888329C saves and restores.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx), f20_(ctx.fpr[20]), f21_(ctx.fpr[21]) {}
    ~SavedFloats() {
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float f20_;
    float f21_;
};

// --- 0x0888329C ----------------------------------------------------------------------------------------------------------
// One float row of the resource object: the `lw v1, 0(object); lw v0, 0xC4(v1); jalr v0` shape with a0 = the object,
// a1 = 0 and a2 = the record's signed halfword index; the answer is a pointer to four floats.
s32 signed_index(Runtime &rt, u32 address) { return signed_half(rt, address); }

u32 row_of(Runtime &rt, AllegrexContext &ctx, u32 object, u32 index) {
    return call_slot(rt, ctx, object, 0xC4u, {object, 0u, index});
}
// The one-time halfword fill of a record: up to 18 entries of the name table at `table`, looked up through the object's
// slot (`0x54` or `0x60`), stored at fields+2, +4, ... +0x24. A null entry or an empty name ends the fill.
void fill_halfwords(Runtime &rt, AllegrexContext &ctx, u32 object, u32 fields, u32 table, u32 slot) {
    for (u32 i = 0u; i < 18u; ++i) {
        const u32 entry = word(rt, table + 4u * i);
        if (entry == 0u) return;
        if (static_cast<std::int8_t>(rt.memory().load8(entry)) == 0) return;
        put16(rt, fields + 2u + 2u * i, call_slot(rt, ctx, object, slot, {object, entry}));
    }
}

// --- 0x08A425E4 ----------------------------------------------------------------------------------------------------------
// The empty game string: its rep sits at 0x08D74FD0, its data pointer 0xC bytes in.
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

// 0x08A425E4 (out = a0, node = a1, name = a2, depth = a3): serializes `node` into the game string at `out` (v0 = out). The
// name is a game string: when its rep's first word is zero (an empty name) the node is a container and only its children are
// written, each through `name = child->slot 0xC`, func_08A4101C(node, name) and func_08A42370(found, name, depth + 1).
// With a name, `depth` spaces of indentation are built at the frame +0x54 and moved into the holder at +0x48 (only when
// depth > 0), then "<" + name, then every attribute of func_08A41554(node): " " + name, "=\"", its value
// (func_08A40FB0(node, name)->+0x44) and "\""; then, if the node's own value (+0x44) or its children (func_08A416BC) are
// not empty, ">", the value, and one recursive write per child (with "\n" after the value and the indentation before the
// closing tag when there are children) followed by "</" + name + ">\n"; when both are empty, " />\n" instead. Every
// temporary string is released through its use count, and the "HObject" / "MDomNodeList" / "MDomNode" / "HArray" checks are
// func_08A5BB7C calls (a `jr ra` stub in this build, so the code continues with the null pointer, as the original does).
} // namespace
} // namespace new_batch_main_299
} // namespace gt::game

#define MAIN299(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_299::name, gt::ReturnKind::kind)

// ---- from main-session batch 300 (draft ebbf21f03c2a094e1225537488ba53ef57b21c99) ----
// New batch main-300 (draft, unverified): structured C from tools.disasm, in the style of new_batch_3.cpp.
//
// The batch named three functions. One is drafted here; two were skipped this pass, with what they are written down so the
// next attempt does not start from zero (both are far too entangled to transcribe by hand without a case the gate can run):
//  - 0x088877DC (460 insns, a0/a1/a2): a range insert into a container of 8-byte elements whose second word is a reference
//    counted pointer — the release sequence is the shared_ptr one (atomic use count at +4, weak count at +8, the virtual
//    dispose at vtable +8 and destroy at +0xC), the incoming range is a virtual container (a2: slots 0x18/0x1C/0x20/0x24)
//    and the work is handed to 0x08BA7B0C / 0x08BA82A8 / 0x088875CC. The refcount transfers and the copies interleave in a
//    way that decides the container's final contents, so a draft would be a guess.
//  - 0x08C5C4B4 (495 insns, eight arguments a0-a3/t0-t3): a merge over two {data, limit} ranges with a dynamic alloca of
//    4 * t1 entries, per-position virtual fetches (vtable slots 0x24/0x28) and a comparator, answering a two-word range.
// 0x08C518D4 is drafted below: libstdc++'s _Rb_tree::_M_insert_unique_(hint, value), whose source-level shape is known from
// its siblings (the tree_insert_hint family of hot_batch_103/123); the inlined key order is decoded from this function's own
// compare blocks.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_300 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the prologue saves (s0-s2) and the epilogue restores.
struct Saved {
    AllegrexContext &ctx;
    u32 regs[3];
    explicit Saved(AllegrexContext &c) : ctx(c), regs{c.gpr[16], c.gpr[17], c.gpr[18]} {}
    ~Saved() { for (unsigned i = 0; i < 3; ++i) ctx.gpr[16 + i] = regs[i]; }
};

// The tree's key, 16 bytes (at node + 0x10; the value argument of the insert starts with it): a flag byte at +0, the bytes
// themselves at +4, a signed length at +8 and a word at +0xC that 0x08C51360 copies along but the order never reads.
// The order the compare blocks of 0x08C518D4 implement: the flag first (0 below non-zero), then the length (signed, the
// shorter key first, whatever its bytes say), and only when the lengths are equal the bytes (unsigned, first difference).
bool key_less(Runtime &rt, u32 left, u32 right) {
    const u32 left_flag = rt.memory().load8(left);
    const u32 right_flag = rt.memory().load8(right);
    if (left_flag == 0u && right_flag != 0u) return true;
    if (left_flag != 0u && right_flag == 0u) return false;
    const s32 left_length = static_cast<s32>(word(rt, left + 8u));
    const s32 right_length = static_cast<s32>(word(rt, right + 8u));
    if (left_length != right_length) return left_length < right_length;
    if (left_length <= 0) return false;
    const u32 left_data = word(rt, left + 4u);
    const u32 right_data = word(rt, right + 4u);
    for (s32 i = 0; i < left_length; ++i) {
        const u32 a = rt.memory().load8(left_data + static_cast<u32>(i));
        const u32 b = rt.memory().load8(right_data + static_cast<u32>(i));
        if (a < b) return true;
        if (b < a) return false;
    }
    return false;
}

} // namespace
} // namespace new_batch_main_300
} // namespace gt::game

#define NEW300(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_300::name, gt::ReturnKind::kind)

// ---- from main-session batch 301 (draft a8edf057bd86ca28f799d3e249f59e0784f30957) ----
// New batch main 301: two functions no route reaches, written by hand from `tools/disasm` as structured C. This is a
// draft batch, not yet verified by the differential gate.
//
// Both take pointers the synthetic generator cannot shape from the code alone: the shapes for them are in
// The input shapes the synthetic generator needs for them travel with the batch (the format of
// config/synth_shapes.txt, one line per address): 0x08B6D6B4's weight array and 0x08C17E04's comparator.
// Audits: `tools.frame_audit` 0 wrong, `tools.literal_check` 0 missing, `tools.arg_reads` clean, and `tools.sp_loads`
// reports two `lw $s0` the C++ models as the comparator copies' end pointer (0x08C18064 reads the heap copy's +0x40,
// 0x08C183C4 the per-element copy's +0x40; s0 is a scratch register there, not a saved one).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_301 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The original's element copies (`lwc1`/`swc1` and `lw`/`sw` pairs): whole words, no float conversion.
void copy_words(Runtime &rt, u32 to, u32 from, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// 0x08C17E04's comparator, a 0x4C-byte object: +0x00 a word, +0x04..+0x30 floats with two flag bytes at
// +0x10/+0x11, +0x34/+0x38 words, +0x3C/+0x40/+0x44 a vector of 16-byte items (begin/end/capacity) whose storage
// 0x08A5BC20(bytes, 4) allocates and 0x08C15F9C(begin, end, storage, tag) fills, and +0x48 one more word.
// A by-value copy of it (0x08C17E24-0x08C17F44 and the same block four times more): every field but the two bytes
// +0x12/+0x13, which the original leaves as the stack had them.
void copy_comparator(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 tag) {
    put(rt, to, word(rt, from));
    for (u32 offset = 0x04u; offset <= 0x0Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
    put8(rt, to + 0x10u, byte_u(rt, from + 0x10u));
    put8(rt, to + 0x11u, byte_u(rt, from + 0x11u));
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
    const u32 begin = word(rt, from + 0x3Cu);
    const u32 end = word(rt, from + 0x40u);
    const u32 bytes = (end - begin) & 0xFFFFFFF0u;  // `ins rt, zero, 0, 4`
    put(rt, to + 0x3Cu, 0u);
    put(rt, to + 0x40u, 0u);
    put(rt, to + 0x44u, 0u);
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, to + 0x44u, storage + bytes);
    put(rt, to + 0x3Cu, storage);
    put(rt, to + 0x40u, storage);
    put(rt, to + 0x40u, call(rt, ctx, 0x08C15F9Cu, {begin, end, storage, tag}));
    put(rt, to + 0x48u, word(rt, from + 0x48u));
}
// 0x08BF5B28(begin, end, tag) closes the vector and 0x08A5BC54(begin, (capacity - begin) & ~0xF, 4) frees a non-empty
// storage; v0 ends as the last of those two calls left it.
void destroy_comparator(Runtime &rt, AllegrexContext &ctx, u32 object, u32 tag) {
    call(rt, ctx, 0x08BF5B28u, {word(rt, object + 0x3Cu), word(rt, object + 0x40u), tag});
    const u32 begin = word(rt, object + 0x3Cu);
    if (begin == 0u) return;
    const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, object + 0x44u) - begin) >> 4) << 4;
    call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
}

// 0x08B6D6B4 (a0 = weights, a1 = out, a2 = bit, a3 = count, t0 = table index, t1 = values): a rolling-digit value. The
// `count` weights against the `count` int values ending at bit / 8 are convolved into rows + 1 sums
// (rows = the table's 0x08C9664C entry); the top row is carried down in base 256 into a digit array; the value is
// scaled by 2^bit, split into a wheel position (0..7) and a fraction, the fraction is carried back into the digits, the
// digits go through the 2^exponent scaling and the coefficient series at 0x08C96620, and the table index picks the three
// output floats: 0 leaves only out[0] (the sum of the series), 3 the accumulated wheel, 1, 2 and above 3 the pairs.
// v0 = the wheel position's low three bits.

} // namespace
} // namespace new_batch_main_301
} // namespace gt::game

#define NEWMAIN301(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_301::name, gt::ReturnKind::kind)

// ---- from main-session batch 304 (draft eeb193e6d7d498ff4c27b1e9e476da4f43b482c7) ----
// Main-session batch 304: two long functions (555 instructions each) of the game's container glue, written as structured C
// from tools.disasm.
//
// 0x08AAA2C0 builds a named registry: it clears the map living inline at this + 8 and inserts 17 entries, each a string
// temporary (a key) turned into a node {descriptor, 0} by func_08C338D4(this + 8, key) + func_08B62344(8), then walks the
// second name table under the count 0x08CDF7C0, filling every node's second word with its index.
//
// 0x08BB43C8 inserts a counted pointer (`value`) into a vector of counted pointers before `position`. The elements are
// use-counted nodes (count at +0x10, payload at +0xC); the storage of the vector and the nodes come from pool allocators:
// the vector's buffer from the first-fit pool behind func_08BB6964 (state 0x08D75F5C, banked in hot_batch_113, whose
// first-fit/grow body the original inlines here), and a released node's payload / the node itself from the size-class
// registry behind func_08BB1F48 (banked in hot_batch_81, hot_batch_92 and hot_batch_113) through func_08BB1D0C.
// The inlined allocate is done by calling func_08BB6964 (the same body); what differs from the original is only v0 inside
// pool_row on a cache hit, and no caller there leaves v0 unread: each goes on to another call first.
//
// Neither function has been verified by a gate yet: both read containers whose invariants the synthetic generator cannot
// build (an empty std::map header, a vector whose {begin, end, capacity} agree), so the shape lines in
// /tmp/claude-1000/shapes_main304.txt are best effort and the gate may report them "not comparable".
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_304 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08AAA2C0: the named registry's constructor.

// 0x08AAA2C0 (this = a0): func_08AA97D4(this) resets this + 8's map, then the 17 name entries of the table 0x08CDF7C4 ..
// 0x08CDF804 are inserted in ascending address order (each with its own descriptor word 0x08CD53A8 + 0x20 * i, its own
// string temporary at frame + 0x68 - 4 * i and its own scratch byte at frame + 0x23 - i for the constructor, frame + 0x11 - i
// for the release), and finally the index loop over the second table 0x08CFF7D8 (count re-read from 0x08CDF7C0 every round)
// writes the position into each node's second word.
// v0 = 0 on every exit: the count it loads when that is already 0, the `sltu` that ends the loop otherwise.

// -------------------------------------------------------------------------------------------------------------------------
// 0x08BB43C8: the vector insert of a counted pointer.

// The size-class registry behind func_08BB1F48 (its rows at registry + 0x24 .. + 0x28, the row of the last size asked for
// cached at +0x34): the row for `size`, looked up by the binary search func_08BB1D0C with the comparator 0x08BB1B40 when the
// cache holds another size. `size` is written at `key_slot` as the original does.
u32 pool_row(Runtime &rt, AllegrexContext &ctx, u32 key_slot, u32 size) {
    const u32 registry = call(rt, ctx, 0x08BB1F48u);
    put(rt, key_slot, size);
    u32 row = word(rt, registry + 0x34u);
    if (row == 0u || word(rt, row + 0x10u) != size) {
        row = word(rt, call(rt, ctx, 0x08BB1D0Cu, {word(rt, registry + 0x24u), word(rt, registry + 0x28u), key_slot, 0x08BB1B40u}));
        put(rt, registry + 0x34u, row);
    }
    return row;
}

// Puts `item` on the free chain of `row`: the row's +0x1C count goes down, the chain head (+0xC) takes it and its first word
// keeps the old head. v0 = the new count.
u32 pool_push(Runtime &rt, u32 row, u32 item) {
    const u32 count = word(rt, row + 0x1Cu);
    const u32 head = word(rt, row + 0xCu);
    put(rt, row + 0x1Cu, count - 1u);
    put(rt, item, head);
    put(rt, row + 0xCu, item);
    return count - 1u;
}

// The release of one counted node: its count (+0x10) drops by one and, when that reached zero, its payload (+0xC) goes back
// to the 4-byte class, the word is cleared, func_08BB1FF0(node) runs (the chain release) and the node itself goes to the
// 0x14-byte class. v0 = the stepped count, or the last class count - 1.
u32 release_counted(Runtime &rt, AllegrexContext &ctx, u32 key_slot, u32 node) {
    const u32 count = word(rt, node + 0x10u) - 1u;
    put(rt, node + 0x10u, count);
    if (count != 0u) return count;
    const u32 payload = word(rt, node + 0xCu);
    const u32 payload_row = pool_row(rt, ctx, key_slot, 4u);
    if (payload != 0u) (void)pool_push(rt, payload_row, payload);
    put(rt, node + 0xCu, 0u);
    (void)call(rt, ctx, 0x08BB1FF0u, {node});
    const u32 node_row = pool_row(rt, ctx, key_slot, 0x14u);
    return pool_push(rt, node_row, node);
}

// The block pool's first-use set-up behind the guard byte 0x08D75F50: the state block at 0x08D75F5C gets its empty ring
// (head and the block vector's begin both point at state + 0xC), the growth size 0x1001 and zeroed counters.
void pool_setup(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(guard))) != 0) return;
    if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, state + 0x18u, 0x1001u);
    put(rt, state, 0u);
    put(rt, state + 4u, 0u);
    put(rt, state + 8u, 0u);
    put(rt, state + 0x14u, 0x08D75F68u);
    put(rt, state + 0x1Cu, 0u);
    put(rt, state + 0x20u, 0u);
    put(rt, state + 0x24u, 0u);
    put(rt, state + 0xCu, 0x08D75F68u);
    put(rt, state + 0x10u, 0u);
    (void)call(rt, ctx, 0x08B64494u, {guard});
    (void)call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
}

// The block pool's free step (state 0x08D75F5C): `block` (its size in 8-byte units at +4) goes back into the address-ordered
// ring at the head (+0x14), merged with the following / preceding block when they touch, with the in-use counter (+0x20)
// lowered and the head moved to the block it was inserted after.
void pool_release(Runtime &rt, u32 block) {
    constexpr u32 state = 0x08D75F5Cu;
    u32 at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < block;
        const u32 next = word(rt, at);
        if (below && block < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || block < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 after = word(rt, at);
    if (block + (size << 3u) != after) {
        put(rt, block, after);
    } else {
        put(rt, block + 4u, size + word(rt, after + 4u));
        put(rt, block, word(rt, after));
    }
    const u32 at_size = word(rt, at + 4u);
    if (block != at + (at_size << 3u)) {
        put(rt, at, block);
    } else {
        put(rt, at + 4u, at_size + word(rt, block + 4u));
        put(rt, at, word(rt, block));
    }
    put(rt, state + 0x14u, at);
}

} // namespace
} // namespace new_batch_304
} // namespace gt::game

#define NEW304(address, name, kind) GT_DECOMP(address, gt::game::new_batch_304::name, gt::ReturnKind::kind)

