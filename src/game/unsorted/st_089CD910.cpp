// Structured rewrites of functions from 089CD910 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089CD910 {

using namespace gt::game::structured;

namespace {

// Shared destructor body: resets the two vtables, destroys the holders, frees the two 12-byte vectors (+0x160, +0x16C)
// from last to first, drops the reference of the string at +0x150 and runs the base destructor 0x08995714.
static void destroy_object_with_vectors_573(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_vector = self + 0x160u;
    const u32 vectors_end = self + 0x178u;
    put(rt, self, 0x08CC9D60u);
    put(rt, self + 0x38u, 0x08CC9FB8u);
    give(ctx, 0x08CC9FB8u);
    call(rt, ctx, guest::holder_destroy, {self + 0x188u});
    call(rt, ctx, guest::holder_destroy, {self + 0x184u});
    call(rt, ctx, guest::holder_destroy, {self + 0x180u});
    call(rt, ctx, guest::holder_destroy, {self + 0x17Cu});
    if (first_vector != 0u && first_vector != vectors_end) {
        u32 vector = vectors_end;
        do {
            vector -= 0xCu;
            call(rt, ctx, 0x08C02614u, {word(rt, vector), word(rt, vector + 4u), frame.at(1u)});
            const u32 storage = word(rt, vector);
            const u32 bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - storage) >> 2) * 4u;
            give(ctx, storage);
            if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4u});
        } while (vector != first_vector);
    }
    call(rt, ctx, guest::holder_destroy, {self + 0x154u});
    const u32 text = word(rt, self + 0x150u);
    const u32 header = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x08995714u, {self});
}

// Shared constructor body: base constructor 0x08965984, vtable 0x08CC9628, a weakly retained target at +0x24,
// three words (a3, t0, t1) at +0x28 and two floats (f12, f13) at +0x34.
static void construct_with_target_573(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 2);
    const u32 field_28 = argument(ctx, 3);
    const u32 field_2c = argument(ctx, 4);
    const u32 field_30 = argument(ctx, 5);
    const float field_34 = float_argument(ctx, 0);
    const float field_38 = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08965984u, {self, argument(ctx, 1), target, field_28, field_2c, field_30}, {field_34, field_38});
    put(rt, self, 0x08CC9628u);
    put(rt, self + 0x24u, target);
    give(ctx, 0x08CC9628u);
    if (target != 0u) call(rt, ctx, guest::object_retain_weak, {target});
    put_float(rt, self + 0x38u, field_38);
    put(rt, self + 0x28u, field_28);
    put(rt, self + 0x2Cu, field_2c);
    put(rt, self + 0x30u, field_30);
    put_float(rt, self + 0x34u, field_34);
}

} // namespace

// Asks 0x0896A35C for a float of the object (through the a3 or t0 out pointer, chosen by +0x120)
// and returns it minus twice the float at +0x124.
void func_089CD910(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(0u);
    const bool flag_clear = word(rt, object + 0x120u) == 0u;
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, flag_clear ? out : 0u, flag_clear ? 0u : out});
    const float offset = float_at(rt, object + 0x124u);
    give_float(ctx, float_at(rt, out) + offset * -2.0f);
}

// Returns the float that 0x0896A35C writes for the object, through a3 when +0x120 is set and through t0 otherwise.
void func_089CD978(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(0u);
    const u32 flag = word(rt, object + 0x120u);
    give(ctx, flag);
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, flag != 0u ? out : 0u, flag != 0u ? 0u : out});
    give_float(ctx, float_at(rt, out));
}

// Returns the float that 0x0896A35C writes for the object held at self+0x188, through a3 when
// self+0x120 is clear and through t0 otherwise.
void func_089CD9C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 out = frame.at(0u);
    const u32 flag = word(rt, self + 0x120u);
    const u32 object = word(rt, self + 0x188u);
    give(ctx, flag);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
    call(rt, ctx, 0x0896A35Cu, {object, 0u, 0u, flag == 0u ? out : 0u, flag == 0u ? 0u : out});
    give_float(ctx, float_at(rt, out));
}

