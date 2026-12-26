// Structured rewrites of functions from 08AC79B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC79B0 {

using namespace gt::game::structured;

// a0 = this, a1 = four floats (w, x, y, z): fills a 4x4 matrix with the four rows from 0x08B4A6A0, adds 1 to the diagonal,
// zeros the upper-right terms and the bottom row's first three, stores it at this + 0x40 and passes it to
// 0x08B4E994(this, this + 0x40, this + 0x80 + this[+0x1C0] * 80). Returns the last call's v0.
void func_08AD17C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {31u, 0x4Cu}});
    put_float(rt, frame.at(0x50u), float_argument(ctx, 8));  // the caller's f20
    const u32 matrix = self + 0x40u;
    const float w = float_at(rt, source);
    const float x = float_at(rt, source + 4u);
    const float y = float_at(rt, source + 8u);
    const float z = float_at(rt, source + 0xCu);
    put_float(rt, frame.at(0x34u), x);
    put_float(rt, frame.at(0x38u), y);
    put_float(rt, frame.at(0x3Cu), z);
    put_float(rt, frame.at(0x00u), w);
    put_float(rt, frame.at(0x04u), x);
    put_float(rt, frame.at(0x08u), y);
    put_float(rt, frame.at(0x0Cu), z);
    put_float(rt, frame.at(0x10u), w);
    put_float(rt, frame.at(0x14u), x);
    put_float(rt, frame.at(0x18u), y);
    put_float(rt, frame.at(0x1Cu), z);
    put_float(rt, frame.at(0x20u), w);
    put_float(rt, frame.at(0x24u), x);
    put_float(rt, frame.at(0x28u), y);
    put_float(rt, frame.at(0x2Cu), z);
    put_float(rt, frame.at(0x30u), w);
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x00u)}, {psp_mul(w, -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x10u)}, {psp_mul(float_at(rt, source + 4u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x20u)}, {psp_mul(float_at(rt, source + 8u), -2.0f)});
    call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x30u)}, {psp_mul(float_at(rt, source + 0xCu), -2.0f)});
    const float m00 = float_at(rt, frame.at(0x00u)) + 1.0f;
    const float m11 = float_at(rt, frame.at(0x14u)) + 1.0f;
    const float m22 = float_at(rt, frame.at(0x28u)) + 1.0f;
    put_float(rt, matrix + 0x00u, m00);
    put_float(rt, matrix + 0x04u, float_at(rt, frame.at(0x04u)));
    put_float(rt, matrix + 0x08u, float_at(rt, frame.at(0x08u)));
    put_float(rt, matrix + 0x0Cu, 0.0f);
    put_float(rt, matrix + 0x10u, float_at(rt, frame.at(0x10u)));
    put_float(rt, matrix + 0x14u, m11);
    put_float(rt, matrix + 0x18u, float_at(rt, frame.at(0x18u)));
    put_float(rt, matrix + 0x1Cu, 0.0f);
    put_float(rt, matrix + 0x20u, float_at(rt, frame.at(0x20u)));
    put_float(rt, matrix + 0x24u, float_at(rt, frame.at(0x24u)));
    put_float(rt, matrix + 0x28u, m22);
    put_float(rt, matrix + 0x2Cu, 0.0f);
    put_float(rt, matrix + 0x30u, float_at(rt, frame.at(0x30u)));
    put_float(rt, matrix + 0x34u, float_at(rt, frame.at(0x34u)));
    put_float(rt, matrix + 0x38u, float_at(rt, frame.at(0x38u)));
    put_float(rt, matrix + 0x3Cu, 1.0f);
    put_float(rt, frame.at(0x00u), m00);
    put_float(rt, frame.at(0x14u), m11);
    put_float(rt, frame.at(0x28u), m22);
    put_float(rt, frame.at(0x3Cu), 1.0f);
    put(rt, frame.at(0x0Cu), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    const u32 index = word(rt, self + 0x1C0u);
    give(ctx, index * 64u);
    call(rt, ctx, 0x08B4E994u, {self, matrix, self + index * 80u + 0x80u});
}

} // namespace st_08AC79B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AC79B0;

// a0 = holder of an object pointer, a1 = buffer, a3 passed through: with a null object returns 0x80001002,
// otherwise tail-calls 0x08ACA378(object, [holder+4], buffer, a3).
GT_FUNCTION(0x08ACA438u, func_08ACA438, Word, (Game &game, u32 holder, u32 a1)) {
    const u32 object = word(game, holder);
    if (object == 0u) {
        return 0x80001002u;
    }
    const u32 extra = word(game, holder + 4u);
      // v0 still holds the object pointer
    return func_08ACA378(game, object, extra, a1);
}

