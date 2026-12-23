// Structured rewrites of functions from 089EBB1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EBB1C {

using namespace gt::game::structured;

namespace {

// The empty string's block: a string holds a pointer to its characters, 0xC bytes into its block (reference count at +8).
static constexpr u32 kEmptyStringBlock_353 = 0x08D74FD0u;

// Drops one reference of the string whose characters are at `text` and frees its block when that was the last one.
static void release_string_353(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 block = text - 0xCu;
    if (block == kEmptyStringBlock_353) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

// Mode 0: `make` builds a string from the object of a new holder and `destination` takes it. Mode 1: `store` gets that object
// and a string made from `text`. Any other mode does nothing and returns 1.
static void access_property_353(Runtime &rt, AllegrexContext &ctx, u32 make, u32 store) {
    const u32 destination = argument(ctx, 0), mode = argument(ctx, 2), text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 built = frame.at(0x0u), holder = frame.at(0x4u), value = frame.at(0x8u);
    if (mode == 0u) {
        call(rt, ctx, 0x089E5E50u, {holder});
        const u32 held = word(rt, holder);
        if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A10u, held});
        call(rt, ctx, make, {built, held});
        if (destination != built) call(rt, ctx, guest::holder_reset, {destination, word(rt, built)});
        call(rt, ctx, guest::holder_destroy, {built});
        call(rt, ctx, guest::holder_destroy, {holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    call(rt, ctx, 0x089E5E50u, {holder});
    call(rt, ctx, 0x08A76ABCu, {value, text});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08CA7A10u});
    call(rt, ctx, store, {held, value});
    call(rt, ctx, guest::holder_destroy, {value});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Calls the object's virtual +0x108 with the string `name`, swaps the weak reference at +0x38 for what `create` returns and
// registers the two handlers on the object.
static void rebuild_child_353(Runtime &rt, AllegrexContext &ctx, u32 name, u32 create, u32 first_handler, u32 second_handler) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 label = frame.at(0x4u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {label, name, frame.at(0x1u)});
    call_pointer(rt, ctx, method, {self, label});
    const u32 text = word(rt, label);
    give(ctx, kEmptyStringBlock_353);
    release_string_353(rt, ctx, text, frame.at(0x0u));
    const u32 child = call(rt, ctx, create);
    if (child != 0u) call(rt, ctx, guest::object_retain_weak, {child});
    const u32 previous = word(rt, self + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, self + 0x38u, child);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, first_handler});
    call(rt, ctx, 0x08B8A004u, {self, 0x08CF6F24u, second_handler});
}

} // namespace

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4D5C, mode 1 writes through 0x089EBB00.
void func_089EBB1C(Runtime &rt, AllegrexContext &ctx) {
    access_property_353(rt, ctx, 0x089E4D5Cu, 0x089EBB00u);
}

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4D88, mode 1 writes through 0x089EBC08.
void func_089EBC24(Runtime &rt, AllegrexContext &ctx) {
    access_property_353(rt, ctx, 0x089E4D88u, 0x089EBC08u);
}

// Property accessor (destination string, -, mode, text): mode 0 reads through 0x089E4DB4, mode 1 writes through 0x089EBD10.
void func_089EBD2C(Runtime &rt, AllegrexContext &ctx) {
    access_property_353(rt, ctx, 0x089E4DB4u, 0x089EBD10u);
}

