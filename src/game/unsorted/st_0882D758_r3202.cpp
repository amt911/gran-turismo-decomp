// Structured rewrites of functions from 0882D758 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0882D758_r3202 {

using namespace gt::game::structured;

// Constructor of the object `self` (argument 0): base constructor, vtable, a 0x10-byte member at +0x18, the address of a
// one-time global record at +0x1C and the member's handle at +0x14.
void func_0882D758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x20u);
    registers.set(2, self);              // s2 = self
    registers.set(1, 0x08CF0000u);       // s1: high half of 0x08CF6ED8
    call(rt, ctx, 0x08A2A154u, {self});
    const u32 vtable = methods_of_mOrganizer;
    put(rt, self, vtable);
    give(ctx, vtable);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x10u});
    registers.set(0, member);            // s0 = member
    call(rt, ctx, 0x08865D1Cu, {member});
    call(rt, ctx, 0x08A21F8Cu, {member + 8u, &g_empty_holder});
    call(rt, ctx, 0x08835AA8u, {member + 0xCu, &g_empty_holder});
    put(rt, self + 0x18u, member);
    const u32 guard = &g_organizer_is_ready;
    const u32 record = &g_organizer_methods;
    registers.set(1, guard);             // s1 = guard
    registers.set(3, record);            // s3 = record
    registers.set(0, self + 0x18u);      // s0 = &member field
    if (s8_at(rt, guard) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard, 0u}) != 0u) {
            const u32 record_vtable = methods_08CBE908;
            put(rt, record, record_vtable);
            give(ctx, record_vtable);
            call(rt, ctx, 0x08B64494u, {guard, 0x08D70000u});
        }
    }
    const u32 current = word(rt, self + 0x18u);
    put(rt, self + 0x1Cu, record);
    call(rt, ctx, 0x08860050u, {current});
    put(rt, self + 0x14u, given(ctx));
}

} // namespace st_0882D758_r3202
} // namespace gt::game

GT_DECOMP(0x0882D758u, gt::game::st_0882D758_r3202::func_0882D758, gt::ReturnKind::Word);
