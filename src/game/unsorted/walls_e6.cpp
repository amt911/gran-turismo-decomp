// Nine functions behind blocking imports or long call chains. Hand-written from `tools.disasm`, line by line; drafted only,
// not yet verified by any gate. 0x0890E900 starts from the draft of commit b4496cda, fixed against the asm.
//
//   0x0881B40C  loads a record set into the object (block copies of possibly unaligned data) and 30 more entries.
//   0x088223A4  builds eight named widgets and hands them to the parent at sp+0x78.
//   0x0883976C  collects up to 60 id pairs into a string vector.
//   0x088B0C18  a two-state loader over a ref-counted source.
//   0x0890E900  the three-slice drawing routine of a scene object.
//   0x08961EF0  posts a ref-counted job to a queue.
//   0x089645C4  registers the classes of a script module, then its ~75 lazily built type objects.
//   0x08A1D07C  copies a request record into its object and runs it to completion.
//   0x08A63C5C  a state machine that dispatches through a table of its own code addresses.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_e6 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_v0(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, address, arguments).v0;
}
// A guest `jal` with float arguments in f12..f19.
void call_floats(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float argument : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: the virtual call. a0.. are `arguments`.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, target, arguments);
}

// `ll / addiu / sc` on a word: returns the old value.
u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}
// Releases one use of a shared-pointer control block (use count +4, weak count +8, vtable slots +8 dispose, +0xC destroy).
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    ctx.gpr[3] = block + 4u;
    const u32 uses = atomic_add(rt, block + 4u, 0xFFFFFFFFu);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    (void)call_virtual(rt, ctx, block, 8u, {block});
    ctx.gpr[3] = block + 8u;
    const u32 weak = atomic_add(rt, block + 8u, 0xFFFFFFFFu);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    (void)call_virtual(rt, ctx, block, 0xCu, {block});
}

// ---- 0x0881B40C ----
u32 load_any(Runtime &rt, u32 address) {
    if ((address & 3u) == 0u) return word(rt, address);
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
void store_any(Runtime &rt, u32 address, u32 value) {
    if ((address & 3u) == 0u) {
        put(rt, address, value);
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
// The compiler's structure copy: four words read, then four written, per 16 bytes.
void copy_blocks(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset != bytes; offset += 0x10u) {
        u32 group[4];
        for (u32 i = 0u; i < 4u; ++i) group[i] = load_any(rt, source + offset + 4u * i);
        for (u32 i = 0u; i < 4u; ++i) store_any(rt, destination + offset + 4u * i, group[i]);
    }
}

void func_0881B40C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    (void)call_full(rt, ctx, 0x0881A774u);
    (void)call_full(rt, ctx, 0x0881A7ACu, {self, word(rt, source)});
    copy_blocks(rt, self, source, 0x30u);

    const u32 first = source + 0x30u;
    (void)call_full(rt, ctx, 0x08B79A88u, {word(rt, self + 0x30u), first, word(rt, self) * 34u});

    const u32 records = first + word(rt, self) * 34u;
    copy_blocks(rt, self + 0x34u, records, 0x190u);
    copy_blocks(rt, self + 0x1C4u, records + 0x190u, 0x190u);

    u32 cursor = records + 0x320u;
    for (u32 i = 0u; i < 30u; ++i) cursor = call_v0(rt, ctx, 0x088A6DE4u, {self + 0x354u + 8u * i, cursor});
}

// ---- 0x088223A4 ----
struct WidgetSpec {
    u32 name_slot, name_text, temp_slot, temp_text, pointer_slot, handle_slot, size, vtable;
    u32 a3, t0;
};
constexpr u32 kReport = 0x08A5BB7Cu;
constexpr u32 kStringMake = 0x08A69B3Cu;
constexpr u32 kStringFree = 0x08A69D68u;
constexpr u32 kNew = 0x08A5BC20u;
constexpr u32 kHolderMake = 0x08A52AB0u;
constexpr u32 kHolderFree = 0x08A5B9ECu;

void func_088223A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xB0u);

    (void)call_full(rt, ctx, kStringMake, {frame.at(0x38u), 0x08C99750u});
    const u32 root = call_v0(rt, ctx, kNew, {0x5Cu, 4u});
    (void)call_full(rt, ctx, 0x08A54F3Cu, {root, frame.at(0x38u), 0xA8u});
    put(rt, frame.at(0x3Cu), root);
    (void)call_full(rt, ctx, kHolderMake, {frame.at(0x78u), frame.at(0x3Cu)});
    (void)call_full(rt, ctx, kStringFree, {frame.at(0x38u)});

    static constexpr WidgetSpec kWidgets[7] = {
        {0x74u, 0x08C99760u, 0x30u, 0x08C99768u, 0x34u, 0x70u, 0x3Cu, 0x08CB8288u, 0xFFFFFFFFu, 0u},
        {0x6Cu, 0x08C99774u, 0x28u, 0x08C9977Cu, 0x2Cu, 0x68u, 0x38u, 0x08CB7840u, 0xFFFFFFFFu, 0x11u},
        {0x64u, 0x08C99784u, 0x20u, 0x08C9977Cu, 0x24u, 0x60u, 0x38u, 0x08CB7840u, 0xFFFFFFFFu, 0x12u},
        {0x5Cu, 0x08C99790u, 0x18u, 0x08C9977Cu, 0x1Cu, 0x58u, 0x38u, 0x08CB7840u, 0xFFFFFFFFu, 0x13u},
        {0x54u, 0x08C99798u, 0x10u, 0x08C99748u, 0x14u, 0x50u, 0x38u, 0x08CB7F98u, 0xFFFFFFFFu, 0x14u},
        {0x4Cu, 0x08C997A0u, 0x08u, 0x08C997A8u, 0x0Cu, 0x48u, 0x38u, 0x08CB7E20u, 0xFFFFFFFFu, 0x20u},
        {0x44u, 0x08C997B0u, 0x00u, 0x08C99748u, 0x04u, 0x40u, 0x38u, 0x08CB7F98u, 0x10u, 0x28u},
    };
    for (unsigned item = 0u; item < 7u; ++item) {
        const WidgetSpec &spec = kWidgets[item];
        const u32 parent = word(rt, frame.at(0x78u));
        if (parent == 0u) (void)call_full(rt, ctx, kReport, {0x08C9971Cu});
        (void)call_full(rt, ctx, kStringMake, {frame.at(spec.name_slot), spec.name_text});
        const u32 widget = call_v0(rt, ctx, kNew, {spec.size, 4u});
        (void)call_full(rt, ctx, kStringMake, {frame.at(spec.temp_slot), spec.temp_text});
        (void)call_full(rt, ctx, 0x08A52660u, {widget, frame.at(spec.temp_slot)});
        (void)call_full(rt, ctx, kStringFree, {frame.at(spec.temp_slot)});
        put(rt, widget, spec.vtable);
        if (item == 0u) put(rt, widget + 0x38u, 0x10u);
        put(rt, frame.at(spec.pointer_slot), widget);
        (void)call_full(rt, ctx, kHolderMake, {frame.at(spec.handle_slot), frame.at(spec.pointer_slot)});
        (void)call_full(rt, ctx, 0x08A535A4u,
                        {parent, frame.at(spec.name_slot), frame.at(spec.handle_slot), spec.a3, spec.t0});
        (void)call_full(rt, ctx, kHolderFree, {frame.at(spec.handle_slot)});
        (void)call_full(rt, ctx, kStringFree, {frame.at(spec.name_slot)});
    }

    const u32 target = word(rt, self);
    if (target == 0u) (void)call_full(rt, ctx, kReport, {0x08C99738u});
    (void)call_full(rt, ctx, 0x08A7CE50u, {target, frame.at(0x78u)});
    const u32 built = word(rt, frame.at(0x78u));
    put(rt, 0x08CE2B18u, built);
    ctx.gpr[3] = built;
    (void)call_full(rt, ctx, kHolderFree, {frame.at(0x78u)});
}

