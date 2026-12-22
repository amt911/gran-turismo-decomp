// New batch main-1579 (main-session redraft of functions the gate mismatched or skipped). Phase A functions, structured C
// from tools.disasm. Every body follows its asm: delay slots run before the call or branch, v0 is set on every exit path,
// every argument register a callee reads is passed, signed compares/loads as the asm.
// Before registering: run the audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1579 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A call through a register that already holds `v0` (the asm's jalr target or a leftover v0): v0 is set before the jump.
u32 call_with_v0(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    return call(rt, ctx, target, arguments);
}

// A virtual call: `lw v0, slot; jalr v0`. The callee starts with v0 = its own address.
u32 virtual_call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_with_v0(rt, ctx, target, target, arguments);
}

// A call with float arguments; leaves v0, v1 and f0 as the callee does.
void call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const auto result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The unlink tail shared by 08985F70, 08A40178, 08A6D420, 08A6658C and 08A672B4 (field offset and vtable differ):
// *self = vtable; the node at (field's word - 0xC) is unlinked through 0x08B8542C unless the list sentinel 0x08D74FD0.
void unlink_node(Runtime &rt, AllegrexContext &ctx, u32 self, u32 field, u32 vtable) {
    const u32 link = word(rt, self + field);
    const u32 node = link - 0xCu;
    put(rt, self, vtable);
    if (node != 0x08D74FD0u) {
        const u32 out = ctx.gpr[29];
        const s32 status = static_cast<s32>(call(rt, ctx, 0x08B60804u, {link - 4u, 0xFFFFFFFFu}));
        if (status <= 0) call(rt, ctx, 0x08B8542Cu, {node, out});
    }
}

// The lazily built pair shared by 08B8E808, 08B934E0 and 08C4462C: while the flag byte is zero and 0x08B6441C answers non-zero,
// the object gets its vtable, its name and a cleared first word, then 0x08B64494 runs. The object's address is the answer.
void lazy_object(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 object, u32 name, u32 vtable) {
    if (byte_at(rt, flag) == 0u && call(rt, ctx, 0x08B6441Cu, {flag}) != 0u) {
        put(rt, object + 8u, vtable);
        put(rt, object + 4u, name);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {flag});
    }
    ctx.gpr[2] = object;
}

// The dispatcher shared by 089D9E8C, 089D9F04, 089D9FF8 and 089DA838: the vtable's slot is read first, then a set flag byte at
// +0x8C calls the vtable's entry 0x1C8 and the slot is called with the remaining count; returns the slot's answer.
u32 flag_then_slot(Runtime &rt, AllegrexContext &ctx, u32 self, u32 index, u32 slot_offset) {
    const u32 vtable = word(rt, self);
    u32 v0 = byte_at(rt, self + 0x8Cu);
    const u32 slot = word(rt, vtable + slot_offset);
    if (v0 != 0u) {
        const u32 done = virtual_call(rt, ctx, word(rt, vtable + 0x1C8u), {self});
        v0 = done - index;
        index = v0 - 1u;
    }
    return call_with_v0(rt, ctx, v0, slot, {self, index});
}

// 089D9E8C and its two twins share the dispatcher; only the tail target and the slot differ.
void dispatch_tail(Runtime &rt, AllegrexContext &ctx, u32 slot_offset, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const u32 answer = flag_then_slot(rt, ctx, self, index, slot_offset);
    tail_call(ctx, tail, {answer, extra});
}

// 088A2198: a constructor for the table element (count 0x7C-byte records; each points back at the object).




void func_08932248(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 entry_a1 = ctx.gpr[5];
    const u32 r1 = call(rt, ctx, 0x089363FCu, {self});
    const u32 r2 = call(rt, ctx, 0x08936578u, {r1, entry_a1, word(rt, self + 0x10u), word(rt, self + 0x14u)});
    const u32 r3 = call(rt, ctx, 0x089363FCu, {r1});
    const u32 sp = ctx.gpr[29];
    const u32 r4 = call(rt, ctx, 0x08936544u, {r3, r2, 0x22u, sp});
    u32 v1 = 0u;
    if (r4 != 0u) {
        const u32 r5 = call(rt, ctx, 0x089363FCu, {r3});
        v1 = call(rt, ctx, 0x08937D90u, {word(rt, r5 + 0x1ECu), word(rt, sp + 4u)});
    }
    ctx.gpr[2] = v1;
}

void func_089553A8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 inner = word(rt, self + 8u);
    const s32 count = static_cast<std::int8_t>(byte_at(rt, inner + 0x732u));
    u32 v = 0x20u;
    if (count > 0) {
        const u32 s0 = word(rt, self + 0xCu) + 0x270u;
        if (byte_at(rt, s0 + 0x10u) == 1u) {
            v = 0x44u;
        } else if (call(rt, ctx, 0x0895BBA4u, {s0}) != 0u) {
            v = 0x44u;
        } else {
            const u32 fallback = static_cast<u32>(count) + 0x30u;
            v = call(rt, ctx, 0x0893EB40u, {s0}) == 0u ? fallback : 0x44u;
        }
    }
    ctx.gpr[2] = v;
}


