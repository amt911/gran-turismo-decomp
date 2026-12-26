// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 allocate(Game &game, u32 size) {
    return static_cast<u32>(func_08B62344(game, size));
}

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_box(Game &game, u32 box) {
    if (box == 0u || !own_count_down(game, box + 4u)) return;
    const u32 table = word(game, box);
    const u32 destroy = word(game, table + 8u);
    (void)call_pointer(game, destroy, {box});
    if (!own_count_down(game, box + 8u)) return;
    const u32 weak_table = word(game, box);
    const u32 free_it = word(game, weak_table + 0xCu);
    (void)call_pointer(game, free_it, {box});
}

void build_static_once(Game &game, u32 guard, u32 instance, u32 vtable) {
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    if (instance != 0u) put(game, instance, vtable);
    func_08B64494(game, guard);
}

u32 make_box(Game &game, u32 vtable, u32 object) {
    const u32 box = allocate(game, 0x10u);
    put(game, box + 4u, 1u);
    put(game, box + 8u, 1u);
    put(game, box + 0xCu, object);
    put(game, box, vtable);
    return box;
}

u32 make_record_24(Game &game) {
    const u32 object = allocate(game, 0x24u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    put(game, object + 0xCu, 0u);
    put(game, object, 0x08CD7080u);
    put_float(game, object + 0x1Cu, 1.0F);
    put8(game, object + 0x20u, 1u);
    put8(game, object + 0x14u, 0u);
    put8(game, object + 0x15u, 0u);
    put(game, object + 0x18u, 0u);
    return object;
}

u32 make_record_14(Game &game, u32 pair) {
    const u32 object = allocate(game, 0x14u);
    put(game, object, 0x08CD70B0u);
    put(game, object + 0xCu, 0u);
    put(game, object + 4u, 0u);
    put(game, object + 8u, 0u);
    func_08BDB33C(game, pair, object);
    return object;
}

} // namespace