// ---- 0x0883976C ----
void func_0883976C(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    GuestFrame frame(ctx, 0x220u);
    (void)call_full(rt, ctx, 0x08838FBCu, {frame.at(0x4u)});
    const u32 owner = word(rt, frame.at(0x4u));
    if (owner == 0u) (void)call_full(rt, ctx, kReport, {0x08C9BBF8u});
    const u32 key = call_v0(rt, ctx, 0x08838DC4u, {owner});
    (void)call_full(rt, ctx, kHolderFree, {frame.at(0x4u)});
    (void)call_full(rt, ctx, 0x08A98A70u, {frame.at(0x8u)});

    if (call_v0(rt, ctx, 0x08930F8Cu, {key, frame.at(0x10u)}) != 0u) {
        for (u32 pair = frame.at(0x10u); pair != frame.at(0x1F0u); pair += 8u) {
            const u32 low = word(rt, pair);
            const u32 high = word(rt, pair + 4u);
            if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) continue;
            u32 list = word(rt, frame.at(0x8u));
            if (list == 0u) (void)call_full(rt, ctx, kReport, {0x08C9BC1Cu});
            list += 0x14u;
            ctx.gpr[6] = low;
            ctx.gpr[7] = high;
            (void)call_full(rt, ctx, 0x08A5DEE8u, {frame.at(0x0u)});
            u32 end = word(rt, list + 4u);
            if (end == word(rt, list + 8u)) {
                (void)call_full(rt, ctx, 0x08B8A03Cu, {list, end, frame.at(0x0u)});
            } else {
                if (end != 0u) {
                    (void)call_full(rt, ctx, 0x08A76ABCu, {end, frame.at(0x0u)});
                    end = word(rt, list + 4u);
                }
                put(rt, list + 4u, end + 4u);
            }
            (void)call_full(rt, ctx, kHolderFree, {frame.at(0x0u)});
        }
    }
    const u32 value = word(rt, frame.at(0x8u));
    ctx.gpr[5] = value;
    if (result != frame.at(0x8u)) (void)call_full(rt, ctx, 0x08A5BAD8u, {result, value});
    (void)call_full(rt, ctx, kHolderFree, {frame.at(0x8u)});
}

// ---- 0x088B0C18 ----
// Clears one (word, control block) pair of the current entry, releasing the block it held.
void clear_entry_block(Runtime &rt, AllegrexContext &ctx, u32 self, u32 flag_offset, u32 block_offset) {
    const u32 entry = word(rt, self + 0x48u);
    const u32 block = word(rt, entry + block_offset);
    put(rt, entry + flag_offset, 0u);
    if (block != 0u) {
        release_block(rt, ctx, block);
        put(rt, entry + block_offset, 0u);
    }
}

