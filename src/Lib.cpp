// Credits: Hello007 for NitroKernel, ExtLib, and libRPM

// SUIT5/src
#include "Lib.hpp"
#include "FileHandler.hpp"
#include "Util.hpp"

// Macros
#define WORK_SIZE 0x1000

namespace Lib {
    // Lib static global members
    static rpm::mgr::ModuleManager* moduleMgr;
    static exl::heap::Allocator* heap;
    static void* work;
    static DLL* dllLastNode;

    // Lib::DLL methods
    DLL::DLL(const char* path, rpm::Module* module) {
        module_ = module;
        prevNode = nullptr;
        nextNode = nullptr;
        this->heap_ = nullptr;
        this->work_ = nullptr;
        path_ = static_cast<char*>(heap->Alloc(strlen(path) + 1));
        strcpy(path_, path);
    }

    DLL::~DLL() {
        heap->Free(path_);
    }

    bool DLL::ReserveHeap(u32 size) {
        // Don't allow new heaps
        if (this->work_ || this->heap_)
            return false;

        // Add room for the block header
        size += sizeof(exl::heap::HeapArea);

        // Create memory, guard for failure
        this->work_ = moduleMgr->AllocModuleWorkMemory(size);
        if (!this->work_)
            return false;

        // Allocate the allocator's heap space, guard for failure
        void* heapArea = moduleMgr->AllocModuleWorkMemory(sizeof(exl::heap::HeapArea));
        if (!heapArea) {
            moduleMgr->FreeModuleWorkMemory(this->work_);
            this->work_ = nullptr;
            return false;
        }

        // Allocate and construct the allocator
        this->heap_ = new(heapArea) exl::heap::HeapArea(path_, this->work_, size);

        return true;
    }

    void DLL::FreeHeap() {
        if (this->work_) {
            moduleMgr->FreeModuleWorkMemory(this->work_);
            this->work_ = nullptr;
            this->heap_ = nullptr;
        }
    }

    void DLL::Unload() {
        FreeHeap();
        moduleMgr->UnloadModule(module_);
    }

    // Accessor methods
    char* DLL::Path() {
        return path_;
    }
    exl::heap::Allocator* DLL::Heap() {
        return this->heap_;
    }

    // Lib member methods
    void Init_(rpm::mgr::ModuleManager* mgr) {
        if (moduleMgr)
            Free_();
        moduleMgr = mgr;
        work = mgr->AllocModuleWorkMemory(WORK_SIZE);
        heap = new(mgr->AllocModuleWorkMemory(sizeof(exl::heap::HeapArea))) exl::heap::HeapArea("SUIT5LibWorkHeap", work, WORK_SIZE);
    }
    void Free_() {
        while (dllLastNode) {
            DLL* dll = dllLastNode;
            dll->Unload();
            dllLastNode = dll->prevNode;
            delete dll;
        }

        if (moduleMgr) {
            moduleMgr->FreeModuleWorkMemory(work);
            //delete moduleMgr; // PMC doesn't like it when you delete its ModuleManager LOL
            moduleMgr = nullptr;
        }
    }

    DLL* FindLoaded(const char* path) {
        DLL* dll = dllLastNode;
        while (dll) {
            if (strequal(dll->Path(), path))
                return dll;
            dll = dllLastNode->prevNode;
        }
        return nullptr;
    }

    DLL* Load(const char* path) {
        // Guard nullptr paths
        if (path == nullptr)
            return nullptr;

        // Check if module is already loaded
        DLL* loaded = FindLoaded(path);
        if (loaded)
            return loaded;

        // Load the module's data into memory
        rpm::init::ModuleAllocation moduleData = ReadAlloc(path);
        if (!moduleData)
            return nullptr;

        // Load the module from the data
        rpm::Module* module = moduleMgr->LoadModule(moduleData);

        // Create a new DLL object
        DLL* dll = new(heap) DLL(path, module);

        // Append the DLL to the linked list
        if (dllLastNode) {
            dllLastNode->nextNode = dll;
            dll->prevNode = dllLastNode;
        }
        dllLastNode = dll;

        // Start the module
        moduleMgr->StartModule(module, rpm::FixLevel::INTERNAL_RELOCATIONS);

        return dll;
    }

    void Free(DLL* dll) {
        // Handle linked list
        if (dll->prevNode)
            dll->prevNode->nextNode = dll->nextNode;
        if (dll->nextNode)
            dll->nextNode->prevNode = dll->prevNode;
        if (dll == dllLastNode)
            dllLastNode = dll->prevNode;

        // Unload DLL and free from memory
        dll->Unload();
        delete dll;
    }

    rpm::init::ModuleAllocation ReadAlloc(const char* path) {
        u32 size = FileHandler::GetFileSize(path);
        if (size == 0)
            return nullptr;

        rpm::init::ModuleAllocation alloc = moduleMgr->AllocModule(size);

        if (!FileHandler::ReadDataFromFile(path, size, static_cast<u8*>(alloc), 0)) {
            moduleMgr->FreeModule(static_cast<rpm::Module*>(alloc)); // Improper use but valid behavior
            return nullptr;
        }

        return alloc;
    }
}
