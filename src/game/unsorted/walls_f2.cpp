// 0x08B04D98 / 0x08B05084: the two constructors of a pool holder, hand-written from `tools.disasm`. PARKED: the final call fills
// new elements from stack words nobody wrote, and some of those hold return addresses inside this function, which a decompiled
// body cannot reproduce (its calls return to the harness's own address). Everything else is equal.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_f2 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
constexpr u32 kOperatorNew = 0x08B62344u;

struct Slot {
    unsigned reg;
    u32 offset;
};
void save_slots(Runtime &rt, const AllegrexContext &ctx, u32 base, std::initializer_list<Slot> slots) {
    for (const Slot &slot : slots) put(rt, base + slot.offset, ctx.gpr[slot.reg]);
}

class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i != 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i != 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// Constructor shared by 0x08B04D98 and 0x08B05084: a0 = holder (pool, type object), a1 = a name (0 = none), a2 = a size
// (0 = 0x40), a3 = a count (0 = 0x40 entries of 4 bytes). Builds a 0x120-byte pool, then tail-calls 0x08B039F8.
void construct_pool(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 size = ctx.gpr[6] != 0u ? ctx.gpr[6] : 0x40u;
    const u32 count = ctx.gpr[7];
    u32 kept_name;
    {
        GuestFrame frame(ctx, 0x40u);
        SavedRegisters saved(ctx);
        // The containers and the final call fill new elements from words of their own frames that nothing wrote: what the original
        // left there are this frame's saved registers and the s-registers and fp its callees spilled, so both are kept live here.
        save_slots(rt, ctx, frame.at(0u), {{30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {16u, 0x10u}, {31u, 0x34u}, {21u, 0x24u},
                                           {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}});
        put(rt, frame.at(8u), name);
        ctx.gpr[16] = count;
        ctx.gpr[23] = size;
        ctx.gpr[30] = holder;
        const u32 pool = call_full(rt, ctx, kOperatorNew, {0x120u});
        put(rt, frame.at(4u), 0x40u);
        put(rt, frame.at(0u), 0x100u);
        if (count != 0u) {
            put(rt, frame.at(4u), count);
            put(rt, frame.at(0u), count << 2);
        }
        const u32 live[7] = {pool + 0x7Cu, pool + 0xA8u, pool + 0x44u, pool + 0x2Cu, pool + 0x60u, pool + 0x38u, pool};
        for (unsigned i = 0u; i != 7u; ++i) ctx.gpr[16u + i] = live[i];
        const u32 all = 0xFFFFFFFFu;
        put16(rt, pool + 0xCu, all);
        put16(rt, pool + 0x1Cu, all);
        put(rt, pool + 0x0u, 0u);
        put(rt, pool + 0x4u, 0u);
        put(rt, pool + 0x8u, 0u);
        put16(rt, pool + 0xEu, all);
        put(rt, pool + 0x14u, pool);
        put(rt, pool + 0x10u, 0u);
        put16(rt, pool + 0x1Eu, all);
        put(rt, pool + 0x24u, pool);
        put(rt, pool + 0x20u, 0u);
        put(rt, pool + 0x30u, 0u);
        put(rt, pool + 0x34u, 0u);
        put(rt, pool + 0x2Cu, 0u);
        put(rt, pool + 0x38u, 0u);
        put(rt, pool + 0x3Cu, 0u);
        put(rt, pool + 0x40u, 0u);
        put(rt, pool + 0x48u, 0u);
        put(rt, pool + 0x4Cu, 0u);
        put(rt, pool + 0x44u, 0u);
        put16(rt, pool + 0x50u, all);
        put16(rt, pool + 0x52u, all);
        put(rt, pool + 0x58u, pool + 0x44u);
        put(rt, pool + 0x54u, 0u);
        put(rt, pool + 0x64u, 0u);
        put(rt, pool + 0x68u, 0u);
        put(rt, pool + 0x60u, 0u);
        put16(rt, pool + 0x6Cu, all);
        put16(rt, pool + 0x6Eu, all);
        put(rt, pool + 0x74u, pool + 0x60u);
        put(rt, pool + 0x70u, 0u);
        put(rt, pool + 0x7Cu, 0u);
        put(rt, pool + 0x80u, 0u);
        put(rt, pool + 0x84u, 0u);
        put16(rt, pool + 0x8Au, all);
        put(rt, pool + 0x90u, pool + 0x7Cu);
        put16(rt, pool + 0x9Au, all);
        put(rt, pool + 0x8Cu, 0u);
        put(rt, pool + 0xA0u, pool + 0x7Cu);
        put16(rt, pool + 0x88u, all);
        put(rt, pool + 0x9Cu, 0u);
        put16(rt, pool + 0x98u, all);
        put(rt, pool + 0xA8u, 0u);
        put(rt, pool + 0xACu, 0u);
        put(rt, pool + 0xB0u, 0u);
        (void)call_full(rt, ctx, 0x08C4A6B0u, {pool, size});
        (void)call_full(rt, ctx, 0x08C4A4ACu, {pool + 0x2Cu, size});
        (void)call_full(rt, ctx, 0x08C4A3B8u, {pool + 0xA8u, word(rt, frame.at(4u))});
        (void)call_full(rt, ctx, 0x08C4A2C4u, {pool + 0x38u, 2u});
        (void)call_full(rt, ctx, 0x08C4A8F8u, {pool + 0x44u, 0x20u});
        (void)call_full(rt, ctx, 0x08C4A7CCu, {pool + 0x60u, word(rt, frame.at(0u))});
        (void)call_full(rt, ctx, 0x08C4A594u, {pool + 0x7Cu, size});

        put(rt, pool + 0xB4u, 0u);
        put(rt, pool + 0xB8u, 0xC11CCCCDu);
        put(rt, pool + 0xBCu, 0u);
        put(rt, pool + 0xC0u, 0u);
        put8(rt, pool + 0xC4u, 0u);
        put(rt, pool + 0xC8u, 0u);
        put(rt, pool + 0xCCu, 0u);
        put(rt, pool + 0xD0u, 0u);
        put(rt, pool + 0xDCu, 0u);
        put(rt, pool + 0xD8u, 0u);
        put(rt, pool + 0xD4u, 0u);
        put(rt, pool + 0xE0u, 0u);
        put(rt, pool + 0xE8u, 0u);
        put(rt, pool + 0xE4u, 0u);
        put(rt, pool + 0xF4u, 0u);
        put(rt, pool + 0xECu, 0u);
        put(rt, pool + 0xF0u, 0u);
        put(rt, pool + 0x11Cu, 0x3F000000u);
        put(rt, pool + 0x108u, 5u);
        put(rt, pool + 0x10Cu, 0x37D1B717u);
        put(rt, pool + 0x110u, 0x3A9FB50Fu);
        put(rt, pool + 0x118u, 0x3DCCCCCDu);
        put(rt, pool + 0xF8u, 0u);
        put(rt, pool + 0x114u, 0x3DCCCCCDu);
        put(rt, holder, pool);

        constexpr u32 kGuard = 0x08D77330u;
        constexpr u32 kTypeObject = 0x08D77338u;
        ctx.gpr[17] = kGuard;
        if (byte_at(rt, kGuard) == 0u && call_full(rt, ctx, 0x08B6441Cu, {kGuard}) != 0u) {
            ctx.gpr[16] = kTypeObject;
            put(rt, kTypeObject, 0x08CD79B0u);
            (void)call_full(rt, ctx, 0x08B64494u, {kGuard});
        }
        put(rt, holder + 4u, kTypeObject);
        kept_name = word(rt, frame.at(8u));
    }
    tail_call(ctx, 0x08B039F8u, {holder, kept_name != 0u ? kept_name : 0x60u, 0x10u});
    ctx.gpr[3] = kept_name;
}

}  // namespace
}  // namespace walls_f2
}  // namespace gt::game

static const ::gt::DecompRegistrar gt_walls_f2_04d98{0x08B04D98u, "gt::game::walls_f2::construct_pool",
                                                     &gt::game::walls_f2::construct_pool, gt::ReturnKind::Word};
static const ::gt::DecompRegistrar gt_walls_f2_05084{0x08B05084u, "gt::game::walls_f2::construct_pool",
                                                     &gt::game::walls_f2::construct_pool, gt::ReturnKind::Word};
