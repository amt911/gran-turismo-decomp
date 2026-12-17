// Big function 0x08A416BC (a0 = the object, a1 = the source): copies a source list into the vector of the object's holder. After
// 0x08A98A70(object, source) every node of the source's circular list (its sentinel at source + 0x18, first node at +0x20, a
// node's std::string at +0x10) is turned into an Adhoc string object (0x08A6D2D4 on a frame slot) and appended to the vector
// that starts at holder + 0x14 (word 0 = first, +4 = end, +8 = capacity limit): in place with 0x08A76ABC when there is room
// (a null end slot is skipped but still advanced), with the reallocating insert 0x08B8A03C otherwise. The frame string is
// released after each node (0x08A5B9EC) and 0x08B5F16C steps the list. A null holder is reported to 0x08A5BB7C (message
// 0x08CADBF4) and read through anyway. Returns the object.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A416BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kPrepare = 0x08A98A70u;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kHolderMessage = 0x08CADBF4u;
constexpr u32 kNewStringObject = 0x08A6D2D4u;
constexpr u32 kConstructInPlace = 0x08A76ABCu;
constexpr u32 kInsertRealloc = 0x08B8A03Cu;
constexpr u32 kRelease = 0x08A5B9ECu;
constexpr u32 kNextNode = 0x08B5F16Cu;

void func_08A416BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 sentinel = source + 0x18u;
    (void)call_guest(rt, ctx, kPrepare, {self, source});
    u32 node = word(rt, source + 0x20u);
    if (node != sentinel) {
        do {
            const u32 holder = word(rt, self);
            if (holder == 0u) (void)call_guest(rt, ctx, kNullCheck, {kHolderMessage});
            const u32 vector = holder + 0x14u;
            (void)call_guest(rt, ctx, kNewStringObject, {temporary, node + 0x10u});
            const u32 end = word(rt, vector + 4u);
            const u32 limit = word(rt, vector + 8u);
            if (end == limit) {
                (void)call_guest(rt, ctx, kInsertRealloc, {vector, end, temporary});
            } else {
                if (end != 0u) (void)call_guest(rt, ctx, kConstructInPlace, {end, temporary});
                put(rt, vector + 4u, word(rt, vector + 4u) + 4u);
            }
            (void)call_guest(rt, ctx, kRelease, {temporary});
            node = call_guest(rt, ctx, kNextNode, {node});
        } while (node != sentinel);
    }
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_08A416BC
} // namespace gt::game

GT_DECOMP(0x08A416BCu, gt::game::big_08A416BC::func_08A416BC, gt::ReturnKind::Word);
