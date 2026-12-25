// Structured rewrites of functions from 08A32A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A32A14 {

using namespace gt::game::structured;

namespace {

// Releases the string held at text_slot: the header is 0xC bytes before the characters, and unless it is the shared empty one
// its count (data - 4) drops by one; with none left, the header is freed.
static void release_text_363(Runtime &rt, AllegrexContext &ctx, u32 text_slot, u32 scratch) {
    const u32 data = word(rt, text_slot);
    const u32 header = data - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (header == 0x08D74FD0u) return;
    const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Replaces the weakly counted handle at object + 0x38 with a new one from 0x08A76A94, retaining the new and releasing the old.
static void install_handle_363(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 handle = call(rt, ctx, 0x08A76A94u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);
}

} // namespace

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
void func_08A32A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = object + 0x408u;
    put(rt, member, 0u);
    put8(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, member + 4u, 0u);
    put(rt, member + 8u, 0u);
    give(ctx, object);
    tail_call(ctx, 0x08C1ABE0u, {member, 0u, argument(ctx, 1)});
}

// Clears the head of the object and the three words at +0x408, then continues in 0x08C1ABE0(object + 0x408, 0, argument 1).
void func_08A32BC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = object + 0x408u;
    put(rt, member, 0u);
    put8(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, member + 4u, 0u);
    put(rt, member + 8u, 0u);
    give(ctx, object);
    tail_call(ctx, 0x08C1ABE0u, {member, 0u, argument(ctx, 1)});
}

// Stores the seven fields of the record (argument 0) from arguments 1 to 7.
void func_08A33410(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    put(rt, record + 0x1Cu, argument(ctx, 7));
    put16(rt, record + 0x14u, argument(ctx, 1));
    put8(rt, record + 0x16u, argument(ctx, 2));
    put8(rt, record + 0x17u, argument(ctx, 3));
    put8(rt, record + 0x18u, argument(ctx, 4));
    put8(rt, record + 0x19u, argument(ctx, 5));
    put8(rt, record + 0x1Au, argument(ctx, 6));
}

// Copies the seven fields of the record (argument 0) into the out pointers in arguments 1 to 7.
void func_08A33430(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    put(rt, argument(ctx, 1), static_cast<u32>(s16_at(rt, record + 0x14u)));
    put(rt, argument(ctx, 2), u8_at(rt, record + 0x16u));
    put(rt, argument(ctx, 3), u8_at(rt, record + 0x17u));
    put(rt, argument(ctx, 4), u8_at(rt, record + 0x18u));
    put(rt, argument(ctx, 5), u8_at(rt, record + 0x19u));
    put(rt, argument(ctx, 6), u8_at(rt, record + 0x1Au));
    const u32 last = word(rt, record + 0x1Cu);
    put(rt, argument(ctx, 7), last);
    give(ctx, last);
}

// Builds a new 0x24-byte object, wraps it in a temporary smart pointer and assigns that to the holder in argument 0.
void func_08A34788(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A342CCu, {object});
    put(rt, frame.at(0u), object);
    call(rt, ctx, 0x08A76AB4u, {temporary, frame.at(0u)});
    if (holder != temporary) call(rt, ctx, guest::holder_reset, {holder, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
void func_08A34BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, object);
    const u32 set_text = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CACE80u, frame.at(1u)});
    call(rt, ctx, set_text, {object, text});
    release_text_363(rt, ctx, text, frame.at(0u));
    install_handle_363(rt, ctx, object);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A34788u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A3449Cu});
    call(rt, ctx, 0x08B87108u, {object, 0x08CACE88u, 0x08A34450u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CACE90u, 0x08A34404u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CACE98u, 0x08A347FCu, 0x08A347FCu});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CACEA0u, 0x08A348C0u, 0x08A348C0u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CACEACu, 0x08A349BCu, 0x08A349BCu});
}

// When the name in argument 1 differs from the string at 0x08CACEF4, forwards it and float argument 0 to the object at owner + 0x1C.
void func_08A34FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const float amount = float_argument(ctx, 0);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        if (call(rt, ctx, guest::strcmp, {name, 0x08CACEF4u}) == 0u) return;
        object = word(rt, owner + 0x1Cu);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    call(rt, ctx, 0x08A3A3E4u, {object, name}, {amount});
}

