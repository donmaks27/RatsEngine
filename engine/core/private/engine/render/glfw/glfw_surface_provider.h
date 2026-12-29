#pragma once

#include <engine/core.h>
#include <engine/render/surface_service.h>

namespace engine
{
    class glfw_surface_provider : public surface_provider_service_backend
    {
        RATS_ENGINE_SUPER_T(glfw_surface_provider)

    protected:
        explicit glfw_surface_provider(service_t* service)
            : super_t(service)
        {}

        inline static const log::logger Logger{"GLFW", super_t::Logger};
    };
}