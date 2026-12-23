// Structured rewrites of functions from 08A7FA70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7FA70 {

using namespace gt::game::structured;

namespace {

// Drops one use of the shared text at `text` (header 0xC bytes before it); the static empty text is never freed.
static void release_text_099(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmptyText = 0x08D74FD0u;
    const u32 header = text - 0xCu;
    give(ctx, kEmptyText);
    if (header == kEmptyText) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

// Common start of the class setups: virtual +0x108 of `object` runs on the text `name`, then +0x38 takes a new weak reference
// to what 0x08A76A94 returns. `stack` is the caller's frame: +0 and +1 are scratch bytes, +4 holds the text.
static void replace_field_38_099(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name, u32 stack) {
    const u32 text = stack + 4u;
    const u32 table = word(rt, object);
    give(ctx, table);
    const u32 method = word(rt, table + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, name, stack + 1u});
    call(rt, ctx, method, {object, text});
    release_text_099(rt, ctx, word(rt, text), stack);
    const u32 found = call(rt, ctx, 0x08A76A94u);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, found);
}

} // namespace

// Builds a value from the record 0x08A9DD14 finds and the argument a1, and hands the resulting text to 0x08B88F44 on the
// object a0. Returns the object.
void func_08A7FA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 record_holder = frame.at(0x8u);
    const u32 builder = frame.at(0xCu);
    const u32 value_holder = frame.at(0x10u);

    call(rt, ctx, 0x08AAB5DCu, {builder, source});
    call(rt, ctx, 0x08A9DD14u, {record_holder});
    const u32 record = word(rt, record_holder);
    if (record == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1348u});
    const u32 value = call(rt, ctx, 0x08A9BC30u, {record});
    call(rt, ctx, 0x08A7C0F0u, {value_holder, value});
    call(rt, ctx, guest::holder_destroy, {record_holder});

    const u32 stream = call(rt, ctx, 0x08AABA8Cu, {builder, 0x08CB14A8u});
    call(rt, ctx, 0x08A7F8E8u, {text, source, word(rt, value_holder), 0x08CB14B4u});
    const u32 appended = call(rt, ctx, 0x08AAB710u, {stream, text});
    call(rt, ctx, 0x08AABA8Cu, {appended, 0x08CB14B8u});
    release_text_099(rt, ctx, word(rt, text), frame.at(0x1u));

    const u32 result = call(rt, ctx, 0x08AAB540u, {builder});
    call(rt, ctx, 0x08B88F44u, {object, result});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    release_text_099(rt, ctx, word(rt, builder), frame.at(0x0u));
    give(ctx, object);
}

// Script method on the holder a0 with a2 arguments: with none, copies the object's +0x14 holder into a0; with one (a3),
// calls the object's virtual +0xE8 on it. Any other count answers 1.
void func_08A80BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) {
        const u32 holder = frame.at(0x4u);
        call(rt, ctx, 0x08A80BACu, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1538u});
        give(ctx, object + 0x14u);
        if (object + 0x14u != self) call(rt, ctx, guest::holder_reset, {self, word(rt, object + 0x14u)});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (count != 1u) return;
    const u32 holder = frame.at(0x0u);
    call(rt, ctx, 0x08A80BACu, {holder});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB1538u});
    call_virtual(rt, ctx, object, 0xE8u, {object, value});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Creates a function node (vtable 0x08CD4658, code 0x08A80F14), wraps it in a second object and registers it on a0 under
// the name at 0x08CB15EC. Returns a0.
void func_08A812D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 name = frame.at(0x0u);
    const u32 holder = frame.at(0x4u);
    call(rt, ctx, 0x08A69B3Cu, {name, 0x08CB15ECu});
    const u32 node = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A86BDCu, {node, name});
    put(rt, node, 0x08CD4658u);
    put(rt, node + 0x14u, 0x08A80F14u);
    give(ctx, 0x08A80F14u);
    const u32 wrapper = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A86FA8u, {wrapper, node});
    put(rt, holder, wrapper);
    call(rt, ctx, 0x08A76AB4u, {self, holder});
    call(rt, ctx, 0x08A69D68u, {name});
    give(ctx, self);
}

