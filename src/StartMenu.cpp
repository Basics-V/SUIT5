// swan
#include "swantypes.h"
#include "gfl/core/gfl_procsys.h"
#include "gfl/core/gfl_proc_helper.h"

// SUIT5/libs
#include "libs/StartMenu.hpp"

// SUIT5/src
#include "Lib.hpp"
#include "Util.hpp"

namespace Suit5 {
    static StartMenu* startMenu;
    /*
    static StartMenuFactory overriddenFactory;

    // Accessible method
    void StartMenu()
    void SetStartMenuFactory(StartMenuFactory factory) {
        overriddenFactory = factory;
    }
    */

    namespace {
        extern "C" b32 Init(GameProc* proc, u32* state, void* initData, void* procData) {
            Util::Printf("Initing!\n");

            if (!startMenu) {
                // Guard library load
                Lib::DLL* dll = Lib::Load("suit5/StartMenu.dll");
                if (dll) {
                    // Give us enough room for the StartMenu class
                    if (dll->ReserveHeap(sizeof(StartMenu))) {
                        // Allocate and construct the new StartMenu object
                        startMenu = new(dll->Heap()) StartMenu(dll);
                    }
                }
            }

            // Return the InitProc proxy
            if (startMenu)
                return startMenu->ProcInit(proc, state, initData, procData);

            // Do not advance
            return false;
        }
        extern "C" b32 Update(GameProc* proc, u32* state, void* initData, void* procData) {
            Util::Printf("Updating!\n");
            // ...

            if (!startMenu)
                Util::Error();

            return startMenu->ProcUpdate(proc, state, initData, procData);
        }
        extern "C" b32 End(GameProc* proc, u32* state, void* initData, void* procData) {
            Util::Printf("Ending!\n");
            // ...

            Lib::DLL* dll = startMenu->DLL();

            delete startMenu;
            Lib::Free(dll);

            // Do not advance
            return false;
        }
    }
}

// Build and hook GameProc vtable
GameProcFunctions FULL_COPY_START_MENU_PROC_FUNCTIONS = MAKE_PROC_VTBL(
    Suit5::Init,
    Suit5::Update,
    Suit5::End
);
