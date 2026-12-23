// New batch 969 (main session): functions an earlier draft got wrong in the gate, re-derived from `tools.disasm`.
// Structured C: named locals, `G[n]` only at the call boundary, delay slots read as "before the branch / call".
// The callee-saved registers the original writes are set where the asm sets them and put back at the end (a callee may
// read them); `v0` ends as the asm leaves it on every exit path. No names: none has evidence beyond these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_969 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Records the callee-saved registers the body writes and puts the caller's values back when it ends.
class SavedRegisters {
public:
    SavedRegisters(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(registers.size()) {
        unsigned index = 0u;
        for (const unsigned reg : registers) {
            registers_[index] = reg;
            saved_[index] = ctx.gpr[reg];
            ++index;
        }
    }
    ~SavedRegisters() {
        for (unsigned index = 0u; index < count_; ++index) ctx_.gpr[registers_[index]] = saved_[index];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned count_;
    std::array<unsigned, 10> registers_{};
    std::array<u32, 10> saved_{};
};

// A guest call; afterwards v0 / v1 / f0 are the callee's, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with a0-a3 set from `arguments` first; registers the list leaves out keep the caller's value, as the asm does.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments);
}
u32 call_set_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_set(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
// The same with the null check the original asserts before it.
GuestResult call_virtual_checked(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, u32 site,
                                 std::initializer_list<u32> arguments) {
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {site});
    return call_virtual(rt, ctx, object, offset, arguments);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
bool signed_less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

// The reference-count release the string helpers use: a temporary that is not the shared empty 0x08D74FD0 is passed to
// 0x08B60804(&temporary - 4, -1) and, when that answers not-positive, to 0x08B8542C(&temporary - 0xC, scratch).
// v0 ends as the `lw v0, temporary` the original does first, or as the last call's answer.
void release_temporary(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    ctx.gpr[2] = text;
    if (text - 0xCu == kEmpty) return;
    if (static_cast<s32>(call_set_value(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call_set(rt, ctx, 0x08B8542Cu, {text - 0xCu, scratch});
    }
}

// 0x08A0598C (a0 = self): the list walker. `first_call(self)` prepares, `list_call(0)` answers the head of a singly
// linked list (next at +0x0C); for every node a name is built from two stack temporaries (0x08B85EB8(&text, node->word,
// &flag) then 0x08B88F44(&name, &text)) and handed to 0x08BE9D90(self, &name), then both temporaries are released
// (0x08B60804(&temporary - 4, -1), and a non-positive answer goes on to 0x08B8542C(&temporary - 0xC, scratch)). The exit
// leaves v0 as the last release's answer, or as the second temporary's word when that release was skipped.
void walk_named_list(Runtime &rt, AllegrexContext &ctx, u32 first_call, u32 list_call) {
    constexpr u32 kEmptyTemporary = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    GuestFrame frame(ctx, 0x50u);
    const u32 text = frame.at(0x4u);
    const u32 flag = frame.at(0x2u);
    const u32 name = frame.at(0x10u);
    ctx.gpr[21] = self;
    ctx.gpr[19] = text;
    ctx.gpr[22] = flag;
    ctx.gpr[20] = kEmptyTemporary;
    ctx.gpr[18] = name;
    call_set(rt, ctx, first_call, {self});
    u32 node = call_set_value(rt, ctx, list_call, {0u});
    ctx.gpr[17] = node;
    if (node == 0u) return;
    for (;;) {
        call_set(rt, ctx, 0x08B85EB8u, {text, word(rt, node), flag});
        call_set(rt, ctx, 0x08B88F44u, {name, text});
        call_set(rt, ctx, 0x08BE9D90u, {self, name});
        const u32 temporary = word(rt, name);
        if (temporary - 0xCu != kEmptyTemporary) {
            if (static_cast<s32>(call_set_value(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu})) <= 0) {
                call_set(rt, ctx, 0x08B8542Cu, {temporary - 0xCu, frame.at(0x1u)});
            }
        }
        const u32 other = word(rt, text);
        ctx.gpr[2] = other;
        if (other - 0xCu != kEmptyTemporary) {
            if (static_cast<s32>(call_set_value(rt, ctx, 0x08B60804u, {other - 4u, 0xFFFFFFFFu})) <= 0) {
                call_set(rt, ctx, 0x08B8542Cu, {other - 0xCu, frame.at(0u)});
            }
        }
        node = word(rt, node + 0xCu);
        ctx.gpr[17] = node;
        if (node == 0u) break;
    }
}

// 0x08937574 and 0x0893769C (a0 = this, a1 = an index): a name is built on the stack (0x08B7BB6C from this + 0xC, then
// 0x08B7B9AC with the word of the 0x08CDDE40 table at the index), 0x08B62344(size) allocates and `init` prepares it, it is
// stored at this + index * 4 + offset, and 0x08936498(this, index) decides: a nonzero answer takes 0x089372C8(this, name)
// and 0x08937AFC(0x10, answer), appends two more names (the 0x08CDDE0C table at word(this + 8), then the same literal)
// and calls `install` with the stored object, the buffer and both answers; otherwise one name and `fallback`. The two
// functions differ in the size, the two calls and the stored offset only.
void register_indexed_object(Runtime &rt, AllegrexContext &ctx, u32 size, u32 init, u32 store_offset, u32 name,
                             u32 install, u32 fallback) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x120u);
    ctx.gpr[18] = self;
    ctx.gpr[17] = index;
    ctx.gpr[20] = 0x08CA4000u;  // the relocated lui half behind the name literal
    call_set(rt, ctx, 0x08B7BB6Cu, {frame.at(0u), self + 0xCu});
    const u32 table_entry = word(rt, 0x08CDDE40u + index * 4u);
    ctx.gpr[19] = self + index * 4u;
    call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0u), table_entry});
    const u32 created = call_set_value(rt, ctx, 0x08B62344u, {size});
    ctx.gpr[16] = created;
    call_set(rt, ctx, init, {created});
    put(rt, self + index * 4u + store_offset, created);
    if (call_set_value(rt, ctx, 0x08936498u, {self, index}) == 0u) {
        call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0u), name});
        call_set(rt, ctx, fallback, {word(rt, self + index * 4u + store_offset), frame.at(0u)});
        return;
    }
    const u32 first = call_set_value(rt, ctx, 0x089372C8u, {self, frame.at(0u)});
    const u32 second = call_set_value(rt, ctx, 0x08937AFCu, {0x10u, first});
    const u32 table2 = word(rt, 0x08CDDE0Cu + word(rt, self + 8u) * 4u);
    call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0u), table2});
    call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0u), name});
    call_set(rt, ctx, install, {word(rt, self + index * 4u + store_offset), frame.at(0u), second, first});
}