// 0x0890BD30: see the file comment.
GT_FUNCTION(0x0890BD30u, func_0890BD30, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x100u);
    // 0x0890BD3C: this[0] = an 8-byte holder whose record func_08AF2ECC builds.
    const u32 holder = allocate(game, 8u);
    func_08AF2ECC(game, holder, 0u, 0u);
    put(game, self, holder);

    // 0x0890BD7C: this[4] = the static 0x08D769F0 behind the guard byte 0x08D769E8 (vtable 0x08CC56D8).
    build_static_once(game, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u);
    put(game, self + 4u, 0x08D769F0u);

    // 0x0890BDC8: this[8] and this[0xC] zero; this[0x10] = a 0xC-byte table holder; this[0x14] = the static
    // 0x08D769F4 behind the same guard byte 0x08D769E0 (vtable 0x08CC5708).
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    const u32 holder10 = allocate(game, 0xCu);
    func_08AF1FC0(game, holder10);
    put(game, self + 0x10u, holder10);
    build_static_once(game, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(game, self + 0x14u, 0x08D769F4u);

    // 0x0890BE38: this[0x18]/this[0x1C] zero, this[0x20] = a second 0xC-byte holder, then the guard expanded again
    // for this[0x24] = the static 0x08D769F4.
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    const u32 holder20 = allocate(game, 0xCu);
    func_08AF1FC0(game, holder20);
    put(game, self + 0x20u, holder20);
    build_static_once(game, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(game, self + 0x24u, 0x08D769F4u);

    // 0x0890BE9C: this[0x28] = a third 0xC-byte holder, this[0x2C] = the static again through a third expansion.
    const u32 holder28 = allocate(game, 0xCu);
    func_08AF1FC0(game, holder28);
    put(game, self + 0x28u, holder28);
    build_static_once(game, 0x08D769E0u, 0x08D769F4u, 0x08CC5708u);
    put(game, self + 0x2Cu, 0x08D769F4u);

    // 0x0890BEF0: the scalar members, then func_08AF11A0 on the table this[0x10] with handler 0x08CA1744.
    put(game, self + 0xE8u, 2u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x5Cu, 0u);
    put(game, self + 0xE0u, 0u);
    put8(game, self + 0xE4u, 0u);
    put_float(game, self + 0xECu, 1.0F);
    put(game, self + 0xFCu, 0u);
    put(game, self + 0x100u, 0u);
    func_08AF11A0(game, word(game, self + 0x10u), 0x08CA1744u);

    // 0x0890BF40: a 0x24-byte record registered in this[0x10] (mask 0x20, value 0, flags 1/1) through two temporary
    // shared_ptrs: +0xC0 carries the record with box 0x08CC5738 (func_08BDB484) and +0xC8 its counted copy.
    const u32 container10 = word(game, self + 0x10u);
    const u32 record6 = make_record_24(game);
    func_08BDB484(game, frame.at(0xC0u), record6);
    func_08BDB2C0(game, frame.at(0xC8u), frame.at(0xC0u));
    func_08AF188C(game, container10, frame.at(0xC8u), 0x20u, 0u, 1u, 1u);
    release_box(game, word(game, frame.at(0xCCu)));
    release_box(game, word(game, frame.at(0xC4u)));

    // 0x0890C084: a 0x18-byte record (func_08BDB2F4, vtable 0x08CD70E0) registered in this[0x10] (mask 8, value 0,
    // flags 1/1); box 0x08CC5780 at +0xB0, copy at +0xB8.
    const u32 record7 = allocate(game, 0x18u);
    func_08BDB2F4(game, record7, 0u, 0u);
    func_08BDB3C0(game, frame.at(0xB0u), record7);
    func_08BDB2C0(game, frame.at(0xB8u), frame.at(0xB0u));
    func_08AF188C(game, container10, frame.at(0xB8u), 8u, 0u, 1u, 1u);
    release_box(game, word(game, frame.at(0xBCu)));
    release_box(game, word(game, frame.at(0xB4u)));
    // 0x0890C1AC: the holder's bytes +0x311..+0x313 cleared, then func_08AF11A0 on this[0x20] with 0x08CA174C.
    func_08AF12B0(game, container10, 0u);
    func_08AF11A0(game, word(game, self + 0x20u), 0x08CA174Cu);

    // 0x0890C1D0: another 0x24-byte record, this time in this[0x20] (mask 0x20, value 0, flags 1/1); box 0x08CC5738
    // at +0xA0, copy at +0xA8.
    const u32 container20 = word(game, self + 0x20u);
    const u32 record8 = make_record_24(game);
    func_08BDB484(game, frame.at(0xA0u), record8);
    func_08BDB2C0(game, frame.at(0xA8u), frame.at(0xA0u));
    func_08AF188C(game, container20, frame.at(0xA8u), 0x20u, 0u, 1u, 1u);
    release_box(game, word(game, frame.at(0xACu)));
    release_box(game, word(game, frame.at(0xA4u)));

    // 0x0890C31C: a 0x28-byte record with vtable 0x08CD7068 (1.0 at +0x1C, 25.0 at +0x20, byte +0x24 = 0) in
    // this[0x20] (mask 0x20000, value 1, flags 1/1). Its box 0x08CC5750 is built by hand: pair +0x90, box +0x94,
    // the varargs hook func_08B8E380, the counted copy at +0x98.
    const u32 record9 = allocate(game, 0x28u);
    put(game, record9 + 0xCu, 0u);
    put(game, record9 + 8u, 0u);
    put_float(game, record9 + 0x1Cu, 1.0F);
    put_float(game, record9 + 0x20u, 25.0F);
    put(game, record9, 0x08CD7068u);
    put8(game, record9 + 0x14u, 0u);
    put8(game, record9 + 0x15u, 0u);
    put(game, record9 + 0x18u, 0u);
    put8(game, record9 + 0x24u, 0u);
    put(game, record9 + 4u, 0u);
    put(game, frame.at(0x90u), record9);
    put(game, frame.at(0x94u), make_box(game, 0x08CC5750u, record9));
    func_08B8E380(game, frame.at(0x94u), record9, record9, 1u);
    func_08BDB2C0(game, frame.at(0x98u), frame.at(0x90u));
    func_08AF188C(game, container20, frame.at(0x98u), 0x20000u, 1u, 1u, 1u);
    release_box(game, word(game, frame.at(0x9Cu)));
    release_box(game, word(game, frame.at(0x94u)));

    // 0x0890C4A8: a second 0x28-byte record, same vtable 0x08CD7068, floats 0xBB160000 / 0x3F7FFF00 / 25.0 and
    // byte +0x24 = 1, in this[0x20] (mask 0x40000, value 2, flags 0/0); pair +0x80, box 0x08CC5750 at +0x84,
    // copy at +0x88.
    const u32 record10 = allocate(game, 0x28u);
    put(game, record10 + 0xCu, 0u);
    put(game, record10 + 8u, 0u);
    put(game, record10 + 4u, 0u);
    put_float(game, record10 + 0x18u, std::bit_cast<float>(0xBB160000u));
    put_float(game, record10 + 0x1Cu, std::bit_cast<float>(0x3F7FFF00u));
    put_float(game, record10 + 0x20u, 25.0F);
    put(game, record10, 0x08CD7068u);
    put8(game, record10 + 0x24u, 1u);
    put8(game, record10 + 0x14u, 0u);
    put8(game, record10 + 0x15u, 0u);
    put(game, frame.at(0x80u), record10);
    put(game, frame.at(0x84u), make_box(game, 0x08CC5750u, record10));
    func_08B8E380(game, frame.at(0x84u), record10, record10, 1u);
    func_08BDB2C0(game, frame.at(0x88u), frame.at(0x80u));
    func_08AF188C(game, container20, frame.at(0x88u), 0x40000u, 2u, 0u, 0u);
    release_box(game, word(game, frame.at(0x8Cu)));
    release_box(game, word(game, frame.at(0x84u)));

    // 0x0890C63C: a 0x18-byte record (func_08BDB2F4 with both bytes zero) through func_08AF1B78 in this[0x20]
    // (mask 0x800, flags 1/1); box 0x08CC5780 at +0x70, copy at +0x78.
    const u32 record11 = allocate(game, 0x18u);
    func_08BDB2F4(game, record11, 0u, 0u);
    func_08BDB3C0(game, frame.at(0x70u), record11);
    func_08BDB2C0(game, frame.at(0x78u), frame.at(0x70u));
    func_08AF1B78(game, container20, frame.at(0x78u), 0x800u, 1u, 1u);
    release_box(game, word(game, frame.at(0x7Cu)));
    release_box(game, word(game, frame.at(0x74u)));

    // 0x0890C764: the same 0x18-byte record through func_08AF188C (mask 8, value 1, flags 1/1); box at +0x60,
    // copy at +0x68.
    const u32 record12 = allocate(game, 0x18u);
    func_08BDB2F4(game, record12, 0u, 0u);
    func_08BDB3C0(game, frame.at(0x60u), record12);
    func_08BDB2C0(game, frame.at(0x68u), frame.at(0x60u));
    func_08AF188C(game, container20, frame.at(0x68u), 8u, 1u, 1u, 1u);
    release_box(game, word(game, frame.at(0x6Cu)));
    release_box(game, word(game, frame.at(0x64u)));

    // 0x0890C890: a 0x20-byte record with vtable 0x08CD7098 (floats 0xBB160000 / 0x3F7FFF00, bytes +0x14/+0x15
    // zero) in this[0x20] (mask 1, value 2, flags 0/0); pair +0x50, box 0x08CC5768 at +0x54, copy at +0x58.
    const u32 record13 = allocate(game, 0x20u);
    put(game, record13 + 0xCu, 0u);
    put(game, record13 + 8u, 0u);
    put(game, record13 + 4u, 0u);
    put_float(game, record13 + 0x18u, std::bit_cast<float>(0xBB160000u));
    put_float(game, record13 + 0x1Cu, std::bit_cast<float>(0x3F7FFF00u));
    put(game, record13, 0x08CD7098u);
    put8(game, record13 + 0x14u, 0u);
    put8(game, record13 + 0x15u, 0u);
    put(game, frame.at(0x50u), record13);
    put(game, frame.at(0x54u), make_box(game, 0x08CC5768u, record13));
    func_08B8E380(game, frame.at(0x54u), record13, record13, 1u);
    func_08BDB2C0(game, frame.at(0x58u), frame.at(0x50u));
    func_08AF188C(game, container20, frame.at(0x58u), 1u, 2u, 0u, 0u);
    release_box(game, word(game, frame.at(0x5Cu)));
    release_box(game, word(game, frame.at(0x54u)));

    // 0x0890CA18: a 0x18-byte record (func_08BDB2F4 with bytes +0x14/+0x15 = 1) through func_08AF1B78 (mask 0x10,
    // flags 0/0); box at +0x40, copy at +0x48.
    const u32 record14 = allocate(game, 0x18u);
    func_08BDB2F4(game, record14, 1u, 1u);
    func_08BDB3C0(game, frame.at(0x40u), record14);
    func_08BDB2C0(game, frame.at(0x48u), frame.at(0x40u));
    func_08AF1B78(game, container20, frame.at(0x48u), 0x10u, 0u, 0u);
    release_box(game, word(game, frame.at(0x4Cu)));
    release_box(game, word(game, frame.at(0x44u)));

    // 0x0890CB40: a 0x14-byte record with vtable 0x08CD70B0 in this[0x20] (mask 0x10000, value 0, flags 1/1);
    // its box 0x08CC5798 (func_08BDB33C) at +0x30, copy at +0x38.
    const u32 record15 = make_record_14(game, frame.at(0x30u));
    func_08BDB2C0(game, frame.at(0x38u), frame.at(0x30u));
    func_08AF188C(game, container20, frame.at(0x38u), 0x10000u, 0u, 1u, 1u);
    release_box(game, word(game, frame.at(0x3Cu)));
    release_box(game, word(game, frame.at(0x34u)));

    // 0x0890CC70: the same 0x14-byte record through func_08AF1B78 (mask 0x400, flags 0/0); box at +0x20, copy at
    // +0x28. Then func_08AF12D0(this[0x20], 0, 1, 1).
    const u32 record16 = make_record_14(game, frame.at(0x20u));
    func_08BDB2C0(game, frame.at(0x28u), frame.at(0x20u));
    func_08AF1B78(game, container20, frame.at(0x28u), 0x400u, 0u, 0u);
    release_box(game, word(game, frame.at(0x2Cu)));
    release_box(game, word(game, frame.at(0x24u)));
    func_08AF12D0(game, container20, 0u, 1u, 1u);

    // 0x0890CDAC: the same 0x14-byte record through func_08AF1B78 (mask 0x2000, flags 0/0); box at +0x10, copy at
    // +0x18. Then func_08AF11A0 on this[0x28] with 0x08CA1754.
    const u32 record17 = make_record_14(game, frame.at(0x10u));
    func_08BDB2C0(game, frame.at(0x18u), frame.at(0x10u));
    func_08AF1B78(game, container20, frame.at(0x18u), 0x2000u, 0u, 0u);
    release_box(game, word(game, frame.at(0x1Cu)));
    release_box(game, word(game, frame.at(0x14u)));
    func_08AF11A0(game, word(game, self + 0x28u), 0x08CA1754u);

    // 0x0890CEE8: the same 0x14-byte record through func_08AF1B78 (mask 0x2000, flags 0/0) in this[0x28]; box at
    // the frame base +0x0, copy at +0x8. Then the holder's bytes cleared and the final pass func_0890B5A0(this).
    const u32 container28 = word(game, self + 0x28u);
    const u32 record18 = make_record_14(game, frame.at(0x0u));
    func_08BDB2C0(game, frame.at(0x8u), frame.at(0x0u));
    func_08AF1B78(game, container28, frame.at(0x8u), 0x2000u, 0u, 0u);
    release_box(game, word(game, frame.at(0xCu)));
    release_box(game, word(game, frame.at(0x4u)));
    func_08AF12B0(game, container28, 0u);
    func_0890B5A0(game, self);
}

} // namespace gt::game
