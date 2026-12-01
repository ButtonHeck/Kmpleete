#pragma once

#include "Kmpleete/Base/types_aliases.h"


namespace Kmpleete
{
    namespace SourceLocation
    {
        //! Compile-time friendly struct for storing postprocessed function signature
        template<SizeT length>
        struct ReplaceResult
        {
            char data[length];
        };
        //--------------------------------------------------------------------------


        //! Helper function to prettify function signature (like remove __cdecl, replace std:: with custom aliases etc.)
        template<SizeT lengthSrc, SizeT lengthRemove, SizeT lengthReplace>
        consteval auto ReplaceString(const char(&src)[lengthSrc], const char(&remove)[lengthRemove], const char(&replace)[lengthReplace])
        {
            constexpr auto removeLen  = lengthRemove - 1;
            constexpr auto replaceLen = lengthReplace - 1;
            static_assert(removeLen > 0, "ReplaceString: 'remove' must not be an empty string");

            constexpr auto srcLengthReadable = lengthSrc - 1;
            constexpr auto maxMatches = srcLengthReadable / removeLen;
            constexpr auto outLength = srcLengthReadable + maxMatches * (replaceLen > removeLen ? replaceLen - removeLen : 0) + 1;
            ReplaceResult<outLength> result = {};

            SizeT srcIndex = 0;
            SizeT dstIndex = 0;
            while (srcIndex < srcLengthReadable)
            {
                SizeT matchIndex = 0;
                while ((matchIndex < removeLen) && (srcIndex + matchIndex < srcLengthReadable) && (src[srcIndex + matchIndex] == remove[matchIndex]))
                {
                    ++matchIndex;
                }

                if (matchIndex == removeLen)
                {
                    for (SizeT i = 0; i < replaceLen; ++i)
                    {
                        result.data[dstIndex++] = replace[i];
                    }
                    srcIndex += removeLen;
                }
                else
                {
                    result.data[dstIndex++] = src[srcIndex++];
                }
            }

            return result;
        }
        //--------------------------------------------------------------------------

        //! Helper function to strip function's full signature to a "ClassName::FunctionName" form,
        //! currently works only for non-templated classes/functions
        template<SizeT lengthSrc>
        consteval auto ShortenFunctionName(const char(&src)[lengthSrc])
        {
            ReplaceResult<lengthSrc> result = {};
            SizeT srcIndex = 0;

            SizeT functionNameEnd = lengthSrc;
            while (srcIndex < lengthSrc - 1)
            {
                if (src[srcIndex] == '(')
                {
                    functionNameEnd = srcIndex;
                    break;
                }
                srcIndex++;
            }

            srcIndex = functionNameEnd;
            bool classLevelNamespaceFound = false;
            SizeT classNameBegin = 0;
            while (srcIndex > 0)
            {
                if (src[srcIndex] == ':')
                {
                    if (not classLevelNamespaceFound)
                    {
                        classLevelNamespaceFound = true;
                        srcIndex--;
                    }
                    else
                    {
                        classNameBegin = srcIndex + 1;
                        break;
                    }
                }
                srcIndex--;
            }

            for (SizeT i = 0; i < (functionNameEnd - classNameBegin); i++)
            {
                result.data[i] = src[i + classNameBegin];
            }

            return result;
        }
        //--------------------------------------------------------------------------
    }
}