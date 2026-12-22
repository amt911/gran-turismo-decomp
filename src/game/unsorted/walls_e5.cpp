// Seven functions whose originals reach imports that block or have side effects (kernel locks, semaphores, thread waits), so
// the synthetic gate compares them by answering each import itself and checking the import calls of both runs. Hand-written
// from `tools.disasm`.
//
// 0x088D81C4 (a0 = loader object): the loading loop. Each pass runs 0x08B28C44 on +0x6CC and, while +0x14 is set and the byte
// +0x6F8 (quit) is clear, resolves the "crs/..." path, releases the previous shared resource, loads and builds the new one and
// hands it on. Ends when the quit byte is set.
// 0x088DD144 (a0 = race object, a1 = car index, a2 = word, a3 / t0 = flag bytes): sets up the state of one car's slot.
// 0x08862438 (a0 = object, a1 = slot, a2 = request): fills the 80-byte record of a slot (and mirrors it to a second one).
// 0x08862C90 (a0 = object): builds the sub-objects of a screen.
// 0x08874C04 (a0 = object, a1 = loader, a2 = path "name:ext%suffix"): splits the path and stores the file names.
// 0x088FCCCC (a0 = owner, a1 / a2 = words): creates a shared object, then runs a member function or queues it.
// 0x0897BC08 (a0 = object): pushes a `true` on the bit stack at +0x74 and pumps until it is popped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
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

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call(rt, ctx, function, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// One more reference on a non-null control block (ll/sc: v0 = 1 afterwards).
void retain(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    put(rt, control + 4u, word(rt, control + 4u) + 1u);
    ctx.gpr[2] = 1u;
}

// Drops one reference of a non-null control block: at the last one slot +8 runs, then the weak count +8 drops and at its
// last one slot +0xC runs. v0 = 1 (the `sc`) unless a slot ran last.
void release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    const u32 count = word(rt, control + 4u);
    put(rt, control + 4u, count - 1u);
    ctx.gpr[2] = 1u;
    if (count != 1u) return;
    call_slot(rt, ctx, control, 0x08u, {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak == 1u) call_slot(rt, ctx, control, 0x0Cu, {control});
}

constexpr u32 kNew = 0x08B62344u;
constexpr u32 kLink = 0x08B8E380u;       // shared pointer set-up (&control, object, object)
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kMemcpy = 0x08B7C830u;
constexpr u32 kEmptyText = 0x08D75298u;

// ---- 0x088D81C4 ----
void func_088D81C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x110u);
    const u32 pair_frame = frame.at(0u);
    const u32 path = frame.at(8u);
    const u32 stat = frame.at(0x48u);
    const u32 found = frame.at(0x90u);
    const u32 name = self + 4u;
    const u32 pair_member = self + 0x6B4u;

    for (;;) {
        call(rt, ctx, 0x08B28C44u, {self + 0x6CCu});
        if (word(rt, self + 0x14u) != 0u && byte_at(rt, self + 0x6F8u) == 0u) {
            put_byte(rt, path + 0u, 'c');
            put_byte(rt, path + 1u, 'r');
            put_byte(rt, path + 3u, '/');
            put_byte(rt, path + 2u, 's');
            call(rt, ctx, 0x088D5FDCu, {name, path + 4u, 0x3Cu});
            call(rt, ctx, 0x08B0EC60u, {found, path});
            for (u32 k = 0u; k < 0x3Cu; k += 4u) put(rt, stat + k, word(rt, found + k));

            const u32 status = word(rt, stat);
            const u32 size = word(rt, stat + 0x10u);
            const u32 old_control = word(rt, pair_member + 4u);
            put(rt, pair_member, 0u);
            const u32 wanted = (status == 0u) ? size : 0u;
            put(rt, pair_member + 4u, 0u);
            release(rt, ctx, old_control);

            if (wanted != 0u) {
                const u32 source = call(rt, ctx, 0x089624ECu, {self + 0x6A4u});
                const u32 holder = word(rt, source);
                u32 value = 0u;
                if (holder != 0u) {
                    const u32 mutex = holder + 0x6Cu;
                    call(rt, ctx, kLock, {mutex});
                    value = call(rt, ctx, 0x08B2CB18u, {holder + 8u, wanted, 0x80u});
                    call(rt, ctx, kUnlock, {mutex});
                    const u32 control = word(rt, source + 4u);
                    const u32 object = word(rt, source);
                    retain(rt, ctx, control);
                    put(rt, pair_frame, value);
                    retain(rt, ctx, control);
                    retain(rt, ctx, control);

                    const u32 node = call(rt, ctx, kNew, {0x18u});
                    put(rt, node + 4u, 1u);
                    put(rt, node, 0x08CC2F90u);
                    put(rt, node + 0xCu, value);
                    put(rt, node + 8u, 1u);
                    put(rt, node + 0x10u, object);
                    put(rt, node + 0x14u, control);
                    retain(rt, ctx, control);
                    put(rt, pair_frame + 4u, node);
                    release(rt, ctx, control);
                    if (word(rt, pair_frame + 4u) == 0u) {
                        const u32 mutex2 = object + 0x6Cu;
                        call(rt, ctx, kLock, {mutex2});
                        call(rt, ctx, 0x08B2CE7Cu, {object + 8u, value});
                        const u32 used = call(rt, ctx, 0x08B2D1A8u, {object + 8u});
                        if (used == word(rt, object + 0x68u)) call(rt, ctx, 0x08B34CA0u, {mutex2});
                        call(rt, ctx, kUnlock, {mutex2});
                    }
                    release(rt, ctx, control);
                    call(rt, ctx, kLink, {pair_frame + 4u, value, value});
                    release(rt, ctx, control);
                } else {
                    put(rt, pair_frame, 0u);
                    put(rt, pair_frame + 4u, 0u);
                }

                const u32 next_control = word(rt, pair_frame + 4u);
                const u32 previous = word(rt, pair_member + 4u);
                put(rt, pair_member, word(rt, pair_frame));
                if (next_control != previous) {
                    retain(rt, ctx, next_control);
                    const u32 displaced = word(rt, pair_member + 4u);
                    release(rt, ctx, displaced);
                    put(rt, pair_member + 4u, next_control);
                }
                release(rt, ctx, word(rt, pair_frame + 4u));
                call(rt, ctx, 0x088FE08Cu, {word(rt, self + 0x18u), path, word(rt, pair_member), wanted});
            }

            call(rt, ctx, 0x088D6048u, {name, path, 0x40u});
            const u32 extra = word(rt, self + 0x640u);
            if (extra != 0u) {
                call(rt, ctx, 0x088E6A9Cu, {extra, path, word(rt, self + 0x6C0u), word(rt, self + 0x6C4u)});
            }
            const u32 screen = word(rt, self + 0x130u);
            const u32 low = word(rt, self + 0x6C0u);
            const u32 high = word(rt, self + 0x6C4u);
            put(rt, screen + 0x20u, low);
            put(rt, screen + 0x24u, high);
            ctx.gpr[3] = high;
            call(rt, ctx, 0x088FF228u, {word(rt, self + 0x14u), path});
        }
        const u32 quit = byte_at(rt, self + 0x6F8u);
        ctx.gpr[2] = quit;
        if (quit != 0u) return;
    }
}

