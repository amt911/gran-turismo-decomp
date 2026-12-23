// Structured rewrites of functions from 08A74FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A74FB4 {

using namespace gt::game::structured;

namespace {

// Drops one use of the copy-on-write string whose characters are at `characters` (header 0xC bytes before them, count at
// characters - 4) and frees it after the last one. The shared empty string is left alone.
static void release_string_098(Runtime &rt, AllegrexContext &ctx, u32 characters, u32 allocator) {
    const u32 header = characters - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, allocator});
    }
}

// The release build's null check: reports the class name and goes on.
static void check_object_098(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
}

// Gives the object of a temporary holder to `destination` and destroys the temporary.
static void hand_over_098(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, guest::holder_reset, {destination, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

// Builds a text from the name of `source` between two fixed pieces (0x08CB0CF8, 0x08CB0D0C) and copies it into `object`.
// Returns `object`.
void func_08A74FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {text, source});
    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {text, 0x08CB0CF8u});
    const u32 name = call(rt, ctx, 0x08A5D454u, {source});
    const u32 after_name = call(rt, ctx, 0x08AABA8Cu, {stream, name});
    call(rt, ctx, 0x08AABA8Cu, {after_name, 0x08CB0D0Cu});
    const u32 characters = call(rt, ctx, 0x08AAB540u, {text});
    call(rt, ctx, 0x08B88F44u, {object, characters});
    release_string_098(rt, ctx, word(rt, text), frame.at(0u));
    give(ctx, object);
}

// Streams the names of all elements but the last of a vector of pointers (begin at +0, end at +4), with the separator at
// 0x08CB0DD0 between them, and applies that text to the last element. Does nothing with fewer than two elements.
void func_08A75DB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = word(rt, vector + 4u);
    const s32 count = signed_of(end - word(rt, vector)) >> 2;
    if (count < 2) {
        give(ctx, 0x08D70000u);
        return;
    }
    const u32 stream = frame.at(8u);
    put(rt, stream, 0x08D74FD0u + 0xCu);  // the empty string
    const s32 joined = count - 1;
    for (s32 index = 0;;) {
        const u32 element = word(rt, word(rt, vector) + index * 4u);
        call(rt, ctx, 0x08B89054u, {stream, element + 4u});
        if (++index == joined) break;
        call(rt, ctx, 0x08BEED1Cu, {stream, 0x08CB0DD0u, 2u});
    }
    const u32 last_end = word(rt, vector + 4u);
    const u32 result = frame.at(4u);
    call(rt, ctx, 0x08A69654u, {result, stream, 2u});  // a2 still holds the separator's length
    call(rt, ctx, 0x08A6A23Cu, {last_end - 4u, result});
    call(rt, ctx, 0x08A69D68u, {result});
    release_string_098(rt, ctx, word(rt, stream), frame.at(0u));
}

// Builds in `out` a holder of the object at +0x20 of what a lookup of `key` (through two temporaries) finds. Returns `out`.
void func_08A777CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x80u);
    const u32 key_slot = frame.at(0u);
    const u32 found = frame.at(4u);
    const u32 key_holder = frame.at(8u);
    const u32 lookup = frame.at(0xCu);
    call(rt, ctx, 0x08A941CCu, {found, key});
    call(rt, ctx, 0x08AA9960u, {lookup, found});
    put(rt, key_slot, key);
    call(rt, ctx, 0x08A76AACu, {key_holder, key_slot});
    call(rt, ctx, 0x08AAADC8u, {lookup, key_holder});
    const u32 object = word(rt, found);
    check_object_098(rt, ctx, object, 0x08CB0E7Cu);
    call(rt, ctx, 0x08A76ABCu, {out, object + 0x20u});
    call(rt, ctx, guest::holder_destroy, {key_holder});
    call(rt, ctx, 0x08AA96B4u, {lookup});
    call(rt, ctx, guest::holder_destroy, {found});
    give(ctx, out);
}

// Text substring into the holder `out`. Mode 0 copies the whole text of the object in `source`; mode 1 drops as many
// characters as virtual +0x3C of the object in `skip_source` says (empty text if that is all of them). Else returns 1.
void func_08A797A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 skip_source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 0u) {
        u32 object = word(rt, source);
        check_object_098(rt, ctx, object, 0x08CB0E38u);
        const u32 characters = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
        object = word(rt, source);
        check_object_098(rt, ctx, object, 0x08CB0E38u);
        const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
        const u32 temporary = frame.at(8u);
        call(rt, ctx, 0x08A950D0u, {temporary, characters, length, 0x10u});
        hand_over_098(rt, ctx, out, temporary);
        return;
    }
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    u32 object = word(rt, skip_source);
    check_object_098(rt, ctx, object, 0x08CB0E38u);
    const u32 skip = call_virtual(rt, ctx, object, 0x3Cu, {object});
    object = word(rt, source);
    check_object_098(rt, ctx, object, 0x08CB0E38u);
    if (skip < call_virtual(rt, ctx, object, 0xD8u, {object})) {
        object = word(rt, source);
        check_object_098(rt, ctx, object, 0x08CB0E38u);
        const u32 characters = call_virtual(rt, ctx, object, 0xDCu, {object, skip});
        object = word(rt, source);
        check_object_098(rt, ctx, object, 0x08CB0E38u);
        const u32 length = call_virtual(rt, ctx, object, 0xD8u, {object});
        const u32 temporary = frame.at(4u);
        call(rt, ctx, 0x08A950D0u, {temporary, characters, length - skip, 0x10u});
        hand_over_098(rt, ctx, out, temporary);
    } else {
        const u32 temporary = frame.at(0u);
        give(ctx, 0u);  // the failed `skip < length` test
        call(rt, ctx, 0x08A94CE8u, {temporary});
        hand_over_098(rt, ctx, out, temporary);
    }
}