void func_088B0C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 state_address = self + 0x4u;
    (void)call_full(rt, ctx, 0x08BAF680u, {frame.at(0x10u), self});
    (void)call_virtual(rt, ctx, self, 0xCu, {self, 0u});

    const u32 state = word(rt, self + 0x4u);
    bool run_loop = false;
    bool query = false;
    u32 index = 0u;
    ctx.gpr[2] = 0xDFu;
    if (state == 0u) {
        u32 source = word(rt, self + 0x38u);
        bool loaded = call_virtual(rt, ctx, source, 8u, {source}) != 0u;
        if (loaded) {
            source = word(rt, self + 0x38u);
            const u32 count = call_virtual(rt, ctx, source, 0xCu, {source});
            const u32 last = count - 1u;
            const u32 object = word(rt, self + 0x38u);
            put(rt, self + 0x64u, last);
            loaded = call_virtual(rt, ctx, object, 0x10u, {object, last}) != 0u;
        }
        if (loaded) {
            source = word(rt, self + 0x38u);
            const u32 name = call_virtual(rt, ctx, source, 8u, {source});
            source = word(rt, self + 0x38u);
            const u32 data = call_virtual(rt, ctx, source, 0x10u, {source, word(rt, self + 0x64u)});
            (void)call_full(rt, ctx, 0x088B0638u, {frame.at(0x8u), name, data});

            const u32 handle = word(rt, frame.at(0x8u));
            u32 block = word(rt, frame.at(0xCu));
            put(rt, self + 0x50u, handle);
            if (block != word(rt, self + 0x54u)) {
                if (block != 0u) (void)atomic_add(rt, block + 4u, 1u);
                const u32 previous = word(rt, self + 0x54u);
                if (previous != 0u) release_block(rt, ctx, previous);
                put(rt, self + 0x54u, block);
                block = word(rt, frame.at(0xCu));
            }
            if (block != 0u) release_block(rt, ctx, block);

            if (word(rt, self + 0x50u) != 0u) {
                const u32 object = word(rt, self + 0x38u);
                (void)call_virtual(rt, ctx, object, 0x30u, {object, self + 0x50u});
                const u32 pending = word(rt, self + 0x4Cu);
                put(rt, self + 0x48u, 0u);
                put(rt, self + 0x4Cu, 0u);
                if (pending != 0u) release_block(rt, ctx, pending);
            }
            ctx.gpr[2] = word(rt, self + 0x48u);
            if (word(rt, self + 0x48u) != 0u) {
                source = word(rt, self + 0x38u);
                const u32 first = call_virtual(rt, ctx, source, 8u, {source});
                source = word(rt, self + 0x38u);
                const u32 second = call_virtual(rt, ctx, source, 0x10u, {source, word(rt, self + 0x64u)});
                (void)call_full(rt, ctx, 0x088B0818u, {first, second, self + 0x48u});
                query = true;
            }
        } else {
            query = true;
        }
        if (query) {
            ctx.gpr[2] = word(rt, self + 0x48u);
            if (word(rt, self + 0x48u) != 0u) {
                source = word(rt, self + 0x38u);
                (void)call_virtual(rt, ctx, source, 0x30u, {source, self + 0x48u});
                put(rt, self + 0x64u, 0u);
                index = 0u;
                run_loop = true;
            }
        }
    } else if (state == 0xDFu) {
        const u32 status = call_v0(rt, ctx, 0x088AFBA4u, {self});
        put(rt, self + 0x60u, status);
        (void)call_full(rt, ctx, 0x08AC0618u, {self});
        run_loop = true;
    }

    if (run_loop) {
        // Entry points: from state 0xDF at the status test, from state 0 at the loop condition.
        bool at_status = state == 0xDFu;
        bool submitted = false;
        for (;;) {
            if (at_status) {
                if (word(rt, self + 0x60u) != 2u) break;
                index = word(rt, self + 0x64u) + 1u;
                put(rt, self + 0x64u, index);
            }
            const u32 source = word(rt, self + 0x38u);
            const u32 count = call_virtual(rt, ctx, source, 0xCu, {source});
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;

            clear_entry_block(rt, ctx, self, 0x8u, 0xCu);
            clear_entry_block(rt, ctx, self, 0x10u, 0x14u);

            const u32 object = word(rt, self + 0x38u);
            const u32 label = call_virtual(rt, ctx, object, 0x10u, {object, word(rt, self + 0x64u)});
            (void)call_full(rt, ctx, 0x088B0AA0u, {frame.at(0x4u), label});
            (void)call_full(rt, ctx, 0x08B957D8u, {self + 0x58u, frame.at(0x4u)});
            const u32 text = word(rt, frame.at(0x4u));
            const u32 rep = text - 0xCu;
            if (rep != 0x08D75298u) {
                const s32 left = static_cast<s32>(call_v0(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
                if (left <= 0) (void)call_full(rt, ctx, 0x08B93554u, {rep, frame.at(0x0u)});
            }
            const u32 current = word(rt, self + 0x58u);
            ctx.gpr[2] = current;
            if (word(rt, current - 0xCu) != 0u) {
                put(rt, state_address, 0xDFu);
                (void)call_full(rt, ctx, 0x08AC0764u, {self, 0u, current, 1u, 0u, frame.at(0x10u)});
                submitted = true;
                break;
            }
            at_status = true;
        }
        if (!submitted) {
            const u32 flag = (word(rt, self + 0x60u) ^ 1u) != 0u ? 1u : 0u;
            u32 entry = word(rt, self + 0x48u);
            put(rt, entry + 0x18u, (word(rt, entry + 0x18u) & ~2u) | (flag << 1));
            entry = word(rt, self + 0x48u);
            (void)call_virtual(rt, ctx, entry, 8u, {entry});
            entry = word(rt, self + 0x48u);
            const u32 flags = word(rt, entry + 0x18u) | 1u;
            ctx.gpr[3] = entry;
            ctx.gpr[2] = flags;
            put(rt, entry + 0x18u, flags);
        }
    }

    const u32 held = word(rt, frame.at(0x14u));
    if (held == 0u) {
        ctx.gpr[3] = 4u;
        return;
    }
    release_block(rt, ctx, held);
}

// ---- 0x0890E900 ----
s32 halve(s32 value) {
    return static_cast<s32>(static_cast<u32>(value) + (static_cast<u32>(value) >> 31u)) >> 1;
}
// `(value < 0 ? value + bias : value) >> shift` (addiu / movz / sra).
s32 div_rounded(s32 value, s32 bias, unsigned shift) { return (value < 0 ? value + bias : value) >> shift; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}
float as_float(u32 value) { return static_cast<float>(static_cast<s32>(value)); }

constexpr u32 kViewRecord = 0x08CDD7F4u;
constexpr u32 kSliceTable = 0x08C8A5E4u;
constexpr u32 kSetColourMode = 0x08B58874u;
constexpr u32 kSetScale = 0x08B5A838u;

void func_0890E900(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    GuestFrame frame(ctx, 0x470u);

    const u32 source = call_v0(rt, ctx, 0x08AF2834u, {owner});
    const u32 rows = word(rt, source + 0x18u);
    const u32 count = word(rt, source + 0x1Cu);
    for (u32 slice = 0u; slice < 3u; ++slice) (void)call_full(rt, ctx, 0x08AFB4B4u, {frame.at(0xF0u + 0xD4u * slice)});

    const u32 half_h = static_cast<u32>(halve(static_cast<s32>(rows)));
    const u32 half_v = static_cast<u32>(halve(static_cast<s32>(count)));
    (void)call_full(rt, ctx, 0x08AFAD8Cu, {frame.at(0xF0u), half_h, half_v, 0u, 0u, 0u});
    const u32 quarter_h = static_cast<u32>(div_rounded(static_cast<s32>(rows), 3, 2));
    const u32 quarter_v = static_cast<u32>(div_rounded(static_cast<s32>(count), 3, 2));
    (void)call_full(rt, ctx, 0x08AFAD8Cu, {frame.at(0x1C4u), quarter_h, quarter_v, 0u, 0u, 0u});
    const u32 eighth_h = static_cast<u32>(div_rounded(static_cast<s32>(rows), 7, 3));
    const u32 eighth_v = static_cast<u32>(div_rounded(static_cast<s32>(count), 7, 3));
    (void)call_full(rt, ctx, 0x08AFAD8Cu, {frame.at(0x298u), eighth_h, eighth_v, 0u, 0u, 0u});

    // A slice without its +4 or +8 word is not drawn: the three slices are released without the source.
    const bool empty = word(rt, frame.at(0xF4u)) == 0u || word(rt, frame.at(0xF8u)) == 0u ||
                       word(rt, frame.at(0x1C8u)) == 0u || word(rt, frame.at(0x1CCu)) == 0u ||
                       word(rt, frame.at(0x29Cu)) == 0u || word(rt, frame.at(0x2A0u)) == 0u;
    if (!empty) {
        (void)call_full(rt, ctx, 0x08AFBF3Cu);
        (void)call_full(rt, ctx, kSetColourMode, {0x6Du});
        (void)call_virtual(rt, ctx, source, 0x24u, {frame.at(0x370u), source});

        // The 0x88-byte matrix slot 0x24 filled: eight groups of four words, then its last two words.
        u32 from = frame.at(0x370u);
        u32 to = frame.at(0x68u);
        u32 last_word = 0u;
        do {
            u32 group[4];
            for (u32 i = 0u; i < 4u; ++i) group[i] = word(rt, from + 4u * i);
            for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, group[i]);
            last_word = group[3];
            from += 0x10u;
            to += 0x10u;
        } while (from != frame.at(0x3F0u));
        const u32 tail_second = word(rt, from + 4u);
        const u32 tail_first = word(rt, from);
        put(rt, to + 4u, tail_second);
        put(rt, to, tail_first);
        ctx.gpr[2] = tail_second;
        ctx.gpr[3] = tail_first;
        (void)call_full(rt, ctx, 0x08B52578u,
                        {frame.at(0x68u), last_word, to, frame.at(0x3F0u), frame.at(0x68u)});

        const float rows_float = as_float(rows);
        const float count_float = as_float(count);
        (void)call_full(rt, ctx, kSetColourMode, {2u});
        call_floats(rt, ctx, kSetScale, {1.0f, 1.0f, 1.0f, 1.0f});

        (void)call_virtual(rt, ctx, frame.at(0xF0u), 0x18u, {frame.at(0xF0u)});
        call_floats(rt, ctx, 0x0890E7DCu,
                    {0.0f, 0.0f, as_float(half_h), as_float(half_v), 0.0f, 0.0f, rows_float, count_float});
        put(rt, frame.at(0x410u), frame.at(0xF0u));
        (void)call_virtual(rt, ctx, frame.at(0xF0u), 0x3Cu, {frame.at(0xF0u), 0u, 0u});

        (void)call_virtual(rt, ctx, frame.at(0x1C4u), 0x18u, {frame.at(0x1C4u)});
        call_floats(rt, ctx, 0x0890E7DCu,
                    {0.0f, 0.0f, as_float(quarter_h), as_float(quarter_v), 0.0f, 0.0f, as_float(half_h),
                     as_float(half_v)});
        (void)call_virtual(rt, ctx, frame.at(0x1C4u), 0x3Cu, {frame.at(0x1C4u), 0u, 0u});

        (void)call_virtual(rt, ctx, frame.at(0x298u), 0x18u, {frame.at(0x298u)});
        call_floats(rt, ctx, 0x0890E7DCu,
                    {0.0f, 0.0f, as_float(eighth_h), as_float(eighth_v), 0.0f, 0.0f, as_float(quarter_h),
                     as_float(quarter_v)});

        (void)call_full(rt, ctx, 0x08B56A00u, {1u});
        (void)call_full(rt, ctx, 0x08B567F4u, {frame.at(0x28u)});

        const float matrix = float_at(rt, frame.at(0x3Cu));
        const float depth = float_at(rt, block + 0xCu);
        const float base = float_at(rt, block + 0x8u);
        const float product = psp_mul(psp_mul(depth, matrix), 0.5f);
        const float range = depth / count_float;
        const float ratio = psp_mul(product, base) / (product + base);
        const float squared = psp_mul(ratio, ratio);
        const float remainder = psp_mul(base, squared);
        (void)call_virtual(rt, ctx, source, 0x18u, {source});

        (void)call_full(rt, ctx, kSetColourMode, {0x70u});
        (void)call_full(rt, ctx, kSetColourMode, {0x6Du});
        (void)call_full(rt, ctx, 0x08B58A74u, {0u});

        const u32 view = word(rt, kViewRecord);
        for (u32 slice = 0u; slice < 3u; ++slice) {
            const u32 object = frame.at(0xF0u + 0xD4u * slice);
            for (u32 step = 0u; step != 2u; ++step) {
                const float table = float_at(rt, kSliceTable + 4u * slice);
                const float depth_word = float_at(rt, block + 0x4u);
                const float margin = ratio - float_at(rt, block + 0x8u);
                float value = psp_mul(range, (table + as_float(step)) - 1.0f);
                value = psp_mul(value, depth_word);
                value = psp_mul(value, margin);
                put_float(rt, frame.at(0x4u), remainder / (squared + value));
                put_float(rt, frame.at(0x0u), remainder / (squared - value));
                (void)call_virtual(rt, ctx, object, 0x3Cu, {object, 0u, 0u});
                for (u32 edge = 0u; edge != 2u; ++edge) {
                    const float entry = float_at(rt, frame.at(4u * edge));
                    if (entry < 0.0f) continue;
                    put_float(rt, frame.at(0x10u), -entry);
                    put(rt, frame.at(0x8u), view);
                    put(rt, frame.at(0xCu), word(rt, kViewRecord + 4u));
                    put(rt, frame.at(0x14u), word(rt, kViewRecord + 0xCu));
                    (void)call_full(rt, ctx, 0x08B5A7F0u, {frame.at(0x18u), frame.at(0x8u)});
                    const float second = float_at(rt, frame.at(0x24u));
                    const float first = float_at(rt, frame.at(0x20u));
                    if (first < -second) continue;
                    if (second < first) continue;
                    const s32 quantised = trunc_w_s(psp_mul(psp_mul(first / second, 0.5f) + 0.5f, 65535.0f));
                    (void)call_full(rt, ctx, 0x08B55570u, {static_cast<u32>(quantised)});
                    (void)call_full(rt, ctx, 0x08B587A8u, {edge != 0u ? 4u : 6u});
                    if (slice != 0u) {
                        (void)call_full(rt, ctx, 0x08B54FB8u, {0x8002u});
                        call_floats(rt, ctx, kSetScale, {1.0f, 1.0f, 1.0f, 1.0f});
                    } else {
                        (void)call_full(rt, ctx, kSetColourMode, {0x8002u});
                        (void)call_full(rt, ctx, 0x08B58444u, {0x302u, 0x303u});
                        call_floats(rt, ctx, kSetScale, {1.0f, 1.0f, 1.0f, 0.5f});
                    }
                    const u32 drawn = word(rt, frame.at(0x410u));
                    call_floats(rt, ctx, 0x0890E7DCu,
                                {0.0f, 0.0f, rows_float, count_float, 0.0f, 0.0f, as_float(word(rt, drawn + 4u)),
                                 as_float(word(rt, drawn + 8u))});
                }
            }
            put(rt, frame.at(0x410u), word(rt, frame.at(0x410u)) + 0xD4u);
        }
        (void)call_full(rt, ctx, 0x08B587A8u, {5u});
        (void)call_full(rt, ctx, 0x08B58A74u, {1u});
        (void)call_full(rt, ctx, 0x08B54FB8u, {0x70u});
        (void)call_full(rt, ctx, 0x08B56A00u, {0u});
        (void)call_full(rt, ctx, kSetColourMode, {0x6Du});
        (void)call_full(rt, ctx, 0x08AF2864u, {owner});
    }

    for (u32 slice = 0u; slice < 3u; ++slice) {
        const u32 object = frame.at(0x298u - 0xD4u * slice);
        (void)call_virtual(rt, ctx, object, 0u, {object});
    }
}

