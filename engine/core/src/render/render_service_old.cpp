#include <engine/render/render_service_old.h>

#include <engine/core_engine.h>
#include <engine/render/surface_service_old.h>

namespace engine
{
    RATS_ENGINE_BASE_SERVICE_IMPL(render_service_old)

#if !RATS_ENGINE_VULKAN_ENABLE
    render_service* allocate_render_service_vulkan() { return nullptr; }
#endif

    render_service_old* allocate_render_service()
    {
        const auto& cfg = core_engine::instance().config();
        switch (cfg.renderApi)
        {
        case render_api::vulkan: return allocate_render_service_vulkan();
        default: ;
        }
        return nullptr;
    }

    bool render_service_old::service_init()
    {
        return true;
    }

    void render_service_old::service_clear()
    {
    }
}
