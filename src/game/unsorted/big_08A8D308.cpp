// 0x08A8D308 (620 bytes): an Adhoc native that inserts into the std::map at the container object's +0x24
// (its header at +0x28, node count at +0x3C). a0 = the result holder (returned as v0), a1 = the object that
// keeps the node-creation arguments (its +0x74 and +0x78 words), a2 = a Ref to the container, a3 = the key,
// t0 = the tag (8, 5, 1 or other).
//
// The original, step by step (tools/disasm, read in this order):
//   * the container is read from the Ref (null: error 0x08CB1D54); map find (0x08C2B010) on +0x24 with the
//     key gives an iterator, compared with the header (+0x28);
//   * a found entry (not the header): tag 8 goes on to the update; any other tag reads the node's value
//     (+0x14), its value's word +0x14 must be 8 (else the native returns the result holder after
//     0x08AAE214), then the update 0x08AAE5F0 runs;
//   * the absent case (and the update) copies the holder 0x08CF6ED8 to a local, then for tag 1 or 5 makes a
//     0x48-byte node (0x08A5BC20), initialises it by hand (vtable 0x08CD5618, the header's self links) and
//     inserts it through 0x08AAE204; other tags make a 0x24-byte object through 0x08AAEB30 and copy it through
//     the holder;
//   * the tail reads the container again and calls 0x08AAE678 (container, key, local), 0x08AAE214 (result,
//     local) and releases the local; v0 is the result holder.
//
// The jal delay slots run before their callees; each one that writes a register the callee reads is
// modelled before the call (the store of the node pointer into sp+4, the s1 value before 0x08AAEB30).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A8D308 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kErrorContainer = 0x08CB1D54u;  // the report text for a missing container
constexpr u32 kErrorNode = 0x08CB1D60u;       // the report text for a missing node value
constexpr u32 kReport = 0x08A5BB7Cu;          // error reporter (returns at once)
constexpr u32 kMapFind = 0x08C2B010u;         // (map, key) -> iterator
constexpr u32 kNewBlock = 0x08A5BC20u;        // (size, align) -> object
constexpr u32 kNodeInit = 0x08AAEBF0u;        // (node, container Ref, key, tag, t0, t1)
constexpr u32 kHelperInit = 0x08AAEB30u;      // (object, container Ref, key, tag, t0, t1)
constexpr u32 kInsert = 0x08AAE204u;          // (sp+0xC, sp+4)
constexpr u32 kUpdate = 0x08AAE5F0u;          // (container, key)
constexpr u32 kUpdateValue = 0x08AAE678u;     // (container, key, local)
constexpr u32 kResultPut = 0x08AAE214u;       // (result, local)
constexpr u32 kCopyHolder = 0x08A5BAB8u;      // (dest, holder value)
constexpr u32 kCopyValue = 0x08A5BAD8u;       // (dest, value)
constexpr u32 kRelease = 0x08A5B9ECu;         // (slot): releases its object
constexpr u32 kHolder = 0x08CF6ED8u;          // the Adhoc holder
constexpr u32 kNodeVtable = 0x08CD5618u;      // the new node's vtable

// A guest call the way the original makes it: the arguments go to a0-a3 / t0-t3, and v0, v1 and a1 are left as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

} // namespace

void func_08A8D308(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);

    const u32 result = ctx.gpr[4];           // fp
    const u32 self = ctx.gpr[5];             // s6
    const u32 container_ref = ctx.gpr[6];    // s4
    const u32 key = ctx.gpr[7];              // s7
    const u32 tag = ctx.gpr[8];              // s3

    u32 s0 = word(rt, container_ref);
    if (s0 == 0u) (void)call(rt, ctx, kReport, {kErrorContainer});
    const u32 found = call(rt, ctx, kMapFind, {s0 + 0x24u, key});
    u32 s1 = word(rt, container_ref);
    if (s1 == 0u) (void)call(rt, ctx, kReport, {kErrorContainer});
    s0 = found;
    const u32 header = s1 + 0x28u;

    if (s0 != header) {
        // An entry is present.
        if (tag == 8u) {
            s0 = word(rt, container_ref);
        } else {
            s1 = word(rt, s0 + 0x14u);
            s0 = s0 + 0x14u;
            if (s1 == 0u) (void)call(rt, ctx, kReport, {kErrorNode});
            if (word(rt, s1 + 0x14u) != 8u) {
                (void)call(rt, ctx, kResultPut, {result, s0});
                ctx.gpr[2] = result;
                goto epilogue;
            }
            s0 = word(rt, container_ref);
        }
        if (s0 == 0u) (void)call(rt, ctx, kReport, {kErrorContainer});
        (void)call(rt, ctx, kUpdate, {s0, key});
    }

    // The absent case (and the update above): copy the holder to the local at sp+0x10.
    {
        const u32 s5 = frame.at(0x10u);
        (void)call(rt, ctx, kCopyHolder, {s5, kHolder});
        if (tag == 5u || tag == 1u) {
            const u32 s1n = word(rt, self + 0x78u);
            const u32 node = call(rt, ctx, kNewBlock, {0x48u, 4u});
            s0 = node;  // the delay slot of the node's call: $s0 = the new object
            (void)call(rt, ctx, kNodeInit, {node, container_ref, key, tag, self + 0x74u, s1n});
            // Initialise the node's header and links by hand, as the original does.
            put(rt, s0, kNodeVtable);
            put(rt, s0 + 0x34u, s0 + 0x28u);
            put(rt, s0 + 0x38u, 0u);
            put(rt, s0 + 0x28u, 0u);
            put(rt, s0 + 0x2Cu, 0u);
            put(rt, s0 + 0x30u, s0 + 0x28u);
            put(rt, s0 + 0x44u, 0u);
            put(rt, s0 + 0x3Cu, 0u);
            put(rt, s0 + 0x40u, 0u);
            const u32 s1l = frame.at(0xCu);
            put(rt, frame.at(0x4u), s0);
            (void)call(rt, ctx, kInsert, {s1l, frame.at(0x4u)});
            if (s5 != s1l) (void)call(rt, ctx, kCopyValue, {s5, word(rt, s1l)});
            (void)call(rt, ctx, kRelease, {s1l});
        } else {
            const u32 s2 = word(rt, self + 0x78u);
            const u32 object = call(rt, ctx, kNewBlock, {0x24u, 4u});
            (void)call(rt, ctx, kHelperInit, {object, container_ref, key, tag, self + 0x74u, s2});
            const u32 s1h = object;
            s0 = frame.at(0x8u);
            put(rt, frame.at(0x0u), s1h);
            (void)call(rt, ctx, kCopyHolder, {s0, frame.at(0x0u)});
            (void)call(rt, ctx, kCopyValue, {s5, word(rt, s0)});
            (void)call(rt, ctx, kRelease, {s0});
        }
        s0 = word(rt, container_ref);
    }

    if (s0 == 0u) (void)call(rt, ctx, kReport, {kErrorContainer});
    (void)call(rt, ctx, kUpdateValue, {s0, key, frame.at(0x10u)});
    (void)call(rt, ctx, kResultPut, {result, frame.at(0x10u)});
    (void)call(rt, ctx, kRelease, {frame.at(0x10u)});
    ctx.gpr[2] = result;

epilogue:
    return;
}

} // namespace big_08A8D308
} // namespace gt::game

#define MAIN_08A8D308(address, name, kind) GT_DECOMP(address, gt::game::big_08A8D308::name, gt::ReturnKind::kind)
MAIN_08A8D308(0x08A8D308u, func_08A8D308, Word);
