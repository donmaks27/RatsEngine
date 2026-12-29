#include <engine/render/render_service.h>

#include <engine/service/registration.h>

namespace engine
{
    namespace
    {
        service_registration<render_service> ServiceRegistration{};
    }
}