// 0x089C8680 (a0 = this, a1 = a key, a2 = a value): 0x08C009CC(word(this + 0x2C) + 0x18, &key) answers an entry; the
// sentinel word(this + 0x2C) + 0x1C, or a key below the entry's word +0x10, inserts one: a string temporary is built from
// the key (0x08B88F44 with a pair holding the shared empty 0x08D74FD0 + 0xC and the key), 0x08C0154C(container, entry, &key)
// answers the new entry, and both temporaries are released. 0x08B855E0(entry + 0x14, value) ends it either way.

// 0x08A2ADB4 (a0 = this, a1 = a mode, a2 = a holder): 0x08ACC220(&state) sets the state up. With mode 1 and a holder
// holding an object, the object's +0xC virtual writes a stack temporary, 0x08ACBEB0(&state, temporary) answers, and the
// temporary is released. Any other case answers 0x08ACBEB0(&state, 0). A zero answer converts to the stack holder at sp +
// 8 (0x08A97A6C with 0) and a nonzero one takes 0x08A2AA84(&state) and the holder at sp + 4 (0x08A97A6C with 1); the
// chosen holder is handed to this (0x08A5BAD8) and released, and 0x08ACC0F4(&state) ends the call.

// 0x08A38418 (a0 = this, a1 = a holder, a2 = a count, a3 = an object): with a positive count 0x08A85940(&entry, a3) takes
// an entry, its +0x3C virtual is asked, 0x08A38038(&element, holder) takes an element and 0x08B1ED7C(element + 0x14, answer)
// receives it; both temporaries are released. Without a count the element's word +0x9D8 is copied into a stack holder
// (0x08A85B1C) that this receives (0x08A5BAD8) and releases.

