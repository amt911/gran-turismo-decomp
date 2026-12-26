
// ===== merged from draft batch 48 (mergedrafts.sh) =====
// Main-session batch 48: five of the ten seeded functions (the extra seeds made them emittable), written by hand as
// structured C from `tools.disasm` (a reading aid only, never the source). No names: none has evidence.
// Left recompiled (not written, not registered — the reading was not certain enough to hand over for the gate):
//   0x08BB35FC, 0x08BB4C74 — the pool allocator's vector growth: a free-list search whose duplicated blocks (0x8BB3858 /
//     0x8BB3878, exits through 0x8BB3890 / 0x8BB3894) I could not pin down with confidence. One body, two instances.
//   0x08B789A4 — a stdio read loop (0x08B789A4) with twelve labels sharing state in the FILE at a1; the same doubt.
//   0x08C66844, 0x08C67F3C — the vsscanf-shaped formatter pair: an in-loop stack allocation (subu sp, sp, v0 with ins
//     rounding) plus a character-scanning state machine; not certain enough.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_48 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
float f32(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call that also keeps $f0 flowing: the original reads $f0 left over from a callee that may not write it, so the
// caller's $f0 has to be the one the callee starts from (call_guest hands the callee the caller's registers).
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats, float &f0) {
    ctx.fpr[0] = f0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    f0 = result.f0;
    return result;
}

// A 64-bit value as the guest passes it: low word in the first argument, high word in the second.
struct DoublePair {
    u32 low;
    u32 high;
};

// A parameter field of the 24-byte block: a '-' in the field's head negates the entry, and the two bytes after it are the
// column and row of the float table (entry 4 * (4 * first + second)).
float table_entry(Runtime &rt, u32 table, u32 field) {
    const u32 first = byte(rt, field + 1u);
    const u32 second = byte(rt, field + 2u);
    const float value = float_at(rt, table + 4u * (4u * first + second));
    return byte(rt, field) == 0x2Du ? -value : value;
}

// The shared clamp-and-convert step: the value clamped to [-1, 1] through 0x08B70F28 (a float -> a double pair in v0:v1),
// then 0x08B666E8 and 0x08B71EC8 on the pair. A value at the top of the range skips the first call, which is given the
// constant pair 0 / 0x3FF00000 instead. $f0 is the chain's own (it is read after it, before the next call).
DoublePair unit_pair(Runtime &rt, AllegrexContext &ctx, float value, float &f0) {
    DoublePair pair{0u, 0x3FF00000u};
    if (value < -1.0f) {
        f0 = -1.0f;
        const GuestResult first = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {-1.0f}, f0);
        pair = {first.v0, first.v1};
    } else if (value < 1.0f) {
        f0 = 1.0f;
        const GuestResult first = call_f(rt, ctx, 0x08B70F28u, {0u, 0x3FF00000u}, {value}, f0);
        pair = {first.v0, first.v1};
    } else {
        f0 = 1.0f;
    }
    const GuestResult second = call_f(rt, ctx, 0x08B666E8u, {pair.low, pair.high}, {}, f0);
    const GuestResult third = call_f(rt, ctx, 0x08B71EC8u, {second.v0, second.v1}, {}, f0);
    return {third.v0, third.v1};
}

// 0x088813A8 (a0 = a context object, a1 = the object it drives): when the driven object's flag bit 1 is set it is cleared
// (after two 0x0886XXXX checks), then the first virtual of a1 and 0x0886B0F8 give a scale, a 0x30-byte callback block is
// filled on the stack (scaled factor at +0x48, sub-block pointers), the driver's virtual at slot 8 consumes it, and every
// counted object the block held is released.

} // namespace
} // namespace new_batch_main_48
} // namespace gt::game

#define MAIN48(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_48::name, gt::ReturnKind::kind)

