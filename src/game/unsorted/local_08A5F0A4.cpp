// Functions that share the helpers of this file.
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
    Frame frame(game, 0x160u);
    const u32 scratch = frame.at(0x4u);
    const u32 rebuild = word(game, word(game, owner) + 0x108u);
    func_08B85EB8(game, scratch, spec.tag, frame.at(0x1u));
    call_address(game, rebuild, {owner, scratch});

    const u32 built = word(game, scratch);
    const u32 block = built - 0xCu;
    if (block != 0x08D74FD0u) {
        const u32 cleanup = func_08B60804(game, built - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(cleanup) <= 0) func_08B8542C(game, block);
    }

    const u32 replacement = func_08A76A94(game);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);

    const u32 previous = word(game, owner + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);

    put(game, owner + 0x38u, replacement);
    func_08B8850C(game, owner, 0x08CF6F14u, spec.setup_a);
    func_08B8A004(game, owner, 0x08CF6F24u, spec.setup_b);
    func_08B878E8(game, owner, spec.tag_c, spec.setup_c, spec.setup_c);

    const u32 table_copy = frame.at(0x8u);
    copy_table(game, table_copy, spec.table);

    u32 pointer = word(game, table_copy);
    u32 result = word(game, pointer);
    if (result != word(game, 0x08CF6FDCu)) {
        u32 argument = frame.at(0xCu);
        u32 next = frame.at(0x14u);
        do {
            call_address(game, spec.visit, {owner, pointer, argument});
            pointer = word(game, next);
            argument += 0xCu;
            result = word(game, pointer);
            next += 0xCu;
        } while (result != word(game, 0x08CF6FDCu));
    }
    return result;
}

} // namespace

// Rebuilds the owner's table and runs the 0x08C1F298 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A5F0A4u, func_08A5F0A4, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB00E8u, 0x08A5E0C8u, 0x08A5DD38u, 0x08A5D8E0u, 0x08CB00F0u, 0x08C8EA94u, 0x08C1F298u});
}

// Rebuilds the owner's table and runs the 0x08C1F4C8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A608E4u, func_08A608E4, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB0160u, 0x08A5FC4Cu, 0x08A5F8F0u, 0x08A5F50Cu, 0x08CB0168u, 0x08C8EBE8u, 0x08C1F4C8u});
}

// Rebuilds the owner's table and runs the 0x08C24E6C visitor over each entry until the sentinel.
GT_FUNCTION(0x08A7414Cu, func_08A7414C, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB0C10u, 0x08A7350Cu, 0x08A73208u, 0x08A72E4Cu, 0x08CB0C18u, 0x08C8EEC4u, 0x08C24E6Cu});
}

// Rebuilds the owner's table and runs the 0x08C29AD8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A841F4u, func_08A841F4, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB16F4u, 0x08A83340u, 0x08A82FB0u, 0x08A82C30u, 0x08CB16FCu, 0x08C8F1F8u, 0x08C29AD8u});
}

// Rebuilds the owner's table and runs the 0x08C2A294 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A86910u, func_08A86910, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB1884u, 0x08A85CDCu, 0x08A85980u, 0x08A855E0u, 0x08CB1888u, 0x08C8F394u, 0x08C2A294u});
}

// Rebuilds the owner's table and runs the 0x08C2D750 visitor over each entry until the sentinel.
GT_FUNCTION(0x08A96EC0u, func_08A96EC0, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB2250u, 0x08A96280u, 0x08A95F7Cu, 0x08A95BC0u, 0x08CB2258u, 0x08C8F830u, 0x08C2D750u});
}

// Rebuilds the owner's table and runs the 0x08C377C8 visitor over each entry until the sentinel.
GT_FUNCTION(0x08AB102Cu, func_08AB102C, Word, (Game &game, Ptr<Object_08808D54> owner)) {
    return owner_rebuild(game, owner, {0x08CB3AE0u, 0x08AB03ECu, 0x08AB00E8u, 0x08AAFD0Cu, 0x08CB3AE8u, 0x08C90018u, 0x08C377C8u});
}

} // namespace gt::game
