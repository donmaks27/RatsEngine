#pragma once

#include <engine/core.h>
#include <engine/utils/type_id.h>

#include <EASTL/array.h>

namespace engine::utils
{
    // Maximum size of a pointer-to-member-function (PMF), detected at compile time per compiler.
    // MSVC: up to 24 bytes for classes with multiple/virtual inheritance + interface inheritance.
    // GCC/Clang: up to 16 bytes for classes with multiple/virtual inheritance.
    // Simple single-inheritance classes: sizeof(void*) (typically 8 bytes).
#if defined(_MSC_VER)
    constexpr std::uint8_t max_pmf_size = 24;
    constexpr std::uint8_t max_pmf_align = 8;
#elif defined(__GNUC__) || defined(__clang__)
    constexpr std::uint8_t max_pmf_size = 16;
    constexpr std::uint8_t max_pmf_align = 8;
#else
    constexpr std::uint8_t max_pmf_size = 16;
    constexpr std::uint8_t max_pmf_align = 8;
#endif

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

        [[nodiscard]] explicit operator bool() const { return valid(); }
        [[nodiscard]] bool operator==(std::nullptr_t) const { return !valid(); }
        template<typename T>
        [[nodiscard]] bool operator==(method_type<T> method) const { return equals(method); }
        template<typename T>
        [[nodiscard]] bool operator==(const_method_type<T> method) const { return equals(method); }

        method_ptr& operator=(std::nullptr_t)
        {
            set(nullptr);
            return *this;
        }
        template<typename T>
        method_ptr& operator=(method_type<T> method)
        {
            set(method);
            return *this;
        }
        template<typename T>
        method_ptr& operator=(const_method_type<T> method)
        {
            set(method);
            return *this;
        }

        template<typename T>
        RetType operator()(T* instance, Args... args) const
        {
            return invoke(instance, std::forward<Args>(args)...);
        }
        template<typename T>
        RetType operator()(const T* instance, Args... args) const
        {
            return invoke(instance, std::forward<Args>(args)...);
        }

        [[nodiscard]] bool valid() const { return m_methodType != invalid_type_id; }

        void set(std::nullptr_t)
        {
            m_methodPointer.fill(static_cast<std::byte>(0));
            m_methodType = invalid_type_id;
        }
        template<typename T>
        void set(method_type<T> method) { set_method<T>(method); }
        template<typename T>
        void set(const_method_type<T> method) { set_method<const T>(method); }

        template<typename T>
        RetType invoke(T* instance, Args... args) const
        {
            if (!valid() || (instance == nullptr))
            {
                std::abort();
            }
            const auto methodType = get_type_id<method_type<T>>();
            const auto constMethodType = get_type_id<const_method_type<T>>();
            if ((m_methodType != methodType) && (m_methodType != constMethodType))
            {
                std::abort();
            }
            if (m_methodType == methodType)
            {
                return invoke_method<method_type<T>>(instance, std::forward<Args>(args)...);
            }
            return invoke_method<const_method_type<T>, const T*>(instance, std::forward<Args>(args)...);
        }
        template<typename T>
        RetType invoke(const T* instance, Args... args) const
        {
            if (!valid() || (instance == nullptr))
            {
                std::abort();
            }
            const auto constMethodType = get_type_id<const_method_type<T>>();
            if (m_methodType != constMethodType)
            {
                std::abort();
            }
            return invoke_method<const_method_type<T>>(instance, std::forward<Args>(args)...);
        }

    private:

        template<typename Method>
        [[nodiscard]] bool equals(Method method) const
        {
            if (!valid())
            {
                return method == nullptr;
            }
            if (m_methodType != get_type_id<Method>())
            {
                return false;
            }
            Method storedMethod;
            std::memcpy(&storedMethod, m_methodPointer.data(), sizeof(Method));
            return storedMethod == method;
        }

        template<typename T, typename Method>
        void set_method(Method method)
        {
            static_assert(sizeof(Method) <= max_pmf_size, "method pointer exceeds storage size");
            if (method == nullptr)
            {
                m_methodType = invalid_type_id;
                return;
            }
            std::memcpy(m_methodPointer.data(), &method, sizeof(Method));
            if constexpr (std::size(m_methodPointer) > sizeof(Method))
            {
                std::memset(m_methodPointer.data() + sizeof(Method), 0, std::size(m_methodPointer) - sizeof(Method));
            }
            m_methodType = get_type_id<Method>();
        }

        template<typename Method, typename T>
        RetType invoke_method(T instance, Args... args) const
        {
            Method storedMethod;
            std::memcpy(&storedMethod, m_methodPointer.data(), sizeof(storedMethod));
            return (instance->*storedMethod)(std::forward<Args>(args)...);
        }

        alignas(max_pmf_align)
        eastl::array<std::byte, max_pmf_size> m_methodPointer;
        type_id m_methodType = invalid_type_id;
    };
}