// ---- 0x088DD144 ----
// Byte offset of a car's 760-byte record.
u32 car_offset(u32 index) { return ((index << 7) - (index << 5) - index) << 3; }

void func_088DD144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 kind_word = ctx.gpr[6];
    const u32 hidden = ctx.gpr[7] & 0xFFu;
    const u32 quiet = ctx.gpr[8] & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const float saved_f20 = ctx.fpr[20];
    const u32 car = word(rt, self + 0xC0u) + car_offset(index);
    call(rt, ctx, 0x088E7F1Cu, {car});
    if (call(rt, ctx, 0x088E8920u, {car, hidden}) == 0u) return;

    const u32 text = self + 4u;
    u32 mode = call(rt, ctx, 0x088D6358u, {text});
    const u32 entry = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    const u32 is_one = (word(rt, car + 0x1Cu) == 1u) ? 1u : 0u;
    u32 flag = 1u;
    if (call(rt, ctx, 0x088D62FCu, {text}) != 0u) {
        flag = byte_at(rt, word(rt, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
    if (is_one != 0u) {
        const u32 extra = word(rt, self + 0x640u);
        if (extra != 0u) {
            const u32 low = call(rt, ctx, 0x088E4860u, {extra, index});
            if ((low | ctx.gpr[3]) != 0u) flag = 1u;
        }
    }
    const u32 info = frame.at(0x24u);
    const u32 info2 = frame.at(0x30u);
    call(rt, ctx, 0x088D2F9Cu, {info});
    s32 laps = 0;
    if (is_one == 0u || flag != 0u) {
        mode = call(rt, ctx, 0x088D6358u, {text});
        if (mode == 2u) {
            const u32 answer = call(rt, ctx, 0x088D62FCu, {text});
            mode = 2u;
            if (answer == 1u) mode = call(rt, ctx, 0x088DB2C8u, {self, index}) == 0u ? 1u : 2u;
        }
        if (mode == 0u || mode == 10u || mode == 13u || mode == 14u) {
            call(rt, ctx, 0x088E8A44u, {car, 1u});
        } else if (mode == 2u) {
            call(rt, ctx, 0x088E8A44u, {car, 3u});
            kind_word = call(rt, ctx, 0x088E7F14u, {car});
        } else {
            call(rt, ctx, 0x088E8A44u, {car, 7u});
        }
        call(rt, ctx, 0x088D414Cu, {frame.at(0u), word(rt, self + 0x620u), kind_word, mode});
        call(rt, ctx, 0x088D2FC8u, {info, frame.at(0u)});
        laps = static_cast<s32>(word(rt, frame.at(0x40u)));
        call(rt, ctx, 0x088E7FA4u, {car, info, info2});
    } else {
        call(rt, ctx, 0x088E7FECu, {car, info, info2});
    }
    call(rt, ctx, 0x088E8CC0u, {car});
    put_byte(rt, word(rt, self + 0x598u) + (index << 3), 1u);
    if (hidden == 0u) {
        call_slot(rt, ctx, word(rt, self + 0x148u), 0x24u, {word(rt, self + 0x148u), index});
    }
    const u32 screen = word(rt, self + 0x130u);
    const u32 cars = word(rt, self + 0xC0u);
    const u32 view = word(rt, self + 0x148u);
    const s32 other = static_cast<std::int8_t>(byte_at(rt, index + screen + 0x54u));
    const u32 view_table = word(rt, view);
    const u32 other_state = word(rt, car_offset(static_cast<u32>(other)) + cars + 0x1Cu);
    const u32 pick = call(rt, ctx, 0x088DD0E4u, {self, index});
    const u32 other_one = (other_state == 1u) ? 1u : 0u;
    const u32 show = word(rt, view_table + 0x30u);
    ctx.gpr[3] = show;
    call(rt, ctx, show, {view, index, info, info2, other_one, pick, entry, word(rt, self + 0x5D0u)});

    if (mode != 12u && laps > 0) {
        const s32 limit = static_cast<s32>(call_slot(rt, ctx, word(rt, self + 0x14Cu), 0x34u, {word(rt, self + 0x14Cu), index}));
        if (0 < limit) laps = limit < laps ? limit : laps;
        const float speed = psp_mul(static_cast<float>(laps), std::bit_cast<float>(0x3E8E38E4u));
        const u32 target = word(rt, self + 0x148u);
        const u32 table = word(rt, target);
        const u32 function = word(rt, table + 0x44u);
        ctx.gpr[3] = table;
        ctx.gpr[2] = function;
        const GuestResult result = call_guest(rt, ctx, function, {target, index}, {speed});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    const u32 found = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    if (found != 0u) put(rt, found + 0x10u, 0u);
    u32 sound = word(rt, car + 0xCu);
    call(rt, ctx, 0x088DA704u, {self, index});
    call(rt, ctx, 0x088DA74Cu, {self, index});
    if (static_cast<s32>(word(rt, car + 0x1FCu)) < -1) {
        call_slot(rt, ctx, sound, 0x60u, {sound});
        call(rt, ctx, 0x088DA964u, {self, index});
    }
    const u32 timer = word(rt, self + 0x618u);
    const u32 clock = call(rt, ctx, 0x088FE518u, {word(rt, self + 0x14u)});
    const float level = float_at(rt, frame.at(0x3Cu));
    ctx.fpr[20] = level;
    u32 running = 1u;
    if (call(rt, ctx, 0x088D62FCu, {text}) != 1u) {
        running = call(rt, ctx, 0x088D62FCu, {text}) == 2u ? 1u : 0u;
    }
    {
        const GuestResult result = call_guest(rt, ctx, 0x088E9054u, {car, timer, clock, running}, {level});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.fpr[0] = result.f0;
    }
    ctx.fpr[20] = saved_f20;

    u32 panel = 0u;
    if (hidden == 0u) {
        call_slot(rt, ctx, word(rt, self + 0x14Cu), 0x08u, {word(rt, self + 0x14Cu), index});
        const u32 overlay = word(rt, self + 0x5CCu);
        if (overlay != 0u) {
            call_slot(rt, ctx, overlay, 0x14u, {overlay, index});
            panel = word(rt, self + 0x5CCu);
        }
    } else {
        panel = word(rt, self + 0x5CCu);
    }
    if (panel != 0u) {
        u32 state = call(rt, ctx, 0x088D4CB8u, {text});
        const u32 target = call(rt, ctx, 0x088DA588u, {self, index});
        if (is_one != 0u || target == 0u || call_slot(rt, ctx, target, 0x58u, {target}) == 0u) state = 0u;
        const u32 overlay = word(rt, self + 0x5CCu);
        call_slot(rt, ctx, overlay, 0x28u, {overlay, index, state});
        const u32 again = word(rt, self + 0x5CCu);
        call_slot(rt, ctx, again, 0x20u, {again, index});
    }
    const u32 clock_owner = word(rt, self + 0x14u);
    const u32 count = call(rt, ctx, 0x088DAA84u, {self});
    call(rt, ctx, 0x088E8C88u, {car, clock_owner, index, count});
    if (call(rt, ctx, 0x088D5D34u, {text}) != 0xFFFFFFFFu) {
        const u32 low = call(rt, ctx, 0x088D9C70u, {self});
        const u32 high = ctx.gpr[3];
        ctx.gpr[4] = car;
        ctx.gpr[6] = low;
        ctx.gpr[7] = high;
        call(rt, ctx, 0x088E84B8u, {car, ctx.gpr[5], low, high});
    }
    const u32 marker = word(rt, self + 0x134u);
    if (marker != 0u && hidden == 0u) {
        const u32 table = word(rt, marker);
        const u32 function = word(rt, table + 0x10u);
        ctx.gpr[2] = table;
        ctx.gpr[3] = function;
        call(rt, ctx, function, {marker, index, is_one, word(rt, car + 0xCu), entry});
    }
    u32 driver = call(rt, ctx, 0x088DA588u, {self, index});
    if (driver != 0u && call(rt, ctx, 0x088DC858u, {self, index}) == 0u &&
        call_slot(rt, ctx, driver, 0x58u, {driver}) != 0u) {
        const u32 audio = call(rt, ctx, 0x088CBFD4u, {});
        call(rt, ctx, 0x088CB3A4u, {audio});
    }
    const u32 done = call(rt, ctx, 0x088DA0BCu, {self});
    ctx.gpr[3] = quiet;
    if (done == 0u) return;
    if (quiet != 0u) return;
    const u32 view_now = word(rt, self + 0x148u);
    const u32 table = word(rt, view_now);
    const u32 state_one = (word(rt, car + 0x1Cu) == 1u) ? 1u : 0u;
    const u32 function = word(rt, table + 0x3Cu);
    ctx.gpr[2] = table;
    ctx.gpr[3] = function;
    call(rt, ctx, function, {view_now, index, state_one, driver});
}

// ---- 0x08862438 ----
void copy_bytes(Runtime &rt, u32 to, u32 from, u32 length) {
    for (u32 k = 0u; k < length; ++k) put_byte(rt, to + k, byte_at(rt, from + k));
}

void func_08862438(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const u32 request = ctx.gpr[6];
    GuestFrame frame(ctx, 0xE0u);
    const u32 base = frame.at(0u);
    const u32 elements = frame.at(0x48u);
    const u32 info = frame.at(0x10u);
    call(rt, ctx, 0x088A79ACu, {base, 0u});
    call(rt, ctx, 0x08897B8Cu, {elements});
    call(rt, ctx, 0x08897B8Cu, {elements + 0x30u});
    call(rt, ctx, 0x08866510u, {word(rt, request + 8u), word(rt, request + 0xCu), info, base, elements});

    auto destroy = [&] {
        call(rt, ctx, 0x088978B4u, {elements + 0x30u});
        call(rt, ctx, 0x088978B4u, {elements});
        call(rt, ctx, 0x088A7548u, {base});
    };
    if (static_cast<s32>(slot) < 0) {
        destroy();
        return;
    }
    const u32 record = self + slot * 80u + 0x4120u;
    put_byte(rt, record + 0x17u, 1u);
    const u32 name = record + 6u;
    const u32 kind = word(rt, request);
    put_byte(rt, record + 0x19u, 0u);
    put_byte(rt, record + 0x18u, kind != 0u ? 1u : 0u);
    put_byte(rt, record + 0x1Au, 0u);
    put(rt, record + 0x44u, word(rt, request + 8u));
    const u32 number = word(rt, frame.at(0x10u));
    const u32 sign = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, frame.at(0x1Bu)))));
    put(rt, record + 0x48u, word(rt, request + 0xCu));
    const u32 value_a = word(rt, frame.at(0x20u));
    const u32 value_b = word(rt, frame.at(0x24u));
    const u32 value_c = word(rt, frame.at(0x28u));
    const u32 extra = word(rt, request + 0x14u);
    put_half(rt, record + 0x1Eu, number);
    put(rt, record + 0x24u, sign);
    put(rt, record + 0x38u, value_a);
    put(rt, record + 0x3Cu, value_b);
    put(rt, record + 0x40u, value_c);
    put(rt, record + 0x28u, extra);
    put_byte(rt, record + 0x1Bu, 0u);
    put_byte(rt, record + 0x1Cu, 0u);
    call(rt, ctx, kMemcpy, {name, frame.at(0x32u), 0x10u});
    call(rt, ctx, kMemcpy, {record, frame.at(0x2Cu), 4u});
    put_byte(rt, record + 0x16u, 0u);
    put_byte(rt, record + 4u, static_cast<u32>(-1));
    put_byte(rt, record + 5u, static_cast<u32>(-1));

    if (byte_at(rt, record + 0x18u) == 0u) {
        const s32 which = static_cast<std::int16_t>(half_at(rt, record + 0x1Eu));
        const u32 table = word(rt, self + 0x3F50u);
        const u32 units = (static_cast<u32>(which) << 6) - (static_cast<u32>(which) << 3);
        const u32 target = word(rt, table) + (units << 3) - units;  // 0x188-byte entries
        call(rt, ctx, 0x0885D508u, {target, slot});
        put_byte(rt, target + 0x15u, word(rt, frame.at(0x14u)) != 0u ? 1u : 0u);
    }
    call(rt, ctx, 0x088DAA40u, {word(rt, self + 0x5ACu), slot, word(rt, record + 0x40u)});
    const u32 entry = call(rt, ctx, 0x0885DDD8u,
                           {self, ctx.gpr[5], word(rt, record + 0x38u), word(rt, record + 0x3Cu)});
    put(rt, entry + 0xCu, word(rt, record + 0x40u));

    if (word(rt, frame.at(0x14u)) != 0u) {
        const u32 bank = word(rt, self + 0x3E78u);
        const u32 units = (bank << 6) - (bank << 3);
        const u32 target = units + (units << 7) + self + 0x608u;  // 7224-byte banks
        ctx.gpr[2] = bank;
        call(rt, ctx, 0x0888A9B8u, {target, slot, name, ctx.gpr[7], 0xFFFFFFFFu, 0xFFFFFFFFu, 0u});
        destroy();
        return;
    }
    if (byte_at(rt, request + 0x18u) != 0u) {
        call(rt, ctx, 0x08860C80u, {self, slot, 0u, 0xFFFFFFFFu});
        destroy();
        return;
    }
    const s32 partner = static_cast<s32>(word(rt, request + 0x10u));
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    s32 slots = 1;
    put(rt, frame.at(8u), slot);
    if (partner >= 0) {
        const u32 twin = self + static_cast<u32>(partner) * 80u + 0x4120u;
        const u32 twin_name = twin + 6u;
        std::uint8_t text[16];
        for (u32 k = 0u; k < 16u; ++k) text[k] = static_cast<std::uint8_t>(byte_at(rt, name + k));
        const u32 flag18 = byte_at(rt, record + 0x18u);
        const u32 half1e = half_at(rt, record + 0x1Eu);
        const u32 word24 = word(rt, record + 0x24u);
        const u32 word28 = word(rt, record + 0x28u);
        const u32 word44 = word(rt, record + 0x44u);
        const u32 word48 = word(rt, record + 0x48u);
        const u32 half20 = half_at(rt, record + 0x20u);
        put(rt, frame.at(0xCu), static_cast<u32>(partner));
        slots = 2;
        put_byte(rt, twin + 0x18u, flag18);
        put_half(rt, twin + 0x1Eu, half1e);
        put(rt, twin + 0x24u, word24);
        put(rt, twin + 0x28u, word28);
        put(rt, twin + 0x44u, word44);
        put(rt, twin + 0x48u, word48);
        put_half(rt, twin + 0x20u, half20);
        put_byte(rt, twin + 0x19u, 0u);
        put_byte(rt, twin + 0x1Au, 0u);
        put_byte(rt, twin + 0x1Bu, 0u);
        for (u32 k = 0u; k < 16u; ++k) put_byte(rt, twin_name + k, text[k]);
        const u32 last = byte_at(rt, name + 0x10u);
        std::uint8_t head[4];
        for (u32 k = 0u; k < 4u; ++k) head[k] = static_cast<std::uint8_t>(byte_at(rt, record + k));
        put_byte(rt, twin_name + 0x10u, last);
        for (u32 k = 0u; k < 4u; ++k) put_byte(rt, twin + k, head[k]);
    }
    if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) != 0u) {
        call(rt, ctx, 0x088DC784u, {word(rt, self + 0x5ACu), 1u});
    }
    for (s32 i = 0; i < slots; ++i) {
        const u32 value = word(rt, frame.at(8u + 4u * static_cast<u32>(i)));
        call(rt, ctx, 0x08860C80u, {self, value, base, i != 0 ? slot : 0xFFFFFFFFu});
    }
    destroy();
}

