#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/string_id.h"


namespace Kmpleete
{
    namespace Graphics
    {
        class GraphicsChainHandler;


        //! Base class of a graphics chain unit - a self-registering node of the frame processing
        //! chain, identified by a StringID. On construction the unit adds itself to the owning
        //! GraphicsChainHandler, which then drives it through the frame lifecycle by invoking
        //! the _StartFrame/_EndFrame hooks. Concrete units are logical device, swapchain and
        //! renderer implementations.
        //! @see graphics_chain_handler.h
        //! @see logical_device.h
        //! @see swapchain.h
        //! @see renderer.h
        class KMP_API GraphicsChainUnit
        {
            KMP_DISABLE_COPY_MOVE(GraphicsChainUnit)

        public:
            GraphicsChainUnit(GraphicsChainHandler& chainHandler, StringID sid);
            virtual ~GraphicsChainUnit() = default;

        protected:
            friend class GraphicsChainHandler;

            KMP_NODISCARD virtual bool _StartFrame(float frameTimestep) = 0;
            virtual void _EndFrame() = 0;

        protected:
            GraphicsChainHandler& _chainHandler;
            const StringID _sid;
        };
        //--------------------------------------------------------------------------
    }
}