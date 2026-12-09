#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Base/optional.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Math/viewport_coordinate.h"
#include "Kmpleete/Graphics/graphics_backend.h"
#include "Kmpleete/Graphics/colors.h"
#include "Kmpleete/Graphics/Text/text_character.h"

#include <variant>


namespace Kmpleete
{
    namespace Graphics
    {
        static constexpr Int32 DefaultTextBufferLayerTag = 0;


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

        static_assert(IsCopyConstructible<TextUniformState>::value);
        static_assert(IsCopyAssignable<TextUniformState>::value);
        static_assert(IsTriviallyCopyable<TextUniformState>::value);
        static_assert(IsMoveConstructible<TextUniformState>::value);
        static_assert(IsMoveAssignable<TextUniformState>::value);
        static_assert(IsTriviallyMoveConstructible<TextUniformState>::value);
        static_assert(IsTriviallyMoveAssignable<TextUniformState>::value);


        //! Required parameters for clustered storing and querying ranges of the render data buffer
        struct TextBufferClusterParameters
        {
            StringID fontSid;
            Int32 layerTag = DefaultTextBufferLayerTag;

            KMP_NODISCARD inline bool operator<(const TextBufferClusterParameters& other) const noexcept
            {
                if (layerTag < other.layerTag)
                {
                    return true;
                }
                if (layerTag > other.layerTag)
                {
                    return false;
                }

                return fontSid < other.fontSid;
            }
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferClusterParameters>::value);
        static_assert(IsCopyAssignable<TextBufferClusterParameters>::value);
        static_assert(IsTriviallyCopyable<TextBufferClusterParameters>::value);
        static_assert(IsMoveConstructible<TextBufferClusterParameters>::value);
        static_assert(IsMoveAssignable<TextBufferClusterParameters>::value);
        static_assert(IsTriviallyMoveConstructible<TextBufferClusterParameters>::value);
        static_assert(IsTriviallyMoveAssignable<TextBufferClusterParameters>::value);


        //! Parameters of text fetched from LocalizationManager
        struct TextBufferLocalizationSource
        {
            Localization::TranslationType translationType;
            Localization::DomainStrSID domainSid;
            Localization::SourceStrSID sourceSid;
            Optional<int> count = NullOptional;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferLocalizationSource>::value);
        static_assert(IsCopyAssignable<TextBufferLocalizationSource>::value);
        static_assert(IsTriviallyCopyable<TextBufferLocalizationSource>::value);
        static_assert(IsMoveConstructible<TextBufferLocalizationSource>::value);
        static_assert(IsMoveAssignable<TextBufferLocalizationSource>::value);
        static_assert(IsTriviallyMoveConstructible<TextBufferLocalizationSource>::value);
        static_assert(IsTriviallyMoveAssignable<TextBufferLocalizationSource>::value);


        enum class CoordinateLineAnchor
        {
            BaseLine,
            AscendLine,
            DescendLine
        };

        //! Helper struct to store text buffer viewport coordinate relative to
        //! one of possible CoordinateLineAnchor value, e.g. coordinate of 0.0 on Y-axis
        //! will place text with its baseline at the vertical center of a viewport,
        //! -1.0 with AscendLine will place text exactly at the top of a viewport,
        //! 1.0 with DescendLine wil place text exactly at the bottom of a viewport
        struct TextBufferCoordinate
        {
            Math::ViewportCoordinate viewportCoordinate;
            CoordinateLineAnchor anchor = CoordinateLineAnchor::BaseLine;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferCoordinate>::value);
        static_assert(IsCopyAssignable<TextBufferCoordinate>::value);
        static_assert(IsTriviallyCopyable<TextBufferCoordinate>::value);
        static_assert(IsMoveConstructible<TextBufferCoordinate>::value);
        static_assert(IsMoveAssignable<TextBufferCoordinate>::value);
        static_assert(IsTriviallyMoveConstructible<TextBufferCoordinate>::value);
        static_assert(IsTriviallyMoveAssignable<TextBufferCoordinate>::value);


        enum class TextWrapping
        {
            ByChar,
            ByWord
        };

        //! Helper struct to store constraints of a text buffer
        struct TextBufferConstraints
        {
            float normalizedWidthConstraint;
            TextWrapping textWrapping = TextWrapping::ByChar; //TODO: make ByWord default
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferConstraints>::value);
        static_assert(IsCopyAssignable<TextBufferConstraints>::value);
        static_assert(IsTriviallyCopyable<TextBufferConstraints>::value);
        static_assert(IsMoveConstructible<TextBufferConstraints>::value);
        static_assert(IsMoveAssignable<TextBufferConstraints>::value);
        static_assert(IsTriviallyMoveConstructible<TextBufferConstraints>::value);
        static_assert(IsTriviallyMoveAssignable<TextBufferConstraints>::value);

        static constexpr auto NoConstraints = TextBufferConstraints{ 0.0f, TextWrapping::ByChar };


        //! Helper struct to store parameters of a text buffer creation
        struct TextBufferParameters
        {
            TextBufferClusterParameters clusterParameters;
            std::variant<TextBufferLocalizationSource, String> textSourceParameters;
            float pixelSize;
            TextBufferCoordinate coordinate;
            Colors::Color_8I color = Colors::Black_8I;
            TextBufferConstraints constraints = NoConstraints;
            StringID viewportSid = GraphicsBackend::WindowViewportSID;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferParameters>::value);
        static_assert(IsCopyAssignable<TextBufferParameters>::value);
        static_assert(IsMoveConstructible<TextBufferParameters>::value);
        static_assert(IsMoveAssignable<TextBufferParameters>::value);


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

        static_assert(IsCopyConstructible<TextBufferParameters>::value);
        static_assert(IsCopyAssignable<TextBufferParameters>::value);
        static_assert(IsMoveConstructible<TextBufferParameters>::value);
        static_assert(IsMoveAssignable<TextBufferParameters>::value);


        //! Vertices buffer data required during draw calls
        struct TextRenderBufferRange
        {
            UInt32 vertexCount = 0;
            UInt32 vertexOffset = 0;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextRenderBufferRange>::value);
        static_assert(IsCopyAssignable<TextRenderBufferRange>::value);
        static_assert(IsTriviallyCopyable<TextRenderBufferRange>::value);
        static_assert(IsMoveConstructible<TextRenderBufferRange>::value);
        static_assert(IsMoveAssignable<TextRenderBufferRange>::value);
        static_assert(IsTriviallyMoveConstructible<TextRenderBufferRange>::value);
        static_assert(IsTriviallyMoveAssignable<TextRenderBufferRange>::value);


        //! Necessary information for text rendering, each time the "_dirty" flag is set (e.g. some
        //! text was flagged to be rendered or some renderable text's parameters were changed)
        //! TextManager updates data of this struct
        //! @see TextManager
        struct TextRenderData
        {
            HashSet<StringID> bufferSids;
            Map<TextBufferClusterParameters, TextRenderBufferRange> clustersRanges;
            Vector<TextCharacterVertex> vertices;
            HashMap<StringID, TextVerticesBufferMetrics> metrics;
            HashMap<StringID, TextRenderBufferRange> buffersRanges;

        private:
            friend class TextManager;

            enum class Validity
            {
                Valid,
                BufferInvalid,
                Invalid
            };

            Validity _validity = Validity::Valid;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextRenderData>::value);
        static_assert(IsCopyAssignable<TextRenderData>::value);
        static_assert(IsMoveConstructible<TextRenderData>::value);
        static_assert(IsMoveAssignable<TextRenderData>::value);
    }
}