// Structured rewrites of functions from 08AD62DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD62DC {

using namespace gt::game::structured;

namespace {

// Shuts down the seven sub-modules, then releases the three allocations of the module state at 0x08D405D0 that are still set.
static void tear_down_modules_613(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405D0u;
    for (const u32 shutdown : {0x08AEA0A4u, 0x08ADDF3Cu, 0x08AE2EB4u, 0x08AE687Cu, 0x08ADB4BCu, 0x08AD9FF0u, 0x08AEB3BCu}) call(rt, ctx, shutdown);
    const u32 second_handle = word(rt, state + 0x28u);
    if (second_handle != 0u) call(rt, ctx, 0x08AEB8C8u, {second_handle});
    const u32 first_handle = word(rt, state + 0x24u);
    if (first_handle != 0u) call(rt, ctx, 0x08AEB8C8u, {first_handle});
    const u32 block = word(rt, state + 0x18u);
    if (block != 0u) call(rt, ctx, 0x08AD85C8u, {block});
}

} // namespace

// Forwards to the virtual function at slot +0x1C of the object (a0), with the arguments untouched.
void func_08AD62DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, argument(ctx, 0));
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x1Cu), {});
}

// When item (a1) is set: 0x08C3E24C on (object, item), its result goes to 0x08B2A934 for object + 0x1C with flag 0, then 0x08B2B800(object, item).
void func_08AD6334(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (item == 0u) return;
        const u32 value = call(rt, ctx, 0x08C3E24Cu, {object, item});
        call(rt, ctx, 0x08B2A934u, {object + 0x1Cu, value, 0u});
    }
    tail_call(ctx, 0x08B2B800u, {object, item});
}

// Looks up the current item of the object (a0); when there is one, 0x08B2A934 gets its 0x08C3E24C value with flag 1. Returns the item.
void func_08AD63FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08B2B7D8u, {object, 0u});
    if (found != 0u) {
        const u32 value = call(rt, ctx, 0x08C3E24Cu, {object, found});
        call(rt, ctx, 0x08B2A934u, {object + 0x1Cu, value, 1u});
    }
    give(ctx, found);
}

// Fills out (a1) with {0x08ABB9E8(key a2), extra t0} and returns 1; returns 0 when busy (a3), extra is 0 or nothing is found.
void func_08AD650C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 busy = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, 0u);
    u32 stored = 0u;
    if (busy == 0u && extra != 0u) {
        const u32 found = call(rt, ctx, 0x08ABB9E8u, {key});
        put(rt, out, found);
        if (found != 0u) {
            put(rt, out + 4u, extra);
            stored = 1u;
        }
    }
    give(ctx, stored);
}

// Teardown of the object (a0): frees what 0x08B2B6F4 returns, releases the pointer at +0x20 when set, then goes to 0x08C3E128.
void func_08AD690C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 buffer = call(rt, ctx, 0x08B2B6F4u, {object});
        call(rt, ctx, guest::free, {buffer});
        const u32 field_20 = word(rt, object + 0x20u);
        give(ctx, field_20);
        if (field_20 != 0u) call(rt, ctx, 0x08B64654u, {field_20});
    }
    tail_call(ctx, 0x08C3E128u, {object});
}

