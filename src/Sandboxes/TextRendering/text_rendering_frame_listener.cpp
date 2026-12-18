#include "text_rendering_frame_listener.h"

#include "Kmpleete/Application/application_context.h"
#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_unicode_map.h"
#include "Kmpleete/Utils/function_utils.h"
#include "Kmpleete/Utils/string_utils.h"
#include "Kmpleete/Utils/vector_utils.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Graphics/image.h"
#include "Kmpleete/Graphics/Text/font.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_graphics_base.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_graphics_backend.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_physical_device.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_logical_device.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_context.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_renderer.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_descriptor_set_manager.h"
#include "Kmpleete/Graphics/Vulkan/Command/vulkan_command_pool.h"
#include "Kmpleete/Graphics/Vulkan/Pipeline/vulkan_graphics_pipeline_parameters.h"
#include "Kmpleete/Graphics/Vulkan/Delegates/vulkan_image_creator_delegate.h"
#include "Kmpleete/Graphics/Vulkan/Delegates/vulkan_format_delegate.h"
#include "Kmpleete/Graphics/Vulkan/Utils/function_utils.h"
#include "Kmpleete/Graphics/Vulkan/Utils/initializers.h"
#include "Kmpleete/Graphics/Vulkan/Utils/presets.h"
#include "Kmpleete/Graphics/Vulkan/Utils/bits_aliases.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/named_bool.h"
#include "Kmpleete/ImGui/helper_functions.h"
#include "Kmpleete/ImGui/scope_guards.h"
#include "Kmpleete/ImGui/context_vulkan.h"
#include "Kmpleete/ImGui/implementation_glfw_vulkan.h"
#include "Kmpleete/Assets/assets_manager.h"
#include "Kmpleete/Assets/font_asset_manager.h"
#include "Kmpleete/Assets/font_asset.h"
#include "Kmpleete/Time/time_functions.h"
#include "Kmpleete/Log/log.h"


namespace Kmpleete
{
    static constexpr auto FontDSLayout_SID = "FontAtlasLayout_DS"_sid;
    static constexpr auto TransformsDSLayout_SID = "TransformsLayout_DS"_sid;
    static constexpr auto FontDS_SID = "FontAtlas_Set"_sid;
    static constexpr auto Font2DS_SID = "FontAtlas2_Set"_sid;
    static constexpr auto TransformsDS_SID = "Transforms_Set"_sid;

    static constexpr auto PipelineLayout_SID = "PipelineLayout"_sid;
    static constexpr auto Pipeline_SID = "TextRendering_Pipeline"_sid;
    static constexpr auto PipelineLayoutDynamic_SID = "PipelineLayoutDynamic"_sid;
    static constexpr auto PipelineDynamic_SID = "TextRendering_PipelineDynamic"_sid;

    static constexpr auto VertexShader_SID = "TextRendering_vertex"_sid;
    static constexpr auto VertexShaderDynamic_SID = "TextRenderingDynamic_vertex"_sid;
    static constexpr auto FragmentShader_SID = "TextRendering_fragment"_sid;

    static constexpr auto TextureFontAtlas_SID = "texture_font_atlas"_sid;

    static constexpr auto SamplerBindingIndex = 0;
    static constexpr auto TextureBindingIndex = 1;
    static constexpr auto TransformsBindingIndex = 0;

    static constexpr auto VertexBufferBinding = 0;

    static constexpr auto VertexPositionAttributeIndex = 0;
    static constexpr auto VertexUVAttributeIndex = 1;
    static constexpr auto VertexColorAttributeIndex = 2;

    static constexpr auto MS_ColorAttachment = "color_attachment_ms"_sid;
    static constexpr auto MS_DepthStencilAttachment = "depth_attachment_ms"_sid;

    static constexpr auto VertexBuffer_SID = "vertex_buffer"_sid;
    static constexpr auto VertexBufferDynamic_SID = "vertex_buffer_dynamic"_sid;
    static constexpr auto TransformsUniformBuffer_SID = "transforms_buffer"_sid;

    static constexpr auto TranslationDomain = ToStringID(KMP_TR_DOMAIN_TEXT_RENDERING);

    static constexpr auto TextLayerTagFirst = 0;
    static constexpr auto TextLayerTagSecond = 1;

    static auto drawLayer1 = true;
    static auto drawLayer2 = true;
    static auto drawFontDefault = true;
    static auto drawFontOpenSans = true;


    using namespace Graphics::VKBits;


