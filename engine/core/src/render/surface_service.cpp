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
}