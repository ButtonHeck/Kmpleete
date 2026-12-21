#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/nullability.h"
#include "Kmpleete/Graphics/graphics_chain_unit.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Owner and driver of the graphics chain units, keeping them in a StringID-keyed
        //! registry. Units register themselves on construction via AddHandler (duplicate SIDs
        //! are rejected); the handler then drives the frame lifecycle by dispatching
        //! HandleStartFrame and HandleEndFrame to the unit with the matching SID. SIDs of the
        //! standard units are exposed as LogicalDeviceUnitSID, SwapchainUnitSID and
        //! RendererUnitSID.
        //! @see graphics_chain_unit.h
        class KMP_API GraphicsChainHandler
        {
            KMP_DISABLE_COPY_MOVE(GraphicsChainHandler)

        public:
            static constexpr auto LogicalDeviceUnitSID = "LogicalDevice"_sid;
            static constexpr auto SwapchainUnitSID = "Swapchain"_sid;
            static constexpr auto RendererUnitSID = "Renderer"_sid;

        public:
            GraphicsChainHandler() = default;
            ~GraphicsChainHandler() = default;

            bool AddHandler(Nullable<GraphicsChainUnit*> unit);
            KMP_NODISCARD bool HandleStartFrame(StringID unitSid, float frameTimestep);
            bool HandleEndFrame(StringID unitSid);

        private:
            StringIDHashMap<Nullable<GraphicsChainUnit*>> _units;
        };
        //--------------------------------------------------------------------------
    }
}