// New batch (main-session batch 26): functions the extra seeds made emittable, written as structured C from `tools.disasm`.
// Draft only — not yet through the differential gate. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_26 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}

// s0-s7 are callee-saved: the original keeps values in them and restores the caller's on every exit.
struct SavedCallee {
    AllegrexContext &ctx;
    std::array<u32, 8> saved;
    explicit SavedCallee(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCallee() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedCallee(const SavedCallee &) = delete;
    SavedCallee &operator=(const SavedCallee &) = delete;
};

u8 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u16 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }

// 0x08A511E0 (a0 = object, a1 = a handle/name argument): fills the object from a 0xA8-byte descriptor the file helpers
// read into its frame, allocates the two strips and the two line tables, then starts the worker thread at 0x08A5176C.

// 0x08A7A0D8 (a0 = map holder whose tree header sits at +0x10, a1 = key pointer, a2 = value holder pointer): the map's
// insert: an existing key gets the value assigned (or, when the value is null, the node erased and freed); a missing key
// gets a node built from the key and inserted at the lower bound, creating the tree header when the map is empty.

// 0x088C58F0 (a0 = object, a1 = a float output, a2 = a float output, a3 = a third float output, t0/t1/t2 = word outputs,
// the two words at the caller's stack top, $f12-$f15 = four floats): asks the object's virtual at +8 whether the point is
// inside, then resolves the four corner offsets through 0x088C5834 and writes the chosen distances out. v0 = 1 when the
// point was hit, 0 otherwise.

// 0x08B7E014 (a0 = an errno word to set, a1 = text, a2 = an end pointer or null, a3 = base): the 64-bit text-to-number
// parser: it skips the class-8 (space) characters, takes a sign, resolves base 0 / 16 from a "0x" prefix, accumulates the
// digits the class table at 0x08C96BD9 accepts, and clamps on overflow (errno = 0x22, the extreme pair). v0:v1 = the value.

// 0x08C78E68 (a0 = a stream buffer object, a1 = a container the lookup index comes from): the buffer's underflow: looks the
// index up twice in the container, then either takes the object's virtual at +0x14 to grow, or sets the read area up through
// the virtuals at +0x18 / +0x10, or resets the area when no stream object is left. The element goes to +0x90.

// 0x0886473C (a0 = the owner object): the destruction of the sub-container at +0x4490 / +0x44A0: its parts are moved into a
// stack temporary, the recorded values at +0x44AC / +0x44B4 and the two holders at +0x44B0 / +0x44B8 take what the temporary
// carries, and the temporary is released.

// 0x08A79DD4 (a0 = map holder with its tree at +0x10, a1 = the value holder, a2 = the key, a3 = a pointer to the object the
// key maps to): an existing key copies the node's object into the holder — through the object's virtual at +0x60 when its
// +0x28 check answers, else by a plain holder assignment — and resets the holder to empty otherwise; a missing key inserts
// the value the object supplies at +0xCC / +0x60 once the holder is empty. Only an empty holder (word 0) reaches the insert.

// 0x08B518F4 (a0 = a command record: a format text at +0x20, lengths at +0x1C / +0x14, a kind at +0x18, a context at +0x10
// and the two callbacks at +4 / +8): tokenises the command text with the library's tokenizer (0x08B52238 / 0x08B51F38), which
// tracks the quotes and the '=' separator, builds the argument table out of the tokens on the stack, and hands the table to
// the callback the kind selects (1: the +4 callback with the table, 2: the +8 callback, 3: both). v0 = 0 for no kind.

// 0x0893D6A4 (a0 = a curve block with the piecewise breakpoints at +0x18..+0x34, a1 = a table index, f12 = x): maps x through
// the block's curve. The byte at 0x08CDE655 selects the plain piecewise form; otherwise the shape is eased through the curve
// at 0x08B49D7C and blended with the weights in the tables at 0x08CF2A28..0x08CF2A40 when the byte at 0x08CF2A48 is set.
// v0 = f0 = the mapped value.

} // namespace
} // namespace new_batch_main_26
} // namespace gt::game

#define NEW26(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_26::name, gt::ReturnKind::kind)