// ---- 0x08862C90 ----
void func_08862C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    const u32 view = self + 0x3F88u;
    const u32 region = self + 0xD8u;
    const u32 slot_a = self + 0x3F90u;
    const u32 group = self + 0xA0u;
    const u32 list = self + 0x600u;
    const u32 events = self + 0x5BCu;
    const u32 pool = self + 0x5CCu;

    call(rt, ctx, 0x08866908u, {self});
    u32 first = call(rt, ctx, 0x08ABF3CCu, {0x08C9F5ACu, 8u});
    put(rt, self + 0x90u, first);
    const u32 handle = self + 0x3F80u;
    put(rt, frame.at(0x20u), handle);
    call_slot(rt, ctx, first, 0x0Cu, {first});
    const u32 second = call(rt, ctx, 0x08ABF3CCu, {0x08C9F5C8u, 8u});
    put(rt, self + 0x94u, second);
    call_slot(rt, ctx, second, 0x0Cu, {second});
    const u32 b = word(rt, self + 0x94u);
    call_slot(rt, ctx, b, 0x30u, {b, 0u});
    const u32 a = word(rt, self + 0x90u);
    call_slot(rt, ctx, a, 0x30u, {a, 0u});
    const u32 big = call(rt, ctx, kNew, {0x110u});
    call(rt, ctx, 0x0890BD30u, {big});
    put(rt, self + 0x98u, big);
    put_byte(rt, self + 0x9Cu, 0u);
    put(rt, self + 0x58u, group);
    const u32 owner = call(rt, ctx, 0x0885DDC8u, {});
    call(rt, ctx, 0x0892BAA8u, {region, group, owner, 0u});
    const u32 mode = call(rt, ctx, 0x0892B71Cu, {0u});
    const u32 font = call(rt, ctx, 0x08B21938u, {mode});
    put(rt, self + 0x36Cu, font);
    put(rt, self + 0x5BCu, self);
    call(rt, ctx, 0x08896CC8u, {events, 0u, 0x088612B8u});
    call(rt, ctx, 0x08896CC8u, {events, 1u, 0x0885DEE8u});
    call(rt, ctx, 0x08896CC8u, {events, 2u, 0x0885DEF0u});

    const u32 menu = call(rt, ctx, kNew, {0x788u});
    call(rt, ctx, 0x088E29DCu, {menu, word(rt, self + 0x90u)});
    put(rt, self + 0x5ACu, menu);
    call(rt, ctx, 0x088D9C34u, {menu, 0u, 0x1C38u});
    const u32 table = call(rt, ctx, kNew, {0x64u});
    call(rt, ctx, 0x088A31B4u, {table, 4u});
    put(rt, self + 0x5B0u, table);
    const u32 scroll = call(rt, ctx, kNew, {0x44u});
    call(rt, ctx, 0x088982C4u, {scroll});
    const u32 table_now = word(rt, self + 0x5B0u);
    put(rt, self + 0x5B4u, scroll);
    call(rt, ctx, 0x08898664u, {scroll, word(rt, table_now + 0x54u)});
    call(rt, ctx, 0x088914B4u,
         {word(rt, frame.at(0x20u)), word(rt, self + 0x5ACu), word(rt, self + 0x5B0u), word(rt, self + 0x5B4u), view, slot_a});
    call(rt, ctx, 0x0889364Cu, {list});
    call(rt, ctx, 0x08865F04u,
         {self + 0x3F58u, region, word(rt, self + 0x5ACu), word(rt, self + 0x5B4u), list});
    const u32 context = word(rt, self + 0x5ACu);
    const u32 found = call(rt, ctx, 0x08866174u, {});
    call(rt, ctx, 0x088DA0ACu, {context, found});
    call(rt, ctx, 0x088DAEB0u, {word(rt, self + 0x5ACu), word(rt, self + 0x5B0u)});
    call(rt, ctx, 0x088DAF70u, {word(rt, self + 0x5ACu), word(rt, self + 0x5B4u)});
    call(rt, ctx, 0x088DA770u, {word(rt, self + 0x5ACu), 0x088627E4u, self});
    call(rt, ctx, 0x088DA77Cu, {word(rt, self + 0x5ACu), 0x08861528u, self});
    call(rt, ctx, 0x08896CB8u, {events});
    call(rt, ctx, 0x08917EE4u, {pool});
    call(rt, ctx, 0x08917E44u, {pool, region});
    call(rt, ctx, 0x088D9E60u, {word(rt, self + 0x5ACu), pool});

    const u32 lang = call(rt, ctx, 0x088C53C8u, {frame.at(2u)});
    const u32 scroll_1 = word(rt, self + 0x5B4u);
    put(rt, self + 0x5F0u, lang);
    call(rt, ctx, 0x0889867Cu, {scroll_1, lang});
    const u32 context_2 = word(rt, self + 0x5ACu);
    const u32 device = call(rt, ctx, 0x088B1340u, {});
    call(rt, ctx, 0x088B1350u, {frame.at(1u), device, context_2});
    const u32 made = ctx.gpr[2];
    const u32 scroll_2 = word(rt, self + 0x5B4u);
    put(rt, self + 0x5F4u, made);
    call(rt, ctx, 0x08898684u, {scroll_2, made});
    const u32 plugin = call(rt, ctx, 0x088EF7B4u, {frame.at(0u), 4u});
    put(rt, self + 0x5F8u, plugin);
    if (plugin != 0u) {
        const u32 context_3 = word(rt, self + 0x5ACu);
        const u32 lang_now = word(rt, self + 0x5F0u);
        const u32 made_now = word(rt, self + 0x5F4u);
        put(rt, frame.at(0xCu), context_3);
        put(rt, frame.at(0x10u), lang_now);
        put(rt, frame.at(0x14u), made_now);
        const u32 table_3 = word(rt, plugin);
        const u32 function = word(rt, table_3 + 8u);
        ctx.gpr[2] = table_3;
        ctx.gpr[3] = function;
        call(rt, ctx, function, {plugin, frame.at(0xCu)});
    }
    call(rt, ctx, 0x088DB5CCu, {word(rt, self + 0x5ACu), word(rt, self + 0x5F8u)});

    const u32 queue = call(rt, ctx, kNew, {8u});
    call(rt, ctx, 0x0889DA58u, {queue, 4u});
    const u32 made_queued = word(rt, self + 0x5F4u);
    put(rt, self + 0x5FCu, queue);
    call(rt, ctx, 0x0889D8A0u, {queue, made_queued, 0x088B1550u});
    const u32 plugin_now = word(rt, self + 0x5F8u);
    if (plugin_now != 0u) call(rt, ctx, 0x0889D8A0u, {word(rt, self + 0x5FCu), plugin_now, 0x08B8E500u});
    call(rt, ctx, 0x088A1408u, {word(rt, self + 0x5B0u), 0x0889D738u, word(rt, self + 0x5FCu)});
    call(rt, ctx, 0x088DAF80u, {word(rt, self + 0x5ACu), self + 0x3FDCu});
    call(rt, ctx, 0x088DAF78u, {word(rt, self + 0x5ACu), self + 0x3FE4u});
    call(rt, ctx, 0x088663A0u, {self + 0x401Cu});
    const u32 context_4 = word(rt, self + 0x5ACu);
    put(rt, self + 0x45D8u, context_4);
    put(rt, frame.at(8u), context_4);
    put(rt, frame.at(4u), 0x08CBF368u);
    const u32 screen = call(rt, ctx, kNew, {0x38u});
    call(rt, ctx, 0x0888E7BCu,
         {screen, word(rt, self + 0x5ACu), pool, view, slot_a, word(rt, frame.at(0x20u)), list});
    put(rt, self + 0x5B8u, screen);
}

