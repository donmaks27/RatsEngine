#include <engine/service/registration.h>

#include <algorithm>

namespace engine
{
    namespace
    {
        const auto Log = log::logger{"service_registry", logger_engine()};

        eastl::vector<service_info> PendingServiceInfoStorage;
        service_registry* ServiceRegistryInstance = nullptr;

        [[nodiscard]] bool build_service_order(eastl::vector<utils::type_id>& outOrder,
            eastl::vector_map<utils::type_id, eastl::vector_set<utils::type_id>>& dependencies,
            const eastl::vector<utils::type_id>& (*blockedByGetter)(const service_info&),
            const eastl::vector<utils::type_id>& (*blockingGetter)(const service_info&))
        {
            for (const auto& info : PendingServiceInfoStorage)
            {
                dependencies[info.type()].clear();
            }
            for (const auto& info : PendingServiceInfoStorage)
            {
                auto& serviceDependencies = dependencies[info.type()];
                for (const auto blockedBy : blockedByGetter(info))
                {
                    serviceDependencies.emplace(blockedBy);
                }
                for (const auto blocking : blockingGetter(info))
                {
                    serviceDependencies.emplace(blocking);
                }
            }

            while (outOrder.size() < PendingServiceInfoStorage.size())
            {
                utils::type_id availableType = utils::invalid_type_id;
                const auto iter = eastl::find_if(dependencies.begin(), dependencies.end(),
                    [&outOrder](const eastl::pair<utils::type_id, eastl::vector_set<utils::type_id>>& entry) {
                        return entry.second.empty() && (eastl::find(outOrder.begin(), outOrder.end(), entry.first) == outOrder.end());
                    });
                if (iter == dependencies.end())
                {
                    Log.error("circular dependency detected");
                    return false;
                }

                availableType = iter->first;
                outOrder.push_back(availableType);
                for (auto& [type, serviceDependencies] : dependencies)
                {
                    serviceDependencies.erase(availableType);
                }
            }
            return true;
        }
        [[nodiscard]] bool build_service_orders(eastl::vector<utils::type_id>& initOrder, eastl::vector<utils::type_id>& updateOrder)
        {
            eastl::vector_map<utils::type_id, eastl::vector_set<utils::type_id>> dependencies;
            const bool initOrderBuilt = build_service_order(initOrder, dependencies,
                [](const service_info& info) -> const auto& {
                    return info.init_after();
                }, [](const service_info& info) -> const auto& {
                    return info.init_before();
                });
            if (!initOrderBuilt)
            {
                Log.error("failed to build init order");
                return false;
            }
            const bool updateOrderBuilt = build_service_order(updateOrder, dependencies,
                [](const service_info& info) -> const auto& {
                    return info.update_after();
                }, [](const service_info& info) -> const auto& {
                    return info.update_before();
                });
            if (!updateOrderBuilt)
            {
                Log.error("failed to build update order");
                return false;
            }
            return true;
        }
    }

    bool service_registry::register_service(const service_info& info)
    {
        if (!info.valid())
        {
            Log.error("register_service: Invalid service info provided!");
            return false;
        }
        if (ServiceRegistryInstance != nullptr)
        {
            Log.warning("register_service: service registry already initialized!");
            return false;
        }

        const bool hasService = std::ranges::any_of(PendingServiceInfoStorage, [&info](const service_info& pending) {
            return pending.type() == info.type();
        });
        if (hasService)
        {
            Log.warning("register_service: service '{}' was already registered!", utils::get_type_name(info.type()));
            return false;
        }

        PendingServiceInfoStorage.emplace_back(info);
        return true;
    }
    void service_registry::unregister_service(const utils::type_id serviceType)
    {
        if (serviceType != utils::invalid_type_id)
        {
            const auto iter = std::ranges::find_if(PendingServiceInfoStorage,
                [serviceType](const service_info& info) {
                    return info.type() == serviceType;
                });
            if (iter != PendingServiceInfoStorage.end())
            {
                PendingServiceInfoStorage.erase(iter);
            }
            else if (ServiceRegistryInstance != nullptr)
            {
                ServiceRegistryInstance->remove_service(serviceType);
            }
        }
    }

    service_registry::service_registry()
    {
        if (!build_service_orders(m_initOrder, m_updateOrder))
        {
            Log.fatal("failed to build service orders");
            return;
        }

        ServiceRegistryInstance = this;
        for (const auto& info : PendingServiceInfoStorage)
        {
            if (!add_service(info))
            {
                Log.fatal("failed to add service {}", utils::get_type_name(info.type()));
                clear_services();
                ServiceRegistryInstance = nullptr;
                return;
            }
        }
        PendingServiceInfoStorage.clear();
    }
    service_registry::~service_registry()
    {
        clear_services();
        ServiceRegistryInstance = nullptr;
    }

    bool service_registry::valid() const
    {
        return ServiceRegistryInstance == this;
    }

    bool service_registry::add_service(const service_info& info)
    {
        auto* instance = info.m_allocationCallback();
        if (instance == nullptr)
        {
            Log.fatal("failed to allocate service {}", utils::get_type_name(info.type()));
            return false;
        }
        m_services[info.type()] = instance;
        return true;
    }
    void service_registry::remove_service(const utils::type_id serviceType)
    {
        const auto iter = m_services.find(serviceType);
        if (iter != m_services.end())
        {
            delete iter->second;
            iter->second = nullptr;
        }
    }

    void service_registry::clear_services()
    {
        for (const auto& [type, service] : m_services)
        {
            delete service;
        }
        m_services.clear();
    }

    bool service_registry::initialize_services()
    {
    }
}
