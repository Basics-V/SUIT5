#ifndef __SAVE_H
#define __SAVE_H

#include "swantypes.h"
#include "save/save_control.h"
#include "save/savedata_eventwork.h"
#include "save/savedata_cgeardata.h"
#include "save/savedata_trainercard.h"
#include "save/savedata_keysystem.h"
#include "save/savedata_trainergameinfo.h"

C_DECL_BEGIN

SaveControl* SaveControl_GetInstance();
EventWorkSave* getConstDataBlock(SaveControl*);
CGearData* getCGearDataBlkAddress(SaveControl*);
TrainerCard* getTrainerCardBlkAddress(SaveControl*);
KeySystem* getKeyDataBlkAddress(SaveControl*);
KeyInfo* getKeyInfoSaveBlk(SaveControl*);
TrainerGameInfo* getTrainerGameInfoAddress(SaveControl*);

bool SaveControl_IsDataAlreadyPresent(SaveControl*);

C_DECL_END

#endif // __SAVE_H