// 0x08A8D1E0 (a0 = this, a1 = a value, a2 = a second value): four stack holders. 0x08A9DD14(&first) answers an object,
// 0x08A9BC30(object) a property that 0x08A7C0F0(&second, property) holds; 0x08A7B544(&third, 0x08CF6F04, &second) builds
// the third, whose +0x28 virtual receives (this); 0x08A8CE2C(&fourth, this, a2) answers a holder whose +0x1C virtual
// receives a1, and all three are released.

// 0x08A392C8 (a1 = passed on, a2 = a mode, a3 = a pair of holders): three modes. 1 takes the float of the +0x54 virtual
// of word(a3) as the second argument; below 2 the pair is (0, 1.0f); 2 and above takes the same float for the second
// argument and word(a3 + 4)'s for the first. 0x08A391F0(&holder, a1) answers an object that 0x08A38F98 receives with the
// two floats, then the holder is released.

// 0x08B2EAC8: a global section (0x08D690C0 / C4 / F0 / F4) is taken and drained: while byte(0x08D690F4) is set, the
// 0x08D690C4 lock is taken (0x08B34888, 0x08B34B2C when 0x08D690C0 is clear), the list at 0x08D690C0 is detached and each
// node released (its callback at +0x30 with word(node + 0x34), then 0x08B28C74(node + 4)); 0x08C7A9F0 closes the section.
// 0x08C7AA60 takes over at the end (tail call) with the handle of 0x08C7AA48(0x1046A, 0x08B2E964, 0).

// 0x08C2E1DC (a0 = this, a1/a2 = two holders): three word slots on the stack are cleared (0x08A76AA0), a1's value is
// copied into the first and a2's into the second (0x08A5BAD8, skipped when the holder is the slot), the third is cleared,
// and word(this + 4)'s +0xCC virtual (third slot, 2, first slot) fills the third; its +0x30 virtual answers v0, after
// which the third, second and first slots are released.

// 0x08C1C304 (a0 = this, a1 = a begin node, a2 = an end node): when word(this + 0xC) is the begin and a2 is this + 4 the
// whole list is dropped: 0x08B87AB0(this, word(this + 8)), the sentinel words are reset and v0 = that call's answer.
// Otherwise, unless begin == end, 0x08B5F100(begin) is called and 0x08B5F444(begin, this + 4) answers the next node; its
// +0x14 is released (0x08A5B9EC), its word +0x10 either belongs to the shared empty 0x08D74FD0 (skipped) or is dropped by
// 0x08B60804 / 0x08B8542C, the node is released (0x08A5BC54 with 0x18 and 4), word(this + 0x14) is decremented and the walk
// ends at a2. v0 = the decremented count.

// 0x08830A78 (a0 = a holder): 0x088297A8(&temporary) fills it (assert 0x08C9A2F8) and it is released. The chain
// 0x08B0979C(temporary) -> 0x08B0980C -> 0x08B089D4 -> 0x08B2B5E0 -> 0x08B36018(last, 0, third) ends in a buffer: when the
// word at the fourth answer is nonzero, 0x08B79A88 copies it and 0x08A44D9C(&result, buffer, third, 1) builds the result
// that this receives; otherwise 0x08B35254 releases the buffer and 0x08A76AAC(&result, 0x08CF6ED8) makes the empty one.
// The chosen temporary is released either way.
void func_08830A78(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(0x4u);
    const u32 result = frame.at(0x8u);
    ctx.gpr[19] = out;
    ctx.gpr[20] = result;
    call_set(rt, ctx, 0x088297A8u, {temporary, ctx.gpr[5]});
    if (word(rt, temporary) == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 first = call_set_value(rt, ctx, 0x08B0979Cu, {temporary});
    const u32 second = call_set_value(rt, ctx, 0x08B0980Cu, {first});
    ctx.gpr[16] = second;
    const u32 third = call_set_value(rt, ctx, 0x08B089D4u, {second});
    ctx.gpr[18] = third;
    const u32 fourth = call_set_value(rt, ctx, 0x08B2B5E0u, {third});
    ctx.gpr[17] = fourth;  // s1 = the fourth answer, kept across the clearing call below
    call_set(rt, ctx, 0x08B36018u, {fourth, 0u, third});  // its answer is not kept
    if (word(rt, second) != 0u) {
        call_set(rt, ctx, 0x08B79A88u, {fourth, word(rt, second), third});
        call_set(rt, ctx, 0x08A44D9Cu, {result, fourth, third, 1u});
        if (out != result) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, result)});
        call_set(rt, ctx, 0x08A5B9ECu, {result});
        return;
    }
    call_set(rt, ctx, 0x08B35254u, {fourth});
    call_set(rt, ctx, 0x08A76AACu, {frame.at(0u), 0x08CF6ED8u});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x088424D8 (a0 = passed on, a1 = a key, a2 = a count, a3 = a pair of holders): 0x088418B4(&temporary, a1) takes an entry
