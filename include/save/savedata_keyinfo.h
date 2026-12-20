#ifndef __SAVEDATA_KEYINFO_H
#define __SAVEDATA_KEYINFO_H

#include "swantypes.h"

STRUCT_DECLARE(KeyInfo)

ENUM_DECLARE_EX(KeyDifficulty, u32)

enum KeyDifficulty
#ifdef __cplusplus
: u32
#endif
{
    KEYDIFF_EASY = 0x0,
    KEYDIFF_NORMAL = 0x1,
    KEYDIFF_HARD = 0x2,
};

struct KeyInfo {
    u8 field_0x0[40];
    u32 difficulty; // Distinctly NOT KeyDifficulty
    u8 field_0x2c[8];
    u32 uniqueKey;
};

C_DECL_BEGIN

void KeyInfo_Init(KeyInfo*);
KeyDifficulty GetGameDifficulty(KeyInfo*);
void SetGameDifficulty(KeyInfo*, KeyDifficulty);

C_DECL_END

#endif //__SAVEDATA_KEYINFO_H