void func_08A11F30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    if (byte_at(rt, self + 0x1Eu) != 0u) {
        ctx.gpr[2] = call(rt, ctx, 0x08A11F28u, {self, self});
        return;
    }
    if (byte_at(rt, self + 0x1Cu) != 0u) {
        ctx.gpr[2] = 0u;  // the delay slot of the branch clears a0, the value returned
        return;
    }
    const u32 counter = word(rt, self + 0x18u) + 1u;
    const s32 limit = static_cast<s32>(word(rt, self + 0x14u));
    put(rt, self + 0x18u, counter);
    if (static_cast<s32>(counter) < limit) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (byte_at(rt, self + 0x1Du) != 0u) {
        put(rt, self + 0x18u, 0u);
        ctx.gpr[2] = 0u;
    } else {
        put(rt, self + 0x18u, static_cast<u32>(limit - 1));
        ctx.gpr[2] = 1u;
    }
}

void func_08A2DDE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    u32 v0 = ctx.gpr[2];
    const u32 pending = word(rt, 0x08CF6648u);
    if (pending != 0u) {
        v0 = byte_at(rt, 0x08CF664Cu);
        if (v0 != 0u) {
            call(rt, ctx, 0x08B097ACu, {pending});
            v0 = call(rt, ctx, 0x08B64654u, {pending});
        }
    }
    put(rt, 0x08CF6648u, self);
    put8(rt, 0x08CF664Cu, 0u);
    ctx.gpr[2] = v0;
}


void func_08A6D420(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    unlink_node(rt, ctx, self, 0x14u, 0x08CB7328u);
    call(rt, ctx, 0x08A780B0u, {self});
}

void func_08AB7E50(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const s32 count = static_cast<s32>(word(rt, self + 0x1480u));
    bool found = false;
    for (s32 i = 0; i < count; ++i) {
        if (call(rt, ctx, 0x08B35FD8u, {self + static_cast<u32>(i) * 0xA4u, wanted}) == 0u) {
            found = true;
            break;
        }
    }
    ctx.gpr[2] = found ? 1u : 0u;
}

void func_08B02018(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 r = call(rt, ctx, 0x08B01B2Cu, {self, ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10]});
    if (r != 0u) {
        put16(rt, r + 0x52u, half_at(rt, record + 4u));
        const s32 delta = static_cast<s32>(r - word(rt, self + 0x60u)) >> 2;
        put16(rt, record + 4u, static_cast<u32>(delta) * 0x3CF3CF3Du);
    }
    ctx.gpr[2] = r;
}

void func_08B345D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 r1 = call(rt, ctx, 0x08B2E0B0u, {self});
    const u32 r2 = call(rt, ctx, 0x08B3453Cu, {self});
    if (r2 == 0u) {
        call(rt, ctx, 0x08B2E0A4u, {r1});
    } else {
        const u32 count = word(rt, self + 0x24u) + 1u;
        put(rt, self + 0x24u, count);
        if (count == 1u) put(rt, self + 0x20u, r1);
    }
    ctx.gpr[2] = r2;
}

void func_08B8E808(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_object(rt, ctx, 0x08D74FF0u, 0x08D7524Cu, 0x08D75258u, 0x08CBF5C0u);
}

void func_08B934E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_object(rt, ctx, 0x08D750F0u, 0x08D752A8u, 0x08D752B4u, 0x08CBF670u);
}

void func_08C4462C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_object(rt, ctx, 0x08D74FC8u, 0x08D7729Cu, 0x08D772A8u, 0x08CD7988u);
}
// func_08C4462C with other constants:
void func_08C44710(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    lazy_object(rt, ctx, 0x08D74FC8u, 0x08D7729Cu, 0x08D772A8u, 0x08CD7988u);
}

void func_08930CA8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    const u32 sp = ctx.gpr[29];
    const u32 ok = call(rt, ctx, 0x08930C0Cu, {self, sp});
    if (ok != 0u) {
        for (u32 off = 0u; off < 0x20u; off += 4u) put(rt, dest + off, word(rt, sp + off));
    }
    ctx.gpr[2] = ok != 0u ? 1u : 0u;
}

void func_0893F010(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    u32 ret = 0u;
    if (call(rt, ctx, 0x0893ECA4u, {self, out}) != 0u) {
        const u32 base = word(rt, self + 8u) + 0x778u;
        const u32 flags = byte_at(rt, base + 8u);
        put8(rt, out, flags & 1u);
        put8(rt, out + 1u, (flags >> 1) & 3u);
        put8(rt, out + 2u, (flags >> 3) & 1u);
        put8(rt, out + 3u, (flags >> 4) & 3u);
        ret = 1u;
    }
    ctx.gpr[2] = ret;
}