// (assert 0x08C9C584) that 0x0884177C answers and the temporary is released; 0x0888EB74(entry) answers a first value that
// a positive count replaces with the +0x3C virtual of word(a3), and two or more units add the same virtual of
// word(a3 + 4) as a third argument. 0x0888EBF4(entry, first, third) decides whether 0x0884F674(&result) is built into this.

// 0x08A3397C / 0x08A33AA8 (a0 = this, a1 = a holder): two 64-bit answers are combined and stored. 0x08B2DFB4(this, holder)
// answers the left pair, 0x08A33604(&temporary, holder) an entry whose +0x14 0x08B1B668 answers as the right pair, and
// 0x08A337A8(&target) the destination object; 0x08B1B740 combines the halves (a sum, or a difference with the borrow) and
// its pair goes to target + 0x14 / + 0x18 and four stack words. `this` receives the target (0x08A5BAD8) unless it is the
// temporary, which is released.
void combine_half_pairs(Runtime &rt, AllegrexContext &ctx, bool subtract) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 21u, 22u});
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[22] = self;
    ctx.gpr[16] = source;
    ctx.gpr[21] = frame.at(0x4u);
    const GuestResult left = call_set(rt, ctx, 0x08B2DFB4u, {self, source});
    ctx.gpr[18] = left.v0;
    ctx.gpr[19] = left.v1;
    call_set(rt, ctx, 0x08A33604u, {frame.at(0u), source});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu});
    const GuestResult right = call_set(rt, ctx, 0x08B1B668u, {holder + 0x14u});
    ctx.gpr[16] = right.v0;
    ctx.gpr[17] = right.v1;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A337A8u, {frame.at(0x4u)});
    const u32 target = word(rt, frame.at(0x4u));
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu});
    u32 low;
    u32 high;
    if (subtract) {
        low = right.v0 - left.v0;
        high = right.v1 - left.v1 - (right.v0 < low ? 1u : 0u);
    } else {
        low = left.v0 + right.v0;
        high = left.v1 + right.v1 + (low < left.v0 ? 1u : 0u);
    }
    const GuestResult sum = call_set(rt, ctx, 0x08B1B740u, {low, high});
    put(rt, target + 0x14u, sum.v0);
    put(rt, target + 0x18u, sum.v1);
    put(rt, frame.at(0x10u), sum.v0);
    put(rt, frame.at(0x14u), sum.v1);
    put(rt, frame.at(0x8u), sum.v0);
    put(rt, frame.at(0xCu), sum.v1);
    if (self != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(0x4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
}

// 0x08BD6274 / 0x08BD64D4 (a0 = this): a reference-counted object. 0x08B34888 takes the lock on word(this + 0x10) and the
// count at +0x2C decides: with none, the lock is released (0x08B34B24), word(+0x38) is destroyed through its vtable's
// first entry with word(+0x34), both cleared, and 0x08B28BE0 / 0x08B64654 finish. Otherwise the count drops by one; when
// it reaches zero the held pair (+0x34 / +0x38) is detached into two locals that start as zero, byte(+0x30) selects
// 0x08B34C1C, and after 0x08B34B24 the pair's +8 and first virtuals run. 0x08BAEF88(this) takes over in both cases.
void release_shared_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u});
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = word(rt, self + 0x10u);
    ctx.gpr[17] = self;
    ctx.gpr[16] = inner;
    put(rt, self, vtable);
    call_set(rt, ctx, 0x08B34888u, {inner});
    if (word(rt, inner + 0x2Cu) == 0u) {
        call_set(rt, ctx, 0x08B34B24u, {inner});
        const u32 held = word(rt, inner + 0x38u);
        if (held != 0u) {
            call_virtual(rt, ctx, held, 0u, {held, word(rt, inner + 0x34u)});
            put(rt, inner + 0x38u, 0u);
            put(rt, inner + 0x34u, 0u);
        }
        call_set(rt, ctx, 0x08B28BE0u, {inner});
        call_set(rt, ctx, 0x08B64654u, {inner});
    } else {
        ctx.gpr[18] = 0u;
        ctx.gpr[19] = 0u;
        put(rt, inner + 0x2Cu, word(rt, inner + 0x2Cu) - 1u);
        if (word(rt, inner + 0x2Cu) == 0u) {
            const u32 object = word(rt, inner + 0x34u);
            if (object != 0u) {
                ctx.gpr[19] = word(rt, inner + 0x38u);
                ctx.gpr[18] = object;
                put(rt, inner + 0x34u, 0u);
                put(rt, inner + 0x38u, 0u);
            }
            if (byte_u(rt, inner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {inner});
        }
        call_set(rt, ctx, 0x08B34B24u, {inner});
        if (ctx.gpr[18] != 0u) call_virtual(rt, ctx, ctx.gpr[18], 8u, {ctx.gpr[18]});
        if (ctx.gpr[19] != 0u) call_virtual(rt, ctx, ctx.gpr[19], 0u, {ctx.gpr[19], ctx.gpr[18]});
    }
    tail_call(ctx, 0x08BAEF88u, {self});
}

