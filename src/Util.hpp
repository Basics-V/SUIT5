#pragma once

// swan
#include "swantypes.h"

// Macros
#define STRING(x) #x
#define STR(x) STRING(x)
#define ALIAS(alias, target) \
    __asm__(".globl " #alias "\n\t.equ " #alias ", " #target);

#define INLINE __attribute__((always_inline)) inline
#define ARM __attribute__((target("arm"))) __attribute__ ((noinline))
#define THUMB __attribute__((target("thumb"))) __attribute__ ((noinline))

namespace Util {
    void Printf(const char* format, ...);
    void Error(const char* format, ...);
    void Error();
    void Assert(bool condition);
    void Assert(bool condition, const char* format, ...);

    /*
        WARNING: Util::Breakpoint() is forced inline BKPT #0 instruction.
        melonDS throws a SIGILL when executing this instruction.
        You MUST have "catch signal SIGILL" in the GDB stub.
        Then you will need to manually skip the instruction.

        Or, just use my fork of melonDS that does this for you!
        https://github.com/Basics-V/melonDS/actions
    */
    INLINE void Breakpoint() {
        asm volatile ("BKPT #0");
    }

    constexpr u32 Align(u32 align, u32 addr) {
        return (addr + (align - 1u)) & ~(align - 1u);
    }

    namespace Critical {
        namespace Arm {
            ARM void Enter();
            ARM void Exit();
        }
        THUMB void Enter();
        THUMB void Exit();
    }
}
