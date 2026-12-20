#ifndef __SAVEDATA_KEYSYSTEM_H
#define __SAVEDATA_KEYSYSTEM_H

#include "swantypes.h"

#include "save/savedata_keyinfo.h"

STRUCT_DECLARE(KeySystem)

C_DECL_BEGIN

u32 KeySystem_GetSaveSize();
void KeySystem_InitSaveData(KeySystem*);
KeyInfo* KeySystem_GetKeyInfo(KeySystem*);

C_DECL_END

#endif // __SAVEDATA_KEYSYSTEM_H
