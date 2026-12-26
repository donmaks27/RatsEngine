#pragma once

#include <engine/core.h>
#include <engine/render/vulkan/core.h>
#include <engine/render/glfw/window_glfw_service_old.h>
#include <engine/engine_event_listener.h>

namespace engine
{
    class window_glfw_vulkan_service_old : public window_glfw_service_old, public engine_event_listener
    {
        friend surface_backend_service_old* allocate_surface_backend_service_vulkan();

        RATS_ENGINE_SERVICE(window_glfw_vulkan_service_old, render_api_to_string(render_api::vulkan))

    protected:

        virtual bool service_init() override;
        virtual void service_clear() override;

        virtual void on_event(const event_info& event) override;

        virtual bool create_window_impl(surface_id id, const window_create_info& info) override;

    private:

        void create_missing_surfaces() const;
        [[nodiscard]] bool create_surface(const vulkan::context& ctx, surface_id id) const;
    };
}
