#pragma once

#include <engine/core.h>
#include <engine/service/service.h>

namespace engine
{
    template<typename T> requires service_class<T>
    class RATS_ENGINE_EXPORT service_backend : public log::logger_container
    {
        friend T;

    protected:
        explicit service_backend(T* serviceInstance)
            : m_serviceInstance(serviceInstance)
        {}
    public:
        service_backend() = delete;
        service_backend(const service_backend&) = delete;
        service_backend(service_backend&&) = delete;
        virtual ~service_backend() = default;

        service_backend& operator=(const service_backend&) = delete;
        service_backend& operator=(service_backend&&) = delete;

        [[nodiscard]] T* service() const { return m_serviceInstance; }

    protected:

        [[nodiscard]] virtual log::logger create_backend_logger() { return log::logger{"service_backend"}; }

        [[nodiscard]] virtual bool init_backend()
        {
            set_logger(create_backend_logger());
            return true;
        }
        virtual void clear_backend() {}

    private:

        T* m_serviceInstance = nullptr;
    };
}