// ---- 0x08874C04 ----
void func_08874C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 loader = ctx.gpr[5];
    const u32 path = ctx.gpr[6];
    GuestFrame frame(ctx, 0x240u);
    const u32 holder = frame.at(0u);
    const u32 prefix = frame.at(8u);
    const u32 suffix = frame.at(0x28u);
    const u32 body = frame.at(0x48u);
    const u32 first_name = frame.at(0x108u);
    const u32 second_name = frame.at(0x188u);
    const u32 member = self + 0x14u;

    if ((half_at(rt, word(rt, member) + 0x26u) & 1u) != 0u) {
        const u32 object = call(rt, ctx, kNew, {0x68u});
        put(rt, object, 0x08CBFB30u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0xCu, kEmptyText + 0xCu);
        put(rt, object + 0x10u, kEmptyText + 0xCu);
        for (u32 k = 0x14u; k < 0x24u; k += 4u) put(rt, object + k, 0u);
        put_byte(rt, object + 0x24u, 0u);
        put_byte(rt, object + 0x25u, 0u);
        const u32 bits = word(rt, object + 0x24u);
        put(rt, object, 0x08CBFAF0u);
        put(rt, object + 0x24u, bits & ~0x10000u);
        put(rt, holder, object);
        const u32 control = call(rt, ctx, kNew, {0x10u});
        put(rt, control, 0x08CBFBB0u);
        put(rt, control + 4u, 1u);
        put(rt, control + 0xCu, object);
        put(rt, control + 8u, 1u);
        put(rt, holder + 4u, control);
        call(rt, ctx, kLink, {holder + 4u, object, object});

        const u32 new_object = word(rt, holder);
        const u32 old_object = word(rt, member);
        const u32 new_control = word(rt, holder + 4u);
        const u32 old_control = word(rt, member + 4u);
        put(rt, holder, old_object);
        put(rt, member, new_object);
        put(rt, member + 4u, new_control);
        put(rt, holder + 4u, old_control);
        release(rt, ctx, old_control);
    }

    put_byte(rt, body, 0u);
    put_byte(rt, suffix, 0u);
    put_byte(rt, prefix, 0u);
    u32 length = 0u;
    u32 start = 0u;
    u32 skip = 0u;
    if (byte_at(rt, path) != 0u) {
        s32 colon = -1;
        s32 percent = -1;
        u32 c = byte_at(rt, path);
        do {
            const s32 signed_c = static_cast<std::int8_t>(c);
            if (signed_c == ':') colon = static_cast<s32>(length);
            if (signed_c == '%') percent = static_cast<s32>(length);
            ++length;
            c = byte_at(rt, path + length);
        } while (c != 0u);
        if (colon >= 0) {
            call(rt, ctx, 0x08B79A88u, {prefix, path, static_cast<u32>(colon)});
            skip = static_cast<u32>(colon) + 1u;
            put_byte(rt, prefix + static_cast<u32>(colon), 0u);
            start = skip;
        }
        if (percent >= 0) {
            length = length - static_cast<u32>(percent) - 1u;
            call(rt, ctx, 0x08B79A88u, {suffix, path + static_cast<u32>(percent) + 1u, length});
            put_byte(rt, suffix + length, 0u);
            length = static_cast<u32>(percent);
        }
    }
    length -= start;
    call(rt, ctx, 0x08B79A88u, {body, path + skip, length});
    put_byte(rt, body + length, 0u);

    u32 name = path;
    u32 extra = 0u;
    if (call(rt, ctx, 0x08B35FD8u, {prefix, 0x08C9F99Cu}) == 0u) {
        call(rt, ctx, 0x08B37640u, {first_name, 0x08C9F9A4u, body});
        const u32 present = call(rt, ctx, 0x0886AF64u, {loader});
        name = first_name;
        if (present != 0u) {
            call(rt, ctx, 0x08B37640u, {second_name, 0x08C9F9B8u, body});
            extra = second_name;
        }
    }
    const u32 entry = word(rt, member);
    put(rt, entry + 0x24u, word(rt, entry + 0x24u) | 0x10000u);
    u32 record = word(rt, member);
    put(rt, record + 8u, call(rt, ctx, 0x0886B0A4u, {loader}));
    record = word(rt, member);
    put(rt, record + 4u, call(rt, ctx, 0x0886B0C8u, {loader, 0u}));
    const u32 file = word(rt, member);
    if (extra != 0u) {
        put_byte(rt, file + 0x24u, 2u);
        const u32 length_extra = call(rt, ctx, 0x08B35F60u, {extra});
        call(rt, ctx, 0x08B945C4u, {file + 0xCu, extra, length_extra});
        const u32 length_name = call(rt, ctx, 0x08B35F60u, {name});
        call(rt, ctx, 0x08B945C4u, {file + 0x10u, name, length_name});
    } else {
        put_byte(rt, file + 0x24u, 1u);
        const u32 length_name = call(rt, ctx, 0x08B35F60u, {name});
        call(rt, ctx, 0x08B945C4u, {file + 0xCu, name, length_name});
    }
    call(rt, ctx, 0x08B99268u, {member});
    call(rt, ctx, 0x0886BC14u, {loader});
    ctx.gpr[2] = 1u;
}

