#pragma once

#include <engine/core.h>
#include <engine/render/surface_service.h>

namespace engine
{
    class surface_vulkan_service_backend : public surface_service_backend
    {
        RATS_ENGINE_SUPER_T(surface_vulkan_service_backend)

    public:
        explicit surface_vulkan_service_backend(surface_service* serviceInstance)
            : super_t(serviceInstance)
        {}

    protected:

        static const log::logger Logger;
    };
}