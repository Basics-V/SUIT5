// SUIT5/src
#include "src/Util.hpp"

// swan
#include "swantypes.h"
#include "gfl/core/gfl_heap.h"

// Macros
#define GFL_FILE_LINE const char* file = __builtin_FILE(), u16 line = __builtin_LINE()

INLINE void* operator new(std::size_t size, HeapID heapID, GFL_FILE_LINE) {
    return GFL_HeapAllocate(heapID, size, 0, file, line);
}
INLINE void operator delete(void* ptr) noexcept {
    if (ptr) GFL_HeapFree(ptr);
}

INLINE void* operator new[](std::size_t size, HeapID heapID, GFL_FILE_LINE) {
    return GFL_HeapAllocate(heapID, size, 0, file, line);
}
INLINE void operator delete[](void* ptr) noexcept {
    if (ptr) GFL_HeapFree(ptr);
}
