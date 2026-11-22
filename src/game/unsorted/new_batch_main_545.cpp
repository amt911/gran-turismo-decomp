// New batch 545 (main session): functions the gate could not run with useful inputs, plus geometry / attribute
// accessors, list removals and shared-object releases written as structured C from `tools.disasm` and meant for
// verification by synthetic cases. No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_545 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers a function keeps values in; put back when it returns (the original stores them
// into its frame, which the harness ignores).
class Saved {
public:
    explicit Saved(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]), ra_(ctx.gpr[31]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

u32 signed_byte(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
// `sra` of a word (the pointer-to-member adjust is signed).
u32 shift_one(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }

// 0x08867150 (a0 = object, a1 = index, a2 = three floats, a3 / t0 = two output words): a vec4 {a2[0..2], 1} is
// transformed by the two matrices at object + (index << 6) + 0x4390 / + 0x4290; z' (the second result's +8) goes
// to t0 when given, and when z' is negative a3 gets two zeroes and v0 = 0. Otherwise a3 gets x'/w' * 0.5 + 0.5
// and 0.5 - y'/w' * 0.5, and v0 = 1.

// 0x0892A698 (a0 = vector {begin, end}, a1 = {count, entries}): the vector is advanced to the given index
// (0x08BDFA4C inside the range, 0x08BDFB84 past it), the temporary pair the entry point filled is released
// through 0x08BDD7D8 and 0x08B35254, then every entry is visited with 0x0892A58C. v0 = 0 on every path.

// 0x08B484CC (a0 = object with a vtable at +0, a1 = a key or -1): first virtual slot +0x14, then the list at
// +0x2C is walked (node -> item, item[0] is the key, node + 8 the next): each match (key -1 matches everything)
// gets virtual slot +0xAC, its member +0x40 and itself released through 0x08B2CE7C, the node unlinked with
// 0x08B1FC48 and released; a -1 key keeps walking, any other key stops. Tail call: virtual slot +0x18.
void func_08B484CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 list = self + 0x2Cu;
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x14u), {self});
    u32 node = word(rt, list + 4u);
    while (node != 0u) {
        const u32 item = word(rt, node);
        if (word(rt, item) != key && key != 0xFFFFFFFFu) {
            node = word(rt, node + 8u);
            continue;
        }
        call_indirect(rt, ctx, word(rt, word(rt, self) + 0xACu), {self, item});
        const u32 extra = word(rt, item + 0x40u);
        if (extra != 0u) call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), extra});
        call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), item});
        call(rt, ctx, 0x08B1FC48u, {list, node});
        call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x28u), node});
        node = word(rt, node + 8u);
        if (key != 0xFFFFFFFFu) break;
    }
    tail_call(ctx, word(rt, word(rt, self) + 0x18u), {self});
}

// 0x08BE5A78 (a0 = vector {begin, end}, a1 = destination, a2 = source): removes [source, end), whose element
// count is sra(end - source, 4) * 0xAAAAAAAB (the low word of the product, exact because the distance is a
// multiple of 0x30), moving each 0x30-byte element's words 4..0x2C down; 0x08BE58F0(destination end, old end,
// frame) destroys the tail and the vector's end drops by (source - destination) with its low 4 bits cleared.
// v0 = the destination.

// 0x08BEC948 (a0 = object with the two pointer-to-member entries at +0x14/+0x18 and +0x1C/+0x20, a1 = the
// text destination, a2 = a word whose value is the holder object, t0 = an argument for 0x08AA2A30): the first
// member is called on the holder (virtual when bit 0 of the member is set), the second on the first result with
// the 0x08AA2A30 result as a1; the two floats at the second result are built into the text with 0x08BE90D8.

// 0x08BFAD84 (a0 = object with the member at +0x1C, a1 = the text destination): two string holders are built
// (0x08A76AA0 / 0x08A76AAC) and the first is assigned over the destination and released; a third holder is
// filled through 0x08A76AA0 and the member's virtual +0xCC (1, the second holder) then its virtual +0x30;
// both holders are released and v0 = the slot +0x30 result.

// A pointer-to-member call: `object + (member >> 1)` is the adjusted this, and when bit 0 of the member is set
// the target comes from its vtable slot `slot`; otherwise the slot word itself is the function.
u32 member_target(Runtime &rt, u32 adjusted, u32 member, u32 slot) {
    if ((member & 1u) != 0u) return word(rt, word(rt, adjusted) + slot);
    return slot;
}

