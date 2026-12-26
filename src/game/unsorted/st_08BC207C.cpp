// Structured rewrites of functions from 08BC207C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared part of the checked casts below: `handle` points at an object pointer, `guard` and `wanted` are the one-time flag
// and the type record of the class asked for. Gives the object + 4 when its type (virtual +8) is that record, else 0.
static u32 cast_handle_144(Game &game, u32 handle, u32 guard, u32 wanted) {
    Frame frame(game, 0x20u);
    if (handle == 0u) {
        return 0u;
    }
    const u32 object = word(game, handle);
    u32 type;
    if (object != 0u) {
        type = call_virtual(game, object, 8u, {object}).v0;
    } else {
        // The type record of an empty handle, built on first use.
        const u32 none_guard = 0x08D75290u;
        type = 0x08D75878u;
        if (s8_at(game, none_guard) == 0 && static_cast<u32>(func_08B6441C(game, none_guard)) != 0u) {
            put(game, type + 4u, 0u);
            put(game, type + 8u, 0u);
            put(game, type, 0u);
            func_08B64494(game, none_guard);
        }
    }
    if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, wanted + 8u, 0u);
        put(game, wanted + 4u, 0u);
        put(game, wanted, 0u);
        func_08B64494(game, guard);
    }
    return type == wanted ? word(game, handle) + 4u : 0u;
}

// Tears down the holder at this + 0xC (its buffer at +0x118 and shared block at +0x114), then removes it from the record
// at this + 0x10 under the record's lock at +0x6C and passes the record on to 0x08BBEA18. a0 = this.
GT_FUNCTION(0x08BC207Cu, func_08BC207C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 holder = word(game, self + 0xCu);
    const u32 flag = word(game, holder + 0x110u);
    if (flag != 0u) func_08905A94(game, holder, 0u);
    func_08BC0750(game, word(game, holder + 0x118u), word(game, holder + 0x11Cu), frame.at(0u));
    const u32 buffer = word(game, holder + 0x118u);
    if (buffer != 0u) gt_libc_free(game, buffer);
    release_block(game, word(game, holder + 0x114u));
    const u32 record = word(game, self + 0x10u);
    const u32 lock = record + 0x6Cu;
    const u32 list = record + 8u;
    func_08B34888(game, lock);
    func_08B2CE7C(game, list, holder);
    const u32 probe = func_08B2D1A8(game, list);
    if (probe == word(game, record + 0x68u)) func_08B34CA0(game, lock);
    func_08B34B24(game, lock);
    func_08BBEA18(game, word(game, self + 0x10u) + 0x98u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763D0, else 0.
GT_FUNCTION(0x08BCA5F8u, func_08BCA5F8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D76358u, 0x08D763D0u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763DC, else 0.
GT_FUNCTION(0x08BCA758u, func_08BCA758, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D76350u, 0x08D763DCu);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763E8, else 0.
GT_FUNCTION(0x08BCA8B8u, func_08BCA8B8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D76348u, 0x08D763E8u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D763F4, else 0.
GT_FUNCTION(0x08BCAA18u, func_08BCAA18, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D76340u, 0x08D763F4u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76400, else 0.
GT_FUNCTION(0x08BCAB78u, func_08BCAB78, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D76338u, 0x08D76400u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7640C, else 0.
GT_FUNCTION(0x08BCACD8u, func_08BCACD8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D762D0u, 0x08D7640Cu);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76418, else 0.
GT_FUNCTION(0x08BCAE38u, func_08BCAE38, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D762C8u, 0x08D76418u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76424, else 0.
GT_FUNCTION(0x08BCAF98u, func_08BCAF98, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D762B8u, 0x08D76424u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D76430, else 0.
GT_FUNCTION(0x08BCB0F8u, func_08BCB0F8, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D762B0u, 0x08D76430u);
}

// Checked cast of the handle in a0: the object + 4 when it is of the class with type record 0x08D7643C, else 0.
GT_FUNCTION(0x08BCB258u, func_08BCB258, Word, (Game &game, u32 handle)) {
    return cast_handle_144(game, handle, 0x08D762C0u, 0x08D7643Cu);
}

} // namespace gt::game
