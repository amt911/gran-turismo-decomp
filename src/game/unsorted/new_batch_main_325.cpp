// New batch main 325: one function, structured C written by hand from `tools.disasm` (884 instructions).
//
// 0x088FF228 (course object = a0, name = a1): the course data loader. Under the lock at object + 0x10 it formats the
// course's data paths from `name` (`crs/%s.cam`, `crs/%s.cinf`, `crs/%s.rwy`, `crs/%s`, `crs/%s.layout`), compares
// `crs/%s` with the path already stored at object[0]->0x44, and otherwise loads the cam file and the cinf file through
// the resource loader 0x08B0EC60 / 0x08B10170, keeps each one as a raw data pointer plus a counted holder at
// object[0] + 0x28/+0x2C and + 0x34/+0x38, then builds the layout state block through 0x08BD25E4 and hands it to
// 0x08BCF9E4. The block is destroyed again through 0x08B28BE0 / 0x08B64654 unless the object's state count at +0x2C
// keeps it alive. Bytes +0x8 / +0x9 / +0xA / +0xC of the object are the "loaded", "started", "in progress" and
// "reset requested" flags. The counted-pointer steps (`ll`/`sc`) are single-threaded here: a load and a store.
//
// Every call passes the argument registers the original sets before its `jal`; a `jal`'s delay slot runs before the
// callee (the flags stored in one are stored first here). v0 is set by the last call on every exit, as the original
// leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_325 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Copies the 0x3C-byte block: three 16-byte chunks and a 12-byte tail, as the original's copy loops do.
void copy_3c(Runtime &rt, u32 to, u32 from) {
    for (u32 chunk = 0u; chunk < 0x30u; chunk += 0x10u) {
        const u32 w0 = word(rt, from + chunk);
        const u32 w1 = word(rt, from + chunk + 4u);
        const u32 w2 = word(rt, from + chunk + 8u);
        const u32 w3 = word(rt, from + chunk + 0xCu);
        put(rt, to + chunk, w0);
        put(rt, to + chunk + 4u, w1);
        put(rt, to + chunk + 8u, w2);
        put(rt, to + chunk + 0xCu, w3);
    }
    const u32 w0 = word(rt, from + 0x30u);
    const u32 w1 = word(rt, from + 0x34u);
    const u32 w2 = word(rt, from + 0x38u);
    put(rt, to + 0x30u, w0);
    put(rt, to + 0x34u, w1);
    put(rt, to + 0x38u, w2);
}

// The `ll`/`sc` increment of a counted reference (single-threaded here): after the loop v1 = the word's address and
// v0 = 1 (the successful `sc`).
void count_up(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 value = word(rt, address);
    put(rt, address, value + 1u);
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
}

// The `ll`/`sc` decrement: true when the old value was 1 (the count reached zero); a0 = the old value, v1 = the
// address and v0 = 1 as the `addiu` in the loop's branch delay slot leaves them.
bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old == 1u;
}

u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_set(rt, ctx, function, arguments);
}

// One counted-pointer release: strong count down at +4, at zero the virtual slot +8, weak count down at +8, at zero
// the virtual slot +0xC.
void release_shared(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (!count_down(rt, ctx, block + 4u)) return;
    (void)call_virtual(rt, ctx, block, 8u, {block});
    if (!count_down(rt, ctx, block + 8u)) return;
    (void)call_virtual(rt, ctx, block, 0xCu, {block});
}

struct Loaded {
    u32 data;
    u32 holder;
};

