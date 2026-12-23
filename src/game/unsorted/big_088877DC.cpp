// 0x088877DC: decompiled by hand from `tools/disasm` as structured C (see the comments at each block). Verified by the
// synthetic gate with the hand-built corpus config/synth_corpus/088877DC.txt and/or the shapes in config/synth_shapes.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <algorithm>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088877DC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call with the argument registers set as the original's `jal` leaves them (a0-a3, t0-t3 in order) and the
// floats in $f12..; afterwards v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_args(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_args(rt, ctx, target, arguments).v0;
}

class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- 0x088877DC -------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the object whose +4 table holds the records (16-byte entries between +0x20 and +0x24), a2 =
// the source whose vtable answers per index (0x18, 0x1C, 0x20, 0x24) and its count (slot +8). The element array holds
// {pointer, control block} pairs of 8 bytes; the control block has the use count at +4 and the weak count at +8, and its
// vtable's slots +8 / +0xC dispose and destroy it.

// One reference count of a control block, as the `ll` / `sc` pair leaves it: the old value in the answer, v0 = 1 (the
// value the delay slot of the retry branch stores).
u32 drop_count(Runtime &rt, AllegrexContext &ctx, u32 at) {
    const u32 old = word(rt, at);
    put(rt, at, old - 1u);
    ctx.gpr[2] = 1u;
    return old;
}
void add_count(Runtime &rt, AllegrexContext &ctx, u32 at) {
    put(rt, at, word(rt, at) + 1u);
    ctx.gpr[2] = 1u;
}
// The inlined release of one reference: the count at +4 falling from one runs the block's vtable slot +8 and the weak
// count at +8 falling from one then slot +0xC (the table is re-read each time). Every path leaves v0 = 1 unless a
// virtual call answered.
void release_block(Runtime &rt, AllegrexContext &ctx, u32 block) {
    if (block == 0u) return;
    if (drop_count(rt, ctx, block + 4u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, block) + 8u), {block});
    if (drop_count(rt, ctx, block + 8u) != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, block) + 0xCu), {block});
}
// The pair swap: the pointer word is stored by the caller, then the block at `slot` changes — a reference is added to
// the new block unless it is the stored one, the old block released, the new one stored, and the temporary's own
// reference dropped. v0 is left as the counts and the calls leave it.
void move_block(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 new_block) {
    const u32 old = word(rt, slot);
    ctx.gpr[2] = old;  // v0 on the way out when both blocks are the same (null) one
    if (new_block != old) {
        if (new_block != 0u) add_count(rt, ctx, new_block + 4u);
        if (old != 0u) release_block(rt, ctx, old);
        put(rt, slot, new_block);
    }
    release_block(rt, ctx, new_block);
}
// The source's per-element answers: 0x1C, 0x20 and 0x24 of its vtable.
u32 source_at(Runtime &rt, AllegrexContext &ctx, u32 source, u32 offset, u32 index) {
    return call_indirect(rt, ctx, word(rt, word(rt, source) + offset), {source, index});
}

