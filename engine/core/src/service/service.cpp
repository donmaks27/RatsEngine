#include <engine/service/service.h>

namespace engine
{
    const log::logger service::Logger{"service"};

    bool service::init_service()
    {
        return true;
    }

    void service::clear_service()
    {
    }
}
