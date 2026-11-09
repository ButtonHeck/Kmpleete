#include "Kmpleete/Graphics/Vulkan/Utils/extension_functions.h"
#include "Kmpleete/Log/log.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Graphics
    {
        template<typename FunctionType>
        KMP_NODISCARD static bool LoadExtensionFunction(FunctionType& functionPointer, VkInstance instance, const char* functionName) KMP_PROFILING(ProfileLevelImportant)
        {
            functionPointer = (FunctionType)vkGetInstanceProcAddr(instance, functionName);
            if (functionPointer == nullptr)
            {
                KMP_LOG_CRITICAL_RAW("VKCommands: failed to load {} function", functionName);
                return false;
            }
            return true;
        }}
        //--------------------------------------------------------------------------


#if not defined (KMP_CONFIG_TYPE_PRODUCTION)
        /*static*/ PFN_vkCreateDebugUtilsMessengerEXT VKCommands::CreateDebugUtilsMessengerEXT = nullptr;
        /*static*/ PFN_vkDestroyDebugUtilsMessengerEXT VKCommands::DestroyDebugUtilsMessengerEXT = nullptr;
#endif
        /*static*/ PFN_vkCmdSetRasterizationSamplesEXT VKCommands::CmdSetRasterizationSamplesEXT = nullptr;
        /*static*/ PFN_vkCmdSetDepthClampEnableEXT VKCommands::CmdSetDepthClampEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetDepthClipEnableEXT VKCommands::CmdSetDepthClipEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetDepthClampRangeEXT VKCommands::CmdSetDepthClampRangeEXT = nullptr;
        /*static*/ PFN_vkCmdSetLineStippleEnableEXT VKCommands::CmdSetLineStippleEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetLineRasterizationModeEXT VKCommands::CmdSetLineRasterizationModeEXT = nullptr;
        /*static*/ PFN_vkCmdSetDiscardRectangleEnableEXT VKCommands::CmdSetDiscardRectangleEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetDiscardRectangleEXT VKCommands::CmdSetDiscardRectangleEXT = nullptr;
        /*static*/ PFN_vkCmdSetDiscardRectangleModeEXT VKCommands::CmdSetDiscardRectangleModeEXT = nullptr;
        /*static*/ PFN_vkCmdSetSampleLocationsEnableEXT VKCommands::CmdSetSampleLocationsEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetSampleLocationsEXT VKCommands::CmdSetSampleLocationsEXT = nullptr;
        /*static*/ PFN_vkCmdSetSampleMaskEXT VKCommands::CmdSetSampleMaskEXT = nullptr;
        /*static*/ PFN_vkCmdSetFragmentShadingRateKHR VKCommands::CmdSetFragmentShadingRateKHR = nullptr;
        /*static*/ PFN_vkCmdSetColorWriteEnableEXT VKCommands::CmdSetColorWriteEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetColorWriteMaskEXT VKCommands::CmdSetColorWriteMaskEXT = nullptr;
        /*static*/ PFN_vkCmdSetColorBlendEnableEXT VKCommands::CmdSetColorBlendEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetColorBlendEquationEXT VKCommands::CmdSetColorBlendEquationEXT = nullptr;
        /*static*/ PFN_vkCmdSetPolygonModeEXT VKCommands::CmdSetPolygonModeEXT = nullptr;
        /*static*/ PFN_vkCmdSetAlphaToCoverageEnableEXT VKCommands::CmdSetAlphaToCoverageEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetAlphaToOneEnableEXT VKCommands::CmdSetAlphaToOneEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetLogicOpEnableEXT VKCommands::CmdSetLogicOpEnableEXT = nullptr;
        /*static*/ PFN_vkCmdSetLogicOpEXT VKCommands::CmdSetLogicOpEXT = nullptr;
        /*static*/ PFN_vkCmdSetProvokingVertexModeEXT VKCommands::CmdSetProvokingVertexModeEXT = nullptr;
        /*static*/ PFN_vkCmdSetVertexInputEXT VKCommands::CmdSetVertexInputEXT = nullptr;
        /*static*/ PFN_vkCreateShadersEXT VKCommands::CreateShadersEXT = nullptr;
        /*static*/ PFN_vkDestroyShaderEXT VKCommands::DestroyShaderEXT = nullptr;
        /*static*/ PFN_vkCmdBindShadersEXT VKCommands::CmdBindShadersEXT = nullptr;


        /*static*/
        bool VKCommands::LoadExtensionFunctions(VkInstance instance) KMP_PROFILING(ProfileLevelAlways)
        {
#if not defined (KMP_CONFIG_TYPE_PRODUCTION)
            if (not LoadExtensionFunction<PFN_vkCreateDebugUtilsMessengerEXT>(CreateDebugUtilsMessengerEXT, instance, "vkCreateDebugUtilsMessengerEXT") ||
                not LoadExtensionFunction<PFN_vkDestroyDebugUtilsMessengerEXT>(DestroyDebugUtilsMessengerEXT, instance, "vkDestroyDebugUtilsMessengerEXT"))
            {
                return false;
            }
#endif

            if (not LoadExtensionFunction<PFN_vkCmdSetRasterizationSamplesEXT>(CmdSetRasterizationSamplesEXT, instance, "vkCmdSetRasterizationSamplesEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDepthClampEnableEXT>(CmdSetDepthClampEnableEXT, instance, "vkCmdSetDepthClampEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDepthClipEnableEXT>(CmdSetDepthClipEnableEXT, instance, "vkCmdSetDepthClipEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDepthClampRangeEXT>(CmdSetDepthClampRangeEXT, instance, "vkCmdSetDepthClampRangeEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetLineStippleEnableEXT>(CmdSetLineStippleEnableEXT, instance, "vkCmdSetLineStippleEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetLineRasterizationModeEXT>(CmdSetLineRasterizationModeEXT, instance, "vkCmdSetLineRasterizationModeEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDiscardRectangleEnableEXT>(CmdSetDiscardRectangleEnableEXT, instance, "vkCmdSetDiscardRectangleEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDiscardRectangleEXT>(CmdSetDiscardRectangleEXT, instance, "vkCmdSetDiscardRectangleEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetDiscardRectangleModeEXT>(CmdSetDiscardRectangleModeEXT, instance, "vkCmdSetDiscardRectangleModeEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetSampleLocationsEnableEXT>(CmdSetSampleLocationsEnableEXT, instance, "vkCmdSetSampleLocationsEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetSampleLocationsEXT>(CmdSetSampleLocationsEXT, instance, "vkCmdSetSampleLocationsEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetSampleMaskEXT>(CmdSetSampleMaskEXT, instance, "vkCmdSetSampleMaskEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetFragmentShadingRateKHR>(CmdSetFragmentShadingRateKHR, instance, "vkCmdSetFragmentShadingRateKHR") ||
                not LoadExtensionFunction<PFN_vkCmdSetColorWriteEnableEXT>(CmdSetColorWriteEnableEXT, instance, "vkCmdSetColorWriteEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetColorWriteMaskEXT>(CmdSetColorWriteMaskEXT, instance, "vkCmdSetColorWriteMaskEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetColorBlendEnableEXT>(CmdSetColorBlendEnableEXT, instance, "vkCmdSetColorBlendEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetColorBlendEquationEXT>(CmdSetColorBlendEquationEXT, instance, "vkCmdSetColorBlendEquationEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetPolygonModeEXT>(CmdSetPolygonModeEXT, instance, "vkCmdSetPolygonModeEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetAlphaToCoverageEnableEXT>(CmdSetAlphaToCoverageEnableEXT, instance, "vkCmdSetAlphaToCoverageEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetAlphaToOneEnableEXT>(CmdSetAlphaToOneEnableEXT, instance, "vkCmdSetAlphaToOneEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetLogicOpEnableEXT>(CmdSetLogicOpEnableEXT, instance, "vkCmdSetLogicOpEnableEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetLogicOpEXT>(CmdSetLogicOpEXT, instance, "vkCmdSetLogicOpEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetProvokingVertexModeEXT>(CmdSetProvokingVertexModeEXT, instance, "vkCmdSetProvokingVertexModeEXT") ||
                not LoadExtensionFunction<PFN_vkCmdSetVertexInputEXT>(CmdSetVertexInputEXT, instance, "vkCmdSetVertexInputEXT") ||
                not LoadExtensionFunction<PFN_vkCreateShadersEXT>(CreateShadersEXT, instance, "vkCreateShadersEXT") ||
                not LoadExtensionFunction<PFN_vkDestroyShaderEXT>(DestroyShaderEXT, instance, "vkDestroyShaderEXT") ||
                not LoadExtensionFunction<PFN_vkCmdBindShadersEXT>(CmdBindShadersEXT, instance, "vkCmdBindShadersEXT"))
            {
                return false;
            }

            return true;
        }}
        //--------------------------------------------------------------------------
    }
}