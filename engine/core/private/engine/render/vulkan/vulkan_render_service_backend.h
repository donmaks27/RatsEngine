#pragma once

#include <engine/core.h>
#include <engine/render/render_service.h>

namespace engine
{
    class vulkan_render_service_backend final : public render_service_backend
    {
        RATS_ENGINE_SUPER_T(vulkan_render_service_backend)

    public:
        explicit vulkan_render_service_backend(service_t* service)
            : super_t(service)
        {}

    protected:

        inline static const log::logger Logger = logger_render_api<render_api::vulkan>(super_t::Logger);
    };
}