// Builds a holder from the key (or a default one without a key) and hands it to 0x089CDA4C(self, object, holder).
// With a key it also activates it and passes self+0x158 / +0x15C to the object made by 0x089CD49C.
void func_089CDC0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    give(ctx, key);
    if (key != 0u) {
        call(rt, ctx, 0x089BB6C0u, {frame.at(8u), key, 0u, 0u});
        call(rt, ctx, 0x08969244u, {frame.at(0xCu), frame.at(8u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        const u32 held = word(rt, frame.at(0xCu));
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
        call(rt, ctx, 0x0896A7B0u, {held, 1u});
        call(rt, ctx, 0x089CDA4Cu, {self, object, frame.at(0xCu)});
        call(rt, ctx, 0x089CD49Cu, {frame.at(4u), self});
        const u32 made = word(rt, frame.at(4u));
        if (made == 0u) call(rt, ctx, guest::null_object_check, {0x08CA6984u});
        call(rt, ctx, 0x0896A35Cu, {made, 0u, 0u, self + 0x158u, self + 0x15Cu});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    } else {
        call(rt, ctx, 0x08969188u, {frame.at(0u), 0x08CF6ED8u});
        call(rt, ctx, 0x089CDA4Cu, {self, object, frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

// Wraps the third argument in a temporary holder for 0x089CDDF8(self, value, holder), then stores the state that
// 0x089CFCCC answers for self+0x198 at +0x1A0 and sets +0x1C0 to 2.
void func_089CFD28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(4u);
    put(rt, frame.at(0u), source);
    call(rt, ctx, 0x08969188u, {holder, frame.at(0u)});
    call(rt, ctx, 0x089CDDF8u, {self, value, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 state = call(rt, ctx, 0x089CFCCCu, {self, word(rt, self + 0x198u)});
    put(rt, self + 0x1C0u, 2u);
    put(rt, self + 0x1A0u, state);
}

// Destructor of the object in a0 (same code as 089D05FC).
void func_089D04F4(Runtime &rt, AllegrexContext &ctx) {
    destroy_object_with_vectors_573(rt, ctx);
}

// Destructor of the object in a0 (same code as 089D04F4).
void func_089D05FC(Runtime &rt, AllegrexContext &ctx) {
    destroy_object_with_vectors_573(rt, ctx);
}

// If the object (a2) exists and 0x089660E8 answers 0 for it, forwards to its virtual +0x1D8 as (object, source, self);
// otherwise returns 0.
void func_089D503C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    u32 method = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u && call(rt, ctx, 0x089660E8u, {object, source, object}) == 0u) {
            method = word(rt, word(rt, object) + 0x1D8u);
            forward = true;
        }
    }
    if (!forward) {
        give(ctx, 0u);
        return;
    }
    give(ctx, method);
    tail_call(ctx, method, {object, source, self});
}

// If the object (a2) exists and 0x089660E8 answers 0 for it, forwards to its virtual +0x1D4 as (object, source, self);
// otherwise returns 0.
void func_089D549C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    u32 method = 0u;
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u && call(rt, ctx, 0x089660E8u, {object, source, object}) == 0u) {
            method = word(rt, word(rt, object) + 0x1D4u);
            forward = true;
        }
    }
    if (!forward) {
        give(ctx, 0u);
        return;
    }
    give(ctx, method);
    tail_call(ctx, method, {object, source, self});
}

// Initialises out (a0) with 0x089D5E8C and the default at 0x08CF6ED8, then tail-calls 0x089D55E4(out, source).
void func_089D57AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089D5E8Cu, {out, 0x08CF6ED8u});
    }
    tail_call(ctx, 0x089D55E4u, {out, source});
}

// Constructor: (self, _, target, a3, t0, t1, f12, f13); same code as 089D6418.
void func_089D6378(Runtime &rt, AllegrexContext &ctx) {
    construct_with_target_573(rt, ctx);
}

// Constructor: (self, _, target, a3, t0, t1, f12, f13); same code as 089D6378.
void func_089D6418(Runtime &rt, AllegrexContext &ctx) {
    construct_with_target_573(rt, ctx);
}

} // namespace st_089CD910
} // namespace gt::game

GT_DECOMP(0x089CD910u, gt::game::st_089CD910::func_089CD910, gt::ReturnKind::Float);
GT_DECOMP(0x089CD978u, gt::game::st_089CD910::func_089CD978, gt::ReturnKind::Float);
GT_DECOMP(0x089CD9C0u, gt::game::st_089CD910::func_089CD9C0, gt::ReturnKind::Float);
GT_DECOMP(0x089CDC0Cu, gt::game::st_089CD910::func_089CDC0C, gt::ReturnKind::Word);
GT_DECOMP(0x089CFD28u, gt::game::st_089CD910::func_089CFD28, gt::ReturnKind::Word);
GT_DECOMP(0x089D04F4u, gt::game::st_089CD910::func_089D04F4, gt::ReturnKind::Word);
GT_DECOMP(0x089D05FCu, gt::game::st_089CD910::func_089D05FC, gt::ReturnKind::Word);
GT_DECOMP(0x089D503Cu, gt::game::st_089CD910::func_089D503C, gt::ReturnKind::Word);
GT_DECOMP(0x089D549Cu, gt::game::st_089CD910::func_089D549C, gt::ReturnKind::Word);
GT_DECOMP(0x089D57ACu, gt::game::st_089CD910::func_089D57AC, gt::ReturnKind::Void);
GT_DECOMP(0x089D6378u, gt::game::st_089CD910::func_089D6378, gt::ReturnKind::Void);
GT_DECOMP(0x089D6418u, gt::game::st_089CD910::func_089D6418, gt::ReturnKind::Word);
