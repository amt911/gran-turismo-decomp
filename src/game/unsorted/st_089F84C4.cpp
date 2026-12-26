// Structured rewrites of functions from 089F84C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F84C4 {

using namespace gt::game::structured;

namespace {

// Copies the 8-byte constant at `constant` to `copy` and hands it to `function` with the object, its name and its parent.
static void register_constant_080(Runtime &rt, AllegrexContext &ctx, u32 function, u32 object, u32 name, u32 copy, u32 parent,
                                  u32 constant) {
    const u32 low = word(rt, constant), high = word(rt, constant + 4u);
    put(rt, copy, low);
    put(rt, copy + 4u, high);
    give(ctx, constant);
    call(rt, ctx, function, {object, name, copy, parent, low, high});
}

} // namespace

} // namespace st_089F84C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F84C4;

// (list, object, mode, point): mode 0 resolves the object's handle, builds a holder from it and stores that in the list;
// mode 1 applies the point to the resolved object. Other modes do nothing and return 1.
GT_FUNCTION(0x089F84C4u, func_089F84C4, Void, (Game &game, u32 list, u32 object, u32 mode, u32 point)) {
    Frame frame(game, 0x50u);
    const auto resolve = [&](u32 handle) {
        func_089F7E5C(game, handle, object);
        const u32 target = word(game, handle);
        if (target == 0u) gt_core_null_object_check(game);
        return target;
    };
    if (mode == 0u) {
        const u32 handle = frame.at(4u), holder = frame.at(8u), built = frame.at(0xCu);
        const u32 target = resolve(handle);
        const u32 source = func_089F7D30(game, target, 0u);
        func_089FA280(game, built, source);
        func_08C0C384(game, holder, built);
        const u32 held = word(game, holder);
        if (list != holder) gt_core_holder_reset(game, list, held);
        gt_core_holder_destroy(game, holder);
        func_089F9B74(game, built);
        gt_core_holder_destroy(game, handle);
    } else {
          // the `mode == 1` constant
        if (mode != 1u) return;
        const u32 handle = frame.at(0u), converted = frame.at(0x1Cu);
        func_08C0C3C4(game, converted, point);
        const u32 target = resolve(handle);
        func_089F7C44(game, target, converted);
        gt_core_holder_destroy(game, handle);
        func_089F9B74(game, converted);
    }
}

// (object): constructor. Sets the vtables, makes one block for the three pointers at +0xA8..+0xB0, initialises it from
// temporaries and returns it.
GT_FUNCTION(0x089F967Cu, func_089F967C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x70u);
    const u32 source = frame.at(4u), first = frame.at(0x24u), second = frame.at(0x34u);
    func_089D8E2C(game, object);
    put(game, object, 0x08CC7C38u);
    put(game, object + 0x38u, 0x08CC7E24u);
    put(game, object + 0xA8u, 0u);
    put(game, object + 0xACu, 0u);
    put(game, object + 0xB0u, 0u);
    const u32 block = func_08A5BC20(game, 0u, 4u);
    put(game, object + 0xA8u, block);
    put(game, object + 0xACu, block);
    put(game, object + 0xB0u, block);
    func_089D76A8(game, source);
    put(game, source, 0x08CCFC90u);
    func_089FA09C(game, first);
    func_089FA09C(game, second);
    func_08BE834C(game, block, 0u, source);
    put(game, source, 0x08CCFC90u);
    func_089F9B74(game, second);
    func_089F9B74(game, first);
    func_089D6684(game, source);
    const u32 begin = word(game, object + 0xA8u);
    put(game, object + 0xACu, begin);
    put(game, object + 0xB4u, 0u);
}

// (object, key): sets the object's vtable, then walks the registry's tree until the node whose key (+0x14) is `key`,
// which is handled by 0x08B855E0 with the object. Returns the object.
GT_FUNCTION(0x089F9ED4u, func_089F9ED4, Void, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08D74FDCu);
    u32 node = word(game, func_089F9E54(game) + 0xCu);
    const u32 end = func_089F9E54(game) + 4u;
    while (node != end) {
        if (key == word(game, node + 0x14u)) {
            func_08B855E0(game, object, node + 0x10u);
            break;
        }
        node = func_08B5F100(game, node);
    }
}

// (vector, value): stores the value at +0xC. A value >= 0 selects a source vector to copy and, if one 32-byte entry
// results, applies the value to it and resets it to -1 (returns -1, else 1). A negative value resizes to one white entry.
GT_FUNCTION(0x089FB25Cu, func_089FB25C, Void, (Game &game, u32 vector, u32 value)) {
    Frame frame(game, 0x30u);
    put(game, vector + 0xCu, value);
    if (signed_of(value) >= 0) {
        const u32 found = func_089F9CA8(game, value);
        if (vector != found) func_08C0E654(game, vector, found);
        const u32 begin = word(game, vector), end = word(game, vector + 4u);
        if (signed_of(end - begin) >> 5 != 1) {
            return;
        }
        func_08A0B050(game, begin, word(game, vector + 0xCu));
        put(game, vector + 0xCu, 0xFFFFFFFFu);
    } else {
        const u32 end = word(game, vector + 4u), begin = word(game, vector);
        const u32 filler = frame.at(0u);
        const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
        put_float(game, filler, 1.0f);
        put(game, filler + 0x10u, 0xFFFFFFFFu);
        put_float(game, filler + 0xCu, 1.0f);
        put_float(game, filler + 8u, 1.0f);
        put_float(game, filler + 4u, 1.0f);
        if (count >= 2u) {
            func_08C0DBBC(game, vector, begin + 0x20u, end);
        } else {
            func_08C0E3B8(game, vector, end, 1u - count, filler);
        }
        func_08A0B050(game, word(game, vector), word(game, vector + 0xCu));
    }
}

} // namespace gt::game

