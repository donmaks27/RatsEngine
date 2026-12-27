#include <engine/core_engine.h>

#include <engine/engine_event_listener.h>
#include <engine/render/render_service_old.h>
#include <engine/render/surface_service_old.h>
#include <engine/utils/macro/defer.h>

namespace engine
{
    utils::type_storage<event_id> event::TypeIds;

    core_engine* core_engine::Instance = nullptr;
    const log::logger core_engine::Logger = logger_engine();

    core_engine::core_engine(engine_config&& cfg)
    {
        Instance = this;
        m_engineConfig = std::move(cfg);
    }
    core_engine::~core_engine()
    {
        if (is_started())
        {
            Logger.fatal("Engine was not properly cleared before destruction!");
        }
        Instance = nullptr;
    }

    bool core_engine::start()
    {
        if (is_started())
        {
            Logger.error("Engine already started!");
            return false;
        }

        RATS_ENGINE_DEFER([this] { clear_engine(); });

        Logger.log("Initializing engine...");
        if (!init_engine())
        {
            Logger.fatal("Engine initialization failed!");
            return false;
        }
        Logger.info("Engine initialized successfully");

        Logger.log("Game loop started");
        auto& surfaceBackendService = surface_backend_service_old::instance();
        auto& renderService = render_service_old::instance();

        while (!m_signalShutdown)
        {
            m_engineEventBus.clear_events();

            if (!renderService.render())
            {
                Logger.fatal("Render error!");
                break;
            }
            surfaceBackendService.poll_events();
        }
        Logger.log("Game loop stopped");
        return true;
    }

    bool core_engine::init_engine()
    {
        m_engineStarted = true;

        registration_old::service_storage storage;
        register_services(storage);
        return init_services(storage);
    }
    void core_engine::register_services(registration_old::service_storage& storage)
    {
        storage.register_service<surface_service_old>()
            .allocator(allocate_surface_service)
            .init_before<surface_backend_service_old>();
        storage.register_service<surface_backend_service_old>()
            .allocator(allocate_surface_backend_service)
            .init_before<render_service_old>();
        storage.register_service<render_service_old>()
            .allocator(allocate_render_service);
    }
    bool core_engine::init_services(registration_old::service_storage& storage)
    {
        eastl::vector_map<service_old_type, eastl::vector_set<service_old_type>> dependencies;
        using dep_value_t = decltype(dependencies)::value_type;
        for (const auto& [type, service] : storage.m_services)
        {
            auto& currentDependencies = dependencies[type];
            for (const auto initAfterType : service.m_initAfter)
            {
                currentDependencies.insert(initAfterType);
            }
            for (const auto initBeforeType : service.m_initBefore)
            {
                dependencies[initBeforeType].insert(type);
            }
        }

        eastl::vector<service_old_type> tempServiceList;
        while (!dependencies.empty())
        {
            auto serviceWithoutDeps = dependencies | std::views::filter([](const dep_value_t& pair) {
                return pair.second.empty();
            }) | std::views::transform([](const dep_value_t& pair) {
                return pair.first;
            });
            if (serviceWithoutDeps.empty())
            {
                Logger.fatal("Service dependencies loop detected!");
                return false;
            }
            std::ranges::copy(serviceWithoutDeps, std::back_inserter(tempServiceList));

            for (const auto& type : tempServiceList)
            {
                dependencies.erase(type);
                std::ranges::for_each(dependencies, [type](dep_value_t& pair) {
                    pair.second.erase(type);
                });
                m_serviceInitOrder.push_back(type);
            }
            tempServiceList.clear();
        }

        for (const auto& [type, info] : storage.m_services)
        {
            const auto& allocator = info.m_allocator;
            service_old* instance = allocator != nullptr ? allocator() : nullptr;
            if (instance == nullptr)
            {
                Logger.fatal("Failed to allocate some service!");
                return false;
            }
            m_serviceInstances[type] = instance;
        }
        const bool initSuccess = std::ranges::all_of(m_serviceInitOrder, [this](const service_old_type type) {
            return m_serviceInstances[type]->service_init();
        });
        if (!initSuccess)
        {
            Logger.fatal("Failed to initialize some service!");
            return false;
        }
        return true;
    }

    void core_engine::clear_engine()
    {
        Logger.log("Clearing engine...");

        m_serviceInstances[surface_service_old::type()]->service_clear();
        m_serviceInstances[surface_backend_service_old::type()]->service_clear();
        m_serviceInstances[render_service_old::type()]->service_clear();
        for (auto& service : m_serviceInstances)
        {
            delete service;
            service = nullptr;
        }
        m_serviceInitOrder.clear();

        Logger.log("Engine cleared successfully");

        m_engineStarted = false;
    }

    engine_event_listener::engine_event_listener()
    {
        core_engine::instance().events().add_listener(this);
    }
    engine_event_listener::~engine_event_listener()
    {
        core_engine::instance().events().remove_listener(this);
    }
}
