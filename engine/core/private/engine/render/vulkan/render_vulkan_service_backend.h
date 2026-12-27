#pragma once

#include <engine/core.h>
#include <engine/render/render_service.h>

namespace engine
{
    class render_vulkan_service_backend : public render_service_backend
    {
        RATS_ENGINE_SUPER_T(render_vulkan_service_backend)

    public:
        explicit render_vulkan_service_backend(render_service* serviceInstance)
            : super_t(serviceInstance)
        {}

    protected:

        static const log::logger Logger;
    };
}