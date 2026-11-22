// New batch main 552 (draft, unverified): hand-written structured C from `tools.disasm`. Every body follows the asm
// statement by statement (delay slots read as "before the branch / call"), keeps the callee-saved registers the original
// keeps, and leaves v0 exactly as the asm leaves it on every exit. No names: none has evidence.
//
// Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main552.txt (one line per function).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_552 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Records the callee-saved registers the original's prologue stores and puts the caller's values back at the end.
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

// $f20-$f31 are callee-saved the same way.
class SavedFloats {
public:
    explicit SavedFloats(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFloats() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFloats(const SavedFloats &) = delete;
    SavedFloats &operator=(const SavedFloats &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12]{};
};

// A guest call; afterwards v0 / v1 / f0 are the callee's, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {});
}
// The arguments go where the original puts them (a0, a1, ...); the ones it does not set keep the caller's value.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments);
}
u32 call_set_value(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_set(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 = the vtable, v0 = the slot's function.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
// A call with float arguments ($f12-...) whose answer may be in $f0.
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    return call_keep(rt, ctx, target, arguments, floats);
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
bool signed_less(u32 left, u32 right) { return static_cast<s32>(left) < static_cast<s32>(right); }

// The reference-count release the string helpers use: a temporary that is not the shared empty 0x08D74FD0 goes to
// 0x08B60804(&temporary - 4, -1) and, when that answers not-positive, to 0x08B8542C(&temporary - 0xC, scratch).
void release_temporary(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 object = text - 0xCu;
    if (object == kEmpty) return;
    if (call_set_value(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}) <= 0) {
        call_set(rt, ctx, 0x08B8542Cu, {object, scratch});
    }
}

// 0x08C2E1DC (a0 = this, a1/a2 = two holders): three stack slots are cleared (0x08A76AA0) and a1's word is copied into
// the first and a2's into the second (0x08A5BAD8, skipped when the slot is the holder itself). The object at word(this + 4)
// is asked through +0xCC (a1 = the third slot, a2 = 2, a3 = the first slot); the object it leaves in the third slot answers
// through +0x30, and the three slots are released (third, second, first). v0 = that last answer.

// 0x08937574 / 0x0893769C (a0 = this, a1 = an index): a name is built on the stack (0x08B7BB6C from this + 0xC, then
// 0x08B7B9AC with word(0x08CDDE40 + index * 4)), 0x08B62344(size) allocates an object and `init` prepares it; it is
// stored at this + index * 4 + offset before 0x08936498(this, index) decides. A zero answer appends the literal `name`
// and passes the object and the buffer to `fallback`; otherwise 0x089372C8(this) and 0x08937AFC(0x10, first) give two
// more values, two names are appended (the 0x08CDDE0C table at word(this + 8), then `name`) and `install` receives the
// object, the buffer and both values. v0 is the last call's.
void register_indexed_object(Runtime &rt, AllegrexContext &ctx, u32 size, u32 init, u32 store_offset, u32 name,
                             u32 install, u32 fallback) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u});
    GuestFrame frame(ctx, 0x120u);
    const u32 buffer = frame.at(0u);
    call_set(rt, ctx, 0x08B7BB6Cu, {buffer, self + 0xCu});
    const u32 table_entry = word(rt, 0x08CDDE40u + index * 4u);
    call_set(rt, ctx, 0x08B7B9ACu, {buffer, table_entry});
    const u32 created = call_set_value(rt, ctx, 0x08B62344u, {size});
    call_set(rt, ctx, init, {created});
    put(rt, self + index * 4u + store_offset, created);
    if (call_set_value(rt, ctx, 0x08936498u, {self, index}) == 0u) {
        call_set(rt, ctx, 0x08B7B9ACu, {buffer, name});
        call_set(rt, ctx, fallback, {created, buffer});
        return;
    }
    const u32 first = call_set_value(rt, ctx, 0x089372C8u, {self});
    const u32 second = call_set_value(rt, ctx, 0x08937AFCu, {0x10u, first});
    const u32 table2 = word(rt, 0x08CDDE0Cu + word(rt, self + 8u) * 4u);
    call_set(rt, ctx, 0x08B7B9ACu, {buffer, table2});
    call_set(rt, ctx, 0x08B7B9ACu, {buffer, name});
    call_set(rt, ctx, install, {created, buffer, second, first});
}

