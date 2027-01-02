// Structured rewrites of functions from 0882D758 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of the object `self` (argument 0): base constructor, vtable, a 0x10-byte member at +0x18, the address of a
// one-time global record at +0x1C and the member's handle at +0x14.
GT_FUNCTION(0x0882D758u, func_0882D758, Word, (Game &game, u32 self)) {
    VisibleRegisters registers(game);
    Frame frame(game, 0x20u);
    registers.set(2, self);
    registers.set(1, 0x08CF0000u);
    mGameObjectManager_construct_2(game, self);
    const u32 vtable = methods_of_mOrganizer;
    put(game, self, vtable);
    const u32 member = operator_new(game, 0x10u);
    registers.set(0, member);
    create_object_with_static_3(game, member);
    func_08A21F8C(game, member + 8u, &g_empty_holder);
    func_08835AA8(game, member + 0xCu, &g_empty_holder);
    put(game, self + 0x18u, member);
    const u32 guard = &g_organizer_is_ready;
    const u32 record = &g_organizer_methods;
    registers.set(1, guard);
    registers.set(3, record);
    registers.set(0, self + 0x18u);
    if (s8_at(game, guard) == 0) {
        if (cxa_guard_acquire(game, guard) != 0u) {
            const u32 record_vtable = methods_08CBE908;
            put(game, record, record_vtable);
            cxa_guard_release(game, guard);
        }
    }
    const u32 current = word(game, self + 0x18u);
    put(game, self + 0x1Cu, record);
    const u32 object = func_08860050(game, current);
    put(game, self + 0x14u, object);
    return object;
}

} // namespace gt::game
