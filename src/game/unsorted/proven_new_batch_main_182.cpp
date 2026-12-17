// Main-session batch 182: thirty members of one family — the Adhoc attribute handlers of the script-instance tables
// (each is registered with its attribute name by func_08B87108 / func_08B878E8, batch 313's table). They are drafts, not
// verified: the differential gate decides which of them register.
//
// The family (37 instructions, prologue `addiu $sp, $sp, -0x20` in every member):
//   holder(sp + 4) = create(a1)                  the key source a1 is the caller's, the create only receives the holder
//   object = *(holder); if 0: report_null(text)
//   found = lookup(object)                       the object's own accessor
//   release(holder)                              the temporary key holder
//   value = convert(found)                       the member's own conversion
//   insert(sp + 0, value)                        a value holder built at sp
//   if a0 != sp: assign(a0, *(sp))               the destination is reached through the caller's a0
//   release(sp)                                  v0 = that release's result
// Only create, lookup, convert and the null text differ from member to member; insert is func_08A97A6C or func_08A85B1C
// (both build an integer value object), release func_08A5B9EC and assign func_08A5BAD8 in every member.
//
// Input shapes (config/synth_shapes.txt): the family's a1 is a pointer to the key holder (`lw $s0, 0x0($a1)` in the create's
// tail func_088296FC / func_08A1B4C4 / func_08838F10 …), so every member has a shape line with reg:a1=struct:16 and a
// pointer in its first word. a0 is the destination smart pointer (both read and written through assign); the generator
// always hands a0 a valid arena slot, so no shape line is needed for it.
//
// No names: none has evidence. The call targets keep their addresses; the constants come from each member's own words.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_182 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call with the argument registers set as the original sets them before the `jal` (a0-a3, t0-t3 in order; what is
// not passed keeps the caller's value, which call_guest copies from ctx). Afterwards v0 holds the callee's result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

constexpr u32 kReleaseHolder = 0x08A5B9ECu;  // (holder): releases the holder's object
constexpr u32 kReportNull = 0x08A5BB7Cu;     // (message): the original's null-object assert
constexpr u32 kAssignHolder = 0x08A5BAD8u;   // (holder, object): smart-pointer assignment

// What an attribute handler of this family does, with its own constants.
struct Plan {
    u32 create;     // (holder, key source): builds the key holder from the caller's a1
    u32 lookup;     // (object) → the record the member works on
    u32 convert;    // (record) → the value inserted
    u32 insert;     // (holder, value): builds the value holder at the frame's first word
    u32 null_text;  // the assert's text when the created holder's object is null
};

// The body. v0 ends as the last release's result, as the original's `jr $ra` does.
void insert_converted(Runtime &rt, AllegrexContext &ctx, const Plan &plan) {
    const u32 destination = ctx.gpr[4];
    const u32 key_source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    const u32 result = frame.at(0u);
    (void)call_set(rt, ctx, plan.create, {temporary, key_source});
    const u32 object = word(rt, temporary);
    if (object == 0u) (void)call_set(rt, ctx, kReportNull, {plan.null_text});
    const u32 found = call_set(rt, ctx, plan.lookup, {object});
    (void)call_set(rt, ctx, kReleaseHolder, {temporary});
    const u32 value = call_set(rt, ctx, plan.convert, {found});
    (void)call_set(rt, ctx, plan.insert, {result, value});
    if (destination != result) (void)call_set(rt, ctx, kAssignHolder, {destination, word(rt, result)});
    (void)call_set(rt, ctx, kReleaseHolder, {result});
}

