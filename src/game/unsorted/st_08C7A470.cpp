// Structured rewrites of functions from 08C7A470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7A470 {

using namespace gt::game::structured;

// Constructor of a file stream with a virtual base at +0xB0: a0 = the stream, a1 = the file name, a2 = the open mode.
// Sets the vtables, builds the file buffer at +0xC and opens the file; on failure bit 2 (failbit) is added to the state.
void func_08C7A470(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 ios = stream + 0xB0u;
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    call(rt, ctx, 0x08B65660u, {ios});

    // Construction vtables from the table of vtables, placed at the virtual-base offsets each of them names.
    const u32 vtables = 0x08CDC420u;
    const u32 second = word(rt, vtables + 0x8u);
    const u32 first = word(rt, vtables + 0x4u);
    const u32 third = word(rt, vtables + 0x10u);
    put8(rt, ios + 0x74u, 0u);
    const u32 second_offset = word(rt, second - 0xCu);
    put(rt, stream + 0x4u, 0u);
    const u32 second_base = stream + second_offset;
    const u32 third_base = stream + 0x8u + word(rt, third - 0xCu);
    const u32 first_base = stream + word(rt, first - 0xCu);
    const u32 second_virtual = word(rt, vtables + 0xCu);
    const u32 third_virtual = word(rt, vtables + 0x14u);
    const u32 first_virtual = word(rt, vtables + 0x18u);
    put(rt, stream + 0xB0u, 0x08CDB088u);
    put(rt, second_base, second_virtual);
    put(rt, third_base, third_virtual);
    put(rt, stream, first);
    put(rt, first_base, first_virtual);

    const u32 vtable_now = word(rt, stream);
    const u32 output_vtable = word(rt, vtables + 0x1Cu);
    put(rt, ios + 0x70u, 0u);
    const u32 base_offset = word(rt, vtable_now - 0xCu);
    put(rt, stream + 0x8u, output_vtable);
    put8(rt, ios + 0x75u, 0u);
    put(rt, ios + 0x78u, 0u);
    put(rt, ios + 0x7Cu, 0u);
    put(rt, ios + 0x80u, 0u);
    put(rt, ios + 0x84u, 0u);
    give(ctx, vtables);
    call(rt, ctx, 0x08C54A7Cu,
         {stream + base_offset, 0u, output_vtable, second_virtual, third_virtual, first_virtual, 0x08CDB088u, first});

    put(rt, stream, 0x08CDC454u);
    put(rt, stream + 0xB0u, 0x08CDC47Cu);
    put(rt, stream + 0x8u, 0x08CDC468u);
    const u32 buffer = stream + 0xCu;
    give(ctx, 0x08CDC47Cu);
    call(rt, ctx, 0x08C771D4u, {buffer});
    call(rt, ctx, 0x08C54A7Cu, {ios, buffer});
    const u32 opened = call(rt, ctx, 0x08C7835Cu, {buffer, name, mode});

    const u32 vtable = word(rt, stream);
    give(ctx, vtable);
    const u32 state_base = stream + word(rt, vtable - 0xCu);
    const u32 state = opened != 0u ? 0u : word(rt, state_base + 0x14u) | 0x4u;
    call(rt, ctx, 0x08C54CFCu, {state_base, state});
}

} // namespace st_08C7A470
} // namespace gt::game

GT_DECOMP(0x08C7A470u, gt::game::st_08C7A470::func_08C7A470, gt::ReturnKind::Word);
