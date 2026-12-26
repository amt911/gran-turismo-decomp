// New batch 35 (main session): functions picked from the emitted set and written as structured C from `tools.disasm`.
// Sizes are 0x3EC-0x3F4 (251-253 instructions) each, so every body here is a whole function read instruction by
// instruction. No names: none of them has evidence yet, so they keep their addresses.
//
// `call_set` keeps the shape tools.arg_reads scans (literal address + the argument list) and stores the result in v0 as
// the original's `jal` does; `call_indirect` (gt/game/hot_common.hpp) is the `lw v0, off(vtable); jalr v0` form.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_35 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---------------------------------------------------------------------------------------------------------------
// 0x089DA994 (selector = a0, id = a1): an engine table setup chosen by the two arguments.
//   selector 1, id 0xFFFF: constructs the two statics at 0x08CF5428 / 0x08CF5400, hands the 0x1C0-byte descriptor at
//   0x08CF531C to 0x08A92114, fills 0x08CDEAB8 from eleven words of 0x08C8CC00..0x08C8CC28, passes the 0x0B-entry table
//   to 0x08B2095C, registers a callback pair with 0x0897D534 and then twelve (name, value) pairs through 0x08C0645C;
//   v0 is the last registration's result.
//   selector 0, id 0xFFFF: destroys 0x08CF5400 and tail-calls the destructor of 0x08CF5428.
//   Anything else: v0 = 0xFFFF (selectors 0 and 1 with another id) or the entry v0 (any other selector).
// The arguments are only compared, never dereferenced.

// ---------------------------------------------------------------------------------------------------------------
// 0x08ADA094 (handle = a0, spare = a1, size = a2, arg = a3): a block allocator over two doubly linked rings of
// descriptors (0x08D40614 and 0x08D40600 for the rings, 0x08D40610 the ring the reserve block is moved to). Three
// reporting switches at 0x08CDFB3C gate the 0x08AD83B8 messages (bit 0, bit 1). v0 = -1 on every failure path and the
// block's word +8 on success.

// ---------------------------------------------------------------------------------------------------------------
// 0x08BAB0A0 (self = a0, position = a1, count = a2, value = a3): the vector's insert of `count` 0xAC-byte elements at
// `position` (start/finish/capacity at +0/+4/+8). Room after `finish`: the value is copied into a frame temporary, its
// 0xA4 word replaced by 0x08CC3528, then the elements move; no room: the buffer is rebuilt from the three ranges.
// v0 = 0x08CC1AA8 (the temporary's last static) after either insert, or the entry v0 when count is 0.

// The `sra 2` of a byte distance: the distance in words.
u32 element_words(u32 byte_distance) { return static_cast<u32>(static_cast<s32>(byte_distance) >> 2); }
// GCC's division by 0xAC: `mult`/`mflo` by 0x2FA0BE83 (the modular inverse of 43), the low 32 bits of the product,
// exactly as the original computes it.
u32 element_index(u32 byte_distance) { return element_words(byte_distance) * 0x2FA0BE83u; }
} // namespace
} // namespace new_batch_main_35
} // namespace gt::game

#define NEWMAIN35(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_35::name, gt::ReturnKind::kind)
