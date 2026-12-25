#pragma once

#include <engine/core.h>
#include <engine/service/service.h>

#include <EASTL/vector_map.h>
#include <EASTL/vector_set.h>

namespace engine
{
    class engine;
    class service_registry;
    class service_registration_base;

    class service_info final
    {
        friend service_registry;
        friend service_registration_base;

    public:

        using allocation_callback_t = service* (*)();

        service_info() = default;
        service_info(const service_info&) = default;
        service_info(service_info&&) noexcept = default;
        ~service_info() = default;

        service_info& operator=(const service_info&) = default;
        service_info& operator=(service_info&&) noexcept = default;

        [[nodiscard]] bool valid() const
        {
            return (m_allocationCallback != nullptr) && (m_serviceType != utils::invalid_type_id);
        }
        [[nodiscard]] utils::type_id type() const { return m_serviceType; }
        [[nodiscard]] const eastl::vector<utils::type_id>& init_before() const { return m_initBefore; }
        [[nodiscard]] const eastl::vector<utils::type_id>& init_after() const { return m_initAfter; }
        [[nodiscard]] const eastl::vector<utils::type_id>& update_before() const { return m_updateBefore; }
        [[nodiscard]] const eastl::vector<utils::type_id>& update_after() const { return m_updateAfter; }

        template<typename T> requires service_class<T>
        service_info& init_before()
        {
            if (m_serviceType != service_type_id<T>())
            {
                m_initBefore.emplace_back(service_type_id<T>());
            }
            return *this;
        }
        template<typename T> requires service_class<T>
        service_info& init_after()
        {
            if (m_serviceType != service_type_id<T>())
            {
                m_initAfter.emplace_back(service_type_id<T>());
            }
            return *this;
        }

        template<typename T> requires service_class<T>
        service_info& update_before()
        {
            if (m_serviceType != service_type_id<T>())
            {
                m_updateBefore.emplace_back(service_type_id<T>());
            }
            return *this;
        }
        template<typename T> requires service_class<T>
        service_info& update_after()
        {
            if (m_serviceType != service_type_id<T>())
            {
                m_updateAfter.emplace_back(service_type_id<T>());
            }
            return *this;
        }

    private:

        eastl::vector_set<utils::type_id> m_initBefore;
        eastl::vector_set<utils::type_id> m_initAfter;
        eastl::vector_set<utils::type_id> m_updateBefore;
        eastl::vector_set<utils::type_id> m_updateAfter;
        allocation_callback_t m_allocationCallback = nullptr;
        utils::type_id m_serviceType = utils::invalid_type_id;
    };

    class RATS_ENGINE_EXPORT service_registry final
    {
        friend engine;
        friend service_registration_base;

        service_registry();
        ~service_registry();
    public:
        service_registry(const service_registry&) = delete;
        service_registry(service_registry&&) = delete;

        service_registry& operator=(const service_registry&) = delete;
        service_registry& operator=(service_registry&&) = delete;

        [[nodiscard]] bool valid() const;

    private:

        eastl::vector_map<utils::type_id, service*> m_services;
        eastl::vector<utils::type_id> m_initOrder;
        eastl::vector<utils::type_id> m_updateOrder;
        bool m_servicesInitialized = false;

        static bool register_service(const service_info& info);
        static void unregister_service(utils::type_id serviceType);

        bool add_service(const service_info& info);
        void remove_service(utils::type_id serviceType);
        void clear_services();

        bool initialize_services();
    };

    class service_registration_base
    {
    public:
        service_registration_base() = delete;
    protected:
        explicit service_registration_base(const eastl::function<void(service_info&)>& registrationCallback,
            const service_info::allocation_callback_t allocationCallback, const utils::type_id serviceType)
        {
            m_info.m_allocationCallback = allocationCallback;
            m_info.m_serviceType = serviceType;
            register_service(registrationCallback);
        }
    public:
        service_registration_base(const service_registration_base&) = delete;
        service_registration_base(service_registration_base&&) = delete;
        ~service_registration_base() { unregister_service(); }

        service_registration_base& operator=(const service_registration_base&) = delete;
        service_registration_base& operator=(service_registration_base&&) = delete;

    private:

        service_info m_info;

        void register_service(const eastl::function<void(service_info&)>& registrationCallback)
        {
            if (registrationCallback != nullptr)
            {
                registrationCallback(m_info);
            }
            service_registry::register_service(m_info);
        }
        void unregister_service() const
        {
            service_registry::unregister_service(m_info.m_serviceType);
        }
    };

    template<typename T> requires service_class<T>
    class service_registration final : service_registration_base
    {
    public:
        service_registration()
            : service_registration(nullptr)
        {}
        explicit service_registration(const eastl::function<void(service_info&)>& registrationCallback)
            : service_registration_base(registrationCallback, []{ return new T(); }, service_type_id<T>())
        {}
    };
}