// ---- 0x088FCCCC ----
constexpr u32 kMethodPair = 0x08C8A4D8u;  // a member function pointer {offset, packed}
constexpr u32 kOnceGuard = 0x08D761B0u;
constexpr u32 kOnceObject = 0x08D76448u;

void func_088FCCCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    const u32 pair = frame.at(0u);
    const u32 request = frame.at(8u);
    const u32 member = self + 0x10u + 0x18u;

    const u32 target = word(rt, member);
    const u32 object = call(rt, ctx, kNew, {0x548u});
    call(rt, ctx, 0x088FCA30u, {object, first, second, 1u});
    put(rt, object, 0x08CC4300u);
    put(rt, pair, object);
    const u32 control = call(rt, ctx, kNew, {0x10u});
    put(rt, control, 0x08CC4370u);
    put(rt, control + 4u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, control + 8u, 1u);
    put(rt, pair + 4u, control);
    call(rt, ctx, kLink, {pair + 4u, object, object});

    const u32 old_object = word(rt, target);
    const u32 new_object = word(rt, pair);
    put(rt, pair, old_object);
    put(rt, target, new_object);
    const u32 new_control = word(rt, pair + 4u);
    const u32 old_control = word(rt, target + 4u);
    put(rt, pair + 4u, old_control);
    put(rt, target + 4u, new_control);
    release(rt, ctx, word(rt, pair + 4u));

    const u32 holder = word(rt, member);
    const u32 owner = word(rt, holder);
    const u32 high_word = word(rt, kMethodPair + 4u);
    const u32 low_word = word(rt, kMethodPair);
    put(rt, request + 4u, high_word);
    const u32 lock_slot = owner + 4u;
    put(rt, request, low_word);
    const u32 found_low = call(rt, ctx, 0x08BBC08Cu, {request, high_word, low_word, owner});
    const u32 found_high = ctx.gpr[3];
    put(rt, frame.at(0x10u), found_low);
    put(rt, frame.at(0x14u), found_high);
    put(rt, frame.at(0x20u), found_low);
    put(rt, frame.at(0x24u), found_high);

    const u32 entry = word(rt, member);
    const u32 ref = word(rt, entry + 4u);
    const u32 data = word(rt, entry);
    retain(rt, ctx, ref);
    const u32 mutex = word(rt, lock_slot);
    const u32 packed = word(rt, frame.at(0x14u));
    retain(rt, ctx, ref);
    const u32 offset = word(rt, frame.at(0x10u));
    call(rt, ctx, kLock, {mutex});
    if (word(rt, mutex + 0x2Cu) == 0u) {
        const u32 receiver = data + static_cast<u32>(static_cast<s32>(packed) >> 1);
        u32 function = offset;
        if ((packed & 1u) != 0u) function = word(rt, word(rt, receiver) + offset);
        ctx.gpr[2] = function;
        call(rt, ctx, function, {receiver});
    } else {
        const u32 queue = mutex + 0x34u;
        retain(rt, ctx, ref);
        const u32 node = call(rt, ctx, kNew, {0x14u});
        put(rt, node, 0x08CC4388u);
        put(rt, node + 4u, data);
        put(rt, node + 8u, ref);
        retain(rt, ctx, ref);
        put(rt, node + 0x10u, packed);
        put(rt, node + 0xCu, offset);
        const u32 current = word(rt, queue);
        if (current != node) {
            const u32 other = word(rt, queue + 4u);
            if (other != 0u) {
                const u32 other_table = word(rt, other);
                const u32 function = word(rt, other_table);
                ctx.gpr[3] = other_table;
                ctx.gpr[2] = function;
                call(rt, ctx, function, {other, current});
                put(rt, queue + 4u, 0u);
                put(rt, queue, 0u);
            }
            put(rt, queue, node);
            const s32 guard = static_cast<std::int8_t>(byte_at(rt, kOnceGuard));
            if (guard == 0 && call(rt, ctx, 0x08B6441Cu, {kOnceGuard}) != 0u) {
                put(rt, kOnceObject, 0x08CC43A0u);
                call(rt, ctx, 0x08B64494u, {kOnceGuard});
            }
            put(rt, queue + 4u, kOnceObject);
        }
        release(rt, ctx, ref);
    }
    call(rt, ctx, kUnlock, {mutex});
    release(rt, ctx, ref);
    release(rt, ctx, ref);
}

