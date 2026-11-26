#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/optional.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Math/viewport_coordinate.h"
#include "Kmpleete/Graphics/graphics_backend.h"
#include "Kmpleete/Graphics/Text/text_character.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Helper struct to keep current uniform state for both text manager and its buffer entries
        //! @see TextManager
        struct TextUniformState
        {
            Localization::LocaleStrSID locale = Localization::SidLocaleInvalid;
            float scale = 1.0f;
            bool upToDate = true;

            KMP_NODISCARD inline bool operator==(const TextUniformState& other) const noexcept
            {
                return locale == other.locale &&
                       scale == other.scale &&
                       upToDate == other.upToDate;
            }

            KMP_NODISCARD inline bool operator!=(const TextUniformState& other) const noexcept
            {
                return not(*this == other);
            }
        };
        //--------------------------------------------------------------------------

        //! Helper struct to store parameters of a text buffer creation
        struct TextBufferParameters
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
        //--------------------------------------------------------------------------

        //! Single text buffer storage struct. Text manager is responsible for keeping
        //! state of this struct up-to-date - it happens when entry's state diverges from
        //! the text manager's one, in such a case buffer is recreated with its parameters
        //! @see TextManager
        struct TextBuffer
        {
            TextUniformState state;
            TextBufferParameters parameters;
            TextVerticesBuffer buffer;
        };
        //--------------------------------------------------------------------------

        //! Necessary information for text rendering, each time the "_dirty" flag is set (e.g. some
        //! text was flagged to be rendered or some renderable text's parameters were changed)
        //! TextManager updates data of this struct
        //! @see TextManager
        struct TextRenderData
        {
            HashSet<StringID> bufferSids;
            Vector<Graphics::TextCharacterVertex> vertices;
            Vector<Math::Rect2F> boundingBoxes;

        private:
            friend class TextManager;
            bool _dirty = false;
        };
        //--------------------------------------------------------------------------
    }
}