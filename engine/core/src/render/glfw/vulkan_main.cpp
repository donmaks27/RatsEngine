#include <engine/render/surface_service.h>

#ifdef RATS_ENGINE_VULKAN_ENABLE

#include <engine/render/glfw/vulkan_glfw_surface_provider.h>
engine::surface_provider_service_backend* engine::surface_service::create_vulkan_provider_service_backend()
{
    return new vulkan_glfw_surface_provider(this);
}

#else

engine::surface_provider_service_backend* engine::surface_service::create_vulkan_provider_service_backend()
{
    Logger.warning("provider service backend for Vulkan API is disabled");
    return nullptr;
}

#endif