// ===== merged from draft batch 51 (mergedrafts.sh) =====
// New batch (main session 51): functions the extra seeds made emittable, written as structured C from
// `tools.disasm`. Every body keeps the original's call order, its delay slots (a value a delay slot sets is
// set before the call), the argument registers each callee gets, and the register v0 ends in on every exit
// path. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_51 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee-saved registers a function keeps live, given back when it returns (its epilogue reloads them).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            entry_[count_].reg = reg;
            entry_[count_].value = reg < 32u ? ctx.gpr[reg] : std::bit_cast<u32>(ctx.fpr[reg - 32u]);
            ++count_;
        }
    }
    ~SavedRegs() {
        for (unsigned i = count_; i > 0u; --i) {
            if (entry_[i - 1u].reg < 32u) ctx_.gpr[entry_[i - 1u].reg] = entry_[i - 1u].value;
            else ctx_.fpr[entry_[i - 1u].reg - 32u] = std::bit_cast<float>(entry_[i - 1u].value);
        }
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    struct Entry {
        unsigned reg;
        u32 value;  // float registers keep their bits
    };
    AllegrexContext &ctx_;
    Entry entry_[24]{};
    unsigned count_;
};

// 0x08B73410 (a0 = byte stream, a1 = its end, a2 = state, a3 = out object): a byte-code interpreter. Each
// round reads one opcode byte; 0x40..0x7F add (opcode & 0x3F) * word(out+0x9B8) to the accumulator at
// out+0x9AC, 0x80..0xBF store a decoded value in entry[opcode & 0x3F], 0xC0..0xFF clear entry[opcode & 0x3F],
// and 0x00..0x2F is a jump table of 48 entries. The loop ends when the read position reaches `end` or the
// accumulator stops being below word(state+0x4D0); v0 is then 0, or the unknown-opcode handler's result.
// a3+0x998 is cleared on entry. An entry is {value at +0, type at +4} (eight bytes); `out` doubles as the
// accumulator/state block (0x9A0..0x9C0) and as the saved copy case 0x0A pushes onto the stack.

// 0x088046AC (a0 = 1 builds the table, a0 = 0 destroys it, a1 = 0xFFFF is the mode word): 21 registrations of
// one script class. A build round registers `object + 0x18` with its name (0x08B1D5B0, or 0x08B1D4DC with 2
// for one row), then has 0x08B1DDEC bind it to `object` with the common 0x08D68A94 and a second name; the last
// row is a tail call. The destroy path releases the 21 objects at 0x08CE1450 + 0x28 * i in ascending order and
// tail-calls the last. Any other (a0, a1) returns 0xFFFF.
namespace batch_51_table {
struct Row {
    u32 object;  // the second object; the registered one is object + 0x18
    u32 name;
    u32 second_name;
    bool add_two;  // the first call is 0x08B1D4DC(object + 0x18, 2)
};
constexpr u32 kObjects = 0x08CE1450u;
constexpr u32 kObjectStride = 0x28u;
constexpr u32 kRowCount = 21u;
constexpr Row kRows[kRowCount] = {
    {0x08CE1770u, 0x08C97760u, 0x08C97768u, false},
    {0x08CE1748u, 0x08C97760u, 0x08C97774u, false},
    {0x08CE1720u, 0x08C97784u, 0x08C97788u, false},
    {0x08CE16F8u, 0x08C977A0u, 0x08C977ACu, false},
    {0x08CE16D0u, 0x08C977A0u, 0x08C977C0u, false},
    {0x08CE16A8u, 0x08C977A0u, 0x08C977D4u, false},
    {0x08CE1680u, 0x08C977E8u, 0x08C977F4u, false},
    {0x08CE1658u, 0x08C977E8u, 0x08C9780Cu, false},
    {0x08CE1630u, 0x08C977E8u, 0x08C97824u, false},
    {0x08CE1608u, 0x08C9783Cu, 0x08C97860u, false},
    {0x08CE15E0u, 0x08C9786Cu, 0x08C97870u, false},
    {0x08CE15B8u, 0x08C9786Cu, 0x08C97880u, false},
    {0x08CE1590u, 0x00000002u, 0x08C97890u, true},
    {0x08CE1568u, 0x08C978A0u, 0x08C978A4u, false},
    {0x08CE1540u, 0x08C978B8u, 0x08C978C0u, false},
    {0x08CE1518u, 0x08C9786Cu, 0x08C978D0u, false},
    {0x08CE14F0u, 0x08C978E0u, 0x08C978E4u, false},
    {0x08CE14C8u, 0x08C978F4u, 0x08C978FCu, false},
    {0x08CE14A0u, 0x08C97910u, 0x08C97918u, false},
    {0x08CE1478u, 0x08C97928u, 0x08C97930u, false},
    {0x08CE1450u, 0x08C9793Cu, 0x08C97958u, false},
};
} // namespace batch_51_table


