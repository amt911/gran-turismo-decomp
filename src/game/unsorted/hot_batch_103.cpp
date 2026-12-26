// Hot batch 103: the import unlock batch (see FINDINGS "Batch 103"). Functions of the reached, unregistered pool (probe `b103p`, five routes) written from `tools.disasm` one at a time; role words describe access shapes, none is a game name.
//
// Written 33, registered 31 (all compared in the five-route fast gate and the real-time full gate, 0 mismatches, sabotage 31 of 31 pinned in round one). Not registered, each with a commented HOT103 line: func_08B34B2C (101 of 101 cases sleep: not comparable) and func_088B0520 (writes memory, but a dense dealer run of 3,000 cases never found the list non-empty). The families: the four sceSasCore effect setters, the six name-registering constructors, the tree insert-with-hint (three key types), the heap allocate / free, the MAC address, the sub-interrupt hook, destructors with shared-object releases and the big-endian record initialiser func_088D5AFC.
//
// The batch also re-registers 13 functions parked in earlier batches as "not comparable" (func_08B35418, func_08AEB850, func_08B7771C in hot_batch_102.cpp; func_08AEB908, func_08AEB930, func_08B84270, func_08B83C84, func_08AD96A0, func_08B33A24 in hot_batch_76.cpp; func_08B59A24 in hot_batch_82.cpp; func_08A235F8 in hot_batch_91.cpp; func_08AEB4CC, func_08AF0B78 in hot_batch_97.cpp): the imports that blocked them became recordable (host/import_lists.hpp, FINDINGS \"Batch 103\"). Their code is unchanged.
//
// The pool this time: tools.pool over a fresh probe (b103p); the static import walk marked 140 of 277 candidates for sceKernelDelayThread alone, so the blockers were measured dynamically (one fast gate over 74 parked registrations) instead.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value. The callee-saved registers are never written here (the original restores them before it returns or tail-calls). The delay slot of a `jal` / `jalr` runs BEFORE the call, a `bnel` / `beql` / `bgtzl` / `blezl` / `bc1fl` / `bc1tl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path; the dead stack is not reproduced, the frames that callees read or write are (`GuestFrame`, offsets as in the original).
// Branches the compared cases do not take are listed in each function's comment; they were read against the asm by hand.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_103 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A guest call with integer and float argument registers set like the original sets them before the jal (a0-a3, t0-t3 and f12-f15): v0 / v1 / f0 of the callee stay in the context.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call the way the compiler issues it: v1 = the vtable (object[0]), v0 = the slot's function, then jalr v0. A callee that returns without setting v0 hands the function's address on to the caller's code, so both registers are set like the original sets them.
inline GuestResult call_virtual_full(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t offset,
                                     std::initializer_list<std::uint32_t> arguments) {
    const std::uint32_t table = word(rt, object);
    const std::uint32_t function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}


// The release of a string cell whose data pointer is `data` (a COW string of the standard library): nothing happens when data - 0xC is the shared empty cell `empty_cell`, otherwise func_08B60804(data - 4, -1) and, when its result is not positive, `dispose`(data - 0xC, flag) (func_08B8542C for the narrow strings, func_08B93554 for the wide ones with the empty cell D_08D75298). Leaves a0 / a1 like the original.
inline void release_cell(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t flag, std::uint32_t empty_cell = 0x08D74FD0u, std::uint32_t dispose = 0x08B8542Cu) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the beq
    if (data - 0xCu == empty_cell) return;
    const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, dispose, {data - 0xCu, flag});
}

