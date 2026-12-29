#pragma once

#include <engine/core.h>
#include <engine/render/glfw/glfw_surface_provider.h>

namespace engine
{
    class vulkan_glfw_surface_provider : public glfw_surface_provider
    {
        RATS_ENGINE_SUPER_T(vulkan_glfw_surface_provider)

    public:
        explicit vulkan_glfw_surface_provider(service_t* service)
            : super_t(service)
        {}

    private:

        inline static const log::logger Logger = logger_render_api<render_api::vulkan>(super_t::Logger);
    };
}