// 0x08AA9D84 (a0 = object): eleven table registrations of one script class. Each round builds a string in a
// stack slot from the word at a global (0x08B85EB8), asks the map at object + 8 for that key's value slot
// (0x08C338D4), allocates an eight-byte node (0x08B62344: vtable at +0, zero at +4), stores the node into the
// slot, then drops the string (0x08B60804 / 0x08B8542C; the shared empty representation 0x08D74FD0 is left
// alone). The rows are the original's (slot, global, vtable, string byte, free byte), in call order.
namespace batch_51_registrations {
struct Row {
    u32 slot;       // stack offset of the four-byte slot the string handle goes in
    u32 global;     // the word loaded as the string's source
    u32 vtable;     // first word of the new node
    u32 string_byte;  // stack byte 0x08B85EB8 gets as its third argument
    u32 free_byte;    // stack byte 0x08B8542C gets as its second argument
};
constexpr Row kRows[] = {
    {0x40u, 0x08CDF804u, 0x08CD53A8u, 0x15u, 0x0Au},
    {0x3Cu, 0x08CDF7FCu, 0x08CD53E8u, 0x14u, 0x09u},
    {0x38u, 0x08CDF7F8u, 0x08CD5408u, 0x13u, 0x08u},
    {0x34u, 0x08CDF7F4u, 0x08CD5428u, 0x12u, 0x07u},
    {0x30u, 0x08CDF7F0u, 0x08CD5448u, 0x11u, 0x06u},
    {0x2Cu, 0x08CDF7DCu, 0x08CD54E8u, 0x10u, 0x05u},
    {0x28u, 0x08CDF7D4u, 0x08CD5528u, 0x0Fu, 0x04u},
    {0x24u, 0x08CDF7D0u, 0x08CD5548u, 0x0Eu, 0x03u},
    {0x20u, 0x08CDF7CCu, 0x08CD5568u, 0x0Du, 0x02u},
    {0x1Cu, 0x08CDF7C8u, 0x08CD55C8u, 0x0Cu, 0x01u},
    {0x18u, 0x08CDF7C4u, 0x08CD55A8u, 0x0Bu, 0x00u},
};
constexpr u32 kEmptyString = 0x08D74FD0u;
} // namespace batch_51_registrations


// 0x088AE77C (a0 = object): advances one object's motion state. It builds a rotation basis at sp+0x5C, the
// per-index record's transform at sp+0x30 (0x088AB868), a scaled vector (0x08B4A560), a direction at sp+0x28
// (0x088AD4C4), a second at sp+0x40 (0x088ACA78) and a third at sp+0x38 (0x08B4AD90), combines them
// (0x088AD340), marks and seeds the per-index record at +0x90..+0x98, scales and clamps the accumulator at +0x44,
// builds a matrix at sp+0xD0, applies four rotations to it, multiplies it twice into sp+0xBC and writes the
// resulting axis at +0x40C..+0x414 and +0x418; then, when the pointer at +0x3FC is set, it turns yaw/pitch/roll
// into a matrix at sp+0xBC and writes the position at +0x400..+0x408. f0 returns the square root of 0x08B4A708's
// measurement. The scratch floats live in the frame at the offsets the original uses.

} // namespace
} // namespace new_batch_main_51
} // namespace gt::game
#define MAIN51(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_51::name, gt::ReturnKind::kind)

// ===== merged from draft batch 52 (mergedrafts.sh) =====
// Main-session batch 52: ten large functions (340-350 instructions each) written by hand as structured C from
// `tools.disasm`. Draft only: no gate has verified them yet. Every literal below is read from its own function's
// disassembly; nothing here comes from the recompiler.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_52 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0
// leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f19 and a float result in $f0; v0, v1 and f0 land in the context as after
// the original's `jal`.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// s0 is callee-saved: the original keeps `this` in it and restores the caller's value.
struct SavedS0 {
    AllegrexContext &ctx;
    u32 value;
    explicit SavedS0(AllegrexContext &c) : ctx(c), value(c.gpr[16]) {}
    ~SavedS0() { ctx.gpr[16] = value; }
};

