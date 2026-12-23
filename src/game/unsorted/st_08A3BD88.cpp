// Structured rewrites of functions from 08A3BD88 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A3BD88 {

using namespace gt::game::structured;

namespace {

// Drops the reference that the string cell at `slot` holds: the text's count sits 4 bytes before the characters and its
// block 0xC before them. The shared empty string is left alone.
static void release_text_090(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 flag) {
    const u32 text = word(rt, slot);
    const u32 block = text - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {block, flag});
    }
}

} // namespace

// Runs 0x08A3A73C on the object that 0x08A3A9D0 finds for `context` (a1), with the string of the first of `argc` (a2)
// script arguments at `args` (a3), or with a default string when there are none.
void func_08A3BD88(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A3A9D0u, {holder, context});
    u32 object = word(rt, holder);
    if (argc <= 0) {
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        call(rt, ctx, 0x08A3A73Cu, {object, 0x08CAD66Cu, 0u});
    } else {
        const u32 value = word(rt, args);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 text = frame.at(8u);
        call_virtual(rt, ctx, value, 0xCu, {text, value});
        object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        call(rt, ctx, 0x08A3A73Cu, {object, word(rt, text), 0u});
        give(ctx, 0x08D74FD0u);
        release_text_090(rt, ctx, text, frame.at(0u));
    }
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Fills the holder `out` (a0) with a new list that has one string object for each item of the source kept in the
// current object (+0x14).
void func_08A3C544(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 current = frame.at(0xCu);
    call(rt, ctx, 0x08A3A9D0u, {current});
    const u32 object = word(rt, current);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u});
    const u32 source = word(rt, object + 0x14u);
    call(rt, ctx, guest::holder_destroy, {current});
    const s32 count = signed_of(call(rt, ctx, 0x08ABCA48u, {source}));
    const u32 list = frame.at(0x10u);
    call(rt, ctx, 0x08A98C1Cu, {list, static_cast<u32>(count)});
    if (count > 0) {
        const u32 text = frame.at(4u);
        const u32 entry = frame.at(8u);
        s32 index = 0;
        do {
            const u32 element = word(rt, word(rt, list) + 0x14u) + static_cast<u32>(index) * 4u;
            const u32 item = call(rt, ctx, 0x08ABCA74u, {source, static_cast<u32>(index)});
            ++index;
            call(rt, ctx, 0x08B85EB8u, {text, item, frame.at(1u)});
            call(rt, ctx, 0x08A6D2D4u, {entry, text});
            if (element != entry) call(rt, ctx, guest::holder_reset, {element, word(rt, entry)});
            call(rt, ctx, guest::holder_destroy, {entry});
            release_text_090(rt, ctx, text, frame.at(0u));
        } while (count != index);
    }
    give(ctx, out);
    if (out != list) call(rt, ctx, guest::holder_reset, {out, word(rt, list)});
    call(rt, ctx, guest::holder_destroy, {list});
}

// Passes a named value on to the current object: `tag` (a2, 1..4) says how many of the script objects in `payload`
// (a3: name, kind, byte, float) override the object's own kind, byte and float; a1 goes to 0x08A3A9D0.
void func_08A3C6B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 1);
    const u32 tag = argument(ctx, 2);
    const u32 payload = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    const u32 holder = frame.at(0xCu);
    const u32 name = frame.at(8u);
    put(rt, name, 0x08D74FD0u + 0xCu);  // the empty string
    call(rt, ctx, 0x08A3A9D0u, {holder, context, tag, payload});

    u32 object = word(rt, holder);
    const u32 first = object;
    if (object == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        object = word(rt, holder);
    }
    u32 kind = call(rt, ctx, 0x08A3A310u, {first});
    const u32 second = object;
    if (object == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        object = word(rt, holder);
    }
    u32 byte_value = call(rt, ctx, 0x08A3A318u, {second});
    if (object == 0u) {
        call(rt, ctx, guest::null_object_check, {0x08CAD544u});
        object = word(rt, holder);
    }
    float value = call_float(rt, ctx, 0x08A3A320u, {object});

    if (tag == 1u || tag == 2u || tag == 3u || tag == 4u) {
        if (tag == 4u) {
            const u32 source = word(rt, payload + 0xCu);
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
            const u32 table = word(rt, source);
            const u32 method = word(rt, table + 0x54u);
            give_pair(ctx, method, table);
            value = call_float(rt, ctx, method, {source});
        }
        if (tag == 3u || tag == 4u) {
            const u32 source = word(rt, payload + 8u);
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
            byte_value = call_virtual(rt, ctx, source, 0x30u, {source}) & 0xFFu;
        }
        if (tag != 1u) {
            const u32 source = word(rt, payload + 4u);
            if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
            kind = call_virtual(rt, ctx, source, 0x3Cu, {source});
        }
        const u32 member = word(rt, payload);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD518u});
        const u32 text = frame.at(4u);
        call_virtual(rt, ctx, member, 0xCu, {text, member});
        call(rt, ctx, 0x08B855E0u, {name, text});
        release_text_090(rt, ctx, text, frame.at(1u));
        const u32 target = word(rt, holder);
        if (target == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD544u}, {value});
        call(rt, ctx, 0x08A3A5BCu, {target, word(rt, name), kind, byte_value}, {value});
    }
    call(rt, ctx, guest::holder_destroy, {holder});
    release_text_090(rt, ctx, name, frame.at(0u));
}