// Takes the global lock at 0x08D69170 (0x08B319A4, else 0x08B327AC), reads the record of self (a0) through
// 0x08ACB910(self, frame), then sets frame+0x30 = 1 and calls 0x08ACBC78(self, frame). Returns 0 when either step fails.
GT_FUNCTION(0x08ACBFF0u, func_08ACBFF0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    if (func_08B319A4(game) == 0u) {
        const u32 locked = func_08B327AC(game, 0x08D69170u, 1u);
        if (locked == 0u) return 0u;
    }
    if (func_08ACB910(game, self, frame.at(0u)) == 0u) {
        return 0u;
    }
    put(game, frame.at(0x30u), 1u);
    return func_08ACBC78(game, self, frame.at(0u));
}

// a0 = self, a1 = 8 name pointers: sizes every named resource, loads them (through a temporary area when memory allows)
// and creates one object per loaded name at self+0x74+4*i. Ends in the unlock tail call 0x08B34B24(self + 4).
GT_FUNCTION(0x08AD0C9Cu, func_08AD0C9C, Word, (Game &game, u32 self, u32 names)) {
    u32 lock;
    {
        Frame frame(game, 0x140u);
        const u32 pointers = frame.at(0x0u);
        const u32 sizes = frame.at(0x20u);
        const u32 vtable = word(game, self);
        put(game, frame.at(0x100u), self + 4u);
        call_pointer(game, word(game, vtable + 0x6Cu), {self, names});
        func_08B34888(game, word(game, frame.at(0x100u)));
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            put(game, pointers + offset, 0u);
            put(game, sizes + offset, 0u);
        }

        u32 total = 0u;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
            const u32 name = word(game, names + offset);
            if (name == 0u) break;
            if (s8_at(game, name) == 0) continue;
            func_08B0EC60(game, frame.at(0x80u), name);
            for (u32 field = 0u; field != 0x3Cu; field += 4u)
                put(game, frame.at(0x40u) + field, word(game, frame.at(0x80u) + field));
            if (word(game, frame.at(0x40u)) != 0u) continue;
            const u32 size = (word(game, frame.at(0x50u)) + 0x7Fu) & ~0x7Fu;
            put(game, sizes + offset, size);
            total = total + size + 0x80u;
        }

        if (total != 0u) {
            const u32 saved = func_08B2E0B0(game);
            const u32 available = func_08B35418(game);
            u32 reserve = 0u;
            if (total < available) {
                const u32 spare = (available - total) >> 1;
                if (spare != 0u) reserve = static_cast<u32>(gt_libc_malloc(game, spare));
            }
            for (u32 offset = 0u; offset != 0x20u; offset += 4u) {
                const u32 name = word(game, names + offset);
                if (name == 0u) break;
                if (s8_at(game, name) == 0) continue;
                const u32 size = word(game, sizes + offset);
                if (size != 0u) {
                    const u32 pointer = func_08B15490(game, size, 1u);
                    put(game, pointers + offset, pointer);
                }
            }
            gt_libc_free(game, reserve);
            func_08B2E0A4(game, saved);
        }

        u32 object = self;
        for (u32 offset = 0u; offset != 0x20u; offset += 4u, object += 4u) {
            const u32 name = word(game, names + offset);
            put(game, object + 0x74u, 0u);
            if (name == 0u) {
                break;
            }
            if (s8_at(game, name) == 0) {
                continue;
            }
            const u32 size = word(game, sizes + offset);
            if (size == 0u) {
                continue;
            }
            func_08B10170(game, frame.at(0xC0u), name, word(game, pointers + offset), size, 1u);
            for (u32 field = 0u; field != 0x3Cu; field += 4u)
                put(game, frame.at(0x40u) + field, word(game, frame.at(0xC0u) + field));
            const u32 created = word(game, frame.at(0x60u));
            put(game, object + 0x74u, created);
            if (func_08AF6CE8(game, created) == 0u) continue;
            func_08AF771C(game, created, 0u);
            func_08AF7B0C(game, created, 0xFFFFFFFFu);
        }
        lock = word(game, frame.at(0x100u));
    }
    return static_cast<u32>(func_08B34B24(game, lock));
}

// Looks up the entry at `index` in the 0x08D405FC table (word at +0x28 entries, base at +0x24, 0x58 bytes each);
// answers the entry when in range and bit 0 of its word +0xC is set, otherwise 0 (logging when `complain` is set).
GT_FUNCTION(0x08AD9E74u, func_08AD9E74, Word, (Game &game, u32 index, u32 complain)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08D405FCu;
    if (signed_of(index) >= 0 && signed_of(word(game, table + 0x28u) - 1u) >= signed_of(index)) {
        const u32 entry = word(game, table + 0x24u) + index * 0x58u;
        if ((word(game, entry + 0xCu) & 0x1u) != 0u) {
            return entry;
        }
    }
    if (complain != 0u && (word(game, 0x08CDFB3Cu) & 0x2u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, complain, index);
    }
    return 0u;
}

} // namespace gt::game

GT_DECOMP(0x08AD17C4u, gt::game::st_08AC79B0::func_08AD17C4, gt::ReturnKind::Word);
