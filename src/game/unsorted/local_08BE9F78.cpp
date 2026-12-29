// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// make_native_method(owner, name..., pair *a2, pair *a3) with the member's base constructor and vtable: a holder h from
// func_08A69B3C(&h) (the name arguments stay in a1-a3), a 0x24-byte object (func_08A5BC20(0x24, 4)) built by
// base(object, &h) and given the vtable, the method pair a2[0] / a2[1] at +0x14 / +0x18 and a3[0] / a3[1] at +0x1C / +0x20
// (the original tests a2[0] against 0x08B867AC and a2[1] against 0, but every path stores the same two words), h
// destroyed (func_08A69D68), the object wrapped (func_08A5D414(&w, &object)) and added to the owner
// (func_08A7C5C8(owner, &w)), w destroyed.
u32 make_native_method_u32(Game &game, u32 owner, u32 a1, u32 a2, u32 a3, u32 base, u32 vtable) {
    const u32 method = word(game, a2);
    const u32 adjust = word(game, a2 + 4u);
    const u32 data = word(game, a3);
    const u32 data_adjust = word(game, a3 + 4u);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 8u);
    GT_LOCAL(Object_08A7C5C8_1, wrapped, 4u);
    GT_LOCAL(u32, slot, 0u);
    func_08A69B3C(game, &holder, a1);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    call_address(game, base, {object, address_of(holder)});
    put(game, object, vtable);
    put(game, object + 0x18u, adjust);
    put(game, object + 0x14u, method);
    put(game, object + 0x20u, data_adjust);
    put(game, object + 0x1Cu, data);
    func_08A69D68(game, &holder.f0);  // a1 / a2 as the original leaves them (the method,
                                                                      // the `lui` of 0x08B867AC)
    slot = object;
    func_08A5D414(game, &wrapped.f0, address_of(slot));
    func_08A7C5C8(game, owner, &wrapped);
    return gt_core_holder_destroy(game, &wrapped.f0);
}

// make_native_method(owner, name..., pair *a2, pair *a3) with the member's base constructor and vtable: a holder h from
// func_08A69B3C(&h) (the name arguments stay in a1-a3), a 0x24-byte object (func_08A5BC20(0x24, 4)) built by
// base(object, &h) and given the vtable, the method pair a2[0] / a2[1] at +0x14 / +0x18 and a3[0] / a3[1] at +0x1C / +0x20
// (the original tests a2[0] against 0x08B867AC and a2[1] against 0, but every path stores the same two words), h
// destroyed (func_08A69D68), the object wrapped (func_08A5D414(&w, &object)) and added to the owner
// (func_08A7C5C8(owner, &w)), w destroyed.
void make_native_method_void(Game &game, u32 owner, u32 a1, u32 a2, u32 a3, u32 base, u32 vtable) {
    const u32 method = word(game, a2);
    const u32 adjust = word(game, a2 + 4u);
    const u32 data = word(game, a3);
    const u32 data_adjust = word(game, a3 + 4u);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 8u);
    GT_LOCAL(Object_08A7C5C8_1, wrapped, 4u);
    GT_LOCAL(u32, slot, 0u);
    func_08A69B3C(game, &holder, a1);
    const u32 object = func_08A5BC20(game, 0x24u, 4u);
    call_address(game, base, {object, address_of(holder)});
    put(game, object, vtable);
    put(game, object + 0x18u, adjust);
    put(game, object + 0x14u, method);
    put(game, object + 0x20u, data_adjust);
    put(game, object + 0x1Cu, data);
    func_08A69D68(game, &holder.f0);  // a1 / a2 as the original leaves them (the method,
                                                                      // the `lui` of 0x08B867AC)
    slot = object;
    func_08A5D414(game, &wrapped.f0, address_of(slot));
    func_08A7C5C8(game, owner, &wrapped);
    gt_core_holder_destroy(game, &wrapped.f0);
}

} // namespace

// Template of its family (77 more members, batch 142 rows below).
GT_FUNCTION(0x08BE9F78u, func_08BE9F78, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCDD20);
}

GT_FUNCTION(0x08BEA6B8u, func_08BEA6B8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCDA50);
}

GT_FUNCTION(0x08BEAC80u, func_08BEAC80, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCDD68);
}

GT_FUNCTION(0x08BECC54u, func_08BECC54, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCDE50);
}

GT_FUNCTION(0x08BED1F4u, func_08BED1F4, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCDE98);
}

GT_FUNCTION(0x08BEE3F8u, func_08BEE3F8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE068);
}

GT_FUNCTION(0x08BF218Cu, func_08BF218C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE2A0);
}

GT_FUNCTION(0x08BF2FFCu, func_08BF2FFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE3C0);
}

GT_FUNCTION(0x08BF3198u, func_08BF3198, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE378);
}

GT_FUNCTION(0x08BF4A18u, func_08BF4A18, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE730);
}

GT_FUNCTION(0x08BF4F84u, func_08BF4F84, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCE778);
}

GT_FUNCTION(0x08BF7E0Cu, func_08BF7E0C, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCE9E8);
}

GT_FUNCTION(0x08BFB53Cu, func_08BFB53C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCEAE0);
}