// Looks `key` up in the object's cache (map at +0x10) and puts the cached value into the holder `result`. When there is
// none, makes it from the object in `source` and stores it in the cache, creating the map and the entry as needed.
void func_08A79DD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 result = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 map = word(rt, self + 0x10u);
    if (map == 0u) {
        const u32 temporary = frame.at(8u);
        call(rt, ctx, 0x08A76AA0u, {temporary});
        hand_over_098(rt, ctx, result, temporary);
    } else {
        const u32 node = call(rt, ctx, 0x08C25C78u, {map, key});
        if (word(rt, self + 0x10u) + 4u == node) {
            const u32 temporary = frame.at(0xCu);
            call(rt, ctx, 0x08A76AA0u, {temporary});
            hand_over_098(rt, ctx, result, temporary);
        } else {
            bool needs_copy = false;
            if (word(rt, node + 0x14u) != 0u) {
                const u32 cached = word(rt, node + 0x14u);
                check_object_098(rt, ctx, cached, 0x08CB0E38u);
                needs_copy = call_virtual(rt, ctx, cached, 0x28u, {cached}) != 0u;
            }
            if (needs_copy) {
                const u32 cached = word(rt, node + 0x14u);
                check_object_098(rt, ctx, cached, 0x08CB0E38u);
                const u32 temporary = frame.at(0x10u);
                call_virtual(rt, ctx, cached, 0x60u, {temporary, cached});
                hand_over_098(rt, ctx, result, temporary);
            } else if (result != node + 0x14u) {
                call(rt, ctx, guest::holder_reset, {result, word(rt, node + 0x14u)});
            }
        }
    }
    const u32 found = word(rt, result);
    give(ctx, found);
    if (found != 0u) return;
    u32 item = word(rt, source);
    if (item == 0u) return;
    if (word(rt, self + 0x10u) == 0u) {
        const u32 header = call(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
        const u32 end_node = header + 4u;
        put(rt, header + 0x10u, end_node);
        put(rt, header + 0x14u, 0u);
        put(rt, header + 4u, 0u);
        put(rt, header + 8u, 0u);
        put(rt, header + 0xCu, end_node);
        put(rt, self + 0x10u, header);
        item = word(rt, source);
    }
    check_object_098(rt, ctx, item, 0x08CB0E38u);
    const u32 fills_result = call_virtual(rt, ctx, item, 0xC8u, {item});
    item = word(rt, source);
    check_object_098(rt, ctx, item, 0x08CB0E38u);
    if (fills_result != 0u) {
        call_virtual(rt, ctx, item, 0xCCu, {item, result, 0u, 0u});
    } else {
        const u32 temporary = frame.at(4u);
        call_virtual(rt, ctx, item, 0x60u, {temporary, item});
        hand_over_098(rt, ctx, result, temporary);
    }
    const u32 cache = word(rt, self + 0x10u);
    const u32 hint = call(rt, ctx, 0x08C25AF4u, {cache, key});
    u32 node = hint;
    if (hint == cache + 4u || word(rt, key) < word(rt, hint + 0x10u)) {
        const u32 empty = frame.at(0u);
        const u32 entry = frame.at(0x14u);
        const u32 entry_value = frame.at(0x18u);
        call(rt, ctx, 0x08A76AA0u, {empty});
        call(rt, ctx, 0x08A6972Cu, {entry, key});
        call(rt, ctx, 0x08A76ABCu, {entry_value, empty});
        node = call(rt, ctx, 0x08C25E64u, {cache, hint, entry});
        call(rt, ctx, guest::holder_destroy, {entry_value});
        call(rt, ctx, 0x08A69D68u, {entry});
        call(rt, ctx, guest::holder_destroy, {empty});
    } else {
        give(ctx, 0u);  // the failed key comparison
    }
    if (node + 0x14u != result) call(rt, ctx, guest::holder_reset, {node + 0x14u, word(rt, result)});
}

