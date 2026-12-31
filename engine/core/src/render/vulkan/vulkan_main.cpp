#include <engine/render/render_service.h>
#include <engine/render/surface_service.h>

#ifdef RATS_ENGINE_VULKAN_ENABLE

#include <engine/render/vulkan/vulkan_render_service_backend.h>
engine::render_service_backend* engine::render_service::create_vulkan_service_backend()
{
    return new vulkan_render_service_backend(this);
}

#include <engine/render/vulkan/vulkan_surface_service_backend.h>
engine::surface_service_backend* engine::surface_service::create_vulkan_service_backend()
{
    return new vulkan_surface_service_backend(this);
}

#else

engine::render_service_backend* engine::render_service::create_vulkan_service_backend()
{
    Logger.warning("service backend for Vulkan API is disabled");
    return nullptr;
}
engine::surface_service_backend* engine::surface_service::create_vulkan_service_backend()
{
    Logger.warning("service backend for Vulkan API is disabled");
    return nullptr;
}

#endif