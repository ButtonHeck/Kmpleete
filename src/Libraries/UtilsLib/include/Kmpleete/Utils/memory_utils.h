#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"


namespace Kmpleete
{
    namespace Utils
    {
        //! Plaform abstraction for aligned memory allocation, use AlignedFree for this memory
        KMP_NODISCARD KMP_API void* AlignedAlloc(SizeT size, SizeT alignment);

        //! Platform abstraction for aligned memory deallocation, use only for AlignedAlloc-ed memory
        KMP_API void AlignedFree(void* data);
    }
}