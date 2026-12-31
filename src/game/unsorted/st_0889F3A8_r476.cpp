// Structured rewrites of functions from 0889F3A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889F3A8_r476 {

using namespace gt::game::structured;

namespace {

// The original keeps values in s0-s6 while it calls; its callees save them on their frames. hold(n, value) puts `value` in s<n>
// until the end of the scope.
struct HeldRegisters_r476 {
    AllegrexContext &context;
    u32 before[7];
    explicit HeldRegisters_r476(AllegrexContext &ctx) : context(ctx) {
        for (unsigned n = 0u; n < 7u; ++n) before[n] = context.gpr[16u + n];
    }
    ~HeldRegisters_r476() {
        for (unsigned n = 0u; n < 7u; ++n) context.gpr[16u + n] = before[n];
    }
    void hold(unsigned n, u32 value) { context.gpr[16u + n] = value; }
};

} // namespace

} // namespace st_0889F3A8_r476
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0889F3A8_r476;

// Tells the object 0x088A2364 of `first` and `second`, then, for each that is not -1, stores the other's low byte in the
// byte table at *(this + 0xC).
GT_FUNCTION(0x088A24D0u, relink_entry_pair, Word, (Game &game, Ptr<Object_088A11F8> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    free_node_and_linked(game, self, first);
    Ptr<u8> result = free_node_and_linked(game, self, second);
    // v0 is the second call's result unless a store below leaves its address there.
    if (first != 0xFFFFFFFFu) {
        const Ptr<u8> address = self->links + first;
        result = address;
        *address = second;
    }
    if (second != 0xFFFFFFFFu) {
        const Ptr<u8> address = self->links + second;
        result = address;
        *address = first;
    }
    return result;
}

// Initializes the object at a0 for a1 items: vtable 0x08CC27E8, a block holding the count at +0 and a1 0x7C-byte items
// each set up by 0x088A0F44 (stored at +4), a 0x40-byte table from 0x08B62344 filled by 0x088A10B4 (stored at +8), and
// an a1-byte array at +0xC set to 0xFF. v0 ends as the address of the last filled byte.
GT_FUNCTION(0x088A2B1Cu, Class_08CC27E8_construct, Word, (Game &game, Ptr<Object_088A11F8> object, u32 count)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    object->method_table = pointer_cast<Object_089590A4_table>(methods_08CC27E8);
    const Ptr<Object_088A2B1C_block> block = static_cast<u32>(operator_new_array(game, count * 0x7Cu + 4u));
    block->count = count;
    const Ptr<Object_088A0EB4> items = address_of(block->items);
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) construct_without_result(game, items + i * 0x7Cu);
    }
    object->records = items;
    const Ptr<Object_088A10B4> table = static_cast<u32>(operator_new(game, 0x40u));
    Class_08CC27D0_construct(game, table, count, object->records);
    object->table = table;
    const Ptr<s8> bytes = static_cast<u32>(operator_new_array(game, count));
    object->links = bytes;
    if (signed_of(count) > 0) {
        Ptr<s8> end = bytes;
        for (u32 i = 0u; i != count; ++i) {
            end = address_of(object->links[i]);
            *end = 0xFFu;
        }
        return end;
    }
    return bytes;
}

} // namespace gt::game
