// Structured rewrites of functions from 08924690 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08924690 {

using namespace gt::game::structured;

namespace {

// The callee-saved registers as the original holds them across its calls (callees store them and later read that stale
// stack); restored on exit.
struct KeptRegisters_r18 {
    AllegrexContext &ctx;
    u32 before[5];
    explicit KeptRegisters_r18(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 5u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r18() {
        for (unsigned i = 0u; i < 5u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r18(const KeptRegisters_r18 &) = delete;
    KeptRegisters_r18 &operator=(const KeptRegisters_r18 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

// Sets the diagonal of the 4x4 float matrix to 1 and the rest of its first three columns to 0; the translation column stays.
static void set_unit_axes_r18(Runtime &rt, u32 matrix) {
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put_float(rt, matrix + offset, offset % 0x14u == 0u ? 1.0f : 0.0f);
    put_float(rt, matrix + 0x3Cu, 1.0f);
}

} // namespace

// Builds the destination matrix (argument 1) from the camera-like state (argument 0): when the byte at +0x35 is set, resets it,
// advances the angle at +0x10 and fixes the other parameters, else runs 0x08921584; then applies two transforms of the state.
void func_08924690(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    KeptRegisters_r18 kept(ctx);
    GuestFrame frame(ctx, 0x70u);
    const u32 matrix = frame.at(0u);
    kept.saved(0, out);
    kept.saved(1, state);
    kept.saved(2, state + 0x1Cu);
    kept.saved(3, state + 0xCu);
    give_float(ctx, 1.0f);  // f0 is loaded before the branch: the callee may leave it
    const u32 animated = u8_at(rt, state + 0x35u);
    give(ctx, animated);
    if (animated == 0u) {
        call(rt, ctx, 0x08921584u, {state});
    } else {
        put_float(rt, out + 0x28u, 1.0f);
        put_float(rt, out, 1.0f);
        put_float(rt, out + 0x14u, 1.0f);
        for (const u32 offset : {0x10u, 0x20u, 0x4u, 0x24u, 0x8u, 0x18u}) put(rt, out + offset, 0u);
        const float pi = float_of(0x40490FDBu);
        const float two_pi = float_of(0x40C90FDBu);
        const float angle = float_at(rt, state + 0x10u) + float_of(0x3BA3D70Au);
        put_float(rt, state + 0x10u, angle);
        if (pi < angle) {
            put_float(rt, state + 0x10u, angle - two_pi);
        } else if (angle < -pi) {
            put_float(rt, state + 0x10u, angle + two_pi);
        }
        put_float(rt, state + 0xCu, float_of(0xBECAD962u));
        put_float(rt, state + 0x20u, 0.5f);
        put_float(rt, state + 0x2Cu, float_of(0x40733333u));
        put_float(rt, state + 0x30u, 58.0f);
    }
    put_float(rt, matrix + 0x34u, float_of(0x3F19999Au));
    set_unit_axes_r18(rt, matrix);
    put(rt, matrix + 0x30u, 0u);
    put(rt, matrix + 0x38u, 0u);
    call(rt, ctx, 0x08B4E9D4u, {out, matrix});
    call(rt, ctx, 0x08B4F3B0u, {out}, {float_at(rt, state + 0x10u)});
    call(rt, ctx, 0x08B4F2E4u, {out}, {float_at(rt, state + 0xCu)});
    call(rt, ctx, 0x08B4F47Cu, {out}, {float_at(rt, state + 0x14u)});
    put(rt, matrix + 0x30u, word(rt, state + 0x1Cu));
    put(rt, matrix + 0x34u, word(rt, state + 0x20u));
    put(rt, matrix + 0x38u, word(rt, state + 0x2Cu));
    set_unit_axes_r18(rt, matrix);
    call(rt, ctx, 0x08B4E9D4u, {out, matrix});
    put(rt, out + 0x70u, word(rt, state + 0x30u));
}

// Fills the object's three slots (+0x138, +0x13C, +0x140) with the entries of its list (+0xF4), other than `skip` (a1),
// whose record matches the slot's name, then updates the first one according to the flag at +0x120.
void func_089939D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 skip = argument(ctx, 1);
    KeptRegisters_r18 kept(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_name = frame.at(0u);
    const u32 second_name = frame.at(4u);
    const u32 third_name = frame.at(8u);
    kept.saved(1, object);
    kept.saved(2, skip);
    kept.saved(3, third_name);
    kept.saved(4, second_name);
    put(rt, object + 0x138u, 0u);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x140u, 0u);
    call(rt, ctx, 0x08A69B3Cu, {first_name, 0x08CA4140u});
    call(rt, ctx, 0x08A69B3Cu, {second_name, 0x08CA4148u});
    call(rt, ctx, 0x08A69B3Cu, {third_name, 0x08CA4154u});
    u32 entry = word(rt, object + 0xF4u);
    kept.saved(0, entry);
    for (; entry != 0u; entry = call(rt, ctx, 0x08968A38u, {entry}), kept.saved(0, entry)) {
        if (entry == skip) continue;
        if (word(rt, object + 0x138u) == 0u) {
            const u32 record = call(rt, ctx, 0x08A7BCC0u, {entry});
            if (word(rt, record) == word(rt, first_name)) {
                put(rt, object + 0x138u, entry);
                continue;
            }
        }
        if (word(rt, object + 0x13Cu) == 0u) {
            const u32 record = call(rt, ctx, 0x08A7BCC0u, {entry});
            if (word(rt, record) == word(rt, second_name)) {
                put(rt, object + 0x13Cu, entry);
                continue;
            }
        }
        if (word(rt, object + 0x140u) == 0u) {
            const u32 record = call(rt, ctx, 0x08A7BCC0u, {entry});
            if (word(rt, record) == word(rt, third_name)) put(rt, object + 0x140u, entry);
        }
    }
    const u32 first = word(rt, object + 0x138u);
    if (first != 0u) {
        call(rt, ctx, 0x0896A7B0u, {first, 1u});
        const u32 flag = word(rt, object + 0x120u);
        const u32 chosen = word(rt, object + 0x138u);
        give(ctx, flag);
        if (flag != 0u) {
            call(rt, ctx, 0x089662F8u, {chosen, 1u});
        } else {
            call(rt, ctx, 0x089663BCu, {chosen, 1u});
        }
    }
    call(rt, ctx, 0x08A69D68u, {third_name});
    call(rt, ctx, 0x08A69D68u, {second_name});
    call(rt, ctx, 0x08A69D68u, {first_name});
}

// With a target (+0x130), sets the two scroll bars' windows from the sizes of the object and target and the target's
// position, keeps the remaining offset at +0x144 / +0x148; then 0x08A00C58(object, a1).
void func_08995DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    KeptRegisters_r18 kept(ctx);
    GuestFrame frame(ctx, 0x30u);
    kept.saved(0, object);
    kept.saved(1, value);
    const u32 target = word(rt, object + 0x130u);
    give(ctx, target);
    if (target != 0u) {
        const u32 view_width = frame.at(0u), view_height = frame.at(4u);
        const u32 content_width = frame.at(8u), content_height = frame.at(0xCu);
        const u32 position_x = frame.at(0x10u), position_y = frame.at(0x14u);
        call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, view_width, view_height});
        call(rt, ctx, 0x0896A35Cu, {word(rt, object + 0x130u), content_width, content_height, 0u, 0u});
        call(rt, ctx, 0x0896B7ACu, {word(rt, object + 0x130u), position_x, position_y});
        const u32 horizontal = call(rt, ctx, 0x08994810u, {object});
        if (horizontal != 0u) {
            call(rt, ctx, 0x08A0E918u, {horizontal},
                 {-float_at(rt, content_width), float_at(rt, view_width), float_at(rt, position_x), float_at(rt, object + 0x13Cu)});
        }
        const u32 vertical = call(rt, ctx, 0x089948A8u, {object});
        if (vertical != 0u) {
            call(rt, ctx, 0x08A0E918u, {vertical},
                 {-float_at(rt, content_height), float_at(rt, view_height), float_at(rt, position_y), float_at(rt, object + 0x140u)});
        }
        const float offset_x = float_at(rt, view_width) - float_at(rt, position_x);
        const float offset_y = float_at(rt, view_height) - float_at(rt, position_y);
        put_float(rt, object + 0x144u, offset_x);
        put_float(rt, object + 0x148u, offset_y);
    }
    call(rt, ctx, 0x08A00C58u, {object, value});
}

// When a2 == 2, builds an object with 0x089DB3B4 into the frame, feeds it a3 and a3 + 4 (0x089DEBD4, 0x089DE324), runs
// 0x089DB14C on it with (1, 1, 0) and destroys the temporary. Returns the last callee's v0, else 2.
void func_089DEE70(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    KeptRegisters_r18 kept(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0u);
    if (mode != 2u) {
        give(ctx, 2u);
        return;
    }
    kept.saved(1, source);
    give(ctx, 2u);
    call(rt, ctx, 0x089DB3B4u, {holder, argument(ctx, 1), mode, source});
    const auto checked = [&] {
        const u32 object = word(rt, holder);
        kept.saved(0, object);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA752Cu});
        return object;
    };
    const u32 first = checked();
    call(rt, ctx, 0x089DEBD4u, {first, source});
    const u32 second = checked();
    call(rt, ctx, 0x089DE324u, {second, source + 4u});
    const u32 third = checked();
    call(rt, ctx, 0x089DB14Cu, {third, 1u, 1u, 0u});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Destructor of the object at a0: resets its two vtables, releases the string at +0x1E0, destroys the holders at +0x190,
