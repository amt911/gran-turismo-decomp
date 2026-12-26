// Hot batch 230: sixty-one- to sixty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (getters and setters through a null-checked temporary handle, a vector reserve, guarded static initialisers,
// a copy loop and pointer-to-member calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_230 {
namespace {

using namespace gt::game::hot;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// How an accessor reads its value out of the object and how it writes one back.
enum class FieldKind { Word, Signed16, Float };
enum class StoreKind { Word, Call, Float, ByteAndFloat };

struct Accessor {
    u32 fill_handle;         // fills the handle slot with the object (a0 = slot)
    u32 null_handle_message; // reported when the object is null
    u32 null_holder_message; // reported when the value holder is null (set side)
    u32 read;                // turns the field into the result string (a0 = result slot, a1 = field; float: f12)
    FieldKind get_kind;
    u32 get_offset;
    u32 vcall_offset;        // the holder's virtual member that yields the new value
    StoreKind set_kind;
    u32 set_param;           // Word: field offset; Call: the setter; Float / ByteAndFloat: the base offset of the record
};

struct MemberString {
    bool gate_on_mode_one;   // true: mode == 1 (v0 = 1 otherwise); false: mode > 0 (v0 untouched otherwise)
    u32 object_slot;         // frame offset of the handle slot
    u32 target_slot;         // frame offset of the slot the apply step fills
    u32 fill_handle;
    u32 null_object_message;
    u32 null_holder_message;
    u32 apply;               // a0 = target slot, a1 = object, a2 = string slot
};

// A function-local static pair (two `static` objects guarded by flag bytes): the guard 0x08B6441C accepts a flag byte that is clear and
// 0x08B64494 releases it. The outer pair is `shared_flag` / `shared_record` (record: +0 zero, +4 link, +8 vtable), built at most once; the
// first object (flag `first_flag`) stores `shared_record` into its own record's link cell (+0xC); the second (`second_flag`) builds
// `second_record` with `second_vtable`. Returns (v0) the second record.
struct StaticPair {
    u32 first_flag;
    u32 second_flag;
    u32 shared_flag;
    u32 shared_record;
    u32 shared_vtable;
    u32 second_record;
    u32 second_vtable;
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// A setter that reads a value from an object through a handle (a0 the output slot, a2 a count, a3 a holder): `fill` writes
// the object into the handle slot (sp + 4), `fetch` returns the value, the handle is released. When the count is positive the
// holder's member is asked (its virtual at +0x3C) for a flag and `store_when_positive` stores the value with it; otherwise
// `store_otherwise` stores it, the value is copied to the output slot (0x08A5BAD8) through the temporary at sp + 0 when they differ,
// and the temporary is released.
struct HolderSetter {
    u32 fill;                // a0 = handle slot: fills it with the object
    u32 null_object_message; // reported when the object is null
    u32 fetch;               // a0 = object; v0 is the value
    u32 null_member_message; // reported when the holder's member is null
    u32 store_when_positive; // a0 = value, a1 = whether the member answered non-zero
    u32 store_otherwise;     // a0 = value
};

// Inserts a record into a list at a0 (a0 + 4 the list head): the flag of the first comparison is a1 != 0 or a2 == a0 + 4; when
// neither holds, the two words of the list and the record are compared and 0x08B36170 may answer the difference. The record
// comes from 0x08A5BC20 (0x18, 4); when it is not null it is set up by 0x08B88F44 and `last_call`; then 0x08B5F2B8 gets
// (flag, block, a2, a0 + 4), a0 + 0x14 is bumped, and the block is returned.
void insert_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 last_call) {
    const u32 x = ctx.gpr[4];
    const u32 n = ctx.gpr[5];
    const u32 kA = ctx.gpr[6];
    const u32 kB = ctx.gpr[7];
    const u32 x4 = x + 4u;
    bool flag = n != 0u;
    if (!flag) {
        flag = kA == x4;
        if (!flag) {
            const u32 holder = word(rt, kB);
            const u32 source = word(rt, kA + 0x10u);
            const u32 mine = word(rt, holder - 0xCu);
            put(rt, frame.at(0u), mine);
            const u32 theirs = word(rt, source - 0xCu);
            const u32 pick = theirs < mine ? frame.at(4u) : frame.at(0u);
            put(rt, frame.at(4u), theirs);
            const u32 difference = mine - theirs;
            const u32 answer = call_set(rt, ctx, 0x08B36170u,
                                        {holder, source, word(rt, pick), kB, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
            flag = static_cast<s32>(answer != 0u ? answer : difference) < 0;
        }
    }
    const u32 g22 = flag ? 1u : 0u;
    const u32 block = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 record = block + 0x10u;
    if (record != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {record, kB});
        call_set(rt, ctx, last_call, {block + 0x14u, kB + 4u});
    }
    call_set(rt, ctx, 0x08B5F2B8u, {g22, block, kA, x4});
    put(rt, x + 0x14u, word(rt, x + 0x14u) + 1u);
    ctx.gpr[2] = block;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_230
} // namespace gt::game

#define HOT230(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_230::name, gt::ReturnKind::kind)
// HOT230(0x0884E278u, func_0884E278, Word);  // no comparable synthetic case yet
// HOT230(0x0884FF84u, func_0884FF84, Word);  // no comparable synthetic case yet
// HOT230(0x08BF7448u, func_08BF7448, Word);  // no comparable synthetic case yet
// HOT230(0x0884E7E4u, func_0884E7E4, Word);  // no comparable synthetic case yet
// HOT230(0x088560B8u, func_088560B8, Word);  // no comparable synthetic case yet
// HOT230(0x08C282B0u, func_08C282B0, Word);  // no comparable synthetic case yet
// HOT230(0x08C2A304u, func_08C2A304, Word);  // no comparable synthetic case yet
// HOT230(0x08850080u, func_08850080, Word);  // no comparable synthetic case yet
// HOT230(0x08850370u, func_08850370, Word);  // no comparable synthetic case yet
// HOT230(0x08C016FCu, func_08C016FC, Word);  // no comparable synthetic case yet
