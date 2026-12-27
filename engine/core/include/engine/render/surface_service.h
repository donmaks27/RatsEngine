#pragma once

#include <engine/core.h>
#include <engine/service/service_backend.h>
#include <engine/render/render_api.h>

namespace engine
{
    class surface_service_backend;
    class surface_provider_service_backend;

    class RATS_ENGINE_EXPORT surface_service final : public service
    {
        RATS_ENGINE_SUPER_T(surface_service)

    protected:

        static const log::logger Logger;

    private:

        surface_service_backend* m_backend = nullptr;
        surface_provider_service_backend* m_providerBackend = nullptr;
        render_api m_renderApi = render_api::none;
    };

    class RATS_ENGINE_EXPORT surface_service_backend : public service_backend<surface_service>
    {
        RATS_ENGINE_SUPER_T(surface_service_backend)

    protected:
        explicit surface_service_backend(surface_service* service)
            : service_backend(service)
        {}

        static const log::logger Logger;
    };

    class RATS_ENGINE_EXPORT surface_provider_service_backend : public service_backend<surface_service>
    {
        RATS_ENGINE_SUPER_T(surface_provider_service_backend)

    protected:
        explicit surface_provider_service_backend(surface_service* service)
            : service_backend(service)
        {}

        static const log::logger Logger;
    };
}