// 0x089645C4 (a0 = holder): registers the handler groups on the object at *a0 (0x08B86FB0 / 0x08BE6098 / 0x08BE6154
// with a group name and the handler code), then, once, builds the 75-entry handler table at 0x08CF3908 (its lazy-build
// byte is 0x08CF3900 and the builder is 0x08B6441C) and registers every non-null entry; two more single registrations
// and a temporary object follow. v0 is the last call's.

// 0x089FA8B4 (a0 = out holder, a1 = source): *out = nil, then out gets a new Adhoc array of four entries.
// A one-element source gives the four colour components of its single value; otherwise each entry i is an array of the
// four components of value i, or (component flag +0x10 negative) a one-element array holding value i as a string.

// 0x08AF3300 (a0 = object, a1 = transform object with a vtable, a2 = point count, a3 = points (3 floats each),
// t0 = extra): builds the object's projection from the transform's two virtual slots, then runs four passes. Each pass
// transforms every point, tracks the x/y span in two min/max pairs and interpolates the texture coordinates of the two
// extreme corners; the last pass leaves the result through 0x08B509EC into object + 0x60. The two short spin loops at
// 0x342C only leave v0 = -1.

// 0x08850C74 (a0 = out holder, a1 = argument object, a2 = level, a3 = providers): builds an Adhoc array of eight
// entries for a graph. Level >= 2..5 pull four float parameters from virtual slot +0x54 of the provider objects at
// a3 + 0, +4, +8, +0xC, +0x10 (defaults 1000, 100, 1, 1; the last two are inverted when non-zero); the first
// provider's slot +0x3C says whether the entry count is stored. 0x088547C4/0x08854678 give the sample set and
// 0x088A5AF4 fills it at sp + 0x28; two 0x0804-byte buffers (0x08B2B5E0) are filled with a ratio and a scaled value
// per sample and wrapped by 0x08A44D9C into array entries 0 and 1; entries 2..7 are float objects (0x08A87EEC).

// 0x088F7D54 (a0 = particle, a1 = emitter, f12 = step): advances a particle. The life at +0x30 grows by the step, the
// decay at 0x34 (a0 + 0x38) is scaled by 1.027 and the growth rate at 0x38 is integrated through the VFPU's exp2
// (1.4426950 = log2 e). The spawn ring at +0x74 (20-byte entries, the signed halfword at +0x10 a 1/4096 position)
// advances its index at +0xFC by one per entry up to the count at +0xFD; the flag word at +0x100 selects the paths
// (bit 0x800 one update, 0x400 the surface normal, 0x200 a bounce, bit 8 cleared when the life is above the position).

// Copies the four floats of one frame slot block to another (the original's lwc1/swc1 runs).
void copy_quad(Runtime &rt, u32 from, u32 to) {
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, to + 4u * i, float_at(rt, from + 4u * i));
}

// 0x088CAC4C (a0 = curve, a1 = row, a2 = column, f12 = start): writes 21 samples of a spline into the mesh at
// curve + 0xAB0. The provider at a0 + 0xC picks one of three modes for each of two parameter ranges (virtual slot
// +0x18 asked for 9/2/6 and 8/1/6); 0x088CA2BC turns a mode and the current 0x30/0x34 pair into the next pair and
// writes two 4-vectors (0x70/0x90, 0x80, 0x60). Each of the two stages then walks the direction with 0x08B4A6A0,
// adds the start vector (0x08B4A890) and consumes the pair (0x088C969C), writing one 3-float vector per sample.

} // namespace
} // namespace new_batch_main_52
} // namespace gt::game

#define MAIN52(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_52::name, gt::ReturnKind::kind)

// ===== merged from draft batch 53 (mergedrafts.sh) =====
// New batch, main session 53. Structured C written from tools.disasm.
// Drafts only: nothing here has been through the differential gate yet. The four audits
// (frame_audit, literal_check, sp_loads, arg_reads) are clean as of the commit.
//
// Two of them are script-class registration routines (a guard on (a0, a1) and a table of entries, each
// registered with the engine's registrar), two are object constructors (a run of constant stores and
// member constructions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_53 {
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

