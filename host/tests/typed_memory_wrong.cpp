// Each case is a mistake the compiler has to refuse (include/gt/memory.hpp). CTest compiles the file once per case, with WRONG set to its
// number, and looks for the message; with WRONG=0 it must compile.
#include "gt/memory.hpp"

using gt::Ptr;

GT_STRUCT(Wheel, 0x10) {
    GT_STRUCT_BEGIN(Wheel, 0x10)
    GT_MEMBER(float, load, 0x4);
#if WRONG == 1
    GT_MEMBER(gt::u32, late, 0x10);
#elif WRONG == 2
    GT_MEMBER(gt::u32, crooked, 0x6);
#endif
};
GT_STRUCT(Engine, 0x8) {
    GT_STRUCT_BEGIN(Engine, 0x8)
    GT_MEMBER(gt::u32, torque, 0x0);
#if WRONG == 3
    GT_MEMBER(Wheel, wheel, 0x0);
#endif
};

gt::u32 torque(Ptr<Engine> engine) { return engine->torque; }  // a struct is checked where it is used

float use(Ptr<Wheel> wheel) {
#if WRONG == 4
    const Ptr<Engine> engine = wheel;
    return static_cast<float>(engine->torque);
#elif WRONG == 5
    auto load = wheel->load;
    return load;
#elif WRONG == 6
    return Ptr<Engine>(wheel.address)->torque;
#elif WRONG == 7
    const gt::u32 word = wheel->load;
    return static_cast<float>(word);
#else
    return wheel->load;
#endif
}