// Builds a description text of `object` (its name, then "none" or what virtual +0xC of its member at +0x14 returns) and
// copies it into `result`. Returns `result`.
void func_08A7B770(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(8u);
    const u32 member_text = frame.at(4u);
    call(rt, ctx, 0x08AAB5DCu, {text, object});
    call(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12E0u});
    const u32 name = call(rt, ctx, 0x08A5D454u, {object});
    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {text, name});
    call(rt, ctx, 0x08AABA8Cu, {stream, 0x08CB12F0u});
    const u32 member = word(rt, object + 0x14u);
    if (member == 0u) {
        call(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12F4u});
    } else {
        call_virtual(rt, ctx, member, 0xCu, {member_text, member});
        call(rt, ctx, 0x08AAB710u, {text, member_text});
        release_string_098(rt, ctx, word(rt, member_text), frame.at(1u));
    }
    call(rt, ctx, 0x08AABA8Cu, {text, 0x08CB12FCu});
    const u32 characters = call(rt, ctx, 0x08AAB540u, {text});
    call(rt, ctx, 0x08B88F44u, {result, characters});
    release_string_098(rt, ctx, word(rt, text), frame.at(0u));
    give(ctx, result);
}

// Resolves a target (0x08A7C3A4) and sends it a pair through 0x08C2045C: mode 1 takes the first part from virtual +0x5C
// of the object in `source` and an empty second part; mode 2 takes the second part from `source` + 4.
void func_08A7C6D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 target_holder = frame.at(0x10u);
    call(rt, ctx, 0x08A7C3A4u, {target_holder, argument(ctx, 1), mode, source});
    if (mode == 1u) {
        const u32 target = word(rt, target_holder);
        check_object_098(rt, ctx, target, 0x08CB1360u);
        const u32 object = word(rt, source);
        check_object_098(rt, ctx, object, 0x08CB1350u);
        const u32 name = frame.at(0xCu);
        const u32 value = frame.at(8u);
        call_virtual(rt, ctx, object, 0x5Cu, {name, object});
        call(rt, ctx, 0x08A76AA0u, {value});
        call(rt, ctx, 0x08C2045Cu, {target, name, value});
        call(rt, ctx, guest::holder_destroy, {value});
        call(rt, ctx, 0x08A69D68u, {name});
    } else {
        give(ctx, 2u);  // the constant of the mode test
        if (mode == 2u) {
            const u32 target = word(rt, target_holder);
            check_object_098(rt, ctx, target, 0x08CB1360u);
            const u32 object = word(rt, source);
            check_object_098(rt, ctx, object, 0x08CB1350u);
            const u32 name = frame.at(4u);
            const u32 value = frame.at(0u);
            call_virtual(rt, ctx, object, 0x5Cu, {name, object});
            call(rt, ctx, 0x08A76ABCu, {value, source + 4u});
            call(rt, ctx, 0x08C2045Cu, {target, name, value});
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, 0x08A69D68u, {name});
        }
    }
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Resolves a target (0x08A7C3A4) and applies a value to it: mode 1 hands `source` itself to 0x08A7CCB8; mode 2 hands the
// name (virtual +0x5C) of the object in `source` and the value at `source` + 4 to 0x08A7CB20.
void func_08A7CD30(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 target_holder = frame.at(0xCu);
    call(rt, ctx, 0x08A7C3A4u, {target_holder, argument(ctx, 1), mode, source});
    if (mode == 1u) {
        const u32 target = word(rt, target_holder);
        const u32 value = frame.at(8u);
        check_object_098(rt, ctx, target, 0x08CB1360u);
        call(rt, ctx, 0x08A92548u, {value, source});
        call(rt, ctx, 0x08A7CCB8u, {target, value});
        call(rt, ctx, guest::holder_destroy, {value});
    } else {
        give(ctx, 2u);  // the constant of the mode test
        if (mode == 2u) {
            const u32 target = word(rt, target_holder);
            check_object_098(rt, ctx, target, 0x08CB1360u);
            const u32 object = word(rt, source);
            check_object_098(rt, ctx, object, 0x08CB1350u);
            const u32 name = frame.at(4u);
            const u32 value = frame.at(0u);
            call_virtual(rt, ctx, object, 0x5Cu, {name, object});
            call(rt, ctx, 0x08A92548u, {value, source + 4u});
            call(rt, ctx, 0x08A7CB20u, {target, name, value});
            call(rt, ctx, guest::holder_destroy, {value});
            call(rt, ctx, 0x08A69D68u, {name});
        }
    }
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

} // namespace st_08A74FB4
} // namespace gt::game

GT_DECOMP(0x08A74FB4u, gt::game::st_08A74FB4::func_08A74FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08A75DB8u, gt::game::st_08A74FB4::func_08A75DB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A777CCu, gt::game::st_08A74FB4::func_08A777CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A797A0u, gt::game::st_08A74FB4::func_08A797A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A79DD4u, gt::game::st_08A74FB4::func_08A79DD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A7B770u, gt::game::st_08A74FB4::func_08A7B770, gt::ReturnKind::Word);
GT_DECOMP(0x08A7C6D4u, gt::game::st_08A74FB4::func_08A7C6D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A7CD30u, gt::game::st_08A74FB4::func_08A7CD30, gt::ReturnKind::Word);