// ---- 0x08961EF0 ----
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kNewObject = 0x08B62344u;

void locked_increment(Runtime &rt, AllegrexContext &ctx, u32 queue) {
    (void)call_full(rt, ctx, kLock, {queue});
    put(rt, queue + 0x2Cu, word(rt, queue + 0x2Cu) + 1u);
    (void)call_full(rt, ctx, kUnlock, {queue});
}

// Drops one use of the queue: the last one tears it down, otherwise the pending object is notified once the count is 0.
void drop_use(Runtime &rt, AllegrexContext &ctx, u32 queue) {
    (void)call_full(rt, ctx, kLock, {queue});
    if (word(rt, queue + 0x2Cu) == 0u) {
        (void)call_full(rt, ctx, kUnlock, {queue});
        const u32 listener = word(rt, queue + 0x38u);
        if (listener != 0u) {
            (void)call_virtual(rt, ctx, listener, 0u, {listener, word(rt, queue + 0x34u)});
            put(rt, queue + 0x38u, 0u);
            put(rt, queue + 0x34u, 0u);
        }
        (void)call_full(rt, ctx, 0x08B28BE0u, {queue});
        (void)call_full(rt, ctx, 0x08B64654u, {queue});
        return;
    }
    put(rt, queue + 0x2Cu, word(rt, queue + 0x2Cu) - 1u);
    u32 listener = 0u;
    u32 message = 0u;
    if (word(rt, queue + 0x2Cu) == 0u) {
        const u32 pending = word(rt, queue + 0x34u);
        if (pending != 0u) {
            listener = word(rt, queue + 0x38u);
            message = pending;
            put(rt, queue + 0x34u, 0u);
            put(rt, queue + 0x38u, 0u);
        }
        if (rt.memory().load8(queue + 0x30u) != 0u) (void)call_full(rt, ctx, 0x08B34C1Cu, {queue});
    }
    (void)call_full(rt, ctx, kUnlock, {queue});
    if (message != 0u) (void)call_virtual(rt, ctx, message, 8u, {message});
    if (listener != 0u) (void)call_virtual(rt, ctx, listener, 0u, {listener, message});
}