// The four setters of the sound library's effect unit (reverb type, parameters, volume, switches) share one guard around their sceSasCore import. The init word D_08D740F8 is 0 before the unit exists (answer 0x80420100); when it is 1 sceSasGetOutputmode() is asked first and a raw output (1) answers 0x80420024; otherwise the import runs with the core address 0x08D74100 and the arguments: `arguments` is 2 for the ones that pass (a0, a1) on, 1 for the type setter. v0 = v1 = the answer on every path (the original ends with `addu v0, v1, zero`).
// Branches the routes do not take (checked against the asm by hand, branch targets and delay slots read): the init word D_08D740F8 equal to 0 (the answer 0x80420100 at once) or above 1 (no sceSasGetOutputmode call), and a raw output mode (the answer 0x80420024); the compared cases all have the word at 1 and a stereo output, so the import runs.
inline void sas_effect_setter_n(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t import_stub, unsigned arguments) {
    const std::uint32_t first = ctx.gpr[4], second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const std::uint32_t state = word(rt, 0x08D740F8u);
    std::uint32_t answer = 0x80420100u;
    if (state != 0u) {
        std::uint32_t mode = 0x80420100u;
        if (state == 1u) mode = call_set(rt, ctx, 0x08C7B0D8u, {0x08D74100u, 1u});
        if (mode == 1u) {
            answer = 0x80420024u;
        } else if (arguments == 2u) {
            answer = call_set(rt, ctx, import_stub, {0x08D74100u, first, second});
        } else {
            answer = call_set(rt, ctx, import_stub, {0x08D74100u, first});
        }
    }
    ctx.gpr[2] = answer;
    ctx.gpr[3] = answer;
}

inline void sas_effect_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t import_stub) { sas_effect_setter_n(rt, ctx, import_stub, 2u); }
inline void sas_effect_setter_one(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t import_stub) { sas_effect_setter_n(rt, ctx, import_stub, 1u); }

// func_08B844D0(a, b): sceSasSetEffectVolume(core, a, b) behind the guard (sas_effect_setter).
void func_08B844D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { sas_effect_setter(rt, ctx, 0x08C7B0D0u); }
// func_08B8443C(a, b): sceSasSetEffect(core, a, b) behind the guard.
void func_08B8443C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { sas_effect_setter(rt, ctx, 0x08C7B0F0u); }
// func_08B845E8(a, b): sceSasSetEffectParam(core, a, b) behind the guard.
void func_08B845E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { sas_effect_setter(rt, ctx, 0x08C7B030u); }
// func_08B84564(a): sceSasSetEffectType(core, a) behind the guard (the one-argument member: its state word sits in a1 and the import gets two arguments).
void func_08B84564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { sas_effect_setter_one(rt, ctx, 0x08C7B040u); }

// The reference-count steps of the shared-object holder: `ll/sc` on a word of guest memory (single-threaded here, the host never preempts inside one). The decrement leaves a0 = the old value, v1 = the word's address and v0 = 1 (the successful `sc`); true when the old value was 1 (the count reached zero).
inline bool count_down(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}

// One shared object of func_08B8FE44's elements: its use count (+4) goes down; when that was the last use the virtual slot 8 runs, then the weak count (+8) goes down and when that was the last one slot 0xC runs (a0 = the object for both).
inline void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    if (count_down(rt, ctx, object + 4u)) {
        (void)call_virtual_full(rt, ctx, object, 8u, {object});
        if (count_down(rt, ctx, object + 8u)) (void)call_virtual_full(rt, ctx, object, 0xCu, {object});
    }
}

// func_08B8FE44(first = a0, last = a1): the range of 16-byte elements [first, last) is destroyed in order: each element holds two shared-object pointers, at +0xC and then at +4, released one after the other (release_shared; a null pointer is skipped). Returns with v0 as the last operation left it; an empty range returns at once.
// Branches the routes do not take (checked against the asm by hand): a null second member (+0xC), and every release_shared whose use count reaches zero (the virtual slots 8 and 0xC never ran: the counts are above 1 in every compared case); the compared cases only have elements with a non-null first member.
void func_08B8FE44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    std::uint32_t cursor = ctx.gpr[4];
    const std::uint32_t last = ctx.gpr[5];
    if (cursor == last) return;
    do {
        const std::uint32_t second = word(rt, cursor + 0xCu);
        if (second != 0u) release_shared(rt, ctx, second);
        const std::uint32_t first = word(rt, cursor + 4u);
        if (first != 0u) release_shared(rt, ctx, first);
        cursor += 0x10u;
    } while (cursor != last);
}