// The shared body of both file phases: asks the course context 0x089624EC(*(self) + 0x10) for the loaded container,
// copies the 0x80 bytes at `data_source` into container[0] + 8, keeps the container's second word counted in a fresh
// 0x18-byte holder (vtable 0x08CC2F90), and drops the three temporary counts again. When container[0] is null both
// stack cells are zeroed. `data` is the copy destination (container[0] + 8), `holder` the counted holder.
Loaded make_holder(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 data_source, u32 data_slot,
                   u32 holder_slot) {
    const u32 container = call_set(rt, ctx, 0x089624ECu, {word(rt, self) + 0x10u});
    const u32 first = word(rt, container);
    if (first == 0u) {
        put(rt, frame.at(data_slot), 0u);
        put(rt, frame.at(holder_slot), 0u);
        return Loaded{word(rt, frame.at(data_slot)), word(rt, frame.at(holder_slot))};
    }
    const u32 lock = first + 0x6Cu;
    (void)call_set(rt, ctx, 0x08B34888u, {lock});
    const u32 data = call_set(rt, ctx, 0x08B2CB18u, {first + 8u, data_source, 0x80u});
    (void)call_set(rt, ctx, 0x08B34B24u, {lock});
    const u32 outer = word(rt, container);
    const u32 shared = word(rt, container + 4u);
    if (shared != 0u) count_up(rt, ctx, shared + 4u);
    put(rt, frame.at(data_slot), data);
    if (shared != 0u) {
        count_up(rt, ctx, shared + 4u);
        count_up(rt, ctx, shared + 4u);
    }
    const u32 holder = call_set(rt, ctx, 0x08B62344u, {0x18u});
    put(rt, holder + 4u, 1u);
    put(rt, holder, 0x08CC2F90u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0xCu, data);
    put(rt, holder + 0x10u, outer);
    put(rt, holder + 0x14u, shared);
    if (shared != 0u) count_up(rt, ctx, shared + 4u);
    put(rt, frame.at(holder_slot), holder);
    if (shared != 0u) release_shared(rt, ctx, shared);
    if (word(rt, frame.at(holder_slot)) == 0u) (void)call_set(rt, ctx, 0x08BBD3B4u, {outer, data});
    if (shared != 0u) release_shared(rt, ctx, shared);
    (void)call_set(rt, ctx, 0x08B8E380u, {frame.at(holder_slot), data, data});
    if (shared != 0u) release_shared(rt, ctx, shared);
    return Loaded{word(rt, frame.at(data_slot)), word(rt, frame.at(holder_slot))};
}

// Stores the holder at stack slot 0x38 into object[0] + `field` and the raw data pointer at `field - 4`, through a
// temporary counted copy at `temp_slot`; the temporary is released again and `fixup` runs on the raw pointer.
void install_shared(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 self, u32 field, u32 temp_slot,
                    u32 fixup) {
    const u32 object = word(rt, self);
    const u32 target = object + field;
    const u32 data = word(rt, frame.at(0x34u));
    const u32 holder = word(rt, frame.at(0x38u));
    put(rt, frame.at(temp_slot), holder);
    put(rt, frame.at(temp_slot - 4u), data);
    if (holder != 0u) count_up(rt, ctx, holder + 4u);
    put(rt, object + field - 4u, word(rt, frame.at(temp_slot - 4u)));
    (void)call_set(rt, ctx, 0x08BAEF98u, {target, frame.at(temp_slot)});
    release_shared(rt, ctx, word(rt, frame.at(temp_slot)));
    const u32 object_after = word(rt, self);
    (void)call_set(rt, ctx, fixup, {word(rt, object_after + field - 4u)});
}

// Clears object[0] + `field` (the holder) and its raw pointer in front of it, releasing the old holder.
void clear_shared(Runtime &rt, AllegrexContext &ctx, u32 self, u32 field) {
    const u32 object = word(rt, self);
    const u32 old = word(rt, object + field);
    put(rt, object + field - 4u, 0u);
    put(rt, object + field, 0u);
    if (old != 0u) release_shared(rt, ctx, old);
}