void func_08961EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 handles = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 queue_pointer = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    const u32 t2 = ctx.gpr[10];
    const u32 t3 = ctx.gpr[11];
    const u32 stack_argument = word(rt, ctx.gpr[29]);
    GuestFrame frame(ctx, 0x50u);
    const u32 shared = word(rt, stack_argument + 4u);
    const u32 first = word(rt, stack_argument);
    put(rt, frame.at(0x10u), third);
    put(rt, frame.at(0x14u), queue_pointer);
    if (shared != 0u) (void)atomic_add(rt, shared + 4u, 1u);

    const u32 job = call_v0(rt, ctx, kNewObject, {0x88u});
    (void)call_full(rt, ctx, 0x08AC0640u, {job});
    put(rt, job + 0x30u, 0x08BE2F7Cu);
    put(rt, job, 0x08CC6868u);
    put(rt, job + 0x38u, first);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(rt, job + offset, 0u);
    put(rt, job + 0x34u, 0u);
    put(rt, job + 0x3Cu, shared);
    if (shared != 0u) (void)atomic_add(rt, shared + 4u, 1u);

    put(rt, job + 0x40u, word(rt, handles));
    u32 block = word(rt, handles + 4u);
    put(rt, job + 0x44u, block);
    if (block != 0u) (void)atomic_add(rt, block + 4u, 1u);
    put(rt, job + 0x40u + 8u, word(rt, handles + 8u));
    block = word(rt, handles + 0xCu);
    put(rt, job + 0x40u + 0xCu, block);
    if (block != 0u) (void)atomic_add(rt, block + 4u, 1u);

    (void)call_full(rt, ctx, 0x08B93CD8u, {job + 0x50u, name, frame.at(0x0u)});
    const u32 kept = word(rt, frame.at(0x10u));
    put(rt, job + 0x58u, t0);
    put(rt, job + 0x54u, kept);
    put(rt, job + 0x5Cu, t1);
    put(rt, job + 0x60u, t2);
    put(rt, job + 0x64u, t3);
    for (u32 offset = 0x70u; offset <= 0x84u; offset += 4u) put(rt, job + offset, 0u);

    const u32 queue = word(rt, word(rt, frame.at(0x14u)));
    (void)call_full(rt, ctx, kLock, {queue});
    put(rt, queue + 0x2Cu, word(rt, queue + 0x2Cu) + 1u);
    (void)call_full(rt, ctx, kUnlock, {queue});
    put(rt, frame.at(0x4u), job);
    locked_increment(rt, ctx, queue);
    locked_increment(rt, ctx, queue);

    const u32 holder = call_v0(rt, ctx, kNewObject, {0x14u});
    put(rt, holder + 4u, 1u);
    put(rt, holder + 8u, 1u);
    put(rt, holder, 0x08CC68A8u);
    put(rt, holder + 0xCu, job);
    put(rt, holder + 0x10u, queue);
    (void)call_full(rt, ctx, kLock, {queue});
    put(rt, queue + 0x2Cu, word(rt, queue + 0x2Cu) + 1u);
    (void)call_full(rt, ctx, kUnlock, {queue});
    put(rt, frame.at(0x8u), holder);
    drop_use(rt, ctx, queue);
    if (word(rt, frame.at(0x8u)) == 0u) (void)call_virtual(rt, ctx, job, 4u, {job});

    drop_use(rt, ctx, queue);

    (void)call_full(rt, ctx, 0x08BE079Cu, {frame.at(0x8u), job + 0x20u, job});
    (void)call_full(rt, ctx, 0x08BE2F7Cu, {word(rt, frame.at(0x4u))});
    const u32 reference = word(rt, frame.at(0x8u));
    if (reference != 0u) release_block(rt, ctx, reference);

    drop_use(rt, ctx, queue);

    if (shared == 0u) {
        ctx.gpr[3] = 4u;
        return;
    }
    release_block(rt, ctx, shared);
}