// +0x18C, +0x188 and +0x184, then the two arrays of triples at +0x168 (last first), +0x15C and the base 0x0899AFCC.
void func_089E67FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    KeptRegisters_r18 kept(ctx);
    GuestFrame frame(ctx, 0x20u);
    kept.saved(1, self);
    const u32 text = word(rt, self + 0x1E0u);
    put(rt, self, 0x08CC93B0u);
    const u32 header = text - 0xCu;
    kept.saved(0, header);
    put(rt, self + 0x38u, 0x08CC9608u);
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(1u)});
        }
    }
    call(rt, ctx, guest::holder_destroy, {self + 0x190u});
    call(rt, ctx, guest::holder_destroy, {self + 0x18Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x188u});
    const u32 arrays = self + 0x168u;
    kept.saved(2, arrays);
    call(rt, ctx, guest::holder_destroy, {self + 0x184u});
    if (arrays != 0u) {
        for (u32 cursor = self + 0x180u; cursor != arrays;) {
            cursor -= 0xCu;
            kept.saved(0, cursor);
            call(rt, ctx, 0x08C02614u, {word(rt, cursor), word(rt, cursor + 4u), frame.at(0u)});
            const u32 data = word(rt, cursor);
            const s32 count = signed_of(word(rt, cursor + 8u) - data) >> 2;
            give(ctx, data);
            if (data != 0u) call(rt, ctx, 0x08A5BC54u, {data, static_cast<u32>(count) * 4u, 4u});
        }
        kept.saved(0, arrays - 0xCu);  // the exit branch's delay slot steps once more
    }
    call(rt, ctx, guest::holder_destroy, {self + 0x15Cu});
    call(rt, ctx, 0x0899AFCCu, {self});
}

} // namespace st_08924690
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08924690;