// 0x089C8680 (a0 = this, a1 = a key, a2 = a value): 0x08C009CC(word(this + 0x2C) + 0x18, &key) answers an entry. The
// sentinel word(this + 0x2C) + 0x1C, or a key below the entry's word at +0x10, inserts one: a string temporary is built
// from the key (0x08B88F44 with a pair of the shared empty 0x08D74FD0 + 0xC and the key), 0x08C0154C(container, entry,
// &key) answers the new entry and both temporaries are released. 0x08B855E0(entry + 0x14, value) ends it either way.

// 0x08A2ADB4 (a0 = this, a1 = a mode, a2 = a holder): 0x08ACC220(&state) sets the state up. With mode 1 and a holder
// holding an object, the object's +0xC virtual writes a stack temporary, 0x08ACBEB0(&state, temporary) answers and the
// temporary is released; any other case answers 0x08ACBEB0(&state, 0). A zero answer converts into the holder at sp + 8
// (0x08A97A6C with 0) and a nonzero one takes 0x08A2AA84(&state) and the holder at sp + 4 (0x08A97A6C with 1); the
// chosen holder is handed to this (0x08A5BAD8) and released, and 0x08ACC0F4(&state) ends the call.

// 0x08A38418 (a0 = this, a1 = a holder, a2 = a count, a3 = an object): with a positive count 0x08A85940(&entry, a3)
// takes an entry, its +0x3C virtual is asked, 0x08A38038(&element, holder) takes an element and 0x08B1ED7C(element + 0x14,
// answer) receives it; both temporaries are released. Without a count the element's word at +0x9D8 is copied into a stack
// holder (0x08A85B1C) that this receives (0x08A5BAD8) and releases.

// 0x08A8D1E0 (a0 = this, a1 = a value, a2 = a second value): four stack holders. 0x08A9DD14(&first) answers an object and
// 0x08A9BC30(object) a property that 0x08A7C0F0(&second, property) holds; 0x08A7B544(&third, 0x08CF6F04, &second) builds
// the third, whose +0x28 virtual receives (this); 0x08A8CE2C(&fourth, this, a2) answers a holder whose +0x1C virtual
// receives a1, and the three temporaries are released (fourth, third, second).

// 0x08C1C304 (a0 = this, a1 = a begin node, a2 = an end node): when word(this + 0xC) is the begin and a2 is this + 4 the
// whole list is dropped: 0x08B87AB0(this, word(this + 8)) runs, the sentinel words are reset and v0 = that call's answer.
// Otherwise, unless begin == end (v0 = 0x000A0000), each step asks 0x08B5F100(node) for the next node and
// 0x08B5F444(node, this + 4) for the node to drop: its +0x14 is released (0x08A5B9EC), its word at +0x10 either belongs
// to the shared empty 0x08D74FD0 (skipped) or is released by 0x08B60804 / 0x08B8542C, the node goes to 0x08A5BC54 with
// (0x18, 4), word(this + 0x14) drops by one and the walk ends at a2. v0 = the decremented count.

// 0x08830A78 (a0 = a holder, a1 = its argument): 0x088297A8(&temporary, a1) fills it (assert 0x08C9A2F8) and it is
// released. The chain 0x08B0979C -> 0x08B0980C -> 0x08B089D4 -> 0x08B2B5E0 -> 0x08B36018(last, 0, third) ends in a
// buffer: when word(second) is nonzero 0x08B79A88 copies it and 0x08A44D9C(&result, buffer, third, 1) builds the result
// that this receives; otherwise 0x08B35254 releases the buffer and 0x08A76AAC(&result, 0x08CF6ED8) makes the empty one.
// The chosen temporary is released either way.

