#include "Kmpleete/Time/time_functions.h"
#include "Kmpleete/Base/platform.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>


namespace Kmpleete
{
    namespace Time
    {
        String GetCurrentTimeString(const char* format /*= "%Y-%m-%d %T"*/, bool printMsec /*= false*/)
        {
            if (format == nullptr)
            {
                return String();
            }

            const auto nowTimePoint = std::chrono::system_clock::now();
            const auto now = std::chrono::system_clock::to_time_t(nowTimePoint);

            std::stringstream timeStream;

#if defined (KMP_COMPILER_MSVC)
            struct tm buf{};
            localtime_s(&buf, &now);
            timeStream << std::put_time(&buf, format);
#else
            timeStream << std::put_time(localtime(&now), format);
#endif

            if (printMsec)
            {
                const auto nowSinceEpoch = nowTimePoint.time_since_epoch();
                const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(nowSinceEpoch).count() % 1000;
                timeStream << "." << std::setw(3) << std::setfill('0') << milliseconds;
            }

            return timeStream.str();
        }
        //--------------------------------------------------------------------------
    }
}