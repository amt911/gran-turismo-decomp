// Structured rewrites of functions from 089D31C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089D.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D31C0 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `text`; the shared empty string (0x08D74FD0) is left alone.
static void release_text_073(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
static void copy_pair_073(Runtime &rt, u32 to, u32 from) {
    const u32 low = word(rt, from), high = word(rt, from + 4u);
    put(rt, to, low);
    put(rt, to + 4u, high);
}
// Calls function(object, name, &first, &second) with stack copies of the constant pairs at `source` and `source - 8`.
static void add_with_pairs_073(Runtime &rt, AllegrexContext &ctx, u32 function, u32 object, u32 name, u32 copy, u32 source) {
    copy_pair_073(rt, copy, source);
    copy_pair_073(rt, copy - 8u, source - 8u);
    call(rt, ctx, function, {object, name, copy, copy - 8u});
}

} // namespace

// Sets up the object (a0): runs its virtual at +0x108, replaces the weak reference at +0x38, then registers its named
// entries (value pairs, handler pairs and single handlers) one by one.
void func_089D31C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x1D0u);
    const u32 text = frame.at(4u);
    const u32 setup = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA69B8u, frame.at(1u)});
    call_pointer(rt, ctx, setup, {object, text});
    give(ctx, 0x08D74FD0u);  // the empty-string address the asm leaves in the result register
    release_text_073(rt, ctx, word(rt, text), frame.at(0u));

    const u32 linked = call(rt, ctx, 0x08994F90u);
    if (linked != 0u) call(rt, ctx, guest::object_retain_weak, {linked});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, linked);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089D0BA0u});

    add_with_pairs_073(rt, ctx, 0x08C03728u, object, 0x08CA6A64u, frame.at(0x1A0u), 0x08C8CF98u);

    copy_pair_073(rt, frame.at(0x190u), 0x08C8CF88u);
    call(rt, ctx, 0x08C0333Cu, {object, 0x08CA6A70u, frame.at(0x190u), 0u});

    add_with_pairs_073(rt, ctx, 0x08C03728u, object, 0x08CA6A84u, frame.at(0x188u), 0x08C8CF80u);
    add_with_pairs_073(rt, ctx, 0x08C03728u, object, 0x08CA67CCu, frame.at(0x178u), 0x08C8CF70u);
    add_with_pairs_073(rt, ctx, 0x08C03728u, object, 0x08CA67D8u, frame.at(0x168u), 0x08C8CF60u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA67E4u, frame.at(0x158u), 0x08C8CF50u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA67F8u, frame.at(0x148u), 0x08C8CF40u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA6804u, frame.at(0x138u), 0x08C8CF30u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA6838u, frame.at(0x128u), 0x08C8CF20u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA6848u, frame.at(0x118u), 0x08C8CF10u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA6850u, frame.at(0x108u), 0x08C8CF00u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA686Cu, frame.at(0xF8u), 0x08C8CEF0u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA687Cu, frame.at(0xE8u), 0x08C8CEE0u);

    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6890u, 0x089D0BE0u, 0x089D0BE0u});

    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA6858u, frame.at(0xD8u), 0x08C8CED0u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA6810u, frame.at(0xC8u), 0x08C8CEC0u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA6820u, frame.at(0xB8u), 0x08C8CEB0u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA682Cu, frame.at(0xA8u), 0x08C8CEA0u);
    add_with_pairs_073(rt, ctx, 0x08C02EE0u, object, 0x08CA68A4u, frame.at(0x98u), 0x08C8CE90u);

    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6A90u, 0x089D2EC4u, 0x089D2EC4u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6AA0u, 0x089D2FCCu, 0x089D2FCCu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6AB0u, 0x089D30D4u, 0x089D30D4u});

    static constexpr u32 handlers[][2] = {
        {0x08CA6AC0u, 0x089D0D4Cu}, {0x08CA6ACCu, 0x089D0E28u}, {0x08CA6AD8u, 0x089CDD40u}, {0x08CA6AE8u, 0x089D0F04u},
        {0x08CA6AF8u, 0x089D02B8u}, {0x08CA6B08u, 0x089D0F94u}, {0x08CA6B18u, 0x089CF6D4u}, {0x08CA6B28u, 0x089D1118u},
        {0x08CA6B38u, 0x089CEEBCu}, {0x08CA6B48u, 0x089D11E4u}, {0x08CA6B5Cu, 0x089CED30u}, {0x08CA6B70u, 0x089D12B0u},
        {0x08CA6B84u, 0x089CEBA4u}, {0x08CA6B98u, 0x089D137Cu}, {0x08CA6BA8u, 0x089CEA18u}, {0x08CA6BB8u, 0x089D1448u},
        {0x08CA6BC8u, 0x089CE750u}, {0x08CA6BD8u, 0x089D1514u}, {0x08CA6BECu, 0x089CE5C4u}, {0x08CA6C00u, 0x089CFDA0u},
        {0x08CA6C10u, 0x089CF2B0u},
    };
    for (const auto &entry : handlers) call(rt, ctx, 0x08B87108u, {object, entry[0], entry[1]});

    const u32 single = word(rt, 0x08C8CE80u);
    copy_pair_073(rt, frame.at(0x88u), 0x08C8CE80u);
    call(rt, ctx, 0x08C034DCu, {object, 0x08CA6C20u, frame.at(0x88u), single});

    call(rt, ctx, 0x08B878E8u, {object, 0x08CA68B4u, 0x089D15E0u, 0x089D15E0u});

    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA68C4u, frame.at(0x80u), 0x08C8CE78u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA68D0u, frame.at(0x70u), 0x08C8CE68u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA68DCu, frame.at(0x60u), 0x08C8CE58u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA68ECu, frame.at(0x50u), 0x08C8CE48u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA6C2Cu, frame.at(0x40u), 0x08C8CE38u);
    add_with_pairs_073(rt, ctx, 0x08C031D8u, object, 0x08CA68FCu, frame.at(0x30u), 0x08C8CE28u);
    add_with_pairs_073(rt, ctx, 0x08C0305Cu, object, 0x08CA690Cu, frame.at(0x20u), 0x08C8CE18u);

    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6C34u, 0x089D2FCCu, 0x089D2FCCu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CA6C48u, 0x089D30D4u, 0x089D30D4u});

    add_with_pairs_073(rt, ctx, 0x08C02EE0u, object, 0x08CA68A4u, frame.at(0x10u), 0x08C8CE08u);
}

} // namespace st_089D31C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089D31C0;

// Has the source (a1) write a text into a stack buffer through its virtual at +8, hands that text to 0x08B855E0 for the
// object (a0) at +0x150, and releases the temporaries.
GT_FUNCTION(0x089D43F8u, func_089D43F8, Void, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x40u);
    const u32 text = frame.at(4u);
    const u32 stream = frame.at(8u);
    const u32 empty = 0x08D74FD0u + 0xCu;
    const u32 table = word(game, source);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), empty);
    put(game, text, empty);
    put(game, stream, 0x08CCD9D8u);
    put(game, frame.at(0x14u), text);
    call_pointer(game, word(game, table + 8u), {source, stream, table});
    const u32 written = word(game, frame.at(0xCu));
    put(game, stream, 0x08CCD990u);
    release_text_073(game.rt, game.ctx, written, frame.at(1u));
    func_08B855E0(game, object + 0x150u, text);
    release_text_073(game.rt, game.ctx, word(game, text), frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x089D31C0u, gt::game::st_089D31C0::func_089D31C0, gt::ReturnKind::Word);