// Destructor of `self`: frees the vector at +0x14, releases the holder at +0x10 and the strings at +8 and +4, then the base.
void func_089ECE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCFA30u);
    give(ctx, 0x08CCFA30u);
    call(rt, ctx, 0x089EC798u, {self});
    call(rt, ctx, 0x08C0A850u, {word(rt, self + 0x14u), word(rt, self + 0x18u), frame.at(0x2u)});
    const u32 begin = word(rt, self + 0x14u);
    const u32 size = static_cast<u32>(signed_of(word(rt, self + 0x1Cu) - begin) >> 2) * 4u;
    give(ctx, begin);
    if (begin != 0u) {
        call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        call(rt, ctx, guest::holder_destroy, {self + 0x10u});
    } else {
        call(rt, ctx, guest::holder_destroy, {self + 0x10u, size, 4u});
    }
    release_string_353(rt, ctx, word(rt, self + 0x8u), frame.at(0x1u));
    const u32 text = word(rt, self + 0x4u);
    const u32 block = text - 0xCu;
    give(ctx, text);
    if (block == kEmptyStringBlock_353) {
        call(rt, ctx, 0x08B64654u, {self, 0xFFFFFFFFu});
    } else if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) {
        call(rt, ctx, 0x08B64654u, {self, frame.at(0x0u)});
    } else {
        call(rt, ctx, 0x08B8542Cu, {block, frame.at(0x0u)});
        call(rt, ctx, 0x08B64654u, {self});
    }
}

// Sets the float at self+0x258 to 1 and copies 0x804 bytes from `source` to self+0x264, between 0x08B34880 and 0x08B34B1C on 0x08CF587C.
void func_089EDA30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 end = source + 0x800u;
    u32 last_word = 0u, last_fourth = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34880u, {0x08CF587Cu});
        put_float(rt, self + 0x258u, 1.0f);
        u32 from = source;
        u32 to = self + 0x264u;
        do {
            const u32 first = word(rt, from);
            const u32 second = word(rt, from + 4u);
            const u32 third = word(rt, from + 8u);
            last_fourth = word(rt, from + 0xCu);
            put(rt, to, first);
            put(rt, to + 4u, second);
            put(rt, to + 8u, third);
            put(rt, to + 0xCu, last_fourth);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        last_word = word(rt, from);
        put(rt, to, last_word);
    }
    give(ctx, last_word);
    tail_call(ctx, 0x08B34B1Cu, {0x08CF587Cu, last_fourth, end});
}

// Refreshes the holder at object+0x240 from a string built by 0x089E4C14 and clears bit 7 of the flags at +0x60.
void func_089EFEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 built = frame.at(0x0u);
    call(rt, ctx, 0x08B855E0u, {object + 0x238u});
    call(rt, ctx, 0x089E4C14u, {built, 0x08CF6ED8u});
    const u32 holder = object + 0x240u;
    if (holder != built) call(rt, ctx, guest::holder_reset, {holder, word(rt, built)});
    call(rt, ctx, guest::holder_destroy, {built});
    const u32 flags = with_bit_field(word(rt, object + 0x60u), 0u, 7u, 1u);
    put(rt, object + 0x60u, flags);
    give(ctx, flags);
}

// (target, object): lets the object's virtual +8 fill a request on the stack, formats it with 0x089ECF44 and hands the text to 0x089EFEB4.
void func_089F0450(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 text = frame.at(0x4u);
    const u32 value = frame.at(0x8u);
    const u32 request = frame.at(0xCu);
    const u32 table = word(rt, object);
    const u32 empty_text = kEmptyStringBlock_353 + 0xCu;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), empty_text);
    put(rt, value, empty_text);
    put(rt, request, 0x08CCD9D8u);
    put(rt, frame.at(0x18u), value);
    call_pointer(rt, ctx, word(rt, table + 8u), {object, request, table});
    const u32 request_text = word(rt, frame.at(0x10u));
    give(ctx, 0x08CCD990u);
    put(rt, request, 0x08CCD990u);
    release_string_353(rt, ctx, request_text, frame.at(0x2u));
    call(rt, ctx, 0x089ECF44u, {text, object, value});
    call(rt, ctx, 0x089EFEB4u, {target, text});
    const u32 formatted = word(rt, text);
    give(ctx, formatted);
    release_string_353(rt, ctx, formatted, frame.at(0x1u));
    const u32 filled = word(rt, value);
    give(ctx, filled);
    release_string_353(rt, ctx, filled, frame.at(0x0u));
}

