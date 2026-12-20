#ifndef __OVERLAY_DEF_H
#define __OVERLAY_DEF_H

#include "swantypes.h"
#include "swan_cpp_enum_ops.h"

ENUM_DECLARE(OverlayID)

enum OverlayID
#ifdef __cplusplus
: u32
#endif
{
    OVLID_FIELD_SCRIPT = 12,
    OVLID_FIELD = 36,
    OVLID_STARTMENU = 162,
    OVLID_BATTLE = 167,
    OVLID_SAVEOUTSIDE = 331,
};

#endif // __OVERLAY_DEF_H
