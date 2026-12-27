#include <engine/render/render_service.h>

#include <engine/service/registration.h>

namespace engine
{
    namespace
    {
        service_registration<render_service> ServiceRegistration{};
    }

    const log::logger render_service::Logger{"render", super_t::Logger};
    const log::logger render_service_backend::Logger{"render", super_t::Logger};
}