// 0x088424D8 (a0 = this, a1 = a key, a2 = a count, a3 = a pair of holders): 0x088418B4(&temporary, a1) takes an entry
// (assert 0x08C9C584) that 0x0884177C answers and the temporary is released; 0x0888EB74(entry) answers a first value that
// a positive count replaces with the +0x3C virtual of word(a3), and two or more units add the same virtual of word(a3 + 4)
// as a third value. 0x0888EBF4(entry, first, third) decides whether 0x0884F674(&result, answer) goes into this.

// 0x08BD6274 / 0x08BD64D4 (a0 = this): a reference-counted object. 0x08B34888 takes the lock on word(this + 0x10) and the
// count at +0x2C decides. With none, the lock is released (0x08B34B24), word(+0x38) is destroyed through its vtable's
// first entry with word(+0x34) as its argument, both cleared, and 0x08B28BE0 / 0x08B64654 finish. Otherwise the count
// drops by one; when it reaches zero the held pair (+0x34 / +0x38) is detached, byte(+0x30) selects 0x08B34C1C, and after
// 0x08B34B24 the pair's +8 and first virtuals run. 0x08BAEF88(this) takes over in both cases (tail call).
void release_shared_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx, {16u, 17u, 18u, 19u});
        GuestFrame frame(ctx, 0x20u);
        const u32 inner = word(rt, self + 0x10u);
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
            put(rt, inner + 0x2Cu, word(rt, inner + 0x2Cu) - 1u);
            u32 first_object = 0u;
            u32 second_object = 0u;
            if (word(rt, inner + 0x2Cu) == 0u) {
                const u32 object = word(rt, inner + 0x34u);
                if (object != 0u) {
                    second_object = word(rt, inner + 0x38u);
                    first_object = object;
                    put(rt, inner + 0x34u, 0u);
                    put(rt, inner + 0x38u, 0u);
                }
                if (byte_u(rt, inner + 0x30u) != 0u) call_set(rt, ctx, 0x08B34C1Cu, {inner});
            }
            call_set(rt, ctx, 0x08B34B24u, {inner});
            if (first_object != 0u) call_virtual(rt, ctx, first_object, 8u, {first_object});
            if (second_object != 0u) call_virtual(rt, ctx, second_object, 0u, {second_object, first_object});
        }
    }
    tail_call(ctx, 0x08BAEF88u, {self});
}

// 0x08927D14 (a0 = this, a1 = a cursor object): 0x089273D8(this) answers a holder whose virtual +0x0C is asked with 1
// and, when that is zero, again with 0x40; a zero answer there returns 0. A caller with a non-negative word at this + 0x1FB0
// carries on: the third +0x0C ask with 0x40 moves the counter at cursor + 8 by one (down when nonzero, up otherwise) and
// clamps it into [0, word(cursor + 4) - 1]; a fourth ask answers 0x08927BE4(this, cursor, 0, answer), which when nonzero
// also runs 0x089274C8(this, cursor). Three flags are cleared, cursor + 0xC receives word(cursor + 8) and v0 is that word.

// 0x08BA8C48 (a0 = this): the vtable 0x08CC1918 is stored, the records of 0xC ending at this + 0x28 (the last one before
// this + 0x4C) are walked from the end with 0x08BA76B8(word, word + 4, &flag) and each held object released with
// 0x08B35254; then the vtable 0x08CC18E0, the reference counts at +4 and +8 of the node at this + 0x1C (each with its
// virtual +8 / +0xC when it drops to zero), 0x08B8E5D8(word(this + 8), word(this + 0xC), sp),
// 0x08B35254(word(this + 8)) and the vtable 0x08CBF518 finish. v0 = 0x08CBF518.

