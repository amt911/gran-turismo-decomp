// Big function 0x08C3308C (a1 = the Adhoc byte source whose word +4 is the reader, a2 = a pointer to the result Ref): reads a
// serialized dictionary. A count (four big-endian bytes, 0x08C319D8 -> 0x08AA91F8 -> 0x08C3134C through the reader's vtable
// slot 0x110) is read from the source; a fresh container object is built into the local Ref at sp+0x14 (0x08A813F4); then
// for each of the `count` entries a name string (0x08C313B4) and a value object (0x08C32AD4, a class id looked up in the type
// registry) are read, the name is wrapped into a string object (0x08A69654, a 0x18-byte object with the vtable 0x08CB6B88
// holding the string at +0x14) and the container's vtable slot 0xA0 stores (name, value). The std::string of the name is
// released after each entry (copy-on-write rep: the shared empty rep 0x08D74FD0 is left alone, a count that the decrement
// keeps positive too, otherwise 0x08B8542C frees it). Finally the container Ref is assigned to the result Ref (0x08A5BAD8)
// unless the result Ref is the local one, and the local one is released. A null reader reports an error through 0x08A5BB7C
// (0x08CB30B0) and carries on, as does a null container (0x08CB3148). Returns the last call's v0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C3308C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;    // the shared empty std::string rep
constexpr u32 kEmptyStringChars = 0x08D74FDCu;  // its characters (rep + 0xC)
constexpr u32 kReaderMessage = 0x08CB30B0u;
constexpr u32 kContainerMessage = 0x08CB3148u;
constexpr u32 kNameObjectVtable = 0x08CB6B88u;

// A guest `jal`: argument registers in order, v0 / v1 / f0 afterwards are the callee's.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

void func_08C3308C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    const u32 result_ref = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };
    const u32 count_slot = sp(0x10u);
    const u32 container_ref = sp(0x14u);
    const u32 name_string = sp(0x18u);
    const u32 value_ref = sp(0x1Cu);
    const u32 key_ref = sp(0x4u);
    const u32 object_slot = sp(0x8u);
    const u32 holder_ref = sp(0xCu);

    put(rt, sp(0x20u), result_ref);
    (void)call_set(rt, ctx, 0x08C319D8u, {source, count_slot});
    (void)call_set(rt, ctx, 0x08A813F4u, {container_ref});
    const u32 count = word(rt, count_slot);
    if (count != 0u) {
        u32 index = 0u;
        do {
            const u32 reader = word(rt, source + 4u);
            ++index;
            put(rt, name_string, kEmptyStringChars);
            if (reader == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kReaderMessage});
            (void)call_set(rt, ctx, 0x08C313B4u, {reader, name_string});
            (void)call_set(rt, ctx, 0x08A76AA0u, {value_ref});
            (void)call_set(rt, ctx, 0x08C32AD4u, {source, value_ref});
            const u32 container = word(rt, container_ref);
            if (container == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kContainerMessage});
            const u32 slot_target = word(rt, word(rt, container) + 0xA0u);
            (void)call_set(rt, ctx, 0x08A69654u, {key_ref, name_string});
            const u32 name_object = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
            (void)call_set(rt, ctx, 0x08A76ACCu, {name_object});
            put(rt, name_object, kNameObjectVtable);
            (void)call_set(rt, ctx, 0x08A6972Cu, {name_object + 0x14u, key_ref});
            put(rt, object_slot, name_object);
            (void)call_set(rt, ctx, 0x08A76AB4u, {holder_ref, object_slot});
            (void)call_set(rt, ctx, 0x08A69D68u, {key_ref});
            (void)call_indirect(rt, ctx, slot_target, {container, holder_ref, value_ref});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {holder_ref});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {value_ref});

            // The name's std::string release.
            const u32 chars = word(rt, name_string);
            const u32 rep = chars - 0xCu;
            if (rep != kEmptyStringRep) {
                const u32 remaining = call_set(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu});
                if (static_cast<s32>(remaining) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {rep, sp(0u)});
            }
        } while (index < word(rt, count_slot));
    }
    if (word(rt, sp(0x20u)) != container_ref) (void)call_set(rt, ctx, 0x08A5BAD8u, {word(rt, sp(0x20u)), word(rt, container_ref)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {container_ref});
}

}  // namespace
}  // namespace big_08C3308C
}  // namespace gt::game

GT_DECOMP(0x08C3308Cu, gt::game::big_08C3308C::func_08C3308C, gt::ReturnKind::Word);
