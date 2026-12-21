#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/nullability.h"
#include "Kmpleete/Base/optional.h"
#include "Kmpleete/Assets/font_asset_manager.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Math/viewport_coordinate.h"
#include "Kmpleete/Graphics/graphics_base.h"
#include "Kmpleete/Graphics/graphics_backend.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Graphics/Text/text_render_data.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Manager of text buffers and text render data, responsible for creating/removing text buffers
        //! (stored by StringID) and generating vertex data for rendering them. Rendering is split into
        //! static and dynamic render data - the former is intended to be placed into the GPU-local memory,
        //! while the latter relies on GPU-memory mapping capabilities. Vertices are clustered by font and
        //! layer tag in order to minimize pipeline state changes during rendering.
        //! Text content of a buffer may either be set directly or fetched from the LocalizationManager
        //! using the buffer localization source parameters; each time a locale change occurs, this manager
        //! marks its render data as invalid so that it will be regenerated on the next update.
        //! On a successful update a corresponding TextStaticRenderDataChangeEvent or
        //! TextDynamicRenderDataChangeEvent is emitted.
        //! @see text_buffer.h
        //! @see text_render_data.h
        //! @see Localization::LocalizationManager
        //! @see Assets::FontAssetManager
        class KMP_API TextManager
        {
            KMP_DISABLE_COPY_MOVE(TextManager)

        public:
            TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager, const HashMap<StringID, Math::Rect2F>& viewports) noexcept;
            ~TextManager() = default;

            void ProcessLocaleChange(const Localization::LocaleStrSID& localeSid);
            void SetScale(float scale);

            void Update(bool forced = false);
            bool UpdateStaticRenderData(bool forced = false);
            bool UpdateDynamicRenderData(bool forced = false);

            KMP_NODISCARD BufferLayout GetTextBufferLayout(UInt32 baseLocation = 0) const noexcept;
            KMP_NODISCARD const StaticTextRenderData& GetStaticTextRenderData() const noexcept;
            KMP_NODISCARD const DynamicTextRenderData& GetDynamicTextRenderData() const noexcept;

            SizeT AddBuffer(const StringID& bufferSid, const TextBufferParameters& parameters, Optional<bool> setRender = true, bool replace = false);
            Nullable<const TextBuffer*> GetBuffer(const StringID& bufferSid) const noexcept;
            bool RemoveBuffer(const StringID& bufferSid);

            void SetBufferRender(const StringID& bufferSid, bool render);
            void SetBuffersRender(const Vector<StringID>& buffersSids, bool render);

            void SetBufferViewportCoordinate(const StringID& bufferSid, const Math::ViewportCoordinate& coordinate);
            void SetBufferViewportCoordinateLineAnchor(const StringID& bufferSid, const CoordinateLineAnchor& lineAnchor);
            void SetBufferColor(const StringID& bufferSid, const Colors::Color_8I& color);
            void SetBufferViewport(const StringID& bufferSid, const StringID& viewportSid);
            void SetBufferFont(const StringID& bufferSid, const StringID& fontSid);
            void SetBufferLayerTag(const StringID& bufferSid, const StringID& layerTag);
            void SetBufferPixelSize(const StringID& bufferSid, float pixelSize);
            void SetBufferLocalizedTextCount(const StringID& bufferSid, int count);
            void SetBufferText(const StringID& bufferSid, const String& text);
            void SetBufferWidthConstraint(const StringID& bufferSid, float widthConstraint);
            void SetBufferMaxLinesConstraint(const StringID& bufferSid, UInt32 maxLines);

            KMP_NODISCARD const Math::Mat4& GetBufferTransform(const StringID& bufferSid) const noexcept;
            KMP_NODISCARD UInt32 GetBufferTransformIndex(const StringID& bufferSid) const noexcept;
            void SetBufferTransform(const StringID& bufferSid, const Math::Mat4& transform);

        private:
            using GlyphVerticesBufferPtr = Vector<GlyphVertex>*;

            KMP_NODISCARD const Localization::TranslationStr& _FindText(const TextBufferParameters& parameters) const;
            KMP_NODISCARD const Localization::TranslationStr& _FindText(const TextBufferLocalizationSource& parameters) const;

            KMP_NODISCARD SizeT _TryAddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const TextBufferParameters& parameters);
            SizeT _AddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const TextBufferParameters& parameters);

            void _ResetRenderData(StaticTextRenderData& renderData);
            void _ResetStaticRenderData();
            void _ResetDynamicRenderData();
            void _PrepareClusters(StaticTextRenderData& renderData, Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices, bool forced);
            void _FillStaticRenderData(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices);
            void _FillDynamicRenderData(Map<TextBufferClusterParameters, Vector<Pair<StringID, GlyphVerticesBufferPtr>>>& sortedVertices);
            void _UpdateIndividualBuffers(StaticTextRenderData& renderData);
            void _UpdateRenderDataValidity(const StringID& bufferSid, TextBufferUsage usage, bool renderDataStrictlyInvalid = false);
            KMP_NODISCARD bool _PreUpdateBuffer(TextBuffer& buffer, const StringID& bufferSid);

        private:
            const Assets::FontAssetManager& _fontAssetManager;
            const Localization::LocalizationManager& _localizationManager;
            const HashMap<StringID, Math::Rect2F>& _viewports;

            TextUniformState _state;
            HashMap<StringID, TextBuffer> _buffers;
            HashMap<StringID, Math::Mat4> _dynamicTransforms;
            StaticTextRenderData _staticRenderData;
            DynamicTextRenderData _dynamicRenderData;
        };
        //--------------------------------------------------------------------------
    }
}