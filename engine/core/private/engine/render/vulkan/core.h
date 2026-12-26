#pragma once

#include <EASTL/vector_map.h>
#include <EASTL/vector_set.h>
#include <vulkan/vulkan.hpp>

template<>
struct fmt::formatter<vk::Result> : formatter<std::string>
{
    template<typename FormatContext>
    auto format(const vk::Result result, FormatContext& ctx) const
    {
        const auto value = fmt::format("{} (0x{:08X})", vk::to_string(result), static_cast<std::uint32_t>(result));
        return formatter<std::string>::format(value, ctx);
    }
};

namespace engine
{
	class render_vulkan_service_old;
}

namespace engine::vulkan
{
    class instance_builder;
    class device_builder;
    class swapchain_builder;

    class command_pool;
    class queue;
    class context;

    template<typename AccessType, typename StoreType = AccessType>
    class _value_wrapper
    {
    public:

        [[nodiscard]] const auto* operator->() const { return &value(); }
        [[nodiscard]] const auto& operator*() const { return value(); }
        [[nodiscard]] const auto& value() const
        {
            if constexpr (!std::is_same_v<StoreType, AccessType>)
            {
                return m_value.get();
            }
            else
            {
                return m_value;
            }
        }

        [[nodiscard]] bool valid() const { return value() != nullptr; }
        [[nodiscard]] bool operator!=(std::nullptr_t) const { return  valid(); }
        [[nodiscard]] bool operator==(std::nullptr_t) const { return !valid(); }

    protected:

        StoreType m_value;
    };

    class instance final : public _value_wrapper<vk::Instance, vk::UniqueInstance>
    {
        friend instance_builder;

    public:
        instance() = default;
        instance(std::nullptr_t) {}
        instance(const instance&) = delete;
        instance(instance&& value) noexcept = default;
        ~instance() { clear(); }

        instance& operator=(const instance&) = delete;
        instance& operator=(instance&& value) noexcept = default;
        instance& operator=(std::nullptr_t)
        {
            clear();
            return *this;
		}

        void clear()
        {
            m_debugMessenger.reset();
            m_value.reset();
        }

    private:

        vk::UniqueDebugUtilsMessengerEXT m_debugMessenger;
    };

    class command_pool final : public _value_wrapper<vk::CommandPool>
    {
        friend queue;

    public:
        command_pool() = default;
        command_pool(std::nullptr_t) {}
        command_pool(const command_pool&) = delete;
        command_pool(command_pool&&) noexcept;
        ~command_pool() { clear(); }

        command_pool& operator=(const command_pool&) = delete;
        command_pool& operator=(command_pool&&) noexcept;
        command_pool& operator=(std::nullptr_t);

        [[nodiscard]] eastl::vector<vk::CommandBuffer> allocate(const context& ctx, std::uint32_t count,
            bool primary = true) const;
        [[nodiscard]] vk::CommandBuffer allocate(const context& ctx, bool primary = true) const;

        void reset(const context& ctx, vk::CommandPoolResetFlags flags = {}) const;

        void clear();
        void clear(const context& ctx);
    };

    class queue final : public _value_wrapper<vk::Queue>
    {
        friend device_builder;

    public:
        queue() = default;
        queue(std::nullptr_t) {}
        queue(const queue&) = default;
        queue(queue&&) noexcept = default;
        ~queue() = default;

        queue& operator=(const queue&) = default;
        queue& operator=(queue&&) noexcept = default;
        queue& operator=(std::nullptr_t)
        {
            clear();
            return *this;
        }

		[[nodiscard]] std::uint32_t family_index() const { return m_familyIndex; }
		[[nodiscard]] std::uint32_t queue_index() const { return m_queueIndex; }

        [[nodiscard]] vulkan::command_pool command_pool(const context& ctx, vk::CommandPoolCreateFlags flags = {}) const;

        void clear()
        {
            m_value = nullptr;
            m_familyIndex = 0;
            m_queueIndex = 0;
        }

    private:

        std::uint32_t m_familyIndex = 0;
        std::uint32_t m_queueIndex = 0;
    };

    enum class device_feature : std::uint8_t {
        sampler_anisotropy,
        timeline_semaphore,
        dynamic_render,
        synchronization2
    };
    enum class queue_type : std::uint32_t { graphics, present, compute, transfer };
    class device final : public _value_wrapper<vk::Device, vk::UniqueDevice>
    {
        friend device_builder;

    public:
        device() = default;
        device(std::nullptr_t) {}
        device(const device&) = delete;
        device(device&&) noexcept = default;
        ~device() = default;

        device& operator=(const device&) = delete;
        device& operator=(device&&) noexcept = default;
        device& operator=(std::nullptr_t)
        {
            clear();
            return *this;
		}

        [[nodiscard]] const vk::PhysicalDevice& physical_device() const { return m_physicalDevice; }
		[[nodiscard]] bool feature(const device_feature feature) const { return m_features.find(feature) != m_features.end(); }
        [[nodiscard]] const vulkan::queue& queue(const queue_type type) const { return m_queues.at_key(type); }

        void clear()
        {
            m_queues.clear();
            m_physicalDevice = nullptr;
            m_value.reset();
        }

    private:

        vk::PhysicalDevice m_physicalDevice;
        eastl::vector_set<device_feature> m_features;
        eastl::vector_map<queue_type, vulkan::queue> m_queues;
    };

    class swapchain final : public _value_wrapper<vk::SwapchainKHR>
    {
        friend swapchain_builder;

    public:
        swapchain() = default;
        swapchain(std::nullptr_t) {}
        swapchain(const swapchain&) = delete;
        swapchain(swapchain&& other) noexcept;
        ~swapchain() { clear(); }
        
        swapchain& operator=(const swapchain&) = delete;
        swapchain& operator=(swapchain&& other) noexcept;
        swapchain& operator=(std::nullptr_t)
        {
            clear();
            return *this;
        }

        struct image_data
        {
            vk::Image image = nullptr;
            vk::ImageView imageView = nullptr;
            vk::Semaphore renderFinishedSemaphore = nullptr;
        };

        [[nodiscard]] std::uint8_t image_index() const { return m_imageIndex; }
        [[nodiscard]] const image_data& image() const { return m_images[m_imageIndex]; }
        [[nodiscard]] bool outdated() const { return m_outdated; }

        void set_image_index(const std::uint8_t index) { m_imageIndex = index; }
        void mark_outdated() { m_outdated = true; }

        void clear();
        void clear(const context& ctx);

    private:

        eastl::vector<image_data> m_images;
        std::uint8_t m_imageIndex = std::numeric_limits<std::uint8_t>::max();
        bool m_outdated = false;
    };

    class context final
    {
        friend render_vulkan_service_old;

    public:
        context() = default;
        context(const context&) = delete;
        context(context&&) = delete;
        ~context() = default;

        context& operator=(const context&) = delete;
        context& operator=(context&&) = delete;

        [[nodiscard]] const instance& i() const { return m_instance; }
        [[nodiscard]] const device& d() const { return m_device; }

    private:

        instance m_instance;
        device m_device;
    };
}