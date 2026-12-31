#include <engine/render/surface_service.h>

#include <engine/render/render_service.h>
#include <engine/service/registration.h>

namespace engine
{
    namespace
    {
        service_registration<surface_service> ServiceRegistration{[](service_info& info) {
            info.init_before<render_service>();
        }};
    }

    bool surface_service::init_service()
    {
        if (!super_t::init_service())
        {
            return false;
        }

        m_currentApi = render_api::vulkan;

        m_backend = create_service_backend(m_currentApi);
        if (m_backend == nullptr)
        {
            Logger.fatal("failed to create service backend for {} API", m_currentApi);
            return false;
        }
        if (!m_backend->init_backend())
        {
            Logger.fatal("failed to initialize service backend for {} API", m_currentApi);
            return false;
        }

        m_providerBackend = create_provider_service_backend(m_currentApi);
        if (m_providerBackend == nullptr)
        {
            Logger.fatal("failed to create provider backend for {} API", m_currentApi);
            return false;
        }
        if (!m_providerBackend->init_backend())
        {
            Logger.fatal("failed to initialize provider backend for {} API", m_currentApi);
            return false;
        }

        return true;
    }

    void surface_service::clear_service()
    {
        if (m_providerBackend != nullptr)
        {
            m_providerBackend->clear_backend();
            delete m_providerBackend;
            m_providerBackend = nullptr;
        }
        if (m_backend != nullptr)
        {
            m_backend->clear_backend();
            delete m_backend;
            m_backend = nullptr;
        }
        m_currentApi = render_api::none;

        super_t::clear_service();
    }

    surface_service_backend* surface_service::create_service_backend(const render_api api)
    {
        switch (api)
        {
            case render_api::vulkan: return create_vulkan_service_backend();
            case render_api::none: return nullptr;
            default: ;
        }
        Logger.warning("service backend for {} API not implemented yet", api);
        return nullptr;
    }
    surface_provider_service_backend* surface_service::create_provider_service_backend(const render_api api)
    {
        switch (api)
        {
            case render_api::vulkan: return create_vulkan_provider_service_backend();
            case render_api::none: return nullptr;
            default: ;
        }
        Logger.warning("provider service backend for {} API not implemented yet", api);
        return nullptr;
    }
}
