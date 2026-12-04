// New batch main 1606: draft-only (unverified). Sony import-stub-section leaves, each `jr $ra; nop` (8 bytes, .sceStub.text):
// no prologue, no frame, no argument read, v0 is left as the caller set it on the only exit. Structured C = the empty body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1606 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x08C7A7F8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7A810: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ACB8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7ACB8(Runtime &, AllegrexContext &) {}

// 0x08C7ACC0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ACE0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ACE8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ACF0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7ACF0(Runtime &, AllegrexContext &) {}

// 0x08C7ACF8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AD08: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AD10: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AD18: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7AD18(Runtime &, AllegrexContext &) {}

// 0x08C7AD88: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ADA0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ADD8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7ADE8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7ADE8(Runtime &, AllegrexContext &) {}

// 0x08C7AE08: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AE18: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AE60: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AE98: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7AE98(Runtime &, AllegrexContext &) {}

// 0x08C7AEA0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AEA8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AEC0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7AED0: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7AED0(Runtime &, AllegrexContext &) {}

// 0x08C7AF18: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7B0B8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7B0C8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7B0E8: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.
void func_08C7B0E8(Runtime &, AllegrexContext &) {}

// 0x08C7B208: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

// 0x08C7B210: jr $ra; nop (sceStub leaf): nothing to do, v0 unchanged.

} // namespace
} // namespace new_batch_main_1606
} // namespace gt::game

#define NEW1606(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1606::name, gt::ReturnKind::kind)

NEW1606(0x08C7ACB8u, func_08C7ACB8, Word);
NEW1606(0x08C7ACF0u, func_08C7ACF0, Word);
NEW1606(0x08C7AD18u, func_08C7AD18, Word);
NEW1606(0x08C7ADE8u, func_08C7ADE8, Word);
NEW1606(0x08C7AE98u, func_08C7AE98, Word);
NEW1606(0x08C7AED0u, func_08C7AED0, Word);
NEW1606(0x08C7B0E8u, func_08C7B0E8, Word);
