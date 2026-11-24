// New batch (main session 986). Structured C from tools.disasm, drafted only: the differential gate is the proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_986 {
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
// Same, for callees with float arguments (or a v1/f0 the caller reads back).
GuestResult callx(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x08850958: for each of the 11 objects a list points at, takes vtable slot 0x3C into a halfword table, builds two
// 11-element arrays from it (0x08949730), then copy-assigns the result into *(a0)'s member at +0x14 and destroys the
// temporaries.

// 0x08882B20: looks a name (a2) up through a1's container (+0xC -> +0x4C), scans the found entry's list (+0x9C, count
// +0x98) for the first match (08B35FD8), then builds a 0x60-byte object with the matched entry's 3-float records
// copied into a vector, and wraps it in a 0x10-byte holder stored at a0+4. Any failure leaves a0's pair zeroed.
void func_08882B20(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 out = ctx.gpr[4];
    const u32 owner = ctx.gpr[5];
    const u32 name = ctx.gpr[6];
    const auto zero = [&]() -> u32 {
        put(rt, out, 0u);
        put(rt, out + 0x4u, 0u);
        return out;
    };
    if (name == 0u || signed_byte(rt, name) == 0) {
        ctx.gpr[2] = zero();
        return;
    }
    const u32 container = word(rt, owner + 0xCu);
    if (word(rt, container + 0x4Cu) == 0u) {
        ctx.gpr[2] = zero();
        return;
    }
    const u32 lookup = call(rt, ctx, 0x0889DD64u, {word(rt, container + 0x4Cu)});
    if (lookup == 0u) {
        ctx.gpr[2] = zero();
        return;
    }
    const u32 limit = word(rt, lookup + 0x98u);
    if (static_cast<s32>(limit) <= 0) {
        ctx.gpr[2] = zero();
        return;
    }
    u32 list = word(rt, lookup + 0x9Cu);
    u32 index = 0u;
    u32 entry = 0u;
    for (;;) {
        entry = word(rt, list);
        index += 1u;
        const u32 matched = call(rt, ctx, 0x08B35FD8u, {word(rt, entry + 0x4u), name});
        list += 4u;
        if (matched == 0u) break;
        if (index == limit) {
            ctx.gpr[2] = zero();
            return;
        }
    }
    const u32 source = word(rt, owner + 0xCu);
    const u32 tmp = frame.at(0x10u);
    callx(rt, ctx, 0x08B4B114u, {source + 0x130u, tmp},
          {float_at(rt, source + 0x140u), float_at(rt, source + 0x144u), float_at(rt, source + 0x148u)});
    const u32 object = call(rt, ctx, 0x08B62344u, {0x60u});
    put(rt, object, 0x08CC1488u);
    const u32 vector = object + 0x50u;
    call(rt, ctx, 0x08B4E734u, {object + 0x10u, tmp});
    put(rt, object + 0x50u, 0u);
    put(rt, vector + 0x4u, 0u);
    put(rt, vector + 0x8u, 0u);
    const u32 count = word(rt, entry + 0x8u);
    const u32 wanted = (count << 1) + count;
    const u32 end = word(rt, vector + 0x4u);
    const u32 begin = word(rt, object + 0x50u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (wanted < size) {
        call(rt, ctx, 0x08BA51C0u, {vector, begin + (wanted << 2), end});
    } else {
        call(rt, ctx, 0x08BA5470u, {vector, end, wanted - size, frame.at(0x0u)});
    }
    const u32 records = word(rt, entry + 0x8u);
    put(rt, out, object);
    if (static_cast<s32>(records) > 0) {
        u32 from = entry;
        u32 offset = 0u;
        u32 i = 0u;
        for (;;) {
            u32 data = word(rt, vector);
            const float first_float = float_at(rt, from + 0xCu);
            i += 1u;
            put_float(rt, data + offset, first_float);
            data = word(rt, vector);
            put_float(rt, offset + data + 0x4u, float_at(rt, from + 0x10u));
            data = word(rt, vector);
            const float third = float_at(rt, from + 0x14u);
            from += 0xCu;
            put_float(rt, offset + data + 0x8u, third);
            if (!(static_cast<s32>(i) < static_cast<s32>(word(rt, entry + 0x8u)))) break;
            offset += 0xCu;
        }
        put(rt, out, object);
    }
    const u32 holder = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, holder + 0x4u, 1u);
    put(rt, holder, 0x08CC14A8u);
    put(rt, holder + 0x8u, 1u);
    put(rt, holder + 0xCu, object);
    put(rt, out + 0x4u, holder);
    call(rt, ctx, 0x08B8E380u, {out + 0x4u, object, object});
    ctx.gpr[2] = out;
}

// 0x088BCE94: a distance falloff in f0: measures the offset of an entry found through self+0x24 (088C50B8 / 088C5324 /
// 088C50C4) against self+8, scales the radius by self+8's 0x6C4 field and the range, takes the falloff 088C4A30(self)
// times the byte at +0x50, and soft-clamps the remainder against self+8's 0x6B4 / 0x538 fields.

// 0x08890554: undoes the load relocation of a module header: the byte-swapped address at +4 is the delta, the field is
// cleared, the three tables (+0xF4 / +0xEC / +0xDC with 0x10, 0x20 and 0x20-byte records) and the header's pointer
// fields get the delta removed. The table counts are signed (`slt`), so a byte-swapped count with bit 31 set runs no
// iterations. Returns 0 when the header was not relocated, 1 otherwise.
inline u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}
inline void unswap_sub(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}
void func_08890554(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = word(rt, ctx.gpr[4]);
    const u32 stored = swapped(word(rt, header + 0x4u));
    if (stored == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 delta = 0u - stored;
    const u32 first = swapped(word(rt, header + 0xF4u));
    put(rt, header + 0x4u, 0u);
    for (s32 i = 0; i < static_cast<s32>(swapped(word(rt, header + 0xF0u))); ++i)
        unswap_sub(rt, first + static_cast<u32>(i) * 0x10u + 0x8u, delta);
    const u32 second = swapped(word(rt, header + 0xECu));
    for (s32 i = 0; i < static_cast<s32>(swapped(word(rt, header + 0xE8u))); ++i)
        unswap_sub(rt, second + static_cast<u32>(i) * 0x20u + 0x8u, delta);
    const u32 records = swapped(word(rt, header + 0xDCu));
    for (s32 i = 0; i < static_cast<s32>(swapped(word(rt, header + 0xD8u))); ++i) {
        const u32 record = records + static_cast<u32>(i) * 0x20u;
        const u32 entries = swapped(word(rt, record + 0x14u));
        for (s32 j = 0; j < static_cast<s32>(swapped(word(rt, record + 0x10u))); ++j) {
            unswap_sub(rt, entries + static_cast<u32>(j) * 0x10u, delta);
            unswap_sub(rt, entries + static_cast<u32>(j) * 0x10u + 0x4u, delta);
        }
        unswap_sub(rt, record + 0x14u, delta);
        unswap_sub(rt, record + 0xCu, delta);
        unswap_sub(rt, record + 0x8u, delta);
        unswap_sub(rt, record + 0x4u, delta);
    }
    unswap_sub(rt, header + 0xF4u, delta);
    unswap_sub(rt, header + 0xECu, delta);
    unswap_sub(rt, header + 0xDCu, delta);
    unswap_sub(rt, header + 0xCCu, delta);
    unswap_sub(rt, header + 0xBCu, delta);
    unswap_sub(rt, header + 0xACu, delta);
    unswap_sub(rt, header + 0xB4u, delta);
    unswap_sub(rt, header + 0xA4u, delta);
    unswap_sub(rt, header + 0xA0u, delta);
    ctx.gpr[2] = 1u;
}

// 0x088E9838: grades the segment a1..a2 of self: 088DA788(self, node) gives the two nodes' +0x14 / +0x18 keys and +0
// floats, 088D0F98 packs them into a code (v0) plus a float (v1), and the segment's size (088D4F64 / 088D4F00 /
// 088D4E84 on self+4 with the code's sign) turns into a 1 + fraction value stored at the end node's +0x50 and handed to
// self+0x148's vtable slot 0x74 as f12. v0 = that call's answer.

// 0x08905594 (a0 = out, a1 = point, a2 / a3 / t0 / t1 = four 12-byte xyz vertices): the segment / triangle test. The two
// edges of the a2..t0 and a3..t1 pairs give two barycentric parameters (out[0] / out[1], the degenerate case divides
// directly) and the point's y is interpolated into out[2]; v0 = 1 when the point is inside. Two early exits (a negative
// cross product at the b edge, a positive one at the c-d edge) leave v0 as it was, the other two answer 0.
void func_08905594(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 point = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    const u32 third = ctx.gpr[8];
    const u32 fourth = ctx.gpr[9];
    GuestFrame frame(ctx, 0x10u);
    const float ax = float_at(rt, first), az = float_at(rt, first + 8u);
    const float bx = float_at(rt, second), bz = float_at(rt, second + 8u);
    const float cx = float_at(rt, third), cz = float_at(rt, third + 8u);
    const float dx = float_at(rt, fourth), dz = float_at(rt, fourth + 8u);
    const float px = float_at(rt, point), pz = float_at(rt, point + 8u);
    const float zero = 0.0f;
    const float e_cx = cx - ax;
    const float e_cz = cz - az;
    const float e_dx = dx - cx;
    const float e_dz = dz - cz;
    if (e_cx == zero && e_cz == zero && e_dx == zero && e_dz == zero) {
        ctx.gpr[2] = 0u;
        return;
    }
    const float p_az = pz - az;
    const float p_ax = px - ax;
    const float cross_ac = psp_mul(e_cx, p_az) - psp_mul(e_cz, p_ax);
    if (zero < cross_ac) {
        ctx.gpr[2] = 0u;
        return;
    }
    const float b_ax = bx - ax;
    const float b_az = bz - az;
    const float cross_ab = psp_mul(p_az, b_ax) - psp_mul(p_ax, b_az);
    if (cross_ab < zero) return;
    const float d_cx = e_dx;
    const float d_cz = e_dz;
    const float cross_cd = psp_mul(pz - cz, d_cx) - psp_mul(px - cx, d_cz);
    if (zero < cross_cd) return;
    const float rel_x = d_cx - b_ax;
    const float rel_z = d_cz - b_az;
    const float edge_ab = psp_mul(p_az, rel_x) - psp_mul(p_ax, rel_z);
    if (e_cx == zero && e_cz == zero) {
        const float denominator = psp_mul(b_az, rel_x) - psp_mul(b_ax, rel_z);
        put_float(rt, out, -cross_ab / edge_ab);
        put_float(rt, out + 4u, edge_ab / denominator);
    } else {
        const float term_a = e_cx * b_az;
        const float term_b = psp_mul(e_cz, b_ax);
        const float term_c = psp_mul(e_cx, rel_z);
        const float term_d = psp_mul(e_cz, rel_x);
        const float sum = term_a - term_b;
        const float difference = term_d - term_c;
        const float twice = psp_mul(cross_ab, 2.0f);
        const float plus = edge_ab + sum;
        const float minus = sum - edge_ab;
        const float scaled = psp_mul(difference, twice);
        const float negated = psp_mul(cross_ab, -2.0f);
        const float root = std::sqrt(psp_mul(plus, plus) + scaled);
        put_float(rt, out + 4u, negated / (plus - root));
        put_float(rt, out, (cross_ac + cross_ac) / (minus - root));
    }
    const float u = float_at(rt, out);
    const float v = float_at(rt, out + 4u);
    const float one = 1.0f;
    const float rest_u = one - u;
    const float rest_v = one - v;
    const float ay = float_at(rt, first + 4u);
    const float by = float_at(rt, second + 4u);
    const float cy = float_at(rt, third + 4u);
    const float dy = float_at(rt, fourth + 4u);
    const float py = float_at(rt, point + 4u);
    ctx.gpr[2] = 1u;
    const float height = psp_mul(psp_mul(rest_u, rest_v), ay) + psp_mul(psp_mul(u, rest_v), by) +
                         psp_mul(psp_mul(rest_u, v), cy) + psp_mul(psp_mul(u, v), dy);
    put_float(rt, out + 8u, py - height);
}

// 0x08B8B7B4 (a0 = 28-byte records, a1 = index, a2 = count, a3 = a string view: begin at +8, end at +0xC, key words at
// +0 / +4): the heap sift-down. While 2 * index + 2 < count it picks the larger of the two children (08B8A72C on their key
// words at +8 / +0xC), moves that child's record (28 bytes: two words inline, the rest through 08B8AD88) up into the
// parent, and descends; a last lone child is moved up when the count ends there. The value's view is then copied out
// into a 08A5BC20 allocation, the record is inserted (08B8B630) and the copy freed (08A5BC54). v0 = that free's answer
// (or the halfword count when the allocation was null).

// 0x088BD6BC (a0 = a pose, a1 = the object with the 0x2C height, a2 = the sound object, a3 = the state with 0x1AC,
// t0 = passed through): a volume/attenuation value in f0. Reads two indexed entries (0894268C of a2's object, mode 0 and
// 2, index = the signed byte at a0+0x12) and the 0x1350 scale, applies the a1+0x2C height (0.5-biased when the object's
// +0x578 byte or the a2 object's +0x13E2 byte asks) and the 0.9 factor, then the a0+0x18 / a0+0x20 pair: the positive
// angle takes sin / cos from 08B498AC and adds the -9.8 / +9.8 term, and the a3+0x1AC term scales the result by
// 1 - it plus 088BB4B8's wave, floored at 0.1.

// 0x08860890 (a0 = the 0x4260-byte session): for each of four 0x50-byte slots at self+0x4120, either asks
// 088F8A14(self+0x5B4, slot) for an id and re-announces it (08860664), or (byte +0x18 clear) indexes the table at
// self+0x3F50 (count at +0x1E, 0x188-byte records) and, for each of the record's two ids at +0x44, asks
// 088DC90C(self+0x5AC, id): mode 3 builds a 0x40-byte temp plus two 0x30-byte records, folds them through 08866510 /
// 088661B8 (the second id's byte +0x20 set to -1 first) and destroys them. Then the slot's pending id at self+0x3E84 is
// flushed through 088D69D0 and the +0x3E8C flag through 088DA550.
void func_08860890(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xD0u);
    const u32 self = ctx.gpr[4];
    if (word(rt, self + 0x3F50u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (u32 slot = 0u; slot != 4u; ++slot) {
        const u32 entry = self + 0x4120u + slot * 0x50u;
        if (rt.memory().load8(entry + 0x18u) != 0u) {
            const u32 found = call(rt, ctx, 0x088F8A14u, {word(rt, self + 0x5B4u), slot});
            if (found != 0xFFFFFFFFu && found != word(rt, entry + 0x24u))
                call(rt, ctx, 0x08860664u, {self, slot});
        } else {
            const u32 table = word(rt, self + 0x3F50u);
            const u32 record = word(rt, table) + static_cast<u32>(signed_half(rt, entry + 0x1Eu)) * 0x188u;
            if (rt.memory().load8(entry + 0x1Au) != 0u) {
                for (u32 which = 0u; which != 2u; ++which) {
                    const u32 id = word(rt, record + 0x44u + which * 4u);
                    if (id == 0xFFFFFFFFu || id == slot) continue;
                    if (call(rt, ctx, 0x088DC90Cu, {word(rt, self + 0x5ACu), id}) != 3u) continue;
                    if (word(rt, entry + 0x24u) == which) call(rt, ctx, 0x08860740u, {self, slot, 0u});
                    call(rt, ctx, 0x0885D9C8u, {record, which});
                    call(rt, ctx, 0x088A79ACu, {frame.at(0x0u), 0u});
                    call(rt, ctx, 0x08897B8Cu, {frame.at(0x40u)});
                    call(rt, ctx, 0x08897B8Cu, {frame.at(0x70u)});
                    call(rt, ctx, 0x08866510u,
                         {word(rt, entry + 0x44u), word(rt, entry + 0x48u), frame.at(0x8u), frame.at(0x0u),
                          frame.at(0x40u)});
                    rt.memory().store8(frame.at(0x8u) + which + 0x20u, 0xFFu);
                    call(rt, ctx, 0x088661B8u,
                         {word(rt, entry + 0x44u), word(rt, entry + 0x48u), frame.at(0x8u), frame.at(0x0u),
                          static_cast<u32>(signed_byte(rt, frame.at(0x12u))), frame.at(0x40u)});
                    call(rt, ctx, 0x088978B4u, {frame.at(0x70u)});
                    call(rt, ctx, 0x088978B4u, {frame.at(0x40u)});
                    call(rt, ctx, 0x088A7548u, {frame.at(0x0u)});
                }
            }
            const u32 pending = static_cast<u32>(signed_half(rt, self + slot * 2u + 0x3E84u));
            if (pending != 0xFFFFFFFFu) {
                call(rt, ctx, 0x088D69D0u, {word(rt, self + 0x5ACu), slot, pending, 1u});
                rt.memory().store16(self + slot * 2u + 0x3E84u, 0xFFFFu);
            }
            if (rt.memory().load8(self + slot + 0x3E8Cu) != 0u) {
                const u32 pick = word(rt, entry + 0x24u);
                call(rt, ctx, 0x088DA550u,
                     {word(rt, self + 0x5ACu), slot, word(rt, record + (pick << 2) + 0x44u), pick});
                rt.memory().store8(self + slot + 0x3E8Cu, 0u);
            }
        }
    }
    ctx.gpr[2] = 4u;
}

// 0x08A13BE0 (a0 = the 0x788-byte object): the re-init loop. Each pass resets the 0x10 sub-object (08B34888 / 08B28C04 /
// 08B34B24), clears the +0x1C0..+0x1C4 words and the +0x60..+0x64 block, stores +0xC = 1, copies the 0x178 sub-object's
// 0x80-byte text (08A19A9C), reconfigures the 0x240 subsystem (08ACCCA0 / 08ACDEF0 / 08ACCCA8, and when 08A1369C(self, 2)
// answers: 08ACCD2C, 08ACE9DC, 08ACCDFC, 08ACCC60 / 08ACEB40 / 08ACCC50), updates the 08ACD174 time with the 0x178 float
// at +0x18, and steps the 0x200 state (08B28C44 / 08ACE760 / 08ACDD14). Exits when the byte at +0x41 turns non-zero.

} // namespace
} // namespace new_batch_main_986
} // namespace gt::game

#define NEW986(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_986::name, gt::ReturnKind::kind)
NEW986(0x08882B20u, func_08882B20, Word);
NEW986(0x08890554u, func_08890554, Word);
NEW986(0x08905594u, func_08905594, Word);
NEW986(0x08860890u, func_08860890, Word);
