// Big function 0x0897C698: written from the asm (draft of batch 1044, fixed against the original).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0897C698 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: the argument registers are set as the original sets them before the `jal`, the answers are left in
// v0 / v1 / f0, and the callee's $a1 comes back in the result (the harness's call_guest discards the rest).
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_u(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_u(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

// 0x0897C698 (a0 = the handler, a1 = the index, a2 = the held-button object, a3 = the record whose word +0x138
// holds the option bits): spawns one holder per button that went down or up, from the four 8-byte entries at
// 0x08CDE83C / 0x08CDE85C and the two effect tables at 0x08CDE7C8 (each ending on the sentinel
// 0x00FFFFFF in the word at the cursor). A holder is a 0x40-byte object with vtable 0x08CC9758 or a 0x3C-byte one
// with vtable 0x08CC9888, built by 0x089D6378(holder, a2, a3, id, a1 | 0x10, 0, f12, f13), wrapped by 0x089D5E8C
// into a stack slot and handed to 0x0897783C before 0x08A5B9EC releases the wrapper. v0 is the state (1 once a holder
// was spawned, or the 0x0897C134 answer on the inactive path).
void func_0897C698(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    const u32 context = ctx.gpr[7];
    GuestFrame frame(ctx, 0xA0u);
    const u32 pair = frame.at(0x38u);  // two floats, the holder position

    const u32 held = callf(rt, ctx, 0x08977270u, {self, index}).v0;
    const u32 previous = callf(rt, ctx, 0x08977280u, {self, index}).v0;
    const u32 changed = held ^ previous;
    const u32 active = callf(rt, ctx, 0x089AA910u, {object}).v0;
    u32 result = 0u;
    if (active == 0u || (word(rt, context + 0x138u) & 0x80u) == 0u) {
        // 0x0897C76C / 0x0897C770: no active holder, or option bit 0x80 clear: the 0x0897C134 answer is the state.
        result = callf(rt, ctx, 0x0897C134u, {self, index, 0u, object}).v0;
    } else {
        callf(rt, ctx, 0x08977B14u, {self, index, frame.at(0x40u), frame.at(0x44u)});
        callf(rt, ctx, 0x089AAA94u, {object},
              {float_at(rt, frame.at(0x40u)), float_at(rt, frame.at(0x44u))});
        if (changed != 0u && (held & 0x900u) != 0u) {
            const u32 count = word(rt, self + 0x178u) + 1u;
            put(rt, self + 0x178u, count);
            if (count == 4u) put(rt, self + 0x178u, 0u);
        }
        result = 0u;
    }
    callf(rt, ctx, 0x089AA95Cu, {object, pair, pair + 4u});

    // A 0x40-byte holder (vtable 0x08CC9758): `wrapper` is the stack slot, the holder word sits at
    // wrapper - 0x1C and the marker byte (0, or 1 from the axis table) at +0x3C.
    const auto spawn_40 = [&](u32 id, u32 wrapper, u32 marker) {
        const u32 holder = callf(rt, ctx, 0x08A5BC20u, {0x40u, 4u}).v0;
        callf(rt, ctx, 0x089D6378u, {holder, object, context, id, index | 0x10u, 0u},
              {float_at(rt, pair), float_at(rt, pair + 4u)});
        put(rt, holder, 0x08CC9758u);
        put8(rt, holder + 0x3Cu, marker);
        put(rt, frame.at(wrapper - 0x1Cu), holder);
        callf(rt, ctx, 0x089D5E8Cu, {frame.at(wrapper), frame.at(wrapper - 0x1Cu)});
        callf(rt, ctx, 0x0897783Cu, {self, frame.at(wrapper)});
        callf(rt, ctx, 0x08A5B9ECu, {frame.at(wrapper)});
        result = 1u;
    };
    // A 0x3C-byte holder (vtable 0x08CC9888, no marker byte).
    const auto spawn_3c = [&](u32 id, u32 wrapper) {
        const u32 holder = callf(rt, ctx, 0x08A5BC20u, {0x3Cu, 4u}).v0;
        callf(rt, ctx, 0x089D6378u, {holder, object, context, id, index | 0x10u, 0u},
              {float_at(rt, pair), float_at(rt, pair + 4u)});
        put(rt, holder, 0x08CC9888u);
        put(rt, frame.at(wrapper - 0x1Cu), holder);
        callf(rt, ctx, 0x089D5E8Cu, {frame.at(wrapper), frame.at(wrapper - 0x1Cu)});
        callf(rt, ctx, 0x0897783Cu, {self, frame.at(wrapper)});
        callf(rt, ctx, 0x08A5B9ECu, {frame.at(wrapper)});
        result = 1u;
    };

    u32 held_state = held;
    if (changed != 0u) {
        // 0x0897C7A0: the masks of the buttons that went down (pressed) and up (released).
        if (callf(rt, ctx, 0x089AA544u, {object}).v0 == 0u) callf(rt, ctx, 0x089AA5A0u, {object});
        const u32 pressed = changed & ~held;
        const u32 released = held & changed;
        const u32 table_mask = callf(rt, ctx, 0x089775B8u, {self, index}).v0;
        if (table_mask == 0u) callf(rt, ctx, 0x08977390u, {self, index});
        callf(rt, ctx, 0x089775C8u, {self, index, 0u});

        if ((released & 0xFu) != 0u) {
            const u32 key = table_mask | (released & 0xFu);
            if ((held & 0x800000u) != 0u) {
                // 0x0897C818: the four released-mask entries of 0x08CDE83C.
                for (u32 entry = 0x08CDE83Cu; entry != 0x08CDE85Cu; entry += 8u) {
                    if ((released & word(rt, entry)) != 0u) {
                        spawn_40(word(rt, entry + 4u), 0x34u, 0u);
                        callf(rt, ctx, 0x08977558u, {self, index});
                    }
                }
            } else {
                bool found = false;
                if ((word(rt, context + 0x138u) & 0x20u) != 0u) {
                    // 0x0897C8F4: the held-button entries at 0x08CDE85C, matched on the key itself.
                    for (u32 entry = 0x08CDE85Cu; entry != 0x08CDE87Cu; entry += 8u) {
                        if (word(rt, entry) == key) {
                            spawn_40(word(rt, entry + 4u), 0x30u, 0u);
                            callf(rt, ctx, 0x08977558u, {self, index});
                            found = true;
                        }
                    }
                }
                if (!found) {
                    // 0x0897C9A4: the per-index counter; below three it only syncs the table.
                    const u32 counter = self + index * 2u + 0x156u;
                    const u32 count = (half_u(rt, counter) + 1u) & 0xFFFFu;
                    rt.memory().store16(counter, static_cast<std::uint16_t>(count));
                    if (count < 3u) {
                        callf(rt, ctx, 0x089775C8u, {self, index, key});
                        held_state &= ~key;
                    } else {
                        for (u32 entry = 0x08CDE83Cu; entry != 0x08CDE85Cu; entry += 8u) {
                            if ((key & word(rt, entry)) != 0u) {
                                spawn_40(word(rt, entry + 4u), 0x2Cu, 0u);
                                callf(rt, ctx, 0x08977558u, {self, index});
                            }
                        }
                    }
                }
            }
        }

        // 0x0897CA98: the four button entries tested against the pressed mask; the small holder.
        if ((pressed & 0xFu) != 0u) {
            for (u32 entry = 0x08CDE83Cu; entry != 0x08CDE85Cu; entry += 8u) {
                if ((pressed & word(rt, entry)) != 0u) spawn_3c(word(rt, entry + 4u), 0x28u);
            }
        }

        // 0x0897CB44: the released effect table at 0x08CDE7C8 (guarded by the word at 0x08CDE7C0).
        if (released != 0u && word(rt, 0x08CDE7C0u) != 0x00FFFFFFu) {
            u32 cursor = 0x08CDE7C8u;
            for (;;) {
                const u32 entry_mask = word(rt, cursor - 0xCu);
                bool fire;
                if (byte_u(rt, self + 0x203u) == 0u || byte_u(rt, self + 0x202u) == 0u)
                    fire = (released & entry_mask) != 0u;
                else if (entry_mask != 0x800u)
                    fire = (released & entry_mask) != 0u;
                else
                    fire = false;
                if (fire) {
                    spawn_40(word(rt, cursor - 8u), 0x24u, 0u);
                    callf(rt, ctx, 0x08977658u, {self, word(rt, cursor - 8u)});
                }
                if (word(rt, cursor) == 0x00FFFFFFu) break;
                cursor += 8u;
            }
        }

        // 0x0897CC24: the pressed pass over the same effect table at 0x08CDE7C8 (the disassembler pairs this lui/addiu with 0x08CC62C8, a mismatch: the guard word below uses the same low half); its first id is the guard word at 0x08CDE7C0.
        if (pressed != 0u && word(rt, 0x08CDE7C0u) != 0x00FFFFFFu) {
            u32 cursor = 0x08CDE7C8u;
            u32 id = word(rt, 0x08CDE7C0u);
            for (;;) {
                const u32 entry_mask = word(rt, cursor - 0xCu);
                bool fire;
                if (byte_u(rt, self + 0x203u) == 0u || byte_u(rt, self + 0x202u) == 0u)
                    fire = (pressed & entry_mask) != 0u;
                else if (entry_mask != 0x800u)
                    fire = (pressed & entry_mask) != 0u;
                else
                    fire = false;
                if (fire) spawn_3c(id, 0x20u);
                id = word(rt, cursor);
                if (id == 0x00FFFFFFu) break;
                cursor += 8u;
            }
        }
    } else if (callf(rt, ctx, 0x0897756Cu, {self, index}).v0 != 0u) {
        // 0x0897CCF4: a hit in the axis table at 0x08CDE83C spawns the marker holder.
        const u32 want = held & 0xFu;
        const u32 count = (word(rt, context + 0x138u) & 0x20u) != 0u ? 8u : 4u;
        u32 found_index = 0u;
        bool found = false;
        if (word(rt, 0x08CDE83Cu) == want) {
            found = true;
        } else {
            for (u32 i = 1u; i < count; ++i) {
                if (word(rt, 0x08CDE83Cu + 8u * i) == want) {
                    found_index = i;
                    found = true;
                    break;
                }
            }
        }
        if (found) spawn_40(word(rt, 0x08CDE83Cu + 8u * found_index + 4u), 0x1Cu, 1u);
    }

    callf(rt, ctx, 0x08977358u, {self, index, held_state});
    ctx.gpr[2] = result;
}

} // namespace
} // namespace big_0897C698
} // namespace gt::game

#define BIG0897C698(address, name, kind) GT_DECOMP(address, gt::game::big_0897C698::name, gt::ReturnKind::kind)
BIG0897C698(0x0897C698u, func_0897C698, Word);
