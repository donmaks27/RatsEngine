#pragma once

#include <engine/core.h>
#include <engine/utils/type_id.h>
#include <engine/utils/super_t.h>

namespace engine
{
    class service;
    class service_registry;

    template<typename T>
    concept service_class = std::derived_from<T, service> && !std::same_as<T, service>;

    template<typename T> requires service_class<T>
    [[nodiscard]] utils::type_id service_type_id() { return utils::get_type_id<std::remove_cvref_t<T>>(); }

    class RATS_ENGINE_EXPORT service : public utils::enable_super_t<service>
    {
        friend service_registry;

    public:
        service() = default;
        service(const service&) = delete;
        service(service&&) = delete;
        virtual ~service() = default;

        service& operator=(const service&) = delete;
        service& operator=(service&&) = delete;

    protected:

        static constexpr log::logger Logger{"service"};

        [[nodiscard]] virtual bool init_service();
        virtual void clear_service();
    };
}