    TextRenderingFrameListener::TextRenderingFrameListener(FrameListenerManager& frameListenerManager, Window& mainWindow, Graphics::GraphicsBackend& graphicsBackend, 
                                                           Assets::AssetsManager& assetsManager, Localization::LocalizationManager& localizationManager, Graphics::TextManager& textManager)
        : FrameListener(frameListenerManager, "main_frame_listener"_sid, 0)
        , _mainWindow(mainWindow)
        , _graphicsBackend(graphicsBackend)
        , _assetsManager(assetsManager)
        , _localizationManager(localizationManager)
        , _textManager(textManager)
        , _imguiImpl(nullptr)
        , _windowContentScaleHandler(_eventDispatcher, KMP_BIND(TextRenderingFrameListener::_OnWindowContentScaleEvent))
        , _textStaticRenderDataChangeHandler(_eventDispatcher, KMP_BIND(TextRenderingFrameListener::_OnTextStaticRenderDataChangeEvent))
        , _localeChangeHandler(_eventDispatcher, KMP_BIND(TextRenderingFrameListener::_OnLocaleChangeEvent))
    {
        _FillDictionary();
        _Initialize();
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_Initialize()
    {
        const auto& vulkanPhysicalDevice = dynamic_cast<const Graphics::VulkanPhysicalDevice&>(_graphicsBackend.GetPhysicalDevice());
        auto& vulkanDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());

        _GenerateTextVertices();
        _UpdateTextBuffer(true);
        _CreateDynamicTextBuffer();
        _InitializeUniformBuffers(vulkanDevice);
        _InitializePipeline(vulkanDevice, vulkanPhysicalDevice.GetVulkanContext());
        _InitializeImGui();
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_InitializeUniformBuffers(Graphics::VulkanLogicalDevice& vulkanDevice)
    {
        const auto& defaultFontAsset = _assetsManager.GetFontAssetManager().GetAsset(Assets::FontAssetManager::DefaultFontSID);
        const auto currentLocaleSid = _localizationManager.GetLocaleSID();
        const auto& defaultFontAtlasTexture = defaultFontAsset.GetAtlasTexture(currentLocaleSid);
        auto& descriptorSetManager = vulkanDevice.GetDescriptorSetManager();
        const auto& samplersStorage = vulkanDevice.GetSamplersStorage();
        auto& vulkanBufferManager = vulkanDevice.GetBufferManager();

        VkDescriptorSetLayoutBinding samplerLayoutBinding{ SamplerBindingIndex, VK_DescriptorType_Sampler, 1, VK_ShaderStage_Fragment };
        VkDescriptorSetLayoutBinding textureLayoutBinding{ TextureBindingIndex, VK_DescriptorType_SampledImage, 1, VK_ShaderStage_Fragment };
        VkDescriptorSetLayoutBinding transformsLayoutBinding{ TransformsBindingIndex, VK_DescriptorType_UniformBuffer, 1, VK_ShaderStage_Vertex };

        const auto fontRenderingLayout = descriptorSetManager.AddDescriptorSetLayout(FontDSLayout_SID, { samplerLayoutBinding, textureLayoutBinding });
        descriptorSetManager.AllocateDescriptorSets(fontRenderingLayout, FontDS_SID, 1, "per frame"_true);
        descriptorSetManager.AllocateDescriptorSets(fontRenderingLayout, Font2DS_SID, 1, "per frame"_true);
        const auto transformsLayout = descriptorSetManager.AddDescriptorSetLayout(TransformsDSLayout_SID, { transformsLayoutBinding });
        descriptorSetManager.AllocateDescriptorSets(transformsLayout, TransformsDS_SID, 1, "per frame"_true);

        descriptorSetManager.SetSamplerDescriptor(FontDS_SID, 0, "per frame"_true, samplersStorage.GetSampler(Graphics::SamplerDefaultLinearSid), SamplerBindingIndex);
        descriptorSetManager.SetSampledImageDescriptor(
            FontDS_SID, 0, "per frame"_true,
            dynamic_cast<const Graphics::VulkanTexture&>(defaultFontAtlasTexture.value().get()).GetVkImageView(), TextureBindingIndex
        );

        descriptorSetManager.SetSamplerDescriptor(Font2DS_SID, 0, "per frame"_true, samplersStorage.GetSampler(Graphics::SamplerDefaultLinearSid), SamplerBindingIndex);
        descriptorSetManager.SetSampledImageDescriptor(
            Font2DS_SID, 0, "per frame"_true,
            dynamic_cast<const Graphics::VulkanTexture&>(_assetsManager.GetFontAssetManager().GetAsset("OpenSans-Regular.ttf"_sid).GetAtlasTexture(_localizationManager.GetLocaleSID()).value().get()).GetVkImageView(), TextureBindingIndex
        );

        const auto& dynamicRenderData = _textManager.GetDynamicTextRenderData();
        const auto transformsBufferSize = sizeof(dynamicRenderData.transforms);
        vulkanBufferManager.CreateUniformBuffer(TransformsUniformBuffer_SID, transformsBufferSize, "per frame"_true);
        for (auto i = 0; i < Graphics::NumConcurrentFrames; i++)
        {
            auto transformsBuffer = vulkanBufferManager.GetBuffer(TransformsUniformBuffer_SID, i);
            transformsBuffer->Map();
            descriptorSetManager.SetUniformBufferDescriptor(TransformsDS_SID, 0, "per frame"_true, i, *transformsBuffer, transformsBuffer->GetSize(), 0, TransformsBindingIndex);
        }
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_InitializePipeline(Graphics::VulkanLogicalDevice& vulkanDevice, const Graphics::VulkanContext& vulkanContext)
    {
        auto& textureAttachmentManager = vulkanDevice.GetTextureAttachmentManager();
        textureAttachmentManager.AddTextureColorAttachment(MS_ColorAttachment, vulkanContext.surfaceFormatLinear.format, VK_ImageUsage_TransientAttachment);
        textureAttachmentManager.AddTextureDepthStencilAttachment(MS_DepthStencilAttachment, vulkanContext.defaultDepthFormat);

        auto& pipelineManager = vulkanDevice.GetPipelineManager();
        pipelineManager.AddPipelineLayoutWithSetsSids(PipelineLayout_SID, { FontDSLayout_SID });
        pipelineManager.AddPipelineLayoutWithSetsSids(PipelineLayoutDynamic_SID, { FontDSLayout_SID, TransformsDSLayout_SID }, { { VK_ShaderStage_Vertex, 0, sizeof(UInt32) } });

        auto& shaderManager = vulkanDevice.GetShaderManager();
        shaderManager.AddShaderModules({
            { VertexShader_SID, Filepath(KMP_SANDBOX_RESOURCES_FOLDER).append("spv/text_rendering.vert.spv"), Graphics::ShaderSourceType::BinaryFile, ShaderCompiler::ShaderType::Vertex },
            { VertexShaderDynamic_SID, Filepath(KMP_SANDBOX_RESOURCES_FOLDER).append("spv/text_rendering_dynamic.vert.spv"), Graphics::ShaderSourceType::BinaryFile, ShaderCompiler::ShaderType::Vertex },
            { FragmentShader_SID, Filepath(KMP_SANDBOX_RESOURCES_FOLDER).append("spv/text_rendering.frag.spv"), Graphics::ShaderSourceType::BinaryFile, ShaderCompiler::ShaderType::Fragment }
        });


        const auto shaderStages = shaderManager.GetShaderStageCreateInfos({
            { VertexShader_SID, VK_ShaderStage_Vertex, "main" },
            { FragmentShader_SID, VK_ShaderStage_Fragment, "main" }
        });
        auto pipelineParams = Graphics::VulkanGraphicsPipelineParameters();
        pipelineParams.SetRenderingDepthStencilFormats(vulkanContext.defaultDepthFormat, vulkanContext.defaultDepthFormat);
        pipelineParams.AddColorAttachmentInfo(vulkanContext.surfaceFormatLinear.format, Graphics::VKPresets::ColorBlendAttachmentState_AlphaBlending);
        pipelineParams.AddShaderStages(shaderStages);
        pipelineParams.AddVertexBufferAttributesBindings(*vulkanDevice.GetBufferManager().GetVertexBuffer(VertexBuffer_SID), VertexBufferBinding);
        pipelineParams.AddDynamicStates({ VK_Dynamic_Viewport, VK_Dynamic_Scissor, VK_Dynamic_RasterizationSamples });
        pipelineManager.AddGraphicsPipeline(Pipeline_SID, PipelineLayout_SID, pipelineParams, ApplicationContext::GetApplicationDataPath() / "text_rendering_pipeline_cache.bin");


        const auto shaderStagesDynamic = shaderManager.GetShaderStageCreateInfos({
            { VertexShaderDynamic_SID, VK_ShaderStage_Vertex, "main" },
            { FragmentShader_SID, VK_ShaderStage_Fragment, "main" }
        });
        auto pipelineParamsDynamic = Graphics::VulkanGraphicsPipelineParameters();
        pipelineParamsDynamic.SetRenderingDepthStencilFormats(vulkanContext.defaultDepthFormat, vulkanContext.defaultDepthFormat);
        pipelineParamsDynamic.AddColorAttachmentInfo(vulkanContext.surfaceFormatLinear.format, Graphics::VKPresets::ColorBlendAttachmentState_AlphaBlending);
        pipelineParamsDynamic.AddShaderStages(shaderStagesDynamic);
        pipelineParamsDynamic.AddVertexBufferAttributesBindings(*vulkanDevice.GetBufferManager().GetVertexBuffer(VertexBufferDynamic_SID), VertexBufferBinding);
        pipelineParamsDynamic.AddDynamicStates({ VK_Dynamic_Viewport, VK_Dynamic_Scissor, VK_Dynamic_RasterizationSamples });
        pipelineManager.AddGraphicsPipeline(PipelineDynamic_SID, PipelineLayoutDynamic_SID, pipelineParamsDynamic, ApplicationContext::GetApplicationDataPath() / "text_rendering_dynamic_pipeline_cache.bin");
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_InitializeImGui()
    {
        const auto isFramebufferAutoScaled = _mainWindow.IsWaylandWindow() || _mainWindow.IsCocoaWindow();
        const auto contentScale = isFramebufferAutoScaled ? 1.0f : _mainWindow.GetContentScale();
        const auto fontDensity = _mainWindow.GetContentScale();

        ImGuiUtils::Context* context = nullptr;
        if (_graphicsBackend.GetType() == Graphics::GraphicsBackendType::Vulkan)
        {
            const auto& vulkanBackend = dynamic_cast<const Graphics::VulkanGraphicsBackend&>(_graphicsBackend);
            const auto& physicalDevice = dynamic_cast<const Graphics::VulkanPhysicalDevice&>(_graphicsBackend.GetPhysicalDevice());
            auto& logicalDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());

            logicalDevice.GetDescriptorSetManager().AllocateAuxDescriptorPool("ImGui_Pool"_sid, 100, {
                { VK_DescriptorType_Sampler, 100 },
                { VK_DescriptorType_CombinedImageSampler, 100 },
                { VK_DescriptorType_SampledImage, 100 },
                { VK_DescriptorType_StorageImage, 100 },
                { VK_DescriptorType_UniformTexelBuffer, 100 },
                { VK_DescriptorType_StorageTexelBuffer, 100 },
                { VK_DescriptorType_UniformBuffer, 100 },
                { VK_DescriptorType_StorageBuffer, 100 },
                { VK_DescriptorType_UniformBufferDynamic, 100 },
                { VK_DescriptorType_StorageBufferDynamic, 100 },
                { VK_DescriptorType_InputAttachment, 100 }
                });

            const auto viewportEnabled = not _mainWindow.IsWaylandWindow();

            ImGui_ImplVulkan_InitInfo initInfo{};
            initInfo.Instance = vulkanBackend.GetVkInstance();
            initInfo.PhysicalDevice = physicalDevice.GetVkPhysicalDevice();
            initInfo.Device = logicalDevice.GetVkDevice();
            initInfo.QueueFamily = physicalDevice.GetVulkanContext().graphicsFamilyIndex;
            initInfo.Queue = logicalDevice.GetGraphicsQueue().GetVkQueue();
            initInfo.PipelineCache = VK_NULL_HANDLE;
            initInfo.DescriptorPool = logicalDevice.GetDescriptorSetManager().GetAuxDescriptorPool("ImGui_Pool"_sid);
            initInfo.Allocator = VK_NULL_HANDLE;
            initInfo.MinImageCount = Graphics::NumConcurrentFrames;
            initInfo.ImageCount = Graphics::NumConcurrentFrames;
            initInfo.CheckVkResultFn = nullptr;
            initInfo.UseDynamicRendering = true;
            initInfo.MSAASamples = logicalDevice.GetMultisampling();
            initInfo.PipelineRenderingCreateInfo = Graphics::VKUtils::InitVkPipelineRenderingCreateInfoKHR();
            initInfo.PipelineRenderingCreateInfo.colorAttachmentCount = 1;
            initInfo.PipelineRenderingCreateInfo.pColorAttachmentFormats = &physicalDevice.GetVulkanContext().surfaceFormatLinear.format;
            initInfo.PipelineRenderingCreateInfo.depthAttachmentFormat = physicalDevice.GetVulkanContext().defaultDepthFormat;
            initInfo.PipelineRenderingCreateInfo.stencilAttachmentFormat = physicalDevice.GetVulkanContext().defaultDepthFormat;
            context = new ImGuiUtils::ContextVulkan(_mainWindow.GetImplPointer(), Graphics::GraphicsBackendTypeToString(_graphicsBackend.GetType()), "docking"_false, viewportEnabled, contentScale, fontDensity, initInfo);
            context->configName = "TextRendering_imgui.ini";
        }
        _imguiImpl.reset(ImGuiUtils::ImGuiImplementation::CreateImpl(context));

        const auto& defaultFontAsset = _assetsManager.GetFontAssetManager().GetAsset(Assets::FontAssetManager::DefaultFontSID);
        _imguiImpl->AddFont(defaultFontAsset.GetFont().GetBuffer(), 15);
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::Update(KMP_MB_UNUSED float frameTimestep, KMP_MB_UNUSED bool applicationIsIconified)
    {
        const auto currentTime = Time::GetCurrentTimeString(Time::DefaultFormat, "print msec"_true);
        _textManager.SetBufferText("text1_dynamic"_sid, currentTime);

        static int degree = 0;
        const auto* rotatingTextBuffer = _textManager.GetBuffer("text2_dynamic"_sid);
        if (rotatingTextBuffer)
        {
            // Vertex positions are stored in NDC, so a plain rotation spins the text around the NDC
            // origin (screen center). To perform a mathematically strict rotation in screen pixels
            // around the text's own center the transform is built as:
            //   PixelsToNDC * Translate(centerPx) * Rotate(angle) * Translate(-centerPx) * NDCToPixels
            // i.e. vertices are converted from NDC to pixels, rotated around the text center in
            // pixel space (no aspect-ratio induced shear) and converted back to NDC.
            const auto& viewport = _graphicsBackend.GetViewport(rotatingTextBuffer->parameters.viewportSid);
            const auto& metrics = rotatingTextBuffer->buffer.metrics;
            if (viewport.size.x > 0.0f && viewport.size.y > 0.0f)
            {
                // The metrics bounding box is expressed in absolute (pixel) coordinates
                const auto boundingBoxCenterPx = metrics.boundingBox.GetCenter();

                // NDC [-1, 1] -> pixels [0, size]:  px = (ndc + 1) * size / 2
                const auto ndcToPixels = glm::scale(Math::IdentityMatrix, Math::Vec3F{ viewport.size.x * 0.5f, viewport.size.y * 0.5f, 1.0f })
                    * glm::translate(Math::IdentityMatrix, Math::Vec3F{ 1.0f, 1.0f, 0.0f });
                // pixels [0, size] -> NDC [-1, 1]:  ndc = px / size * 2 - 1
                const auto pixelsToNdc = glm::translate(Math::IdentityMatrix, Math::Vec3F{ -1.0f, -1.0f, 0.0f })
                    * glm::scale(Math::IdentityMatrix, Math::Vec3F{ 2.0f / viewport.size.x, 2.0f / viewport.size.y, 1.0f });

                Math::Mat4 rotateAroundCenterPx = glm::translate(Math::IdentityMatrix, Math::Vec3F{ boundingBoxCenterPx, 0.0f });
                rotateAroundCenterPx = glm::rotate(rotateAroundCenterPx, glm::radians(float(degree)), Math::UnitVectorZ);
                rotateAroundCenterPx = glm::translate(rotateAroundCenterPx, Math::Vec3F{ -boundingBoxCenterPx, 0.0f });

                const auto rotatingTextTransform = pixelsToNdc * rotateAroundCenterPx * ndcToPixels;
                _textManager.SetBufferTransform("text2_dynamic"_sid, rotatingTextTransform);
            }
        }
        ++degree %= 360;

        _textManager.UpdateDynamicRenderData(false);
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::Render()
    {
        _RenderTexts();
        _RenderImGui();
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_RenderTexts()
    {
        const auto& vulkanGraphicsBackend = dynamic_cast<const Graphics::VulkanGraphicsBackend&>(_graphicsBackend);
        const auto& vulkanDevice = vulkanGraphicsBackend.GetLogicalDevice();
        const auto& vulkanTextureAttachmentManager = vulkanDevice.GetTextureAttachmentManager();
        const auto& vulkanBufferManager = vulkanDevice.GetBufferManager();
        const auto& renderer = vulkanDevice.GetRenderer();
        const auto drawArea = VkRect2D{ VkOffset2D{.x = 0, .y = 0 }, vulkanDevice.GetCurrentExtent() };
        const auto viewport = Graphics::VKUtils::CreateViewport(_graphicsBackend.GetViewport());
        const auto& descriptorSetManager = vulkanDevice.GetDescriptorSetManager();
        const auto& textRenderData = _textManager.GetStaticTextRenderData();
        const auto& textDynamicRenderData = _textManager.GetDynamicTextRenderData();
        const auto currentBufferIndex = vulkanGraphicsBackend.GetCurrentBufferIndex();

        vulkanBufferManager.GetVertexBuffer(VertexBufferDynamic_SID)->CopyToMappedMemory(
            0, 
            (void*)textDynamicRenderData.renderData.vertices.data(), 
            textDynamicRenderData.renderData.vertices.size() * sizeof(Graphics::GlyphVertex)
        );
        vulkanBufferManager.GetBuffer(TransformsUniformBuffer_SID, currentBufferIndex)->CopyToMappedMemory(
            0,
            (void*)textDynamicRenderData.transforms.data(),
            sizeof(textDynamicRenderData.transforms)
        );


        auto colorImageBarrierParameters = Graphics::VKPresets::MemoryBarrierParameters_ColorAttachment_PrepareWriting;
        renderer.InsertImageMemoryBarrier(vulkanTextureAttachmentManager.GetTextureAttachment(MS_ColorAttachment), colorImageBarrierParameters);

        auto imageBarrierParameters = Graphics::VKPresets::MemoryBarrierParameters_DepthStencil_PrepareWriting;
        renderer.InsertImageMemoryBarrier(vulkanTextureAttachmentManager.GetTextureAttachment(MS_DepthStencilAttachment), imageBarrierParameters);

        auto preset = Graphics::VKPresets::RenderingAttachmentInfo_Color_ClearStore;
        preset.clearValue.color = { 1.0f, 1.0f, 1.0f, 0.0f };
        const auto colorAttachmentInfo = vulkanTextureAttachmentManager.GetRenderingAttachmentInfo(
            preset,
            MS_ColorAttachment, 0ULL, VK_Resolve_Average, VK_ImageLayout_AttachmentOptimal, "swapchain image for non-MSAA"_true, "use swapchain SRGB"_false
        );
        const auto depthStencilAttachmentInfo = vulkanTextureAttachmentManager.GetRenderingAttachmentInfo(
            Graphics::VKPresets::RenderingAttachmentInfo_DepthStencil_ClearStore,
            MS_DepthStencilAttachment, 0ULL, VK_Resolve_None, VK_ImageLayout_DontCare
        );

        renderer.BeginRendering(drawArea, { colorAttachmentInfo }, depthStencilAttachmentInfo);
        renderer.SetViewport(viewport);
        renderer.SetScissor(drawArea);
        renderer.SetRasterizationSamples(vulkanDevice.GetMultisampling());


        renderer.BindGraphicsPipeline(Pipeline_SID);
        renderer.BindVertexBuffers(VertexBufferBinding, { vulkanDevice.GetBufferManager().GetVertexBuffer(VertexBuffer_SID)->GetVkBuffer() }, { 0 });
        if (textRenderData.clustersRanges.contains({ Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst }) && (drawFontDefault || drawLayer1))
        {
            renderer.BindDescriptorSets(PipelineLayout_SID, 0, { descriptorSetManager.GetDescriptorSet(FontDS_SID, 0, "per frame"_true) });
            const auto& clusterRangeData = textRenderData.clustersRanges.at({ Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }
        if (textRenderData.clustersRanges.contains({ Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond }) && (drawFontDefault || drawLayer2))
        {
            renderer.BindDescriptorSets(PipelineLayout_SID, 0, { descriptorSetManager.GetDescriptorSet(FontDS_SID, 0, "per frame"_true) });
            const auto& clusterRangeData = textRenderData.clustersRanges.at({ Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }
        if (textRenderData.clustersRanges.contains({ "OpenSans-Regular.ttf"_sid, TextLayerTagFirst }) && (drawFontOpenSans || drawLayer1))
        {
            renderer.BindDescriptorSets(PipelineLayout_SID, 0, { descriptorSetManager.GetDescriptorSet(Font2DS_SID, 0, "per frame"_true) });
            const auto& clusterRangeData = textRenderData.clustersRanges.at({ "OpenSans-Regular.ttf"_sid, TextLayerTagFirst });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }
        if (textRenderData.clustersRanges.contains({ "OpenSans-Regular.ttf"_sid, TextLayerTagSecond }) && (drawFontOpenSans || drawLayer2))
        {
            renderer.BindDescriptorSets(PipelineLayout_SID, 0, { descriptorSetManager.GetDescriptorSet(Font2DS_SID, 0, "per frame"_true) });
            const auto& clusterRangeData = textRenderData.clustersRanges.at({ "OpenSans-Regular.ttf"_sid, TextLayerTagSecond });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }

        renderer.BindGraphicsPipeline(PipelineDynamic_SID);
        renderer.BindVertexBuffers(VertexBufferBinding, { vulkanDevice.GetBufferManager().GetVertexBuffer(VertexBufferDynamic_SID)->GetVkBuffer() }, { 0 });
        if (textDynamicRenderData.renderData.clustersRanges.contains({ Assets::FontAssetManager::DefaultFontSID, "text1_dynamic"_sid }))
        {
            const auto dynamicTransformIndex = _textManager.GetBufferTransformIndex("text1_dynamic"_sid);
            renderer.BindDescriptorSets(PipelineLayoutDynamic_SID, 0, { 
                descriptorSetManager.GetDescriptorSet(FontDS_SID, 0, "per frame"_true), 
                descriptorSetManager.GetDescriptorSet(TransformsDS_SID, 0, "per frame"_true)
            });
            renderer.PushConstants(PipelineLayoutDynamic_SID, VK_ShaderStage_Vertex, 0, sizeof(UInt32), &dynamicTransformIndex);
            const auto& clusterRangeData = textDynamicRenderData.renderData.clustersRanges.at({ Assets::FontAssetManager::DefaultFontSID, "text1_dynamic"_sid });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }
        if (textDynamicRenderData.renderData.clustersRanges.contains({ Assets::FontAssetManager::DefaultFontSID, "text2_dynamic"_sid }))
        {
            const auto dynamicTransformIndex = _textManager.GetBufferTransformIndex("text2_dynamic"_sid);
            renderer.BindDescriptorSets(PipelineLayoutDynamic_SID, 0, {
                descriptorSetManager.GetDescriptorSet(FontDS_SID, 0, "per frame"_true),
                descriptorSetManager.GetDescriptorSet(TransformsDS_SID, 0, "per frame"_true)
                });
            renderer.PushConstants(PipelineLayoutDynamic_SID, VK_ShaderStage_Vertex, 0, sizeof(UInt32), &dynamicTransformIndex);
            const auto& clusterRangeData = textDynamicRenderData.renderData.clustersRanges.at({ Assets::FontAssetManager::DefaultFontSID, "text2_dynamic"_sid });
            renderer.Draw(clusterRangeData.vertexCount, 1, clusterRangeData.vertexOffset, 0);
        }

        renderer.EndRendering();
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_RenderImGui()
    {
        auto& vulkanDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());
        const auto& vulkanTextureAttachmentManager = vulkanDevice.GetTextureAttachmentManager();
        auto commandBuffer = vulkanDevice.GetRenderer().GetCurrentCommandBuffer();
        const auto& renderer = vulkanDevice.GetRenderer();
        const auto drawArea = VkRect2D{ VkOffset2D{.x = 0, .y = 0 }, vulkanDevice.GetCurrentExtent() };

        _imguiImpl->NewFrame();

        static constexpr auto controlsWindowFlags =
            ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDocking;

        const auto imguiScale = ImGui::GetMainViewport()->DpiScale;
        const auto imguiViewportPos = ImGui::GetMainViewport()->WorkPos;
        const auto imguiViewportSize = ImGui::GetMainViewport()->WorkSize;
        const auto imguiSettingsWindowWidth = 400 * imguiScale;
        const auto imguiWindowPos = ImVec2{ imguiViewportPos.x + imguiViewportSize.x - 16 - imguiSettingsWindowWidth, imguiViewportPos.y + 16 };
        ImGui::SetNextWindowPos(imguiWindowPos, ImGuiCond_Always);
        ImGui::Begin("TextRendering controls", nullptr, controlsWindowFlags);
        ImGui::SetWindowSize(ImVec2(imguiSettingsWindowWidth, imguiViewportSize.y - 32));

        if (ImGui::Button("En"))
        {
            _localizationManager.SetLocaleChangeRequest(Localization::LocaleEnUTF8Keyword);
        }
        ImGui::SameLine();
        if (ImGui::Button("Ru"))
        {
            _localizationManager.SetLocaleChangeRequest(Localization::LocaleRuUTF8Keyword);
        }

        static auto drawBBoxes = true;
        static auto drawGrid = true;
        ImGui::SameLine();
        ImGui::Checkbox("Bounding boxes", &drawBBoxes);
        ImGui::SameLine();
        ImGui::Checkbox("Grid", &drawGrid);
        ImGui::Checkbox("Layer 1", &drawLayer1);
        ImGui::SameLine();
        ImGui::Checkbox("Layer 2", &drawLayer2);
        ImGui::SameLine();
        ImGui::Checkbox("Default font", &drawFontDefault);
        ImGui::SameLine();
        ImGui::Checkbox("OpenSans font", &drawFontOpenSans);
        ImGui::Separator();
        
        static auto text1 = true;
        static int text1size = 36;
        static Math::Point2F text1coord = { -0.9f, 0.0f };
        static float text1widthConstraint = 0.5f;
        static int text1maxLines = 3;
        static auto text2 = true;
        static auto text3 = true;
        static auto text4 = true;
        static int text4size = 30;
        static auto text5 = true;
        static int text5count = 0;
        static auto text6 = true;
        static ImVec4 text1color;
        static auto text7 = true;
        static auto text8 = true;
        static int text8size = 48;
        static auto text9 = true;
        static int text9size = 36;
        static auto text10 = true;
        static int text10size = 36;
        static auto text11 = true;
        static int text11size = 36;
        static auto text1dynamic = true;
        static auto text2dynamic = true;

        if (ImGui::Checkbox("Text 1", &text1))
        {
            _textManager.SetBufferRender("text1"_sid, text1);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text1", &text1size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text1"_sid, float(text1size));
            }
        }
        if (ImGui::SliderFloat("Coord X##text1", &text1coord.x, -1.0f, 1.0f, "%.1f"))
        {
            _textManager.SetBufferViewportCoordinate("text1"_sid, { text1coord, Math::ViewportCoordinate::Mode::NDC });
        }
        if (ImGui::SliderFloat("Coord Y##text1", &text1coord.y, -1.0f, 1.0f, "%.1f"))
        {
            _textManager.SetBufferViewportCoordinate("text1"_sid, { text1coord, Math::ViewportCoordinate::Mode::NDC });
        }
        ImGui::Text("Anchor line");
        ImGui::SameLine();
        if (ImGui::Button("Ascend##text1"))
        {
            _textManager.SetBufferViewportCoordinateLineAnchor("text1"_sid, Graphics::CoordinateLineAnchor::AscendLine);
        }
        ImGui::SameLine();
        if (ImGui::Button("Base##text1"))
        {
            _textManager.SetBufferViewportCoordinateLineAnchor("text1"_sid, Graphics::CoordinateLineAnchor::BaseLine);
        }
        ImGui::SameLine();
        if (ImGui::Button("Descend##text1"))
        {
            _textManager.SetBufferViewportCoordinateLineAnchor("text1"_sid, Graphics::CoordinateLineAnchor::DescendLine);
        }
        const ImGuiColorEditFlags colorEdiFlags =
            ImGuiColorEditFlags_NoSmallPreview |
            ImGuiColorEditFlags_NoTooltip |
            ImGuiColorEditFlags_NoLabel |
            ImGuiColorEditFlags_NoSidePreview |
            ImGuiColorEditFlags_NoInputs |
            ImGuiColorEditFlags_NoAlpha |
            ImGuiColorEditFlags_PickerHueBar;
        if (ImGui::ColorPicker4("Color##text1", (float*)&text1color, colorEdiFlags))
        {
            const auto newColor = Graphics::Colors::FloatsToColor_8I(text1color.x, text1color.y, text1color.z);
            _textManager.SetBufferColor("text1"_sid, newColor);
        }
        if (ImGui::SliderFloat("Width constraint##text1", &text1widthConstraint, 0.0f, 1.0f, "%.2f"))
        {
            _textManager.SetBufferWidthConstraint("text1"_sid, text1widthConstraint);
        }
        if (ImGui::SliderInt("Max lines constraint##text1", &text1maxLines, 0, 5))
        {
            _textManager.SetBufferMaxLinesConstraint("text1"_sid, text1maxLines);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 2", &text2))
        {
            _textManager.SetBufferRender("text2"_sid, text2);
        }
        ImGui::SameLine();
        if (ImGui::Button("Add##text2"))
        {
            _textManager.AddBuffer("text2"_sid,
                { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst },
                  Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "untranslated"_sid },
                  48.0f, {{ 20.0f, 200.0f, Math::ViewportCoordinate::Mode::Absolute }} }
            );
            _textManager.SetBufferRender("text2"_sid, text2);
        }
        ImGui::SameLine();
        if (ImGui::Button("Remove##text2"))
        {
            _textManager.RemoveBuffer("text2"_sid);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 3", &text3))
        {
            _textManager.SetBufferRender("text3"_sid, text3);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 4", &text4))
        {
            _textManager.SetBufferRender("text4"_sid, text4);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text4", &text4size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text4"_sid, float(text4size));
            }
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 5", &text5))
        {
            _textManager.SetBufferRender("text5"_sid, text5);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(200);
            if (ImGui::SliderInt("Count##text5", &text5count, -1000, 1000))
            {
                _textManager.SetBufferLocalizedTextCount("text5"_sid, text5count);
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("-##text5"))
        {
            _textManager.SetBufferLocalizedTextCount("text5"_sid, --text5count);
        }
        ImGui::SameLine();
        if (ImGui::Button("+##text5"))
        {
            _textManager.SetBufferLocalizedTextCount("text5"_sid, ++text5count);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 6", &text6))
        {
            _textManager.SetBufferRender("text6"_sid, text6);
        }
        ImGui::SameLine();
        if (ImGui::Button("Default font##text6"))
        {
            _textManager.SetBufferFont("text6"_sid, Assets::FontAssetManager::DefaultFontSID);
        }
        ImGui::SameLine();
        if (ImGui::Button("OpenSans font##text6"))
        {
            _textManager.SetBufferFont("text6"_sid, "OpenSans-Regular.ttf"_sid);
        }
        if (ImGui::Button("Layer 1##text6"))
        {
            _textManager.SetBufferLayerTag("text6"_sid, TextLayerTagFirst);
        }
        ImGui::SameLine();
        if (ImGui::Button("Layer 2##text6"))
        {
            _textManager.SetBufferLayerTag("text6"_sid, TextLayerTagSecond);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 7", &text7))
        {
            _textManager.SetBufferRender("text7"_sid, text7);
        }
        ImGui::SameLine();
        if (ImGui::Button("Change text"))
        {
            _textManager.SetBufferText("text7"_sid, "Text updated successfully!");
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 8", &text8))
        {
            _textManager.SetBufferRender("text8"_sid, text8);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text8", &text8size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text8"_sid, float(text8size));
            }
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 9", &text9))
        {
            _textManager.SetBufferRender("text9"_sid, text9);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text9", &text9size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text9"_sid, float(text9size));
            }
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 10", &text10))
        {
            _textManager.SetBufferRender("text10"_sid, text10);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text10", &text10size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text10"_sid, float(text10size));
            }
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 11", &text11))
        {
            _textManager.SetBufferRender("text11"_sid, text11);
        }
        ImGui::SameLine();
        {
            ImGuiUtils::ItemWidthGuard sliderWidthGuard(250);
            if (ImGui::SliderInt("Size##text11", &text11size, 1, 72))
            {
                _textManager.SetBufferPixelSize("text11"_sid, float(text11size));
            }
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 1 dynamic", &text1dynamic))
        {
            _textManager.SetBufferRender("text1_dynamic"_sid, text1dynamic);
        }
        ImGui::Separator();
        if (ImGui::Checkbox("Text 2 dynamic", &text2dynamic))
        {
            _textManager.SetBufferRender("text2_dynamic"_sid, text2dynamic);
        }

        if (drawBBoxes)
        {
            const auto bboxFillColor = IM_COL32(100, 100, 100, 25);
            const auto bboxBorderColor = IM_COL32(100, 100, 100, 50);
            const auto& textsMetrics = _textManager.GetStaticTextRenderData().metrics;
            for (const auto& [bufferSid, textMetric] : textsMetrics)
            {
                const auto& boundingBox = textMetric.boundingBox;
                const auto rectTopLeft = ImVec2{ imguiViewportPos.x + boundingBox.position.x, imguiViewportPos.y + boundingBox.position.y };
                const auto rectBottomRight = ImVec2{ imguiViewportPos.x + boundingBox.position.x + boundingBox.size.x, imguiViewportPos.y + boundingBox.position.y + boundingBox.size.y };
                ImGui::GetForegroundDrawList()->AddRectFilled(rectTopLeft, rectBottomRight, bboxFillColor);
                ImGui::GetForegroundDrawList()->AddRect(rectTopLeft, rectBottomRight, bboxBorderColor);
            }
        }
        if (drawGrid)
        {
            const auto gridStep = 20;
            const auto gridColor = IM_COL32(0, 0, 0, 25);
            const auto gridColorCenter = IM_COL32(0, 0, 0, 50);
            const auto columnSize = imguiViewportSize.x / gridStep;
            const auto rowSize = imguiViewportSize.y / gridStep;
            for (auto i = 1; i < gridStep; i++)
            {
                ImGui::GetForegroundDrawList()->AddLine(
                    { imguiViewportPos.x + i * columnSize, imguiViewportPos.y },
                    { imguiViewportPos.x + i * columnSize, imguiViewportPos.y + imguiViewportSize.y }, 
                    i == (gridStep / 2) ? gridColorCenter : gridColor,
                    i == (gridStep / 2) ? 2.0f : 1.0f
                );

                ImGui::GetForegroundDrawList()->AddLine(
                    { imguiViewportPos.x, imguiViewportPos.y + i * rowSize },
                    { imguiViewportPos.x + imguiViewportSize.x, imguiViewportPos.y + i * rowSize },
                    i == (gridStep / 2) ? gridColorCenter : gridColor,
                    i == (gridStep / 2) ? 2.0f : 1.0f
                );
            }
        }

        ImGui::End();


        auto imageBarrierParameters = Graphics::VKPresets::MemoryBarrierParameters_DepthStencil_PrepareWriting;
        renderer.InsertImageMemoryBarrier(vulkanTextureAttachmentManager.GetTextureAttachment(MS_DepthStencilAttachment), imageBarrierParameters);

        const auto colorAttachmentInfo = vulkanTextureAttachmentManager.GetRenderingAttachmentInfo(
            Graphics::VKPresets::RenderingAttachmentInfo_Color_LoadStore,
            MS_ColorAttachment, 0ULL, VK_Resolve_Average, VK_ImageLayout_AttachmentOptimal, "swapchain image for non-MSAA"_true, "use swapchain SRGB"_false
        );
        const auto depthStencilAttachmentInfo = vulkanTextureAttachmentManager.GetRenderingAttachmentInfo(
            Graphics::VKPresets::RenderingAttachmentInfo_DepthStencil_LoadStore,
            MS_DepthStencilAttachment, 0ULL, VK_Resolve_None, VK_ImageLayout_DontCare
        );

        renderer.BeginRendering(drawArea, { colorAttachmentInfo }, depthStencilAttachmentInfo);
        auto* vulkanImGuiUtils = dynamic_cast<ImGuiUtils::ImGuiImplementationGlfwVulkan*>(_imguiImpl.get());
        vulkanImGuiUtils->SetCommandBuffer(commandBuffer);
        vulkanImGuiUtils->Render();
        renderer.EndRendering();

        ImGui::EndFrame();
    }
    //--------------------------------------------------------------------------

    bool TextRenderingFrameListener::_OnWindowContentScaleEvent(Events::WindowContentScaleEvent&)
    {
        _imguiImpl.reset();
        _InitializeImGui();

        return true;
    }
    //--------------------------------------------------------------------------

    bool TextRenderingFrameListener::_OnTextStaticRenderDataChangeEvent(Events::TextStaticRenderDataChangeEvent&)
    {
        _UpdateTextBuffer(false);
        return true;
    }
    //--------------------------------------------------------------------------

    bool TextRenderingFrameListener::_OnLocaleChangeEvent(Events::LocaleChangeEvent&)
    {
        _FillDictionary();

        auto& vulkanDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());
        const auto& descriptorSetManager = vulkanDevice.GetDescriptorSetManager();
        const auto& defaultFontAsset = _assetsManager.GetFontAssetManager().GetAsset(Assets::FontAssetManager::DefaultFontSID);
        const auto currentLocaleSid = _localizationManager.GetLocaleSID();
        const auto& defaultFontAtlasTexture = defaultFontAsset.GetAtlasTexture(currentLocaleSid);

        descriptorSetManager.SetSampledImageDescriptor(
            FontDS_SID, 0, "per frame"_true,
            dynamic_cast<const Graphics::VulkanTexture&>(defaultFontAtlasTexture.value().get()).GetVkImageView(), TextureBindingIndex
        );
        descriptorSetManager.SetSampledImageDescriptor(
            Font2DS_SID, 0, "per frame"_true,
            dynamic_cast<const Graphics::VulkanTexture&>(_assetsManager.GetFontAssetManager().GetAsset("OpenSans-Regular.ttf"_sid).GetAtlasTexture(_localizationManager.GetLocaleSID()).value().get()).GetVkImageView(), TextureBindingIndex
        );

        return false;
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_FillDictionary()
    {
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "0123456789!@#$%^&*()'~`,./<>+-_=;:?");
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "untranslated");
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "govern");
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "({1} text in parentheses 1)", "({1} texts in parentheses 1)", 0, "textsParenthesis"_sid);
        _localizationManager.Translate(KMP_TR_DOMAIN_TEXT_RENDERING, "other font");
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_UpdateTextBuffer(bool create)
    {
        auto& vulkanDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());
        auto& vulkanBufferManager = vulkanDevice.GetBufferManager();
        const auto& vulkanRenderer = vulkanDevice.GetRenderer();

        const auto& vertices = _textManager.GetStaticTextRenderData().vertices;
        const auto vertexBufferSize = UInt32(vertices.size() * sizeof(Graphics::GlyphVertex));

        if (vertexBufferSize == 0)
        {
            return;
        }

        if (create)
        {
            vulkanBufferManager.CreateVertexBuffer(VertexBuffer_SID, vertexBufferSize, { _textManager.GetTextBufferLayout(VertexPositionAttributeIndex) });
        }
        else
        {
            vulkanBufferManager.ResizeBuffer(VertexBuffer_SID, vertexBufferSize);
        }

        vulkanRenderer.CopyBuffers({
            { 0, (char*)vertices.data(), vertexBufferSize } 
        }, {
            { VertexBuffer_SID, 0, 0, vertexBufferSize }
        }, vulkanDevice.GetGraphicsQueue());
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_CreateDynamicTextBuffer()
    {
        auto& vulkanDevice = dynamic_cast<Graphics::VulkanLogicalDevice&>(_graphicsBackend.GetLogicalDevice());
        auto& vulkanBufferManager = vulkanDevice.GetBufferManager();
        const auto& dynamicTextRenderData = _textManager.GetDynamicTextRenderData();

        vulkanBufferManager.CreateVertexBuffer(VertexBufferDynamic_SID, 
            { 0, VK_Memory_HostVisible | VK_Memory_HostCoherent, dynamicTextRenderData.renderData.vertices.size() * sizeof(Graphics::GlyphVertex) },
            { _textManager.GetTextBufferLayout(VertexPositionAttributeIndex) }
        );
        auto dynamicVertexBuffer = vulkanBufferManager.GetVertexBuffer(VertexBufferDynamic_SID);
        dynamicVertexBuffer->Map();
    }
    //--------------------------------------------------------------------------

    void TextRenderingFrameListener::_GenerateTextVertices()
    {
        _textManager.AddBuffer("text1"_sid, 
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"_sid },
              32.0f, {{ -0.9f, 0.0f, Math::ViewportCoordinate::Mode::NDC }}, Graphics::Colors::Red40_8I, Graphics::TextBufferConstraints{ 0.5f, Graphics::TextWrapping::ByWord, 3 } }
        );
        _textManager.AddBuffer("text2"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "untranslated"_sid },
              48.0f, {{ 20.0f, 200.0f, Math::ViewportCoordinate::Mode::Absolute }} }
        );
        _textManager.AddBuffer("text3"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagFirst },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "govern"_sid },
              48.0f, {{ 500.0f, 200.0f, Math::ViewportCoordinate::Mode::Absolute }} }
        );
        _textManager.AddBuffer("text4"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "0123456789!@#$%^&*()'~`,./<>+-_=;:?"_sid },
              30.0f, {{ -0.3f, -0.9f, Math::ViewportCoordinate::Mode::NDC }} }
        );
        _textManager.AddBuffer("text5"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Plural, TranslationDomain, "textsParenthesis"_sid, 0 },
              48.0f, {{ 0.0f, 350.0f, Math::ViewportCoordinate::Mode::Absolute }} }
        );
        _textManager.AddBuffer("text6"_sid,
            { Graphics::TextBufferUsage::Static, { "OpenSans-Regular.ttf"_sid, TextLayerTagSecond },
              Graphics::TextBufferLocalizationSource{ Localization::TranslationType::Direct, TranslationDomain, "other font"_sid },
              48.0f, {{ -1.0f, 0.8f, Math::ViewportCoordinate::Mode::NDC }} }
        );
        _textManager.AddBuffer("text7"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              "Text from source code",
              48.0f, {{ -1.0f, -0.3f, Math::ViewportCoordinate::Mode::NDC }} }
        );
        _textManager.AddBuffer("text8"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              "Ascend line anchor text",
              48.0f, {{ -1.0f, -1.0f, Math::ViewportCoordinate::Mode::NDC }, Graphics::CoordinateLineAnchor::AscendLine } }
        );
        _textManager.AddBuffer("text9"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              "Descend line anchor text ggf",
              36.0f, {{ -1.0f, 1.0f, Math::ViewportCoordinate::Mode::NDC }, Graphics::CoordinateLineAnchor::DescendLine } }
        );
        _textManager.AddBuffer("text10"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              "Text that should be separated    by words, if not - please fix appropriately!",
              36.0f, {{ -0.3f, -0.8f, Math::ViewportCoordinate::Mode::NDC }, Graphics::CoordinateLineAnchor::AscendLine }, 
              Graphics::Colors::Black_8I, Graphics::TextBufferConstraints{ 0.4f, Graphics::TextWrapping::ByWord, 3 } }
        );
        _textManager.AddBuffer("text11"_sid,
            { Graphics::TextBufferUsage::Static, { Assets::FontAssetManager::DefaultFontSID, TextLayerTagSecond },
              "Text_with_long_first_word, but still it should be wrapped correctly",
              36.0f, {{ -0.3f, -0.5f, Math::ViewportCoordinate::Mode::NDC }, Graphics::CoordinateLineAnchor::AscendLine },
              Graphics::Colors::Black_8I, Graphics::TextBufferConstraints{ 0.3f, Graphics::TextWrapping::ByWord, 3 } }
        );

        const auto currentTime = Time::GetCurrentTimeString(Time::DefaultFormat, "print msec"_true);
        _textManager.AddBuffer("text1_dynamic"_sid,
            { Graphics::TextBufferUsage::Dynamic, { Assets::FontAssetManager::DefaultFontSID },
              currentTime,
              48.0f, {{ -0.2f, 1.0f, Math::ViewportCoordinate::Mode::NDC }, Graphics::CoordinateLineAnchor::DescendLine } }
        );
        _textManager.AddBuffer("text2_dynamic"_sid,
            { Graphics::TextBufferUsage::Dynamic, { Assets::FontAssetManager::DefaultFontSID },
              "rotating text",
              30, {{ -0.2f, 0.5f, Math::ViewportCoordinate::Mode::NDC }} }
        );

        _textManager.Update("forced"_true);
    }
    //--------------------------------------------------------------------------
}