// Returns the value paired with the key in argument 1 in the table of (key, value) pairs at 0x08CDDDAC (key -1 ends it);
// when the key is not there, the first pair's value.
GT_FUNCTION(0x0893641Cu, func_0893641C, Word, (Game &game, u32, u32 key)) {
    const u32 table = 0x08CDDDACu;
    const u32 first_key = word(game, table);
    const u32 fallback = word(game, table + 4u);
    if (first_key == 0xFFFFFFFFu) {
        return fallback;
    }
    u32 index = 0u;
    for (u32 entry_key = first_key; entry_key != key;) {
        ++index;
        entry_key = word(game, table + index * 8u);
        if (entry_key == 0xFFFFFFFFu) {
            return fallback;
        }
    }
    return word(game, table + index * 8u + 4u);
}

} // namespace gt::game

GT_DECOMP(0x08924690u, gt::game::st_08924690::func_08924690, gt::ReturnKind::Word);
GT_DECOMP(0x089939D4u, gt::game::st_08924690::func_089939D4, gt::ReturnKind::Word);
GT_DECOMP(0x08995DB0u, gt::game::st_08924690::func_08995DB0, gt::ReturnKind::Void);
GT_DECOMP(0x089DEE70u, gt::game::st_08924690::func_089DEE70, gt::ReturnKind::Word);
GT_DECOMP(0x089E67FCu, gt::game::st_08924690::func_089E67FC, gt::ReturnKind::Word);
