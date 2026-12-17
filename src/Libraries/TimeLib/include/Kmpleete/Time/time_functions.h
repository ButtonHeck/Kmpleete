#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"


namespace Kmpleete
{
    //! Utility functions related with the time
    namespace Time
    {
        static constexpr auto DefaultFormat = "%Y-%m-%d %T";

        KMP_NODISCARD KMP_API String GetCurrentTimeString(const char* format = DefaultFormat, bool printMsec = false);
    }
}