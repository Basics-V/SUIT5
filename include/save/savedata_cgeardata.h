#ifndef __SAVEDATA_CGEARDATA_H
#define __SAVEDATA_CGEARDATA_H

#include "swantypes.h"

STRUCT_DECLARE(CGearData)

ENUM_DECLARE_EX(CGearIcon, u8)

enum CGearIcon
#ifdef __cplusplus
: u8
#endif
{
    CGEAR_CIRCLE = 0x0,
    CGEAR_STAR = 0x1,
    CGEAR_CROSS = 0x2,
    CGEAR_PIKA = 0x3,
    CGEAR_HEXAGON = 0x4,
};

struct CGearData {
    u8 field_0x0[6];
    bool isOn;
    bool isUnlocked;
    u8 field_0x8[3];
    CGearIcon iconType;
    u16 skinCRC;
    bool isVisible;
    u8 field_0xf[37]; // Padding?
};

C_DECL_BEGIN

void CGear_InitSaveData(CGearData*);
u32 CGear_GetSaveDataSize();
void CGear_SetUnlockedFlag(CGearData*, bool);
bool IsCGearUnlocked(CGearData*);
void CGear_SetIconType(CGearData*, CGearIcon);
CGearIcon CGear_GetIconType(CGearData*);
void CGear_SetSkinDisplay(CGearData*, bool isVisible);
bool CGear_IsVisible(CGearData*);
void CGear_SetSkinCRC(CGearData*, u16);
u16 CGear_GetSkinCRC(CGearData*);
void CGear_SetOnFlag(CGearData*, bool);
bool CGear_IsOn(CGearData*);

C_DECL_END

#endif //__SAVEDATA_CGEARDATA_H
