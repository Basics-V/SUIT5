#ifndef __SAVEDATA_TRAINERCARD_H
#define __SAVEDATA_TRAINERCARD_H

#include "swantypes.h"

#include "gfl/str/gfl_string.h"

STRUCT_DECLARE(TrainerCard)

ENUM_DECLARE_EX(Gender, u8)

enum Gender
#ifdef __cplusplus
: u8
#endif
{
    GENDER_MALE = 0x0,
    GENDER_FEMALE = 0x1,
};

struct TrainerCard {
    u16 name[8];
    u8 field_0x10[10];
    u8 field_0x1a;
    u8 field_0x1b;
    u8 field_0x1c;
    Gender gender;
    u8 field_0x1e[2];
};

C_DECL_BEGIN

StrBuf* copyTrainerNameToNewStrbuf(TrainerCard*, HeapID);
void setIDAsUInt(TrainerCard*, u32);
u32 getIDAsUInt(TrainerCard*);
u16 getTrainerID(TrainerCard*);
void setTrainerGender(TrainerCard*, Gender);
Gender getTrainerGender(TrainerCard*);
u16* GetPlayerName(TrainerCard*);
bool TrainerCard_IsPlayerNameBlank(TrainerCard*);
u8 TrainerInfo_GetRegion(TrainerCard*);
void TrainerCard_SetRegion(TrainerCard*, u8);
u8 UnityTowerVisitor_GetCountry(TrainerCard*);
u8 UnityTowerVisitor_GetProvince(TrainerCard*);
void TrainerCard_SetCountryProvince(TrainerCard*, u8 country, u8 province);


C_DECL_END

#endif //__SAVEDATA_TRAINERCARD_H
