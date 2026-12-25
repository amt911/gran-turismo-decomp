// Structured rewrites of functions from 08BC207C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC207C {

using namespace gt::game::structured;

namespace {

// Shared part of the checked casts below: `handle` points at an object pointer, `guard` and `wanted` are the one-time flag
// and the type record of the class asked for. Gives the object + 4 when its type (virtual +8) is that record, else 0.
static void cast_handle_144(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 wanted) {
    const u32 handle = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (handle == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 object = word(rt, handle);
    u32 type;
    if (object != 0u) {
        type = call_virtual(rt, ctx, object, 8u, {object});
    } else {
        // The type record of an empty handle, built on first use.
        const u32 none_guard = 0x08D75290u;
        type = 0x08D75878u;
        if (s8_at(rt, none_guard) == 0 && call(rt, ctx, 0x08B6441Cu, {none_guard}) != 0u) {
            put(rt, type + 4u, 0u);
            put(rt, type + 8u, 0u);
            put(rt, type, 0u);
            call(rt, ctx, 0x08B64494u, {none_guard});
        }
    }
    if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, wanted + 8u, 0u);
        put(rt, wanted + 4u, 0u);
        put(rt, wanted, 0u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    give(ctx, type == wanted ? word(rt, handle) + 4u : 0u);
}

} // namespace

// Tears down the holder at this + 0xC (its buffer at +0x118 and shared block at +0x114), then removes it from the record
// at this + 0x10 under the record's lock at +0x6C and passes the record on to 0x08BBEA18. a0 = this.
void func_08BC207C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = word(rt, self + 0xCu);
    const u32 flag = word(rt, holder + 0x110u);
    give(ctx, flag);
    if (flag != 0u) call(rt, ctx, 0x08905A94u, {holder, 0u});
    call(rt, ctx, 0x08BC0750u, {word(rt, holder + 0x118u), word(rt, holder + 0x11Cu), frame.at(0u)});
    const u32 buffer = word(rt, holder + 0x118u);
    if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
    release_block(rt, ctx, word(rt, holder + 0x114u));
    const u32 record = word(rt, self + 0x10u);
    const u32 lock = record + 0x6Cu;
    const u32 list = record + 8u;
    call(rt, ctx, 0x08B34888u, {lock});
    call(rt, ctx, 0x08B2CE7Cu, {list, holder});
    const u32 probe = call(rt, ctx, 0x08B2D1A8u, {list});
    if (probe == word(rt, record + 0x68u)) call(rt, ctx, 0x08B34CA0u, {lock});
    call(rt, ctx, 0x08B34B24u, {lock});
    call(rt, ctx, 0x08BBEA18u, {word(rt, self + 0x10u) + 0x98u, record});
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763D0, else 0.
void func_08BCA5F8(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D76358u, 0x08D763D0u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763DC, else 0.
void func_08BCA758(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D76350u, 0x08D763DCu);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763E8, else 0.
void func_08BCA8B8(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D76348u, 0x08D763E8u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763F4, else 0.
void func_08BCAA18(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D76340u, 0x08D763F4u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76400, else 0.
void func_08BCAB78(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D76338u, 0x08D76400u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7640C, else 0.
void func_08BCACD8(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D762D0u, 0x08D7640Cu);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76418, else 0.
void func_08BCAE38(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D762C8u, 0x08D76418u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76424, else 0.
void func_08BCAF98(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D762B8u, 0x08D76424u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76430, else 0.
void func_08BCB0F8(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D762B0u, 0x08D76430u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7643C, else 0.
void func_08BCB258(Runtime &rt, AllegrexContext &ctx) {
    cast_handle_144(rt, ctx, 0x08D762C0u, 0x08D7643Cu);
}

} // namespace st_08BC207C
} // namespace gt::game

GT_DECOMP(0x08BC207Cu, gt::game::st_08BC207C::func_08BC207C, gt::ReturnKind::Word);
GT_DECOMP(0x08BCA5F8u, gt::game::st_08BC207C::func_08BCA5F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCA758u, gt::game::st_08BC207C::func_08BCA758, gt::ReturnKind::Word);
GT_DECOMP(0x08BCA8B8u, gt::game::st_08BC207C::func_08BCA8B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCAA18u, gt::game::st_08BC207C::func_08BCAA18, gt::ReturnKind::Word);
GT_DECOMP(0x08BCAB78u, gt::game::st_08BC207C::func_08BCAB78, gt::ReturnKind::Word);
GT_DECOMP(0x08BCACD8u, gt::game::st_08BC207C::func_08BCACD8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCAE38u, gt::game::st_08BC207C::func_08BCAE38, gt::ReturnKind::Word);
GT_DECOMP(0x08BCAF98u, gt::game::st_08BC207C::func_08BCAF98, gt::ReturnKind::Word);
GT_DECOMP(0x08BCB0F8u, gt::game::st_08BC207C::func_08BCB0F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BCB258u, gt::game::st_08BC207C::func_08BCB258, gt::ReturnKind::Word);
