// New batch (main-session batch 231): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Draft only — not through the differential gate yet. No names: none has evidence.
// Not drafted here (seen, left alone): 0x08882030 (its pivot loop walks 18 words from sp while only the first seven
// are written, so it reads its own saved registers and the caller's frame — the frame has to be modelled word for word
// before the gate can compare it) and 0x08B30A6C (it hands 0x08B308FC and 0x08B30660 an $a1 that only the preceding
// 0x08B2F774 call's leftover can supply, and both callees read $a1 before writing it).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_231_p47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call whose answer is a two-word struct in $v0/$v1 (`lw a1, 0(v1)` and friends read the second word).
struct Pair {
    u32 v0;
    u32 v1;
};
Pair call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return {result.v0, result.v1};
}

// The same for a callee that answers in $f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// s0-s7, fp and f20-f31 are callee-saved: the original keeps values in them and gives the caller's back on every exit.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) gpr_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12u; ++i) fpr_[i] = ctx.fpr[20u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

void swap_floats(Runtime &rt, u32 first, u32 second) {
    const float value = float_at(rt, first);
    put_float(rt, first, float_at(rt, second));
    put_float(rt, second, value);
}

// 0x088C58F0 (a0 = object, a1/a2/a3 = three float outputs, t0/t1/t2 = three word outputs, $f12-$f15 = x/y/z/w, plus
// the two words at the caller's stack top): asks the object's virtual at +8 whether the point is inside, then resolves
// the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the point was hit, else 0.

// 0x08A511E0 (a0 = object, a1 = a name/handle argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.
// Every failure path logs 0x08CF6D34 and returns.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (a null value erases the node and frees it); when the value's object
// answers its +0x28 virtual the value goes through its +0x64 instead; a missing key gets a node built from the key and
// inserted at the lower bound, creating the tree header when the map is empty. When the map empties, the header is
// destroyed and the tree pointer cleared.
void func_08A7A0D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    SavedRegisters saved(ctx);
    // The node's holder takes *value unless it is that very holder (the original compares the addresses).
    const auto assign_value = [&](u32 node) {
        const u32 holder = node + 0x14u;
        if (value != holder) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value)});
    };
    // A key node built beside the tree: an empty holder, a copy of the key, the holder copy, then the insert with the
    // hint (0x08C25E64), which answers the node.
    const auto insert_node = [&](u32 tree, u32 hint, u32 empty, u32 symbol, u32 copy) {
        call(rt, ctx, 0x08A76AA0u, {empty});
        call(rt, ctx, 0x08A6972Cu, {symbol, key});
        call(rt, ctx, 0x08A76ABCu, {copy, empty});
        const u32 node = call(rt, ctx, 0x08C25E64u, {tree, hint, symbol});
        call(rt, ctx, 0x08A5B9ECu, {copy});
        call(rt, ctx, 0x08A69D68u, {symbol});
        call(rt, ctx, 0x08A5B9ECu, {empty});
        return node;
    };
    // The `sltu` result stays in $v0: a node that is already there leaves 0 when no assignment call follows.
    const auto key_below = [&](u32 hint) {
        ctx.gpr[2] = word(rt, key) < word(rt, hint + 0x10u) ? 1u : 0u;
        return ctx.gpr[2] != 0u;
    };
    // The tail every path ends with: a tree that still holds nodes answers its count; an empty one is cleared away.
    const auto finish = [&] {
        const u32 current = word(rt, self + 0x10u);
        const u32 count = word(rt, current + 0x14u);
        if (count != 0u) {
            ctx.gpr[2] = count;
            return;
        }
        put(rt, self + 0x10u, 0u);
        if (current == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        call(rt, ctx, 0x08C25BFCu, {current, word(rt, current + 0x08u)});
        call(rt, ctx, 0x08A5BC54u, {current, 0x240u, 4u});
    };
    if (word(rt, self + 0x10u) == 0u) {
        if (word(rt, value) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 header = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
        const u32 end = header + 4u;
        put(rt, header + 0x14u, 0u);
        put(rt, header + 0x04u, 0u);
        put(rt, header + 0x08u, 0u);
        put(rt, header + 0x0Cu, end);
        put(rt, header + 0x10u, end);
        put(rt, self + 0x10u, header);
        const u32 hint = call(rt, ctx, 0x08C25AF4u, {header, key});
        u32 node = hint;
        if (hint == end || key_below(hint)) node = insert_node(header, hint, frame.at(0x00u), frame.at(0x08u),
                                                              frame.at(0x0Cu));
        assign_value(node);
        return;
    }
    const u32 found = call(rt, ctx, 0x08C25C78u, {word(rt, self + 0x10u), key});
    const u32 tree = word(rt, self + 0x10u);  // read again after the lookup
    const u32 end = tree + 4u;
    if (found == end) {
        if (word(rt, value) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 hint = call(rt, ctx, 0x08C25AF4u, {tree, key});
        u32 node = hint;
        if (hint == end || key_below(hint)) node = insert_node(tree, hint, frame.at(0x04u), frame.at(0x10u),
                                                              frame.at(0x14u));
        assign_value(node);
        return;
    }
    const u32 holder = found + 0x14u;
    if (word(rt, value) != 0u) {
        bool dispatched = false;
        if (word(rt, holder) != 0u) {
            const u32 object = word(rt, holder);
            if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x28u), {object}) != 0u) {
                u32 target = word(rt, holder);
                if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
                call_indirect(rt, ctx, word(rt, word(rt, target) + 0x64u), {target, value});
                dispatched = true;
            }
        }
        if (!dispatched && value != holder) call(rt, ctx, 0x08A5BAD8u, {holder, word(rt, value)});
    } else {
        // The value is gone: the node is removed from the tree and freed, and the tree's count drops.
        const u32 removed = call(rt, ctx, 0x08B5F444u, {found, end});
        call(rt, ctx, 0x08A5B9ECu, {removed + 0x14u});
        call(rt, ctx, 0x08A69D68u, {removed + 0x10u});
        call(rt, ctx, 0x08A5BC54u, {removed, 0x18u, 4u});
        put(rt, tree + 0x14u, word(rt, tree + 0x14u) - 1u);
    }
    finish();
}

// 0x08B036F8 (a0 = object with a candidate count in bits 25-29 of +0x1FC and a byte-pair array at +0x1C0, a1 = a target
// object, a2/a3 = two position sources, t0 = a float distance output, t1 = a vector output, t2 = a float output): walks
// the object's byte pairs, measures each candidate's distance and keeps the nearest one. v0 = the chosen pair's index,
// or -1 when no candidate was closer than zero.

// 0x08C53264 (a0 = a 3x3 matrix in nine words, a1 = the three-float answer, a2 = the three-float right-hand side):
// solves the system on a frame copy — pivots by swapping the matrix's columns and the vector's entries (the pivot is the
// largest magnitude found in the step's column), eliminates below it with 0x08B4D650, then substitutes back into the
// answer. v0 = 1 when it solved, 0 when a pivot was exactly zero.
} // namespace
} // namespace new_batch_main_231_p47
} // namespace gt::game

#define NEW231(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_231_p47::name, gt::ReturnKind::kind)
NEW231(0x08A7A0D8u, func_08A7A0D8, Word);
