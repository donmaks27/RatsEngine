#pragma once

#include <engine/core.h>
#include <engine/service/service.h>

namespace engine
{
    template<service_class T>
    class RATS_ENGINE_EXPORT service_backend : public utils::enable_super_t<service_backend<T>>
    {
        friend T;

    public:

        using service_t = T;

    protected:
        explicit service_backend(service_t* serviceInstance)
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

        inline static const log::logger Logger{"service_backend"};

        [[nodiscard]] virtual bool init_backend() { return true; }
        virtual void clear_backend() {}

    private:

        service_t* m_serviceInstance = nullptr;
    };
}
