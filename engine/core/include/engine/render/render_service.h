#pragma once

#include <engine/core.h>
#include <engine/service/service_backend.h>
#include <engine/render/render_api.h>

namespace engine
{
    class render_service_backend;

    class RATS_ENGINE_EXPORT render_service final : public service
    {
        RATS_ENGINE_SUPER_T(render_service)

    protected:

        inline static const log::logger Logger{"render", super_t::Logger};

        virtual bool init_service() override;
        virtual void clear_service() override;

    private:

        render_service_backend* m_backend = nullptr;
        render_api m_currentApi = render_api::none;

        render_service_backend* create_service_backend(render_api api);
        render_service_backend* create_vulkan_service_backend();
    };

    class RATS_ENGINE_EXPORT render_service_backend : public service_backend<render_service>
    {
        RATS_ENGINE_SUPER_T(render_service_backend)

    protected:
        explicit render_service_backend(service_t* service)
            : super_t(service)
        {}

        inline static const log::logger Logger{"render", super_t::Logger};
    };
}