// 0x088FF228: see the file comment.
void func_088FF228(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x300u);
    const u32 lock = self + 0x10u;
    (void)call_set(rt, ctx, 0x08B344E0u, {lock});
    // +0xB must be set and +0xA clear, otherwise the loader does nothing this time.
    if (byte_u(rt, self + 0xBu) == 0u) {
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    if (byte_u(rt, self + 0xAu) != 0u) {
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    put8(rt, self + 0xAu, 1u);
    // The course name, at most four characters (the name of the .cam/.cinf/.rwy files) and at least as many bytes as
    // the name has, terminated after them.
    const u32 length = call_set(rt, ctx, 0x08B35F60u, {name});
    const u32 kept = length < 4u ? length : 4u;
    ctx.gpr[2] = kept;
    (void)call_set(rt, ctx, 0x08B79A88u, {frame.at(0xCu), name, kept});
    put8(rt, frame.at(0xCu) + kept, 0u);
    (void)call_set(rt, ctx, 0x08B37640u, {frame.at(0x3Cu), 0x08CA1228u, frame.at(0xCu)});  // crs/%s.cam
    (void)call_set(rt, ctx, 0x08B37640u, {frame.at(0x7Cu), 0x08CA1234u, frame.at(0xCu)});  // crs/%s.cinf
    (void)call_set(rt, ctx, 0x08B37640u, {frame.at(0xBCu), 0x08CA1240u, frame.at(0xCu)});  // crs/%s.rwy
    (void)call_set(rt, ctx, 0x08B3767Cu, {frame.at(0xFCu), 0x40u, 0x08CA124Cu, name});       // crs/%s
    const u32 same = call_set(rt, ctx, 0x08B35FD8u, {frame.at(0xFCu), word(rt, self) + 0x44u});
    if (same == 0u) {
        // Same course as the one already stored: mark it loaded and stop.
        put8(rt, self + 8u, 1u);
        put8(rt, self + 0xAu, 0u);
        put8(rt, self + 0xCu, 0u);
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    if (byte_u(rt, self + 0xCu) != 0u) (void)call_set(rt, ctx, 0x088FE6BCu, {self});
    put8(rt, self + 9u, 1u);
    put8(rt, self + 8u, 0u);
    (void)call_set(rt, ctx, 0x08B0EC60u, {frame.at(0x1C0u), frame.at(0x3Cu)});
    copy_3c(rt, frame.at(0x180u), frame.at(0x1C0u));
    if (word(rt, frame.at(0x180u)) == 0u) {
        const u32 cam_source = word(rt, frame.at(0x190u));
        const Loaded cam = make_holder(rt, ctx, frame, self, cam_source, 0x34u, 0x38u);
        (void)call_set(rt, ctx, 0x08B10170u, {frame.at(0x200u), frame.at(0x3Cu), cam.data, cam_source, 1u});
        copy_3c(rt, frame.at(0x140u), frame.at(0x200u));
        if (word(rt, frame.at(0x140u)) != 0u) {
            clear_shared(rt, ctx, self, 0x2Cu);
        } else {
            install_shared(rt, ctx, frame, self, 0x2Cu, 0x30u, 0x0890778Cu);
        }
        (void)call_set(rt, ctx, 0x08BAEC80u, {frame.at(0x38u)});
    }
    (void)call_set(rt, ctx, 0x08B0EC60u, {frame.at(0x240u), frame.at(0x7Cu)});
    copy_3c(rt, frame.at(0x140u), frame.at(0x240u));
    if (word(rt, frame.at(0x140u)) == 0u) {
        const u32 cinf_source = word(rt, frame.at(0x150u));
        const Loaded cinf = make_holder(rt, ctx, frame, self, cinf_source, 0x34u, 0x38u);
        (void)call_set(rt, ctx, 0x08B10170u, {frame.at(0x280u), frame.at(0x7Cu), cinf.data, cinf_source, 1u});
        copy_3c(rt, frame.at(0x180u), frame.at(0x280u));
        if (word(rt, frame.at(0x180u)) != 0u) {
            clear_shared(rt, ctx, self, 0x38u);
        } else {
            install_shared(rt, ctx, frame, self, 0x38u, 0x28u, 0x088FDDF8u);
        }
        (void)call_set(rt, ctx, 0x08BAEC80u, {frame.at(0x38u)});
    }
    // The course state block 0x08BD25E4 builds from the two paths.
    const u32 state = call_set(rt, ctx, 0x08B62344u, {0x3Cu});
    (void)call_set(rt, ctx, 0x08B28D34u, {state});
    put(rt, state + 0x2Cu, 0u);
    put8(rt, state + 0x30u, 0u);
    put(rt, state + 0x34u, 0u);
    put(rt, state + 0x38u, 0u);
    put(rt, frame.at(8u), state);
    (void)call_set(rt, ctx, 0x08BD25E4u,
               {frame.at(0x1Cu), word(rt, self), frame.at(0xFCu), frame.at(0xBCu), frame.at(8u)});
    (void)call_set(rt, ctx, 0x08BD0C84u, {word(rt, frame.at(0x1Cu))});
    (void)call_set(rt, ctx, 0x08BAEC80u, {frame.at(0x20u)});
    (void)call_set(rt, ctx, 0x08B3767Cu,
               {frame.at(0x180u), 0x40u, 0x08CA1254u, frame.at(0xCu)});  // crs/%s.layout
    const u32 course = word(rt, self);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    (void)call_set(rt, ctx, 0x08BCF9E4u,
               {course + 0x3Cu, course + 0x10u, frame.at(0x180u), frame.at(8u), 0x10u, frame.at(0x14u)});
    release_shared(rt, ctx, word(rt, frame.at(0x18u)));

    const u32 loaded_state = word(rt, frame.at(8u));
    (void)call_set(rt, ctx, 0x08B34888u, {loaded_state});
    if (word(rt, loaded_state + 0x2Cu) != 0u && byte_u(rt, loaded_state + 0x30u) == 0u) {
        put8(rt, loaded_state + 0x30u, 1u);
        (void)call_set(rt, ctx, 0x08B34B2Cu, {loaded_state});
        put8(rt, loaded_state + 0x30u, 0u);
    }
    (void)call_set(rt, ctx, 0x08B34B24u, {loaded_state});

    // The header fixups only run when the course object has a load target (+0x20) and the loader has started (+0x9).
    const u32 first_object = word(rt, self);
    const u32 header = word(rt, first_object + 0x3Cu);
    if (header != 0u) (void)call_set(rt, ctx, 0x08900058u, {header});
    const u32 object = word(rt, self);
    const auto finish_state = [&] {
        const u32 block = word(rt, frame.at(8u));
        (void)call_set(rt, ctx, 0x08B34888u, {block});
        if (word(rt, block + 0x2Cu) != 0u) {
            put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) - 1u);
            if (word(rt, block + 0x2Cu) == 0u) {
                u32 holder = 0u;
                u32 data = 0u;
                const u32 stored = word(rt, block + 0x34u);
                if (stored != 0u) {
                    holder = word(rt, block + 0x38u);
                    data = stored;
                    put(rt, block + 0x34u, 0u);
                    put(rt, block + 0x38u, 0u);
                }
                if (byte_u(rt, block + 0x30u) != 0u) (void)call_set(rt, ctx, 0x08B34C1Cu, {block});
                (void)call_set(rt, ctx, 0x08B34B24u, {block});
                if (data != 0u) (void)call_virtual(rt, ctx, data, 8u, {data});
                if (holder != 0u) (void)call_virtual(rt, ctx, holder, 0u, {holder, data});
            } else {
                (void)call_set(rt, ctx, 0x08B34B24u, {block});
            }
        } else {
            (void)call_set(rt, ctx, 0x08B34B24u, {block});
            const u32 holder = word(rt, block + 0x38u);
            if (holder != 0u) {
                (void)call_virtual(rt, ctx, holder, 0u, {holder, word(rt, block + 0x34u)});
                put(rt, block + 0x38u, 0u);
                put(rt, block + 0x34u, 0u);
            }
            (void)call_set(rt, ctx, 0x08B28BE0u, {block});
            (void)call_set(rt, ctx, 0x08B64654u, {block});
        }
    };
    if (word(rt, object + 0x20u) == 0u) {
        put8(rt, self + 9u, 1u);
        finish_state();
        put8(rt, self + 0xAu, 0u);
        put8(rt, self + 0xCu, 0u);
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    if (byte_u(rt, self + 9u) == 0u) {
        put8(rt, self + 9u, 1u);
        finish_state();
        put8(rt, self + 0xAu, 0u);
        put8(rt, self + 0xCu, 0u);
        (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
        return;
    }
    (void)call_set(rt, ctx, 0x08B7C830u, {object + 0x44u, frame.at(0xFCu), 0x20u});
    const u32 fix_object = word(rt, self);
    if (word(rt, fix_object + 0x28u) != 0u) {
        const u32 inner = word(rt, fix_object + 0x20u);
        const u32 first_target = inner != 0u ? word(rt, inner + 0x48u) : 0u;
        const u32 first_value = call_set(rt, ctx, 0x08907694u, {word(rt, fix_object + 0x28u), 1u});
        const u32 object_a = word(rt, self);
        const u32 inner_a = word(rt, object_a + 0x20u);
        const u32 table_a = inner_a != 0u ? word(rt, inner_a + 0x48u) : 0u;
        const u32 value_a = call_set(rt, ctx, 0x08BCF6F4u, {first_value, word(rt, table_a + 0x64u)});
        put(rt, first_target + 0x64u, value_a);
        const u32 object_b = word(rt, self);
        const u32 inner_b = word(rt, object_b + 0x20u);
        const u32 second_target = inner_b != 0u ? word(rt, inner_b + 0x48u) : 0u;
        const u32 second_value = call_set(rt, ctx, 0x08907694u, {word(rt, object_b + 0x28u), 4u});
        const u32 object_c = word(rt, self);
        const u32 inner_c = word(rt, object_c + 0x20u);
        const u32 table_c = inner_c != 0u ? word(rt, inner_c + 0x48u) : 0u;
        const u32 value_c = call_set(rt, ctx, 0x08BCF6F4u, {second_value, word(rt, table_c + 0x68u)});
        put(rt, second_target + 0x68u, value_c);
    }
    put8(rt, self + 8u, 1u);
    finish_state();
    put8(rt, self + 0xAu, 0u);
    put8(rt, self + 0xCu, 0u);
    (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
}
} // namespace
} // namespace new_batch_main_325
} // namespace gt::game

#define NEW325(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_325::name, gt::ReturnKind::kind)
// NEW325(0x088FF228u, func_088FF228, Word);  // dropped 2026-12-10: alone it crashes save_replay_tt (guest access at 0x4) and with every function the time trial never leaves the loading screen; back to the recompiled original until it is re-done
