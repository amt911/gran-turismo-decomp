// 0x08867DE8: rebuilds one area's slot table for the session object at a0 (its part at +0x600) from the source
// object at a2. It asks the source and the object at a1 through their virtual slots for the counts, fills the record
// at a0 + *(a0+0x3E78)*7224 + 0x608 (counts, the per-slot tables, then every entry of the two collected tables),
// collects the distances of the entries into the two tables at a0+0x4270 / a0+0x427C, and finally walks the session
// objects from +0x600, building each instance record from that object's virtual accessors. Nothing here has a GT
// name with evidence; the locals name the roles the asm shows.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08867DE8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 load8(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void store8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void store16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// One `jal`/`jalr` with the registers the original sets: a0-a3, t0-t3 from `arguments`; `v0_is_target` for a `jalr $v0`
// (the callee starts with v0 = its own address, as the recompiled baseline has it).
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats, bool v0_is_target, u32 vtable_in_v1 = 0u) {
    if (v0_is_target) ctx.gpr[2] = target;
    if (vtable_in_v1 != 0u) ctx.gpr[3] = vtable_in_v1;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false).v0;
}
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false);
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false).f0;
}
float call_float3(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    return invoke(rt, ctx, target, {}, floats, false).f0;
}
// `lw v1, 0(obj); lw v0, slot(v1); jalr v0` with a0 = obj and the rest as given.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);  // lw v1, 0(obj): v1 keeps the vtable into the callee
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable).v0;
}
GuestResult vcall_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable);
}
float vfloat(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable).f0;
}

