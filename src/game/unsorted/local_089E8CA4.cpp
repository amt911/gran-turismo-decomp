// Functions that share the helpers of this file.
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// a0 = size, a1 = 4: allocate_memory allocates the block, `ctor` initialises it, then `registrar` takes (this, &block)
// with the block's address stored at 0(sp). s0 holds the block and s1 this, as in the original, and both come back at
// the exit the frame's `lw`s restore; v0 is the registrar's answer.
u32 allocate_construct_register(Game &game, u32 self, u32 size, u32 ctor, u32 registrar) {
    {
        GT_FRAME(0x20u);
        const u32 object = allocate_memory(game, size, 4u);
        call_address(game, ctor, {object});
        put(game, frame.at(0u), object);
        return call_address(game, registrar, {self, frame.at(0u)}).v0;
    }
}

} // namespace

// 0x089E8CA4 (size 0x1F0): allocate + mIconBox_construct, then func_0899AE08(this, &block).
GT_FUNCTION(0x089E8CA4u, mIconBox_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1F0u, 0x089E8ADCu, 0x0899AE08u);
}

// 0x089ED274 (size 0x150): mHScrollbar_construct, then func_08993BF4(this, &block).
GT_FUNCTION(0x089ED274u, mHScrollbar_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x150u, 0x089ED020u, 0x08993BF4u);
}

// 0x089ED798 (size 0x140): mHBox_construct, then func_089FE8D8(this, &block).
GT_FUNCTION(0x089ED798u, mHBox_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x140u, 0x089ED544u, 0x089FE8D8u);
}

// 0x089EFC40 (size 0xE70): mGraphFace_construct, then func_089E119C(this, &block).
GT_FUNCTION(0x089EFC40u, mGraphFace_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0xE70u, 0x089EFB10u, 0x089E119Cu);
}

// 0x089F3CD0 (size 0x280): mFrameImageFace_construct, then func_089E119C(this, &block).
GT_FUNCTION(0x089F3CD0u, mFrameImageFace_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x280u, 0x089F3B58u, 0x089E119Cu);
}

// 0x089F6E00 (size 0xA0): mFadeActor_construct, then func_08A0FD20(this, &block).
GT_FUNCTION(0x089F6E00u, mFadeActor_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0xA0u, 0x089F61A0u, 0x08A0FD20u);
}

// 0x089F9810 (size 0xB8): mFaceColorInterpolator_construct, then func_089D8A60(this, &block).
GT_FUNCTION(0x089F9810u, mFaceColorInterpolator_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0xB8u, 0x089F967Cu, 0x089D8A60u);
}

// 0x089FC670 (size 0x120): mFBox_construct, then func_08A0D868(this, &block).
GT_FUNCTION(0x089FC670u, mFBox_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x120u, 0x089FB954u, 0x08A0D868u);
}

// 0x089FE4A8 (this = a0, argument = a1): base constructor mBox_construct_2(this, argument), vtable words 0x08CC84E0 at +0
// and 0x08CC8738 at +0x38, then a tail call to func_08A17B10(this + 0x120, argument).
// 0x08A02B48 (size 0x120): mComposite_construct, then Holder_copy_7(this, &block).
GT_FUNCTION(0x08A02B48u, mComposite_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x120u, 0x08A02A24u, 0x08969190u);
}

// 0x08A0382C (size 0x120): mComponent_construct, then func_08A013D0(this, &block).
GT_FUNCTION(0x08A0382Cu, mComponent_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x120u, 0x08A035DCu, 0x08A013D0u);
}

// 0x08A041B4 (size 0x40): mColorObject_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A041B4u, mColorObject_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x40u, 0x08A03B64u, 0x08A76AB4u);
}

// 0x08A06730 (size 0xB8): mColorInterpolator_construct, then func_089D8A60(this, &block).
GT_FUNCTION(0x08A06730u, mColorInterpolator_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0xB8u, 0x08A065A0u, 0x089D8A60u);
}

// 0x08A08E98 (size 0x1B0): mColorFace_construct, then Holder_copy_7(this, &block).
GT_FUNCTION(0x08A08E98u, mColorFace_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1B0u, 0x08A08D14u, 0x08969190u);
}

// 0x08A0D96C (size 0x120): mBox_construct, then func_08A013D0(this, &block).
GT_FUNCTION(0x08A0D96Cu, mBox_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x120u, 0x08A0CFC4u, 0x08A013D0u);
}

// 0x08A0EDFC (size 0x20): mAdjustment_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A0EDFCu, mAdjustment_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x20u, 0x08A0E8D0u, 0x08A76AB4u);
}

// 0x08A13E20 (size 0x7C0): Class_08CD0418_construct, then func_089C15F4(this, &block).
// 0x08A1C060 (size 0x1C): mVoucher_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A1C060u, mVoucher_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A1BF20u, 0x08A76AB4u);
}

// 0x08A1CA80 (size 0x1C): mUsbPspCommPSP_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A1CA80u, mUsbPspCommPSP_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A1C94Cu, 0x08A76AB4u);
}

// 0x08A1EB94 (size 0x1C): mSaveDataUtilPSP_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A1EB94u, mSaveDataUtilPSP_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A1EA50u, 0x08A76AB4u);
}

// 0x08A20E30 (size 0x20): mStreamPlayer_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A20E30u, mStreamPlayer_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x20u, 0x08A20A68u, 0x08A76AB4u);
}

// 0x08A21898 (size 0x20): mSoundEffect_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A21898u, mSoundEffect_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x20u, 0x08A21550u, 0x08A76AB4u);
}

// 0x08A222B4 (size 0x18): mSoundContext_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A222B4u, mSoundContext_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x18u, 0x08A21E6Cu, 0x08A76AB4u);
}

// 0x08A25298 (size 0x1C): mEngineSound_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A25298u, mEngineSound_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A25158u, 0x08A76AB4u);
}

// 0x08A2A3D0 (size 0x18): mGameObjectManager_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A2A3D0u, mGameObjectManager_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x18u, 0x08A2A188u, 0x08A76AB4u);
}

// 0x08A2DB28 (size 0x1C): mPDINetworkUserId_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A2DB28u, mPDINetworkUserId_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A2D9E8u, 0x08A76AB4u);
}

// 0x08A318B8 (size 0x1C): mHttp3_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A318B8u, mHttp3_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A31880u, 0x08A76AB4u);
}

// 0x08A32B24 (size 0x430): mXml_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A32B24u, mXml_new_object_2, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x430u, 0x08A32A40u, 0x08A76AB4u);
}

// 0x08A33758 (size 0x20): mTime_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A33758u, mTime_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x20u, 0x08A330E0u, 0x08A76AB4u);
}

// 0x08A3705C (size 0x1C): mRText_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A3705Cu, mRText_new_object, Word, (Game &game, u32 self)) {
    return allocate_construct_register(game, self, 0x1Cu, 0x08A36DA4u, 0x08A76AB4u);
}

} // namespace gt::game