// 0x08927D14 (a0 = this, a1 = a cursor object): 0x089273D8(this) answers a holder whose virtual +0x0C is tested with 1
// and, when that is zero, again with 0x40; a caller with a non-negative word at this + 0x1FB0 then carries on. The counter
// at cursor + 8 moves by one (down for a nonzero answer, up for zero) and is clamped into [0, cursor + 4 - 1];
// 0x08927BE4(this, cursor, 0, answer) runs and, when it answers nonzero, 0x089274C8(this, cursor) too. Three flags are
// cleared, cursor + 0xC receives cursor + 8 and v0 ends as that word (or as what the bailing path held).

// 0x08A4F784 (a0 = descriptor, a1 = command block, a2 = a 16-bit selector, a3 = a value): 0x08A4F5C0(selector, a1,
// selector, a3) answers a word plus a second register; the word goes to the stack block and the low halfword of the second
// to sp + 4. 0x08C7ACB0(a1, selector, sp + 0x20, word) formats it, then the descriptor's word + 8 is mtlo'd and the
// halfword at descriptor + 0x12 madd's against the word's high half (<< 3) into the offset. 0x08B36018(offset, 0, count)
// clears that many bytes, 0x08C7ACA8(a1, selector, sp + 8, 0, 0, byte + 4, byte + 5) fills the output area through the
// stack block, and four bytes plus two halfwords go to word(descriptor + 0xC) + offset. v0 = the word read from sp + 0x50.

// 0x08AC972C (a1 = the text, a2 = its length, a3 = a container, t0 = an index): word(a3 + 4) points to a record whose
// +0x30 is a list of element slots (+0 at each 4-byte slot, end at +4). Each element's word + 0x10 is passed to
// 0x08ADC988 with a null buffer to learn its count; the running sum of those counts locates the element whose range holds
// the index (a `slt` pair), and that element is asked again with a buffer on the frame's dynamic area whose word at
// (index - running) is copied by 0x08B7C830(text, word, length); text[length - 1] is cleared and v0 = 1. When no element
// holds the index, text[0] is cleared and v0 = 0.

} // namespace
} // namespace new_batch_main_969
} // namespace gt::game

#define NEW969(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_969::name, gt::ReturnKind::kind)
NEW969(0x08830A78u, func_08830A78, Word);