// a0 = an object with the pointer-to-member at +0x14/+0x18 and +0x1C/+0x20, a1 = the text, a2 = a word whose
// value is the holder object, t0 = an argument for 0x08AA2920. The first member is called on the holder, the
// second on the first result (a0 = frame, a1 = the adjusted this, a2 = the 0x08AA2920 result); `finish` shapes
// the text from the two frame holders, which are then released.
void member_call_text(Runtime &rt, AllegrexContext &ctx, u32 finish) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 argument = call(rt, ctx, 0x08AA2920u, {ctx.gpr[8], ctx.gpr[5]});
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, holder);
    const u32 slot = word(rt, self + 0x14u);
    const u32 adjusted = object + shift_one(member);
    const u32 target = member_target(rt, adjusted, member, slot);
    const u32 first = call_indirect(rt, ctx, target, {adjusted, member, slot, target});
    const u32 member2 = word(rt, self + 0x20u);
    const u32 slot2 = word(rt, self + 0x1Cu);
    const u32 adjusted2 = first + shift_one(member2);
    const u32 target2 = member_target(rt, adjusted2, member2, slot2);
    const u32 buffer = frame.at(0u);
    call_indirect(rt, ctx, target2, {buffer, adjusted2, argument});
    const u32 shaped = frame.at(4u);
    call(rt, ctx, finish, {shaped, buffer});
    const u32 line = word(rt, shaped);
    if (text != shaped) call(rt, ctx, 0x08A5BAD8u, {text, line});
    call(rt, ctx, 0x08A5B9ECu, {shaped});
    call(rt, ctx, 0x08A5B9ECu, {buffer});
}


// a0 = the text, a2 > 0 asks the holder's object for an index (virtual +0x3C) and the `field` word of the
// table at that index (clamped at 0) is appended to the text, its low byte sign-extended (`wsbw`); `halfword`
// reads the table as halfwords with the index doubled and the sign-extended byte shifted right 16.
void indexed_field_text(Runtime &rt, AllegrexContext &ctx, u32 field, bool halfword) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(ctx);
    const u32 text = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088418B4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 object = call(rt, ctx, 0x0884177Cu, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 table = call(rt, ctx, 0x0888EB9Cu, {object});
    u32 index = call(rt, ctx, 0x0888EB74u, {object});
    if (static_cast<s32>(count) > 0) {
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
        const u32 vtable = word(rt, subject);
        index = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {subject});
    }
    if (static_cast<s32>(index) < 0) index = 0u;
    u32 value;
    if (halfword) {
        const u32 swapped = __builtin_bswap32(rt.memory().load16(table + index * 2u + field));
        value = static_cast<u32>(static_cast<s32>(swapped) >> 16);
    } else {
        value = __builtin_bswap32(word(rt, table + index * 4u + field));
    }
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    const u32 line = word(rt, frame.at(0u));
    if (text != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {text, line});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x08BCFEF8 (a0 = object, a1 = a word stored at +0x18): takes a reference on the shared object at +0x2C,
// stores a1 at +0x18, clears the byte at +0xE and the word at +0x1C, and dispatches through the
// pointer-to-member at +0x30/+0x34 on the object at +0x28; then the payload at +0x1C is the answer, +0x18 is
// cleared and the shared object is released (use count at +4, when it was the last the virtual +8, then the
// weak count at +8 and the virtual +0xC when that was the last).

// 0x0881F0D8 (a0 = the text, a2 > 0 to write, a3 = a word whose value is the holder object): the two words at
// +0x18 / +0x1C. Writing stores the holder's virtual +0x50 result at +0x18 and its v1 at +0x1C; reading hands
// both words to 0x08A5DEE8 as a2 / a3 and the text is assigned over the destination.

// a0 = the text, a2 > 0 to write, a3 = a word whose value is the holder object. Writing stores the holder's
// virtual +0x3C result as a byte at `offset` of the object 0x088A6608 answers; reading appends that byte of the
// 0x088A65E8 object (sign-extended when `signed_load`) to the text and assigns it over the destination.
void byte_field_accessor(Runtime &rt, AllegrexContext &ctx, u32 offset, bool signed_load) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(ctx);
    const u32 text = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 handle = frame.at(8u);
        call(rt, ctx, 0x088547C4u, {handle});
        const u32 owner = word(rt, handle);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
        const u32 middle = call(rt, ctx, 0x08854678u, {owner});
        call(rt, ctx, 0x08A5B9ECu, {handle});
        const u32 object = call(rt, ctx, 0x088A6608u, {middle});
        const u32 subject = word(rt, holder);
        if (subject == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D394u});
        const u32 vtable = word(rt, subject);
        const u32 value = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {subject});
        rt.memory().store8(object + offset, static_cast<std::uint8_t>(value));
        ctx.gpr[2] = value;
        return;
    }
    const u32 handle = frame.at(4u);
    call(rt, ctx, 0x088547C4u, {handle});
    const u32 owner = word(rt, handle);
    if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D3BCu});
    const u32 middle = call(rt, ctx, 0x08854678u, {owner});
    call(rt, ctx, 0x08A5B9ECu, {handle});
    const u32 object = call(rt, ctx, 0x088A65E8u, {middle});
    const u32 value = signed_load ? signed_byte(rt, object + offset) : rt.memory().load8(object + offset);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), value});
    const u32 line = word(rt, frame.at(0u));
    if (text != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {text, line});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x0886BFC0 (a0 = this): the member at +4 plus 0x88 goes to 0x0887D4E4; two named pieces are looked up with
