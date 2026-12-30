// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

struct OwnerRebuild {
    u32 tag;     // a1 of 0x08B85EB8
    u32 setup_a; // 0x08B8850C(owner, 0x08CF6F14, setup_a)
    u32 setup_b; // 0x08B8A004(owner, 0x08CF6F24, setup_b)
    u32 setup_c; // 0x08B878E8(owner, tag_c, setup_c, setup_c)
    u32 tag_c;
    u32 table;   // the 0x138-byte table copied into the frame
    u32 visit;   // the per-entry callback
};

void copy_table(Game &game, u32 destination, u32 source) {
    const u32 end = source + 0x130u;
    do {
        const u32 first = word(game, source);
        const u32 second = word(game, source + 0x4u);
        const u32 third = word(game, source + 0x8u);
        const u32 fourth = word(game, source + 0xCu);
        put(game, destination, first);
        put(game, destination + 0x4u, second);
        put(game, destination + 0x8u, third);
        put(game, destination + 0xCu, fourth);
        source += 0x10u;
        destination += 0x10u;
    } while (source != end);
    const u32 tail_second = word(game, source + 0x4u);
    const u32 tail_first = word(game, source);
    put(game, destination + 0x4u, tail_second);
    put(game, destination, tail_first);
}

// Rebuilds the owner's table in the frame, replaces its +0x38 word, and visits each 0xC-byte entry until the sentinel.
// Returns the word in v0 at the end: the sentinel entry that ended the scan.
u32 owner_rebuild(Game &game, u32 owner, const OwnerRebuild &spec) {
    GT_FRAME(0x160u);
    const u32 scratch = frame.at(0x4u);
    const u32 rebuild = word(game, word(game, owner) + 0x108u);
    String_from_text(game, scratch, spec.tag, frame.at(0x1u));
    call_address(game, rebuild, {owner, scratch});

    const u32 built = word(game, scratch);
    const u32 block = built - 0xCu;
    if (block != &g_empty_string_sentinel) {
        const u32 cleanup = exchange_and_add(game, built - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(cleanup) <= 0) String_free_block(game, block);
    }

    const u32 replacement = hObject_the_class(game);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);

    const u32 previous = word(game, owner + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);

    put(game, owner + 0x38u, replacement);
    register_method_by_symbol(game, owner, &g_method_symbol, spec.setup_a);
    register_value_member_with_pair(game, owner, table_member_registrations, spec.setup_b);
    register_attribute(game, owner, spec.tag_c, spec.setup_c, spec.setup_c);

    GT_LOCAL(u32, table_copy, 8u);
    copy_table(game, address_of(table_copy), spec.table);

    u32 pointer = table_copy;
    u32 result = word(game, pointer);
    if (result != g_empty_symbol) {
        u32 argument = frame.at(0xCu);
        u32 next = frame.at(0x14u);
        do {
            call_address(game, spec.visit, {owner, pointer, argument});
            pointer = word(game, next);
            argument += 0xCu;
            result = word(game, pointer);
            next += 0xCu;
        } while (result != g_empty_symbol);
    }
    return result;
}

} // namespace

// Rebuilds the owner's table and runs the 0x08C1F298 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A5F0A4u, hULong_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB00E8, 0x08A5E0C8u, 0x08A5DD38u, 0x08A5D8E0u, text_08CB00F0, data_hulong_member_table, 0x08C1F298u});
}

// Rebuilds the owner's table and runs the 0x08C1F4C8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A608E4u, hUInt_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB0160, 0x08A5FC4Cu, 0x08A5F8F0u, 0x08A5F50Cu, text_08CB0168, data_huint_member_table, 0x08C1F4C8u});
}

// Rebuilds the owner's table and runs the 0x08C24E6C visitor over each entry until the sentinel.
GT_FUNCTION(0x08A7414Cu, hShort_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB0C10, 0x08A7350Cu, 0x08A73208u, 0x08A72E4Cu, text_08CB0C18, data_hshort_member_table, 0x08C24E6Cu});
}

// Rebuilds the owner's table and runs the 0x08C29AD8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A841F4u, hLong_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB16F4, 0x08A83340u, 0x08A82FB0u, 0x08A82C30u, text_08CB16FC, data_hlong_member_table, 0x08C29AD8u});
}

// Rebuilds the owner's table and runs the 0x08C2A294 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A86910u, hInt_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB1884, 0x08A85CDCu, 0x08A85980u, 0x08A855E0u, text_08CB1888, data_hint_member_table, 0x08C2A294u});
}

// Rebuilds the owner's table and runs the 0x08C2D750 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A96EC0u, hByte_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB2250, 0x08A96280u, 0x08A95F7Cu, 0x08A95BC0u, text_08CB2258, data_hbyte_member_table, 0x08C2D750u});
}

// Rebuilds the owner's table and runs the 0x08C377C8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08AB102Cu, hUShort_register_members, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {text_08CB3AE0, 0x08AB03ECu, 0x08AB00E8u, 0x08AAFD0Cu, text_08CB3AE8, data_hushort_member_table, 0x08C377C8u});
}

} // namespace gt::game