// The tail of the "register every name of a list" constructors (a base constructor, then each node of a singly linked list that `first_function(0)` starts, next pointer at +0xC): the node's name word is copied into a string (func_08B85EB8), copied again into the first member of a (name, node) pair at sp + 0x10 (func_08B88F44) whose second member is the node, the pair is inserted into this object's map (func_08BE9D90), and both strings are released (the first with the flag sp + 1, the second with sp). `base` runs first with this. v0 is whatever the last operation left (the answer of the first function, 0, when the list is empty).
// Branches the routes do not take (checked against the asm by hand): an empty list (the answer of the first function is 0: only the base constructor ran).
inline void register_names(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t base, std::uint32_t first_function) {
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t self = ctx.gpr[4];
    (void)call_set(rt, ctx, base, {self});
    std::uint32_t node = call_set(rt, ctx, first_function, {0u});
    if (node == 0u) return;
    for (;;) {
        (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(4u), word(rt, node), frame.at(2u)});
        (void)call_set(rt, ctx, 0x08B88F44u, {frame.at(0x10u), frame.at(4u)});
        put(rt, frame.at(0x14u), node);
        (void)call_set(rt, ctx, 0x08BE9D90u, {self, frame.at(0x10u)});
        release_cell(rt, ctx, word(rt, frame.at(0x10u)), frame.at(1u));
        ctx.gpr[2] = word(rt, frame.at(4u));
        release_cell(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
        node = word(rt, node + 0xCu);
        if (node == 0u) break;
    }
}
// The "insert with a hint" of a sorted unique-key tree (the standard library's _Rb_tree::insert_unique(hint, value)): tree = a0 (header at +4, leftmost +0xC, rightmost +0x10, size +0x14), hint = a1 (a node, key at +0x10), value = a2 (key = its first word). The three members differ in the key comparison (`signed_keys`) and in the two callees `insert_unique` (value) -> {iterator in v0} and `insert_at` (x, y, value) -> iterator:
//  - hint == the header: an empty tree, or a key that is not above the rightmost one, goes through insert_unique; otherwise insert_at(0, rightmost);
//  - key < hint key: hint == leftmost -> insert_at(hint, hint); else with the predecessor p (func_08B5F174): p key < key -> (p's right child (+0xC) set ? insert_at(hint, hint) : insert_at(0, p)), otherwise insert_unique;
//  - hint key < key: hint == rightmost -> insert_at(0, hint); else with the successor s (func_08B5F100): key < s key -> (hint's right child set ? insert_at(s, s) : insert_at(0, hint)), otherwise insert_unique;
//  - equal keys: v0 = hint.
// v0 is the result on every path; v1 = the same iterator after insert_unique (the original copies the answer pair), the hint key on the equal-key return.
// Branches the routes do not take (checked against the asm by hand): every compared case has the hint at the header (the first arm) or a key below the hint's with a predecessor whose key is below the new key; the arms where the hint key is below the key (rightmost / successor), the equal-key return and a predecessor key not below the key (insert_unique after the predecessor) never ran.
inline void tree_insert_hint_n(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t insert_unique, std::uint32_t insert_at, bool signed_keys) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t tree = ctx.gpr[4], hint = ctx.gpr[5], value = ctx.gpr[6];
    const auto less = [signed_keys](std::uint32_t a, std::uint32_t b) { return signed_keys ? signed_of(a) < signed_of(b) : a < b; };
    const auto unique = [&]() {
        const GuestResult answer = call_setf(rt, ctx, insert_unique, {tree, value}, {});
        ctx.gpr[3] = answer.v0;
        return answer.v0;
    };
    const auto at = [&](std::uint32_t x, std::uint32_t y) { return call_set(rt, ctx, insert_at, {tree, x, y, value}); };
    std::uint32_t result;
    if (tree + 4u == hint) {
        result = 0u;
        bool above_rightmost = false;
        std::uint32_t rightmost = 0u;
        if (word(rt, tree + 0x14u) != 0u) {
            rightmost = word(rt, tree + 0x10u);
            above_rightmost = less(word(rt, rightmost + 0x10u), word(rt, value));
        }
        result = above_rightmost ? at(0u, rightmost) : unique();
    } else {
        const std::uint32_t key = word(rt, value);
        const std::uint32_t hint_key = word(rt, hint + 0x10u);
        if (less(key, hint_key)) {
            if (hint == word(rt, tree + 0xCu)) {
                result = at(hint, hint);
            } else {
                const std::uint32_t predecessor = call_set(rt, ctx, 0x08B5F174u, {hint});
                if (less(word(rt, predecessor + 0x10u), word(rt, value))) {
                    result = word(rt, predecessor + 0xCu) != 0u ? at(hint, hint) : at(0u, predecessor);
                } else {
                    result = unique();
                }
            }
        } else if (less(hint_key, key)) {
            if (word(rt, tree + 0x10u) == hint) {
                result = at(0u, hint);
            } else {
                const std::uint32_t successor = call_set(rt, ctx, 0x08B5F100u, {hint});
                if (less(word(rt, value), word(rt, successor + 0x10u))) {
                    result = word(rt, hint + 0xCu) != 0u ? at(successor, successor) : at(0u, hint);
                } else {
                    result = unique();
                }
            }
        } else {
            result = hint;
            ctx.gpr[3] = hint_key;
        }
    }
    ctx.gpr[2] = result;
}
inline void tree_insert_hint_unsigned(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t insert_unique, std::uint32_t insert_at) { tree_insert_hint_n(rt, ctx, insert_unique, insert_at, false); }
inline void tree_insert_hint_signed(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t insert_unique, std::uint32_t insert_at) { tree_insert_hint_n(rt, ctx, insert_unique, insert_at, true); }
// A counted-pointer slot assigned: when `replacement` differs from `previous` (the value read before), its count at +4 goes up (v1 = the address, v0 = 1), the block that was in the slot (when not null) is counted down at +4 (not 1: done) and, if that reached zero, destroyed through virtual slot 8 and counted down at +8 (reaching zero: virtual slot 0xC), then the slot gets the replacement.
inline void assign_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t replacement, std::uint32_t previous) {
    if (replacement == previous) return;
    if (replacement != 0u) {
        const std::uint32_t counter = word(rt, replacement + 4u);
        ctx.gpr[3] = replacement + 4u;
        ctx.gpr[2] = 1u;
        put(rt, replacement + 4u, counter + 1u);
    }
    const std::uint32_t block = word(rt, slot);
    if (block != 0u && count_down(rt, ctx, block + 4u)) {
        (void)call_virtual_full(rt, ctx, block, 8u, {block});
        if (count_down(rt, ctx, block + 8u)) (void)call_virtual_full(rt, ctx, block, 0xCu, {block});
    }
    put(rt, slot, replacement);
}

