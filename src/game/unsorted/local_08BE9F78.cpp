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

// make_native_method(owner, name..., pair *method_pair, pair *data_pair) with the member's base constructor and vtable: a holder h from
// Symbol_from_text(&h) (the name arguments stay in text-data_pair), a 0x24-byte object (allocate_memory(0x24, 4)) built by
// base(object, &h) and given the vtable, the method pair method_pair[0] / method_pair[1] at +0x14 / +0x18 and data_pair[0] / data_pair[1] at +0x1C / +0x20
// (the original tests method_pair[0] against 0x08B867AC and method_pair[1] against 0, but every path stores the same two words), h
// destroyed (Symbol_release), the object wrapped (func_08A5D414(&w, &object)) and added to the owner
// (call_method_with_resolved_value(owner, &w)), w destroyed.
u32 make_native_method_u32(Game &game, u32 owner, u32 text, u32 method_pair, u32 data_pair, u32 base, u32 vtable) {
    const u32 method = word(game, method_pair);
    const u32 adjust = word(game, method_pair + 4u);
    const u32 data = word(game, data_pair);
    const u32 data_adjust = word(game, data_pair + 4u);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 8u);
    GT_LOCAL(Object_08A7C5C8_1, wrapped, 4u);
    GT_LOCAL(u32, slot, 0u);
    Symbol_from_text(game, &holder, text);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    call_address(game, base, {object, address_of(holder)});
    put(game, object, vtable);
    put(game, object + 0x18u, adjust);
    put(game, object + 0x14u, method);
    put(game, object + 0x20u, data_adjust);
    put(game, object + 0x1Cu, data);
    Symbol_release(game, &holder.symbol);  // text / method_pair as the original leaves them (the method,
                                                                      // the `lui` of 0x08B867AC)
    slot = object;
    func_08A5D414(game, &wrapped.value_holder, address_of(slot));
    call_method_with_resolved_value(game, owner, &wrapped);
    return gt_core_holder_destroy(game, &wrapped.value_holder);
}

// make_native_method(owner, name..., pair *method_pair, pair *data_pair) with the member's base constructor and vtable: a holder h from
// Symbol_from_text(&h) (the name arguments stay in text-data_pair), a 0x24-byte object (allocate_memory(0x24, 4)) built by
// base(object, &h) and given the vtable, the method pair method_pair[0] / method_pair[1] at +0x14 / +0x18 and data_pair[0] / data_pair[1] at +0x1C / +0x20
// (the original tests method_pair[0] against 0x08B867AC and method_pair[1] against 0, but every path stores the same two words), h
// destroyed (Symbol_release), the object wrapped (func_08A5D414(&w, &object)) and added to the owner
// (call_method_with_resolved_value(owner, &w)), w destroyed.
void make_native_method_void(Game &game, u32 owner, u32 text, u32 method_pair, u32 data_pair, u32 base, u32 vtable) {
    const u32 method = word(game, method_pair);
    const u32 adjust = word(game, method_pair + 4u);
    const u32 data = word(game, data_pair);
    const u32 data_adjust = word(game, data_pair + 4u);
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, holder, 8u);
    GT_LOCAL(Object_08A7C5C8_1, wrapped, 4u);
    GT_LOCAL(u32, slot, 0u);
    Symbol_from_text(game, &holder, text);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    call_address(game, base, {object, address_of(holder)});
    put(game, object, vtable);
    put(game, object + 0x18u, adjust);
    put(game, object + 0x14u, method);
    put(game, object + 0x20u, data_adjust);
    put(game, object + 0x1Cu, data);
    Symbol_release(game, &holder.symbol);  // text / method_pair as the original leaves them (the method,
                                                                      // the `lui` of 0x08B867AC)
    slot = object;
    func_08A5D414(game, &wrapped.value_holder, address_of(slot));
    call_method_with_resolved_value(game, owner, &wrapped);
    gt_core_holder_destroy(game, &wrapped.value_holder);
}

} // namespace

// Template of its family (77 more members, batch 142 rows below).
GT_FUNCTION(0x08BE9F78u, func_08BE9F78, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCDD20);
}

GT_FUNCTION(0x08BEA6B8u, func_08BEA6B8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CCDA50);
}

GT_FUNCTION(0x08BEAC80u, make_native_u32_method, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCDD68);
}

GT_FUNCTION(0x08BECC54u, make_void_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCDE50);
}

GT_FUNCTION(0x08BED1F4u, make_u32_native_method, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCDE98);
}

GT_FUNCTION(0x08BEE3F8u, make_void_native_method_2, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCE068);
}

GT_FUNCTION(0x08BF218Cu, func_08BF218C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCE2A0);
}

