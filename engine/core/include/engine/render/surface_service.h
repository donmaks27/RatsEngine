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

        inline static const log::logger Logger{"surface", super_t::Logger};

        virtual bool init_service() override;
        virtual void clear_service() override;

    private:

        surface_service_backend* m_backend = nullptr;
        surface_provider_service_backend* m_providerBackend = nullptr;
        render_api m_currentApi = render_api::none;

        surface_service_backend* create_service_backend(render_api api);
        surface_service_backend* create_vulkan_service_backend();

        surface_provider_service_backend* create_provider_service_backend(render_api api);
        surface_provider_service_backend* create_vulkan_provider_service_backend();
    };

    class RATS_ENGINE_EXPORT surface_service_backend : public service_backend<surface_service>
    {
        RATS_ENGINE_SUPER_T(surface_service_backend)

    protected:
        explicit surface_service_backend(service_t* service)
            : super_t(service)
        {}

        inline static const log::logger Logger{"surface", super_t::Logger};
    };

    class RATS_ENGINE_EXPORT surface_provider_service_backend : public service_backend<surface_service>
    {
        RATS_ENGINE_SUPER_T(surface_provider_service_backend)

    protected:
        explicit surface_provider_service_backend(service_t* service)
            : super_t(service)
        {}

        inline static const log::logger Logger{"surface_provider", super_t::Logger};
    };
}