#ifndef __SAVE_OUTSIDE_H
#define __SAVE_OUTSIDE_H

#include "swantypes.h"

#include "gfl/core/gfl_heap.h"
#include "save/savedata_keyinfo.h"

STRUCT_DECLARE(SaveOutside)

C_DECL_BEGIN

SaveOutside* SaveOutside_Init(HeapID);
void SaveOutside_ClearData(HeapID);
KeyInfo* SaveOutside_GetKeyBlk(SaveOutside*);

C_DECL_END

#endif // __SAVE_OUTSIDE_H
