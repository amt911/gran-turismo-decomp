// Structured rewrites of functions from 08B62344 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B62344_r3095 {

using namespace gt::game::structured;

namespace {

// The ios part of a stream (its virtual base): the offset is stored at table - 0xC.
static u32 ios_of_r3095(Runtime &rt, u32 stream) { return stream + word(rt, word(rt, stream) - 0xCu); }
// Calls a guest function with the ra the original jal would leave (the fuzz header's call_guest keeps the caller's ra).
static GuestResult call_with_return_r3095(Runtime &rt, AllegrexContext &ctx, u32 function, u32 return_address,
                                          std::initializer_list<u32> arguments) {
    ctx.gpr[31] = return_address;
    return call_full(rt, ctx, function, arguments);
}

} // namespace

// Stream insertion of a number: stream (a0), value (a2, a3) formatted by the num_put facet at ios+0x80 (virtual +0x14, or +0x18
// for oct and hex). A guard object at sp+0x20 brackets the output, and unit-buffered streams are synced afterwards. Returns the stream.
void func_08C7125C(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 value_low = argument(ctx, 2);
    const u32 value_high = argument(ctx, 3);
    VisibleRegisters registers(ctx);
    GuestFrame frame(ctx, 0x60u);
    const Saved callers(rt, ctx, frame, {{17u, 0x44u}, {19u, 0x4Cu}, {18u, 0x48u}, {31u, 0x50u}, {16u, 0x40u}});
    registers.set(1, stream);
    registers.set(3, value_high);
    registers.set(2, value_low);
    call(rt, ctx, 0x08C70314u, {frame.at(0x20u), stream, value_low, value_high});
    const bool entered = u8_at(rt, frame.at(0x20u)) != 0u;
    u32 guarded = word(rt, frame.at(0x24u));

    if (entered) {
        const u32 fill_ios = ios_of_r3095(rt, stream);
        registers.set(0, fill_ios);
        if (u8_at(rt, fill_ios + 0x75u) == 0u) {
            const u32 widened = call(rt, ctx, 0x08C5477Cu, {fill_ios, 0x20u, fill_ios});
            put8(rt, fill_ios + 0x74u, widened);
            put8(rt, fill_ios + 0x75u, 1u);
        }
        const u32 ios = ios_of_r3095(rt, stream);
        const u32 fill = static_cast<u32>(s8_at(rt, fill_ios + 0x74u));
        const u32 base = word(rt, ios + 0xCu) & 0x4Au;
        const u32 facet = word(rt, ios + 0x80u);
        if (facet == 0u) {
            call(rt, ctx, 0x08B5A9FCu, {facet});
            call(rt, ctx, 0x08B62198u);
            const u32 state_ios = ios_of_r3095(rt, stream);
            const u32 state = word(rt, state_ios + 0x14u) | 1u;
            const u32 pending = word(rt, state_ios + 0x10u) & 1u;
            put(rt, state_ios + 0x14u, state);
            if (pending == 0u) {
                call(rt, ctx, 0x08B62260u, {state_ios});
                guarded = word(rt, frame.at(0x24u));
            } else {
                call(rt, ctx, 0x08B6250Cu, {state_ios});
                for (;;) {
                    if (call(rt, ctx, 0x08B62318u) != 0u) {
                        call(rt, ctx, 0x08B75710u, {fill_ios});
                        call(rt, ctx, 0x08B6250Cu, {fill_ios});
                        continue;
                    }
                    const u32 again = word(rt, frame.at(0x24u));
                    const u32 buffer = word(rt, ios_of_r3095(rt, again) + 0x78u);
                    if (buffer != 0u && call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) {
                        const u32 last = ios_of_r3095(rt, word(rt, frame.at(0x24u)));
                        call(rt, ctx, 0x08C54CFCu, {last, word(rt, last + 0x14u) | 1u});
                    }
                    call(rt, ctx, 0x08B75710u, {fill_ios});
                    call(rt, ctx, 0x08B6250Cu, {fill_ios});
                }
            }
        } else {
            const bool unsigned_form = base == 0x40u || base == 8u;
            const u32 request = frame.at(unsigned_form ? 0x18u : 0x08u);
            const u32 buffer = word(rt, ios + 0x78u);
            const u32 table = word(rt, facet);
            put8(rt, request + 4u, buffer == 0u ? 1u : 0u);
            put(rt, request, buffer);
            const u32 method = word(rt, table + (unsigned_form ? 0x18u : 0x14u));
            give_pair(ctx, method, buffer);
            const u64 written = call_wide(rt, ctx, method, {facet, request, ios, fill, value_low, value_high});
            const u32 written_buffer = static_cast<u32>(written);
            put(rt, frame.at(0x34u), static_cast<u32>(written >> 32));
            const u32 failed = u8_at(rt, frame.at(0x34u));
            put(rt, frame.at(unsigned_form ? 0x10u : 0x00u), written_buffer);
            put(rt, frame.at(0x30u), written_buffer);
            put8(rt, frame.at(unsigned_form ? 0x14u : 0x04u), failed);
            if (failed != 0u) {
                const u32 state_ios = ios_of_r3095(rt, stream);
                call(rt, ctx, 0x08C54CFCu, {state_ios, word(rt, state_ios + 0x14u) | 1u});
            }
            guarded = word(rt, frame.at(0x24u));
        }
    }

    if ((word(rt, ios_of_r3095(rt, guarded) + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 flushed = word(rt, frame.at(0x24u));
        const u32 buffer = word(rt, ios_of_r3095(rt, flushed) + 0x78u);
        if (buffer != 0u && call_virtual(rt, ctx, buffer, 0x18u, {buffer}) == 0xFFFFFFFFu) {
            const u32 state_ios = ios_of_r3095(rt, word(rt, frame.at(0x24u)));
            call(rt, ctx, 0x08C54CFCu, {state_ios, word(rt, state_ios + 0x14u) | 1u});
        }
    }
    give(ctx, stream);
}

} // namespace st_08B62344_r3095
} // namespace gt::game

GT_DECOMP(0x08C7125Cu, gt::game::st_08B62344_r3095::func_08C7125C, gt::ReturnKind::Word);