// The original's prologue saves s0-s7 and $fp and every exit path restores them; this keeps them for as long as
// the C++ runs and puts them back when it ends. A tail call sets ctx.pc first and the guest target runs after, so
// the restore happens before the tail target — as the original's epilogue does.
struct CalleeSaved {
    AllegrexContext &ctx;
    std::array<u32, 8> s{};
    u32 fp{};
    explicit CalleeSaved(AllegrexContext &c) : ctx(c), fp(c.gpr[30]) {
        for (unsigned i = 0; i < s.size(); ++i) s[i] = c.gpr[16u + i];
    }
    ~CalleeSaved() {
        for (unsigned i = 0; i < s.size(); ++i) ctx.gpr[16u + i] = s[i];
        ctx.gpr[30] = fp;
    }
};

// --- script-class registration -------------------------------------------------------------------
//
// Both routines below register a table of script natives with the engine: each entry copies 8 bytes of .data
// (the descriptor) to the stack, then calls the registrar with (name, label, &descriptor, class tag). The stack
// slots go downwards from the frame top, one 8-byte descriptor each, as the original lays them out.

struct ScriptEntry {
    u32 name;    // a0
    u32 data;    // .data descriptor: the two words at `data` and `data + 4`
    u32 label;   // a1
};

void register_scripts(Runtime &rt, AllegrexContext &ctx, u32 registrar, u32 class_tag, u32 first_slot,
                      const ScriptEntry *entries, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        const u32 descriptor = ctx.gpr[29] + first_slot - 8u * i;
        const u32 low = word(rt, entries[i].data);
        const u32 high = word(rt, entries[i].data + 4u);
        put(rt, descriptor, low);
        put(rt, descriptor + 4u, high);
        call(rt, ctx, registrar, {entries[i].name, entries[i].label, descriptor, class_tag});
    }
}

// The (a0, a1) guard both routines start with: a0 == 1 with a1 == 0xFFFF runs the registration, a0 == 0 with
// a1 == 0xFFFF runs the unregistration; every other pair answers 0xFFFF (v0).
bool registration_mode(AllegrexContext &ctx, bool &unregistering) {
    const u32 mode = ctx.gpr[4];
    const u32 tag = ctx.gpr[5];
    unregistering = false;
    if (mode == 1u) {
        if (tag == 0xFFFFu) return true;
    } else if (mode == 0u) {
        if (tag == 0xFFFFu) {
            unregistering = true;
            return true;
        }
    }
    ctx.gpr[2] = 0xFFFFu;
    return false;
}

constexpr ScriptEntry kScriptEntries1[] = {
    {0x08CF50F4u, 0x08C8CD90u, 0x08CA67CCu},  // 0xB0
    {0x08CF50E4u, 0x08C8CD88u, 0x08CA67D8u},  // 0xA8
    {0x08CF50D4u, 0x08C8CD80u, 0x08CA67E4u},  // 0xA0
    {0x08CF50C4u, 0x08C8CD78u, 0x08CA67F8u},  // 0x98
    {0x08CF50B4u, 0x08C8CD70u, 0x08CA6804u},  // 0x90
    {0x08CF50A4u, 0x08C8CD68u, 0x08CA6810u},  // 0x88
    {0x08CF5094u, 0x08C8CD60u, 0x08CA6820u},  // 0x80
    {0x08CF5084u, 0x08C8CD58u, 0x08CA682Cu},  // 0x78
    {0x08CF5074u, 0x08C8CD50u, 0x08CA6838u},  // 0x70
    {0x08CF5064u, 0x08C8CD48u, 0x08CA6848u},  // 0x68
    {0x08CF5054u, 0x08C8CD40u, 0x08CA6850u},  // 0x60
    {0x08CF5044u, 0x08C8CD38u, 0x08CA6858u},  // 0x58
    {0x08CF5034u, 0x08C8CD30u, 0x08CA686Cu},  // 0x50
    {0x08CF5024u, 0x08C8CD28u, 0x08CA687Cu},  // 0x48
    {0x08CF5014u, 0x08C8CD20u, 0x08CA6890u},  // 0x40
    {0x08CF5004u, 0x08C8CD18u, 0x08CA68A4u},  // 0x38
    {0x08CF4FF4u, 0x08C8CD10u, 0x08CA68B4u},  // 0x30
    {0x08CF4FE4u, 0x08C8CD08u, 0x08CA68C4u},  // 0x28
    {0x08CF4FD4u, 0x08C8CD00u, 0x08CA68D0u},  // 0x20
    {0x08CF4FC4u, 0x08C8CCF8u, 0x08CA68DCu},  // 0x18
    {0x08CF4FB4u, 0x08C8CCF0u, 0x08CA68ECu},  // 0x10
    {0x08CF4FA4u, 0x08C8CCE8u, 0x08CA68FCu},  // 0x08
    {0x08CF4F94u, 0x08C8CCE0u, 0x08CA690Cu},  // 0x00
};