// Initialises the module whose state is at 0x08D405D0 for the host (a0). Returns 1, or 0 when already running or a step fails.
void func_08AD90AC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405D0u;
    constexpr u32 log_flags = 0x08CDFB3Cu;
    constexpr u32 logger = 0x08CDFB40u;
    constexpr u32 source_name = 0x08C9085Cu;
    const u32 host = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const auto log_error = [&](u32 line, u32 message) {
        if ((word(rt, log_flags) & 1u) != 0u) call(rt, ctx, 0x08AD83B8u, {word(rt, logger), source_name, line, message});
    };
    const auto fail = [&]() {
        tear_down_modules_613(rt, ctx);
        give(ctx, 0u);
    };

    if (word(rt, state) != 0u) {
        log_error(0x266u, 0x08C908BCu);
        give(ctx, 0u);
        return;
    }
    if ((word(rt, log_flags) & 4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C908D8u});
    for (u32 offset = 4u; offset <= 0x28u; offset += 4u) put(rt, state + offset, 0u);
    put(rt, state, 0u);

    const u32 first_handle = call(rt, ctx, 0x08AEB850u, {0x08C908FCu});
    put(rt, state + 0x24u, first_handle);
    u32 second_handle = 0u;
    if (first_handle != 0u) {
        second_handle = call(rt, ctx, 0x08AEB850u, {0x08C9090Cu});
        put(rt, state + 0x28u, second_handle);
    }
    if (second_handle == 0u) {
        log_error(0x273u, 0x08C9091Cu);
        fail();
        return;
    }
    put(rt, state + 8u, call(rt, ctx, 0x08AEB954u));
    put(rt, state + 0x20u, 0x2000u);
    put(rt, state + 0x14u, 0xFFFFFFFFu);
    call(rt, ctx, 0x08AD8960u, {host, 0x08C90934u, state + 0xCu, 0u});
    call(rt, ctx, 0x08AD8960u, {host, 0x08C90944u, state + 0x1Cu, 0x20u});

    const u32 block = call(rt, ctx, 0x08AD84B4u, {word(rt, state + 0x1Cu) * 32u + 0x20u, 1u});
    if (block == 0u) {
        log_error(0x284u, 0x08C9098Cu);
        fail();
        return;
    }
    put(rt, state + 0x18u, block);
    // Two 16-byte headers at the start of the block, each pointing at its own run of 16-byte elements after them.
    u32 elements = block + 0x20u;
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 header = word(rt, state + 0x18u) + i * 16u;
        put(rt, header, elements);
        const u32 capacity = word(rt, state + 0x1Cu);
        put(rt, header + 0xCu, 0u);
        elements += capacity * 16u;
        put(rt, header + 4u, 0u);
        put(rt, header + 8u, 0u);
    }
    for (const u32 start : {0x08AEAD38u, 0x08AD9F10u, 0x08ADB3E8u, 0x08AE6620u, 0x08AE2D38u, 0x08ADDE30u, 0x08AE9F98u}) {
        if (call(rt, ctx, start, {host}) == 0u) {
            fail();
            return;
        }
    }
    call(rt, ctx, 0x08AD97D8u, {1u});
    const u32 flags = word(rt, log_flags);
    put(rt, state, 1u);
    if ((flags & 4u) != 0u) {
        call(rt, ctx, 0x08AD8464u, {0x08C90978u, word(rt, state + 0x10u)});
        if ((word(rt, log_flags) & 4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C90954u});
    }
    give(ctx, 1u);
}

// Shuts down the module whose state is at 0x08D405D0 and clears that state; logs an error when it was not running.
void func_08AD9404(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405D0u;
    constexpr u32 log_flags = 0x08CDFB3Cu;
    GuestFrame frame(ctx, 0x10u);
    const u32 running = word(rt, state);
    give(ctx, running);
    if (running == 0u) {
        const u32 flags = word(rt, log_flags);
        give(ctx, 0x08CE0000u);  // the address half loaded in the branch's delay slot
        if ((flags & 1u) != 0u) call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9085Cu, 0x335u, 0x08C909B8u});
        return;
    }
    const u32 flags = word(rt, log_flags);
    put(rt, state + 4u, 1u);
    give(ctx, flags & 4u);
    if ((flags & 4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C909D0u});
    call(rt, ctx, 0x08ADFC20u, {0u});
    call(rt, ctx, 0x08AD96D8u, {}, {0.0f});
    call(rt, ctx, 0x08ADBAD0u);
    call(rt, ctx, 0x08AEB320u);
    tear_down_modules_613(rt, ctx);
    const u32 final_flags = word(rt, log_flags);
    put(rt, state, 0u);
    put(rt, state + 0x28u, 0u);
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(rt, state + offset, 0u);
    give(ctx, final_flags & 4u);
    if ((final_flags & 4u) != 0u) call(rt, ctx, 0x08AD8464u, {0x08C909F4u});
}

// Per-frame update with a time step (f12): clamps it to [0, limit at 0x08CB6070] and runs the sub-module updates between two calls on the handle.
void func_08AD95EC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405D0u;
    const float step = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, state);
    call(rt, ctx, 0x08AEB908u, {word(rt, state + 0x28u)});
    const float limit = float_at(rt, 0x08CB6070u);
    float clamped = limit;  // also for a NaN step
    if (step < limit) clamped = step < 0.0f ? 0.0f : step;
    for (const u32 update : {0x08ADE5A4u, 0x08AE63E0u, 0x08AE9250u, 0x08AEB4CCu, 0x08ADE8C4u}) call(rt, ctx, update, {}, {clamped});
    give(ctx, state);
    call(rt, ctx, 0x08AEB930u, {word(rt, state + 0x28u)});
}

