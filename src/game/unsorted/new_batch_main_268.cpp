// Main-session batch 268: functions earlier batches (and their gate) never ran with useful inputs.
// Written by hand as structured C from `tools.disasm`; every exit leaves v0 as the asm does.
//
// 0x08B73ED0 is written here: the bytecode evaluator of the script engine (a stack machine of 64 words).
// Skipped, with the reason:
//   0x08C65724 and 0x08C5E4B0 (398 and 409 insns) are the two halves of the engine's formatted-value I/O over its
//   own stream/string classes: sentry objects (0x08B64C80), a record looked up by name (0x08B5C2B0) and then read
//   through a 7-word descriptor of the record's vtable (+0x48..+0x60), virtual get/eof calls (+0x24 / +0x28) on
//   four cursors, copy-on-write string reps mutated in place (length at data-0xC, capacity at data-8, count at
//   data-4) through 0x08C75840 / 0x08C75AF8 / 0x08C7598C / 0x08C74FAC / 0x08C74DD8, and, in 0x08C65724, a stack
//   frame lowered by a length read at run time (`subu $sp, $sp, $v0`) whose 4-byte unaligned temporary is then
//   walked byte by byte through a five-entry jump table. Neither body has a structure a hand draft could state as
//   straightforward ifs and loops: writing one anyway would be a register-level emitter body (forbidden) whose
//   mismatches a later gate could not localise. They need a reader who knows the classes (or the original source),
//   not another draft pass.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_268 {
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
// A word at an address of any alignment: the `lwl 3(addr)` / `lwr 0(addr)` pair, which on this little-endian
// target is the four bytes in ascending order.
u32 unaligned_word(Runtime &rt, u32 address) {
    return static_cast<u32>(rt.memory().load8(address)) |
           static_cast<u32>(rt.memory().load8(address + 1u)) << 8u |
           static_cast<u32>(rt.memory().load8(address + 2u)) << 16u |
           static_cast<u32>(rt.memory().load8(address + 3u)) << 24u;
}
// The 16-bit operand of the branch opcodes: the byte at `address` is the low half, the next one the high half.
s32 signed_operand(Runtime &rt, u32 address) {
    return static_cast<std::int16_t>(static_cast<std::uint16_t>(rt.memory().load8(address)) |
                                     static_cast<std::uint16_t>(rt.memory().load8(address + 1u)) << 8u);
}

// The bytecode's opcodes. The jump table at 0x08C968BC is indexed by opcode - 3 and the one at 0x08C96B0C by
// opcode - 0x1A (the binary ones), so the numbers themselves live in that table rather than in an instruction.
enum Opcode : u32 {
    kPushWord = 0x03,
    kPushWord2 = 0x0C,  // the same handler as kPushWord
    kPushWord3 = 0x0D,
    kLoadWord = 0x06,
    kPushByte = 0x08,
    kPushSignedByte = 0x09,
    kPushHalf = 0x0A,
    kPushSignedHalf = 0x0B,
    kPushWideWord = 0x0E,  // 8 bytes are skipped
    kPushWideWord2 = 0x0F,  // the same handler as kPushWideWord
    kPushVarint = 0x10,
    kPushSignedVarint = 0x11,
    kDup = 0x12,
    kDrop = 0x13,
    kOver = 0x14,
    kPick = 0x15,
    kRotate = 0x17,
    kAbs = 0x19,
    kAnd = 0x1A,
    kDiv = 0x1B,
    kSub = 0x1C,
    kMod = 0x1D,
    kMul = 0x1E,
    kNegate = 0x1F,
    kComplement = 0x20,
    kOr = 0x21,
    kAdd = 0x22,
    kAddVarint = 0x23,
    kShl = 0x24,
    kShr = 0x25,
    kSar = 0x26,
    kXor = 0x27,
    kJumpIfZero = 0x28,
    kEq = 0x29,
    kLe = 0x2A,
    kLt = 0x2B,
    kGe = 0x2C,
    kGt = 0x2D,
    kNe = 0x2E,
    kJump = 0x2F,
    kRecord = 0x90,
    kRecordPlus = 0x92,
    kLoadSized = 0x94,
    kNop = 0x96,
};
// The opcodes handled by ranges rather than one by one.
constexpr u32 kSmallBase = 0x30u;      // 0x30..0x4F push opcode - 0x30
constexpr u32 kSmallEnd = 0x4Fu;
constexpr u32 kRecordBase = 0x50u;     // 0x50..0x6F push record[opcode - 0x50]
constexpr u32 kRecordEnd = 0x6Fu;
constexpr u32 kRecordPlusBase = 0x70u;  // 0x70..0x8F push record[opcode - 0x70] + the signed varint
constexpr u32 kRecordPlusEnd = 0x8Fu;

} // namespace
} // namespace new_batch_main_268
} // namespace gt::game

#define MAIN268(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_268::name, gt::ReturnKind::kind)