// Allegrex `trunc.w.s`: toward zero, NaN and out of range saturate.
u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}
// `div.s` with the PSP's default NaN instead of the host's signed one.
float psp_div(float a, float b) {
    const float r = a / b;
    if (std::isnan(r)) return std::bit_cast<float>(0x7FC00000u);
    return r;
}
// `ins value, source, position, 1`.
u32 bit_insert(u32 value, u32 source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// `ins value, source, position, width`.
u32 field_insert(u32 value, u32 source, unsigned position, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << position;
    return (value & ~mask) | ((source << position) & mask);
}

// The callee-saved registers the prologue stores (s0-s7, fp, ra at 0x80..0xA4, f20-f23 at 0xB0..0xBC), put back when
// the body returns.
class Saved {
public:
    Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) {
            gpr_[i] = ctx.gpr[16u + i];
        }
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (unsigned i = 0; i < 4u; ++i) {
            fpr_[i] = ctx.fpr[20u + i];
        }
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
        for (unsigned i = 0; i < 4u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    u32 ra_;
    float fpr_[4];
};

// 0x08867DE8
void func_08867DE8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xC0u);
    Saved saved(ctx);

    // 0x08867E28: the three arguments are spilled and reloaded from the frame at each use.
    put(rt, frame.at(0x64u), ctx.gpr[4]);
    put(rt, frame.at(0x68u), ctx.gpr[5]);
    put(rt, frame.at(0x6Cu), ctx.gpr[6]);
    auto self_of = [&]() { return word(rt, frame.at(0x64u)); };
    auto object_of = [&]() { return word(rt, frame.at(0x68u)); };
    auto source_of = [&]() { return word(rt, frame.at(0x6Cu)); };

    u32 &s0 = ctx.gpr[16];
    u32 &s1 = ctx.gpr[17];
    u32 &s2 = ctx.gpr[18];
    u32 &s3 = ctx.gpr[19];
    u32 &s4 = ctx.gpr[20];
    u32 &s5 = ctx.gpr[21];
    u32 &s6 = ctx.gpr[22];
    u32 &s7 = ctx.gpr[23];
    u32 &fp = ctx.gpr[30];
    float &f20 = ctx.fpr[20];
    float &f21 = ctx.fpr[21];
    float &f22 = ctx.fpr[22];
    float &f23 = ctx.fpr[23];

    s5 = ctx.gpr[4] + 0x600u;

    // 0x088690A8: the one exit — the session block is closed and its result is v0.
    auto finish = [&]() { ctx.gpr[2] = call(rt, ctx, 0x0889387Cu, {s5}); };
    // 0x08867E90: every entry of the session block has its two flags cleared.
    auto clear_entries = [&]() {
        s0 = 0u;
        for (;;) {
            const u32 total = call(rt, ctx, 0x08893674u, {s5});
            const u32 index = s0;
            const bool more = static_cast<s32>(s0) < static_cast<s32>(total);
            s0 = s0 + 1u;
            if (!more) break;
            const u32 record = call(rt, ctx, 0x088937A8u, {s5, index});
            store8(rt, record + 3u, 0u);
            store8(rt, record + 0x143u, 0u);
        }
        finish();
    };

    // 0x08867E30: nothing to rebuild unless the object_of() and the source_of() are live and answer.
    if (object_of() == 0u) {
        clear_entries();
        return;
    }
    if (source_of() == 0u) {
        clear_entries();
        return;
    }
    if (vcall(rt, ctx, source_of(), 0x8u, {source_of()}) == 0u) {
        clear_entries();
        return;
    }
    if (vcall(rt, ctx, object_of(), 0x6Cu, {object_of()}) == 0u) {
        clear_entries();
        return;
    }

    // 0x088690F0: the object_of()'s +0x7C decides whether the slot is announced to the session block first.
    if (vcall(rt, ctx, object_of(), 0x7Cu, {object_of()}) == 0u) {
        // The slot's v0/v1 pair is the 64-bit value (a2/a3) handed on; v1 is what the slot leaves behind.
        const GuestResult value = vcall_full(rt, ctx, object_of(), 0x80u, {object_of()});
        call(rt, ctx, 0x08893694u, {s5, object_of(), value.v0, value.v1});
    }

    // 0x08867ED8: the counts, the per-area record and the entry table.
    const u32 count = vcall(rt, ctx, object_of(), 0x8u, {object_of()});
    put(rt, frame.at(0x58u), count);
    auto count_of = [&]() { return word(rt, frame.at(0x58u)); };
    const u32 entry_count = vcall(rt, ctx, object_of(), 0x14u, {object_of()});   // s4
    const u32 table = call(rt, ctx, 0x08893788u, {s5});
    put(rt, frame.at(0x34u), table);
    auto table_of = [&]() { return word(rt, frame.at(0x34u)); };
    const u32 slot_count = word(rt, self_of() + 0x3E78u);
    s7 = self_of() + slot_count * 7224u + 0x608u;
    const u32 layer_count = vcall(rt, ctx, object_of(), 0x3Cu, {object_of(), self_of(), word(rt, object_of())});
    put(rt, frame.at(0x54u), layer_count);

    store16(rt, table_of() + 4u, entry_count);
    store16(rt, table_of() + 6u, static_cast<u32>(signed_half(rt, s7 + 0x1C28u)));
    const u32 info = vcall(rt, ctx, object_of(), 0x54u, {object_of(), object_of()});  // a1 = the 0x68 slot, loaded at 0x08867F68
    store16(rt, table_of() + 0xAu, info);

    // 0x08867F90: one entry per possible index: the entry's slot and the layer it belongs to (-1 when past the end).
    if (static_cast<s32>(count_of()) > 0) {
        u32 entry = table_of();
        u32 layer = s7;
        for (s1 = 0u; s1 != count_of(); ++s1) {
            if (static_cast<s32>(s1) < static_cast<s32>(entry_count)) {
                store16(rt, entry + 0x558u, call(rt, ctx, 0x088DA170u, {word(rt, self_of() + 0x5ACu), s1}));
            } else {
                store16(rt, entry + 0x558u, 0xFFFFFFFFu);
            }
            if (static_cast<s32>(s1) < static_cast<s32>(signed_half(rt, s7 + 0x1C28u))) {
                store16(rt, entry + 0x560u, static_cast<u32>(signed_half(rt, layer + 0x1C20u)));
            } else {
                store16(rt, entry + 0x560u, 0xFFFFFFFFu);
            }
            entry += 2u;
            layer += 2u;
        }
    }

    // 0x08867FF4: one pass per layer of this area.
    const s32 layers = signed_half(rt, s7 + 0x1C32u);
    if (layers > 0) {
        u32 layer_base = s7;  // 0x38
        u32 layer_index = 0u; // 0x50
        for (;;) {
            const u32 layer = layer_base;
            const u32 index = static_cast<u32>(signed_half(rt, layer + 0x1C2Au));
            const u32 holder = vcall(rt, ctx, object_of(), 0x18u, {object_of(), index});
            const u32 off70 = index * 32u;
            const u32 off74 = index * 64u;
            const u32 node0 = s7 + index * 168u;
            const u32 node_x = node0 + 0xD78u;   // s4
            const u32 node_y = node0 + 0x1018u;  // fp
            const u32 node_z = node0 + 0x12B8u;  // 0x30
            const u32 node_w = s7 + index * 432u + 0x1560u;  // s3
            const u32 value24 = vcall(rt, ctx, holder, 0x24u, {holder});

            const u32 word_base = table_of() + index * 4u;
            const u32 half_base = table_of() + index * 2u;
            const u32 wide_base = table_of() + index * 8u;
            put(rt, word_base + 0x18u, value24);
            store16(rt, half_base + 0x4F8u, static_cast<u32>(signed_half(rt, node_x + 0x14u)));
            put(rt, word_base + 0x48u, word(rt, node_x + 0x20u));
            store16(rt, half_base + 0x510u, load8(rt, node_x + 0x13u));
            put(rt, wide_base + 0x518u, word(rt, node_x + 0x18u));
            put(rt, wide_base + 0x51Cu, word(rt, node_x + 0x1Cu));
            store16(rt, half_base + 0x500u, static_cast<u32>(signed_half(rt, node_y + 0x14u)));
            put(rt, wide_base + 0x538u, word(rt, node_y + 0x18u));
            put(rt, wide_base + 0x53Cu, word(rt, node_y + 0x1Cu));
            put(rt, word_base + 0x28u, word(rt, node_y + 0x20u));
            u32 marker = (0x4819u << 16) | 0x7FFu;  // lui 0x4819 / ori 0x7FF
            if (load8(rt, node_z + 0x12u) != 0u) marker = word(rt, node_z + 0x20u);
            put(rt, word_base + 0x38u, marker);
            store16(rt, half_base + 0x4F0u, static_cast<u32>(signed_half(rt, node_w + 4u)));
            store16(rt, half_base + 0x4E8u, static_cast<u32>(signed_half(rt, node_w + 0u)));
            call(rt, ctx, 0x08892BF8u, {table_of(), index, node_w + 0x18u});
            put(rt, word_base + 0x568u, call(rt, ctx, 0x088DA4DCu, {word(rt, self_of() + 0x5ACu), index}));
            store16(rt, half_base + 0x508u, static_cast<u32>(signed_half(rt, s7 + index * 2u + 0x1558u)));

            if (static_cast<s32>(layer_count) > 0) {
                u32 from_x = node_x;
                u32 from_y = node_y;
                u32 from_z = node_z;
                u32 to_low = table_of() + off70 + 0x368u;
                u32 to_high = table_of() + off74 + 0x58u;
                for (u32 i = 0u; i != layer_count; ++i) {
                    store16(rt, to_low + 0x0u, static_cast<u32>(signed_half(rt, from_x + 0x68u)));
                    put(rt, to_high + 0x100u, word(rt, from_x + 0x28u));
                    store16(rt, to_low + 0x80u, static_cast<u32>(signed_half(rt, from_y + 0x68u)));
                    put(rt, to_high + 0x0u, word(rt, from_y + 0x28u));
                    store16(rt, to_low + 0x100u, static_cast<u32>(signed_half(rt, from_z + 0x68u)));
                    put(rt, to_high + 0x200u, word(rt, from_z + 0x28u));
                    from_x += 4u;
                    from_y += 4u;
                    from_z += 4u;
                    to_low += 2u;
                    to_high += 4u;
                }
            }

            const u32 next_base = layer_base + 2u;
            const bool more = static_cast<s32>(layer_index + 1u) < layers;
            layer_index = layer_index + 1u;
            layer_base = next_base;
            if (!more) break;
        }
    }

    // 0x088681F8: per entry, the entry's position and the bit that marks it.
    if (static_cast<s32>(count_of()) > 0) {
        u32 slot = table_of();
        u32 wide = table_of();
        for (u32 i = 0u; i != count_of(); ++i) {
            const u32 first = vcall(rt, ctx, object_of(), 0x1Cu, {object_of(), i});
            if (first != 0u) {
                vcall(rt, ctx, first, 0x10u, {first, frame.at(0x18u)});
                put_float(rt, wide + 0x2288u, float_at(rt, frame.at(0x18u)));
                put_float(rt, wide + 0x228Cu, float_at(rt, frame.at(0x20u)));
            }
            const u32 holder = vcall(rt, ctx, object_of(), 0x18u, {object_of(), i});
            if (holder != 0u && vcall(rt, ctx, holder, 0x14u, {holder, i}) != 0u) {
                store8(rt, slot, vcall(rt, ctx, holder, 0x44u, {holder, i}));
                const u32 item = call(rt, ctx, 0x088DA588u, {word(rt, self_of() + 0x5ACu), i});
                if (item != 0u) {
                    const u32 name = vcall(rt, ctx, item, 0x50u, {item, i});
                    call(rt, ctx, 0x08892BE0u, {table_of(), i, name});
                    const u32 bit = 1u << (i & 31u);
                    if (vcall(rt, ctx, item, 0x58u, {item, i}) != 0u) {
                        put(rt, table_of() + 0x14u, word(rt, table_of() + 0x14u) | bit);
                    } else {
                        put(rt, table_of() + 0x14u, word(rt, table_of() + 0x14u) & ~bit);
                    }
                }
            } else {
                store8(rt, slot, 0u);
            }
            slot += 1u;
            wide += 8u;
        }
    }

    // 0x08868314: the table_of()'s own header.
    const u32 admin = word(rt, self_of() + 0x5ACu);
    const GuestResult pair = vcall_full(rt, ctx, object_of(), 0x38u, {object_of(), admin});
    put(rt, table_of() + 0x22ACu, pair.v1);
    put(rt, table_of() + 0x22A8u, pair.v0);
    const u32 source4 = admin + 4u;
    { const u32 stored_value = call(rt, ctx, 0x088D62FCu, {source4, table_of()}); store8(rt, table_of() + 0xCu, stored_value); }
    { const u32 stored_value = call(rt, ctx, 0x088D6358u, {source4}); store8(rt, table_of() + 0xDu, stored_value); }
    { const u32 stored_value = call(rt, ctx, 0x088D4C9Cu, {source4}); store8(rt, table_of() + 0xFu, stored_value); }
    { const u32 stored_value = vcall(rt, ctx, object_of(), 0x44u, {object_of()}); store8(rt, table_of() + 0xEu, stored_value); }
    u32 enabled = 0u;
    if (vcall(rt, ctx, object_of(), 0x48u, {object_of()}) == 1u && vcall(rt, ctx, object_of(), 0x4Cu, {object_of()}) != 0u) enabled = 1u;
    store8(rt, table_of() + 0x10u, enabled);
    const u32 kind = call(rt, ctx, 0x088D62FCu, {source4, table_of()});
    store8(rt, table_of() + 0x11u, (kind ^ 2u) < 1u ? 1u : 0u);
    { const u32 stored_value = call(rt, ctx, 0x088D4C84u, {source4}); store8(rt, table_of() + 0x12u, stored_value); }

    // 0x088683F8: with the admin's +0x624 set, the entries of the source_of() are measured and collected.
    const u32 source_admin = word(rt, self_of() + 0x5ACu);
    const u32 flag624 = load8(rt, source_admin + 0x624u);
    store8(rt, table_of() + 0x22B0u, flag624);
    if (flag624 != 0u) {
        const u32 group0 = vcall(rt, ctx, source_of(), 0xCu, {source_of(), 0u, 0u});
        const u32 group1 = vcall(rt, ctx, group0, 0xCu, {group0, 0u, 0u});
        s4 = vcall(rt, ctx, group1, 0x64u, {group1});
        if (s4 != 0xFFFFFFFFu) {
            s0 = 0u;
            const u32 chosen = vcall(rt, ctx, object_of(), 0x18u, {object_of(), s4});
            f22 = vfloat(rt, ctx, chosen, 0x50u, {chosen, s4});
            f21 = call_float(rt, ctx, 0x088DA460u, {word(rt, self_of() + 0x5ACu)});
            u32 forward = 0u;   // a1 after the loop
            u32 backward = 0u;  // s0 after the loop
            f23 = 0.0f;
            if (static_cast<s32>(count_of()) > 0) {
                s2 = 0u;
                s1 = 0u;
                for (;;) {
                    const u32 entry = vcall(rt, ctx, object_of(), 0x18u, {object_of(), s0});
                    const float value = vfloat(rt, ctx, entry, 0x50u, {entry, s0});
                    f20 = call_float3(rt, ctx, 0x088676B0u, {f22, value, f21});
                    if (s0 != s4) {
                        const u32 other = vcall(rt, ctx, object_of(), 0x18u, {object_of(), s0});
                        if (vcall(rt, ctx, other, 0x54u, {other, s0}) == 0u) {
                            if (f20 < f23) {
                                const u32 slot = word(rt, self_of() + 0x4270u) + s2 * 8u;
                                put_float(rt, slot + 0x0u, f20);
                                put(rt, slot + 0x4u, s0);
                                s2 += 1u;
                            } else {
                                const u32 slot = word(rt, self_of() + 0x427Cu) + s1 * 8u;
                                put_float(rt, slot + 0x0u, -f20);
                                put(rt, slot + 0x4u, s0);
                                s1 += 1u;
                            }
                        }
                    }
                    s0 = s0 + 1u;
                    if (s0 == count_of()) break;
                }
                forward = s2;
                backward = s1;
            }
            s2 = forward;
            s0 = backward;

            // 0x0886859C: both tables are resized to what was collected.
            const u32 vec_forward = self_of() + 0x4270u;
            const u32 begin_forward = word(rt, vec_forward);
            const u32 end_forward = word(rt, vec_forward + 4u);
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            const u32 size_forward = static_cast<u32>(static_cast<s32>(end_forward - begin_forward) >> 3);
            s0 = s1;
            if (s2 < size_forward) {
                call(rt, ctx, 0x08B90DB0u, {vec_forward, begin_forward + s2 * 8u, end_forward});
            } else {
                call(rt, ctx, 0x08B931BCu, {vec_forward, end_forward, s2 - size_forward, frame.at(0x10u)});
            }
            const u32 vec_backward = self_of() + 0x427Cu;
            const u32 begin_backward = word(rt, vec_backward);
            const u32 end_backward = word(rt, vec_backward + 4u);
            put(rt, frame.at(0x8u), 0u);
            put(rt, frame.at(0xCu), 0u);
            const u32 size_backward = static_cast<u32>(static_cast<s32>(end_backward - begin_backward) >> 3);
            if (s0 < size_backward) {
                call(rt, ctx, 0x08B90DB0u, {vec_backward, begin_backward + s0 * 8u, end_backward});
            } else {
                call(rt, ctx, 0x08B931BCu, {vec_backward, end_backward, s0 - size_backward, frame.at(0x8u)});
            }

            // 0x08868654: the old blocks are released, then the two tables are handed to the area's linker.
            s1 = word(rt, vec_forward);
            s0 = word(rt, vec_forward + 4u);
            if (s1 != s0) {
                u32 capacity = 0u;
                const u32 n = static_cast<u32>(static_cast<s32>(s0 - s1) >> 3);
                if (n != 1u) {
                    u32 v = n;
                    do {
                        v = static_cast<u32>(static_cast<s32>(v) >> 1);
                        capacity += 1u;
                    } while (v != 1u);
                    capacity <<= 1;
                }
                call(rt, ctx, 0x08B92F48u, {s1, s0, capacity});
                call(rt, ctx, 0x08B92D1Cu, {s1, s0});
            }
            s1 = word(rt, vec_backward);
            s0 = word(rt, vec_backward + 4u);
            if (s1 != s0) {
                u32 capacity = 0u;
                const u32 n = static_cast<u32>(static_cast<s32>(s0 - s1) >> 3);
                if (n != 1u) {
                    u32 v = n;
                    do {
                        v = static_cast<u32>(static_cast<s32>(v) >> 1);
                        capacity += 1u;
                    } while (v != 1u);
                    capacity <<= 1;
                }
                call(rt, ctx, 0x08B92F48u, {s1, s0, capacity});
                call(rt, ctx, 0x08B92D1Cu, {s1, s0});
            }
            put(rt, frame.at(0x4u), 0u);
            put(rt, frame.at(0x0u), 0u);
            call(rt, ctx, 0x088676F0u, {self_of(), object_of(), vec_forward, frame.at(0x4u), frame.at(0x0u), s4});
            call(rt, ctx, 0x088676F0u, {self_of(), object_of(), vec_backward, frame.at(0x4u), frame.at(0x0u), s4});
            put(rt, table_of() + 0x263Cu, word(rt, frame.at(0x4u)));
        }
    } else {
        put(rt, table_of() + 0x263Cu, 0u);
    }

    // 0x0886873C: the table_of()'s orientation block.
    s1 = 1u;
    s0 = call(rt, ctx, 0x088CBFD4u, {});
    store8(rt, table_of() + 0x26A4u, 1u);
    const u32 orientation = call(rt, ctx, 0x088CB938u, {s0});
    put(rt, frame.at(0x60u), self_of());  // 0x0886876C
    put_float(rt, table_of() + 0x26A8u, float_at(rt, orientation + 0x0u));
    put_float(rt, table_of() + 0x26ACu, float_at(rt, orientation + 0x4u));
    put_float(rt, table_of() + 0x26B0u, float_at(rt, orientation + 0x8u));
    const u32 direction = call(rt, ctx, 0x088CB51Cu, {s0});
    put_float(rt, table_of() + 0x26B4u, float_at(rt, direction + 0x0u));
    put_float(rt, table_of() + 0x26B8u, float_at(rt, direction + 0x4u));
    put_float(rt, table_of() + 0x26BCu, float_at(rt, direction + 0x8u));
    const u32 section = self_of() + 0x3F88u;
    { const float stored_float = call_float(rt, ctx, 0x088CB4FCu, {s0}); put_float(rt, table_of() + 0x26C4u, stored_float); }
    u32 valid = 0u;
    if (word(rt, call(rt, ctx, 0x0889414Cu, {section})) == 1u) {
        valid = 1u;
    } else if (word(rt, call(rt, ctx, 0x0889414Cu, {section})) == 2u) {
        valid = 1u;
    }
    store8(rt, table_of() + 0x26C8u, valid);

    // 0x0886908C: one record per entry of the session block.
    put(rt, frame.at(0x4Cu), 0u);
    auto index_of = [&]() { return word(rt, frame.at(0x4Cu)); };
    for (; static_cast<s32>(index_of()) < static_cast<s32>(call(rt, ctx, 0x08893674u, {s5})); put(rt, frame.at(0x4Cu), index_of() + 1u)) {
        s7 = call(rt, ctx, 0x088937A8u, {s5, index_of()});

        const u32 group0 = vcall(rt, ctx, source_of(), 0xCu, {source_of(), index_of(), 0u});
        const u32 group1 = vcall(rt, ctx, group0, 0xCu, {group0, 0u, 0u});
        const u32 key_holder = group1;
        s0 = vcall(rt, ctx, key_holder, 0x64u, {key_holder});

        u32 chosen_index = s0;
        u32 found = vcall(rt, ctx, object_of(), 0x18u, {object_of(), s0});
        if (found != 0u) {
            fp = found;
            if (static_cast<s32>(s0) < 0) {
                chosen_index = call(rt, ctx, 0x08893684u, {s5, word(rt, frame.at(0x4Cu))});  // a1 = the 0x4C slot, loaded in the bltzl delay slot
            } else {
                call(rt, ctx, 0x0889368Cu, {s5, index_of(), chosen_index});
            }
        } else {
            chosen_index = 0u;
            found = vcall(rt, ctx, object_of(), 0x18u, {object_of(), 0u});
            if (found == 0u) {
                store8(rt, s7 + 3u, 0u);
                continue;
            }
            fp = found;
            call(rt, ctx, 0x0889368Cu, {s5, index_of(), chosen_index});
        }

        store8(rt, s7 + 0x147u, vcall(rt, ctx, fp, 0x60u, {fp}));
        store8(rt, s7 + 0x142u, vcall(rt, ctx, fp, 0x48u, {fp}));
        put(rt, s7 + 0x38u, word(rt, s7 + 0x38u) & ~((1u << 9u) - 1u));  // ins ...,$zero,0,9
        put(rt, s7 + 0x3Cu, 0u);
        put(rt, s7 + 0x40u, 0u);
        put(rt, s7 + 0x44u, 0u);
        put(rt, s7 + 0x48u, 0u);

        const u32 inner = vcall(rt, ctx, object_of(), 0x1Cu, {object_of(), chosen_index});
        if (inner == 0u) {
            store8(rt, s7 + 3u, 0u);
            continue;
        }
        s6 = call(rt, ctx, 0x08B8F080u, {inner});
        if (s6 == 0u) {
            store8(rt, s7 + 3u, 0u);
            continue;
        }
        store8(rt, s7 + 3u, 1u);

        // 0x08868948: the marked entry's details, when the admin keeps them.
        const u32 record_admin = word(rt, self_of() + 0x5ACu);
        if (record_admin != 0u && call(rt, ctx, 0x088D9E58u, {record_admin}) != 0u) {
            const u32 detail = call(rt, ctx, 0x088DCD28u, {record_admin, chosen_index});
            const u32 holder = call(rt, ctx, 0x088DA588u, {record_admin, chosen_index});
            if (holder != 0u) {
                const u32 marked = vcall(rt, ctx, holder, 0x7Cu, {holder});
                if (marked != 0u) {
                    const u32 total = call(rt, ctx, 0x0892B7E0u, {marked});
                    if (static_cast<s32>(total) > 0) {
                        if (static_cast<s32>(call(rt, ctx, 0x088A3B8Cu, {detail, 0xFFFFFFFFu})) >=
                            static_cast<s32>(total)) {
                            const u32 picked = call(rt, ctx, 0x088A3BACu,
                                                    {detail, total, frame.at(0x0u), frame.at(0x4u)});
                            const u32 picked_index = call(rt, ctx, 0x088A3B8Cu, {detail, total});
                            const u32 byte14 = load8(rt, marked + 0x14u);
                            const u32 byte15 = load8(rt, marked + 0x15u);
                            const u32 byte16 = load8(rt, marked + 0x16u);
                            const u32 byte17 = load8(rt, marked + 0x17u);
                            const u32 low = call(rt, ctx, 0x0892B768u, {marked}) & 0xFFu;
                            u32 bits = word(rt, s7 + 0x38u);
                            bits = bit_insert(bits, byte14, 4);
                            bits = bit_insert(bits, byte15, 5);
                            bits = bit_insert(bits, byte16, 6);
                            bits = bit_insert(bits, byte17, 7);
                            bits = field_insert(bits, low, 0, 4);
                            bits = bit_insert(bits, picked_index, 8);
                            put(rt, s7 + 0x38u, bits);
                            put(rt, s7 + 0x40u, picked);
                            put(rt, s7 + 0x3Cu, total);
                            put(rt, s7 + 0x44u, word(rt, frame.at(0x0u)));
                            put(rt, s7 + 0x48u, word(rt, frame.at(0x4u)));
                        }
                    }
                }
            }
        }

        // 0x08868A68: the record's own fields, from the object_of()'s accessors.
        f21 = vfloat(rt, ctx, s6, 0x7Cu, {s6});
        const u32 at80 = vcall(rt, ctx, s6, 0x80u, {s6});
        const u32 at84 = vcall(rt, ctx, s6, 0x84u, {s6});
        put_float(rt, s7 + 0x8u, f21);
        store16(rt, s7 + 0xEu, trunc_to_word(static_cast<float>(static_cast<s32>(at84))));
        store16(rt, s7 + 0xCu, trunc_to_word(static_cast<float>(static_cast<s32>(at80))));

        s0 = vcall(rt, ctx, s6, 0x94u, {s6});
        f20 = vfloat(rt, ctx, s6, 0x90u, {s6});
        const float at98 = static_cast<float>(static_cast<s32>(vcall(rt, ctx, s6, 0x98u, {s6})));
        if (s0 != 0u) f20 = psp_div(f20, std::bit_cast<float>(0x3FCDFEFCu));
        const u32 at98_word = trunc_to_word(at98);
        const float span = psp_mul(f20, std::bit_cast<float>(0x40666666u));
        store8(rt, s7 + 0x13Au, s0);
        u32 state_code = 1u;
        put_float(rt, s7 + 0x10u, span);
        store16(rt, s7 + 0x14u, at98_word);

        f21 = vfloat(rt, ctx, s6, 0x68u, {s6});
        f20 = vfloat(rt, ctx, s6, 0x6Cu, {s6});
        put_float(rt, s7 + 0x20u, vfloat(rt, ctx, s6, 0x70u, {s6}));
        put_float(rt, s7 + 0x1Cu, f20);
        put_float(rt, s7 + 0x18u, f21);
        f20 = vfloat(rt, ctx, s6, 0x58u, {s6});
        put_float(rt, s7 + 0x28u, vfloat(rt, ctx, s6, 0x5Cu, {s6}));
        put_float(rt, s7 + 0x24u, f20);
        put_float(rt, s7 + 0x2Cu, vfloat(rt, ctx, s6, 0xE0u, {s6}));
        put_float(rt, s7 + 0x30u, vfloat(rt, ctx, s6, 0xE4u, {s6}));

        s2 = vcall(rt, ctx, s6, 0xB4u, {s6});
        s1 = vcall(rt, ctx, s6, 0xBCu, {s6});
        s0 = vcall(rt, ctx, s6, 0xB8u, {s6});
        store8(rt, s7 + 0x137u, vcall(rt, ctx, s6, 0xCCu, {s6}));
        store8(rt, s7 + 0x134u, s2);
        store8(rt, s7 + 0x135u, s1);
        store8(rt, s7 + 0x138u, s0);
        s4 = vcall(rt, ctx, s6, 0xC0u, {s6});
        s3 = vcall(rt, ctx, s6, 0xC8u, {s6});
        s2 = vcall(rt, ctx, s6, 0xD0u, {s6});
        s1 = vcall(rt, ctx, s6, 0xD4u, {s6});
        s0 = vcall(rt, ctx, s6, 0xD8u, {s6});
        store8(rt, s7 + 0x140u, vcall(rt, ctx, s6, 0xDCu, {s6}));
        store8(rt, s7 + 0x13Bu, s4);
        store8(rt, s7 + 0x13Cu, s3);
        store8(rt, s7 + 0x13Du, s2);
        store8(rt, s7 + 0x13Eu, s1);
        store8(rt, s7 + 0x13Fu, s0);
        store8(rt, s7 + 0x141u, vcall(rt, ctx, fp, 0x4Cu, {fp}));

        // 0x08868CF0: the holder's state selects the record's state code.
        const u32 state = vcall(rt, ctx, key_holder, 0x60u, {key_holder});
        if (state != 1u) {
            if (static_cast<s32>(state) < 2) {
                state_code = state == 0u ? 0u : 3u;
            } else {
                state_code = (state - 3u) < 2u ? 2u : 3u;
            }
        }
        store16(rt, s7 + 0x0u, vcall(rt, ctx, key_holder, 0x5Cu, {key_holder}));
        store8(rt, s7 + 3u, 1u);
        store8(rt, s7 + 2u, state_code);
        if ((vcall(rt, ctx, key_holder, 0x5Cu, {key_holder}) & 0x100u) != 0u) {
            store8(rt, s7 + 0x144u, 1u);
            store8(rt, s7 + 0x145u, 0u);
        } else {
            store8(rt, s7 + 0x144u, 0u);
            store8(rt, s7 + 0x145u, 1u);
        }
        store8(rt, s7 + 0x143u, 1u);
        if (vcall(rt, ctx, object_of(), 0x40u, {object_of()}) != 0u) {
            if (vcall(rt, ctx, object_of(), 0x44u, {object_of()}) == 0u) store8(rt, s7 + 0x143u, 0u);
        }

        // 0x08868DD0: the setup block, only in its second state.
        if (call(rt, ctx, 0x088D62FCu, {word(rt, self_of() + 0x5ACu) + 4u}) == 2u) {
            store8(rt, s7 + 0x146u, 1u);
            const u32 setup = word(rt, word(rt, self_of() + 0x5ACu) + 0x628u);
            if (setup != 0u) {
                put(rt, s7 + 0x8Cu, call(rt, ctx, 0x088CFA54u, {setup}));
                put(rt, s7 + 0x94u, call(rt, ctx, 0x088CEF68u, {setup}));
                put(rt, s7 + 0x98u, call(rt, ctx, 0x088CEF70u, {setup}));
                put(rt, s7 + 0x9Cu, call(rt, ctx, 0x088CEF78u, {setup}));
                store8(rt, s7 + 0x108u, call(rt, ctx, 0x088CEF48u, {setup}));
                put(rt, s7 + 0x90u, call(rt, ctx, 0x088CEF60u, {setup}));
                put(rt, s7 + 0xA0u, call(rt, ctx, 0x088CFA8Cu, {setup}));
                if (call(rt, ctx, 0x088CFA94u, {setup}) == 1u) {
                    put(rt, s7 + 0xA4u, call(rt, ctx, 0x088CF6D0u, {setup}) + 1u);
                } else {
                    put(rt, s7 + 0xA4u, call(rt, ctx, 0x088CF6D0u, {setup}));
                }
                put(rt, s7 + 0xA8u, call(rt, ctx, 0x088CFA94u, {setup}));
                put(rt, s7 + 0xACu, call(rt, ctx, 0x088CEF80u, {setup}));
                put(rt, s7 + 0xB4u, call(rt, ctx, 0x088CF00Cu, {setup}));
                if (static_cast<s32>(call(rt, ctx, 0x088CFA94u, {setup})) >= 2) {
                    const u32 first = call(rt, ctx, 0x088CF6D0u, {setup});
                    put(rt, s7 + first * 4u + 0xB4u, call(rt, ctx, 0x088CFA54u, {setup}));
                    const u32 second = call(rt, ctx, 0x088CF6D0u, {setup});
                    put(rt, s7 + second * 4u + 0xDCu, call(rt, ctx, 0x088CEF80u, {setup}));
                }
                put_float(rt, s7 + 0xB0u, call_float(rt, ctx, 0x088CEFE8u, {setup}));
            }
        } else {
            store8(rt, s7 + 0x146u, 0u);
            put(rt, s7 + 0xA0u, 0u);
        }

        // 0x08868F18: the record's counters, from the holder's accessors.
        put(rt, s7 + 0x110u, vcall(rt, ctx, fp, 0x1Cu, {fp}));
        const u32 at20 = vcall(rt, ctx, fp, 0x20u, {fp});
        const u32 turned = vcall(rt, ctx, fp, 0x3Cu, {fp});
        put(rt, s7 + 0x114u, turned != 0u ? 0u - at20 : at20);
        const u32 at2C = vcall(rt, ctx, fp, 0x2Cu, {fp});
        const u32 turned2 = vcall(rt, ctx, fp, 0x40u, {fp});
        put(rt, s7 + 0x118u, turned2 != 0u ? 0u - at2C : at2C);
        if (word(rt, call(rt, ctx, 0x088940ECu, {section})) == 8u) {
            put(rt, s7 + 0x11Cu, vcall(rt, ctx, object_of(), 0x64u, {object_of()}));
        } else {
            put(rt, s7 + 0x11Cu, vcall(rt, ctx, fp, 0x30u, {fp}));
        }
        if (vcall(rt, ctx, object_of(), 0x58u, {object_of()}) != 0u) {
            put(rt, s7 + 0x120u, vcall(rt, ctx, object_of(), 0x5Cu, {object_of()}));
        } else {
            put(rt, s7 + 0x120u, vcall(rt, ctx, object_of(), 0x60u, {object_of()}));
        }
        const u32 state_block = call(rt, ctx, 0x0889410Cu, {section});
        const u32 state_word = word(rt, state_block);
        if (state_word == 1u || state_word == 2u || state_word == 4u) {
            store8(rt, s7 + 0x124u, state_word);
            put(rt, s7 + 0x128u, word(rt, state_block + 0x4u));
            put(rt, s7 + 0x12Cu, word(rt, state_block + 0x8u));
            put(rt, s7 + 0x130u, word(rt, state_block + 0xCu));
        }
        { const u32 stored_value = vcall(rt, ctx, fp, 0x18u, {fp}) + 1u; put(rt, s7 + 0x10Cu, stored_value); }
    }

    finish();
}

} // namespace
} // namespace big_08867DE8
} // namespace gt::game

GT_DECOMP(0x08867DE8u, gt::game::big_08867DE8::func_08867DE8, gt::ReturnKind::Word);
