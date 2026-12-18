#include "text_rendering_application.h"

#include "Kmpleete/Core/main.h"
#include "Kmpleete/Base/exception.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_graphics_parameters.h"
#include "Kmpleete/Graphics/Vulkan/Utils/bits_aliases.h"


namespace Kmpleete
{
    const char* ApplicationProfileSessionPrefix()
    {
        return "TextRendering";
    }
    //--------------------------------------------------------------------------


    namespace Graphics
    {
        void InitializeTextRenderingGraphicsParameters(GraphicsParameters& parameters)
        {
            if (parameters.type == GraphicsBackendType::Vulkan)
            {
                auto& vulkanParameters = dynamic_cast<VulkanGraphicsParameters&>(parameters);

                vulkanParameters.dynamicStateFeatures3.extendedDynamicState3RasterizationSamples = VK_TRUE;
                vulkanParameters.features13.dynamicRendering = VK_TRUE;
                vulkanParameters.features13.synchronization2 = VK_TRUE;

                vulkanParameters.descriptorPoolSizes = {
                    { VKBits::VK_DescriptorType_SampledImage, 2 },
                    { VKBits::VK_DescriptorType_Sampler, 1 },
                    { VKBits::VK_DescriptorType_UniformBuffer, 1 }
                };
                vulkanParameters.maxDescriptorSets = 3 * NumConcurrentFrames;
            }
        }
        //--------------------------------------------------------------------------
    }


    UPtr<Application> CreateApplication(const ProgramOptions& programOptions) KMP_PROFILING(ProfileLevelAlways)
    {
        try
        {
            WindowApplicationParameters parameters = WindowApplicationParameters{
                .applicationParameters = {
                    .applicationName = "Text rendering sandbox",
                    .settingsFilepath = programOptions.GetSettingsFilepath(),
                    .defaultSettingsFileName = "TextRenderingSandbox_settings.json"
                },
                .resizable = true
            };

            Graphics::ClientInitializeGraphicsParametersFn = Graphics::InitializeTextRenderingGraphicsParameters;

            return CreateUPtr<TextRenderingApplication>(parameters);
        }
        catch (const Exception&)
        {
            KMP_LOG_CRITICAL_RAW("CreateApplication: failed to create sandbox instance");
            return nullptr;
        }
    }}
    //--------------------------------------------------------------------------
}
