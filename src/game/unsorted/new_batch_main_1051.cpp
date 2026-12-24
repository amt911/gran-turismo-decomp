// Main-session batch 1051: two 596-instruction bodies that earlier drafts skipped. Hand-written structured C from
// `tools.disasm`; no names (none has evidence), no byte-for-byte claim. Unverified drafts: the gate decides.
// Conventions: a guest call leaves v0 = its result (`call`), v1/f0 too (`call_g`). The compiler's counted base (use
// count at +4, weak count at +8, dispose = vtable +8, destroy = vtable +0xC) is `release`, which leaves v0 as the
// original does (1 after an atomic update that did not reach zero, else the last virtual call's answer). Stack
// temporaries whose address is passed to a callee live in the guest frame at the asm's offsets.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1051 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: the listed arguments go to a0-a3/t0-t3 (what is not listed keeps the register's current value),
// and afterwards v0/v1/f0 are the callee's, as after the `jal`.
GuestResult call_g(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_g(rt, ctx, target, arguments).v0;
}
// The virtual call: v0 = the vtable word, callee = vtable[offset].
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call(rt, ctx, function, arguments);
}
// ll/sc loop as one operation: increment the word at `address`; v0 = 1 (the sc answer), v1 = address.
void atomic_inc(Runtime &rt, AllegrexContext &ctx, u32 address) {
    put(rt, address, word(rt, address) + 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = address;
}
// ll/sc loop as one operation: decrement; the old value comes back (it is what the asm compares with 1), v0 = 1.
u32 atomic_dec(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    return old;
}
// Drop one reference of a counted block (a null one is skipped and leaves v0 alone).
void release(Runtime &rt, AllegrexContext &ctx, u32 counted) {
    if (counted == 0u) return;
    if (atomic_dec(rt, ctx, counted + 4u) != 1u) return;
    vcall(rt, ctx, counted, 8u, {counted});
    if (atomic_dec(rt, ctx, counted + 8u) != 1u) return;
    vcall(rt, ctx, counted, 0xCu, {counted});
}
// The counted pair at `slot` (data) / `slot + 4` (count): the data word is stored, then the count with the asm's
// sequence -- the new count is incremented, the one it replaces released, and the count stored.
void assign_counted(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 data, u32 counted) {
    put(rt, slot, data);
    if (counted == word(rt, slot + 4u)) return;
    if (counted != 0u) atomic_inc(rt, ctx, counted + 4u);
    release(rt, ctx, word(rt, slot + 4u));
    put(rt, slot + 4u, counted);
}
// Signed `div` (quotient in LO). The original traps on a zero divisor; the draft keeps the C defined there.
s32 quotient(u32 numerator, u32 denominator) {
    if (denominator == 0u) return 0;
    return static_cast<s32>(static_cast<std::int64_t>(static_cast<s32>(numerator)) /
                            static_cast<std::int64_t>(static_cast<s32>(denominator)));
}
// libstdc++'s copy-on-write string whose text starts at `text`: its representation is the 0xC bytes before it, with
// the use count at text - 4. The shared empty representation 0x08D75298 is left alone; when the count does not stay
// positive (0x08B60804 answers the old one) 0x08B93554 frees the representation. `tag` is the stack byte passed as a1.
void release_text(Runtime &rt, AllegrexContext &ctx, u32 text, u32 tag) {
    const u32 representation = text - 0xCu;
    if (representation == 0x08D75298u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    (void)call(rt, ctx, 0x08B93554u, {representation, tag});
}
// One element of the container (four words: two shared pointers, data then count): the words are written and each
// count taken (the asm's two ll/sc increments).
void push_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    const u32 count1 = word(rt, source + 4u);
    const u32 count2 = word(rt, source + 0xCu);
    put(rt, destination, word(rt, source));
    put(rt, destination + 4u, count1);
    if (count1 != 0u) atomic_inc(rt, ctx, count1 + 4u);
    put(rt, destination + 8u, word(rt, source + 8u));
    put(rt, destination + 0xCu, count2);
    if (count2 != 0u) atomic_inc(rt, ctx, count2 + 4u);
}

// The callee-saved integer registers a body keeps values in (the caller's values have to come back).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> regs) : ctx_(ctx), count_(regs.size()) {
        unsigned i = 0u;
        for (const unsigned reg : regs) {
            regs_[i] = reg;
            values_[i] = ctx.gpr[reg];
            ++i;
        }
    }
    ~SavedRegs() {
        for (unsigned i = count_; i-- > 0u;) ctx_.gpr[regs_[i]] = values_[i];
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned regs_[16]{};
    u32 values_[16]{};
    unsigned count_;
};

// ---------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_1051
} // namespace gt::game

#define NEW1051(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1051::name, gt::ReturnKind::kind)