// Rebuilds the child of `self` (string 0x08CA8058, factory 0x089FD934, handlers 0x089F1468 and 0x089F15E4).
void func_089F0F5C(Runtime &rt, AllegrexContext &ctx) {
    rebuild_child_353(rt, ctx, 0x08CA8058u, 0x089FD934u, 0x089F1468u, 0x089F15E4u);
}

// Destructor of `self`: destroys the range at +0x20, frees its storage, releases the holder at +0x1C and runs 0x089FDE00.
void func_089F10A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CBA5F8u);
    give(ctx, 0x08CBA5F8u);
    call(rt, ctx, 0x08B856B0u, {word(rt, self + 0x20u), word(rt, self + 0x24u), frame.at(0x0u)});
    const u32 begin = word(rt, self + 0x20u);
    const u32 size = static_cast<u32>(signed_of(word(rt, self + 0x28u) - begin) >> 2) * 4u;
    give(ctx, begin);
    if (begin != 0u) {
        call(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
        call(rt, ctx, guest::holder_destroy, {self + 0x1Cu});
    } else {
        call(rt, ctx, guest::holder_destroy, {self + 0x1Cu, size, 4u});
    }
    call(rt, ctx, 0x089FDE00u, {self});
}

// Rebuilds the child of `self` (string 0x08CA82D8, factory 0x089FEDFC, handlers 0x089F59B8 and 0x089F5660).
void func_089F57A8(Runtime &rt, AllegrexContext &ctx) {
    rebuild_child_353(rt, ctx, 0x08CA82D8u, 0x089FEDFCu, 0x089F59B8u, 0x089F5660u);
}

// Rebuilds the child of `self` (string 0x08CA8358, factory 0x089FEDFC, handlers 0x089F600C and 0x089F5CB4).
void func_089F5DFC(Runtime &rt, AllegrexContext &ctx) {
    rebuild_child_353(rt, ctx, 0x08CA8358u, 0x089FEDFCu, 0x089F600Cu, 0x089F5CB4u);
}

// Runs 0x08A105B8 on `self` and, when bit 9 of its flags at +0x60 is set, clears the word at +0x78.
void func_089F65F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A105B8u, {self});
    const u32 flag = word(rt, self + 0x60u) & 0x200u;
    give(ctx, flag);
    if (flag != 0u) put(rt, self + 0x78u, 0u);
}

} // namespace st_089EBB1C
} // namespace gt::game

GT_DECOMP(0x089EBB1Cu, gt::game::st_089EBB1C::func_089EBB1C, gt::ReturnKind::Word);
GT_DECOMP(0x089EBC24u, gt::game::st_089EBB1C::func_089EBC24, gt::ReturnKind::Word);
GT_DECOMP(0x089EBD2Cu, gt::game::st_089EBB1C::func_089EBD2C, gt::ReturnKind::Word);
GT_DECOMP(0x089ECE50u, gt::game::st_089EBB1C::func_089ECE50, gt::ReturnKind::Word);
GT_DECOMP(0x089EDA30u, gt::game::st_089EBB1C::func_089EDA30, gt::ReturnKind::Word);
GT_DECOMP(0x089EFEB4u, gt::game::st_089EBB1C::func_089EFEB4, gt::ReturnKind::Word);
GT_DECOMP(0x089F0450u, gt::game::st_089EBB1C::func_089F0450, gt::ReturnKind::Word);
GT_DECOMP(0x089F0F5Cu, gt::game::st_089EBB1C::func_089F0F5C, gt::ReturnKind::Word);
GT_DECOMP(0x089F10A0u, gt::game::st_089EBB1C::func_089F10A0, gt::ReturnKind::Word);
GT_DECOMP(0x089F57A8u, gt::game::st_089EBB1C::func_089F57A8, gt::ReturnKind::Word);
GT_DECOMP(0x089F5DFCu, gt::game::st_089EBB1C::func_089F5DFC, gt::ReturnKind::Word);
GT_DECOMP(0x089F65F0u, gt::game::st_089EBB1C::func_089F65F0, gt::ReturnKind::Word);