// Continues in 0x08A3A6FC with the object at argument 0 + 0x18.
void func_08A3533C(Runtime &rt, AllegrexContext &ctx) {
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, argument(ctx, 0) + 0x18u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
    }
    tail_call(ctx, 0x08A3A6FCu, {object});
}

// Constructor of the object in argument 0: base part, table 0x08CCE588, two members at +0x14 / +0x18, one at +0x1C, then 0 and 1.0.
void func_08A35594(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {object});
    const u32 first_member = object + 0x14u;
    put(rt, object, 0x08CCE588u);
    give(ctx, 0x08CCE588u);
    call(rt, ctx, 0x08A3AB20u, {first_member});
    call(rt, ctx, 0x08A3AB20u, {object + 0x18u});
    call(rt, ctx, 0x08A3A91Cu, {object + 0x1Cu, first_member});
    put_float(rt, object + 0x24u, 1.0f);
    put(rt, object + 0x20u, 0u);
}

// Only when argument 2 is 1: asks the object at *argument 3 (virtual +0x30) for a byte and hands it to a new object made from argument 1.
void func_08A356E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (argument(ctx, 2) != 1u) return;
    const u32 provider = word(rt, argument(ctx, 3));
    if (provider == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEB8u});
    const u32 value = call_virtual(rt, ctx, provider, 0x30u, {provider}) & 0xFFu;
    call(rt, ctx, 0x08A354ECu, {frame.at(0u), source});
    const u32 created = word(rt, frame.at(0u));
    if (created == 0u) call(rt, ctx, guest::null_object_check, {0x08CACF04u});
    call(rt, ctx, 0x08A352F4u, {created, value});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Continues in 0x08B48A74(object + 0x14, *argument 1, 0, -1).
void func_08A36E44(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B48A74u, {argument(ctx, 0) + 0x14u, word(rt, argument(ctx, 1)), 0u, 0xFFFFFFFFu});
}

// Sets up the object in argument 0: passes a text to its virtual +0x108, installs a new handle at +0x38 and registers its handlers.
void func_08A37258(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 table = word(rt, object);
    const u32 set_text = word(rt, table + 0x108u);
    give(ctx, table);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CAD0CCu, frame.at(1u)});
    call(rt, ctx, set_text, {object, text});
    release_text_363(rt, ctx, text, frame.at(0u));
    install_handle_363(rt, ctx, object);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A370FCu});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A36DD8u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAD100u, 0x08A37510u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAD108u, 0x08A37010u});
    call(rt, ctx, 0x08B87108u, {object, 0x08CAD110u, 0x08A373A4u});
}

} // namespace st_08A32A14
} // namespace gt::game

GT_DECOMP(0x08A32A14u, gt::game::st_08A32A14::func_08A32A14, gt::ReturnKind::Word);
GT_DECOMP(0x08A32BC8u, gt::game::st_08A32A14::func_08A32BC8, gt::ReturnKind::Word);
GT_DECOMP(0x08A33410u, gt::game::st_08A32A14::func_08A33410, gt::ReturnKind::Void);
GT_DECOMP(0x08A33430u, gt::game::st_08A32A14::func_08A33430, gt::ReturnKind::Word);
GT_DECOMP(0x08A34788u, gt::game::st_08A32A14::func_08A34788, gt::ReturnKind::Word);
GT_DECOMP(0x08A34BACu, gt::game::st_08A32A14::func_08A34BAC, gt::ReturnKind::Word);
GT_DECOMP(0x08A34FB8u, gt::game::st_08A32A14::func_08A34FB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3533Cu, gt::game::st_08A32A14::func_08A3533C, gt::ReturnKind::Word);
GT_DECOMP(0x08A35594u, gt::game::st_08A32A14::func_08A35594, gt::ReturnKind::Word);
GT_DECOMP(0x08A356E0u, gt::game::st_08A32A14::func_08A356E0, gt::ReturnKind::Word);
GT_DECOMP(0x08A36E44u, gt::game::st_08A32A14::func_08A36E44, gt::ReturnKind::Word);
GT_DECOMP(0x08A37258u, gt::game::st_08A32A14::func_08A37258, gt::ReturnKind::Word);
