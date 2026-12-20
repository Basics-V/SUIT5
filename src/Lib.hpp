#pragma once

// swan
#include "swantypes.h"

// libRPM
#include "RPM_ModuleManager.h"
#include "RPM_Module.h"

// ExtLib
#include "Heap/exl_MemOperators.h"
#include "Heap/exl_HeapArea.h"
#include "Util/exl_StrEq.h"

namespace Lib {
    class DLL {
        private:
            rpm::Module* module_;
            char* path_;
            void* work_;
            exl::heap::Allocator* heap_;
        public:
            // Constructor and destructor
            DLL(const char*, rpm::Module*);
            ~DLL();

            // No copy semantics
            DLL(const DLL&) = delete;
            DLL& operator=(const DLL&) = delete;

            // No move semantics
            DLL(DLL&&) = delete;
            DLL& operator=(DLL&&) = delete;

            // Members
            DLL* prevNode;
            DLL* nextNode;

            // Functionality
            bool ReserveHeap(u32 size);
            void FreeHeap();
            void Unload();

            // Getters/setters
            char* Path();
            exl::heap::Allocator* Heap();
    };

    void Init_(rpm::mgr::ModuleManager* mgr);
    void Free_();
    DLL* FindLoaded(const char* path);
    DLL* Load(const char* path);
    void Free(DLL* dll);
    rpm::init::ModuleAllocation ReadAlloc(const char* path);
}