// ---- 0x089645C4 ----
constexpr u32 kNoObject = 0x08CA2350u;
constexpr u32 kTypeTable = 0x08CF3908u;
constexpr u32 kGuardFlag = 0x08CF3900u;

// `lw s0, 0(handle)` and the report when it is null.
u32 checked_object(Runtime &rt, AllegrexContext &ctx, u32 handle) {
    const u32 object = word(rt, handle);
    if (object == 0u) (void)call_full(rt, ctx, kReport, {kNoObject});
    return object;
}

void func_089645C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    u32 object = checked_object(rt, ctx, handle);
    (void)call_full(rt, ctx, 0x08B86FB0u, {object, 0x08CA2358u, 0x0896428Cu});
    object = checked_object(rt, ctx, handle);
    (void)call_full(rt, ctx, 0x08B86FB0u, {object, 0x08CA2368u, 0x08964294u});

    static constexpr u32 kFirstMethods[3][2] = {
        {0x08CA2378u, 0x0896429Cu}, {0x08CA2380u, 0x0896432Cu}, {0x08CA238Cu, 0x089643BCu}};
    for (const auto &method : kFirstMethods) {
        object = checked_object(rt, ctx, handle);
        (void)call_full(rt, ctx, 0x08BE6098u, {object, method[0], method[1], method[1]});
    }
    object = checked_object(rt, ctx, handle);
    (void)call_full(rt, ctx, 0x08BE6154u, {object, 0x08CA239Cu, 0u, 0x08964B48u});
    object = checked_object(rt, ctx, handle);
    (void)call_full(rt, ctx, 0x08BE6154u, {object, 0x08CA23ACu, 0u, 0x08964B48u});
    static constexpr u32 kLastMethods[3][2] = {
        {0x08CA23BCu, 0x0896444Cu}, {0x08CA23CCu, 0x089644E4u}, {0x08CA23E0u, 0x0896457Cu}};
    for (const auto &method : kLastMethods) {
        object = checked_object(rt, ctx, handle);
        (void)call_full(rt, ctx, 0x08BE6098u, {object, method[0], method[1], method[1]});
    }

    // The function-local static table of type objects, behind its initialisation guard.
    if (static_cast<std::int8_t>(rt.memory().load8(kGuardFlag)) == 0 &&
        call_v0(rt, ctx, 0x08B6441Cu, {kGuardFlag}) != 0u) {
        static constexpr u32 kGetters[75] = {
            0x08A1170Cu, 0x08A0F03Cu, 0x08A0E844u, 0x08A0CF80u, 0x08A0C918u, 0x08A0C4BCu, 0x08A0C060u, 0x08A0B9B8u,
            0x08A06E14u, 0x08A04BD0u, 0x08A03A78u, 0x08A0355Cu, 0x08A003B4u, 0x089FF128u, 0x089FEDFCu, 0x089FDF80u,
            0x089FD934u, 0x089FC8BCu, 0x089FB8D4u, 0x089F7860u, 0x089F60E4u, 0x089F5A90u, 0x089F543Cu, 0x089F16E8u,
            0x089F0BF0u, 0x089ED9E4u, 0x089ED4C0u, 0x089ECF9Cu, 0x089E4D18u, 0x089DF9E4u, 0x089DA8B0u, 0x089D8374u,
            0x089D5B30u, 0x089D5458u, 0x089D4FF8u, 0x089D4CA0u, 0x089CC898u, 0x089CA6C0u, 0x089C40A0u, 0x089C35F0u,
            0x089C16E8u, 0x089BE7F0u, 0x089BA3DCu, 0x089B9E60u, 0x089B92A4u, 0x089B57E4u, 0x089B4FC4u, 0x089B47F4u,
            0x089B3404u, 0x089A88B8u, 0x089A6920u, 0x089A2B50u, 0x089A24E4u, 0x089A06CCu, 0x0899D000u, 0x0899C210u,
            0x0899B8ACu, 0x08999674u, 0x08995C6Cu, 0x08994488u, 0x089922DCu, 0x08991ACCu, 0x08A11E30u, 0x089915F0u,
            0x0898D810u, 0x08988ED8u, 0x0897E284u, 0x0897D6C0u, 0x0897721Cu, 0x08976CD0u, 0x089767ACu, 0x089742A4u,
            0x08965B18u, 0x08965418u, 0x08A141E8u};
        for (u32 i = 0u; i < 75u; ++i) put(rt, kTypeTable + 4u * i, call_v0(rt, ctx, kGetters[i]));
        (void)call_full(rt, ctx, 0x08B64494u, {kGuardFlag});
    }

    if (word(rt, kTypeTable) != 0u) {
        u32 entry = kTypeTable;
        u32 following;
        do {
            following = entry;
            object = checked_object(rt, ctx, handle);
            (void)call_full(rt, ctx, 0x08A7CC30u, {object, word(rt, entry)});
            entry += 4u;
        } while (word(rt, following + 4u) != 0u);
    }
    object = checked_object(rt, ctx, handle);
    u32 extra = call_v0(rt, ctx, 0x089C4100u);
    (void)call_full(rt, ctx, 0x08A7CC30u, {object, extra});
    object = checked_object(rt, ctx, handle);
    extra = call_v0(rt, ctx, 0x089C40F4u);
    (void)call_full(rt, ctx, 0x08A7CC30u, {object, extra});
    object = checked_object(rt, ctx, handle);
    (void)call_full(rt, ctx, 0x08991490u, {frame.at(0x0u)});
    (void)call_full(rt, ctx, 0x08A7CE50u, {object, frame.at(0x0u)});
    (void)call_full(rt, ctx, kHolderFree, {frame.at(0x0u)});
}

