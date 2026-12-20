#pragma once

// swan
#include "swantypes.h"

namespace FileHandler {
    b32 ReadDataFromFile(const char* fileName, u32 bufferSize, u8* buffer, u32 offset);
    u32 GetFileSize(const char* fileName);
}
