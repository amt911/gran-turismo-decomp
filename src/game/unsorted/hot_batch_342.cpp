// Hot batch 342: functions still recompiled (picked with `tools.next_leaves --ready`), written as structured C from
// `tools.disasm` and verified by synthetic cases. Four shapes make most of it: indexed linked-list walks over arrays of
// fixed-size nodes (the next link is a signed 16-bit index), an unrolled search over an array of words (two copies of
// one function), a tree insert that takes a position hint and compares string keys (the same function exists three more
// times with other callees; those copies were never reached by a synthetic case and are left recompiled) and
// static-initialiser functions that register a table of entries (four copies, constants differ); the rest are short
// wrappers around calls.
// The callee-saved registers are set where the asm sets them, because a callee may read them, and put back at the end
// (the original saves and restores them). `v0` ends as the asm leaves it: the last call's result or a loaded value.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_342 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal` (a callee that never writes v0 returns what
// v0 held when it was called, so the caller's v0 has to stay current).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers s0-s7: the original saves and restores them, so the body may set them (a callee reads them
// through the context) and they come back as they were.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// The tree insert with a position hint over keys that are strings (a string's characters at word +0x10 of a node, its length at
// characters - 0xC). Its callees are insert a key without a hint (0x08B948FC), insert next to a node (0x08B947FC), memcmp
// and the neighbour of a node (0x08B5F174 before, 0x08B5F100 after). Words of the tree: +4 is the header node, +0xC / +0x10 the first / last
// node, +0x14 the size; a node's words +0xC and +0x10 are the child and the key.
struct HintInsert {
    u32 insert_unique;   // (tree, key)
    u32 insert_at;       // (tree, x, y, key)
};
// Static initialisers: when a0 is 1 and a1 is 0xFFFF, 0x08A92114 registers the object O (a0 = the table's first word, size a2)
// and 0x0897D534 on it, then each row copies two words from a table into the frame (a pair) and calls the row callee with
// (entry, name, &pair, O); rows run from the last frame slot down to offset 0. v0 is 1 (a0 differs), 0xFFFF (a1 differs) or the
// last call's result.
struct StaticRow {
    u32 entry;
    u32 name;
    u32 pair_source;
};
struct StaticInit {
    u32 frame_size;
    u32 s0;
    u32 s1;
    bool s0_before_first_call;
    u32 object;
    u32 name;
    u32 size;
    u32 first_a3;
    u32 first_t0;
    u32 first_t1;
    u32 second_a2;
    u32 second_a3;
    u32 row_callee;
    const StaticRow *rows;
    u32 row_count;
};
const StaticRow kRows089890C8[] = {{0x08CF433Cu, 0x08CA397Cu, 0x08C8C0F0u}, {0x08CF432Cu, 0x08CA3990u, 0x08C8C0E8u},
                                   {0x08CF431Cu, 0x08CA3994u, 0x08C8C0E0u}, {0x08CF430Cu, 0x08CA399Cu, 0x08C8C0D8u},
                                   {0x08CF42FCu, 0x08CA39A4u, 0x08C8C0D0u}};
const StaticRow kRows089CA7B0[] = {{0x08CF4F2Cu, 0x08CA66A8u, 0x08C8CCB8u}, {0x08CF4F1Cu, 0x08CA66B0u, 0x08C8CCB0u},
                                   {0x08CF4F0Cu, 0x08CA66BCu, 0x08C8CCA8u}, {0x08CF4EFCu, 0x08CA66CCu, 0x08C8CCA0u},
                                   {0x08CF4EECu, 0x08CA66D8u, 0x08C8CC98u}};
const StaticRow kRows0899D690[] = {{0x08CF4784u, 0x08CA48ACu, 0x08C8C4A4u}, {0x08CF4774u, 0x08CA48B8u, 0x08C8C49Cu},
                                   {0x08CF4764u, 0x08CA48CCu, 0x08C8C494u}, {0x08CF4754u, 0x08CA48DCu, 0x08C8C48Cu},
                                   {0x08CF4744u, 0x08CA48E4u, 0x08C8C484u}, {0x08CF4734u, 0x08CA48E8u, 0x08C8C47Cu},
                                   {0x08CF4724u, 0x08CA48ECu, 0x08C8C474u}, {0x08CF4714u, 0x08CA48F4u, 0x08C8C46Cu}};
const StaticRow kRows089F63BC[] = {{0x08CF5A6Cu, 0x08CA8378u, 0x08C8D9D4u}, {0x08CF5A5Cu, 0x08CA8380u, 0x08C8D9CCu},
                                   {0x08CF5A4Cu, 0x08CA838Cu, 0x08C8D9C4u}, {0x08CF5A3Cu, 0x08CA8398u, 0x08C8D9BCu},
                                   {0x08CF5A2Cu, 0x08CA83A0u, 0x08C8D9B4u}, {0x08CF5A1Cu, 0x08CA83A8u, 0x08C8D9ACu},
                                   {0x08CF5A0Cu, 0x08CA83B4u, 0x08C8D9A4u}, {0x08CF59FCu, 0x08CA83B8u, 0x08C8D99Cu}};

} // namespace
} // namespace hot_batch_342
} // namespace gt::game

#define HOT342(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_342::name, gt::ReturnKind::kind)