// Selects the current index (a0, below 3) of the module state and returns the previous one; logs and returns -1 for any other index.
void func_08AD97D8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = 0x08D405D0u;
    const u32 index = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 previous = word(rt, state + 0x14u);
    if (index < 3u) {
        give(ctx, previous);
        if (previous != index) {
            put(rt, state + 0x14u, index);
            call(rt, ctx, 0x08AE2160u, {index, state});
            give(ctx, previous);
        }
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        give(ctx, 0x08CE0000u);
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9085Cu, 0x43Cu, 0x08C90A18u, index});
    }
    give(ctx, 0xFFFFFFFFu);
}

// Unless blocked (a0, returned as is): when 0x08AE0968(object a2) has bit 0 set, calls callback (a1) with (object, value a3). Returns 0 otherwise.
void func_08AD98F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 blocked = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, blocked);
    if (blocked != 0u) return;
    const u32 enabled = call(rt, ctx, 0x08AE0968u, {object}) & 1u;
    give(ctx, enabled);
    if (enabled != 0u) call(rt, ctx, callback, {object, value});
}

// Byte size of an image: format (a0), bytes per unit (a1; a3 for format 6), whether it has the 0x100 header (t0), pixel count (t1).
void func_08AD9B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 unit = argument(ctx, 1);
    const u32 frame_bytes = argument(ctx, 3);
    const u32 has_header = argument(ctx, 4);
    const u32 pixels = argument(ctx, 5);
    const s32 count = signed_of(pixels);
    if (count < 0) {
        give(ctx, pixels);
        return;
    }
    switch (format) {
    case 3u: give(ctx, static_cast<u32>(count / 28) * unit * 16u); break;
    case 5u: give(ctx, static_cast<u32>(count / 6) * unit * 4u); break;
    case 6u:
        if (has_header != 0u) {
            const s32 frames = signed_of(pixels - 0x100u) / 1536;
            const s32 size = signed_of(static_cast<u32>(frames) * frame_bytes);
            give(ctx, static_cast<u32>(size > 0 ? size : 0));
        } else {
            const s32 frames = signed_of(pixels + 0x5FFu) / 1536;
            give(ctx, static_cast<u32>(frames) * frame_bytes);
        }
        break;
    case 16u:
    case 17u: give(ctx, unit * pixels * 4u); break;
    default: give(ctx, unit * pixels * 2u); break;
    }
}

// Pixel count of an image from its byte size (t1): format (a0), bytes per unit (a1; a3 for format 6). A negative size is returned as is.
void func_08AD9C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 unit = argument(ctx, 1);
    const s32 frame_bytes = signed_of(argument(ctx, 3));
    const s32 size = signed_of(argument(ctx, 5));
    if (size < 0) {
        give(ctx, static_cast<u32>(size));
        return;
    }
    switch (format) {
    case 3u: give(ctx, static_cast<u32>(quotient(size, signed_of(unit * 16u))) * 28u); break;
    case 5u: give(ctx, static_cast<u32>(quotient(size, signed_of(unit * 4u))) * 6u); break;
    case 6u: give(ctx, static_cast<u32>(quotient(size, frame_bytes)) * 1536u); break;
    case 16u:
    case 17u: give(ctx, static_cast<u32>(quotient(size, signed_of(unit * 4u)))); break;
    default: give(ctx, static_cast<u32>(quotient(size, signed_of(unit * 2u)))); break;
    }
}

} // namespace st_08AD62DC
} // namespace gt::game

GT_DECOMP(0x08AD62DCu, gt::game::st_08AD62DC::func_08AD62DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD6334u, gt::game::st_08AD62DC::func_08AD6334, gt::ReturnKind::Word);
GT_DECOMP(0x08AD63FCu, gt::game::st_08AD62DC::func_08AD63FC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD650Cu, gt::game::st_08AD62DC::func_08AD650C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD690Cu, gt::game::st_08AD62DC::func_08AD690C, gt::ReturnKind::Word);
GT_DECOMP(0x08AD90ACu, gt::game::st_08AD62DC::func_08AD90AC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9404u, gt::game::st_08AD62DC::func_08AD9404, gt::ReturnKind::Word);
GT_DECOMP(0x08AD95ECu, gt::game::st_08AD62DC::func_08AD95EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AD97D8u, gt::game::st_08AD62DC::func_08AD97D8, gt::ReturnKind::Word);
GT_DECOMP(0x08AD98F0u, gt::game::st_08AD62DC::func_08AD98F0, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9B14u, gt::game::st_08AD62DC::func_08AD9B14, gt::ReturnKind::Word);
GT_DECOMP(0x08AD9C18u, gt::game::st_08AD62DC::func_08AD9C18, gt::ReturnKind::Word);