// 0x0882F674: create 0x088297A8, lookup 0x088294D0 (`*(object + 0x18)`), convert 0x0885EA5C, insert 0x08A97A6C.
void func_0882F674(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088297A8u, 0x088294D0u, 0x0885EA5Cu, 0x08A97A6Cu, 0x08C9A2F8u});
}
// 0x0882FCF4: the same plan, convert 0x0885EBDC.
void func_0882FCF4(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088297A8u, 0x088294D0u, 0x0885EBDCu, 0x08A97A6Cu, 0x08C9A2F8u});
}
// 0x0882FD88: convert 0x0885EBFC.
// 0x08833AFC: convert 0x08862A90.
// 0x08839204: create 0x08838FBC, lookup 0x08838DC4, convert 0x08931784, insert 0x08A85B1C, text 0x08C9BBF8.
void func_08839204(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08838FBCu, 0x08838DC4u, 0x08931784u, 0x08A85B1Cu, 0x08C9BBF8u});
}
// 0x08839298: convert 0x0893205C.
void func_08839298(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08838FBCu, 0x08838DC4u, 0x0893205Cu, 0x08A85B1Cu, 0x08C9BBF8u});
}
// 0x08839440: convert 0x08931790.
// 0x088394D4: convert 0x0893170C.
void func_088394D4(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08838FBCu, 0x08838DC4u, 0x0893170Cu, 0x08A85B1Cu, 0x08C9BBF8u});
}
// 0x08839568: convert 0x089318B8.
// 0x088395FC: convert 0x089318C4.
void func_088395FC(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08838FBCu, 0x08838DC4u, 0x089318C4u, 0x08A85B1Cu, 0x08C9BBF8u});
}
// 0x088398D4: convert 0x089316DC.
void func_088398D4(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08838FBCu, 0x08838DC4u, 0x089316DCu, 0x08A85B1Cu, 0x08C9BBF8u});
}
// 0x08841C70: create 0x088418B4, lookup 0x0884177C, convert 0x0888EB90, insert 0x08A5FA8C, text 0x08C9C584.
void func_08841C70(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088418B4u, 0x0884177Cu, 0x0888EB90u, 0x08A5FA8Cu, 0x08C9C584u});
}
// 0x088421FC: convert 0x0888EBBC, insert 0x08848DB8.
void func_088421FC(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088418B4u, 0x0884177Cu, 0x0888EBBCu, 0x08848DB8u, 0x08C9C584u});
}
// 0x08842290: convert 0x0888EBC8, insert 0x0884642C.
// 0x08842324: convert 0x0888EBD4, insert 0x08845694.
void func_08842324(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088418B4u, 0x0884177Cu, 0x0888EBD4u, 0x08845694u, 0x08C9C584u});
}
// 0x08844C88: create 0x088447E8, lookup 0x08844634, convert 0x08893D14, insert 0x08A85B1C, text 0x08C9C948.
void func_08844C88(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088447E8u, 0x08844634u, 0x08893D14u, 0x08A85B1Cu, 0x08C9C948u});
}
// 0x0884DD14: create 0x0884D660, lookup 0x0884D3D8, convert 0x0889779C, insert 0x08A85B1C, text 0x08C9D198.
void func_0884DD14(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x0884D660u, 0x0884D3D8u, 0x0889779Cu, 0x08A85B1Cu, 0x08C9D198u});
}
// 0x0884E468: convert 0x08897094.
// 0x088556D8: create 0x088547C4, lookup 0x08854678, convert 0x088A6028, insert 0x08A85B1C, text 0x08C9E188.
void func_088556D8(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088547C4u, 0x08854678u, 0x088A6028u, 0x08A85B1Cu, 0x08C9E188u});
}
// 0x088564B0: convert 0x088A6144.
void func_088564B0(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088547C4u, 0x08854678u, 0x088A6144u, 0x08A85B1Cu, 0x08C9E188u});
}
// 0x08856544: convert 0x088A5984.
// 0x088574F0: convert 0x088A5804.
// 0x08857704: convert 0x088A7618.
void func_08857704(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x088547C4u, 0x08854678u, 0x088A7618u, 0x08A85B1Cu, 0x08C9E188u});
}
// 0x08A1B720: create 0x08A1B570, lookup 0x08A1B3CC, convert 0x08A1B388, insert 0x08A85B1C, text 0x08CAA104.
// 0x08A1B7B4: convert 0x08A1B390.
// 0x08A1B848: convert 0x08A1B398.
void func_08A1B848(Runtime &rt, AllegrexContext &ctx) {
    insert_converted(rt, ctx, {0x08A1B570u, 0x08A1B3CCu, 0x08A1B398u, 0x08A85B1Cu, 0x08CAA104u});
}
// 0x08A1B8DC: convert 0x08A1B3A0.
// 0x08A1B970: convert 0x08A1B3A8.
// 0x08A1BA04: convert 0x08A1B3B0.
// 0x08A1BC30: convert 0x08A1B3C4.
} // namespace
} // namespace new_batch_main_182
} // namespace gt::game

#define NEW182(address, name) GT_DECOMP(address, gt::game::new_batch_main_182::name, gt::ReturnKind::Word)
NEW182(0x0882F674u, func_0882F674);
NEW182(0x0882FCF4u, func_0882FCF4);
NEW182(0x08839204u, func_08839204);
NEW182(0x08839298u, func_08839298);
NEW182(0x088394D4u, func_088394D4);
NEW182(0x088395FCu, func_088395FC);
NEW182(0x088398D4u, func_088398D4);
NEW182(0x08841C70u, func_08841C70);
NEW182(0x088421FCu, func_088421FC);
NEW182(0x08842324u, func_08842324);
NEW182(0x08844C88u, func_08844C88);
NEW182(0x0884DD14u, func_0884DD14);
NEW182(0x088556D8u, func_088556D8);
NEW182(0x088564B0u, func_088564B0);
NEW182(0x08857704u, func_08857704);
NEW182(0x08A1B848u, func_08A1B848);
