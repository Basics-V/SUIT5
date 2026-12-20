#ifndef __GFL_STRING_H
#define __GFL_STRING_H

#include "swantypes.h"

STRUCT_DECLARE(StrBuf);

struct StrBuf { // Paideieitor/PW2Code/Headers/defs.h
    u16 charCapacity;
    u16 charCount;
    u32 magic;
    u16 string[];
};

#endif // __GFL_STRING_H