constexpr ScriptEntry kScriptEntries2[] = {
    {0x08CF55DCu, 0x08C8D4F8u, 0x08CA761Cu},  // 0xB0
    {0x08CF55CCu, 0x08C8D4F0u, 0x08CA7628u},  // 0xA8
    {0x08CF55BCu, 0x08C8D4E8u, 0x08CA7644u},  // 0xA0
    {0x08CF55ACu, 0x08C8D4E0u, 0x08CA765Cu},  // 0x98
    {0x08CF559Cu, 0x08C8D4D8u, 0x08CA7664u},  // 0x90
    {0x08CF558Cu, 0x08C8D4D0u, 0x08CA766Cu},  // 0x88
    {0x08CF557Cu, 0x08C8D4C8u, 0x08CA7678u},  // 0x80
    {0x08CF556Cu, 0x08C8D4C0u, 0x08CA7688u},  // 0x78
    {0x08CF555Cu, 0x08C8D4B8u, 0x08CA7694u},  // 0x70
    {0x08CF554Cu, 0x08C8D4B0u, 0x08CA76A8u},  // 0x68
    {0x08CF553Cu, 0x08C8D4A8u, 0x08CA76BCu},  // 0x60
    {0x08CF552Cu, 0x08C8D4A0u, 0x08CA76CCu},  // 0x58
    {0x08CF551Cu, 0x08C8D498u, 0x08CA76DCu},  // 0x50
    {0x08CF550Cu, 0x08C8D490u, 0x08CA76ECu},  // 0x48
    {0x08CF54FCu, 0x08C8D488u, 0x08CA76FCu},  // 0x40
    {0x08CF54ECu, 0x08C8D480u, 0x08CA7708u},  // 0x38
    {0x08CF54DCu, 0x08C8D478u, 0x08CA7714u},  // 0x30
    {0x08CF54CCu, 0x08C8D470u, 0x08CA771Cu},  // 0x28
    {0x08CF54BCu, 0x08C8D468u, 0x08CA7724u},  // 0x20
    {0x08CF54ACu, 0x08C8D460u, 0x08CA7734u},  // 0x18
    {0x08CF549Cu, 0x08C8D458u, 0x08CA7744u},  // 0x10
    {0x08CF548Cu, 0x08C8D450u, 0x08CA7750u},  // 0x08
    {0x08CF547Cu, 0x08C8D448u, 0x08CA7760u},  // 0x00
};

// --- constructors --------------------------------------------------------------------------------

// 0x088E29DC (a0 = object, a1 = a word stored at +0): builds a large object: two member constructors at +4
// and +0xC, the constant fields, three member constructions at +0xC8/+0xF0/+0x158, a lazily built class
// descriptor (the byte guard 0x08D75FE8, the descriptor at 0x08D75FF0), then the heap members (+0x610 is a
// 0x314-byte block, +0xC0 a 0xBE8-byte block whose four 0x2F8-byte children are constructed at +8, ...). The
// last call 0x088E537C(0x088E3FB8(), a1) is the function's result.

// 0x08B907F8 (a0 = object): a second large constructor. 0x08AD023C builds the base, then the two vtables
// (+0 and +0x64), the fixed geometry words, and one member construction per sub-object: +0xA0, +0xD8, +0x340,
// +0x5BC, +0x5CC, +0x600, the two 0x1C38-byte units at +0x608, +0x3F58, +0x3F80, +0x3F88, +0x3F90, the
// 0x3FDC block, +0x3FE4, +0x401C, the four 0x08B8ED84 members at +0x4490/+0x44AC/+0x44BC/+0x44CC, +0x44DC,
// +0x4508, +0x4518, +0x4528, +0x4538, +0x455C, +0x4584 and the string table entries. Result: the last call.

} // namespace
} // namespace new_batch_main_53
} // namespace gt::game

#define MAIN53(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_53::name, gt::ReturnKind::kind)
