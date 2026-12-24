// Structured rewrites of functions from 08830998 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08830998 {

using namespace gt::game::structured;

namespace {

// Drops the reference a string holds (its header is 0xC bytes before the text); the shared empty string has none.
static void release_string_304(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) {
        give(ctx, 0x08D74FD0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

// With a positive count (a2), stores in the holder a0 an integer object made from the target of a1 (through 0x0885EE58)
// and the value that the virtual +0x3C of the object in *a3 gives.
void func_08830998(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 2), source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 made_holder = frame.at(0u), handle_holder = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 inner = call(rt, ctx, 0x088294D0u, {handle});
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    const u32 target = call(rt, ctx, 0x0885EE58u, {inner});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    const u32 chosen = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 value = call(rt, ctx, 0x08893684u, {target, chosen});
    call(rt, ctx, guest::new_integer_object, {made_holder, value});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
}

// Copies the buffer that the chain of getters after a1 describes into a new object stored in the holder a0; with no
// buffer the holder gets the object 0x08A76AAC builds from 0x08CF6ED8.
void func_08830A78(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 empty_holder = frame.at(0u), handle_holder = frame.at(4u), result_holder = frame.at(8u);
    call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
    if (word(rt, handle_holder) == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    const u32 root = call(rt, ctx, 0x08B0979Cu);
    const u32 record = call(rt, ctx, 0x08B0980Cu, {root});
    const u32 size = call(rt, ctx, 0x08B089D4u, {record});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {size});
    call(rt, ctx, guest::memset, {buffer, 0u, size});
    const u32 data = word(rt, record);
    if (data != 0u) {
        call(rt, ctx, guest::memcpy, {buffer, data, size});
        call(rt, ctx, 0x08A44D9Cu, {result_holder, buffer, size, 1u});
        if (destination != result_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, result_holder)});
        call(rt, ctx, guest::holder_destroy, {result_holder});
    } else {
        call(rt, ctx, guest::free, {buffer});
        call(rt, ctx, 0x08A76AACu, {empty_holder, 0x08CF6ED8u});
        if (destination != empty_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, empty_holder)});
        call(rt, ctx, guest::holder_destroy, {empty_holder});
    }
}

// With a positive count (a2), stores in the holder a0 an integer object holding the word at +0x7C of what 0x088DF13C
// finds for the value of a1 and the virtual +0x3C of the object in *a3.
void func_088313DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 2), source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 made_holder = frame.at(0u), handle_holder = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 inner = call(rt, ctx, 0x088294D0u, {handle});
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    const u32 target = call(rt, ctx, 0x0885EDECu, {inner});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    const u32 key = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 entry = call(rt, ctx, 0x088DF13Cu, {target, key});
    call(rt, ctx, guest::new_integer_object, {made_holder, word(rt, entry + 0x7Cu)});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
}

// Accessor of the flag byte at +0x624 of the target of a1: with a2 > 0 it is set from the virtual +0x3C of the object in
// *a3, otherwise the holder a0 gets it as an integer object (0 or 1).
void func_08833EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 mode = argument(ctx, 2), source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(mode) > 0) {
        const u32 handle_holder = frame.at(8u);
        call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
        const u32 handle = word(rt, handle_holder);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
        const u32 inner = call(rt, ctx, 0x088294D0u, {handle});
        const u32 target = call(rt, ctx, 0x0885EDF8u, {inner});
        call(rt, ctx, guest::holder_destroy, {handle_holder});
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
        const u32 flag = call_virtual(rt, ctx, object, 0x3Cu, {object}) != 0u ? 1u : 0u;
        put8(rt, target + 0x624u, flag);
        give(ctx, flag);
    } else {
        const u32 made_holder = frame.at(0u), handle_holder = frame.at(4u);
        call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
        const u32 handle = word(rt, handle_holder);
        if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
        const u32 inner = call(rt, ctx, 0x088294D0u, {handle});
        const u32 target = call(rt, ctx, 0x0885EDF8u, {inner});
        call(rt, ctx, guest::holder_destroy, {handle_holder});
        call(rt, ctx, guest::new_integer_object, {made_holder, u8_at(rt, target + 0x624u) != 0u ? 1u : 0u});
        if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
        call(rt, ctx, guest::holder_destroy, {made_holder});
    }
}

