#pragma once

#include "Kmpleete/Event/event.h"
#include "Kmpleete/Utils/string_utils.h"
#include "Kmpleete/Base/types_aliases.h"


namespace Kmpleete
{
    //! Definitions of graphics events supported by engine

    namespace Events
    {
        static constexpr auto MultisamplingChangeEventTypeStr = "MultisamplingChangeEvent";
        static constexpr auto GraphicsResourcesRecreateEventTypeStr = "GraphicsResourcesRecreateEvent";
        static constexpr auto TextRenderDataChangeEventTypeStr = "TextRenderDataChangeEvent";

        static constexpr auto MultisamplingChangeEventTypeID = ToStringID(MultisamplingChangeEventTypeStr);
        static constexpr auto GraphicsResourcesRecreateEventTypeID = ToStringID(GraphicsResourcesRecreateEventTypeStr);
        static constexpr auto TextRenderDataChangeEventTypeID = ToStringID(TextRenderDataChangeEventTypeStr);


        struct GraphicsEvent : public Event
        {
        protected:
            GraphicsEvent() = default;
        };
        //--------------------------------------------------------------------------


        struct MultisamplingChangeEvent : public GraphicsEvent
        {
            EVENT_CLASS_TYPE(MultisamplingChangeEventTypeStr)

            explicit MultisamplingChangeEvent(UInt32 samples) noexcept
                : _msaaSamples(samples)
            {}

            KMP_NODISCARD UInt32 GetSamples() const noexcept
            {
                return _msaaSamples;
            }

            KMP_NODISCARD String ToString() const override
            {
                return Utils::Concatenate(GetName(), ": ", _msaaSamples);
            }

        private:
            const UInt32 _msaaSamples;
        };
        //--------------------------------------------------------------------------


        struct GraphicsResourcesRecreateEvent : public GraphicsEvent
        {
            EVENT_CLASS_TYPE(GraphicsResourcesRecreateEventTypeStr)

            GraphicsResourcesRecreateEvent() = default;
        };
        //--------------------------------------------------------------------------


        struct TextRenderDataChangeEvent : public GraphicsEvent
        {
            EVENT_CLASS_TYPE(TextRenderDataChangeEventTypeStr)

            TextRenderDataChangeEvent() = default;
        };
        //--------------------------------------------------------------------------
    }
}