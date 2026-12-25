// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08941784_r2101 {

using namespace gt::game::structured;

// a0, a1, a2 are three float outputs; f12 = c, f13 = a, f14 = d, f15 = b. Zeroes the outputs, then when a, b, c, d are non-zero,
// d > c, b > a, A = a*d - b*c > 0 and N = d*a*a - c*b*b <= 0 writes a2 = H(q), a0 = -(p*p)/q and a1 = -H(q)*H(p*p/q)
// with p = N/(2A), q = a*b*(b-a)/A and H = 0x08B49D7C (f12 in, f0 out).
void func_08941784(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out0 = argument(ctx, 0);
    const u32 out1 = argument(ctx, 1);
    const u32 out2 = argument(ctx, 2);
    const float c = float_argument(ctx, 0);
    const float a = float_argument(ctx, 1);
    const float d = float_argument(ctx, 2);
    const float b = float_argument(ctx, 3);
    put_float(rt, out2, 0.0f);
    put_float(rt, out1, 0.0f);
    if (a == 0.0f) {
        put_float(rt, out0, 0.0f);
        return;
    }
    put_float(rt, out0, 0.0f);
    if (b == 0.0f || c == 0.0f || d == 0.0f) return;
    if (d <= c) return;
    const float determinant = psp_mul(a, d) - psp_mul(b, c);
    if (b <= a) return;
    if (determinant <= 0.0f) return;
    const float numerator = psp_mul(d, psp_mul(a, a)) - psp_mul(c, psp_mul(b, b));
    if (0.0f < numerator) return;
    const float twice = determinant + determinant;
    const float p = numerator / twice;
    const float q = psp_mul(psp_mul(a, b), b - a) / determinant;
    const float p2 = psp_mul(p, p);
    const float h_q = call_float(rt, ctx, 0x08B49D7Cu, {}, {q});
    put_float(rt, out2, h_q);
    const float first_out = (-p2) / q;
    put_float(rt, out0, first_out);
    const float stored_h_q = float_at(rt, out2);  // read back before the call: out0 may be out2
    const float second = call_float(rt, ctx, 0x08B49D7Cu, {}, {-first_out});
    put_float(rt, out1, psp_mul(-stored_h_q, second));
}

// Fills ten floats at 0x08CF2AB0 with i * 0.01f for i = 5, 10, ..., 45 and 1.0f for 50.
void func_08944304(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08CF2AB0u;
    u32 i = 5u;
    do {
        const float as_float = static_cast<float>(static_cast<s32>(i));
        const bool below = static_cast<s32>(i) < 50;
        const float value = below ? as_float * float_of(0x3C23D70Au) : 1.0f;
        put_float(rt, table + (i - 5u) / 5u * 4u, value);
        i += 5u;
    } while (i != 0x37u);
    give(ctx, 0u);  // the sign of the last index
    give_float(ctx, 1.0f);
}