void func_088877DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = ctx.gpr[4];
    const u32 table_owner = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x70u);
    u32 count = 0u;      // s6
    bool sized = false;  // the source named a non-empty record table
    if (source != 0u) {
        const u32 table = word(rt, table_owner + 4u);
        const s32 records = (static_cast<s32>(word(rt, table + 0x24u)) - static_cast<s32>(word(rt, table + 0x20u))) >> 4;
        if (records != 0) {
            count = call_indirect(rt, ctx, word(rt, word(rt, source) + 8u), {source});
            put(rt, frame.at(0u), 0u);  // the temporary pair 0x08BA82A8 fills in and 0x088875CC releases
            put(rt, frame.at(4u), 0u);
            const s32 available =
                (static_cast<s32>(word(rt, container + 0xCu)) - static_cast<s32>(word(rt, container + 8u))) >> 3;
            if (static_cast<u32>(count) < static_cast<u32>(available)) {
                // Room enough: keep the first `count` elements and destroy the rest in place.
                call(rt, ctx, 0x08BA7B0Cu,
                     {container + 8u, word(rt, container + 8u) + count * 8u, word(rt, container + 0xCu)});
            } else {
                // Not enough: 0x08BA82A8 rebuilds the array, leaving its old pair at the frame for 0x088875CC.
                call(rt, ctx, 0x08BA82A8u,
                     {container + 8u, word(rt, container + 0xCu), count - static_cast<u32>(available), frame.at(0u)});
            }
            call(rt, ctx, 0x088875CCu, {frame.at(0u)});
            sized = true;
        }
    }
    if (!sized) {
        // No source or no records: destroy every element and drop the "once" object.
        call(rt, ctx, 0x08BA7B0Cu, {container + 8u, word(rt, container + 8u), word(rt, container + 0xCu)});
        const u32 block = word(rt, container + 0x1Cu);
        put(rt, container + 0x18u, 0u);
        put(rt, container + 0x1Cu, 0u);
        release_block(rt, ctx, block);
        return;
    }

    // Every element still holding a pointer is dropped (its control block released), while the source is asked about
    // each index for its side effects.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 first = source_at(rt, ctx, source, 0x1Cu, index);
            const u32 second = source_at(rt, ctx, source, 0x20u, index);
            const u32 element = word(rt, container + 8u) + index * 8u;
            if (word(rt, element) == 0u) continue;
            // The element is dropped when the source has no first / second answer for it, else when the first answer's
            // own slot 0x24 says so.
            bool drop = true;
            if (second != 0u && first != 0u) {
                if (call_indirect(rt, ctx, word(rt, word(rt, first) + 0x24u), {first}) == 0u) drop = false;
            }
            const u32 block = word(rt, element + 4u);
            if (!drop) continue;
            put(rt, element, 0u);
            put(rt, element + 4u, 0u);
            release_block(rt, ctx, block);
        }
    }
    // The second walk: which elements still hold a pointer (s4), and whether the source has elements at all (s5).
    bool no_pointers = true;
    bool source_has_elements = true;
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            if (word(rt, word(rt, container + 8u) + index * 8u) != 0u) no_pointers = false;
            const u32 first = source_at(rt, ctx, source, 0x1Cu, index);
            const u32 second = source_at(rt, ctx, source, 0x20u, index);
            if (second != 0u && first != 0u) source_has_elements = false;
        }
    }

    // The "once" object: dropped when nothing uses it any more, rebuilt through the maker when the source has
    // elements, and always told about the source.
    u32 once = word(rt, container + 0x18u);
    if (once != 0u && no_pointers) {
        const u32 block = word(rt, container + 0x1Cu);
        put(rt, container + 0x18u, 0u);
        put(rt, container + 0x1Cu, 0u);
        release_block(rt, ctx, block);
        once = 0u;
    }
    if (!source_has_elements) {
        if (once == 0u) {
            const u32 maker = word(rt, container + 0x20u);
            call_indirect(rt, ctx, word(rt, word(rt, maker) + 8u), {frame.at(0x10u), maker, word(rt, table_owner + 4u)});
            put(rt, container + 0x18u, word(rt, frame.at(0x10u)));
            move_block(rt, ctx, container + 0x1Cu, word(rt, frame.at(0x14u)));
            once = word(rt, container + 0x18u);
        }
        if (once != 0u)
            call_indirect(rt, ctx, word(rt, word(rt, once) + 8u), {once, table_owner, source});
    }

    // Every element: the source's per-index answers, then a rebuilt element (through the factory, when the record
    // index is in range) handed the source's values.
    if (static_cast<s32>(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 element = word(rt, container + 8u) + index * 8u;
            const u32 first = source_at(rt, ctx, source, 0x1Cu, index);
            const u32 second = source_at(rt, ctx, source, 0x20u, index);
            const u32 third = source_at(rt, ctx, source, 0x24u, index);
            const u32 entity = source_at(rt, ctx, source, 0x18u, index);
            s32 record_index = -1;
            if (entity != 0u)
                record_index = static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, entity) + 8u), {entity}));
            if (first == 0u || second == 0u) continue;
            if (word(rt, element) == 0u) {
                if (record_index < 0) continue;
                const u32 table = word(rt, table_owner + 4u);
                const s32 records =
                    (static_cast<s32>(word(rt, table + 0x24u)) - static_cast<s32>(word(rt, table + 0x20u))) >> 4;
                ctx.gpr[2] = record_index < records ? 1u : 0u;  // the slt, v0 on the way out of the last turn
                if (ctx.gpr[2] == 0u) continue;
                const u32 record = word(rt, table + 0x20u) + static_cast<u32>(record_index) * 16u;
                const u32 factory = word(rt, container + 0x14u);
                call_indirect(rt, ctx, word(rt, word(rt, factory) + 8u),
                              {frame.at(8u), factory, second, record, table + 0x10u});
                put(rt, element, word(rt, frame.at(8u)));
                move_block(rt, ctx, element + 4u, word(rt, frame.at(0xCu)));
            }
            const u32 pointer = word(rt, element);
            if (pointer != 0u && word(rt, container + 0x18u) != 0u)
                call_indirect(rt, ctx, word(rt, word(rt, pointer) + 0x1Cu), {pointer, table_owner, second, third});
        }
    }
}

} // namespace
} // namespace big_088877DC
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_088877DC::name, gt::ReturnKind::kind)
BIG11(0x088877DCu, func_088877DC, Word);