// ---- 0x0897BC08 ----
void func_0897BC08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 stack = self + 0x74u;
    const u32 begin_word = stack;       // +0
    const u32 begin_bit = stack + 4u;   // +4
    const u32 end_word = stack + 8u;    // +8
    const u32 end_bit = stack + 0xCu;   // +0xC
    const u32 limit = stack + 0x10u;    // +0x10

    u32 state = call(rt, ctx, 0x089D5B30u, {});
    call(rt, ctx, 0x0897BB18u, {self, state});

    const u32 old_end = word(rt, end_word);
    if (old_end != word(rt, limit)) {
        const u32 bit = word(rt, self + 0x80u);
        const u32 at = word(rt, self + 0x7Cu);
        const u32 next = bit + 1u;
        put(rt, self + 0x80u, next);
        if (next == 0x20u) {
            put(rt, self + 0x80u, 0u);
            put(rt, self + 0x7Cu, at + 4u);
        }
        put(rt, at, word(rt, at) | (1u << (bit & 31u)));
    } else {
        const u32 size = ((word(rt, self + 0x7Cu) - word(rt, self + 0x74u)) << 3) + word(rt, self + 0x80u) - word(rt, begin_bit);
        const u32 old_bit = word(rt, end_bit);
        const u32 capacity = size == 0u ? 0x3Fu : (size << 1) + 0x1Fu;
        const u32 bytes = (capacity >> 5) << 2;
        const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 source = word(rt, begin_word);
        const u32 source_bit = word(rt, begin_bit);
        const s32 count = static_cast<s32>(((old_end - source) << 3) + old_bit - source_bit);
        u32 current = word(rt, storage);
        u32 out = storage;
        u32 next_bit = 0u;  // the position of the pushed bit in *out
        u32 after = 1u;
        if (count > 0) {
            u32 in = source;
            u32 in_bit = source_bit;
            u32 out_bit = 0u;
            for (s32 done = 0; done != count;) {
                const u32 present = (1u << (in_bit & 31u)) & word(rt, in);
                const u32 mask = 1u << (out_bit & 31u);
                if (present != 0u) {
                    current |= mask;
                } else {
                    current &= ~mask;
                }
                put(rt, out, current);
                ++in_bit;
                ++done;
                u32 advanced = out_bit + 1u;
                after = out_bit + 2u;
                if (in_bit == 0x20u) {
                    in += 4u;
                    in_bit = 0u;
                }
                if (advanced == 0x20u) {
                    out += 4u;
                    current = word(rt, out);
                    advanced = 0u;
                    after = 1u;
                }
                next_bit = advanced;
                out_bit = advanced;
            }
        }
        u32 tail = out;
        if (after == 0x20u) {
            tail = out + 4u;
            after = 0u;
        }
        put(rt, out, (1u << (next_bit & 31u)) | current);
        u32 to_bit = after;
        u32 to = tail;
        const u32 end_now = word(rt, end_word);
        const s32 rest = static_cast<s32>(((end_now - old_end) << 3) + word(rt, end_bit) - old_bit);
        if (rest > 0) {
            u32 in = old_end;
            u32 in_bit = old_bit;
            for (s32 done = 0; done != rest;) {
                const u32 present = (1u << (in_bit & 31u)) & word(rt, in);
                const u32 mask = 1u << (to_bit & 31u);
                if (present != 0u) {
                    put(rt, to, mask | word(rt, to));
                } else {
                    put(rt, to, word(rt, to) & ~mask);
                }
                ++in_bit;
                ++done;
                ++to_bit;
                if (in_bit == 0x20u) {
                    in += 4u;
                    in_bit = 0u;
                }
                if (to_bit == 0x20u) {
                    to += 4u;
                    to_bit = 0u;
                }
            }
        }
        const u32 old_storage = word(rt, begin_word);
        put(rt, end_bit, to_bit);
        put(rt, end_word, to);
        if (old_storage != 0u) {
            call(rt, ctx, 0x08A5BC54u, {old_storage, (word(rt, limit) - old_storage) & ~3u, 4u});
        }
        put(rt, limit, storage + bytes);
        put(rt, begin_word, storage);
        put(rt, begin_bit, 0u);
    }

    for (;;) {
        const s32 bit_count = static_cast<s32>(word(rt, end_bit));
        const u32 word_pointer = word(rt, end_word);
        const s32 last = static_cast<s32>(static_cast<u32>(bit_count) - 1u);
        const s32 quotient_source = last < 0 ? static_cast<s32>(static_cast<u32>(bit_count) + 0x1Eu) : last;
        u32 at = static_cast<u32>(quotient_source >> 5) * 4u + word_pointer;
        s32 remainder = last % 32;
        if (remainder < 0) {
            remainder += 32;
            at -= 4u;
        }
        if ((word(rt, at) & (1u << static_cast<u32>(remainder))) == 0u) break;
        call(rt, ctx, 0x0897B6E4u, {self});
        call(rt, ctx, 0x0897B800u, {self});
        if (byte_at(rt, self + 0x88u) == 0u) {
            call(rt, ctx, 0x08979C60u, {self});
            call(rt, ctx, 0x08977318u, {self});
        }
        if (byte_at(rt, self + 0x88u) != 0u) call(rt, ctx, 0x0897BB68u, {self});
        call(rt, ctx, 0x08B1A844u, {});
    }
    const u32 word_pointer = word(rt, end_word);
    const u32 popped = word(rt, end_bit) - 1u;
    put(rt, end_bit, popped);
    if (popped == 0xFFFFFFFFu) {
        put(rt, end_bit, 0x1Fu);
        put(rt, end_word, word_pointer - 4u);
    }
    state = call(rt, ctx, 0x089D5B30u, {});
    call(rt, ctx, 0x0897BB18u, {self, state});
    const u32 end_now = word(rt, end_word);
    const u32 begin_now = word(rt, begin_word);
    ctx.gpr[2] = begin_now;
    ctx.gpr[3] = end_now;
    if (begin_now != end_now || word(rt, begin_bit) != word(rt, end_bit)) return;
    if (static_cast<s32>(call(rt, ctx, 0x08978574u, {self})) <= 0) return;
    tail_call(ctx, 0x0897851Cu, {self});
}

}  // namespace
}  // namespace walls_e5
}  // namespace gt::game

GT_DECOMP(0x088D81C4u, gt::game::walls_e5::func_088D81C4, gt::ReturnKind::Word);
GT_DECOMP(0x088DD144u, gt::game::walls_e5::func_088DD144, gt::ReturnKind::Word);
GT_DECOMP(0x08862438u, gt::game::walls_e5::func_08862438, gt::ReturnKind::Word);
GT_DECOMP(0x08862C90u, gt::game::walls_e5::func_08862C90, gt::ReturnKind::Word);
GT_DECOMP(0x08874C04u, gt::game::walls_e5::func_08874C04, gt::ReturnKind::Word);
GT_DECOMP(0x088FCCCCu, gt::game::walls_e5::func_088FCCCC, gt::ReturnKind::Word);
GT_DECOMP(0x0897BC08u, gt::game::walls_e5::func_0897BC08, gt::ReturnKind::Word);
