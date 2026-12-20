// C stdlib
#include <cstdarg>
#include <cstdio>

// swan
#include "gfl/debug/gfl_debug.h"

// SUIT5/src
#include "Util.hpp"

// Macros
#ifdef PRINT_PREFIX
    // stdbuf -oL ./melonDS | sed -unE "/abort/p; s/^~ //p"
    #define PREFIX "~ "
#endif // PRINT_PREFIX

namespace Util {
    namespace Log {
        enum Type {
            CONSOLE,
            SCREEN
        };

        // Reimplementation of k::Printf in Hello007/NitroKernel
        void Console(const char* str) {
            #if defined DESMUME
                // https://wiki.desmume.org/index.php?title=Faq
                asm volatile ("MOVS R0, %0" : : "r" (str));
                asm volatile ("SWI #0xFC");
            #elif defined MELONDS
                // https://problemkaputt.de/gbatek-ds-debug-registers-emulator-devkits.htm
                volatile char* nocashCharOut = (volatile char*)0x4FFFA1C;
                while (*str) {
                    *nocashCharOut = *str;
                    #ifdef PRINT_PREFIX
                        if (*str == '\n' && *(str + 1)) {
                            Console(PREFIX);
                        }
                    #endif
                    str++;
                }
            #endif // DESMUME || MELONDS
        }

        void Screen(const char* str) {
            // Not implemented... requires PMC/PrintService
        }

        void VariadicList(const char* format, va_list args, Type type = Type::CONSOLE) {
            #ifdef PRINT_PREFIX
                if (type == Type::CONSOLE)
                    Console(PREFIX);
            #endif
            char outBuffer[256];
            vsnprintf(outBuffer, 256, format, args);
            switch (type) {
                case Type::CONSOLE: {
                    Console(outBuffer);
                    break;
                }
                case Type::SCREEN: {
                    Screen(outBuffer);
                    break;
                }
            }
        }
    }

    // HelloOO7/NitroKernel/src/kPrint.cpp
    void Printf(const char* format, ...) {
        va_list args;
        va_start(args, format);
        Log::VariadicList(format, args);
        va_end(args);
    }

    void Error(const char* format, ...) {
        va_list args;
        va_start(args, format);
        Log::VariadicList(format, args, Log::Type::CONSOLE);
        Log::VariadicList(format, args, Log::Type::SCREEN);
        va_end(args);
        Error();
    }

    void Error() {
        // From gfl/debug/gfl_debug.h
        AssertFailErrorDisp();
    }

    void Assert(bool condition) {
        if (!condition) Error();
    }

    void Assert(bool condition, const char* format, ...) {
        if (!condition) {
            va_list args;
            va_start(args, format);
            Log::VariadicList(format, args, Log::Type::CONSOLE);
            Log::VariadicList(format, args, Log::Type::SCREEN);
            va_end(args);
            Error();
        }
    }

    namespace Critical {
        namespace Arm {
            #define IRQ_BITMASK 0x80
            ARM void Enter() {
                u32 CPSR;
                asm volatile (
                    "MRS %0, CPSR"
                    : "=r" (CPSR)
                    ::
                );
                asm volatile (
                    "MSR CPSR_c, %0"
                    :
                    : "r" (CPSR | IRQ_BITMASK)
                    :
                );
            }
            ARM void Exit() {
                u32 CPSR;
                asm volatile (
                    "MRS %0, CPSR"
                    : "=r" (CPSR)
                    ::
                );
                asm volatile (
                    "MSR CPSR_c, %0"
                    :
                    : "r" (CPSR & ~IRQ_BITMASK)
                    :
                );
            }
        }
        THUMB void Enter() {
            asm volatile (
                "BLX %0"
                :: "r" (&Arm::Enter)
                :
            );
        }
        THUMB void Exit() {
            asm volatile (
                "BLX %0"
                :: "r" (&Arm::Exit)
                :
            );
        }
    }
}
