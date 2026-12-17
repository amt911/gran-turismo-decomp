// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built object, config/synth_corpus/08AA9D84.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AA9D84 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 afterwards are the callee's, as after the call.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers a function keeps live, given back when it returns (its epilogue reloads them).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            entry_[count_].reg = reg;
            if (reg < 32u) entry_[count_].value = ctx.gpr[reg];  // (the draft's ?: promoted a gpr to float and rounded s0)
            else entry_[count_].value = std::bit_cast<u32>(ctx.fpr[reg - 32u]);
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

void func_08AA9D84(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    SavedRegs saved(ctx, {16u, 17u, 18u});
    const u32 map_object = ctx.gpr[4] + 8u;
    ctx.gpr[17] = map_object;
    (void)call_set(rt, ctx, 0x08AA97D4u, {ctx.gpr[4]});
    u32 row_index = 0u;
    for (const batch_51_registrations::Row &row : batch_51_registrations::kRows) {
        const u32 slot = frame.at(row.slot);
        ctx.gpr[16] = slot;
        (void)call_set(rt, ctx, 0x08B85EB8u, {slot, word(rt, row.global), frame.at(row.string_byte)});
        const u32 value_slot = call_set(rt, ctx, 0x08C338D4u, {map_object, slot});
        ctx.gpr[16] = value_slot;
        const u32 node = call_set(rt, ctx, 0x08B62344u, {8u});
        put(rt, node, row.vtable);
        put(rt, node + 4u, 0u);
        put(rt, value_slot, node);
        if (row_index++ == 0u) ctx.gpr[18] = batch_51_registrations::kEmptyString;
        const u32 text = word(rt, slot);
        const u32 representation = text - 0xCu;
        ctx.gpr[16] = representation;
        if (representation != batch_51_registrations::kEmptyString) {
            const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
            if (remaining <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {representation, frame.at(row.free_byte)});
        }
    }
}

} // namespace
} // namespace big_08AA9D84
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_08AA9D84::name, gt::ReturnKind::kind)
BIG16(0x08AA9D84u, func_08AA9D84, Word);