// With a positive count (a2), stores in the holder a0 a bool object made from the target of a1 (through 0x0885EDEC)
// and the value that the virtual +0x3C of the object in *a3 gives.
void func_088344F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 count = argument(ctx, 2), source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (signed_of(count) <= 0) return;
    const u32 made_holder = frame.at(0u), handle_holder = frame.at(4u);
    call(rt, ctx, 0x088297A8u, {handle_holder, argument(ctx, 1)});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2F8u});
    const u32 inner = call(rt, ctx, 0x088294D0u, {handle});
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    const u32 target = call(rt, ctx, 0x0885EDECu, {inner});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9A2B4u});
    const u32 chosen = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 value = call(rt, ctx, 0x088D6958u, {target, chosen});
    call(rt, ctx, guest::new_bool_object, {made_holder, value});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
}

// Runs 0x08A105B8 on the object a0, then clears its word at +0x78 if bit 0x200 of the flags at +0x60 is set.
void func_08835300(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A105B8u, {object});
    const u32 flag = word(rt, object + 0x60u) & 0x200u;
    if (flag != 0u) put(rt, object + 0x78u, 0u);
    give(ctx, flag);
}

// Stores in the holder a0 a new list object with one long object appended for every 64-bit id that 0x08930F8C reports
// for the target of a1; ids with all bits set are skipped.
void func_0883976C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    GuestFrame frame(ctx, 0x220u);
    const u32 item_holder = frame.at(0u), handle_holder = frame.at(4u), list_holder = frame.at(8u);
    const u32 ids = frame.at(0x10u), ids_end = frame.at(0x1F0u);
    call(rt, ctx, 0x08838FBCu, {handle_holder, argument(ctx, 1)});
    const u32 handle = word(rt, handle_holder);
    if (handle == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BBF8u});
    const u32 key = call(rt, ctx, 0x08838DC4u, {handle});
    call(rt, ctx, guest::holder_destroy, {handle_holder});
    call(rt, ctx, 0x08A98A70u, {list_holder});
    if (call(rt, ctx, 0x08930F8Cu, {key, ids}) != 0u) {
        for (u32 id = ids; id != ids_end; id += 8u) {
            const u32 low = word(rt, id), high = word(rt, id + 4u);
            if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) continue;
            const u32 list = word(rt, list_holder);
            if (list == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BC1Cu});
            const u32 elements = list + 0x14u;
            call(rt, ctx, guest::new_long_object, {item_holder, 0u, low, high});
            u32 end = word(rt, elements + 4u);
            if (end == word(rt, elements + 8u)) {
                call(rt, ctx, 0x08B8A03Cu, {elements, end, item_holder});
            } else {
                if (end != 0u) {
                    call(rt, ctx, 0x08A76ABCu, {end, item_holder});
                    end = word(rt, elements + 4u);
                }
                put(rt, elements + 4u, end + 4u);
            }
            call(rt, ctx, guest::holder_destroy, {item_holder});
        }
    }
    if (destination != list_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, list_holder)});
    call(rt, ctx, guest::holder_destroy, {list_holder});
}

// Asks 0x0883B6D4 for a pair of words about a0 / a1 and passes the first one to 0x0892C880.
void func_0883B820(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x0883B6D4u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x0892C880u, {word(rt, frame.at(0u))});
}

// With a1 > 0, stores in the holder a0 an integer object (0 or 1) telling whether the record looked up for the key of a2
// answers 0x08932988 with a nonzero value.
void func_0883C758(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0), count = argument(ctx, 1), owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1A0u);
    if (signed_of(count) <= 0) return;
    const u32 made_holder = frame.at(0u), query = frame.at(8u);
    call(rt, ctx, 0x0893600Cu, {query, count});
    const u64 key = call_wide(rt, ctx, 0x0883B848u, {owner});
    call(rt, ctx, 0x08935B10u, {query, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32)});
    const u32 found = call(rt, ctx, 0x08932988u, {query});
    call(rt, ctx, guest::new_integer_object, {made_holder, found != 0u ? 1u : 0u});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
    call(rt, ctx, 0x08932448u, {query});
}

// With a1 > 0, stores in the holder a0 the object 0x08A6D2D4 builds from a text of the record looked up for the key of a2.
void func_0883D648(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0), count = argument(ctx, 1), owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1B0u);
    if (signed_of(count) <= 0) return;
    const u32 scratch = frame.at(0u), text = frame.at(4u), made_holder = frame.at(8u), query = frame.at(0x10u);
    call(rt, ctx, 0x0893600Cu, {query, count});
    const u64 key = call_wide(rt, ctx, 0x0883B848u, {owner});
    call(rt, ctx, 0x08935B10u, {query, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32)});
    const u32 characters = call(rt, ctx, 0x08936184u, {query});
    call(rt, ctx, 0x08B85EB8u, {text, characters, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {made_holder, text});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
    release_string_304(rt, ctx, word(rt, text), scratch);
    call(rt, ctx, 0x08932448u, {query});
}