// ---- 0x08A1D07C ----
constexpr u32 kCopyText = 0x08B7C830u;
constexpr u32 kStart = 0x08ACB5B4u;
constexpr u32 kBusy = 0x08ACB1BCu;
constexpr u32 kStatus = 0x08A1CB1Cu;
constexpr u32 kDefaultBytes = 0x08C8E450u;

void func_08A1D07C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 record = ctx.gpr[6];
    const u32 settings = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 inner = self + 0x8u;
    GuestFrame frame(ctx, 0xE0u);

    put(rt, frame.at(0x90u), word(rt, record));
    const u32 second_name = word(rt, record + 4u);
    put(rt, frame.at(0xA0u), kind);
    put(rt, frame.at(0x94u), second_name);
    const u32 third_name = word(rt, record + 8u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x9Cu), word(rt, record + 0x18u));
    const u32 extra = word(rt, record + 0x20u);
    put(rt, frame.at(0x98u), word(rt, record + 0x14u));
    const u32 path = word(rt, record + 0x10u);
    const u32 title = word(rt, record + 0xCu);
    const u32 count = word(rt, record + 0x1Cu);

    (void)call_full(rt, ctx, 0x08A1CDBCu, {inner});

    put(rt, inner + 0x30u, word(rt, frame.at(0xA0u)));
    put(rt, inner + 0x38u, 0u);
    (void)call_full(rt, ctx, kCopyText, {self + 0x44u, word(rt, frame.at(0x90u)), 0xDu});
    (void)call_full(rt, ctx, kCopyText, {self + 0x54u, word(rt, frame.at(0x94u)), 0x14u});
    put(rt, inner + 0x60u, t0);
    (void)call_full(rt, ctx, kCopyText, {self + 0x6Cu, third_name, 0xDu});
    put(rt, inner + 0x74u, count);
    put(rt, inner + 0x7Cu, extra);
    put(rt, inner + 0x78u, extra);
    (void)call_full(rt, ctx, kCopyText, {self + 0x88u, title, 0x80u});
    (void)call_full(rt, ctx, kCopyText, {self + 0x108u, path, 0x80u});
    (void)call_full(rt, ctx, kCopyText, {self + 0x188u, word(rt, frame.at(0x98u)), 0x400u});

    rt.memory().store8(inner + 0x580u, static_cast<std::uint8_t>(word(rt, frame.at(0x9Cu))));
    rt.memory().store8(inner + 0x581u, 6u);
    put(rt, inner + 0x584u, word(rt, settings));
    u32 defaults[4];
    for (u32 i = 0u; i < 4u; ++i) defaults[i] = word(rt, kDefaultBytes + 4u * i);
    put(rt, inner + 0x588u, word(rt, settings + 4u));
    put(rt, inner + 0x58Cu, word(rt, settings + 4u));
    put(rt, inner + 0x594u, word(rt, settings + 0x10u));
    put(rt, inner + 0x598u, word(rt, settings + 0x14u));
    put(rt, inner + 0x59Cu, word(rt, settings + 0x14u));
    put(rt, inner + 0x5A4u, word(rt, settings + 8u));
    put(rt, inner + 0x5A8u, word(rt, settings + 0xCu));
    put(rt, inner + 0x5ACu, word(rt, settings + 0xCu));
    put(rt, inner + 0x5B4u, word(rt, settings + 0x18u));
    put(rt, inner + 0x5B8u, word(rt, settings + 0x1Cu));
    const u32 last = word(rt, settings + 0x1Cu);
    put(rt, inner + 0x5C4u, frame.at(0x0u));
    put(rt, inner + 0x5BCu, last);
    const u32 start_value = word(rt, settings);
    const u32 size_value = word(rt, settings + 4u);
    put(rt, inner + 0x5ECu, 0u);
    put(rt, frame.at(0x0u), start_value);
    put(rt, frame.at(0x8u), size_value);
    put(rt, frame.at(0x4u), size_value);
    for (u32 i = 0u; i < 4u; ++i) store_any(rt, self + 0x5E4u + 4u * i, defaults[i]);

    if (word(rt, frame.at(0xA0u)) != 8u) {
        (void)call_full(rt, ctx, kStart, {self, inner});
        while (call_v0(rt, ctx, kBusy, {self}) != 0u) {}
        (void)call_full(rt, ctx, kStatus, {self});
        return;
    }
    for (u32 offset = 0x14u; offset <= 0x24u; offset += 4u) put(rt, frame.at(offset), 0u);
    (void)call_full(rt, ctx, 0x08B36018u, {frame.at(0x44u), 0u, 0x40u});
    put(rt, inner + 0x30u, word(rt, frame.at(0xA0u)));
    put(rt, inner + 0x5D0u, frame.at(0x14u));
    put(rt, inner + 0x5D4u, frame.at(0x44u));
    for (u32 offset = 0x28u; offset <= 0x40u; offset += 4u) put(rt, frame.at(offset), 0u);
    (void)call_full(rt, ctx, kCopyText, {frame.at(0x44u), word(rt, frame.at(0x90u)), 0xDu});
    (void)call_full(rt, ctx, kCopyText, {frame.at(0x54u), word(rt, frame.at(0x94u)), 0x14u});
    put(rt, inner + 0x5D8u, frame.at(0x28u));
    (void)call_full(rt, ctx, kStart, {self, inner});
    while (call_v0(rt, ctx, kBusy, {self}) != 0u) {}
    u32 result;
    if (call_v0(rt, ctx, kStatus, {self}) == 3u) {
        ctx.gpr[3] = 3u;
        result = word(rt, frame.at(0x38u));
    } else {
        const u32 done = word(rt, frame.at(0x6Cu));
        const u32 skipped = word(rt, frame.at(0x1Cu));
        ctx.gpr[3] = done;
        result = word(rt, frame.at(0x2Cu)) - done - skipped;
    }
    put(rt, self + 0x608u, result);
    ctx.gpr[2] = word(rt, self + 0x608u);
}

// ---- 0x08A63C5C ----
constexpr u32 kStateTable = 0x08CFF278u;
constexpr u32 kEntryCheck = 0x08A63CE8u;
constexpr u32 kEntryPop = 0x08A63D90u;
constexpr u32 kEntryDrain = 0x08A63DE4u;
constexpr u32 kEntryDone = 0x08A63EF4u;
constexpr u32 kSetState = 0x08A615D4u;

