// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built layouts, config/synth_corpus/08B6300C.txt).
//
// 0x08B6300C is the __vmi_class_type_info::__do_dyncast of the C++ runtime (libstdc++ tinfo.cc): `this` (a0) is the
// type_info of a class with several bases (its base array starts at +0x14, one {type_info *, offset_flags} pair of
// 8 bytes each, the count at +0xC and its flags at +8), a1 = src2dst, a2 = access_path, a3 = dst_type, t0 = obj_ptr,
// t1 = src_type, t2 = src_ptr and t3 = the result record (+0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src,
// +0x10 whole_details). It walks the bases from the last to the first, asking each base type through vtable slot 0x1C
// (__do_dyncast of the base) with a zeroed record on the frame, and merges the base's answer into the result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B6300C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// __vmi_class_type_info::__do_dyncast (libstdc++): the shape and the result record match GCC's tinfo.cc.
// Result record: +0 dst_ptr, +4 whole2dst, +8 whole2src, +0xC dst2src, +0x10 whole_details.
void func_08B6300C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 src2dst = ctx.gpr[5];
    const u32 access_path = ctx.gpr[6];
    const u32 dst_type = ctx.gpr[7];
    const u32 obj_ptr = ctx.gpr[8];
    const u32 src_type = ctx.gpr[9];
    const u32 src_ptr = ctx.gpr[10];
    const u32 result = ctx.gpr[11];
    const u32 inner = frame.at(0u);  // the same record for one base

    const auto answer = [&ctx](u32 v0) { ctx.gpr[2] = v0; };

    if ((word(rt, result + 0x10u) & 0x10u) != 0u) put(rt, result + 0x10u, word(rt, self + 8u));

    if (obj_ptr == src_ptr) {
        ctx.gpr[3] = word(rt, self + 4u);
        if (ctx.gpr[3] == word(rt, src_type + 4u)) {
            put(rt, result + 8u, access_path);
            answer(0u);
            return;
        }
    }
    ctx.gpr[3] = word(rt, self + 4u);
    if (ctx.gpr[3] == word(rt, dst_type + 4u)) {
        ctx.gpr[3] = obj_ptr;
        put(rt, result + 4u, access_path);
        put(rt, result + 0u, obj_ptr);
        if (static_cast<s32>(src2dst) >= 0) {
            ctx.gpr[3] = (src_ptr ^ (obj_ptr + src2dst)) != 0u ? 1u : 6u;
            put(rt, result + 0xCu, ctx.gpr[3]);
        } else if (src2dst == 0xFFFFFFFEu) {
            put(rt, result + 0xCu, 1u);
        }
        answer(0u);
        return;
    }

    const u32 base_count = word(rt, self + 0xCu);
    u32 ambiguous = 0u;
    u32 base_slot = self + (base_count << 3) + 8u;
    u32 index = base_count;
    u32 done = 0u;

    // What kind of path leads from `candidate` to src_ptr, when the other side's kind is `other`.
    const auto settle = [&](u32 other, u32 candidate) -> u32 {
        if (static_cast<s32>(other) >= 4 && !((other & 1u) != 0u && (word(rt, self + 8u) & 2u) != 0u)) return 1u;
        if (static_cast<s32>(src2dst) >= 0) return src_ptr == candidate + src2dst ? 6u : 1u;
        if (src2dst == 0xFFFFFFFEu) return 1u;
        const u32 table = word(rt, dst_type);
        return call_indirect(rt, ctx, word(rt, table + 0x20u), {dst_type, src2dst, candidate, src_type, src_ptr});
    };

    while (base_count != done) {
        --index;
        const u32 offset_flags = word(rt, (index << 3) + self + 0x14u);
        const u32 details = word(rt, result + 0x10u);
        put(rt, inner + 0u, 0u);
        u32 offset = static_cast<u32>(static_cast<s32>(offset_flags) >> 8);
        put(rt, inner + 4u, 0u);
        u32 path = access_path;
        put(rt, inner + 8u, 0u);
        put(rt, inner + 0xCu, 0u);
        put(rt, inner + 0x10u, details);
        if ((offset_flags & 1u) != 0u) {
            path |= 1u;
            offset = word(rt, word(rt, obj_ptr) + offset);
        }
        const u32 base_ptr = obj_ptr + offset;
        bool visit = true;
        if ((offset_flags & 2u) == 0u) {
            if (src2dst == 0xFFFFFFFEu && (details & 3u) == 0u) visit = false;
            path &= ~2u;
        }
        if (visit) {
            const u32 base_type = word(rt, base_slot);
            const u32 table = word(rt, base_type);
            const u32 base_ambiguous =
                call_indirect(rt, ctx, word(rt, table + 0x1Cu),
                              {base_type, src2dst, path, dst_type, base_ptr, src_type, src_ptr, inner});
            const u32 whole2src = word(rt, result + 8u) | word(rt, inner + 8u);
            u32 new_kind = word(rt, inner + 0xCu);
            put(rt, result + 8u, whole2src);
            if (new_kind == 6u || new_kind == 2u) {
                const u32 found = word(rt, inner + 0u);
                ctx.gpr[3] = word(rt, inner + 4u);
                put(rt, result + 0xCu, new_kind);
                put(rt, result + 0u, found);
                put(rt, result + 4u, ctx.gpr[3]);
                answer(base_ambiguous);
                return;
            }

            const u32 dst = word(rt, result + 0u);
            bool resolve = false;
            if (dst == 0u && ambiguous == 0u) {
                // first candidate
                ctx.gpr[3] = word(rt, inner + 0u);
                const u32 whole2dst = word(rt, inner + 4u);
                put(rt, result + 0u, ctx.gpr[3]);
                put(rt, result + 4u, whole2dst);
                if (ctx.gpr[3] != 0u && whole2src != 0u && (word(rt, self + 8u) & 1u) == 0u) {
                    answer(base_ambiguous);
                    return;
                }
                ambiguous = base_ambiguous;
                if (whole2src == 4u) {
                    answer(ambiguous);
                    return;
                }
            } else {
                const u32 found = word(rt, inner + 0u);
                ctx.gpr[3] = found;
                if (dst != 0u && found == dst) {
                    // the same destination again
                    const u32 previous = word(rt, result + 4u);
                    ctx.gpr[3] = word(rt, inner + 4u);
                    put(rt, result + 4u, previous | ctx.gpr[3]);
                    if (whole2src == 4u) {
                        answer(ambiguous);
                        return;
                    }
                } else if (dst != 0u && found != 0u) {
                    resolve = true;
                } else if (((dst != 0u ? 1u : 0u) & base_ambiguous) != 0u) {
                    resolve = true;
                } else {
                    ctx.gpr[3] = ambiguous;
                    if (((found != 0u ? 1u : 0u) & ambiguous) != 0u) {
                        resolve = true;
                    } else if (whole2src == 4u) {
                        answer(ambiguous);
                        return;
                    }
                }
            }

            if (resolve) {
                u32 old_kind = word(rt, result + 0xCu);
                if (static_cast<s32>(whole2src) < 4 ||
                    ((whole2src & 1u) != 0u && (word(rt, result + 0x10u) & 2u) != 0u)) {
                    if (static_cast<s32>(old_kind) <= 0) old_kind = settle(new_kind, dst);
                    if (static_cast<s32>(new_kind) <= 0) new_kind = settle(old_kind, word(rt, inner + 0u));
                } else {
                    if (old_kind == 0u) old_kind = 1u;
                    if (new_kind == 0u) new_kind = 1u;
                }

                bool keep_checking = false;  // the shared "is whole2src complete" tail
                if (static_cast<s32>(old_kind ^ new_kind) < 4) {
                    if (static_cast<s32>(old_kind & new_kind) >= 4) {
                        put(rt, result + 0xCu, 2u);
                        put(rt, result + 0u, 0u);
                        answer(1u);
                        return;
                    }
                    const u32 current = word(rt, result + 8u);
                    ambiguous = 1u;
                    put(rt, result + 0xCu, 1u);
                    put(rt, result + 0u, 0u);
                    if (current == 4u) {
                        answer(ambiguous);
                        return;
                    }
                } else {
                    if (static_cast<s32>(new_kind) >= 4) {
                        const u32 found = word(rt, inner + 0u);
                        old_kind = new_kind;
                        put(rt, result + 0u, found);
                        const u32 whole2dst = word(rt, inner + 4u);
                        ambiguous = 0u;
                        put(rt, result + 4u, whole2dst);
                    }
                    put(rt, result + 0xCu, old_kind);
                    if ((old_kind & 2u) != 0u || (old_kind & 1u) == 0u) {
                        answer(0u);
                        return;
                    }
                    keep_checking = true;
                }
                if (keep_checking && word(rt, result + 8u) == 4u) {
                    answer(ambiguous);
                    return;
                }
            }
        }
        ++done;
        base_slot -= 8u;
        ctx.gpr[3] = done;
    }
    answer(ambiguous);
}


} // namespace
} // namespace big_08B6300C
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_08B6300C::name, gt::ReturnKind::kind)
BIG16(0x08B6300Cu, func_08B6300C, Word);
