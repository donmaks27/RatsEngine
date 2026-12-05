#include <engine/service.h>

namespace engine
{
    bool service::init_service()
    {
        m_serviceLogger = create_service_logger();
        return true;
    }

    void service::clear_service()
    {
    }
}