GT_FUNCTION(0x08BF2FFCu, func_08BF2FFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCE3C0);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BF3198u, func_08BF3198, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCE378);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BF4A18u, func_08BF4A18, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCE730);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BF4F84u, make_u32_native_method_4, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCE778);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BF7E0Cu, make_root_transition_native_method, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, name, method_pair, data_pair, 0x08A98220u, methods_08CCE9E8);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFB53Cu, func_08BFB53C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCEAE0);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFCB60u, func_08BFCB60, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCED20);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFCCFCu, func_08BFCCFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCECD8);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFCE98u, func_08BFCE98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCEC48);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFD034u, func_08BFD034, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCEB28);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFE1E0u, make_native_method_returning_word, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, name, method_pair, data_pair, 0x08A80214u, methods_08CCEEC8);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFE330u, func_08BFE330, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, name, method_pair, data_pair, 0x08A98220u, methods_08CCEE80);
}

// makes a native method object from the method pair and the data pair and passes it to `owner`
GT_FUNCTION(0x08BFF920u, make_u32_native_method_3, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, name, method_pair, data_pair, 0x08A98220u, methods_08CCEFB0);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C03234u, create_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CCF290);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C033D4u, create_mlistbox_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF320);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C04814u, create_minterpolator_native_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF5C8);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C0524Cu, func_08C0524C, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF610);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C06970u, func_08C06970, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF730);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C0860Cu, func_08C0860C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF790);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C09F08u, func_08C09F08, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCF9E8);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C0C650u, func_08C0C650, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCFCF8);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C0FDFCu, func_08C0FDFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCFEB0);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C0FF98u, func_08C0FF98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCFE68);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C107D4u, func_08C107D4, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CCFF40);
}

// makes a native method object from the method and data pairs and hands it to `owner`
GT_FUNCTION(0x08C10C90u, func_08C10C90, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CCFFD8);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C11030u, func_08C11030, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD0020);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C14234u, func_08C14234, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CD0230);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C14388u, func_08C14388, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CD01E8);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C144DCu, func_08C144DC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A98220u, methods_08CD01A0);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C14F9Cu, make_native_void_method, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD0278);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C1E268u, func_08C1E268, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    return make_native_method_u32(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD2120);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C264F4u, func_08C264F4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD3D68);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C26CD4u, func_08C26CD4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD4038);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C26E70u, func_08C26E70, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD3FF0);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C2700Cu, func_08C2700C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD3FA8);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C271A8u, func_08C271A8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD3F60);
}

// makes a native method of `owner` from the method and data pairs given
GT_FUNCTION(0x08C274E0u, func_08C274E0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pair, u32 data_pair)) {
    make_native_method_void(game, owner, holder_source, method_pair, data_pair, 0x08A80214u, methods_08CD3ED0);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C2767Cu, func_08C2767C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD3E88);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C27818u, func_08C27818, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD3E40);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C279B4u, func_08C279B4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD3DF8);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C2D418u, func_08C2D418, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD4460);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C2F3B0u, func_08C2F3B0, Word, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    return make_native_method_u32(game, owner, source, method, data, 0x08A80214u, methods_08CD4848);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C2F840u, func_08C2F840, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD4770);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C387F4u, func_08C387F4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD5AD0);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C38990u, func_08C38990, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD5A88);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C38CC8u, func_08C38CC8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD59F8);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C38E64u, func_08C38E64, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD59B0);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C3919Cu, func_08C3919C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD5920);
}

// gives `owner` a native method object made from `source`; `method` and `data` each point at a word and its adjustment
GT_FUNCTION(0x08C39338u, func_08C39338, Void, (Game &game, Ptr<Object_08808D54> owner, u32 source, u32 method, u32 data)) {
    make_native_method_void(game, owner, source, method, data, 0x08A80214u, methods_08CD58D8);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C394D4u, func_08C394D4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5890);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3980Cu, func_08C3980C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5800);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C399A8u, func_08C399A8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD57B8);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3A928u, func_08C3A928, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5DE8);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3AAC4u, func_08C3AAC4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5DA0);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3ADFCu, func_08C3ADFC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5D10);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3AF98u, func_08C3AF98, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5CC8);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3B2D0u, func_08C3B2D0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5C38);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3B46Cu, func_08C3B46C, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5BF0);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3B608u, func_08C3B608, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5BA8);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3B7A4u, func_08C3B7A4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5B60);
}

// adds to `owner` a native method that returns nothing, made from a method and its data
GT_FUNCTION(0x08C3B940u, func_08C3B940, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, u32 method_pointer, u32 data_pointer)) {
    make_native_method_void(game, owner, holder_source, method_pointer, data_pointer, 0x08A80214u, methods_08CD5B18);
}

} // namespace gt::game
