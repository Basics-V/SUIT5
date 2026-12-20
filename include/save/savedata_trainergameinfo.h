#ifndef __SAVEDATA_TRAINERGAMEINFO_H
#define __SAVEDATA_TRAINERGAMEINFO_H

#include "swantypes.h"

STRUCT_DECLARE(TrainerGameInfo)

C_DECL_BEGIN

u32 TrainerGameInfo_GetSaveSize();
void TrainerGameInfo_InitSaveData(TrainerGameInfo*);

C_DECL_END

#endif // __SAVEDATA_TRAINERGAMEINFO_H
