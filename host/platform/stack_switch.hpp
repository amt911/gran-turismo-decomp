// Going on in another stack: what is different for each processor of the turns in turns.cpp, its only user. Android, among others, has no `ucontext`.
#pragma once

#if defined(__aarch64__) && !defined(GT_TURNS_UCONTEXT)

#include <cstddef>
#include <cstdint>

// What a function may not change for the one that called it (the procedure call standard of ARM): x19 to x30, the stack, the low half of v8 to v15;
// and how numbers are rounded. It is left in the stack that is put aside, in the order of Kept.
asm(R"(
    .text
    .p2align 2
    .hidden gt_turns_change
    .globl gt_turns_change
    .type gt_turns_change, %function
gt_turns_change:
    sub sp, sp, #176
    stp x19, x20, [sp, #0]
    stp x21, x22, [sp, #16]
    stp x23, x24, [sp, #32]
    stp x25, x26, [sp, #48]
    stp x27, x28, [sp, #64]
    stp x29, x30, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mrs x9, fpcr
    str x9, [sp, #160]
    mov x9, sp
    str x9, [x0]
    mov sp, x1
    ldr x9, [sp, #160]
    msr fpcr, x9
    ldp d14, d15, [sp, #144]
    ldp d12, d13, [sp, #128]
    ldp d10, d11, [sp, #112]
    ldp d8, d9, [sp, #96]
    ldp x29, x30, [sp, #80]
    ldp x27, x28, [sp, #64]
    ldp x25, x26, [sp, #48]
    ldp x23, x24, [sp, #32]
    ldp x21, x22, [sp, #16]
    ldp x19, x20, [sp, #0]
    add sp, sp, #176
    ret
    .size gt_turns_change, . - gt_turns_change

    .hidden gt_turns_enter
    .globl gt_turns_enter
    .type gt_turns_enter, %function
gt_turns_enter:
    .cfi_startproc
    .cfi_undefined x30
    blr x19
    brk #1
    .cfi_endproc
    .size gt_turns_enter, . - gt_turns_enter
)");

extern "C" void gt_turns_change(void **from, void *to);
extern "C" void gt_turns_enter();  // the first function of a stack: nobody called it, and the search for who catches an exception ends there

namespace gt::turns {

struct Place {
    void *stack{};
};

struct Kept {
    std::uint64_t x19_to_x28[10], x29, x30;
    double d8_to_d15[8];
    std::uint64_t rounding, unused;
};
static_assert(sizeof(Kept) == 176u);

// The first time that somebody goes on in `place`, it is at the start of `begin`, which does not return.
inline void prepare(Place &place, char *low, std::size_t bytes, void (*begin)()) {
    const std::uintptr_t top = (reinterpret_cast<std::uintptr_t>(low) + bytes) & ~std::uintptr_t{15u};
    Kept *kept = reinterpret_cast<Kept *>(top) - 1;
    *kept = {};
    kept->x19_to_x28[0] = reinterpret_cast<std::uintptr_t>(begin);
    kept->x30 = reinterpret_cast<std::uintptr_t>(&gt_turns_enter);
    asm("mrs %0, fpcr" : "=r"(kept->rounding));
    place.stack = kept;
}

inline void change(Place &from, Place &to) { gt_turns_change(&from.stack, to.stack); }

}  // namespace gt::turns

#else

#include <ucontext.h>

#include <cstddef>

namespace gt::turns {

struct Place {
    ucontext_t at{};
};

inline void prepare(Place &place, char *low, std::size_t bytes, void (*begin)()) {
    getcontext(&place.at);
    place.at.uc_stack.ss_sp = low;
    place.at.uc_stack.ss_size = bytes;
    place.at.uc_link = nullptr;
    makecontext(&place.at, begin, 0);
}

inline void change(Place &from, Place &to) { swapcontext(&from.at, &to.at); }

}  // namespace gt::turns

#endif
