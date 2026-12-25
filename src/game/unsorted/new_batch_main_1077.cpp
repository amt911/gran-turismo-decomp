// Main-session batch 1077 (draft, unverified): func_08C426A0, the script byte-code interpreter. One call executes one opcode
// (jump table D_08CD74A4, 0x49 entries) at *cursor and returns 1 to go on, 0 for the end opcode.
// a0 = script object, a3 = context (+4 = sound/command object with a vtable, +0xC = float data pool, +0x28 = flags),
// t0 = address of the cursor cell, t1 = mode. Operands are little-endian bytes after the opcode.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1077 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_at(Runtime &rt, u32 a) { return byte_at(rt, a) | (byte_at(rt, a + 1u) << 8); }
u32 word_at(Runtime &rt, u32 a) { return half_at(rt, a) | (half_at(rt, a + 2u) << 16); }
u32 sext16(u32 v) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(v))); }
float bits_float(u32 v) { return std::bit_cast<float>(v); }

// A guest call with a0.. and f12.. set like the original sets them; v0 / v1 / f0 stay in the context.
GuestResult cg(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> ints, std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 v : ints) {
        if (reg <= 11u) ctx.gpr[reg++] = v;
    }
    unsigned freg = 12u;
    for (const float v : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = v;
    }
    const GuestResult r = call_guest(rt, ctx, target, ints, floats);
    ctx.gpr[2] = r.v0;
    ctx.gpr[3] = r.v1;
    ctx.fpr[0] = r.f0;
    return r;
}
// lw v1, 0(obj); lw v0, slot(v1); jalr v0.
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> ints, std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 fn = word(rt, table + slot);
    ctx.gpr[3] = table;
    unsigned reg = 4u;
    for (const u32 v : ints) {
        if (reg <= 11u) ctx.gpr[reg++] = v;
    }
    unsigned freg = 12u;
    for (const float v : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = v;
    }
    return call_indirect(rt, ctx, fn, ints, floats);
}

struct SavedRegs {
    AllegrexContext &ctx;
    u32 s[4];
    float f20;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19]}, f20(c.fpr[20]) {}
    ~SavedRegs() {
        for (int i = 0; i < 4; ++i) ctx.gpr[16 + i] = s[i];
        ctx.fpr[20] = f20;
    }
};

// The shared tail of the jump-table opcodes: *cursor = entry; the entry is a signed 16-bit offset from its end.
void take_jump(Runtime &rt, u32 cell, u32 entry) {
    put(rt, cell, entry);
    put(rt, cell, entry + 2u + sext16(half_at(rt, entry)));
}

