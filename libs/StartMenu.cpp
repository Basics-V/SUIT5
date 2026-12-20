// SUIT5/src
#include "src/Util.hpp"

// SUIT5/libs
#include "StartMenu.hpp"

// swan
#include "data/overlay_def.h"
#include "gfl/core/gfl_overlay.h"
#include "save/save_outside.h"

// swan (custom, always included last)
#include "gfl/core/gfl_heap_helper.hpp"
#define new new(HEAPID_STARTMENU)

// Class methods
StartMenu::StartMenu(Lib::DLL* dll) {
    parentDll_ = dll;
    proc_ = nullptr;
    state_ = nullptr;
    work = nullptr;
}

StartMenu::~StartMenu() {
    Util::Assert(work == nullptr);
    // ...
}

// GameProc methods
b32 StartMenu::ProcInit(GameProc* proc, u32* state, void* initData, void* procData) {
    // Initialize from the GameProc
    proc_ = proc;
    state_ = reinterpret_cast<State*>(state);

    // Create the procData if it does not exist already
    if (!procData && !work)
        SetupProc(proc);
    Util::Assert(work);

    // Run initializers
    InitWork();

    // Advance state
    SetState(State::INIT_DISPLAY);

    return true;
}

b32 StartMenu::ProcUpdate(GameProc* proc, u32* state, void* initData, void* procData) {
    // work == procData

    //work->

    return GetState() == State::END;
}

b32 StartMenu::ProcEnd(GameProc* proc, u32* state, void* initData, void* procData) {
    return true;
}

void StartMenu::SetupProc(GameProc* proc) {
    // Designate the heap space (works + data + assets ...)
    GFL_HeapCreateChild(HEAPID_USER, HEAPID_STARTMENU, PROC_HEAP_SIZE);

    // Initialize the subsystem with our work (sets procData = work) and clear
    work = (StartMenu::Work*)GFL_ProcInitSubsystem(proc, sizeof(*work), HEAPID_STARTMENU);
    sys_memset(work, 0, sizeof(*work));
}

// StartMenu internals
void StartMenu::InitWork() {
    // Get the SaveControl
    work->savCtrl    = SaveControl_GetInstance();
    work->saveExists = SaveControl_IsDataAlreadyPresent(work->savCtrl);

    // Get the save blocks
    work->blocks = {
        .trainerCard     = getTrainerCardBlkAddress(work->savCtrl),
        .trainerGameInfo = getTrainerGameInfoAddress(work->savCtrl),
        .cGear           = getCGearDataBlkAddress(work->savCtrl),
        .eventWork       = getConstDataBlock(work->savCtrl),
    };

    // Fetch the keyInfo block
    work->blocks.keyInfo = FetchKeyInfo();
}

void StartMenu::FreeWork() {
    // ...
}

KeyInfo* StartMenu::FetchKeyInfo() {
    Util::Assert(work->savCtrl != nullptr);

    // If the data is already loaded, simply return it
    if (SaveControl_IsDataAlreadyPresent(work->savCtrl))
        return getKeyInfoSaveBlk(work->savCtrl);

    // Load the save outside overlay
    OvlManager::Load(OVLID_SAVEOUTSIDE);

    // Init the handler
    SaveOutside* savOut = SaveOutside_Init(HEAPID_STARTMENU);

    // Fetch the key info
    KeyInfo* keyInfo = SaveOutside_GetKeyBlk(savOut);

    // Free the save outside work and unload the overlay
    delete savOut;
    OvlManager::Unload(OVLID_SAVEOUTSIDE);

    return keyInfo;
}

// StartMenu externals
void StartMenu::Init() {
    // Empty for override
}

// Getters/setters
Lib::DLL* StartMenu::DLL() {
    return parentDll_;
}
StartMenu::State StartMenu::GetState() {
    return *state_;
}
void StartMenu::SetState(StartMenu::State state) {
    *state_ = state;
}