// 0x0886B9A4 (0x08C9F6C0 / 0x08C9F6BC, tag 0x08C9F6B4) and released through 0x0886E088 / 0x0886EBD0; six more
// names go to 0x0886BF44; the member at +4 gets its word +0x158 set to 5, asking 0x0886BC14 when it was zero.
// v0 = 5.

// 0x0888EA68 (a0 = this): does nothing when the byte at +0x1D4 is zero. Otherwise the four words at
// +0x1A0..+0x1AC (0x088A7548 then 0x08B64654, cleared), then the eight words from +0x1B0 in pairs (0x088978B4
// then 0x08B64654, each cleared), then the word at +0x184 (0x08B61FC0, cleared); the flag byte is cleared.
// v0 = 0 on the early exit and the last call's result otherwise.
void func_0888EA68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    Saved saved(ctx);
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = rt.memory().load8(self + 0x1D4u);
    if (ctx.gpr[2] == 0u) return;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 slot = self + 0x1A0u + i * 4u;
        const u32 held = word(rt, slot);
        if (held != 0u) {
            call(rt, ctx, 0x088A7548u, {held});
            call(rt, ctx, 0x08B64654u, {held});
            put(rt, slot, 0u);
        }
    }
    for (u32 outer = 0u; outer < 4u; ++outer) {
        for (u32 inner = 0u; inner < 2u; ++inner) {
            const u32 slot = self + 0x1B0u + outer * 8u + inner * 4u;
            const u32 held = word(rt, slot);
            if (held != 0u) {
                call(rt, ctx, 0x088978B4u, {held});
                call(rt, ctx, 0x08B64654u, {held});
                put(rt, slot, 0u);
            }
        }
    }
    const u32 block = word(rt, self + 0x184u);
    if (block == 0u) {
        rt.memory().store8(self + 0x1D4u, 0u);
        return;
    }
    call(rt, ctx, 0x08B61FC0u, {block});
    put(rt, self + 0x184u, 0u);
    rt.memory().store8(self + 0x1D4u, 0u);
}

// (a0 = the text, a1 also reaches `prepare`) A local pair is filled by `prepare`, 0x08A5BB7C reports a null
// one, `lookup` fills two floats from it, 0x08A98C1C waits for two entries, and two scaled values (0x08A87EEC)
// are released in turn before the pair's three parts. v0 = the last release's result.
void wait_pair_value(Runtime &rt, AllegrexContext &ctx, u32 prepare, u32 name, u32 lookup, bool release_first) {
    GuestFrame frame(ctx, 0x40u);
    Saved saved(ctx);
    const u32 text = ctx.gpr[4];
    const u32 pair = frame.at(0x14u);
    call(rt, ctx, prepare, {frame.at(8u)});
    const u32 object = word(rt, frame.at(8u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {name});
    call(rt, ctx, lookup, {object, frame.at(0xCu), frame.at(0x10u)});
    if (release_first) call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call(rt, ctx, 0x08A98C1Cu, {pair, 2u});
    for (unsigned i = 0u; i != 2u; ++i) {
        const u32 slot = (i == 0u) ? frame.at(4u) : frame.at(0u);
        const float scale = float_at(rt, (i == 0u) ? frame.at(0xCu) : frame.at(0x10u));
        const u32 holder = word(rt, pair);
        const u32 target = word(rt, holder + 0x14u) + (i == 0u ? 0u : 4u);
        call_guest(rt, ctx, 0x08A87EECu, {slot}, {scale});
        if (target != slot) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, slot)});
        call(rt, ctx, 0x08A5B9ECu, {slot});
    }
    if (text != pair) call(rt, ctx, 0x08A5BAD8u, {text, word(rt, pair)});
    call(rt, ctx, 0x08A5B9ECu, {pair});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
}


} // namespace
} // namespace new_batch_main_545
} // namespace gt::game

#define NEW545(address, name) GT_DECOMP(address, gt::game::new_batch_main_545::name, gt::ReturnKind::Word)
NEW545(0x0888EA68u, func_0888EA68);
NEW545(0x08B484CCu, func_08B484CC);
