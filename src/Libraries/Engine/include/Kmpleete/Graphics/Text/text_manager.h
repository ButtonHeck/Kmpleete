#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/nullability.h"
#include "Kmpleete/Base/optional.h"
#include "Kmpleete/Assets/font_asset_manager.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Math/viewport_coordinate.h"
#include "Kmpleete/Graphics/graphics_backend.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! TODO: comments
        class KMP_API TextManager
        {
            KMP_DISABLE_COPY_MOVE(TextManager)

        public:
            //! Helper struct to keep properties snapshot for both manager and contained buffer entries
            struct State
            {
                Localization::LocaleStrSID locale = Localization::SidLocaleInvalid;
                float scale = 1.0f;
                bool upToDate = true;

                KMP_NODISCARD inline bool operator==(const State& other) const noexcept
                {
                    return locale == other.locale &&
                           scale == other.scale &&
                           upToDate == other.upToDate;
                }

                KMP_NODISCARD inline bool operator!=(const State& other) const noexcept
                {
                    return not(*this == other);
                }
            };

            //! Helper struct to store parameters of a text buffer creation
            struct BufferParameters
            {
                StringID fontSid;
                Localization::TranslationType translationType;
                Localization::DomainStrSID translationDomainSid;
                Localization::SourceStrSID translationSourceSid;
                Optional<int> translationCount;
                float pixelSize;
                Math::ViewportCoordinate viewportCoordinate;
                StringID viewportSid = GraphicsBackend::WindowViewportSID;
            };

            //! Single text buffer storage struct, each time a text buffer is requested it recreates
            //! with given parameters when it's state is different from the state of manager
            struct BufferEntry
            {
                State state;
                BufferParameters parameters;
                TextVerticesBuffer buffer;
            };

            struct RenderData
            {
                HashSet<StringID> bufferSids;
                Vector<Graphics::TextCharacterVertex> vertices;
                Vector<Math::Rect2F> boundingBoxes;

            private:
                friend class TextManager;
                bool _dirty = false;
            };

        public:
            TextManager(const Assets::FontAssetManager& fontAssetManager, const Localization::LocalizationManager& localizationManager, const HashMap<StringID, Math::Rect2F>& viewports) noexcept;
            ~TextManager() = default;

            void ProcessLocaleChange(const Localization::LocaleStrSID& localeSid);
            void SetScale(float scale);
            void Update(bool forced = false);
            KMP_NODISCARD const RenderData& GetRenderData() const noexcept;

            bool AddTextBuffer(const StringID& bufferSid, const BufferParameters& parameters, bool replace = false);
            bool RemoveTextBuffer(const StringID& bufferSid);

            void SetRender(const StringID& bufferSid, bool render);
            void SetPixelSize(const StringID& bufferSid, float pixelSize);
            void SetViewportCoordinate(const StringID& bufferSid, const Math::ViewportCoordinate& coordinate);
            void SetViewport(const StringID& bufferSid, const StringID& viewportSid);

        private:
            KMP_NODISCARD const Localization::TranslationStr& _FindText(const BufferParameters& parameters);
            void _AddTextBuffer(const StringID& bufferSid, const String& text, Nullable<const Font*> font, const Math::Rect2F& viewport, const BufferParameters& parameters);

        private:
            const Assets::FontAssetManager& _fontAssetManager;
            const Localization::LocalizationManager& _localizationManager;
            const HashMap<StringID, Math::Rect2F>& _viewports;

            State _state;
            HashMap<StringID, BufferEntry> _buffers;
            RenderData _renderData;
        };
        //--------------------------------------------------------------------------
    }
}