// Stores in the holder `out` (a0) an object made from a string that 0x08B496C0 looks up; with `argc` (a1) of 2 or more
// the key is what virtual +0x3C of the script argument at `args` (a2) returns, otherwise 0.
void func_08A3D494(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    u32 key = 0u;
    if (argc >= 2) {
        const u32 value = word(rt, args);
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD7CCu});
        key = call_virtual(rt, ctx, value, 0x3Cu, {value, 0u});
    }
    const u32 found = call(rt, ctx, 0x08B496C0u, {word(rt, 0x08D69524u), key});
    const u32 text = frame.at(4u);
    const u32 result = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {text, found, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    give(ctx, 0x08D74FD0u);
    release_text_090(rt, ctx, text, frame.at(0u));
}

// With `argc` (a2) above 0: turns the string of the script argument at `args` (a3) into an object through 0x08A3D8B0
// (with a1) and 0x08A3D720, and stores it in the holder `out` (a0).
void func_08A3E250(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 value = word(rt, args);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD898u});
    const u32 text = frame.at(0xCu);
    call_virtual(rt, ctx, value, 0xCu, {text, value});
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x08A3D8B0u, {holder, context});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CAD8CCu});
    const u32 field_14 = word(rt, object + 0x14u);
    const u32 result = frame.at(8u);
    call(rt, ctx, 0x08A3D720u, {result, field_14, word(rt, text)});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {holder});
    give(ctx, 0x08D74FD0u);
    release_text_090(rt, ctx, text, frame.at(0u));
}

// Looks up the resource of the record that `record_slot` (a1) points to, keeps it at object+0x14 (a0) and sets the
// string at object+0x108 to the record's name, or to a fixed one when nothing was found.
void func_08A4094C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record_slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 record = word(rt, record_slot);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CADB50u});
    const u32 key = call(rt, ctx, 0x08A6BFFCu, {record});
    const u32 found = call(rt, ctx, 0x08B21938u, {key});
    put(rt, object + 0x14u, found);
    if (found != 0u) {
        record = word(rt, record_slot);
        if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CADB50u});
        const u32 text = frame.at(4u);
        call_virtual(rt, ctx, record, 0xCu, {text, record});
        call(rt, ctx, 0x08B855E0u, {object + 0x108u, text});
        give(ctx, 0x08D74FD0u);
        release_text_090(rt, ctx, text, frame.at(0u));
    } else {
        call(rt, ctx, 0x08B855E0u, {object + 0x108u, 0x08CF6848u});
    }
    call(rt, ctx, 0x08A3EC10u, {object});
}

// With `argc` (a2) above 0: stores in the holder `out` (a0) an integer object made from what 0x08A40F7C answers for the
// string of the script argument at `args` (a3).
void func_08A41BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (argc <= 0) return;
    const u32 current = frame.at(8u);
    call(rt, ctx, 0x08A40E90u, {current});
    const u32 object = word(rt, current);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBFCu});
    const u32 value = word(rt, args);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CADB98u});
    const u32 text = frame.at(4u);
    call_virtual(rt, ctx, value, 0xCu, {text, value});
    const u32 result = frame.at(0xCu);
    const u32 number = call(rt, ctx, 0x08A40F7Cu, {object, text});
    call(rt, ctx, guest::new_integer_object, {result, number});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    give(ctx, 0x08D74FD0u);
    release_text_090(rt, ctx, text, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {current});
}