// Looks up (a1, a2) and, when the result is held and found in the map at a1+0x14, copies the entry's two holders into the
// object of the holder a0. Returns a0.
void func_08A8207C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 created = frame.at(0x0u);
    const u32 found = frame.at(0x4u);
    call(rt, ctx, 0x08A983D8u, {object, 0x08CF6ED8u});
    call(rt, ctx, 0x08A818A0u, {found, list, key});
    if (word(rt, found) != 0u) {
        const u32 entry = call(rt, ctx, 0x08C29370u, {list + 0x14u, found});
        if (list + 0x18u != entry) {
            call(rt, ctx, 0x08A98C1Cu, {created, 2u});
            if (object != created) call(rt, ctx, guest::holder_reset, {object, word(rt, created)});
            call(rt, ctx, guest::holder_destroy, {created});
            u32 target = word(rt, word(rt, object) + 0x14u);
            if (target != entry + 0x10u) {
                call(rt, ctx, guest::holder_reset, {target, word(rt, entry + 0x10u)});
                target = word(rt, word(rt, object) + 0x14u);
            }
            if (target + 4u != entry + 0x14u) {
                call(rt, ctx, guest::holder_reset, {target + 4u, word(rt, entry + 0x14u)});
            }
        }
    }
    call(rt, ctx, guest::holder_destroy, {found});
    give(ctx, object);
}

// Class setup of the object a0: refreshes its +0x38 and registers its properties and methods by name.
void func_08A823E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_field_38_099(rt, ctx, object, 0x08CB1628u, frame.at(0x0u));
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A81508u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A81548u});
    static constexpr u32 kMethods[][2] = {
        {0x08CB162Cu, 0x08A81838u}, {0x08CB1634u, 0x08A81F34u}, {0x08CB163Cu, 0x08A815B8u},
        {0x08CB1644u, 0x08A82014u}, {0x08CB164Cu, 0x08A82170u}, {0x08CB1654u, 0x08A81E4Cu},
    };
    for (const auto &method : kMethods) {
        call(rt, ctx, 0x08B87108u, {object, method[0], method[1]});
    }
    call(rt, ctx, 0x08B8D51Cu, {object, 0x08CB165Cu, 0x08A8163Cu, 0u});
}

// Class setup of the object a0: refreshes its +0x38 and registers two members, each described by a pair of words.
void func_08A87558(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x4u);
    const u32 table = word(rt, object);
    give(ctx, table);
    const u32 method = word(rt, table + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB194Cu, frame.at(0x1u)});
    call(rt, ctx, method, {object, text});
    release_text_099(rt, ctx, word(rt, text), frame.at(0x0u));
    const u32 found = call(rt, ctx, 0x08A76A94u);
    if (found != 0u) call(rt, ctx, guest::object_retain_weak, {found});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});

    const u32 first_low = word(rt, 0x08C8F4F4u), first_high = word(rt, 0x08C8F4F8u);
    put(rt, object + 0x38u, found);
    put(rt, frame.at(0x10u), first_low);
    put(rt, frame.at(0x14u), first_high);
    give(ctx, 0x08C94000u);
    call(rt, ctx, 0x08C2A53Cu, {object, 0x08CF6FC0u, frame.at(0x10u), first_low, first_high});

    const u32 second_high = word(rt, 0x08C8F4F0u), second_low = word(rt, 0x08C8F4ECu);
    put(rt, frame.at(0x8u), second_low);
    put(rt, frame.at(0xCu), second_high);
    give(ctx, 0x08C8F4ECu);
    call(rt, ctx, 0x08C2A53Cu, {object, 0x08CF6F9Cu, frame.at(0x8u), second_low, second_high});
}