// Clears self through 0x0895E63C, then for a non-zero low byte of `mode` fills self from the 0x08CDE6xx tables while the
// flag 0x08CF35EE is set and, for a valid ordered 9-byte `record`, writes its scaled fields into self and answers 1.
// a0 = self, a1 = record, a2 = mode. Other exits leave 0x08CF0000 (mode 0 or b0 == 0 unflagged), the last table byte
// (b0 == 0 flagged) or 0 (failed order checks) in v0.
void func_0895E6A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0895E63Cu, {self, record, mode});
    if ((mode & 0xFFu) == 0u) {
        give(ctx, 0x08CF0000u);
        return;
    }

    constexpr float kThousandth = 0.001f;
    constexpr float kHundredth = 0.01f;
    constexpr float kNegHundredth = -0.01f;
    const float tiny = float_of(0x38D5FEBFu);
    constexpr float kTenThousand = 10000.0f;
    constexpr float kNegTenThousand = -10000.0f;

    u32 result = 0x08CF0000u;
    if (u8_at(rt, 0x08CF35EEu) != 0u) {
        put_float(rt, self + 0x30u, static_cast<float>(s16_at(rt, 0x08CDE6FEu)) * kThousandth);
        put_float(rt, self + 0x34u, static_cast<float>(s16_at(rt, 0x08CDE6FCu)) * kThousandth);
        put_float(rt, self + 0x38u, static_cast<float>(s16_at(rt, 0x08CDE6FAu)) * kThousandth);
        put_float(rt, self + 0x3Cu, static_cast<float>(s16_at(rt, 0x08CDE6F8u)) * kThousandth);
        put_float(rt, self + 0x40u, static_cast<float>(s16_at(rt, 0x08CDE6F6u)) * kThousandth);
        put_float(rt, self + 0x44u, static_cast<float>(s16_at(rt, 0x08CDE6F4u)) * kThousandth);
        put_float(rt, self + 0x48u, static_cast<float>(s16_at(rt, 0x08CDE6F2u)) * kThousandth);
        put_float(rt, self + 0x4Cu, static_cast<float>(s16_at(rt, 0x08CDE6F0u)) * kThousandth * tiny);
        put_float(rt, self + 0x50u, static_cast<float>(u8_at(rt, 0x08CDE6EFu)) * kNegHundredth);
        put_float(rt, self + 0x54u, static_cast<float>(u8_at(rt, 0x08CDE6EEu)) * kHundredth);
        put_float(rt, self + 0x58u, static_cast<float>(u8_at(rt, 0x08CDE6EDu)) * kHundredth);
        const u32 level = u8_at(rt, 0x08CF35EDu);
        put_float(rt, self + 0x60u, 1.0f);
        put_float(rt, self + 0x5Cu, static_cast<float>(level) * kHundredth);
        result = u8_at(rt, 0x08CDE6ECu);
        put8(rt, self + 0x69u, 1u);
        put_float(rt, self + 0x64u, static_cast<float>(result) * kHundredth);
    }

    const u32 b0 = u8_at(rt, record);
    if (b0 == 0u) {
        give(ctx, result);
        return;
    }
    const u32 b7 = u8_at(rt, record + 7u);
    if (!(b7 < b0)) {
        give(ctx, 0u);
        return;
    }
    const u32 b8 = u8_at(rt, record + 8u);
    const u32 b1 = u8_at(rt, record + 1u);
    if (!(b8 < b1)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 5u) < b7)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 6u) < b8)) {
        give(ctx, 0u);
        return;
    }
    if (!(u8_at(rt, record + 2u) < b1)) {
        give(ctx, 0u);
        return;
    }

    const u32 fixed = u8_at(rt, self + 0x69u);
    put_float(rt, self + 0x18u, static_cast<float>(b0) * kTenThousand);
    put_float(rt, self + 0x1Cu, static_cast<float>(u8_at(rt, record + 1u)) * kHundredth);
    put_float(rt, self + 0x20u, static_cast<float>(signed_of(100u - u8_at(rt, record + 2u))) * kHundredth);
    if (fixed == 0u) {
        put_float(rt, self + 0x00u, static_cast<float>(u8_at(rt, record + 3u)) * kNegTenThousand);
        put_float(rt, self + 0x04u, static_cast<float>(u8_at(rt, record + 4u)) * kHundredth);
    } else {
        put(rt, self + 0x00u, 0u);
        put(rt, self + 0x04u, 0u);
    }
    put_float(rt, self + 0x08u, static_cast<float>(u8_at(rt, record + 5u)) * kTenThousand);
    put_float(rt, self + 0x0Cu, static_cast<float>(u8_at(rt, record + 6u)) * kHundredth);
    put_float(rt, self + 0x10u, static_cast<float>(u8_at(rt, record + 7u)) * kTenThousand);
    put_float(rt, self + 0x14u, static_cast<float>(u8_at(rt, record + 8u)) * kHundredth);
    const u32 table = 0x08CDE508u;
    put_float(rt, self + 0x24u, static_cast<float>(u8_at(rt, table + 0x10Au)) / 100.0f);
    put8(rt, self + 0x68u, 1u);
    put_float(rt, self + 0x28u, static_cast<float>(u8_at(rt, table + 0x10Eu)) / 100.0f);
    put_float(rt, self + 0x2Cu, static_cast<float>(u8_at(rt, table + 0x10Fu)) / -100.0f);
    give(ctx, 1u);
}

