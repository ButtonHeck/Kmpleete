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
        static constexpr auto TextStaticRenderDataChangeEventTypeStr = "TextStaticRenderDataChangeEvent";
        static constexpr auto TextDynamicRenderDataChangeEventTypeStr = "TextDynamicRenderDataChangeEvent";

        static constexpr auto MultisamplingChangeEventTypeID = ToStringID(MultisamplingChangeEventTypeStr);
        static constexpr auto GraphicsResourcesRecreateEventTypeID = ToStringID(GraphicsResourcesRecreateEventTypeStr);
        static constexpr auto TextStaticRenderDataChangeEventTypeID = ToStringID(TextStaticRenderDataChangeEventTypeStr);
        static constexpr auto TextDynamicRenderDataChangeEventTypeID = ToStringID(TextDynamicRenderDataChangeEventTypeStr);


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


        struct TextStaticRenderDataChangeEvent : public GraphicsEvent
        {
            EVENT_CLASS_TYPE(TextStaticRenderDataChangeEventTypeStr)

            explicit TextStaticRenderDataChangeEvent(SizeT bufferSize) noexcept
                : _bufferSize(bufferSize)
            {}

            KMP_NODISCARD SizeT GetBufferSize() const noexcept
            {
                return _bufferSize;
            }

            KMP_NODISCARD String ToString() const override
            {
                return Utils::Concatenate(GetName(), ": ", _bufferSize);
            }

        private:
            const SizeT _bufferSize;
        };
        //--------------------------------------------------------------------------


        struct TextDynamicRenderDataChangeEvent : public GraphicsEvent
        {
            EVENT_CLASS_TYPE(TextDynamicRenderDataChangeEventTypeStr)

            explicit TextDynamicRenderDataChangeEvent(SizeT bufferSize) noexcept
                : _bufferSize(bufferSize)
            {}

            KMP_NODISCARD SizeT GetBufferSize() const noexcept
            {
                return _bufferSize;
            }

            KMP_NODISCARD String ToString() const override
            {
                return Utils::Concatenate(GetName(), ": ", _bufferSize);
            }

        private:
            const SizeT _bufferSize;
        };
        //--------------------------------------------------------------------------
    }
}