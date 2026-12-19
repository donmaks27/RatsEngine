#include <engine/service/service.h>

namespace engine
{
    bool service::init_service()
    {
        set_logger(create_service_logger());
        return true;
    }

    void service::clear_service()
    {
    }
}
