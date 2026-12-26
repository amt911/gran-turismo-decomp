// Structured rewrites of functions from 08C7A470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of a file stream with a virtual base at +0xB0: a0 = the stream, a1 = the file name, a2 = the open mode.
// Sets the vtables, builds the file buffer at +0xC and opens the file; on failure bit 2 (failbit) is added to the state.
GT_FUNCTION(0x08C7A470u, func_08C7A470, Word, (Game &game, u32 stream, u32 name, u32 mode)) {
    const u32 ios = stream + 0xB0u;
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    func_08B65660(game, ios);

    // Construction vtables from the table of vtables, placed at the virtual-base offsets each of them names.
    const u32 vtables = 0x08CDC420u;
    const u32 second = word(game, vtables + 0x8u);
    const u32 first = word(game, vtables + 0x4u);
    const u32 third = word(game, vtables + 0x10u);
    put8(game, ios + 0x74u, 0u);
    const u32 second_offset = word(game, second - 0xCu);
    put(game, stream + 0x4u, 0u);
    const u32 second_base = stream + second_offset;
    const u32 third_base = stream + 0x8u + word(game, third - 0xCu);
    const u32 first_base = stream + word(game, first - 0xCu);
    const u32 second_virtual = word(game, vtables + 0xCu);
    const u32 third_virtual = word(game, vtables + 0x14u);
    const u32 first_virtual = word(game, vtables + 0x18u);
    put(game, stream + 0xB0u, 0x08CDB088u);
    put(game, second_base, second_virtual);
    put(game, third_base, third_virtual);
    put(game, stream, first);
    put(game, first_base, first_virtual);

    const u32 vtable_now = word(game, stream);
    const u32 output_vtable = word(game, vtables + 0x1Cu);
    put(game, ios + 0x70u, 0u);
    const u32 base_offset = word(game, vtable_now - 0xCu);
    put(game, stream + 0x8u, output_vtable);
    put8(game, ios + 0x75u, 0u);
    put(game, ios + 0x78u, 0u);
    put(game, ios + 0x7Cu, 0u);
    put(game, ios + 0x80u, 0u);
    put(game, ios + 0x84u, 0u);
    func_08C54A7C(game, stream + base_offset, 0u);

    put(game, stream, 0x08CDC454u);
    put(game, stream + 0xB0u, 0x08CDC47Cu);
    put(game, stream + 0x8u, 0x08CDC468u);
    const u32 buffer = stream + 0xCu;
    func_08C771D4(game, buffer);
    func_08C54A7C(game, ios, buffer);
    const u32 opened = func_08C7835C(game, buffer, name, mode);

    const u32 vtable = word(game, stream);
    const u32 state_base = stream + word(game, vtable - 0xCu);
    const u32 state = opened != 0u ? 0u : word(game, state_base + 0x14u) | 0x4u;
    return func_08C54CFC(game, state_base, state);
}

} // namespace gt::game