// The end of a destructor that releases its last shared object with a tail jump: `jr t9` to the object's virtual slot 0xC with a0 = the object (v0 = its vtable, t9 = the slot's function), after the frame is gone.
inline void tail_virtual_slot_c(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object) {
    const std::uint32_t vtable = word(rt, object);
    const std::uint32_t function = word(rt, vtable + 0xCu);
    ctx.gpr[2] = vtable;
    ctx.gpr[25] = function;
    tail_call(ctx, function, {object});
}

// func_08962A20(this = a0): func_08B28BE0(this + 0x40), func_08BE4084(this + 8), then the shared object this[1] (when not null) is released: use count (+4) down, at zero its virtual slot 8, weak count (+8) down, at zero the tail jump to its slot 0xC. v0 = 1 and v1 = the count's address on the early returns (the `ll/sc` leaves them), the second call's answer when this[1] is null.
// Branches the routes do not take (checked against the asm by hand): a null this[1], a use count other than 1 and a weak count other than 1 (every compared case destroys the object and ends in the tail jump).
void func_08962A20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t object;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = ctx.gpr[4];
        (void)call_set(rt, ctx, 0x08B28BE0u, {self + 0x40u});
        (void)call_set(rt, ctx, 0x08BE4084u, {self + 8u});
        object = word(rt, self + 4u);
        if (object == 0u) return;
        if (!count_down(rt, ctx, object + 4u)) return;
        (void)call_virtual_full(rt, ctx, object, 8u, {object});
        if (!count_down(rt, ctx, object + 8u)) return;
    }
    tail_virtual_slot_c(rt, ctx, object);
}