// Native method: asks the object *a3 twice for its virtual +0x54, combines the second answer with the float at a0+0x14
// through 0x08B6728C and stores the result as a new float object in the holder a1.
void func_08A882A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 descriptor = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 object_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const u32 result = frame.at(0x0u);

    u32 object = word(rt, object_holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    u32 table = word(rt, object);
    u32 method = word(rt, table + 0x54u);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {object});

    object = word(rt, object_holder);
    const float base = float_at(rt, descriptor + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    table = word(rt, object);
    method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    const float asked = call_float(rt, ctx, method, {object});
    const float combined = call_float(rt, ctx, 0x08B6728Cu, {}, {base, asked});

    call(rt, ctx, guest::new_float_object, {result}, {combined});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Native method: stores in the holder a1 a new bool, "float at a0+0x14 <= what the object *a3 returns from virtual +0x54".
void func_08A886C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 object_holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 result = frame.at(0x0u);

    const u32 object = word(rt, object_holder);
    const float limit = float_at(rt, self + 0x14u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB195Cu});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x54u);
    give_pair(ctx, method, table);
    const float asked = call_float(rt, ctx, method, {object});

    call(rt, ctx, guest::new_bool_object, {result, limit <= asked ? 1u : 0u});
    if (destination != result) call(rt, ctx, guest::holder_reset, {destination, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
}

// Class setup of the object a0: refreshes its +0x38, registers accessors, then registers each 0xC-byte entry (name and two
// words) of a stack copy of the table at 0x08C8F518 until the name starts with the end word at 0x08CF6FDC.
void func_08A889E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x120u);
    replace_field_38_099(rt, ctx, object, 0x08CB19CCu, frame.at(0x0u));
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A889A0u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A87DC4u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB19D4u, 0x08A8781Cu, 0x08A8781Cu});

    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) {
        put(rt, frame.at(0x8u + offset), word(rt, 0x08C8F518u + offset));
    }
    u32 entry = frame.at(0x8u);
    u32 name = word(rt, entry);
    u32 end_word = word(rt, 0x08CF6FDCu);
    u32 first_word = word(rt, name);
    while (first_word != end_word) {
        call(rt, ctx, 0x08C2A7B8u, {object, name, entry + 4u});
        entry += 0xCu;
        name = word(rt, entry);
        end_word = word(rt, 0x08CF6FDCu);
        first_word = word(rt, name);
    }
    give(ctx, first_word);
}

// Destructor of the object a0: stops the handle at +0x138 (flag +0x144), destroys the member at +0x20, releases the text at
// +0x1C and runs the base destructor 0x08A72308.
void func_08A89308(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCF110u);
    give(ctx, 0x08CCF110u);
    call(rt, ctx, 0x08A88DA4u, {self});
    const u32 owns_handle = u8_at(rt, self + 0x144u);
    give(ctx, owns_handle);
    if (owns_handle != 0u) {
        const u32 handle = word(rt, self + 0x138u);
        give(ctx, handle);
        if (handle != 0u) call(rt, ctx, 0x08B61FC0u, {handle});
    }
    call(rt, ctx, 0x08B0C808u, {self + 0x20u});
    release_text_099(rt, ctx, word(rt, self + 0x1Cu), frame.at(0x0u));
    call(rt, ctx, 0x08A72308u, {self});
}

// Allocates a 0x148-byte object, constructs it with a1 and hands it to 0x08A71E10 for the holder a0.
void func_08A8956C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = frame.at(0x0u);
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0x148u, 4u});
    call(rt, ctx, 0x08A89448u, {block, source});
    put(rt, holder, block);
    call(rt, ctx, 0x08A71E10u, {self, holder});
}

// Class setup of the object a0: refreshes its +0x38 and registers its properties and accessors.
void func_08A89B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    replace_field_38_099(rt, ctx, object, 0x08CB1B08u, frame.at(0x0u));
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A89E08u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A8A034u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB1B14u, 0x08A89C9Cu, 0x08A89F5Cu});
}

} // namespace st_08A7FA70
} // namespace gt::game

GT_DECOMP(0x08A7FA70u, gt::game::st_08A7FA70::func_08A7FA70, gt::ReturnKind::Word);
GT_DECOMP(0x08A80BECu, gt::game::st_08A7FA70::func_08A80BEC, gt::ReturnKind::Word);
GT_DECOMP(0x08A812D4u, gt::game::st_08A7FA70::func_08A812D4, gt::ReturnKind::Word);
GT_DECOMP(0x08A8207Cu, gt::game::st_08A7FA70::func_08A8207C, gt::ReturnKind::Word);
GT_DECOMP(0x08A823E4u, gt::game::st_08A7FA70::func_08A823E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A87558u, gt::game::st_08A7FA70::func_08A87558, gt::ReturnKind::Word);
GT_DECOMP(0x08A882A0u, gt::game::st_08A7FA70::func_08A882A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A886C8u, gt::game::st_08A7FA70::func_08A886C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A889E4u, gt::game::st_08A7FA70::func_08A889E4, gt::ReturnKind::Word);
GT_DECOMP(0x08A89308u, gt::game::st_08A7FA70::func_08A89308, gt::ReturnKind::Word);
GT_DECOMP(0x08A8956Cu, gt::game::st_08A7FA70::func_08A8956C, gt::ReturnKind::Word);
GT_DECOMP(0x08A89B78u, gt::game::st_08A7FA70::func_08A89B78, gt::ReturnKind::Word);