void func_08C426A0(Runtime &rt, AllegrexContext &ctx) {
    SavedRegs saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 object = ctx.gpr[4];
    const u32 argument1 = ctx.gpr[5];
    const u32 context = ctx.gpr[7];
    const u32 cell = ctx.gpr[8];
    const u32 mode = ctx.gpr[9];
    ctx.gpr[16] = word(rt, cell);
    const u32 pool = word(rt, context + 0xCu);
    const u32 at = word(rt, cell);  // opcode address
    const u32 op = byte_at(rt, at);
    const u32 a = at + 1u;  // first operand
    put(rt, cell, a);
    u32 result = 1u;
    if (op > 0x48u) {
        result = 1u;
    } else {
        switch (op) {
        case 0x00: result = 0u; break;
        case 0x02: {
            const u32 value = half_at(rt, a);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08AFA170u, {object, value, context, 0u});
            break;
        }
        case 0x03: {
            const u32 value = byte_at(rt, a);
            put(rt, cell, at + 2u);
            cg(rt, ctx, 0x08AF8BB4u, {object, value});
            break;
        }
        case 0x04: {
            const u32 value = half_at(rt, a);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08AF8BB4u, {object, value});
            break;
        }
        case 0x3b: {
            const u32 value = byte_at(rt, a);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08AF8BB4u, {object, value});
            break;
        }
        case 0x3c: {
            const u32 value = half_at(rt, a);
            put(rt, cell, at + 5u);
            cg(rt, ctx, 0x08AF8BB4u, {object, value});
            break;
        }
        case 0x3e:
            cg(rt, ctx, 0x08B569A0u, {});
            put(rt, cell, word(rt, cell) + 2u);
            break;
        case 0x2b: {
            const u32 value = word_at(rt, a);
            put(rt, cell, at + 5u);
            cg(rt, ctx, 0x08B53844u, {}, {bits_float(value)});
            break;
        }
        case 0x2c: {
            // a1 is the caller's, untouched by the dispatch.
            if (byte_at(rt, argument1 + 8u) == 0u) {
                rt.memory().store8(argument1 + 8u, 1u);
                cg(rt, ctx, 0x08AF96C0u, {object, 2u, ctx.gpr[6], context});
            }
            break;
        }
        case 0x0b: {
            const u32 count = byte_at(rt, a);
            const u32 table = at + 2u;
            put(rt, cell, table + count * 12u);
            bool taken = (word(rt, context + 0x28u) & 1u) != 0u;
            if (!taken) taken = cg(rt, ctx, 0x08B543B4u, {count, table}).v0 != 0u;
            const u32 p = word(rt, cell);
            if (taken) {
                put(rt, cell, p + 2u);
            } else {
                put(rt, cell, p + 2u + sext16(half_at(rt, p)));
            }
            break;
        }
        case 0x09: put(rt, cell, at + 2u + byte_at(rt, a)); break;
        case 0x0a: put(rt, cell, at + 3u + sext16(half_at(rt, a))); break;
        case 0x05: {
            const u32 selector = sext16(half_at(rt, a));
            const u32 count = byte_at(rt, at + 3u);
            put(rt, cell, at + 3u);
            put(rt, cell, at + 4u);
            ctx.gpr[5] = selector;
            s32 pick;
            if (static_cast<s32>(selector) < 0x2710) {
                const u32 owner = word(rt, context + 4u);
                pick = static_cast<s32>(vcall(rt, ctx, owner, 0x10u, {owner, selector}).v0);
            } else if (selector == 0x2710u) {
                if (word(rt, 0x08D472B0u) == 1u) pick = 1;
                else pick = (mode == 5u) ? 2 : 0;
            } else if (selector == 0x2711u) {
                if (mode == 1u || mode == 4u) pick = 1;
                else pick = (mode == 2u) ? 2 : 0;
            } else if (selector == 0x2712u) {
                if (word(rt, 0x08D47264u + 4u) == 0u) pick = 1;
                else pick = (word(rt, 0x08D47264u) == 1u) ? 2 : 0;
            } else {
                pick = 0;
            }
            ctx.gpr[6] = static_cast<u32>(pick);
            const u32 base = word(rt, cell);
            ctx.gpr[3] = base;
            if (pick < static_cast<s32>(count)) {
                take_jump(rt, cell, base + static_cast<u32>(pick) * 2u);
            } else {
                put(rt, cell, base + count * 2u);
            }
            break;
        }
        case 0x06: {
            const u32 value = byte_at(rt, a);
            put(rt, cell, at + 2u);
            const u32 owner = word(rt, context + 4u);
            vcall(rt, ctx, owner, 0x10u, {owner, value});
            break;
        }
        case 0x07: {
            const u32 value = sext16(half_at(rt, a));
            put(rt, cell, at + 3u);
            const u32 owner = word(rt, context + 4u);
            vcall(rt, ctx, owner, 0x10u, {owner, value});
            break;
        }
        case 0x08: {
            float f12 = 0.0f;
            u32 s0 = at + 1u;
            ctx.gpr[17] = context;
            if (byte_at(rt, 0x08CE0A0Du) != 0u) {
                const u32 owner = word(rt, context + 4u);
                u32 values = 0u;
                bool built = false;
                if (owner != 0u) {
                    values = vcall(rt, ctx, owner, 0x14u, {owner, ctx.gpr[6]}).v0;
                    built = values != 0u;
                }
                if (!built) {
                    values = frame.at(0u);
                    for (u32 i = 0; i < 3u; ++i) put(rt, values + 4u * i, word_at(rt, at + 1u + 4u * i));
                }
                ctx.gpr[8] = values;
                const u32 scale_at = at + 0xDu;
                ctx.gpr[7] = scale_at;
                float f20 = bits_float(word_at(rt, scale_at));
                const u32 table_word = word(rt, 0x08CE0A08u);
                ctx.gpr[5] = table_word;
                const float f0 = cg(rt, ctx, 0x08B5420Cu, {values, table_word}).f0;
                f20 = psp_mul(f20, f0);
                ctx.fpr[20] = f20;
                f12 = psp_mul(f20, 1000.0f);
                s0 = word(rt, cell);
            }
            s0 += 0x10u;
            put(rt, cell, s0);
            const u32 owner = word(rt, context + 4u);
            u32 index;
            if (owner != 0u) {
                index = vcall(rt, ctx, owner, 0x18u, {owner}, {f12}).v0;
                s0 = word(rt, cell);
            } else {
                index = cg(rt, ctx, 0x08AF826Cu, {}, {f12}).v0;
            }
            const u32 count = byte_at(rt, s0);
            if (!(static_cast<s32>(index) < static_cast<s32>(count))) index = count - 1u;
            take_jump(rt, cell, (s0 + 1u) + index * 2u);
            break;
        }
        case 0x0d: {
            const u32 value = byte_at(rt, a);
            put(rt, cell, at + 2u);
            cg(rt, ctx, 0x08B56A00u, {value});
            break;
        }
        case 0x0e: cg(rt, ctx, 0x08B569A0u, {}); break;
        case 0x0f: cg(rt, ctx, 0x08B56940u, {}); break;
        case 0x10:
            cg(rt, ctx, 0x08B568DCu, {a});
            put(rt, cell, word(rt, cell) + 0x40u);
            break;
        case 0x11:
            cg(rt, ctx, 0x08B565F8u, {a});
            put(rt, cell, word(rt, cell) + 0x40u);
            break;
        case 0x12:
        case 0x13:
        case 0x44: {
            const float x = bits_float(word_at(rt, a));
            const float y = bits_float(word_at(rt, at + 5u));
            const float z = bits_float(word_at(rt, at + 9u));
            put(rt, cell, at + 0xDu);
            cg(rt, ctx, op == 0x13u ? 0x08B562E0u : 0x08B56364u, {}, {x, y, z});
            if (op == 0x44u) {
                const u32 p = word(rt, cell);
                const float x2 = bits_float(word_at(rt, p));
                const float y2 = bits_float(word_at(rt, p + 4u));
                const float z2 = bits_float(word_at(rt, p + 8u));
                put(rt, cell, p + 0xCu);
                cg(rt, ctx, 0x08B562E0u, {}, {x2, y2, z2});
            }
            break;
        }
        case 0x14:
        case 0x37: {
            const float f[4] = {bits_float(word_at(rt, a)), bits_float(word_at(rt, at + 5u)), bits_float(word_at(rt, at + 9u)),
                                bits_float(word_at(rt, at + 0xDu))};
            put(rt, cell, at + 0x11u);
            cg(rt, ctx, op == 0x14u ? 0x08B56250u : 0x08B52E00u, {}, {f[0], f[1], f[2], f[3]});
            break;
        }
        case 0x15:
        case 0x16:
        case 0x17: {
            const float x = bits_float(word_at(rt, a));
            put(rt, cell, at + 5u);
            const u32 target = op == 0x15u ? 0x08B56128u : (op == 0x16u ? 0x08B5606Cu : 0x08B55FB0u);
            cg(rt, ctx, target, {}, {x});
            break;
        }
        case 0x38: put(rt, cell, at + 0x11u); break;
        case 0x39: {
            const u32 i0 = half_at(rt, a), i1 = half_at(rt, at + 3u), i2 = half_at(rt, at + 5u), i3 = half_at(rt, at + 7u);
            put(rt, cell, at + 9u);
            cg(rt, ctx, 0x08B52E00u, {},
               {float_at(rt, pool + i0 * 4u), float_at(rt, pool + i1 * 4u), float_at(rt, pool + i2 * 4u), float_at(rt, pool + i3 * 4u)});
            break;
        }
        case 0x25:
        case 0x3a: put(rt, cell, at + 9u); break;
        case 0x48: {
            const float scale = bits_float(0x3B808081u);
            const float x = static_cast<float>(static_cast<s32>(byte_at(rt, a)));
            const float y = static_cast<float>(static_cast<s32>(byte_at(rt, at + 2u)));
            const float z = static_cast<float>(static_cast<s32>(byte_at(rt, at + 3u)));
            put(rt, cell, at + 4u);
            cg(rt, ctx, 0x08AF7E0Cu, {}, {x * scale, y * scale, z * scale});
            break;
        }
        case 0x2d: {
            const u32 index = half_at(rt, a);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08B565F8u, {pool + index * 4u});
            break;
        }
        case 0x2e:
        case 0x2f: {
            const u32 p = pool + half_at(rt, a) * 4u;
            put(rt, cell, at + 3u);
            cg(rt, ctx, op == 0x2eu ? 0x08B56364u : 0x08B562E0u, {}, {float_at(rt, p), float_at(rt, p + 4u), float_at(rt, p + 8u)});
            break;
        }
        case 0x31: {
            const u32 p = pool + half_at(rt, a) * 4u;
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08B56250u, {}, {float_at(rt, p), float_at(rt, p + 4u), float_at(rt, p + 8u), float_at(rt, p + 0xCu)});
            break;
        }
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35: {
            const u32 p = pool + half_at(rt, a) * 4u;
            put(rt, cell, at + 3u);
            const u32 target = op == 0x32u ? 0x08B56128u : (op == 0x33u ? 0x08B5606Cu : (op == 0x34u ? 0x08B55FB0u : 0x08B53844u));
            cg(rt, ctx, target, {}, {float_at(rt, p)});
            break;
        }
        case 0x36: {
            const u32 index = word(rt, pool + half_at(rt, a) * 4u);
            const u32 count = byte_at(rt, at + 3u);
            put(rt, cell, at + 3u);
            const u32 base = at + 4u;
            put(rt, cell, base);
            if (static_cast<s32>(index) < static_cast<s32>(count) && static_cast<s32>(index) >= 0) {
                take_jump(rt, cell, base + index * 2u);
            } else {
                put(rt, cell, base + count * 2u);
            }
            break;
        }
        case 0x41: {
            const u32 packed = byte_at(rt, a);
            const u32 x = byte_at(rt, at + 2u);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08B584D0u, {x + 0x400u, (packed & 0xFu) + 0x200u, (packed >> 4) + 0x200u});
            break;
        }
        case 0x42:
        case 0x43: {
            const u32 x = byte_at(rt, a), y = byte_at(rt, at + 2u), z = byte_at(rt, at + 3u);
            put(rt, cell, at + 5u);
            cg(rt, ctx, op == 0x42u ? 0x08B584F4u : 0x08B583FCu, {x, y, z});
            break;
        }
        case 0x18: cg(rt, ctx, 0x08B58874u, {0x70u}); break;
        case 0x19: cg(rt, ctx, 0x08B54FB8u, {0x70u}); break;
        case 0x1a: {
            const u32 x = byte_at(rt, a);
            put(rt, cell, at + 2u);
            cg(rt, ctx, 0x08B587A8u, {x});
            break;
        }
        case 0x1b: cg(rt, ctx, 0x08B58874u, {0x6Fu}); break;
        case 0x1c: cg(rt, ctx, 0x08B54FB8u, {0x6Fu}); break;
        case 0x1d: {
            const u32 x = byte_at(rt, a);
            const u32 y = byte_at(rt, at + 2u);
            put(rt, cell, at + 3u);
            cg(rt, ctx, 0x08B5877Cu, {x}, {static_cast<float>(static_cast<s32>(y)) / bits_float(0x437F0000u)});
            break;
        }
        case 0x22: {
            const u32 flags = byte_at(rt, a);
            put(rt, cell, at + 2u);
            cg(rt, ctx, 0x08B58AD0u, {flags & 1u, (flags >> 1) & 1u, (flags >> 2) & 1u, (flags >> 3) & 1u});
            break;
        }
        case 0x23: cg(rt, ctx, 0x08B58A74u, {0u}); break;
        case 0x24: cg(rt, ctx, 0x08B58A74u, {1u}); break;
        case 0x26: cg(rt, ctx, 0x08B58874u, {0x6Au}); break;
        case 0x27: cg(rt, ctx, 0x08B54FB8u, {0x6Au}); break;
        case 0x28: cg(rt, ctx, 0x08B587D0u, {2u}); break;
        case 0x29: cg(rt, ctx, 0x08B587D0u, {1u}); break;
        case 0x2a: {
            const u32 r = cg(rt, ctx, 0x08B587ECu, {}).v0 ^ 1u;
            cg(rt, ctx, 0x08B587D0u, {r != 0u ? 1u : 2u});
            break;
        }
        case 0x3d: cg(rt, ctx, 0x08B57074u, {0u}); break;
        case 0x45: {
            const u32 x = byte_at(rt, a);
            put(rt, cell, at + 2u);
            cg(rt, ctx, 0x08AF7CC4u, {x});
            break;
        }
        default: break;
        }
    }
    ctx.gpr[6] = result;
    ctx.gpr[2] = result;
}

} // namespace
} // namespace new_batch_main_1077
} // namespace gt::game

#define NEW1077(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1077::name, gt::ReturnKind::kind)
NEW1077(0x08C426A0u, func_08C426A0, Word);