// With a1 >= 2, stores in the holder a0 an integer object with what 0x08935EC4 answers, for the record of the key of a2,
// about the value of the virtual +0x3C of the object at a2+4.
void func_0883D73C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0), count = argument(ctx, 1), owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1A0u);
    if (signed_of(count) < 2) return;
    const u32 made_holder = frame.at(0u), query = frame.at(8u);
    call(rt, ctx, 0x0893600Cu, {query, 0u});
    const u64 key = call_wide(rt, ctx, 0x0883B848u, {owner});
    call(rt, ctx, 0x08935B10u, {query, 0u, static_cast<u32>(key), static_cast<u32>(key >> 32)});
    const u32 object = word(rt, owner + 4u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 member = call_virtual(rt, ctx, object, 0x3Cu, {object});
    const u32 value = call(rt, ctx, 0x08935EC4u, {query, member});
    call(rt, ctx, guest::new_integer_object, {made_holder, value});
    if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
    call(rt, ctx, guest::holder_destroy, {made_holder});
    call(rt, ctx, 0x08932448u, {query});
}

// With a1 > 0, stores in the holder a0 a long object read from the object in *a2: from its virtual +0x50, or, when it is
// an instance of the class 0x08A6BF34 names, from the string its virtual +0xC writes (parsed by 0x08930308).
void func_0883E9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0), count = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (signed_of(count) <= 0) return;
    const u32 checked = word(rt, source);
    if (checked == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    const u32 type = call(rt, ctx, 0x08A6BF34u);
    const u32 matches = call(rt, ctx, guest::isInstanceOf, {checked, type});
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9BD48u});
    if (matches == 0u) {
        const u32 made_holder = frame.at(8u);
        const u32 low = call_virtual(rt, ctx, object, 0x50u, {object});
        const u32 high = given_high(ctx);
        call(rt, ctx, guest::new_long_object, {made_holder, 0u, low, high});
        if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
        call(rt, ctx, guest::holder_destroy, {made_holder});
    } else {
        const u32 scratch = frame.at(0u), made_holder = frame.at(4u), text = frame.at(0xCu);
        call_virtual(rt, ctx, object, 0xCu, {text, object});
        const u64 number = call_wide(rt, ctx, 0x08930308u, {word(rt, text)});
        call(rt, ctx, guest::new_long_object, {made_holder, 0u, static_cast<u32>(number), static_cast<u32>(number >> 32)});
        if (destination != made_holder) call(rt, ctx, guest::holder_reset, {destination, word(rt, made_holder)});
        call(rt, ctx, guest::holder_destroy, {made_holder});
        release_string_304(rt, ctx, word(rt, text), scratch);
    }
}

} // namespace st_08830998
} // namespace gt::game

GT_DECOMP(0x08830998u, gt::game::st_08830998::func_08830998, gt::ReturnKind::Word);
GT_DECOMP(0x08830A78u, gt::game::st_08830998::func_08830A78, gt::ReturnKind::Word);
GT_DECOMP(0x088313DCu, gt::game::st_08830998::func_088313DC, gt::ReturnKind::Word);
GT_DECOMP(0x08833EB8u, gt::game::st_08830998::func_08833EB8, gt::ReturnKind::Word);
GT_DECOMP(0x088344F4u, gt::game::st_08830998::func_088344F4, gt::ReturnKind::Word);
GT_DECOMP(0x08835300u, gt::game::st_08830998::func_08835300, gt::ReturnKind::Word);
GT_DECOMP(0x0883976Cu, gt::game::st_08830998::func_0883976C, gt::ReturnKind::Word);
GT_DECOMP(0x0883B820u, gt::game::st_08830998::func_0883B820, gt::ReturnKind::Word);
GT_DECOMP(0x0883C758u, gt::game::st_08830998::func_0883C758, gt::ReturnKind::Word);
GT_DECOMP(0x0883D648u, gt::game::st_08830998::func_0883D648, gt::ReturnKind::Word);
GT_DECOMP(0x0883D73Cu, gt::game::st_08830998::func_0883D73C, gt::ReturnKind::Word);
GT_DECOMP(0x0883E9A8u, gt::game::st_08830998::func_0883E9A8, gt::ReturnKind::Word);