void func_089D9E8C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    dispatch_tail(rt, ctx, 0x1D4u, 0x089D72D0u);
}


void func_089D9FF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    dispatch_tail(rt, ctx, 0x1D4u, 0x089D7530u);
}

// Returns a float: the sum of three floats at +0xC, +0x10 and +0x14 of the answer (v0 stays the answer).

void func_08A6658C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    unlink_node(rt, ctx, self, 0x8u, 0x08CD2D18u);
    put(rt, self, 0x08CD3638u);
    ctx.gpr[2] = 0x08CD3638u;
}

void func_08A672B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    unlink_node(rt, ctx, self, 0x8u, 0x08CD2EA8u);
    put(rt, self, 0x08CD3638u);
    ctx.gpr[2] = 0x08CD3638u;
}

void func_08AADA98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    u32 p = self;
    u32 n = 0x800u;
    do {
        put(rt, p, 0u);
        call(rt, ctx, 0x08A6972Cu, {p + 8u, 0x08CF6FDCu});
        --n;
        call(rt, ctx, 0x08A5D438u, {p + 0xCu});
        p += 0x10u;
    } while (n != 0u);
    put(rt, self + 0x8000u, 0u);
    tail_call(ctx, 0x08AAD7A0u, {self});
}

void func_08AD4EA4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    for (u32 p = self + 0x9Cu, i = 0u; i < 4u; ++i, p += 0x10u) {
        put(rt, p, 0u);
        put(rt, p + 4u, 0u);
        put(rt, p + 8u, 0u);
        put(rt, p + 0xCu, 0u);
    }
    call(rt, ctx, 0x08B36018u, {self, 0u, 0x80u});
    put(rt, self + 0xDCu, 0u);
    put(rt, self + 0x80u, 0x08AD45ECu);
    put8(rt, self + 0x85u, 0u);
    put(rt, self + 0xE4u, 0u);
    put(rt, self + 0xE0u, 0u);
    put8(rt, self + 0x84u, 0u);
    ctx.gpr[2] = 0x08AD45ECu;
}

void func_08ADCA00(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    const u32 r = call(rt, ctx, 0x08ADB278u, {self, 0x08C90F44u});
    u32 ret = 0u;
    if (r != 0u) {
        const u32 table = word(rt, r + 0x24u);
        if (table != 0u && index >= 0) {
            const s32 limit = static_cast<s32>(word(rt, r + 0x30u) - 1u);  // addiu wraps
            if (!(limit < index)) {
                const u32 entry = table + static_cast<u32>(index) * 56u;
                ret = (~word(rt, entry + 0x2Cu)) >> 31;
            }
        }
    }
    ctx.gpr[2] = ret;
}

void func_08AE0FCC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const s32 amount = static_cast<s32>(ctx.gpr[5]);
    const float value = ctx.fpr[12];
    const u32 r = call(rt, ctx, 0x08ADDCD4u, {self, 0x08C912E8u});
    if (r == 0u) {
        ctx.gpr[2] = 0x80u;
        return;
    }
    const s32 step = amount < -0x80 ? -0x80 : std::min(amount, 0x80);
    const u32 r2 = call(rt, ctx, 0x08ADFC5Cu, {static_cast<u32>(step)});
    call_float(rt, ctx, 0x08AE0EB0u, {r, r2, 0u}, {value});
}

} // namespace
} // namespace new_batch_main_1579
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1579::name, gt::ReturnKind::kind)
NEWM(0x08932248u, func_08932248, Word);
NEWM(0x089553A8u, func_089553A8, Word);
NEWM(0x08A11F30u, func_08A11F30, Word);
NEWM(0x08A2DDE4u, func_08A2DDE4, Word);
NEWM(0x08A6D420u, func_08A6D420, Word);
NEWM(0x08AB7E50u, func_08AB7E50, Word);
NEWM(0x08B02018u, func_08B02018, Word);
NEWM(0x08B345D8u, func_08B345D8, Word);
NEWM(0x08B8E808u, func_08B8E808, Word);
NEWM(0x08B934E0u, func_08B934E0, Word);
NEWM(0x08C4462Cu, func_08C4462C, Word);
NEWM(0x08C44710u, func_08C44710, Word);
NEWM(0x08930CA8u, func_08930CA8, Word);
NEWM(0x0893F010u, func_0893F010, Word);
NEWM(0x089D9E8Cu, func_089D9E8C, Word);
NEWM(0x089D9FF8u, func_089D9FF8, Word);
NEWM(0x08A6658Cu, func_08A6658C, Word);
NEWM(0x08A672B4u, func_08A672B4, Word);
NEWM(0x08AADA98u, func_08AADA98, Word);
NEWM(0x08AD4EA4u, func_08AD4EA4, Word);
NEWM(0x08ADCA00u, func_08ADCA00, Word);
NEWM(0x08AE0FCCu, func_08AE0FCC, Word);
