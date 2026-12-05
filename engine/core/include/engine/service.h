#pragma once

#include <engine/core.h>

#include <engine/utils/super_t.h>

namespace engine
{
    class service : public utils::enable_super_t<service>
    {
    protected:
        service() = default;
    public:
        service(const service&) = delete;
        service(service&&) = delete;
        virtual ~service() = default;

        service& operator=(const service&) = delete;
        service& operator=(service&&) = delete;

        [[nodiscard]] const log::logger& logger() const { return m_serviceLogger; }

    protected:

        [[nodiscard]] virtual log::logger create_service_logger() { return log::logger{"service"}; }

        [[nodiscard]] virtual bool init_service();
        virtual void clear_service();

    private:

        log::logger m_serviceLogger;
    };
}
