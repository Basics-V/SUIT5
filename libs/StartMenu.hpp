#pragma once

// swan
#include "swantypes.h"
#include "data/heapid_def.h"
#include "nds/mem.h"
#include "gfl/core/gfl_heap.h"
#include "gfl/core/gfl_procsys.h"
#include "gfl/core/gfl_proc_helper.h"
#include "save/save.h"

// SUIT5/src
#include "src/Lib.hpp"

// Macros
#define PROC_HEAP_SIZE 0x80000

class StartMenu {
    public:
        enum State: u32 {
            INIT,
            END,
            INIT_DISPLAY
        };

        class Button {
            public:
            private:
        };
    private:
        // Module management and heap access
        Lib::DLL* parentDll_;
        Lib::DLL* cellDll_;

        // GFL-related
        GameProc* proc_;
        State* state_;

        // Members stored in subsystem heap space
        struct Work {
            SaveControl* savCtrl;
            bool saveExists;
            struct Blocks {
                TrainerCard* trainerCard;
                TrainerGameInfo* trainerGameInfo;
                CGearData* cGear;
                EventWorkSave* eventWork;
                KeyInfo* keyInfo;
            } blocks;
        }* work;

        // StartMenu internals
        void SetupProc(GameProc* proc);
        void InitWork();
        void FreeWork();
        KeyInfo* FetchKeyInfo();
    public:
        StartMenu(Lib::DLL* dll);
        virtual ~StartMenu();

        // GameProc vtable
        b32 ProcInit(GameProc* proc, u32* state, void* initData, void* procData);
        b32 ProcUpdate(GameProc* proc, u32* state, void* initData, void* procData);
        b32 ProcEnd(GameProc* proc, u32* state, void* initData, void* procData);

        // StartMenu externals
        virtual void Init();

        // Getters/setters
        Lib::DLL* DLL();
        State GetState();
        void SetState(State state);
};