// Builds an integer object into the holder `out` (a1) from the catalog found by `key` (a2): a0 is passed on to the
// composer, a3 is the object count and t0 the objects (two names, and with three an optional list of names).
void func_08A1E0BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 objects = argument(ctx, 4);
    GuestFrame frame(ctx, 0x80u);
    put(rt, frame.at(0x40u), context);
    put(rt, frame.at(0x44u), out);
    const u32 lookup = frame.at(0xCu);
    call(rt, ctx, 0x08A1D50Cu, {lookup, key});
    const u32 entry = word(rt, lookup);
    if (entry == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA370u});
    const u32 catalog = call(rt, ctx, 0x08A1CB14u, {entry});
    call(rt, ctx, guest::holder_destroy, {lookup});

    u32 composed;
    if (count < 2) {
        composed = call(rt, ctx, 0x08A1D398u, {catalog, word(rt, frame.at(0x40u)), 0u, 0u});
    } else {
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 object = word(rt, objects + i * 4u);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
            call_virtual(rt, ctx, object, 0xCu, {frame.at(0x10u + i * 4u), object});
        }
        const u32 first_name = word(rt, frame.at(0x10u));
        const u32 second_name = word(rt, frame.at(0x14u));
        put(rt, frame.at(0x1Cu), first_name);
        put(rt, frame.at(0x20u), second_name);
        u32 records = 0u;
        const u32 name_list = word(rt, objects + 8u);
        if (count == 3 && name_list != 0u) {
            const u32 list = frame.at(0x8u);
            const s32 name_count = static_cast<s32>(call_virtual(rt, ctx, name_list, 0x7Cu, {name_list}));
            const u32 bytes = static_cast<u32>(name_count + 1) * 0x14u;
            records = call(rt, ctx, 0x08B6461Cu, {bytes});
            for (s32 i = 0; i < name_count; ++i) {
                const u32 item = word(rt, objects + 8u);
                if (item == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, item, 0x84u, {list, item, static_cast<u32>(i)});
                const u32 name = word(rt, list);
                if (name == 0u) call(rt, ctx, guest::null_object_check, {0x08CAA324u});
                call_virtual(rt, ctx, name, 0xCu, {frame.at(0x18u), name});
                call(rt, ctx, 0x08A5B9ECu, {list});
                call(rt, ctx, 0x08B7C830u, {records + static_cast<u32>(i) * 0x14u, word(rt, frame.at(0x18u)), 0x14u});
                const u32 string = word(rt, frame.at(0x18u));
                if (string - 0xCu != 0x08D74FD0u) {
                    if (signed_of(call(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu})) <= 0) {
                        call(rt, ctx, 0x08B8542Cu, {string - 0xCu, frame.at(0x2u)});
                    }
                }
            }
            put8(rt, records + static_cast<u32>(name_count) * 0x14u, 0u);
        }
        composed = call(rt, ctx, 0x08A1D398u, {catalog, word(rt, frame.at(0x40u)), frame.at(0x1Cu), records});
        call(rt, ctx, 0x08B64654u, {records});
        const u32 second = word(rt, frame.at(0x14u));
        if (second - 0xCu != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0x1u)});
            }
        }
        const u32 first = word(rt, frame.at(0x10u));
        if (first - 0xCu != 0x08D74FD0u) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(0x0u)});
            }
        }
    }
    const u32 result = frame.at(0x4u);
    call(rt, ctx, guest::new_integer_object, {result, composed});
    const u32 holder = word(rt, frame.at(0x44u));
    give(ctx, holder);
    if (holder != result) call(rt, ctx, guest::holder_reset, {holder, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08941784_r2101
} // namespace gt::game

GT_DECOMP(0x08941784u, gt::game::st_08941784_r2101::func_08941784, gt::ReturnKind::Word);
GT_DECOMP(0x08944304u, gt::game::st_08941784_r2101::func_08944304, gt::ReturnKind::Word);
GT_DECOMP(0x0895E6A8u, gt::game::st_08941784_r2101::func_0895E6A8, gt::ReturnKind::Word);
GT_DECOMP(0x08A1E0BCu, gt::game::st_08941784_r2101::func_08A1E0BC, gt::ReturnKind::Word);
