// Main-session batch 525: thirty 96-108 byte functions the gate could never run with useful inputs, rewritten as structured C
// from tools.disasm (address by address) with the synthetic input shapes the harness needs (config/synth_shapes.txt).
// A `jal`'s delay slot runs before the callee, a branch-likely's only when taken; the callee-saved registers the original
// keeps values in are set where the asm sets them (a callee may read them) and put back at the end; frames are the original's
// `addiu sp, sp, -N`; v0 ends as the asm leaves it on every exit path, tail calls go through gt::tail_call. No names: none of
// these has evidence. Deliberately absent: 0x08A4D37C's shape (it dereferences only the global 0x08CF68E8, which the shape
// language cannot express — a scene poke, not a shape).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_525 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A `jal`: afterwards `v0` holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// Saves the caller's callee-saved registers selected by `mask` (bit n = s_n) and restores them on scope exit.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, u32 mask) : ctx_(ctx), mask_(mask) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i)
            if (mask_ & (1u << i)) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 mask_;
    u32 saved_[8];
};

// --- circular-list teardown: every node before the sentinel gives up its object at +8, then the node itself -----------
// 0x08C2F9F0 and 0x08C35220 (a0 = the list's sentinel): the first node is word(sentinel); each node's object at +8 is
// released (0x08A5B9EC) and the node freed by 0x08A5BC54(node, 0xC, 4), the walk bound for word(node), until it comes back
// to the sentinel.

// 0x08C30DAC (a0 = first source word, a1 = end, a2 = destination or 0): each source word goes to 0x08B88F44(destination, word)
// and the destination advances by four regardless; v0 = a2 + 4 * words.

// 0x08C3EB78 (a0 = first slot, a1 = end, a2 = an argument): each 8-byte slot's object at +0 answers its first virtual, called
// with (object, a2); v0 = a2.

// 0x08805B1C (a0 = object, a1 = an argument): 0x08B2E434(self, a1), then 0x08B36264(word(self), a1), then 0x08805C70(),
// 0x08B19FA4() and 0x08B19F10(its answer, &local, 0) with two cleared words in front of it.

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.

// 0x0881B950 (a0, a1 = two objects, a2, a3 = two output words): 0x0881B820(first, second, 1) is stored at a2 and
// 0x0881B820(second, first, 1) at a3.

// 0x0884D550 (a0 passed on, a1 = a slot): 0x0884D3D8(a0, a1) answers an object; the slot's object - assert 0x08C9D158 when
// null - answers its virtual +0xDC with (object, 0), and the pair (the first answer, that one) goes to 0x088972BC as a tail call.

// 0x08885EB0 (a0 = this): destructor - vtable word 0x08CC16E8, the base setup 0x0888598C, the object held at +0xC released
// twice (0x08885CEC and 0x08B64654) and the field cleared, then the base vtable word 0x08CBF428, which is also v0.

// 0x089405AC (a0, a1, a2 passed on): 0x0894052C(a0, a1, a2), 0x08940328(a0, a1, a2), 0x08940290(a0, a1), then
// 0x08940218(a0, a1, 1) as a tail call.

// 0x08961310 (a0 = a list's sentinel): every node before the sentinel hands its object at +8 to that object's virtual +0x10
// (called with the object), then 0x08BBC0A0(sentinel) runs and the sentinel is made an empty list.

// 0x0898E41C and 0x08A35978 (a0 = a destination slot): 0x0898E170 / 0x08A354EC fills a local, whose object (assert
// 0x08CA3CB8 / 0x08CACF04 when null) is assigned into the destination unless the destination is the local itself, and the
// local is released.

// 0x08A23F00 (a0 = this): vtable word 0x08CD06F8, the base setup 0x08A23A2C(self), the helper held at +0x18 (with the word at
// +0x14) released through its first virtual and both words cleared, then 0x08A780B0(self) as a tail call.

// 0x08A4D37C: the singleton at 0x08CF68E8, when it is set: 0x08A4DD4C(it), the word is cleared and the instance (read again)
// goes to 0x08A4D308 and then to 0x08B64654 as a tail call (the release chain). Unset, v0 = 0 and nothing else happens.

// 0x08A6538C (a0 = this, a2 passed on): the class word 7 is stored at +4 and the table word 0x08CD29A8 at +0, then the members
// at +8 (0x08A6972C) and +0xC (0x08A75D04 with a2) are set up and 0x08A5D438(self + 0x18) is the tail call.

// 0x08A78D20 (a0 = a destination slot, a1 = a slot holding the object): the object at word(a1) - assert 0x08CB0E38 when null -
// goes to 0x08A77444(&local, object); the destination receives the local's word unless it is the local itself, and the local is
// released.

// 0x08ACCE9C (a0 = object, a2 = a value): the member at this + 0x2C8 is offered the first import with (a0, a1) as they came;
// when that answers 0 the second import gets (member, the value, and a 16-byte scratch on the frame). v0 = v1 = 1 only when
// both answered 0.