enum class Phase { Check, Dispatch, Pop, Drain, Done };

// Entry count of the stack vector (begin at +0, end at +4).
u32 depth(Runtime &rt, u32 stack) {
    return static_cast<u32>(static_cast<s32>(word(rt, stack + 4u) - word(rt, stack)) >> 2);
}
// Runs slots +0xC (leave, given the machine) and +4 (destroy) of the top entry.
void retire_top(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 self) {
    const u32 top = word(rt, word(rt, stack + 4u) - 4u);
    ctx.gpr[5] = self;
    (void)call_virtual(rt, ctx, top, 0xCu, {top, self});
    (void)call_virtual(rt, ctx, top, 4u, {top});
}

void func_08A63C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    const u32 stack = self + 0x24u;
    GuestFrame frame(ctx, 0x30u);

    Phase phase = Phase::Check;
    if (limit < depth(rt, stack)) {
        if (word(rt, kStateTable) == 0u) {
            put(rt, kStateTable + 0xCu, kEntryCheck);
            put(rt, kStateTable, kEntryPop);
            put(rt, kStateTable + 4u, kEntryDrain);
            put(rt, kStateTable + 8u, kEntryDone);
        }
        (void)call_full(rt, ctx, kSetState, {self, 3u});
    } else {
        phase = Phase::Done;
    }

    while (phase != Phase::Done) {
        switch (phase) {
        case Phase::Check: {
            const u32 guard = word(rt, self + 0x54u);
            if (guard != 0u && call_virtual(rt, ctx, guard, 0x18u, {guard}) != 0u) {
                (void)call_full(rt, ctx, kSetState, {self, 2u});
                phase = Phase::Done;
                break;
            }
            const u32 cursor = word(rt, self + 0x38u);
            const u32 item = word(rt, cursor);
            const u32 tag = word(rt, item + 4u) >> 8;
            if (tag != 0u) put(rt, self + 0x18u, tag);
            if (rt.memory().load8(0x08CFF20Cu) != 0u && rt.memory().load8(self + 0x58u) == 0u) {
                rt.memory().store8(self + 0x58u, 1u);
            }
            put(rt, self + 0x38u, cursor + 4u);
            ctx.gpr[6] = item;
            (void)call_virtual(rt, ctx, item, 0x14u, {item, self});
            phase = Phase::Dispatch;
            break;
        }
        case Phase::Dispatch: {
            const u32 state = word(rt, self + 0x50u);
            const u32 target = word(rt, kStateTable + (state << 2));
            ctx.gpr[2] = kStateTable + (state << 2);
            ctx.gpr[3] = target;
            ctx.gpr[4] = kStateTable;
            if (target == kEntryCheck) {
                phase = Phase::Check;
            } else if (target == kEntryPop) {
                phase = Phase::Pop;
            } else if (target == kEntryDrain) {
                phase = Phase::Drain;
            } else if (target == kEntryDone) {
                phase = Phase::Done;
            } else {
                rt.unsupported(0x08A63D88u, 0x00600008u, "jr outside the state table");
                return;
            }
            break;
        }
        case Phase::Pop: {
            retire_top(rt, ctx, stack, self);
            const u32 end = word(rt, stack + 4u) - 4u;
            const u32 size = static_cast<u32>(static_cast<s32>(end - word(rt, stack)) >> 2);
            put(rt, stack + 4u, end);
            if (limit < size) {
                (void)call_full(rt, ctx, kSetState, {self, 3u});
                phase = Phase::Check;
            } else {
                phase = Phase::Done;
            }
            break;
        }
        case Phase::Drain: {
            // Slot +8 of the top entry: while it answers non-zero the entry is popped, else it suspends into a child.
            bool finished = false;
            bool suspended = false;
            while (!finished && !suspended) {
                const u32 guard = word(rt, word(rt, self + 0x28u) - 4u);
                if (call_virtual(rt, ctx, guard, 8u, {guard}) == 0u) {
                    suspended = true;
                } else {
                    retire_top(rt, ctx, stack, self);
                    const u32 end = word(rt, stack + 4u) - 4u;
                    const u32 size = static_cast<u32>(static_cast<s32>(end - word(rt, stack)) >> 2);
                    put(rt, stack + 4u, end);
                    finished = limit >= size;
                }
            }
            if (finished) {
                phase = Phase::Done;
                break;
            }
            const u32 child = self + 0x4Cu;
            retire_top(rt, ctx, stack, self);
            put(rt, stack + 4u, word(rt, stack + 4u) - 4u);
            (void)call_full(rt, ctx, 0x08A61584u, {self, child});
            (void)call_full(rt, ctx, 0x08A76AA0u, {frame.at(0x0u)});
            if (child != frame.at(0x0u)) (void)call_full(rt, ctx, 0x08A5BAD8u, {child, word(rt, frame.at(0x0u))});
            (void)call_full(rt, ctx, kHolderFree, {frame.at(0x0u)});
            if (limit < depth(rt, stack)) {
                (void)call_full(rt, ctx, kSetState, {self, 3u});
                phase = Phase::Check;
            } else {
                phase = Phase::Done;
            }
            break;
        }
        case Phase::Done:
            break;
        }
    }
    ctx.gpr[2] = word(rt, self + 0x50u);
}

}  // namespace
}  // namespace walls_e6
}  // namespace gt::game

GT_DECOMP(0x0881B40Cu, gt::game::walls_e6::func_0881B40C, gt::ReturnKind::Word);
GT_DECOMP(0x088223A4u, gt::game::walls_e6::func_088223A4, gt::ReturnKind::Word);
GT_DECOMP(0x0883976Cu, gt::game::walls_e6::func_0883976C, gt::ReturnKind::Word);
GT_DECOMP(0x088B0C18u, gt::game::walls_e6::func_088B0C18, gt::ReturnKind::Word);
GT_DECOMP(0x0890E900u, gt::game::walls_e6::func_0890E900, gt::ReturnKind::Word);
GT_DECOMP(0x08961EF0u, gt::game::walls_e6::func_08961EF0, gt::ReturnKind::Word);
GT_DECOMP(0x089645C4u, gt::game::walls_e6::func_089645C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1D07Cu, gt::game::walls_e6::func_08A1D07C, gt::ReturnKind::Word);
GT_DECOMP(0x08A63C5Cu, gt::game::walls_e6::func_08A63C5C, gt::ReturnKind::Word);
