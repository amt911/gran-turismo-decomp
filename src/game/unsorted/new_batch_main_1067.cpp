// Main-session batch 1067: 0x088193E8 (a0 = output string, a2 = count, a3 = object pointer). Structured from the asm; the body is a
// run of "build a string, push_back it into the vector at record+0x14" blocks, chosen by the type byte at +4 of the looked-up entry.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1067 {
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
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }

struct SavedCalleeSaved {
    AllegrexContext &ctx;
    u32 saved[8];
    explicit SavedCalleeSaved(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedCalleeSaved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
    }
};

constexpr u32 kEmptyBlock = 0x08D74FD0u;
constexpr u32 kAssertRecord = 0x08C98EA8u;

// The record pointer at sp+0x94; a null one raises the assert (0x08A5BB7C) and the asm goes on with it.
u32 record_checked(Runtime &rt, AllegrexContext &ctx, u32 sp) {
    const u32 record = word(rt, sp + 0x94u);
    if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {kAssertRecord});
    return record;
}

// vector<string>::push_back(string at `slot`) on the vector at record+0x14 (finish +4, end of storage +8), then the temporary dies.
void push_back(Runtime &rt, AllegrexContext &ctx, u32 record, u32 slot) {
    const u32 vec = record + 0x14u;
    u32 finish = word(rt, vec + 4u);
    if (finish == word(rt, vec + 8u)) {
        call(rt, ctx, 0x08B8A03Cu, {vec, word(rt, record + 0x18u), slot});
    } else {
        if (finish != 0u) {
            call(rt, ctx, 0x08A76ABCu, {finish, slot});
            finish = word(rt, vec + 4u);
        }
        put(rt, vec + 4u, finish + 4u);
    }
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// The ref-counted temporary at `address`: the shared empty block is left alone, otherwise 0x08B60804 settles the count and
// 0x08B8542C frees it when it is not positive (its second argument is the stack byte at sp+`allocator`).
void release_block(Runtime &rt, AllegrexContext &ctx, u32 address, u32 allocator) {
    const u32 data = word(rt, address);
    const u32 block = data - 0xCu;
    if (block == kEmptyBlock) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

// A string built from a char pointer: temporary at `temp`, string at `slot`, pushed into the record's vector; the temporary is released.
void push_text(Runtime &rt, AllegrexContext &ctx, u32 sp, u32 record, u32 text, u32 temp, u32 slot, u32 alloc_byte, u32 release_byte) {
    call(rt, ctx, 0x08B85EB8u, {temp, text, sp + alloc_byte});
    call(rt, ctx, 0x08A6D2D4u, {slot, temp});
    push_back(rt, ctx, record, slot);
    release_block(rt, ctx, temp, sp + release_byte);
}
// A string made from a number by 0x08A85B1C, pushed.
void push_number(Runtime &rt, AllegrexContext &ctx, u32 record, u32 slot, u32 value) {
    call(rt, ctx, 0x08A85B1Cu, {slot, value});
    push_back(rt, ctx, record, slot);
}
// A string made from a 64-bit pair (v0, v1 of 0x089300C0 / 0x089300B0) by 0x08A5DEE8, pushed.
void push_pair(Runtime &rt, AllegrexContext &ctx, u32 record, u32 slot, const GuestResult &pair) {
    call(rt, ctx, 0x08A5DEE8u, {slot, pair.a1, pair.v0, pair.v1});
    push_back(rt, ctx, record, slot);
}

} // namespace
} // namespace new_batch_main_1067
} // namespace gt::game

#define NEW1067(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1067::name, gt::ReturnKind::kind)