// 0x08B5A270 (a0 = a table, a1 = a value): the table's slot number comes from 0x08B5A018(a0, a1); unless it is 0xFF the record
// is prepared (0x08B59B38(table, table + 0x202, 2, slot)) and the word at table + slot * 16 + 8 is the answer (v0 = v1). v0 = 0
// for slot 0xFF.

// --- ranges walked with a destination: v0 ends as the advanced destination -------------------------------------------
// 0x08BF0E8C and 0x08BF100C (a0 = first, a1 = end, a2 = destination): each 36-byte record of [a0, a1) is copied (nine floats:
// eight in pairs from +0, then the one at +0x20) to the destination when it is not null, source and destination advancing
// together. v0 ends as the advanced destination (or a2 itself when the range is empty).
void copy_records(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    if (begin == end) {
        ctx.gpr[2] = destination;
        return;
    }
    u32 source = begin;
    do {
        if (destination != 0u) {
            for (unsigned index = 0u; index < 4u; ++index) {
                put_float(rt, destination + index * 8u, float_at(rt, source + index * 8u));
                put_float(rt, destination + index * 8u + 4u, float_at(rt, source + index * 8u + 4u));
            }
            put_float(rt, destination + 0x20u, float_at(rt, source + 0x20u));
        }
        source += 0x24u;
        destination += 0x24u;
    } while (source != end);
    ctx.gpr[2] = destination;
}

// 0x08C121C8 (a0 = first, a1 = end, a2 = destination): every 16-byte element of [a0, a1) is handed to 0x089FA280 as
// (destination, element) when the destination is not null, both pointers advancing together; v0 = the advanced destination.

// 0x08C2DC4C (a0 = first, a1 = end, a2 = destination): the same walk with four-byte elements handed to 0x08A76ABC.

// 0x08C52288 (a0 = a circular list's head): every node's member at +0x14 is released (0x08B61FC0) when present and the node
// itself is freed (0x08B35254), walking the ring until the next node is the head again. v0 ends as the last free's result (an
// empty ring leaves the caller's v0 untouched).

// 0x08C79E44 (a0 = destination, a1 = source object): the primary vtable of the source is stored at the destination with its
// secondary pointer at the displacement the vtable names (from source +0xC), the shared part is initialised (0x08C786B4) with
// the destination's sub-object, and the same for the source's second vtable (its pointer from source +8 at its own
// displacement). v0 ends as the source's second vtable pointer, a0 as the word at source + 8.

// --- hop chains and destructor-shaped bodies ------------------------------------------------------------------------
// 0x0885E430 (a0 = an object): four getters are chained (0x08916474, 0x08916194, 0x088C7F64, 0x088C78B4), the object's word
// at +0x5AC is flipped to 1 (0x088D7214) and back to 0 (0x088DAFBC), and the member at word(word(object) + 0x3F50) + 0x7C
// finishes as a tail call with 0.

// 0x08869D70 (a0 = an object): 0x08869CCC(object, 0), 0x08869CE8(object, 0), then the block at word(object + 4) + 0x4238 is
// initialised twice (0x0886BFC0, 0x0886BF44) and stepped four times (0x0886B600, which takes no argument register of its own).

// 0x08885E48 (a0 = this): the vtable 0x08CC16E8 is stored, 0x0888598C(this) runs, the owned object at +0xC is released
// (0x08885CEC, then 0x08B64654) and cleared, then the vtable 0x08CBF428 is stored and 0x08B64654(this) finishes.

// 0x0892B974 (a0 = this): the vtable 0x08CC6740 is stored, the member - {pointer, owned} at this + 0x260 - is released through
// the first virtual of its vtable when present (both words cleared), then 0x08B22550(self) runs and 0x08B64654(self) finishes as
// the tail call.

// 0x089BF568 (a0 = this, f12 = a scale): the member at +0x2B0 is locked (0x08B344E0), the scale is kept at +0x244 and in f20,
// the object at +0x264 runs its virtual at +0x6C with the scale in f12, then the member is released (0x08B3457C). f20 comes
// back as the caller left it.
void func_089BF568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const float scale = ctx.fpr[12];
    const float saved_f20 = ctx.fpr[20];
    SavedRegisters saved(ctx, 3u);  // s0, s1
    const u32 member = self + 0x2B0u;
    ctx.gpr[17] = member;
    ctx.gpr[16] = self;
    ctx.fpr[20] = scale;
    call(rt, ctx, 0x08B344E0u, {member});
    ctx.fpr[12] = scale;
    put_float(rt, self + 0x244u, scale);
    const u32 held = word(rt, self + 0x264u);
    ctx.gpr[2] = held;
    if (held != 0u) {
        const u32 function = word(rt, word(rt, held) + 0x6Cu);
        ctx.fpr[12] = scale;
        call_indirect(rt, ctx, function, {held});
    }
    ctx.fpr[20] = saved_f20;
    tail_call(ctx, 0x08B3457Cu, {member});
}

} // namespace
} // namespace new_batch_main_525
} // namespace gt::game

#define NEW525(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_525::name, gt::ReturnKind::kind)
NEW525(0x089BF568u, func_089BF568, Word);