// 0x08C2605C (a0 = the owner, a1 = a node): 0x08A5BC20(0x18, 4) allocates a copy; its members at +0x10 and +0x14 are
// copied from the node's (+0x10 through 0x08A6972C, +0x14 through 0x08A76ABC), the node's word goes to +0, a1's to +4 and
// +8 / +0xC are cleared; the node's +0xC child (if any) is copied with a recursive call. The node's +8 chain is walked
// the same way, each new copy linked through its +8 and back through the previous node's +4. v0 = the first copy.
u32 clone_nodes_08C2605C(Runtime &rt, AllegrexContext &ctx, u32 node, u32 value) {
    const u32 owner = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u});
    const u32 created = call_set_value(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    if (created + 0x10u != 0u) {
        call_set(rt, ctx, 0x08A6972Cu, {created + 0x10u, node + 0x10u});
        call_set(rt, ctx, 0x08A76ABCu, {created + 0x14u, node + 0x14u});
    }
    put(rt, created + 0xCu, 0u);
    const u32 node_word = word(rt, node);
    const u32 child = word(rt, node + 0xCu);
    put(rt, created + 4u, value);
    put(rt, created, node_word);
    put(rt, created + 8u, 0u);
    if (child != 0u) put(rt, created + 0xCu, call_set_value(rt, ctx, 0x08C2605Cu, {owner, child, created}));
    u32 next = word(rt, node + 8u);
    u32 previous = created;
    while (next != 0u) {
        const u32 copy = call_set_value(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
        if (copy + 0x10u != 0u) {
            call_set(rt, ctx, 0x08A6972Cu, {copy + 0x10u, next + 0x10u});
            call_set(rt, ctx, 0x08A76ABCu, {copy + 0x14u, next + 0x14u});
        }
        put(rt, copy + 0xCu, 0u);
        const u32 next_word = word(rt, next);
        const u32 grandchild = word(rt, next + 0xCu);
        put(rt, copy + 4u, previous);
        put(rt, copy + 8u, 0u);
        put(rt, copy, next_word);
        put(rt, previous + 8u, copy);
        if (grandchild != 0u) put(rt, copy + 0xCu, call_set_value(rt, ctx, 0x08C2605Cu, {owner, grandchild, copy}));
        next = word(rt, next + 8u);
        previous = copy;
    }
    ctx.gpr[2] = created;
    return created;
}

// 0x088CFB14 (a0 = this, a1 = an object): 0x088DA788(word(this), word(this + 0x10)) answers a holder whose float and
// this's +0x144 go to 0x088CFA9C(this, f12, f13) -> f22; 0x088CF414(this, float(this + 0x140)) lands at this + 0x114 and
// 0x088CF4AC(this, f22) at +0x120. The object's virtual +0x1C feeds 0x088CF4F8(this, f0) -> this + 0x118 and
// 0x088CF554(this) -> this + 0x11C. The product of this's +0x11C, +0x114, +0x120 and +0x118, scaled by 1000 and
// 1/60, is compared with zero: above it 0x088CF5F4(this, product, f22, f0 of another +0x1C ask) runs, else this + 0xBC is
// cleared. Answers the scaled product (or zero) in f0.

// 0x088DE740 (a0 = this): 0x088D6FD4(this, 0, 0, -1) starts it, then the loop takes the count from 0x088D9F80(this) while
// the counter is below it: word(this + 0xC0) + the running offset is loaded before 0x088DE24C(this) runs, and each entry
// whose byte at +0x2B4 is set and that 0x088E85E8 accepts gets word(this + 0x90) and word(this + 0x94) through
// 0x088D9C24, its +0x2C8 set to 1, the answers at +0x2D0 / +0x2D4 and the byte cleared; then 0x088D9BBC(this, 0, 0)
// runs. 0x088E7690(word(this + 0x594)) when present, 0x088DC1B8(this, 3), the virtual +0x6C of word(this + 0x148) and the
// virtual +0x18 of word(this + 0x14C) when present finish, then bytes this + 0x21 and this + 0x1E are cleared. v0 is the
// last virtual call's answer.

// 0x088EAC34 (a0 = this, a1 = a flag byte): the +0x9C virtual of word(this + 0x538) decides whether to go on. The
// 0x234-byte block at sp is cleared (0x08B36018); 0x08B08A88 / 0x08B089F8 / 0x08B08AC0 / 0x08B08A70 on word(this + 0xA8)
// fill its head (the word at sp, the byte at sp + 4, a 0x20-byte string at sp + 5 through 0x08B7C830 and 0x088D4808, a
// copy at sp + 0x25 through 0x08B79A88), sp + 0x228 gets the 0x088D4808 answer, sp + 0x22C a halfword and sp + 0x230 this.
// Then the +0x28 virtual of the 0x538 object's vtable runs with (0x538 object, sp, word(this + 0xA8), word(0xA8)'s
// 0x08B08AC0 answer, the 0x088D4808 answer, flag); when it answers nonzero the words at this + 0x560..0x574 are cleared.
// Answers 1 or 0.
void func_088EAC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    SavedRegisters saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u});
    GuestFrame frame(ctx, 0x260u);
    const u32 manager = word(rt, self + 0x538u);
    const u32 accepted = call_virtual(rt, ctx, manager, 0x9Cu, {manager}).v0;
    u32 result = 0u;
    if (accepted != 0u) {
        call_set(rt, ctx, 0x08B36018u, {frame.at(0u), 0u, 0x234u});
        call_set(rt, ctx, 0x08B08A88u, {word(rt, self + 0xA8u)});
        const u32 first = call_set_value(rt, ctx, 0x08B089F8u, {word(rt, self + 0xA8u)});
        put(rt, frame.at(0u), first);
        put8(rt, frame.at(4u), first);
        call_set(rt, ctx, 0x08B7C830u, {frame.at(5u), 0x08C89F2Cu, 0x20u});
        const u32 shared = call_set_value(rt, ctx, 0x088D4808u, {});
        const u32 second = call_set_value(rt, ctx, 0x08B08AC0u, {word(rt, self + 0xA8u)});
        call_set(rt, ctx, 0x08B79A88u, {frame.at(0x25u), second, shared});
        put(rt, frame.at(0x228u), shared);
        const u32 third = call_set_value(rt, ctx, 0x08B08A70u, {word(rt, self + 0xA8u)});
        rt.memory().store16(frame.at(0x22Cu), static_cast<std::uint16_t>(third));
        put(rt, frame.at(0x230u), self);
        const u32 owner = word(rt, self + 0xA8u);
        const u32 handler = call_virtual(rt, ctx, manager, 0x28u,
                                         {manager, frame.at(0u), owner, second, shared, flag}).v0;
        if (handler != 0u) {
            put(rt, self + 0x574u, 0u);
            put(rt, self + 0x560u, 0u);
            put(rt, self + 0x564u, 0u);
            put(rt, self + 0x568u, 0u);
            put(rt, self + 0x570u, 0u);
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

// 0x08978248 (a0 = a scratch object, a1 = a scene, a2 = a count, a3 = a four-pointer block, f12 = a value): when a2 is
// below 4 only the destructor of the scratch object at sp runs (0x08A5B9EC). Otherwise the object 0x08978000 left at sp is
// checked (0x08A5BB7C(0x08CA2F94) for the scene, 0x08CA2F84 for a block pointer) and the four block objects' virtual +0x54
// answers go to 0x089772E0(scene, f12..f15) as f22, f21, f20 and f15, after which the scratch object is released.

} // namespace
} // namespace new_batch_main_552
} // namespace gt::game

#define NEW552(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_552::name, gt::ReturnKind::kind)
NEW552(0x088EAC34u, func_088EAC34, Word);