// Stores in the holder `out` (a0) an object made from the string that 0x08B88F44 reads from the current object's +0x44.
void func_08A41F4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 current = frame.at(4u);
    call(rt, ctx, 0x08A40E90u, {current});
    const u32 object = word(rt, current);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBFCu});
    const u32 text = frame.at(8u);
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x08B88F44u, {text, object + 0x44u});
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    give(ctx, 0x08D74FD0u);
    release_text_090(rt, ctx, text, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {current});
}

// With `argc` (a2) above 0: stores in the holder `out` (a0) an object made from the string that 0x08A425E4 builds for
// the string of the script argument at `args` (a3).
void func_08A42E10(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 2));
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    if (argc <= 0) return;
    const u32 current = frame.at(8u);
    call(rt, ctx, 0x08A40E90u, {current});
    const u32 object = word(rt, current);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CADBFCu});
    const u32 value = word(rt, args);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CADB98u});
    const u32 key = frame.at(4u);
    call_virtual(rt, ctx, value, 0xCu, {key, value});
    const u32 text = frame.at(0xCu);
    const u32 result = frame.at(0x10u);
    call(rt, ctx, 0x08A425E4u, {text, object, key, 0u});
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    give(ctx, 0x08D70000u);  // the upper half of the empty string's address
    release_text_090(rt, ctx, text, frame.at(1u));
    release_text_090(rt, ctx, key, frame.at(0u));
    call(rt, ctx, guest::holder_destroy, {current});
}

// With `argc` (a1) above 0: asks 0x08B2A594 about the first script argument of `args` (a2) with a number (the second
// argument, or 0x3039) and, when it succeeds, stores the object built by 0x08A44D9C in the holder `out` (a0).
void func_08A4412C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const s32 argc = signed_of(argument(ctx, 1));
    const u32 args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (argc <= 0) return;
    u32 value = word(rt, args);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
    const u32 field_DC = call_virtual(rt, ctx, value, 0xDCu, {value, 0u});
    value = word(rt, args);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
    const u32 field_D8 = call_virtual(rt, ctx, value, 0xD8u, {value});
    const u32 converted = call(rt, ctx, 0x08B2A3B8u, {field_D8});
    const u32 block = call(rt, ctx, 0x08B2B5E0u, {converted});
    u32 number = 0x3039u;
    if (argc >= 2) {
        const u32 second = word(rt, args + 4u);
        if (second == 0u) call(rt, ctx, guest::null_object_check, {0x08CADD5Cu});
        number = call_virtual(rt, ctx, second, 0x3Cu, {second});
    }
    if (call(rt, ctx, 0x08B2A594u, {block, converted, field_DC, field_D8, number}) == 0u) return;
    const u32 result = frame.at(0u);
    call(rt, ctx, 0x08A44D9Cu, {result, block, converted, 1u});
    if (out != result) call(rt, ctx, guest::holder_reset, {out, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace st_08A3BD88
} // namespace gt::game

GT_DECOMP(0x08A3BD88u, gt::game::st_08A3BD88::func_08A3BD88, gt::ReturnKind::Word);
GT_DECOMP(0x08A3C544u, gt::game::st_08A3BD88::func_08A3C544, gt::ReturnKind::Word);
GT_DECOMP(0x08A3C6B8u, gt::game::st_08A3BD88::func_08A3C6B8, gt::ReturnKind::Word);
GT_DECOMP(0x08A3D494u, gt::game::st_08A3BD88::func_08A3D494, gt::ReturnKind::Word);
GT_DECOMP(0x08A3E250u, gt::game::st_08A3BD88::func_08A3E250, gt::ReturnKind::Word);
GT_DECOMP(0x08A4094Cu, gt::game::st_08A3BD88::func_08A4094C, gt::ReturnKind::Word);
GT_DECOMP(0x08A41BA8u, gt::game::st_08A3BD88::func_08A41BA8, gt::ReturnKind::Word);
GT_DECOMP(0x08A41F4Cu, gt::game::st_08A3BD88::func_08A41F4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A42E10u, gt::game::st_08A3BD88::func_08A42E10, gt::ReturnKind::Word);
GT_DECOMP(0x08A4412Cu, gt::game::st_08A3BD88::func_08A4412C, gt::ReturnKind::Word);
