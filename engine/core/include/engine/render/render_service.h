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

        static const log::logger Logger;

    private:

        render_service_backend* m_backend = nullptr;
        render_api m_currentApi = render_api::none;
    };

    class RATS_ENGINE_EXPORT render_service_backend : public service_backend<render_service>
    {
        RATS_ENGINE_SUPER_T(render_service_backend)

    protected:
        explicit render_service_backend(render_service* service)
            : super_t(service)
        {}

        static const log::logger Logger;
    };
}