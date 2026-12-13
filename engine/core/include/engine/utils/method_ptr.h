#pragma once

#include <engine/core.h>

#include <EASTL/array.h>

namespace engine::utils
{
    template<typename RetType, typename... Args>
    class method_ptr final
    {
    public:

        template<typename T>
        using method_type = RetType(T::*)(Args...);
        template<typename T>
        using const_method_type = RetType(T::*)(Args...) const;

        method_ptr()
        {
            m_methodPointer.fill(static_cast<std::byte>(0));
        }
        method_ptr(const method_ptr&) = default;
        method_ptr(method_ptr&&) = default;
        ~method_ptr() = default;

        method_ptr& operator=(const method_ptr&) = default;
        method_ptr& operator=(method_ptr&&) = default;

        [[nodiscard]] operator bool() const { return valid(); }

        method_ptr& operator=(std::nullptr_t)
        {
            set(nullptr);
            return *this;
        }
        template<typename T>
        method_ptr& operator=(method_type<T> method)
        {
            set_method<T>(method);
            return *this;
        }
        template<typename T>
        method_ptr& operator=(const_method_type<T> method)
        {
            set_method<const T>(method);
            return *this;
        }

        RetType operator()(void* instance, Args... args) const
        {
            return invoke(instance, std::forward<Args>(args)...);
        }
        RetType operator()(const void* instance, Args... args) const
        {
            return invoke(instance, std::forward<Args>(args)...);
        }

        [[nodiscard]] bool valid() const { return m_callback != nullptr; }

        void set(std::nullptr_t)
        {
            m_callback = nullptr;
            m_constCallback = nullptr;
        }
        template<typename T>
        void set(method_type<T> method) { set_method<T>(method); }
        template<typename T>
        void set(const_method_type<T> method) { set_method<const T>(method); }

        RetType invoke(void* instance, Args... args) const
        {
            if (!m_callback)
            {
                std::abort();
            }
            return m_callback(instance, m_methodPointer.data(), std::forward<Args>(args)...);
        }
        RetType invoke(const void* instance, Args... args) const
        {
            if (!m_constCallback)
            {
                std::abort();
            }
            return m_constCallback(instance, m_methodPointer.data(), std::forward<Args>(args)...);
        }

    private:

        using callback_t = RetType(void*, const std::byte*, Args...);
        using const_callback_t = RetType(const void*, const std::byte*, Args...);

        template<typename T, typename Method>
        void set_method(Method method)
        {
            static_assert(sizeof(Method) <= max_pmf_size, "method pointer exceeds storage size");
            if (method == nullptr)
            {
                m_callback = nullptr;
                m_constCallback = nullptr;
                return;
            }
            std::memcpy(m_methodPointer.data(), &method, sizeof(method));
            m_callback = [](void* object, const std::byte* data, Args... args) -> RetType {
                Method stored;
                std::memcpy(&stored, data, sizeof(stored));
                return (static_cast<T*>(object)->*stored)(std::forward<Args>(args)...);
            };
            if constexpr (std::is_const_v<T>)
            {
                m_constCallback = [](const void* object, const std::byte* data, Args... args) -> RetType {
                    Method stored;
                    std::memcpy(&stored, data, sizeof(stored));
                    return (static_cast<T*>(object)->*stored)(std::forward<Args>(args)...);
                };
            }
            else
            {
                m_constCallback = nullptr;
            }
        }

        alignas(max_pmf_align)
        eastl::array<std::byte, max_pmf_size> m_methodPointer;
        callback_t* m_callback = nullptr;
        const_callback_t* m_constCallback = nullptr;
    };
}