GT_FUNCTION(0x08BFCB60u, func_08BFCB60, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCED20);
}

GT_FUNCTION(0x08BFCCFCu, func_08BFCCFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCECD8);
}

GT_FUNCTION(0x08BFCE98u, func_08BFCE98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCEC48);
}

GT_FUNCTION(0x08BFD034u, func_08BFD034, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCEB28);
}

GT_FUNCTION(0x08BFE1E0u, func_08BFE1E0, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCEEC8);
}

GT_FUNCTION(0x08BFE330u, func_08BFE330, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCEE80);
}

GT_FUNCTION(0x08BFF920u, func_08BFF920, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCEFB0);
}

GT_FUNCTION(0x08C03234u, func_08C03234, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCF290);
}

GT_FUNCTION(0x08C033D4u, func_08C033D4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF320);
}

GT_FUNCTION(0x08C04814u, func_08C04814, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF5C8);
}

GT_FUNCTION(0x08C0524Cu, func_08C0524C, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF610);
}

GT_FUNCTION(0x08C06970u, func_08C06970, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF730);
}

GT_FUNCTION(0x08C0860Cu, func_08C0860C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF790);
}

GT_FUNCTION(0x08C09F08u, func_08C09F08, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCF9E8);
}

GT_FUNCTION(0x08C0C650u, func_08C0C650, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCFCF8);
}

GT_FUNCTION(0x08C0FDFCu, func_08C0FDFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCFEB0);
}

GT_FUNCTION(0x08C0FF98u, func_08C0FF98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCFE68);
}

GT_FUNCTION(0x08C107D4u, func_08C107D4, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A98220u, methods_08CCFF40);
}

GT_FUNCTION(0x08C10C90u, func_08C10C90, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CCFFD8);
}

GT_FUNCTION(0x08C11030u, func_08C11030, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD0020);
}

GT_FUNCTION(0x08C14234u, func_08C14234, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A98220u, methods_08CD0230);
}

GT_FUNCTION(0x08C14388u, func_08C14388, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A98220u, methods_08CD01E8);
}

GT_FUNCTION(0x08C144DCu, func_08C144DC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A98220u, methods_08CD01A0);
}

GT_FUNCTION(0x08C14F9Cu, func_08C14F9C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD0278);
}

GT_FUNCTION(0x08C1E268u, func_08C1E268, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD2120);
}

GT_FUNCTION(0x08C264F4u, func_08C264F4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3D68);
}

GT_FUNCTION(0x08C26CD4u, func_08C26CD4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD4038);
}

GT_FUNCTION(0x08C26E70u, func_08C26E70, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3FF0);
}

GT_FUNCTION(0x08C2700Cu, func_08C2700C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3FA8);
}

GT_FUNCTION(0x08C271A8u, func_08C271A8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3F60);
}

GT_FUNCTION(0x08C274E0u, func_08C274E0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3ED0);
}

GT_FUNCTION(0x08C2767Cu, func_08C2767C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3E88);
}

GT_FUNCTION(0x08C27818u, func_08C27818, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3E40);
}

GT_FUNCTION(0x08C279B4u, func_08C279B4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD3DF8);
}

GT_FUNCTION(0x08C2D418u, func_08C2D418, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD4460);
}

GT_FUNCTION(0x08C2F3B0u, func_08C2F3B0, Word, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    return make_native_method_u32(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD4848);
}

GT_FUNCTION(0x08C2F840u, func_08C2F840, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD4770);
}

GT_FUNCTION(0x08C387F4u, func_08C387F4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5AD0);
}

GT_FUNCTION(0x08C38990u, func_08C38990, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5A88);
}

GT_FUNCTION(0x08C38CC8u, func_08C38CC8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD59F8);
}

GT_FUNCTION(0x08C38E64u, func_08C38E64, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD59B0);
}

GT_FUNCTION(0x08C3919Cu, func_08C3919C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5920);
}

GT_FUNCTION(0x08C39338u, func_08C39338, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD58D8);
}

GT_FUNCTION(0x08C394D4u, func_08C394D4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5890);
}

GT_FUNCTION(0x08C3980Cu, func_08C3980C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5800);
}

GT_FUNCTION(0x08C399A8u, func_08C399A8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD57B8);
}

GT_FUNCTION(0x08C3A928u, func_08C3A928, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5DE8);
}

GT_FUNCTION(0x08C3AAC4u, func_08C3AAC4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5DA0);
}

GT_FUNCTION(0x08C3ADFCu, func_08C3ADFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5D10);
}

GT_FUNCTION(0x08C3AF98u, func_08C3AF98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5CC8);
}

GT_FUNCTION(0x08C3B2D0u, func_08C3B2D0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5C38);
}

GT_FUNCTION(0x08C3B46Cu, func_08C3B46C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5BF0);
}

GT_FUNCTION(0x08C3B608u, func_08C3B608, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5BA8);
}

GT_FUNCTION(0x08C3B7A4u, func_08C3B7A4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5B60);
}

GT_FUNCTION(0x08C3B940u, func_08C3B940, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, u32 a2, u32 a3)) {
    make_native_method_void(game, owner, a1, a2, a3, 0x08A80214u, methods_08CD5B18);
}

} // namespace gt::game