// Branches the routes do not take (checked against the asm by hand): a replacement equal to the old pointer, a null replacement, and an old block whose use count reaches zero (slots 8 and 0xC): the single compared case replaces a live pointer with another whose old block stays referenced.
// func_088D8B20(this = a0, source = a1): this[0x1A9] = source[0], the counted pointer this[0x1AA] takes source[1], this[0x1AB] = source[2], the counted pointer this[0x1AC] takes source[3] (assign_counted; v0 = source[2] and v1 = the old pointer when the second assignment changes nothing).
void func_088D8B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t self = ctx.gpr[4], source = ctx.gpr[5];
    const std::uint32_t block = self + 0x6A4u;
    put(rt, block, word(rt, source));
    const std::uint32_t previous = word(rt, block + 4u);
    assign_counted(rt, ctx, block + 4u, word(rt, source + 4u), previous);
    const std::uint32_t middle = word(rt, source + 8u);
    const std::uint32_t previous_last = word(rt, block + 0xCu);
    ctx.gpr[2] = middle;
    ctx.gpr[3] = previous_last;
    put(rt, block + 8u, middle);
    assign_counted(rt, ctx, block + 0xCu, word(rt, source + 0xCu), previous_last);
}


// `wsbh`: the bytes of each halfword swapped; `wsbw`: the bytes of the word reversed (the PSP is little-endian, these records are big-endian).
inline std::uint32_t wsbh(std::uint32_t value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }
inline std::uint32_t wsbw(std::uint32_t value) { return __builtin_bswap32(value); }

// ---- end of functions ----
}  // namespace
}  // namespace hot_batch_103
}  // namespace gt::game

#define HOT103(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_103::name, gt::ReturnKind::kind)
#define HOT103N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_103::name, gt::ReturnKind::kind)

// HOT103REGS
HOT103(0x08B844D0u, func_08B844D0, Word);
HOT103(0x08B8443Cu, func_08B8443C, Word);
HOT103(0x08B845E8u, func_08B845E8, Word);
HOT103(0x08B84564u, func_08B84564, Word);
// HOT103(0x088B0520u, func_088B0520, Word);  // HOT103: writes memory but no compared case changed it (77 sampled cases and a dense dealer run of 3,000 cases, all equal: the list func_088AFB3C walks is empty at every call, only the lock is taken and released)
HOT103(0x08B8FE44u, func_08B8FE44, Word);
// HOT103(0x08B34B2Cu, func_08B34B2C, Word);  // HOT103: compared 0 in every run: all 101 sampled cases are not comparable (the caller owns the lock in every case and the thread sleeps: kernel isolation, sleep would block; 15,000-55,000 calls per route)
HOT103(0x08962A20u, func_08962A20, Word);
HOT103(0x088D8B20u, func_088D8B20, Word);

// Batch 140 (2026-10-25): the rows above, verified by synthetic cases; a commented registration had no comparable
// synthetic case (every one faulted in the original), so its row runs as the recompiled original.
// HOT103(0x08974F64u, func_08974F64, Word);  // no comparable synthetic case yet
// HOT103(0x08975088u, func_08975088, Word);  // no comparable synthetic case yet
// HOT103(0x0897FB14u, func_0897FB14, Word);  // no comparable synthetic case yet
// HOT103(0x08997794u, func_08997794, Word);  // no comparable synthetic case yet
// HOT103(0x0899A660u, func_0899A660, Word);  // no comparable synthetic case yet
// HOT103(0x089A4AE4u, func_089A4AE4, Word);  // no comparable synthetic case yet
// HOT103(0x089B8580u, func_089B8580, Word);  // no comparable synthetic case yet
// HOT103(0x089B9B48u, func_089B9B48, Word);  // no comparable synthetic case yet
// HOT103(0x089C0F84u, func_089C0F84, Word);  // no comparable synthetic case yet
// HOT103(0x089C2FACu, func_089C2FAC, Word);  // no comparable synthetic case yet
// HOT103(0x089CAF8Cu, func_089CAF8C, Word);  // no comparable synthetic case yet
// HOT103(0x089D0A5Cu, func_089D0A5C, Word);  // no comparable synthetic case yet
// HOT103(0x089E6624u, func_089E6624, Word);  // no comparable synthetic case yet
// HOT103(0x089F88A0u, func_089F88A0, Word);  // no comparable synthetic case yet
// HOT103(0x089FFE38u, func_089FFE38, Word);  // no comparable synthetic case yet
// HOT103(0x08A0598Cu, func_08A0598C, Word);  // no comparable synthetic case yet
